#pragma once
#include <stdbool.h>
void audio_open(void);
bool audio_ready(void);
unsigned audio_dropped(void);
unsigned audio_faults(void);
unsigned audio_empty_queues(void);
void audio_send(unsigned command);
void audio_suspend(bool paused);
void audio_close(void);
