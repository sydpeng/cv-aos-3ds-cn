#include <3ds.h>
#include <stdio.h>
#include <stdatomic.h>
#include "audio_3ds.h"
#include "sappy.h"

enum { BUFFERS = 3, BLOCK_BYTES = SAPPY_FRAMES * 2 * sizeof(int16_t) };
static ndspWaveBuf queue[BUFFERS];
static int16_t *storage;
static unsigned next;
static atomic_bool suspended;
static atomic_uint head, tail;
enum { COMMANDS = 128 };
static unsigned commands[COMMANDS];
static atomic_uint faults, empty_queues;
static unsigned overflow;

bool audio_ready(void) { return storage != NULL; }
unsigned audio_dropped(void) { return storage ? ndspGetDroppedFrames() : 0; }
unsigned audio_empty_queues(void) { return atomic_load(&empty_queues); }
unsigned audio_faults(void) { return overflow + atomic_load(&faults); }
static void refill(void *unused);

/* One producer (game), one consumer (NDSP). Never block the renderer. */
void audio_send(unsigned command)
{
    if (!storage) return;
    unsigned w = atomic_load(&head);
    unsigned end = (w+1) % COMMANDS;
    if (end == atomic_load(&tail)) { ++overflow; return; }
    commands[w] = command;
    atomic_store(&head, end);
}

void audio_open(void)
{
    if (storage) return;
    Result result = ndspInit();
    if (R_FAILED(result)) {
        printf("NDSP unavailable %08lX\nCheck /3ds/dspfirm.cdc\n", (unsigned long)result);
        return;
    }
    storage = linearAlloc(BUFFERS * BLOCK_BYTES);
    if (!storage) {
        ndspExit();
        printf("Audio buffer allocation failed\n");
        return;
    }
    next = 0;
    head = tail = faults = empty_queues = overflow = 0;
    suspended = false;
    ndspSetOutputMode(NDSP_OUTPUT_STEREO);
    ndspChnReset(0);
    ndspChnSetInterp(0, NDSP_INTERP_LINEAR);
    ndspChnSetRate(0, SAPPY_RATE);
    ndspChnSetFormat(0, NDSP_FORMAT_STEREO_PCM16);
    float mix[12] = {1.f, 1.f};
    ndspChnSetMix(0, mix);
    for (unsigned i = 0; i < BUFFERS; ++i) {
        queue[i] = (ndspWaveBuf){.data_pcm16 = storage + i*SAPPY_FRAMES*2,
                                .nsamples = SAPPY_FRAMES};
    }
    ndspSetCallback(refill, NULL);
}

static void refill(void *unused)
{
    (void)unused;
    if (atomic_load(&suspended)) return;
    /* A drained queue can cause a gap even if the DSP did not drop a frame.
     * Exclude the initial FREE buffers before the first submission. */
    if (queue[next].status == NDSP_WBUF_DONE &&
        queue[(next+BUFFERS-1)%BUFFERS].status == NDSP_WBUF_DONE)
        atomic_fetch_add(&empty_queues, 1);
    for (int i = 0; i < BUFFERS; ++i) {
        ndspWaveBuf *b = &queue[next];
        if (b->status != NDSP_WBUF_FREE && b->status != NDSP_WBUF_DONE) break;
        unsigned r = atomic_load(&tail), end = atomic_load(&head);
        while (r != end) {
            sappy_command(commands[r]);
            r = (r+1) % COMMANDS;
        }
        atomic_store(&tail, r);
        sappy_render(b->data_pcm16);
        atomic_store(&faults, sappy_errors());
        DSP_FlushDataCache(b->data_pcm16, BLOCK_BYTES);
        ndspChnWaveBufAdd(0, b);
        next = (next+1) % BUFFERS;
    }
}

void audio_suspend(bool paused)
{
    if (!storage) return;
    atomic_store(&suspended, paused);
    ndspChnSetPaused(0, paused);
}

void audio_close(void)
{
    if (!storage) return;
    atomic_store(&suspended, true);
    ndspSetCallback(NULL, NULL);
    ndspChnWaveBufClear(0);
    ndspExit();
    linearFree(storage);
    storage = NULL;
}
