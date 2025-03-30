#include <stdint.h>
#include <stdio.h>

#include "RTE_Device.h"
#include "fsl_debug_console.h"
// #include "fsl_ecspi_cmsis.h"
#include "fsl_ecspi_sdma.h"
#include "fsl_gpio.h"
#include "fsl_iomuxc.h"

#include "display_type.h"
#include "ssd1322.h"


// clang-format off

static uint32_t bitmap_err[ 3*9 ] = {
    0xFF00FF00, 0x0000FF00, 0xFF000000,
    0x00FF0000, 0x000000FF, 0x00000000,
    0xFF00FF00, 0x0000FF00, 0xFF000000,
    0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000,
    0x0000FFFF, 0xFFFFFF00, 0x00000000,
    0x00FF0000, 0x000000FF, 0x00000000
};

static uint32_t bitmap_logo[ 6*21 ] = {
    0x00000000, 0x00000000, 0x00000000, 0x0099FF00, 0x000099FF, 0x99000000,
    0x00000000, 0x000000FF, 0xFFFF9900, 0x00FFFFFF, 0x0000FFFF, 0xFF000000,
    0x00000000, 0x00FFFFFF, 0xFFFFFF00, 0x00FFFFFF, 0x0000FFFF, 0xFF000000,
    0x00000099, 0xFFFFFFFF, 0xFFFF9900, 0x00FFFFFF, 0x0000FFFF, 0xFF000000,
    0x000099FF, 0xFFFFFF99, 0x00000000, 0x00FFFFFF, 0x0000FFFF, 0xFF000000,
    0x0000FFFF, 0xFFFF0000, 0x00000000, 0x00FFFF99, 0x0000FFFF, 0xFF000000,
    0x00FFFFFF, 0xFF000000, 0x99FF0000, 0x00FFFF99, 0x0000FFFF, 0xFF000000,
    0x00FFFFFF, 0x000000FF, 0xFFFFFF00, 0x99FFFF99, 0x0000FFFF, 0x99000000,
    0x99FFFF99, 0x0000FFFF, 0xFFFF9900, 0x99FFFF99, 0x0000FFFF, 0x99000000,
    0xFFFFFF00, 0x0099FFFF, 0xFF000000, 0x99FFFF00, 0x0000FFFF, 0x99000000,
    0xFFFFFF00, 0x00FFFFFF, 0x00000000, 0x99FFFF00, 0x0099FFFF, 0x99000000,
    0xFFFFFF00, 0x00FFFFFF, 0x00000000, 0xFFFFFF00, 0x0099FFFF, 0x00000000,
    0xFFFFFF00, 0x0099FFFF, 0xFF000000, 0xFFFFFF00, 0x00FFFFFF, 0x00000000,
    0xFFFFFF00, 0x0000FFFF, 0xFFFFFFFF, 0xFFFFFF00, 0x00FFFFFF, 0x00000000,
    0x00FFFFFF, 0x000099FF, 0xFFFFFFFF, 0xFFFF0000, 0x00FFFFFF, 0x00000000,
    0x00FFFFFF, 0x99000000, 0xFFFFFFFF, 0x99000000, 0xFFFFFF99, 0x00000000,
    0x0000FFFF, 0xFF990000, 0x00000000, 0x000000FF, 0xFFFFFF00, 0x00000000,
    0x0000FFFF, 0xFFFFFF00, 0x00000000, 0x0099FFFF, 0xFFFF0000, 0x00000000,
    0x000000FF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFF000000, 0x00000000,
    0x00000000, 0x99FFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000000, 0x00000000,
    0x00000000, 0x000099FF, 0xFFFFFFFF, 0xFFFF0000, 0x00000000, 0x00000000
};

static uint32_t bitmap_drive[ 4*13 ] = {
    0x00000000, 0x000000FF, 0x00000000, 0x00000000,
    0x00000000, 0x0000FF00, 0xFF000000, 0x00000000,
    0x00000000, 0x00FF0000, 0x00FF0000, 0x00000000,
    0x0000FF00, 0xFF0000FF, 0x0000FF00, 0x00000000,
    0x00FF00FF, 0x00000000, 0x000000FF, 0x00000000,
    0xFF000000, 0xFF000000, 0x00FF0000, 0xFF000000,
    0x00000000, 0x00FF0000, 0x000000FF, 0x00000000,
    0x00000000, 0x0000FF00, 0x0000FF00, 0x00000000,
    0x00000000, 0x000000FF, 0x00FF0000, 0x00000000,
    0x00000000, 0x00000000, 0xFF000000, 0x00000000,
    0x00000000, 0x00000000, 0x00FF0000, 0x00000000,
    0x00000000, 0x00000000, 0xFF000000, 0x00000000,
    0x00000000, 0x000000FF, 0x00000000, 0x00000000
};

