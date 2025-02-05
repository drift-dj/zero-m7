#include <stdint.h>
#include <stdio.h>

#include "fsl_debug_console.h"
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

#define ECSPI_TRANSFER_BAUDRATE 140000000U
#define ECSPI_CLK_FREQ                                                                                 \
    ( CLOCK_GetPllFreq ( kCLOCK_SystemPll1Ctrl ) / ( CLOCK_GetRootPreDivider ( kCLOCK_RootEcspi2 ) ) / \
      ( CLOCK_GetRootPostDivider ( kCLOCK_RootEcspi2 ) ) )

#define BITS_PER_PIXEL   8
#define BUF_DATA_BITS    32
#define PIXELS_PER_INDEX BUF_DATA_BITS / BITS_PER_PIXEL
#define BUF_COUNT        SSD1322_PIXELCOUNT / 4
#define BUF_BYTES        BUF_COUNT * 4

// AT_NONCACHEABLE_SECTION_ALIGN(ecspi_sdma_handle_t ecspi_sdma_handle, 4);
// AT_NONCACHEABLE_SECTION_ALIGN(sdma_handle_t dma_tx_handle, 4);
// AT_NONCACHEABLE_SECTION_ALIGN(sdma_handle_t dma_rx_handle, 4);
AT_NONCACHEABLE_SECTION_ALIGN ( static sdma_context_data_t dma_context, 4 );

uint32_t spi_tx_data [ SSD1322_PIXELCOUNT / 4 ] = { 0 };
uint32_t spi_rx_data [ SSD1322_PIXELCOUNT / 4 ] = { 0 };
ecspi_master_handle_t *spi_handle;
ecspi_transfer_t *spi_dma_xfer;

ecspi_sdma_handle_t *ecspi_sdma_handle;
sdma_handle_t *dma_tx_handle;
sdma_handle_t *dma_rx_handle;
// sdma_context_data_t * dma_context;

uint32_t *a_core_pixel_buffer;

void enter_display_cmd_mode ( void );
void enter_display_buf_mode ( void );
void _clear_spi_data ( void );

void *vid_sdma_cb ( struct _sdma_handle *handle, void *userData, bool transferDone, uint32_t bdIndex )
{
    PRINTF ( "vid_sdma_callback\n\r" );
}

void init_display ( void )
{
    // Grab a reference to the shared (M7+A53) video buffer(s).
    // See zero kernel 'drift-a106.dtsi' reserved-memory section.
    a_core_pixel_buffer = ( uint32_t * )0x55a11000;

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

    // Init SPI w/8-bit burst for reset sequence.
    // (Command bytes sent to the SD1322 can only be 8-bits)
    enter_display_cmd_mode ( );

    // Run panel reset sequence.
    reset_display ( );

    // Set SSD1322 to writeram mode, so no further commands will be needed.
    send_display_command ( SSD1322_WRITERAM );
    GPIO_PinWrite ( GPIO1, GPIO_PIN_DISPLAY_DAT_CMD, 1 ); // Dat/CMD to data

    // Re-init SPI w/32-bit burst for sending full pixel buffers
    // Note: pixel-packing doesn't seem to match the SD1322 docs.
    enter_display_buf_mode ( );
}

// SSD1322 requires 8-bit word length while sending commands
void enter_display_cmd_mode ( void )
{
    ecspi_master_config_t *spi_config = malloc ( sizeof ( ecspi_master_config_t ) );
    ECSPI_MasterGetDefaultConfig ( spi_config );
    spi_config->baudRate_Bps   = ECSPI_TRANSFER_BAUDRATE;
    spi_config->enableLoopback = false;
    spi_config->burstLength    = 8;
    ECSPI_MasterInit ( ECSPI2, spi_config, ECSPI_CLK_FREQ );
}

