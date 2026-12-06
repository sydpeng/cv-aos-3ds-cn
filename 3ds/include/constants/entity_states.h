#ifndef CONSTANTS_ENTITY_STATES_H
#define CONSTANTS_ENTITY_STATES_H

/* Entity state shared by simple objects: set up once, then run. */
enum {
    OBJ_STATE_INIT = 0,
    OBJ_STATE_ACTIVE = 1
};

/* Entity state shared by simple soul skills: set up, run, release. */
enum {
    SKILL_STATE_INIT = 0,
    SKILL_STATE_ACTIVE = 1,
    SKILL_STATE_END = 2
};

/* Entity state shared by the event scenes; a negative (s8) state closes the text window (Interaction_End). */
enum {
    EVENT_SCENE_START = 0,
    EVENT_SCENE_TALK = 1,
    EVENT_SCENE_END = 0x80
};

#endif // CONSTANTS_ENTITY_STATES_H
