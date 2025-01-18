#ifndef HMI_SHARED_STATE_MODEL_H
#define HMI_SHARED_STATE_MODEL_H

#include <stdint.h>

// Model structure for shared HMI state
typedef enum {
    HMI_ENCO_STATE_IDLE,
    HMI_ENCO_STATE_PRESS_1,
    HMI_ENCO_STATE_UP_1,
    HMI_ENCO_STATE_PRESS_2,
    HMI_ENCO_STATE_UP_2,
    HMI_ENCO_STATE_PRESS_TURN,
    HMI_ENCO_STATE_LONG_PRESS,
    HMI_ENCO_STATE_LONG_PRESS_UP,
    HMI_ENCO_STATE_TURN,
    HMI_ENCO_STATE_DEBOUNCE,
} hmi_enco_state_t;

typedef enum {
    HMI_ENCO_EVENT_NONE,
    HMI_ENCO_EVENT_PRESS,
    HMI_ENCO_EVENT_SHORT_RELEASE,
    HMI_ENCO_EVENT_DOUBLE_RELEASE,
    HMI_ENCO_EVENT_LONG_RELEASE,
    HMI_ENCO_EVENT_ADJUST,
    HMI_ENCO_EVENT_PRESS_ADJUST,
    HMI_ENCO_EVENT_PRESS_ADJUST_RELEASE
} hmi_enco_event_t;

typedef enum {
    HMI_PB_STATE_IDLE,
    HMI_PB_STATE_PRESS_1,
    HMI_PB_STATE_UP_1,
    HMI_PB_STATE_PRESS_2,
    HMI_PB_STATE_UP_2,
    HMI_PB_STATE_LONG_PRESS,
    HMI_PB_STATE_LONG_PRESS_UP,
    HMI_PB_STATE_DEBOUNCE,
} hmi_pb_state_t;

typedef enum {
    HMI_PB_EVENT_NONE,
    HMI_PB_EVENT_PRESS,
    HMI_PB_EVENT_MOMENTARY_RELEASE,
    HMI_PB_EVENT_SHORT_RELEASE,
    HMI_PB_EVENT_DOUBLE_RELEASE,
    HMI_PB_EVENT_LONG_RELEASE,
} hmi_pb_event_t;

typedef enum {
    HMI_POT_EVENT_NONE,
    HMI_POT_EVENT_ADJUST,
} hmi_pot_event_t;

typedef struct {
    uint8_t current_state;
    uint8_t current_event;
    uint8_t press_emitted;
    int16_t current_event_val;
    uint16_t turn_press_timer;
    uint16_t turn_hyst_timer;
    uint16_t long_press_timer;
    uint16_t double_press_timer;
    uint16_t debounce_timer;
} enco_state_model_t;

typedef struct {
    uint8_t current_state;
    uint8_t current_event;
    uint8_t press_emitted;
    uint8_t momentary_release_emitted;
    int16_t current_event_val;
    uint16_t long_press_timer;
    uint16_t double_press_timer;
    uint16_t debounce_timer;
} pb_state_model_t;

typedef struct {
    hmi_pot_event_t current_event;
    int16_t current_event_val;
} pot_state_model_t;

typedef struct {
    enco_state_model_t out_state;
    enco_state_model_t jog_state;
    enco_state_model_t tone_1_state;
    enco_state_model_t tone_2_state;
    enco_state_model_t tone_3_state;
    pb_state_model_t out_pb_state;
    pb_state_model_t jog_pb_state;
    pb_state_model_t tone_1_pb_state;
    pb_state_model_t tone_2_pb_state;
    pb_state_model_t tone_3_pb_state;
    pb_state_model_t hotcue_state;
    pb_state_model_t play_state;
    pb_state_model_t nav_state;
    pb_state_model_t fn_1_state;
    pb_state_model_t fn_2_state;
    pb_state_model_t fn_3_state;
} hmi_shared_state_model_t;

#endif
