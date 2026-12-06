#ifndef AGB_MULTI_SIO_SYNC_H
#define AGB_MULTI_SIO_SYNC_H

#include "types.h"

struct MultiSioPacket {
    u8 frameCounter;
    u8 connectionMaskXor;
    u16 checksum;
    u8 payload[0x10];
};

struct MultiSioSyncState {
    u8 isParent;
    u8 stage;
    u8 connectedMask;
    u8 receivedMask;
    u8 sendReady;
    u8 receiveReady;
    u8 transfersEnabled;
    u8 errorFlags;
    u8 startupFrameCounter;
    u8 sioInterrupted;
    u8 unused_A;
    u8 counter;
    u8 pad_C[0x14 - 0xC];
    s32 sendWordIndex;
    s32 receiveWordIndex;
    struct MultiSioPacket *sendBuildBuffer;
    struct MultiSioPacket *sendActiveBuffer;
    void *receiveWriteBuffer;
    void *receivePendingBuffer;
    void *receiveReadBuffer;
    /* storage the buffer pointers above swap between */
    u8 sendBufferStorage[2][0x18];    /* 0x30: one packet each */
    u8 receiveBufferStorage[3][0x30]; /* 0x60: one packet per unit (2 units) */
};

extern struct MultiSioSyncState sMultiSioSyncState;

struct LinkFrameSlot {
    u16 markerWords[1];
    u8 payloadBytes[1];
    u8 pad_3[0x10 - 0x3];
};

struct LinkFrameState {
    struct LinkFrameSlot packetSlots[3];
    u16 sendSlotBusy[14];
    u32 sioResultFlags;
    u8 active;
    u8 pad_51[0x54 - 0x51];
};

extern struct LinkFrameState sLinkFrameState;

void MultiSioSyncInitialize(void);
s32 MultiSioSyncMain(struct LinkFrameSlot *recv);
void MultiSioSyncSendDataSet(struct LinkFrameState *src);
s32 MultiSioSyncRecvDataCheck(struct LinkFrameSlot *recv);
void MultiSioSyncVSync(void);
void MultiSioSyncInterrupt(void);
void MultiSioSyncStart(void);
void MultiSioSyncStop(void);
void Link_UpdateFrame(void);
void Link_WaitForFrame(void);
void Link_VSync(void);
s32 Link_IsConnected(void);
s32 Link_IsPeerActive(void);
void Link_Init(void);
void Link_Start(void);
void Link_Stop(void);
s32 Link_QueueSendByte(u8 value, s32 index);
s32 Link_QueueSendBytes(u8 *data, s32 count);
u8 Link_GetReceivedByte(s32 index);
void Link_CopyReceivedBytes(u8 *dst, s32 count);
s16 MultiSioSyncGetId(void);
s32 Link_IsResultValid(void);
s32 Link_ReceivedFromAll(void);

#endif /* AGB_MULTI_SIO_SYNC_H */
