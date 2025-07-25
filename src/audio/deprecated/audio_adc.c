#include "fsl_debug_console.h"
#include "fsl_sai_sdma.h"
#include "fsl_sai.h"

#include "pcm1865.h"
#include "shared_mem.h"
#include "audio_type.h"

#include "i2c_type.h"

// Make SAI rx buffers.
// Full size holds 2048 frames (8x32-bit words) from the ADC.
// While running, actual populated size is based on 
// shared_audio_state->buffer_len, set from A53 cores.
AT_NONCACHEABLE_SECTION_ALIGN( volatile int32_t adc_buf_0[ ADC_BUFFER_TOTAL_LEN ], 4 );
AT_NONCACHEABLE_SECTION_ALIGN( volatile int32_t adc_buf_1[ ADC_BUFFER_TOTAL_LEN ], 4 );

static sai_handle_t adc_sai_handle;
static sai_transceiver_t adc_sai_rx_xcvr;
static sai_transfer_t adc_sai_xfer;
static sai_master_clock_t adc_mclk_cfg;
static void adc_sai_cb( I2S_Type *base, sai_handle_t *handle, status_t status, void *userData );

void init_adc( void ) {
    PRINTF( "init_adc\n\r" );

    SAI_Deinit( I2S5 );
    // Reset ADC reg state
    pcm1865_reset( );

    // // Bring up SAI
    // SAI_Init( I2S5 );

    // SAI_TransferRxCreateHandle( I2S5, &adc_sai_handle, adc_sai_cb, NULL );
    
    // SAI_GetClassicI2SConfig( &adc_sai_rx_xcvr, kSAI_WordWidth32bits, kSAI_Stereo, kSAI_Channel0Mask );

    // adc_sai_rx_xcvr.syncMode = kSAI_ModeAsync;
    // adc_sai_rx_xcvr.masterSlave = kSAI_Master;
    // adc_sai_rx_xcvr.serialData.dataWordNum = 8U;

    // SAI_TransferRxSetConfig( I2S5, &adc_sai_handle, &adc_sai_rx_xcvr );
    // SAI_RxSetBitClockRate( I2S5, 22579200, kSAI_SampleRate44100Hz, kSAI_WordWidth32bits, 8 );

    // adc_mclk_cfg.mclkOutputEnable = true, 
    // adc_mclk_cfg.mclkHz = 22579200;
    // adc_mclk_cfg.mclkSourceClkHz = 22579200;
    // SAI_SetMasterClockConfig( I2S5, &adc_mclk_cfg );
}

void start_adc( void ) {
    PRINTF( "start_adc\n\r" );



    // Bring up SAI
    SAI_Init( I2S5 );

    SAI_TransferRxCreateHandle( I2S5, &adc_sai_handle, adc_sai_cb, NULL );
    
    SAI_GetClassicI2SConfig( &adc_sai_rx_xcvr, kSAI_WordWidth32bits, kSAI_Stereo, kSAI_Channel0Mask );

    adc_sai_rx_xcvr.syncMode = kSAI_ModeAsync;
    adc_sai_rx_xcvr.masterSlave = kSAI_Master;
    adc_sai_rx_xcvr.serialData.dataWordNum = 8U;

    SAI_TransferRxSetConfig( I2S5, &adc_sai_handle, &adc_sai_rx_xcvr );
    SAI_RxSetBitClockRate( I2S5, 22579200, kSAI_SampleRate44100Hz, kSAI_WordWidth32bits, 8 );

    adc_mclk_cfg.mclkOutputEnable = true, 
    adc_mclk_cfg.mclkHz = 22579200;
    adc_mclk_cfg.mclkSourceClkHz = 22579200;
    SAI_SetMasterClockConfig( I2S5, &adc_mclk_cfg );

    adc_sai_xfer.data = (uint8_t*)adc_buf_0;
    adc_sai_xfer.dataSize = shared_audio_state->buffer_len * 8 * 4; // buffer_len * 8x32-bit samps
    SAI_TransferReceiveNonBlocking( I2S5, &adc_sai_handle, &adc_sai_xfer);

    PRINTF( "start_adc done\n\r" );
    // SDK_DelayAtLeastUs ( 500000, SDK_DEVICE_MAXIMUM_CPU_CLOCK_FREQUENCY );
    // pcm1865_print_debug( );
}

void stop_adc( void ) {
    // _adc_running = false;

    SAI_TransferAbortReceive( I2S5, &adc_sai_handle );

    SAI_RxReset( I2S5 );

    SAI_Deinit( I2S5 );
}

// Called within SAI Rx IRQ handler
static void adc_sai_cb( I2S_Type *base, sai_handle_t *handle, status_t status, void *userData ) {
    // PRINTF( "sai cb: %d\n\r", status );

    if( status == kStatus_SAI_RxError ) { 
        // PRINTF( "a_err\n\r" );
        shared_audio_state->adc_error_count++;
        return;
    }

    // Swap the back buffer
    if( shared_audio_state->adc_back_buf == 0 ) {
        shared_audio_state->adc_back_buf = 1;
        adc_sai_xfer.data = (uint8_t*)adc_buf_0;
    } else {
        shared_audio_state->adc_back_buf = 0;
        adc_sai_xfer.data = (uint8_t*)adc_buf_1;
    }
    adc_sai_xfer.dataSize = shared_audio_state->buffer_len * 8 * sizeof( int32_t ); // buffer_len * 8x32-bit samps

    // Start the next xfer cycle
    if( shared_audio_state->running ) {
        SAI_TransferReceiveNonBlocking( I2S5, &adc_sai_handle, &adc_sai_xfer);
    }

    // PRINTF ( "^" );

    // Let the main thread know there are new samples
    shared_audio_state->adc_has_samples = true;
}