#include "fsl_debug_console.h"
#include "fsl_sai_sdma.h"
#include "fsl_sai.h"

#include "pcm5122.h"
#include "audio_type.h"
#include "music.h"

#include "i2c_type.h"

// void init_sdma2( void );

// static i2c_master_transfer_t dac_hp_i2c_xfer;
// static i2c_master_transfer_t dac_lr_i2c_xfer;
// uint8_t dac_i2c_tx_buf[ 8 ];
// uint8_t dac_i2c_rx_buf[ 8 ];

// static sdma_config_t dac_dma_cfg;
// AT_NONCACHEABLE_SECTION_ALIGN( sdma_handle_t dac_dma_handle, 4 );
// AT_NONCACHEABLE_SECTION_ALIGN( sai_sdma_handle_t dac_dma_tx_handle, 4 );
// AT_NONCACHEABLE_SECTION_ALIGN( sdma_context_data_t dac_dma_context, 4 );
// AT_NONCACHEABLE_SECTION_ALIGN( uint32_t srcAddr[ BUFFER_TOTAL_LEN ], 4 );
// AT_NONCACHEABLE_SECTION_ALIGN( uint32_t destAddr[ BUFFER_TOTAL_LEN ], 4 );

// /* SDMA buffer descriptor */
// AT_NONCACHEABLE_SECTION_ALIGN(sdma_buffer_descriptor_t bd[BD_QUEUE_SIZE], 4);

// static sai_master_clock_t dac_sai_mclk_cfg;

// // #define DEMO_SAI              ( I2S3 )
// // #define DEMO_IRQn               I2S3_IRQn
// // #define DEMO_SAI_MASTER_SLAVE kSAI_Master
// #define DEMO_SAI_CLK_FREQ                                                                  \
//     (CLOCK_GetPllFreq(kCLOCK_AudioPll1Ctrl) / (CLOCK_GetRootPreDivider(kCLOCK_RootSai3)) / \
//      (CLOCK_GetRootPostDivider(kCLOCK_RootSai3)))


// // #define EXAMPLE_DMA             SDMAARM2
// // #define EXAMPLE_CHANNEL         (1)
// // #define SAI_TX_SOURCE           (5)
// /*set Bclk source to Mclk clock*/
// // #define DEMO_SAI_CLOCK_SOURCE   (1U)
// // #define DEMO_AUDIO_MASTER_CLOCK DEMO_SAI_CLK_FREQ
// // #define SDMA_FREQ_EQUALS_ARM    (1U)
// // #define OVER_SAMPLE_RATE (384U)
// /* demo audio sample rate */
// // #define DEMO_AUDIO_SAMPLE_RATE ( kSAI_SampleRate16KHz )
// /* demo audio master clock */

// // #define DEMO_AUDIO_MASTER_CLOCK DEMO_SAI_CLK_FREQ
// /* demo audio data channel */
// // #define DEMO_AUDIO_DATA_CHANNEL (2U)
// /* demo audio bit width */
// // #define DEMO_AUDIO_BIT_WIDTH kSAI_WordWidth16bits

// // void BOARD_MASTER_CLOCK_CONFIG( void );

// // sai_sdma_callback_t
// static void dac_sai_dma_callback ( 
//     I2S_Type *base, 
//     sai_sdma_handle_t *handle, 
//     status_t status, 
//     void *userData 
// );

// void init_dacs ( void ) {
//     // DAC #1
//     // Prep the HP DAC transfer state
//     memset( &dac_hp_i2c_xfer, 0, sizeof( dac_hp_i2c_xfer ));
//     dac_hp_i2c_xfer.slaveAddress   = 0x4cU;
//     dac_hp_i2c_xfer.direction      = kI2C_Write;
//     dac_hp_i2c_xfer.subaddress     = (uint32_t)NULL;
//     dac_hp_i2c_xfer.subaddressSize = 1;
//     dac_hp_i2c_xfer.data           = dac_i2c_tx_buf;
//     dac_hp_i2c_xfer.dataSize       = 1;
//     dac_hp_i2c_xfer.flags          = kI2C_TransferDefaultFlag;