static uint32_t bitmap_dev[ 4*7 ] = {
    0x0000FF00, 0x00000000, 0x0000FF00, 0x00000000,
    0x00FF0000, 0x00000000, 0x000000FF, 0x00000000,
    0x00FF0000, 0x00000000, 0x000000FF, 0x00000000,
    0xFF000000, 0x00000000, 0x00000000, 0xFF000000,
    0x00FF0000, 0xFF00FF00, 0xFF0000FF, 0x00000000,
    0x00FF0000, 0x00000000, 0x000000FF, 0x00000000,
    0x0000FF00, 0x00000000, 0x0000FF00, 0x00000000
};

static uint32_t bitmap_term[ 2*5 ] = {
    0xFF000000, 0x00000000,
    0x00FF0000, 0x00000000,
    0x0000FF00, 0x00000000,
    0x00FF0000, 0x00000000,
    0xFF000000, 0xFFFFFF00
};

// clang-format on

#define ECSPI_TRANSFER_BAUDRATE 30000000U
// #define ECSPI_TRANSFER_BAUDRATE 1000000U
#define ECSPI_CLK_FREQ                                                                                 \
    ( CLOCK_GetPllFreq ( kCLOCK_SystemPll1Ctrl ) / ( CLOCK_GetRootPreDivider ( kCLOCK_RootEcspi2 ) ) / \
      ( CLOCK_GetRootPostDivider ( kCLOCK_RootEcspi2 ) ) )

// #define BITS_PER_PIXEL   8
// #define BUF_DATA_BITS    32
// #define PIXELS_PER_INDEX BUF_DATA_BITS / BITS_PER_PIXEL
// #define BUF_COUNT        SSD1322_PIXELCOUNT / 4
// #define BUF_BYTES        BUF_COUNT * 4

AT_NONCACHEABLE_SECTION_ALIGN_INIT(ecspi_sdma_handle_t ecspi_sdma_handle, 4) = {0};
AT_NONCACHEABLE_SECTION_ALIGN(sdma_handle_t dma_spi_tx_handle, 4) = {0};
AT_NONCACHEABLE_SECTION_ALIGN(sdma_handle_t dma_spi_rx_handle, 4) = {0};
AT_NONCACHEABLE_SECTION_ALIGN(sdma_context_data_t dma_spi_context, 4) = {0};
void ecspi_sdma_callback( ECSPI_Type *base, ecspi_sdma_handle_t *handle, status_t status, void *userData ) {
    PRINTF( "dcb\n\r" );
}

uint32_t spi_tx_data [ SSD1322_PIXELCOUNT / 4 ] = { 0 };
uint32_t spi_rx_data [ SSD1322_PIXELCOUNT / 4 ] = { 0 };
// ecspi_master_handle_t *spi_handle;


// ecspi_sdma_handle_t *ecspi_sdma_handle;
// sdma_handle_t *dma_tx_handle;
// sdma_handle_t *dma_rx_handle;
// sdma_context_data_t * dma_context;


// #define DRIVER_MASTER_SPI          Driver_SPI2
// #define DRIVER_MASTER_SPI_DMA_BASE SDMAARM1
// #define EXAMPLE_MASTER_SPI_BASE    ECSPI2
// #define TRANSFER_SIZE     SSD1322_PIXELCOUNT
// #define TRANSFER_BAUDRATE 8000000U

// AT_NONCACHEABLE_SECTION_ALIGN_INIT( uint32_t spi_tx_data [ SSD1322_PIXELCOUNT / 4 ], 4) = { 0 };
// AT_NONCACHEABLE_SECTION_ALIGN_INIT( uint32_t spi_rx_data [ SSD1322_PIXELCOUNT / 4 ], 4) = { 0 };

uint32_t *a_core_pixel_buffer;

void _clear_spi_data ( void );
uint32_t ECSPI2_GetFreq( void );
void _spi_callback ( uint32_t event );

