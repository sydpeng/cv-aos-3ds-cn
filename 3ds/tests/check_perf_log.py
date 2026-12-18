"""检查 profile28 及后续版本 最近一轮回放，区分场景覆盖不足和性能超时。"""
import argparse
import math
from pathlib import Path


def check(lines):
    routes = (("Julius", 1800), ("Water", 1200), ("Rooms", 10800))
    if len(lines) != len(routes):
        raise ValueError("需要完整的三个场景")
    for line, (name, expected) in zip(lines, routes):
        scene, *fields = line.split()
        if scene != name:
            raise ValueError(f"场景顺序错误或最后一轮未完成，预期 {name}，读到 {scene}")
        data = dict(field.split("=", 1) for field in fields)
        frames = int(data["frames"])
        if frames != expected:
            raise ValueError(f"{scene} 采样帧数 {frames}/{expected}，请检查是否中途挂起")
        fps, work, maximum, peak = (float(data[k]) for k in ("fps", "work", "maxWork", "peak"))
        slow = int(data["slow"])
        if not (0 < fps < math.inf and 0 < work <= maximum <= peak < math.inf and 0 <= slow <= frames):
            raise ValueError(f"{scene} 计时数据异常")
        if name == "Julius" and int(data["attacks"]) <= 0:
            raise ValueError("未采集到 Julius 的攻击")
        if name == "Water" and not 0 < int(data["water"]) <= int(data["dual"]) <= frames:
            raise ValueError("未确认水面混色与红蓝魂同时生效")
        if name == "Rooms" and (int(data["changes"]) < 2 or int(data["dual"]) <= 0):
            raise ValueError("未确认往返换房与双魂战斗")
        if "stereo" in data or "depth" in data:
            active, depth = int(data["stereo"]), int(data["depth"])
            if not (0 <= active <= frames and 0 <= depth <= 4 and bool(active) == bool(depth)):
                raise ValueError(f"{scene} 双眼计数异常")
            print(f"{scene} 双眼 {active}/{frames}，最高档位 {depth}/4")
        if {"ndsp", "dropped", "audioFaults"} & data.keys():
            dropped, faults = int(data["dropped"]), int(data["audioFaults"])
            if data["ndsp"] != "1" or dropped < 0 or faults:
                raise ValueError(f"{scene} 音频设备或播放异常，NDSP={data['ndsp']}，错误={faults}")
            print(f"{scene} NDSP 已启用，累计丢帧 {dropped}，音频错误 {faults}")
        if "rawMax" in data:
            long_frames, empty = int(data["long25"]), int(data["emptyQ"])
            if not (0 <= float(data["rawMax"]) <= 1 and 0 <= long_frames <= frames and empty >= 0):
                raise ValueError(f"{scene} 长帧或缓冲计数异常")
            if .30 <= float(data["rawMax"]) < .56:
                if float(data["sliderMax"]) != .4369 or int(data["depth"]) != 2:
                    raise ValueError(f"{scene} 中档输入不稳定")
                if name != "Water" and not 0 < int(data["fractional"]) <= int(data["stereo"]):
                    raise ValueError(f"{scene} 未覆盖中档插值")
            print(f"{scene} 总耗时超过 25 ms {long_frames} 帧，音频队列耗尽 {empty} 次")
        print(f"{scene}  {fps:.2f} FPS  Work {work:.2f} ms  MaxWork {maximum:.2f} ms  "
              f"Peak {peak:.2f} ms  超时 {slow}/{frames} ({slow / frames:.2%})")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("log", type=Path)
    args = parser.parse_args()
    try:
        check(args.log.read_text(encoding="utf-8").splitlines()[-3:])
    except (ValueError, KeyError, OSError) as error:
        parser.error(str(error))
