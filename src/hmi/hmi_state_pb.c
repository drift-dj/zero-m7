#include <stdbool.h>
#include <stdlib.h>

#include "hmi_shared_state_model.h"
#include "hmi_type.h"

#define HMI_PB_WINDOW_DEBOUNCE     3  // Wait time after button is released before returning to IDLE
#define HMI_PB_WINDOW_DOUBLE_PRESS 0  // Wait time after 1st release to scan for a double press
#define HMI_PB_WINDOW_LONG_PRESS   80 // Wait time to scan for a long press

void update_hmi_pb_state ( pb_scan_model_t *pb_scan, pb_state_model_t *pb_state )
{
    // if( pb_state->current_state != HMI_PB_STATE_IDLE )
    //     printf( "pb %d: %d\n", pb, pb_state->current_state );

    switch ( pb_state->current_state ) {
        case HMI_PB_STATE_IDLE:
            // Look for press
            if ( pb_scan->pb_val == false )
                pb_state->current_state = HMI_PB_STATE_PRESS_1;
            break;
        case HMI_PB_STATE_PRESS_1: // First press
            pb_state->long_press_timer++;
            // Emit PRESS only once
            if ( !pb_state->press_emitted ) {
                pb_state->press_emitted = true;
                pb_state->current_event = HMI_PB_EVENT_PRESS;
            }
            // If long-press timer expires while pressing -- Enter LONG_PRESS
            if ( pb_state->long_press_timer > HMI_PB_WINDOW_LONG_PRESS )
                pb_state->current_state = HMI_PB_STATE_LONG_PRESS;
            // Look for release -- Enter UP_1
            if ( pb_scan->pb_val == true )
                pb_state->current_state = HMI_PB_STATE_UP_1;
            break;
        case HMI_PB_STATE_UP_1: // First release
            pb_state->double_press_timer++;
            // If double-press timer expires
            if ( pb_state->double_press_timer > HMI_PB_WINDOW_DOUBLE_PRESS ) {
                // Emit either SHORT or MOMENTARY RELEASE depending on
                // length of press (value of long_press_timer)
                if ( pb_state->long_press_timer < 60 ) {
                    pb_state->current_event = HMI_PB_EVENT_SHORT_RELEASE;
                } else {
                    pb_state->current_event = HMI_PB_EVENT_MOMENTARY_RELEASE;
                }
                // Enter DEBOUNCE
                pb_state->current_state = HMI_PB_STATE_DEBOUNCE;
            } else {
                // Look for press -- Enter PRESS_2
                if ( pb_scan->pb_val == false )
                    pb_state->current_state = HMI_PB_STATE_PRESS_2;
            }
            break;
        case HMI_PB_STATE_PRESS_2: // Second press
            // Look for release -- Enter UP_2
            if ( pb_scan->pb_val == true )
                pb_state->current_state = HMI_PB_STATE_UP_2;
            break;
        case HMI_PB_STATE_UP_2: // Second release -- Double press
            // Emit DOUBLE_PRESS
            pb_state->current_event = HMI_PB_EVENT_DOUBLE_RELEASE;
            // Enter DEBOUNCE
            pb_state->current_state = HMI_PB_STATE_DEBOUNCE;
            break;
        case HMI_PB_STATE_LONG_PRESS:
            // FN buttons work on momentary release
            // Nav Toggle button uses long release
            // printf( "long press: %d\n", pb );
            if ( pb_scan->pb_name == PB_SW_5_NAV ) {
                if ( pb_scan->pb_val == true )
                    pb_state->current_state = HMI_PB_STATE_LONG_PRESS_UP;
            } else {
                if ( pb_scan->pb_val == true ) {
                    // Emit MOMENTARY_RELEASE
                    pb_state->current_event = HMI_PB_EVENT_MOMENTARY_RELEASE;
                    // Enter DEBOUNCE
                    pb_state->current_state = HMI_PB_STATE_DEBOUNCE;
                }
            }

            // OPTION:
            // Look for release -- Enter LONG_PRESS_UP
            // if( pb_scan->pb_val == true )
            //     pb_state->current_state = HMI_ENCO_STATE_LONG_PRESS_UP;

            // OPTION: Immediately emit long press and go to debounce
            // Emit LONG_PRESS
            // pb_state->current_event = HMI_PB_EVENT_LONG_RELEASE;
            // Enter DEBOUNCE
            // pb_state->current_state = HMI_PB_STATE_DEBOUNCE;
            break;
        case HMI_PB_STATE_LONG_PRESS_UP:
            // Emit LONG_PRESS
            pb_state->current_event = HMI_PB_EVENT_LONG_RELEASE;
            // Enter DEBOUNCE
            pb_state->current_state = HMI_PB_STATE_DEBOUNCE;
            break;
        case HMI_PB_STATE_DEBOUNCE:
            // Wait for debounce timer to expire
            pb_state->debounce_timer++;
            // Clear PRESS emitted flag
            pb_state->press_emitted             = false;
            pb_state->momentary_release_emitted = false;
            if ( pb_state->debounce_timer > HMI_PB_WINDOW_DEBOUNCE ) {
                // Enter IDLE
                pb_state->current_state      = HMI_PB_STATE_IDLE;
                pb_state->long_press_timer   = 0;
                pb_state->double_press_timer = 0;
                pb_state->debounce_timer     = 0;
            }
            break;
        default: break;
    }
}
