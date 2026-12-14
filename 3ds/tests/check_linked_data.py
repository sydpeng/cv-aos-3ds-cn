"""Check that packing the port preserves the compiled menu transition table."""
import os
import struct
from pathlib import Path
import subprocess

tools = Path(os.environ["DEVKITARM"]) / "bin"
root = Path(__file__).resolve().parents[1]


def symbol_bytes(file, symbol):
    def output(tool, *args):
        return subprocess.check_output([tools / ("arm-none-eabi-" + tool), *args, file], text=True)

    row = next(line.split() for line in output("objdump", "-t").splitlines()
               if line.split()[-1:] == [symbol])
    addr, section, size = int(row[0], 16), row[-3], int(row[-2], 16)
    header = next(line.split() for line in output("objdump", "-h").splitlines()
                  if line.split()[1:2] == [section])
    offset = int(header[5], 16) + addr - int(header[3], 16)
    return file.read_bytes()[offset:offset + size]


table = "sTitleScreenNextGameMode"
expected = symbol_bytes(root / "build/src/mode/game_modes.o", table)
actual = symbol_bytes(root / "cv_aos_3ds.elf", table)
if not expected or actual != expected:
    raise SystemExit(f"{table} changed during packaging: {expected.hex()} -> {actual.hex()}")
print(f"{table}: compiled and linked bytes match ({actual.hex()})")

# The ROM table stores GBA code addresses; player creation must call the linked functions.
elf = root / "cv_aos_3ds.elf"
symbols = subprocess.check_output([tools / "arm-none-eabi-nm", elf], text=True)
addresses = {fields[2]: int(fields[0], 16) for line in symbols.splitlines()
             if len(fields := line.split()) == 3}
expected = b"".join(addresses[name].to_bytes(4, "little")
                    for name in ("Soma_InitEntity", "Julius_InitEntity"))
if symbol_bytes(elf, "nativePlayerInit") != expected:
    raise SystemExit("Player initializer does not point to linked character functions")
print("Player initializer addresses match the linked functions")

scene_table = symbol_bytes(elf, "nativeEventScenes")
if len(scene_table) != 32 * 8:
    raise SystemExit("Expected 32 pairs of event scene callbacks")
for index in range(32):
    for slot, suffixes in enumerate((("_Init", "_InitEntity"), ("_Update", "_UpdateEntity"))):
        offset = index * 8 + slot * 4
        target = int.from_bytes(scene_table[offset:offset + 4], "little")
        if not any(addr == target and name.startswith("EventScene") and name.endswith(suffixes)
                   for name, addr in addresses.items()):
            raise SystemExit(f"Scene {index} callback {slot} does not reference a native function")
print("All 32 scene entries contain linked initializer and update functions")

# 暂停菜单按 ROM 页序调用原生函数，避免跳到 GBA Thumb 地址。
pages = ("Soul", "Equipment", "Item", "Ability", "Save", "ButtonConfig", "Bestiary")
for action in ("Open", "Update"):
    expected = b"".join(addresses[f"{page}Menu_{action}"].to_bytes(4, "little") for page in pages)
    if symbol_bytes(elf, "nativeMenu" + action) != expected:
        raise SystemExit(f"Incorrect pause menu {action} table")
print("All 7 pause menu pages match native callbacks")

# Dump 17 jumped to 0x0805262D through variant 2 of the roller object.
if "nativeRollerUpdates" not in addresses:
    raise SystemExit("Missing native roller update table")
expected = b"".join(addresses[f"RollerVariant{i}_Update"].to_bytes(4, "little") for i in range(3))
if symbol_bytes(elf, "nativeRollerUpdates") != expected:
    raise SystemExit("Incorrect roller callbacks")
print("All 3 roller variants reference native callbacks")

# Global IDs are one-based. The two biased bases are indexed after subtracting one.
for family, base, count, stride, sheet in (("Consumable", 0, 32, 16, 0),
                                           ("Weapon", 32, 59, 28, 1),
                                           ("Armor", 91, 45, 20, 2)):
    symbol = f"s{family}Info"
    records = symbol_bytes(elf, symbol)
    if len(records) != count * stride:
        raise SystemExit(f"Unexpected {symbol} size")
    if base and addresses[symbol + "ByGlobalId"] + base * stride != addresses[symbol]:
        raise SystemExit(f"Incorrect global ID base for {family}")
    for index in range(count):
        icon, palette = records[index * stride + 2:index * stride + 4]
        if (icon - 1) // 64 != sheet or palette >= 16:
            raise SystemExit(f"Invalid icon or palette for item {base + index + 1}")
    if addresses[f"sItemIconSheet{sheet}"] != addresses["gRom"] + 0x1C5E00 + sheet * 0x2004:
        raise SystemExit(f"Incorrect icon sheet for {family}")
print("All 136 item records and 3 icon sheets checked")

warps = list(struct.iter_unpack("<hhI", symbol_bytes(elf, "sWarpRoomEntries")))
cells = symbol_bytes(elf, "sMapCellRoomInfo")
rooms = ("sCorridor01", "sDanceHall17", "sQuarters21", "sTopFloor25",
         "sClockTower16", "sChapel12", "sReservoir40", "sArena22")
if len(warps) != len(rooms) + 1 or warps[-1] != (0, 0, 0):
    raise SystemExit("Invalid warp table length or terminator")
for (x, y, target), room in zip(warps, rooms):
    pos = struct.unpack_from("<H", symbol_bytes(elf, room), 0x22)[0]
    cell = struct.unpack_from("<H", cells, 2 * (64 * y + x))[0]
    if (target != addresses[room] or (x, y) != (pos & 127, (pos >> 7) & 127)
            or not cell & 0x4000 or cell & 63 != int(room[-2:])):
        raise SystemExit(f"Incorrect warp destination for {room}")
print("All 8 warp destinations match native rooms and map cells")