void init_display ( void )
{
    // Grab a reference to the shared (M7+A53) audio/video buffer.
    // See zero kernel 'drift-a106.dtsi' reserved-memory section.
    a_core_pixel_buffer = ( uint32_t * )0x55a31000;

    gpio_pin_config_t config = { kGPIO_DigitalOutput, 0, kGPIO_NoIntmode };

    // Display 15V PSU enable
    IOMUXC_SetPinMux ( IOMUXC_GPIO1_IO05_GPIO1_IO05, 0U );
    IOMUXC_SetPinConfig ( IOMUXC_GPIO1_IO05_GPIO1_IO05,
                          IOMUXC_SW_PAD_CTL_PAD_PUE ( 0U ) | IOMUXC_SW_PAD_CTL_PAD_PE ( 1U ) );
    GPIO_PinInit ( GPIO1, GPIO_PIN_DISPLAY_61093_EN, &config );
    // Display Data/Command line enable
    IOMUXC_SetPinMux ( IOMUXC_GPIO1_IO11_GPIO1_IO11, 0U );
    GPIO_PinInit ( GPIO1, GPIO_PIN_DISPLAY_DAT_CMD, &config );
    // Display Reset line enable
    IOMUXC_SetPinMux ( IOMUXC_GPIO1_IO14_GPIO1_IO14, 0U );
    GPIO_PinInit ( GPIO1, GPIO_PIN_DISPLAY_61093_RST, &config );


    // Init SPI for reset seqeunce
    ecspi_master_config_t *spi_config = malloc ( sizeof ( ecspi_master_config_t ) );
    ECSPI_MasterGetDefaultConfig ( spi_config );
    spi_config->baudRate_Bps   = ECSPI_TRANSFER_BAUDRATE;
    spi_config->enableLoopback = false;
    spi_config->burstLength    = 8;
    ECSPI_MasterInit ( ECSPI2, spi_config, ECSPI_CLK_FREQ );

    // OLD CMSIS driver -- deprecated
    // DRIVER_MASTER_SPI.Initialize( _spi_callback );
    // DRIVER_MASTER_SPI.PowerControl( ARM_POWER_FULL );
    // DRIVER_MASTER_SPI.Control( ARM_SPI_MODE_MASTER, TRANSFER_BAUDRATE );
    // DRIVER_MASTER_SPI.Control( ARM_SPI_DATA_BITS(8U), 0 );

    // /* Init the SDMA module */
    // sdma_config_t sdmaConfig;
    // SDMA_GetDefaultConfig(&sdmaConfig );
    // sdmaConfig.ratio = kSDMA_ARMClockFreq;
    // SDMA_Init( SDMAARM1, &sdmaConfig );

    // SDMA_CreateHandle (&dma_spi_tx_handle, SDMAARM1, 2, &dma_spi_context );
    // SDMA_SetChannelPriority ( SDMAARM1, 1, 4 );
    // dma_spi_tx_handle.eventSource = 3;

    // SDMA_CreateHandle ( &dma_spi_rx_handle, SDMAARM1, 3, &dma_spi_context );
    // SDMA_SetChannelPriority ( SDMAARM1, 2, 3 );
    // dma_spi_rx_handle.eventSource = 2;

    // ECSPI_MasterTransferCreateHandleSDMA ( 
    //     ECSPI2, 
    //     &ecspi_sdma_handle,
    //     ecspi_sdma_callback, // No callback
    //     NULL,        // No user data for callback
    //     &dma_spi_tx_handle, &dma_spi_rx_handle,
    //     3, // ECSPI2 Tx Event
    //     2, // ECSPI2 Rx Event
    //     1, // tx_chan
    //     2  // rx_chan
    // );

    // Run panel reset sequence.
    reset_display ( );

    // Re-init SPI for SDMA mode for pixel data transfer

    // Set SSD1322 to writeram mode, so no further commands will be needed.
    send_display_command ( SSD1322_WRITERAM );
    GPIO_PinWrite ( GPIO1, GPIO_PIN_DISPLAY_DAT_CMD, 1 ); // Dat/CMD to data
    
    // Init SPI for sending pixels
    ecspi_master_config_t *spi_data_config = malloc ( sizeof ( ecspi_master_config_t ) );
    ECSPI_MasterGetDefaultConfig ( spi_data_config );
    spi_data_config->baudRate_Bps   = ECSPI_TRANSFER_BAUDRATE;
    spi_data_config->enableLoopback = false;
    spi_data_config->burstLength    = 32;
    ECSPI_MasterInit ( ECSPI2, spi_data_config, ECSPI_CLK_FREQ );

    _clear_spi_data( );
}

