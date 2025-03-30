#include "fsl_debug_console.h"

#include "audio_type.h"
#include "pcm5122.h"

volatile bool audio_out_cycle_done;
volatile bool audio_in_cycle_done;

bool audio_in_is_active;
bool audio_out_is_active;

audio_buf_state_t * audio_buf_state;

// shared a/v buffer layout:
// [0...packed pixels...2048, audio_buf_state_t, dac_lr_buf, dac_hp_buf, adc_1_buf, adc_2_buf]

void init_audio ( void ) {
    
    // Make the pointer into the shared a/v buffer where shared buf_state resides
    audio_buf_state = ( audio_buf_state_t * ) ( 0x55a11000 + 2048 );
    memset( audio_buf_state, 0, sizeof( audio_buf_state ) );
    audio_buf_state->buffer_len = 512;

    // audio_in_is_active = false;
    // audio_out_is_active = false;

    init_dacs( );
    // init_adc( );
}

void update_audio( void ) {
    // Check for activation/deactivation of audio transport
    if( audio_buf_state->activate + audio_buf_state->running == 1 ) {
        audio_buf_state->running = audio_buf_state->activate;
        if( audio_buf_state->running ) {
            start_dacs( );
            start_adc( );
        } else {
            // stop_dacs( );
            // stop_adc( );
        }
    }
}

void activate_audio_pipeline( void ) {

}

void deactivate_audio_pipeline( void ) {

}

// bool audio_buffers_needed( void ) {
//     return audio_out_cycle_done;
//     // return audio_out_cycle_done && audio_in_cycle_done;
// }

// void refill_audio_buffers( void ) {
//     audio_out_cycle_done = false;
//     audio_in_cycle_done = false;

//     // Charge DAC DMA buffers from shared A-Core mem
//     refill_dac_buffers( );
// }

// void activate_audio_in( void ) {
//     audio_in_is_active = true;

//     // Start-up ADC + SAI/DMA cycle
// }

// void deactivate_audio_in( void ) {
//     audio_in_is_active = false;

//     // Reset ADC + clean up SAI/DMA
// }

void activate_audio_out( void ) {
    audio_out_is_active = true;

    // Start-up DAC + SAI/DMA cycle
    start_dacs( );
}

// void deactivate_audio_out( void ) {
//     audio_out_is_active = false;

//     // Reset DAC + clean up SAI/DMA
//     stop_dacs( );
// }