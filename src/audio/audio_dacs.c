#include "stdlib.h"
#include "fsl_debug_console.h"
#include "fsl_sai_sdma.h"
#include "fsl_sai.h"

#include "pcm5122.h"
#include "audio_type.h"
#include "music.h"

#include "i2c_type.h"

// i2c i/f storage
#define DAC_HP_ADDR 0x4c
#define DAC_LR_ADDR 0x4e

// SDMA storage
static sdma_config_t dac_dma_cfg;
AT_NONCACHEABLE_SECTION_ALIGN( sdma_handle_t dac_dma_handle, 4 );
AT_NONCACHEABLE_SECTION_ALIGN( sai_sdma_handle_t dac_dma_tx_handle, 4 );
AT_NONCACHEABLE_SECTION_ALIGN( sdma_context_data_t dac_dma_context, 4 );

// SAI3 storage/utils
static sai_transceiver_t dac_sai_cfg;
static sai_master_clock_t dac_sai_mclk_cfg;
static sai_transfer_t xfer;

#define SAI_XFER_QUEUE_SIZE 2
#define BUFFER_LEN       4096U
#define BUFFER_SIZE      BUFFER_LEN * 2
#define BD_QUEUE_SIZE    2U
#define BUFFER_TOTAL_LEN ( BUFFER_SIZE * BD_QUEUE_SIZE )
AT_NONCACHEABLE_SECTION_ALIGN(uint32_t srcAddr[ BUFFER_TOTAL_LEN ], 4);
AT_NONCACHEABLE_SECTION_ALIGN(uint32_t destAddr[ BUFFER_TOTAL_LEN ], 4);
AT_NONCACHEABLE_SECTION_ALIGN(sdma_buffer_descriptor_t bd[ BD_QUEUE_SIZE ], 4);


static void dac_dma_callback( sdma_handle_t * handle, void * user_data, bool done, uint32_t buf_index ) {
    // PRINTF( "s\n\r" );
    SDMA_ConfigBufferDescriptor( 
        &bd[ buf_index ], 
        // (uint32_t)&srcAddr, 
        (uint32_t)DAC_LR_BUF_0,
        SAI_TxGetDataRegisterAddress( I2S3, handle->channel ),
        kSDMA_TransferSize2Bytes,
        BUFFER_LEN,
        false, 
        true, 
        (bool)buf_index,
        kSDMA_MemoryToPeripheral
    );
}

static uint32_t dac_sai_clk_freq( void ) {
    return (CLOCK_GetPllFreq(kCLOCK_AudioPll1Ctrl) / (CLOCK_GetRootPreDivider(kCLOCK_RootSai3)) /
 (CLOCK_GetRootPostDivider(kCLOCK_RootSai3)));
}

void init_dacs ( void ) {
    PRINTF ( "init_dacs\n\r" );
    i2c_pcm5122_write( DAC_HP_ADDR, PCM512x_POWER, PCM5122_POWER_OFF );

    // memcpy( &srcAddr, &music, BUFFER_TOTAL_LEN );
    memcpy( DAC_LR_BUF_0, &music, BUFFER_TOTAL_LEN );
}

void update_dac_config( void ) {
    PRINTF ( "update_dac_config\n\r" );

    char res;
    res = i2c_pcm5122_read( DAC_HP_ADDR, PCM512x_CLOCK_STATUS );
    PRINTF ( "CLK_STAT pre: 0x%x\n\r", res );
    i2c_pcm5122_write( DAC_HP_ADDR, PCM512x_POWER, PCM5122_POWER_RESUME );
    SDK_DelayAtLeastUs ( 100000, SDK_DEVICE_MAXIMUM_CPU_CLOCK_FREQUENCY );
    
    // res = i2c_pcm5122_read( DAC_HP_ADDR, PCM512x_CLOCK_STATUS );
    // PRINTF ( "CLK_STAT post: 0x%x\n\r", res );
}