//     // DAC #2
//     // Prep the LR DAC transfer state
//     memset( &dac_lr_i2c_xfer, 0, sizeof( dac_lr_i2c_xfer ));
//     dac_lr_i2c_xfer.slaveAddress   = 0x4eU;
//     dac_lr_i2c_xfer.direction      = kI2C_Write;
//     dac_lr_i2c_xfer.subaddress     = (uint32_t)NULL;
//     dac_lr_i2c_xfer.subaddressSize = 1;
//     dac_lr_i2c_xfer.data           = dac_i2c_tx_buf;
//     dac_lr_i2c_xfer.dataSize       = 1;
//     dac_lr_i2c_xfer.flags          = kI2C_TransferDefaultFlag;
// }

// void update_dac_config( void ) {
//     // Set SAI format
//     dac_hp_i2c_xfer.subaddress = PCM512x_I2S_1;
//     dac_i2c_tx_buf[ 0 ] = PCM5122_I2S_FORMAT_16_TDM;
//     i2c_write( &dac_hp_i2c_xfer );
//     // Set TDM slot
//     dac_hp_i2c_xfer.subaddress = PCM512x_I2S_2;
//     dac_i2c_tx_buf[ 0 ] = PCM5122_I2S_FORMAT_TDM_SLOT_0;
//     i2c_write( &dac_hp_i2c_xfer );
//     // Set BCLK ratio
    
//     // Exit STBY
//     dac_hp_i2c_xfer.subaddress = PCM512x_POWER;
//     dac_i2c_tx_buf[ 0 ] = PCM5122_POWER_RESUME;
//     i2c_write( &dac_hp_i2c_xfer );

    

//     // Set SAI format
//     dac_lr_i2c_xfer.subaddress = PCM512x_I2S_1;
//     dac_i2c_tx_buf[ 0 ] = PCM5122_I2S_FORMAT_16_TDM;
//     i2c_write( &dac_lr_i2c_xfer );
//     // Set TDM slot
//     dac_lr_i2c_xfer.subaddress = PCM512x_I2S_2;
//     dac_i2c_tx_buf[ 0 ] = PCM5122_I2S_FORMAT_TDM_SLOT_16;
//     i2c_write( &dac_lr_i2c_xfer );
//     // Set BCLK ratio

//     // Exit STBY
//     dac_lr_i2c_xfer.subaddress = PCM512x_POWER;
//     dac_i2c_tx_buf[ 0 ] = PCM5122_POWER_RESUME;
//     i2c_write( &dac_lr_i2c_xfer );
// }

// void start_dacs( void ) {
//     // Set up DMA for shared dac data lines
//     SDMA_GetDefaultConfig( &dac_dma_cfg );
//     dac_dma_cfg.ratio = kSDMA_ARMClockFreq;

//     SDMA_Init( SDMAARM3, &dac_dma_cfg );
//     SDMA_CreateHandle( &dac_dma_handle, SDMAARM3, 1, &dac_dma_context );
//     SDMA_SetChannelPriority( SDMAARM3, 1, 2 );

//     SAI_Init( I2S3 );
//     SAI_TransferTxCreateHandleSDMA( 
//         I2S3, 
//         &dac_dma_tx_handle, 
//         dac_sai_dma_callback, 
//         NULL, 
//         &dac_dma_handle, 
//         5 
//     );

//     /* I2S mode configurations */
//     sai_transceiver_t dac_sai_cfg;
//     // SAI_GetClassicI2SConfig( &dac_sai_cfg, kSAI_WordWidth16bits, kSAI_Stereo, kSAI_Channel0Mask );
//     // dac_sai_cfg.bitClock.bclkSource = (sai_bclk_source_t)DEMO_SAI_CLOCK_SOURCE;
//     // dac_sai_cfg.masterSlave         = kSAI_Master;
//     SAI_GetTDMConfig( 
//         &dac_sai_cfg,
//         kSAI_FrameSyncLenPerWordWidth,
//         kSAI_WordWidth16bits,
//         4,
//         kSAI_Channel0Mask
//     );
//     dac_sai_cfg.bitClock.bclkSource = kSAI_BclkSourceMclkOption1;
//     dac_sai_cfg.masterSlave         = kSAI_Master;

//     SAI_TransferTxSetConfigSDMA( I2S3, &dac_dma_tx_handle, &dac_sai_cfg );

