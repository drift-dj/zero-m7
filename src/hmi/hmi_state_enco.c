#include <stdbool.h>
#include <stdlib.h>

#include "hmi_shared_state_model.h"
#include "hmi_type.h"

#define HMI_ENCO_WINDOW_DEBOUNCE 3 // Wait time after button is released before returning to IDLE
#define HMI_ENCO_WINDOW_TURN_PRESS                                                                                   \
    2 // Wait time after a new turn starts before emitting ADJUSTs -- lets us disregard micro-turns when user really
      // wanted a press
#define HMI_ENCO_WINDOW_TURN_HYST 5 // Remain in TURN without upvals for this long before returning to IDLE
#define HMI_ENCO_THRESH_TURN                                                                                         \
    2 // upvals less than this will not promote a push into a push-turn -- basically a sensitivity adjust to prevent
      // post-push micro-turns from taking over
#define HMI_ENCO_WINDOW_DOUBLE_PRESS 0   // Wait time after 1st release to scan for a double press
#define HMI_ENCO_WINDOW_LONG_PRESS   100 // Wait time to scan for a long press

void update_hmi_enco_state ( enco_scan_model_t *e_scan, enco_state_model_t *e_state )
{

    // if( e_state->current_state != HMI_ENCO_STATE_IDLE )
    //     printf( "enco %d: %d\n", enco, e_state->current_state );

    switch ( e_state->current_state ) {
        case HMI_ENCO_STATE_IDLE:
            // printf( "HMI_ENCO_STATE_IDLE\n" );
            // Look for turn
            if ( e_scan->upval != 0 )
                e_state->current_state = HMI_ENCO_STATE_TURN;
            // Look for press
            if ( e_scan->pb_val == false )
                e_state->current_state = HMI_ENCO_STATE_PRESS_1;
            break;
        case HMI_ENCO_STATE_TURN:
            // printf( "HMI_ENCO_STATE_TURN\n" );
            // increment turn-press debounce timer
            e_state->turn_press_timer++;
            e_state->turn_hyst_timer++;
            // If turn-press debounce timer has expired && turn has value update
            if ( e_state->turn_press_timer > HMI_ENCO_WINDOW_TURN_PRESS && e_scan->upval != 0 ) {
                // Emit ADJUST
                e_state->current_event     = HMI_ENCO_EVENT_ADJUST;
                e_state->current_event_val = e_scan->upval;
                e_scan->upval              = 0;
                // Reset hysteresis timer every time there's an update
                e_state->turn_hyst_timer = 0;
            }
            // Stay in TURN until hysteresis expires with no update -- then enter IDLE
            if ( e_state->turn_hyst_timer > HMI_ENCO_WINDOW_TURN_HYST )
                e_state->current_state = HMI_ENCO_STATE_IDLE;
            // Look for press -- Enter PRESS_1
            if ( e_scan->pb_val == false )
                e_state->current_state = HMI_ENCO_STATE_PRESS_1;
            break;
        case HMI_ENCO_STATE_PRESS_1: // First press
            // printf( "HMI_ENCO_STATE_PRESS_1\n" );
            e_state->long_press_timer++;
            // Emit PRESS only once
            if ( !e_state->press_emitted ) {
                e_state->press_emitted = true;
                e_state->current_event = HMI_ENCO_EVENT_PRESS;
            }
            // If turn magnitude rises above threshold while pressing -- Enter PRESS_TURN
            if ( abs ( e_scan->upval ) > HMI_ENCO_THRESH_TURN )
                e_state->current_state = HMI_ENCO_STATE_PRESS_TURN;
            // If long-press timer expires while pressing -- Enter LONG_PRESS
            if ( e_state->long_press_timer > HMI_ENCO_WINDOW_LONG_PRESS )
                e_state->current_state = HMI_ENCO_STATE_LONG_PRESS;
            // Look for release -- Enter UP_1
            if ( e_scan->pb_val == true )
                e_state->current_state = HMI_ENCO_STATE_UP_1;
            break;
        case HMI_ENCO_STATE_UP_1: // First release
            // printf( "HMI_ENCO_STATE_UP_1\n" );
            e_state->double_press_timer++;
            // If double-press timer expires
            if ( e_state->double_press_timer > HMI_ENCO_WINDOW_DOUBLE_PRESS ) {
                // Emit SHORT_RELEASE
                e_state->current_event = HMI_ENCO_EVENT_SHORT_RELEASE;
                // Enter DEBOUNCE
                e_state->current_state = HMI_ENCO_STATE_DEBOUNCE;
            } else {
                // Look for press -- Enter PRESS_2
                if ( e_scan->pb_val == false )
                    e_state->current_state = HMI_ENCO_STATE_PRESS_2;
            }
            break;
        case HMI_ENCO_STATE_PRESS_2: // Second press
            // printf( "HMI_ENCO_STATE_PRESS_2\n" );
            // Look for release -- Enter UP_2
            if ( e_scan->pb_val == true )
                e_state->current_state = HMI_ENCO_STATE_UP_2;
            break;
        case HMI_ENCO_STATE_UP_2: // Second release -- Double press
            // printf( "HMI_ENCO_STATE_UP_2\n" );
            // Emit DOUBLE_PRESS
            e_state->current_event = HMI_ENCO_EVENT_DOUBLE_RELEASE;
            // Enter DEBOUNCE
            e_state->current_state = HMI_ENCO_STATE_DEBOUNCE;
            break;
        case HMI_ENCO_STATE_PRESS_TURN:
            // printf( "HMI_ENCO_STATE_PRESS_TURN\n" );
            // Emit PRESS_ADJUST
            if ( e_scan->upval != 0 ) {
                e_state->current_event     = HMI_ENCO_EVENT_PRESS_ADJUST;
                e_state->current_event_val = e_scan->upval;
                e_scan->upval              = 0;
            }
            // Look for release -- Emit ADJUST_RELEASE and enter DEBOUNCE
            if ( e_scan->pb_val == true ) {
                // printf( "HMI_ENCO_STATE_PRESS_TURN pb_val: %d\n", e_scan->pb_val );
                // Emit PRESS_ADJUST_RELEASE
                e_state->current_event = HMI_ENCO_EVENT_PRESS_ADJUST_RELEASE;
                // Enter DEBOUNCE
                e_state->current_state = HMI_ENCO_STATE_DEBOUNCE;
            }
            break;
        case HMI_ENCO_STATE_LONG_PRESS:
            // printf( "HMI_ENCO_STATE_LONG_PRESS\n" );
            // OPTION:
            // Look for release -- Enter LONG_PRESS_UP
            if ( e_scan->pb_val == true )
                e_state->current_state = HMI_ENCO_STATE_LONG_PRESS_UP;

            // OPTION: Immediately emit long press and go to debounce
            // Emit LONG_RELEASE
            // e_state->current_event = HMI_ENCO_EVENT_LONG_RELEASE;
            // Enter DEBOUNCE
            // e_state->current_state = HMI_ENCO_STATE_DEBOUNCE;
            break;
        case HMI_ENCO_STATE_LONG_PRESS_UP:
            // printf( "HMI_ENCO_STATE_LONG_PRESS_UP\n" );
            // Emit LONG_PRESS
            e_state->current_event = HMI_ENCO_EVENT_LONG_RELEASE;
            // Enter DEBOUNCE
            e_state->current_state = HMI_ENCO_STATE_DEBOUNCE;
            break;
        case HMI_ENCO_STATE_DEBOUNCE:
            // printf( "HMI_ENCO_STATE_DEBOUNCE\n" );
            // Wait for debounce timer to expire
            e_state->debounce_timer++;
            // Clear PRESS emitted flag
            e_state->press_emitted = false;
            if ( e_state->debounce_timer > HMI_ENCO_WINDOW_DEBOUNCE ) {
                // Enter IDLE
                e_state->current_state      = HMI_ENCO_STATE_IDLE;
                e_scan->upval               = 0; // Ignore any turns happening during debounce
                e_state->turn_press_timer   = 0;
                e_state->turn_hyst_timer    = 0;
                e_state->long_press_timer   = 0;
                e_state->double_press_timer = 0;
                e_state->debounce_timer     = 0;
            }
            break;
        default: break;
    }

    // if( e_state->current_event != HMI_ENCO_EVENT_NONE)
    //     printf( "enco %d: %d\n", enco, e_state->current_event );
}