void start_dacs( void ) {
    PRINTF ( "start_dacs\n\r" );

    // Set up DMA for shared dac data lines
    SDMA_GetDefaultConfig( &dac_dma_cfg );
    dac_dma_cfg.ratio = kSDMA_ARMClockFreq;

    SDMA_Init( SDMAARM3, &dac_dma_cfg );
    SDMA_CreateHandle( &dac_dma_handle, SDMAARM3, 1, &dac_dma_context );
    SDMA_SetChannelPriority( SDMAARM3, 1, 2 );
    dac_dma_handle.callback = &dac_dma_callback;

    SAI_Init( I2S3 );
   
    (void)memset( &dac_dma_tx_handle, 0, sizeof(&dac_dma_tx_handle));
    dac_dma_tx_handle.dmaHandle   = &dac_dma_handle;
    dac_dma_tx_handle.eventSource = 5;

    /* I2S mode configurations */
    SAI_GetClassicI2SConfig( &dac_sai_cfg, kSAI_WordWidth16bits, kSAI_Stereo, kSAI_Channel0Mask );
    dac_sai_cfg.bitClock.bclkSource = kSAI_BclkSourceMclkOption1;
    dac_sai_cfg.masterSlave         = kSAI_Master;

    /* set bit clock divider */
    SAI_TxSetBitClockRate( 
        I2S3, 
        dac_sai_clk_freq( ), 
        kSAI_SampleRate44100Hz, 
        kSAI_WordWidth16bits,
        2 
    );

    /* master clock configurations */
    dac_sai_mclk_cfg.mclkOutputEnable = true, dac_sai_mclk_cfg.mclkHz = dac_sai_clk_freq( );
    dac_sai_mclk_cfg.mclkSourceClkHz = dac_sai_clk_freq( );
    SAI_SetMasterClockConfig( I2S3, &dac_sai_mclk_cfg );

    SAI_TransferTxSetConfigSDMA( I2S3, &dac_dma_tx_handle, &dac_sai_cfg );

    /* Enable SAI interrupt to clear the FIFO error */
    EnableIRQ( I2S3_IRQn );
    SAI_TxEnableInterrupts( I2S3, kSAI_FIFOErrorInterruptEnable | kSAI_FIFORequestInterruptEnable );

    // xfer.dataSize = BUFFER_SIZE;
    // xfer.data = (uint8_t*)&srcAddr;

    // Create/Install BD Mem -> dma_handle
    SDMA_InstallBDMemory( &dac_dma_handle, bd, 2 );

    SDMA_ConfigBufferDescriptor( 
        &bd[ 0 ], 
        // (uint32_t)&srcAddr, 
        DAC_LR_BUF_0, 
        SAI_TxGetDataRegisterAddress( I2S3, dac_dma_handle.channel ),
        kSDMA_TransferSize2Bytes,
        BUFFER_LEN,
        false, 
        true, 
        false,
        kSDMA_MemoryToPeripheral
    );

    SDMA_ConfigBufferDescriptor( 
        &bd[ 1 ], 
        // (uint32_t)&srcAddr[ BUFFER_LEN ], 
        DAC_LR_BUF_1, 
        SAI_TxGetDataRegisterAddress( I2S3, dac_dma_handle.channel),
        kSDMA_TransferSize2Bytes,
        BUFFER_LEN,
        false, 
        true, 
        true,
        kSDMA_MemoryToPeripheral
    );

    /* Prepare sdma configure */
    sdma_transfer_config_t config = {0};
    SDMA_PrepareTransfer(
        &config, 
        // (uint32_t)xfer.data, 
        DAC_LR_BUF_0,
        SAI_TxGetDataRegisterAddress( I2S3, dac_dma_tx_handle.channel), 
        dac_dma_tx_handle.bytesPerFrame, 
        dac_dma_tx_handle.bytesPerFrame,
        (uint32_t)dac_dma_tx_handle.count * dac_dma_tx_handle.bytesPerFrame, 
        // xfer.dataSize,
        audio_buf_state->buffer_len,
        dac_dma_tx_handle.eventSource,
        kSDMA_PeripheralNormal,
        kSDMA_MemoryToPeripheral
    );

    SDMA_SubmitTransfer(dac_dma_tx_handle.dmaHandle, &config);
    SDMA_StartTransfer(dac_dma_tx_handle.dmaHandle);

    SAI_TxEnableDMA(I2S3, kSAI_FIFORequestDMAEnable, true);
    SAI_TxEnable(I2S3, true);
    /* Enable the channel FIFO */
    I2S3->TCR3 |= I2S_TCR3_TCE(dac_dma_tx_handle.channelMask);
}

void stop_dacs( void ) {

}

void refill_dac_buffers( void ) {
    // xfer.dataSize = BUFFER_SIZE;
    // xfer.data = (uint8_t*)&srcAddr;
    // SAI_TransferSendSDMA(I2S3, &dac_dma_tx_handle, &xfer);
}

void print_dac_debug( void ) {
    char stat = i2c_pcm5122_read( DAC_HP_ADDR, PCM512x_CLOCK_STATUS );
    char det_1 = i2c_pcm5122_read( DAC_HP_ADDR, PCM512x_RATE_DET_1 );
    char det_2 = i2c_pcm5122_read( DAC_HP_ADDR, PCM512x_RATE_DET_2 );
    char det_3 = i2c_pcm5122_read( DAC_HP_ADDR, PCM512x_RATE_DET_3 );
    char det_4 = i2c_pcm5122_read( DAC_HP_ADDR, PCM512x_RATE_DET_4 );

    PRINTF ( "DAC status - clk:0x%x, det:0x%x 0x%x 0x%x 0x%x \n\r", stat, det_1, det_2, det_3, det_4 );
}