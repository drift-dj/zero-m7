#include "fsl_debug_console.h"

#include "shared_mem.h"
#include "audio_type.h"
#include "pcm1865.h"
#include "pcm5122.h"

#include "fsl_sai_sdma.h"
#include "fsl_sai.h"

#include "i2c_type.h"

// volatile m7_audio_state_t m7_audio_state;

// volatile int32_t adc_buf_0[ ADC_BUFFER_TOTAL_LEN ];
// volatile int32_t adc_buf_1[ ADC_BUFFER_TOTAL_LEN ];
AT_NONCACHEABLE_SECTION_ALIGN( volatile int32_t adc_buf_0[ ADC_BUFFER_TOTAL_LEN ], 4 );
AT_NONCACHEABLE_SECTION_ALIGN( volatile int32_t adc_buf_1[ ADC_BUFFER_TOTAL_LEN ], 4 );
int32_t dac_buf_0[ DAC_BUFFER_TOTAL_LEN ];
int32_t dac_buf_1[ DAC_BUFFER_TOTAL_LEN ];

void init_audio ( void ) {
    init_adc( );
    init_dac( );

    memset( adc_buf_0, 0, sizeof( adc_buf_0 ) );
    memset( adc_buf_1, 0, sizeof( adc_buf_1 ) );
    memset( dac_buf_0, 0, sizeof( dac_buf_0 ) );
    memset( dac_buf_1, 0, sizeof( dac_buf_1 ) );
}

void configure_audio( zdj_shared_audio_state_t * shared_audio_state ) {

    
    // i2c_pcm5122_write( DAC_HP_ADDR, PCM512x_POWER, PCM5122_POWER_RESUME );

    // Store the request DAC buffer length for use setting up SDMA systems.
    // shared_audio_state->buffer_len = buffer_len;
    
    // Start the DAC clocks
    // char res;
    // res = i2c_pcm5122_read( DAC_HP_ADDR, PCM512x_CLOCK_STATUS );
    // PRINTF ( "CLK_STAT pre: 0x%x\n\r", res );
    // PRINTF( "Powering up DACs\n\r" );
    // i2c_pcm5122_write( DAC_LR_ADDR, PCM512x_POWER, PCM5122_POWER_RESUME );
    // i2c_pcm5122_write( DAC_HP_ADDR, PCM512x_POWER, PCM5122_POWER_RESUME );
    // SDK_DelayAtLeastUs ( 100000, SDK_DEVICE_MAXIMUM_CPU_CLOCK_FREQUENCY );

    // res = i2c_pcm5122_read( DAC_HP_ADDR, PCM512x_CLOCK_STATUS );
    // PRINTF ( "CLK_STAT post: 0x%x\n\r", res );


}

void start_audio ( void ) {
    shared_audio_state->running = true;
    shared_audio_state->dac_needs_samples = false;
    shared_audio_state->adc_has_samples = false;
    start_adc( );
    start_dac( );
}

void stop_audio ( void ) {
    shared_audio_state->running = false;
    stop_adc( );
    stop_dac( );
}

void print_shared_audio_state_debug( void ) {
    PRINTF( "shared_audio_state: %d %d %d %d\n\r%d %d %d %d %d %d %d %d %d %d\n\r",
        shared_audio_state->cycle_ready,
        shared_audio_state->buffer_len,
        shared_audio_state->cycle_count,
        shared_audio_state->miss_count,
        shared_audio_state->dac_cfg_gain_boost_0,
        shared_audio_state->dac_cfg_gain_boost_1,
        shared_audio_state->dac_cfg_gain_boost_2,
        shared_audio_state->dac_cfg_gain_boost_3,
        shared_audio_state->dac_cfg_volume_0,
        shared_audio_state->dac_cfg_volume_1,
        shared_audio_state->dac_cfg_volume_2,
        shared_audio_state->dac_cfg_volume_3,
        shared_audio_state->dac_cfg_standby_0,
        shared_audio_state->dac_cfg_standby_1
    );
}

// void print_m7_audio_state_debug( void ) {
//     PRINTF( "m7_audio_state: %d %d %d %d %d %d\n\r",
//         m7_audio_state.running,
//         m7_audio_state.dac_needs_samples,
//         m7_audio_state.dac_back_buf,
//         m7_audio_state.adc_has_samples,
//         m7_audio_state.adc_back_buf,
//         m7_audio_state.buffer_len
//     );
// }