//     /* set bit clock divider */
//     SAI_TxSetBitClockRate( 
//         I2S3, 
//         DEMO_SAI_CLK_FREQ, 
//         kSAI_SampleRate44100Hz, 
//         kSAI_WordWidth16bits,
//         2 
//     );

//     /* master clock configurations */
//     dac_sai_mclk_cfg.mclkOutputEnable = true;
//     dac_sai_mclk_cfg.mclkHz = DEMO_SAI_CLK_FREQ;
//     dac_sai_mclk_cfg.mclkSourceClkHz = DEMO_SAI_CLK_FREQ;
//     SAI_SetMasterClockConfig( I2S3, &dac_sai_mclk_cfg );

//     /* Enable SAI interrupt to clear the FIFO error */
//     EnableIRQ( I2S3_IRQn );
//     SAI_TxEnableInterrupts( I2S3, kSAI_FIFOErrorInterruptEnable );
// }

// void stop_dacs( void ) {

// }














// void activate_pcm5122 ( void ) {
//     // Set SAI format
//     dac_hp_i2c_xfer.subaddress = PCM512x_I2S_1;
//     dac_i2c_tx_buf[ 0 ] = PCM5122_I2S_FORMAT_16_TDM;
//     i2c_write( &dac_hp_i2c_xfer );
//     // Set TDM slot
//     dac_hp_i2c_xfer.subaddress = PCM512x_I2S_2;
//     dac_i2c_tx_buf[ 0 ] = PCM5122_I2S_FORMAT_TDM_SLOT_0;
//     i2c_write( &dac_hp_i2c_xfer );
//     // Set BCLK ratio
    
//     // Exit STBY
//     dac_hp_i2c_xfer.subaddress = PCM512x_POWER;
//     dac_i2c_tx_buf[ 0 ] = PCM5122_POWER_RESUME;
//     i2c_write( &dac_hp_i2c_xfer );

    

//     // Set SAI format
//     dac_lr_i2c_xfer.subaddress = PCM512x_I2S_1;
//     dac_i2c_tx_buf[ 0 ] = PCM5122_I2S_FORMAT_16_TDM;
//     i2c_write( &dac_lr_i2c_xfer );
//     // Set TDM slot
//     dac_lr_i2c_xfer.subaddress = PCM512x_I2S_2;
//     dac_i2c_tx_buf[ 0 ] = PCM5122_I2S_FORMAT_TDM_SLOT_16;
//     i2c_write( &dac_lr_i2c_xfer );
//     // Set BCLK ratio

//     // Exit STBY
//     dac_lr_i2c_xfer.subaddress = PCM512x_POWER;
//     dac_i2c_tx_buf[ 0 ] = PCM5122_POWER_RESUME;
//     i2c_write( &dac_lr_i2c_xfer );

//     init_sdma2( );
// }


// static void dac_sai_dma_callback ( 
//     I2S_Type *base, 
//     sai_sdma_handle_t *handle, 
//     status_t status, 
//     void *userData 
// ) {
//     audio_out_cycle_done = true;
// }




// void init_sdma2( void ) {

//     sdma_config_t dac_dma_cfg;
//     SDMA_GetDefaultConfig( &dac_dma_cfg );
//     dac_dma_cfg.ratio = kSDMA_ARMClockFreq;

//     SDMA_Init( SDMAARM3, &dac_dma_cfg );
//     SDMA_CreateHandle( &dac_dma_handle, SDMAARM3, 1, &dac_dma_context );
//     SDMA_SetChannelPriority( SDMAARM3, 1, 2 );

    
//     // SDMA_Init(EXAMPLE_DMA, &userConfig);
//     // SDMA_CreateHandle(&g_sdma_Handle, EXAMPLE_DMA, EXAMPLE_CHANNEL, &context);
//     // SDMA_SetCallback(&g_sdma_Handle, sdma_Callback, NULL);

//     /* Install buffer descritptor list to handle */
//     SDMA_InstallBDMemory( &dac_dma_handle, bd, 2 );

