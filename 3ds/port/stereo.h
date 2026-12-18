#pragma once
#include "constants/main.h"
#include "constants/game_state_flags.h"

#include "constants/areas.h"

/* 零档立即关闭。重新开启及档位上升需要越过较高的阈值。 */
static inline int stereo_level(float slider, int previous)
{
    if (!(slider > 0.04f)) return 0;
    if (slider >= (previous >= 4 ? 0.86f : 0.90f)) return 4;
    if (slider >= (previous >= 3 ? 0.52f : 0.56f)) return 3;
    if (slider >= (previous >= 2 ? 0.26f : 0.30f)) return 2;
    return previous || slider >= 0.09f;
}

/* 连续远景使用 1/8 像素，半程为 1.5 像素，顶端为 4 像素。 */
static inline int stereo_eighths(float slider, int previous)
{
    if (!(slider > 0.04f)) return 0;
    if (slider >= 1.0f) return 32;
    float target = 16.0f * slider * (1.0f + slider);
    if (previous && target > previous - .7f && target < previous + .7f)
        return previous;
    return (int)(target + .5f);
}

/* 不支持分数采样的合成路径取最近的整数，保留双眼开关。 */
static inline int stereo_far_pixels(int eighths)
{
    return eighths && eighths < 4 ? 1 : (eighths + 4) / 8;
}

/* 标题从淡入到淡出使用 Mode 1 的 BG2，加载和退出阶段不读房间状态。 */
static inline int stereo_title_visible(int game, unsigned stage, unsigned display)
{
    return game == GAME_MODE_TITLE_SCREEN && stage >= 2 && stage <= 9 &&
           (display & 0x487) == 0x401;
}

static inline unsigned stereo_event_flags(unsigned flags, int save_prompt)
{
    if ((flags & STATE_DOOR_ACTIVE) || save_prompt)
        flags &= ~(STATE_EVENT_RUNNING | STATE_DOOR_ACTIVE);
    return flags;
}

static inline int stereo_depth(int level, int game, int sub, int paused,
                               unsigned flags, unsigned display)
{
    if (!level || game != GAME_MODE_IN_GAME || sub != 1 || paused ||
        (flags & (STATE_EVENT_RUNNING | STATE_PLAYER_DEAD | STATE_WARP_ACTIVE |
                  STATE_DOOR_ACTIVE | STATE_ENDING_SEQUENCE | STATE_WARP_PENDING)) ||
        (display & 0x87) || !(display & 0x800))
        return 0;
    return level;
}

/* In QA only, reproduce profile33 even if a mid-range physical setting
 * happens to round to an integer pixel. */
static inline float stereo_perf_slider(float slider)
{
    return slider >= .30f && slider < .56f ? .4369f : slider;
}

void stereo_prepare(float slider);
int stereo_active_depth(void);
int stereo_active_eighths(void);
float stereo_slider_sample(void);
u32 *stereo_right_buffer(void);