void _clear_spi_data ( void )
{
    // for ( int i = 0; i < SSD1322_PIXELCOUNT / 4; i++ ) { spi_tx_data [ i ] = 0; }
    for ( int i = 0; i < SSD1322_PIXELCOUNT / 4; i++ ) { a_core_pixel_buffer [ i ] = 0; }
}

void draw_boot_screen ( void )
{
    _clear_spi_data( );

    int word_width = 32;
    int start_row  = 20;
    int start_word = 12;
    // Copy boot bitmap to spi_tx_data buffer
    for ( int row = 0; row < 21; row++ ) {
        int cur_row = ( start_row + row ) * word_width;
        for ( int word = 0; word < 6; word++ ) {
            // spi_tx_data [ cur_row + start_word + word ] = bitmap_logo [ ( row * 6 ) + word ];
            a_core_pixel_buffer [ cur_row + start_word + word ] = bitmap_logo [ ( row * 6 ) + word ];
        }
    }
    // Send pixels to display
    send_display_pixel_buf ( );
}

void draw_error_screen ( void )
{
    _clear_spi_data ( );

    int word_width = 32;
    int start_row  = 25;
    int start_word = 14;
    // Copy boot bitmap to spi_tx_data buffer
    for ( int row = 0; row < 9; row++ ) {
        int cur_row = ( start_row + row ) * word_width;
        for ( int word = 0; word < 3; word++ ) {
            a_core_pixel_buffer [ cur_row + start_word + word ] = bitmap_err [ ( row * 3 ) + word ];
        }
    }
    // Send pixels to display
    send_display_pixel_buf ( );
}

void draw_drive_screen ( void )
{
    _clear_spi_data ( );

    int word_width = 32;
    int start_row  = 25;
    int start_word = 14;
    // Copy boot bitmap to spi_tx_data buffer
    for ( int row = 0; row < 13; row++ ) {
        int cur_row = ( start_row + row ) * word_width;
        for ( int word = 0; word < 4; word++ ) {
            a_core_pixel_buffer [ cur_row + start_word + word ] = bitmap_drive [ ( row * 4 ) + word ];
        }
    }
    // Send pixels to display
    send_display_pixel_buf ( );
}

void draw_term_screen ( void )
{
    _clear_spi_data ( );

    int word_width = 32;
    int start_row  = 25;
    int start_word = 14;
    // Copy boot bitmap to spi_tx_data buffer
    for ( int row = 0; row < 5; row++ ) {
        int cur_row = ( start_row + row ) * word_width;
        for ( int word = 0; word < 2; word++ ) {
            a_core_pixel_buffer [ cur_row + start_word + word ] = bitmap_term [ ( row * 2 ) + word ];
        }
    }
    // Send pixels to display
    send_display_pixel_buf ( );
}

void draw_dev_screen ( void )
{
    _clear_spi_data ( );

    int word_width = 32;
    int start_row  = 25;
    int start_word = 14;
    // Copy boot bitmap to spi_tx_data buffer
    for ( int row = 0; row < 7; row++ ) {
        int cur_row = ( start_row + row ) * word_width;
        for ( int word = 0; word < 4; word++ ) {
            a_core_pixel_buffer [ cur_row + start_word + word ] = bitmap_dev [ ( row * 4 ) + word ];
        }
    }
    // Send pixels to display
    send_display_pixel_buf ( );
}

void update_display ( void )
{
    // PRINTF ( "update_display\n\r" );
    // _clear_spi_data ( );
    // At boot, we draw the splash screen then go to sleep until the A53 software wakes us up.
    // Pack the display buffer
    // memcpy ( &spi_tx_data, a_core_pixel_buffer, SSD1322_PIXELCOUNT / 4 );
    // get in_pixels from A53-side, pack 4 1-byte pixels into each uint32_t
    send_display_pixel_buf ( );
}