//     // Set up a double buffer for ping-pong operation
//     SDMA_ConfigBufferDescriptor(
//         &bd[ 0 ], 
//         (uint32_t)&srcAddr[ 0 ], 
//         (uint32_t)&destAddr[ 0 ],
//         kSDMA_TransferSize4Bytes, 
//         sizeof(uint32_t) * BUFFER_LEN, 
//         false, 
//         true, 
//         false,
//         kSDMA_MemoryToPeripheral
//     );
//     /* Configure the last buffer descriptor, the last descriptor shall be last one and can generate interrupt */
//     SDMA_ConfigBufferDescriptor(
//         &bd[ 1 ], 
//         (uint32_t)&srcAddr[ BUFFER_LEN ], 
//         (uint32_t)&destAddr[ BUFFER_LEN ], // Make SAI3
//         kSDMA_TransferSize4Bytes, 
//         sizeof(uint32_t) * BUFFER_LEN, 
//         true, 
//         true, 
//         true,
//         kSDMA_MemoryToPeripheral
//     );

//     /* Prepare transfer */
//     // SDMA_PrepareTransfer(&transferConfig, (uint32_t)srcAddr, (uint32_t)destAddr, sizeof(uint32_t), sizeof(uint32_t),
//     //                      sizeof(uint32_t), BUFFER_LEN * sizeof(uint32_t), 0U, kSDMA_PeripheralTypeMemory,
//     //                      kSDMA_MemoryToMemory);

//     // /* Submit the transfer contents into SDMA core */
//     // SDMA_SubmitTransfer(&g_sdma_Handle, &transferConfig);

//     // /* Set channel priority, or the channel cannot run */
//     // SDMA_SetChannelPriority(EXAMPLE_DMA, EXAMPLE_CHANNEL, 2U);

//     // /* Start transfer */
//     // SDMA_StartTransfer(&g_sdma_Handle);

//     /* SAI init */
//     SAI_Init( I2S3 );
//     SAI_TransferTxCreateHandleSDMA( 
//         I2S3, 
//         &dac_dma_tx_handle, 
//         dac_sai_dma_callback, 
//         NULL, 
//         &dac_dma_handle, 
//         5 
//     );

//     /* I2S mode configurations */
//     sai_transceiver_t dac_sai_cfg;
//     // SAI_GetClassicI2SConfig( &dac_sai_cfg, kSAI_WordWidth16bits, kSAI_Stereo, kSAI_Channel0Mask );
//     // dac_sai_cfg.bitClock.bclkSource = (sai_bclk_source_t)DEMO_SAI_CLOCK_SOURCE;
//     // dac_sai_cfg.masterSlave         = kSAI_Master;
//     SAI_GetTDMConfig( 
//         &dac_sai_cfg,
//         kSAI_FrameSyncLenPerWordWidth,
//         kSAI_WordWidth16bits,
//         4,
//         kSAI_Channel0Mask
//     );
//     dac_sai_cfg.bitClock.bclkSource = kSAI_BclkSourceMclkOption1;
//     dac_sai_cfg.masterSlave         = kSAI_Master;

//     SAI_TransferTxSetConfigSDMA( I2S3, &dac_dma_tx_handle, &dac_sai_cfg );

//     /* set bit clock divider */
//     SAI_TxSetBitClockRate( 
//         I2S3, 
//         DEMO_SAI_CLK_FREQ, 
//         kSAI_SampleRate44100Hz, 
//         kSAI_WordWidth16bits,
//         2 
//     );

//     /* master clock configurations */
//     dac_sai_mclk_cfg.mclkOutputEnable = true;
//     dac_sai_mclk_cfg.mclkHz = DEMO_SAI_CLK_FREQ;
//     dac_sai_mclk_cfg.mclkSourceClkHz = DEMO_SAI_CLK_FREQ;
//     SAI_SetMasterClockConfig( I2S3, &dac_sai_mclk_cfg );

//     /* Enable SAI interrupt to clear the FIFO error */
//     EnableIRQ( I2S3_IRQn );
//     SAI_TxEnableInterrupts( I2S3, kSAI_FIFOErrorInterruptEnable );
// }

// void send_audio_buffer ( void ) {
//     sai_transfer_t xfer;
//     uint32_t temp           = 0;
//     temp          = (uint32_t)music;
//     xfer.data     = (uint8_t *)temp;
//     xfer.dataSize = MUSIC_LEN;
//     SAI_TransferSendSDMA( I2S3, &dac_dma_tx_handle, &xfer );
// }