void enter_display_buf_mode ( void )
{
    PRINTF ( "Entering display_buf mode\n\r" );
    // Set up 32-bit word SPI config
    ecspi_master_config_t *spi_config = malloc ( sizeof ( ecspi_master_config_t ) );
    ECSPI_MasterGetDefaultConfig ( spi_config );
    spi_config->baudRate_Bps   = ECSPI_TRANSFER_BAUDRATE;
    spi_config->enableLoopback = false;
    spi_config->burstLength    = 32;
    ECSPI_MasterInit ( ECSPI2, spi_config, ECSPI_CLK_FREQ );

//     // Setup SDMA/SPI state
//     sdma_config_t sdmaConfig;
//     SDMA_GetDefaultConfig ( &sdmaConfig );
//     sdmaConfig.ratio = kSDMA_ARMClockFreq;
// #define SDMA SDMAARM1

//     SDMA_Init ( SDMA, &sdmaConfig );

//     dma_tx_handle = malloc ( sizeof ( sdma_handle_t ) );
//     SDMA_CreateHandle ( dma_tx_handle, SDMA, 1, &dma_context );
//     SDMA_SetChannelPriority ( SDMA, 1, 255 );

//     dma_rx_handle = malloc ( sizeof ( sdma_handle_t ) );
//     SDMA_CreateHandle ( dma_rx_handle, SDMA, 2, &dma_context );
//     SDMA_SetChannelPriority ( SDMA, 2, 127 );

//     ecspi_sdma_handle = malloc ( sizeof ( ecspi_sdma_handle_t ) );
//     ECSPI_MasterTransferCreateHandleSDMA ( ECSPI2, ecspi_sdma_handle,
//                                            vid_sdma_cb, // No callback
//                                            NULL,        // No user data for callback
//                                            dma_tx_handle, dma_rx_handle,
//                                            0, // No tx event source since we're manually triggering
//                                            0, // No rx event source since we're manually triggering
//                                            1, // tx_chan
//                                            2  // rx_chan
//     );

//     spi_dma_xfer           = malloc ( sizeof ( ecspi_transfer_t ) );
//     spi_dma_xfer->txData   = &spi_tx_data;
//     spi_dma_xfer->rxData   = &spi_rx_data;
//     spi_dma_xfer->dataSize = 2048;
//     spi_dma_xfer->channel  = kECSPI_Channel0;
}

void _clear_spi_data ( void )
{
    for ( int i = 0; i < BUF_COUNT; i++ ) { spi_tx_data [ i ] = 0; }
}

void draw_boot_screen ( void )
{
    int word_width = 32;
    int start_row  = 20;
    int start_word = 12;
    // Copy boot bitmap to spi_tx_data buffer
    for ( int row = 0; row < 21; row++ ) {
        int cur_row = ( start_row + row ) * word_width;
        for ( int word = 0; word < 6; word++ ) {
            spi_tx_data [ cur_row + start_word + word ] = bitmap_logo [ ( row * 6 ) + word ];
        }
    }
    // Send pixels to display
    // send_display_buf( (uint32_t *)&spi_tx_data, SSD1322_PIXELCOUNT / 4 );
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
            spi_tx_data [ cur_row + start_word + word ] = bitmap_err [ ( row * 3 ) + word ];
        }
    }
    // Send pixels to display
    // send_display_buf( (uint32_t *)&spi_tx_data, SSD1322_PIXELCOUNT / 4 );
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
            spi_tx_data [ cur_row + start_word + word ] = bitmap_drive [ ( row * 4 ) + word ];
        }
    }
    // Send pixels to display
    // send_display_buf( (uint32_t *)&spi_tx_data, SSD1322_PIXELCOUNT / 4 );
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
            spi_tx_data [ cur_row + start_word + word ] = bitmap_term [ ( row * 2 ) + word ];
        }
    }
    // Send pixels to display
    // send_display_buf( (uint32_t *)&spi_tx_data, SSD1322_PIXELCOUNT / 4 );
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
            spi_tx_data [ cur_row + start_word + word ] = bitmap_dev [ ( row * 4 ) + word ];
        }
    }
    // Send pixels to display
    // send_display_buf( (uint32_t *)&spi_tx_data, SSD1322_PIXELCOUNT / 4 );
    send_display_pixel_buf ( );
}

void update_display ( void )
{
    // PRINTF ( "update_display\n\r" );
    _clear_spi_data ( );
    // At boot, we draw the splash screen then go to sleep until the A53 software wakes us up.
    // Pack the display buffer
    memcpy ( &spi_tx_data, a_core_pixel_buffer, SSD1322_PIXELCOUNT );
    // get in_pixels from A53-side, pack 4 1-byte pixels into each uint32_t
    // send_display_buf( (uint32_t *)&spi_tx_data, SSD1322_PIXELCOUNT / 4 );
    send_display_pixel_buf ( );
}

// Note: Display SPI must be in command mode for this to work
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
}

// Note: Display SPI must be in command mode for this to work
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
}

// Note: Display SPI must be in buffer mode for this to work
void send_display_pixel_buf ( void )
{
    // send_display_command(SSD1322_WRITERAM);
    // GPIO_PinWrite( GPIO1, GPIO_PIN_DISPLAY_DAT_CMD, 1 ); // Dat/CMD to data

    // PRINTF( "writing buf\n\r" );
    ecspi_transfer_t xfer;
    xfer.txData   = &spi_tx_data;
    xfer.rxData   = NULL;
    xfer.dataSize = 2048;
    xfer.channel  = kECSPI_Channel0;
    ECSPI_MasterTransferBlocking(ECSPI2, &xfer);
    // PRINTF( "done writing buf\n\r" );

    // PRINTF( "sdma start\n\r" );
    // status_t s = ECSPI_MasterTransferSDMA ( ECSPI2, ecspi_sdma_handle, &xfer );
    // status_t s = ECSPI_MasterTransferSDMA( ECSPI2, ecspi_sdma_handle, spi_dma_xfer );
    // PRINTF( "%u\n\r", s );
}