// Note: Display SPI must not be in DMA mode
void send_display_command ( uint8_t cmd )
{
    GPIO_PinWrite ( GPIO1, GPIO_PIN_DISPLAY_DAT_CMD, 0 ); // Dat/CMD to CMD

    uint8_t txData [ 1 ] = { cmd };
    /*Start master transfer*/
    ecspi_transfer_t xfer;
    xfer.txData   = ( uint32_t * )txData;
    xfer.rxData   = NULL;
    xfer.dataSize = 1;
    xfer.channel  = kECSPI_Channel0;
    ECSPI_MasterTransferBlocking ( ECSPI2, &xfer );

    // ecspi_transfer_t spi_dma_xfer;
    // uint8_t txData [ 1 ] = { cmd };
    // spi_dma_xfer.txData   = ( uint32_t * )txData;
    // spi_dma_xfer.rxData   = NULL;
    // spi_dma_xfer.dataSize = 1;
    // spi_dma_xfer.channel  = kECSPI_Channel0;
    // status_t s = ECSPI_MasterTransferSDMA( ECSPI2, &ecspi_sdma_handle, &spi_dma_xfer );
    // PRINTF( "c:%d\n\r", s );

    // DRIVER_MASTER_SPI.Send( &cmd, 1 );
    // status_t s = DRIVER_MASTER_SPI.Send( &cmd, 1 );
    // PRINTF( "c:%d\n\r", s );
}

// Note: Display SPI must not be in DMA mode
void send_display_byte ( uint8_t data )
{
    GPIO_PinWrite ( GPIO1, GPIO_PIN_DISPLAY_DAT_CMD, 1 ); // Dat/CMD to data

    uint8_t txData [ 1 ] = { data };
    ecspi_transfer_t xfer;
    xfer.txData   = ( uint32_t * )txData;
    xfer.rxData   = NULL;
    xfer.dataSize = 1;
    xfer.channel  = kECSPI_Channel0;
    ECSPI_MasterTransferBlocking ( ECSPI2, &xfer );

    // ecspi_transfer_t spi_dma_xfer;
    // uint8_t txData [ 1 ] = { data };
    // spi_dma_xfer.txData   = ( uint32_t * )txData;
    // spi_dma_xfer.rxData   = NULL;
    // spi_dma_xfer.dataSize = 1;
    // spi_dma_xfer.channel  = kECSPI_Channel0;
    // status_t s = ECSPI_MasterTransferSDMA( ECSPI2, &ecspi_sdma_handle, &spi_dma_xfer );
    // PRINTF( "b:%d\n\r", s );

    // status_t s = DRIVER_MASTER_SPI.Send( &data, 1 );
    // PRINTF( "b:%d\n\r", s );
}

// Note: Display SPI must be in DMA mode
void send_display_pixel_buf ( void )
{
    // Non DMA transfer
    ecspi_transfer_t xfer;
    // xfer.txData   = &spi_tx_data;
    xfer.txData   = a_core_pixel_buffer;
    xfer.rxData   = NULL;
    xfer.dataSize = 2048;
    xfer.channel  = kECSPI_Channel0;
    ECSPI_MasterTransferBlocking(ECSPI2, &xfer);
    

    // Old deprecated CMSIS DMA transfer
    // DRIVER_MASTER_SPI.Transfer( spi_tx_data, spi_rx_data, SSD1322_PIXELCOUNT );
    // status_t s = DRIVER_MASTER_SPI.Send( spi_tx_data, SSD1322_PIXELCOUNT );
    // PRINTF( "d:%d\n\r", s );

    // Non-CMSIS DMA transfer
    // ecspi_transfer_t spi_dma_xfer;
    // spi_dma_xfer.txData   = (uint32_t*)&spi_tx_data;
    // spi_dma_xfer.rxData   = (uint32_t*)&spi_rx_data;
    // spi_dma_xfer.dataSize = SSD1322_PIXELCOUNT;
    // spi_dma_xfer.channel  = kECSPI_Channel0;
    // status_t s = ECSPI_MasterTransferSDMA( ECSPI2, &ecspi_sdma_handle, &spi_dma_xfer );
    // PRINTF( "s:%d\n\r", s );
}
 
uint32_t ECSPI2_GetFreq( void )
{
    return (CLOCK_GetPllFreq(kCLOCK_SystemPll1Ctrl) / (CLOCK_GetRootPreDivider(kCLOCK_RootEcspi2)) /
            (CLOCK_GetRootPostDivider(kCLOCK_RootEcspi2)));
}

void _spi_callback ( uint32_t event ) {
    /* user code */
    // isTransferCompleted = true;
    PRINTF("cb\r\n");
}