#include "fsl_debug_console.h"
#include "fsl_sai_sdma.h"
#include "fsl_sai.h"

#include "pin_mux.h"
#include "fsl_common.h"
#include "fsl_iomuxc.h"

#include "pcm5122.h"
#include "shared_mem.h"
#include "audio_type.h"
#include "clock_type.h"

#include "i2c_type.h"

#include "music.h"

#define ZDJ_SAI3_ROOTCLK_HZ (361267197 / (ZDJ_PLL2_PRE_DIV * ZDJ_PLL2_POST_DIV)) + 1
#define ZDJ_SAI3_SYSCLK_HZ 11289600

static sai_handle_t dac_sai_handle;
static sai_transceiver_t dac_sai_tx_xcvr;
static sai_transfer_t dac_sai_xfer;
static sai_master_clock_t dac_mclk_cfg;
static void dac_sai_cb( I2S_Type *base, sai_handle_t *handle, status_t status, void *userData );

// static bool _dac_running;
// static bool _dac_needs_samples;
// static uint64_t _dac_cycle_count = 0;

void init_dac( void ) {

    SAI_Deinit( I2S3 );
    pcm5122_reset( );

    IOMUXC_SetPinMux( IOMUXC_SAI3_MCLK_SAI3_MCLK, 0U );
    IOMUXC_SetPinConfig( 
        IOMUXC_SAI3_MCLK_SAI3_MCLK, 
        IOMUXC_SW_PAD_CTL_PAD_DSE( 0U ) |
        IOMUXC_SW_PAD_CTL_PAD_FSEL( 0U ) |
        IOMUXC_SW_PAD_CTL_PAD_HYS_MASK
    );
    IOMUXC_SetPinMux( IOMUXC_SAI3_TXC_SAI3_TX_BCLK, 0U );
    IOMUXC_SetPinConfig( 
        IOMUXC_SAI3_TXC_SAI3_TX_BCLK, 
        IOMUXC_SW_PAD_CTL_PAD_DSE( 0U ) |
        IOMUXC_SW_PAD_CTL_PAD_FSEL( 0U ) |
        IOMUXC_SW_PAD_CTL_PAD_HYS_MASK
    );
    IOMUXC_SetPinMux( IOMUXC_SAI3_TXD_SAI3_TX_DATA0, 0U );
    IOMUXC_SetPinConfig( 
        IOMUXC_SAI3_TXD_SAI3_TX_DATA0, 
        IOMUXC_SW_PAD_CTL_PAD_DSE( 0U ) |
        IOMUXC_SW_PAD_CTL_PAD_FSEL( 0U ) |
        IOMUXC_SW_PAD_CTL_PAD_HYS_MASK
    );
    IOMUXC_SetPinMux( IOMUXC_SAI3_TXFS_SAI3_TX_SYNC, 0U );
    IOMUXC_SetPinConfig( 
        IOMUXC_SAI3_TXFS_SAI3_TX_SYNC, 
        IOMUXC_SW_PAD_CTL_PAD_DSE( 0U ) | 
        IOMUXC_SW_PAD_CTL_PAD_FSEL( 0U ) |
        IOMUXC_SW_PAD_CTL_PAD_HYS_MASK
    );
}

void start_dac( void ) {
    PRINTF( "start_dac\n\r" );

    // _dac_running = true;

    SAI_Init( I2S3 );

    SAI_TransferTxCreateHandle( I2S3, &dac_sai_handle, dac_sai_cb, NULL );

    SAI_GetTDMConfig( 
        &dac_sai_tx_xcvr,
        kSAI_FrameSyncLenPerWordWidth,
        kSAI_WordWidth32bits,
        4,
        kSAI_Channel0Mask
    );
    dac_sai_tx_xcvr.syncMode = kSAI_ModeAsync;
    dac_sai_tx_xcvr.masterSlave = kSAI_Master;

    SAI_TransferTxSetConfig( I2S3, &dac_sai_handle, &dac_sai_tx_xcvr );

    SAI_TxSetBitClockRate( I2S3, ZDJ_SAI3_ROOTCLK_HZ, kSAI_SampleRate44100Hz, kSAI_WordWidth32bits, 4 );

    dac_mclk_cfg.mclkOutputEnable = true, 
    dac_mclk_cfg.mclkSourceClkHz = ZDJ_SAI3_ROOTCLK_HZ;
    dac_mclk_cfg.mclkHz = ZDJ_SAI3_SYSCLK_HZ;
    // PRINTF( "Clock div: %d %d div:%d\n\r", ZDJ_SAI3_ROOTCLK_HZ, ZDJ_SAI3_SYSCLK_HZ, ZDJ_SAI3_ROOTCLK_HZ/ZDJ_SAI3_SYSCLK_HZ );
    SAI_SetMasterClockConfig( I2S3, &dac_mclk_cfg );

    dac_sai_xfer.data = (uint8_t*)dac_buf_0;
    // dac_sai_xfer.dataSize = m7_audio_state.buffer_len * 4 * sizeof(int32_t); // buffer_len * 4 32-bit
    dac_sai_xfer.dataSize = shared_audio_state->buffer_len * 4 * sizeof(int32_t); // buffer_len * 4 32-bit
    // dac_sai_xfer.dataSize = 256 * 4 * sizeof(int32_t); 
    SAI_TransferSendNonBlocking( I2S3, &dac_sai_handle, &dac_sai_xfer);
     
    // PRINTF( "start_dac done: 0x%x\n\r", I2S3->MCR );

    // pcm5122_print_debug( );
    // PRINTF( "\n\r" );
}

void stop_dac( void ) {

    // _dac_running = false;

    SAI_TransferAbortSend( I2S3, &dac_sai_handle );

    SAI_TxReset( I2S3 );

    SAI_Deinit( I2S3 );

}

// Called within SAI Tx IRQ handler
static void dac_sai_cb( I2S_Type *base, sai_handle_t *handle, status_t status, void *userData ) {
    // PRINTF( "dac sai cb: %d\n\r", status );
    if( status == kStatus_SAI_TxError ) { 
        // PRINTF( "\n\re\n\r" );
        shared_audio_state->dac_error_count++;
        return;
    }

    // // Swap the back buffer
    if( shared_audio_state->dac_back_buf == 0 ) {
        shared_audio_state->dac_back_buf = 1;
        dac_sai_xfer.data = (uint8_t*)dac_buf_0;
    } else {
        shared_audio_state->dac_back_buf = 0;
        dac_sai_xfer.data = (uint8_t*)dac_buf_1;
    }
    dac_sai_xfer.dataSize = shared_audio_state->buffer_len * 4 * sizeof( int32_t ); // buffer_len * 4x32-bit samps

    // // Start the next xfer cycle
    if( shared_audio_state->running ) {
        SAI_TransferSendNonBlocking( I2S3, &dac_sai_handle, &dac_sai_xfer);
    }

    // Let the main thread know we need new samples
    shared_audio_state->dac_needs_samples = true;
}