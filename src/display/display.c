#include <stdint.h>
#include <stdio.h>

#include "RTE_Device.h"
#include "fsl_debug_console.h"
// #include "fsl_ecspi_cmsis.h"
#include "fsl_ecspi_sdma.h"
#include "fsl_gpio.h"
#include "fsl_iomuxc.h"

#include "display_font.h"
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

static uint32_t bitmap_fac_reset[ 5*11 ] = {
    0x00000000, 0xFFFFFF00, 0x00000000, 0x00000000, 0x00000000,
    0x00FF0000, 0xFFFF0000, 0x00000000, 0x00000000, 0x00000000,
    0xFF000000, 0xFF00FF00, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000000,
    0xFF000000, 0x0000FF00, 0x00000000, 0x00000000, 0xFF000000,
    0xFF000000, 0x0000FF00, 0xFF0000FF, 0xFFFF0000, 0xFF000000,
    0x00FF0000, 0x00FF0000, 0xFF00FF00, 0x0000FF00, 0xFF000000,
    0x0000FFFF, 0xFF0000FF, 0xFF00FF00, 0xFF00FF00, 0xFF000000,
    0x00000000, 0x00000000, 0x0000FF00, 0x0000FF00, 0xFF000000,
    0x0000FF00, 0xFF00FF00, 0xFF0000FF, 0xFFFF0000, 0xFF000000,
    0x0000FF00, 0x00000000, 0x00000000, 0x00000000, 0xFF000000,
    0x000000FF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000000
};

// clang-format on

#define ECSPI_TRANSFER_BAUDRATE 30000000U

// #define ECSPI_TRANSFER_BAUDRATE 20000000U
#define ECSPI_CLK_FREQ                                                                                 \
    ( CLOCK_GetPllFreq ( kCLOCK_SystemPll1Ctrl ) / ( CLOCK_GetRootPreDivider ( kCLOCK_RootEcspi2 ) ) / \
      ( CLOCK_GetRootPostDivider ( kCLOCK_RootEcspi2 ) ) )

void ECSPI_MasterUserCallback(ECSPI_Type *base, ecspi_master_handle_t *handle, status_t status, void *userData);

ecspi_master_handle_t g_m_handle;

uint32_t spi_tx_data [ SSD1322_PIXELCOUNT / 4 ] = { 0 };
uint32_t spi_rx_data [ SSD1322_PIXELCOUNT / 4 ] = { 0 };

uint32_t * a_core_pixel_buffer;

void _clear_spi_data ( void );

void ECSPI_MasterUserCallback(ECSPI_Type *base, ecspi_master_handle_t *handle, status_t status, void *userData)
{
    if (status == kStatus_Success)
    {
        // isTransferCompleted = true;
        return;
    }

    PRINTF( "dispi err\n\r" );
    if (status == kStatus_ECSPI_HardwareOverFlow)
    {
        PRINTF("Hardware overflow occurred in this transfer. \r\n");
    }
}


void init_display ( void )
{
    // Grab a reference to the shared (M7+A53) audio/video buffer.
    // See zero kernel 'drift-a106.dtsi' reserved-memory section.
    a_core_pixel_buffer = ( uint32_t * )0x55a31000;

    gpio_pin_config_t config = { kGPIO_DigitalOutput, 0, kGPIO_NoIntmode };

    // Display 15V PSU enable
    IOMUXC_SetPinMux ( IOMUXC_GPIO1_IO05_GPIO1_IO05, 0U );
    IOMUXC_SetPinConfig ( IOMUXC_GPIO1_IO05_GPIO1_IO05,
                          IOMUXC_SW_PAD_CTL_PAD_PUE ( 0U ) | 
                          IOMUXC_SW_PAD_CTL_PAD_PE ( 1U ) |
                          IOMUXC_SW_PAD_CTL_PAD_DSE( 0U ) |
                          IOMUXC_SW_PAD_CTL_PAD_FSEL( 0U ) );
    GPIO_PinInit ( GPIO1, GPIO_PIN_DISPLAY_61093_EN, &config );
    // Display Data/Command line enable
    IOMUXC_SetPinMux ( IOMUXC_GPIO1_IO11_GPIO1_IO11, 0U );
    IOMUXC_SetPinConfig ( IOMUXC_GPIO1_IO11_GPIO1_IO11,
                          IOMUXC_SW_PAD_CTL_PAD_DSE( 0U ) |
                          IOMUXC_SW_PAD_CTL_PAD_FSEL( 0U ) );
    GPIO_PinInit ( GPIO1, GPIO_PIN_DISPLAY_DAT_CMD, &config );
    // Display Reset line enable
    IOMUXC_SetPinMux ( IOMUXC_GPIO1_IO14_GPIO1_IO14, 0U );
    IOMUXC_SetPinConfig ( IOMUXC_GPIO1_IO14_GPIO1_IO14,
                          IOMUXC_SW_PAD_CTL_PAD_DSE( 0U ) |
                          IOMUXC_SW_PAD_CTL_PAD_FSEL( 0U ) );
    GPIO_PinInit ( GPIO1, GPIO_PIN_DISPLAY_61093_RST, &config );


    // Init SPI for reset seqeunce
    ecspi_master_config_t *spi_config = malloc ( sizeof ( ecspi_master_config_t ) );
    ECSPI_MasterGetDefaultConfig ( spi_config );
    spi_config->baudRate_Bps   = ECSPI_TRANSFER_BAUDRATE;
    spi_config->enableLoopback = false;
    spi_config->burstLength    = 8;
    ECSPI_MasterInit ( ECSPI2, spi_config, ECSPI_CLK_FREQ );

    ECSPI_MasterTransferCreateHandle(ECSPI2, &g_m_handle, ECSPI_MasterUserCallback, NULL);

    // Run panel reset sequence.
    reset_display ( );

    // Re-init SPI for SDMA mode for pixel data transfer

    // Set SSD1322 to writeram mode, so no further commands will be needed.
    send_display_command ( SSD1322_WRITERAM );
    GPIO_PinWrite ( GPIO1, GPIO_PIN_DISPLAY_DAT_CMD, 1 ); // Dat/CMD to data
    
    SDK_DelayAtLeastUs ( 100000, SDK_DEVICE_MAXIMUM_CPU_CLOCK_FREQUENCY ); 

    // Init SPI for sending pixels
    ecspi_master_config_t *spi_data_config = malloc ( sizeof ( ecspi_master_config_t ) );
    ECSPI_MasterGetDefaultConfig ( spi_data_config );
    spi_data_config->baudRate_Bps   = ECSPI_TRANSFER_BAUDRATE;
    spi_data_config->enableLoopback = false;
    // spi_data_config->burstLength    = 32;
    spi_data_config->burstLength    = 512;
    ECSPI_MasterInit ( ECSPI2, spi_data_config, ECSPI_CLK_FREQ );

    ECSPI_MasterTransferCreateHandle(ECSPI2, &g_m_handle, ECSPI_MasterUserCallback, NULL);

    _clear_spi_data( );
}

void _clear_spi_data ( void )
{
    for ( int i = 0; i < SSD1322_PIXELCOUNT / 4; i++ ) { spi_tx_data [ i ] = 0; }
    for ( int i = 0; i < SSD1322_PIXELCOUNT / 4; i++ ) { a_core_pixel_buffer [ i ] = 0; }
}

void draw_boot_screen ( int v_maj, int v_min, int v_hfx, int v_bld, int v_bl_mj, int v_bl_mn )
{
    _clear_spi_data( );

    int word_width = 32;
    int start_row  = 20;
    int start_word = 12;
    // Copy boot bitmap to spi_tx_data buffer
    for ( int row = 0; row < 21; row++ ) {
        int cur_row = ( start_row + row ) * word_width;
        for ( int word = 0; word < 6; word++ ) {
            spi_tx_data [ cur_row + start_word + word ] = bitmap_logo [ ( row * 6 ) + word ];
            a_core_pixel_buffer [ cur_row + start_word + word ] = bitmap_logo [ ( row * 6 ) + word ];
        }
    }
    
    int v_x = 0;
    // Copy bootloader v from u-boot
    v_x += draw_num( v_bl_mj, v_x, 53 );
    v_x += render_period( v_x, 53 );
    v_x += draw_num( v_bl_mn, v_x, 53 );

    v_x = 0;
    // Copy build number from u-boot
    v_x += draw_num( v_maj, v_x, 59 );
    v_x += render_period( v_x, 59 );
    v_x += draw_num( v_min, v_x, 59 );
    v_x += render_period( v_x, 59 );
    v_x += draw_num( v_hfx, v_x, 59 );
    v_x += render_r( v_x, 59 );
    v_x += draw_num( v_bld, v_x, 59 );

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
            spi_tx_data [ cur_row + start_word + word ] = bitmap_err [ ( row * 3 ) + word ];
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

void draw_fac_reset_screen ( void )
{
    PRINTF( "Drawing fatory reset icon\n\r" );
    _clear_spi_data ( );

    int word_width = 32;
    int start_row  = 25;
    int start_word = 13;
    // Copy boot bitmap to spi_tx_data buffer
    for ( int row = 0; row < 11; row++ ) {
        int cur_row = ( start_row + row ) * word_width;
        for ( int word = 0; word < 5; word++ ) {
            spi_tx_data [ cur_row + start_word + word ] = bitmap_fac_reset [ ( row * 5 ) + word ];
            a_core_pixel_buffer [ cur_row + start_word + word ] = bitmap_fac_reset [ ( row * 5 ) + word ];
        }
    }
    // Send pixels to display
    send_display_pixel_buf ( );
}

int draw_num( int num, int x, int y ) {
    int32_t * bitmap;
    int ones = num % 10;
    int tens = num % 100 / 10;
    int hundreds = num % 1000 / 100;
    int thousands = num % 10000 / 1000;
    
    int r_x = x;
    int w = 0;

    // thousands
    if( thousands ) { render_num( thousands, r_x, y ); r_x += 4; w += 4; }
    // hundreds
    if( hundreds ) { render_num( hundreds, r_x, y ); r_x += 4; w += 4; }
    // tens
    if( tens ) { render_num( tens, r_x, y ); r_x += 4; w += 4; }
    // ones
    render_num( ones, r_x, y ); 
    r_x += 4; 
    w += 4;

    // Return the width in pixels of the number we just drew
    return w;
}

void render_num( int num, int x, int y ) {
    PRINTF( "render_num: %d %d/%d\n\r", num, x, y );
    uint32_t * bitmap;
    switch ( num ) {
        case 0: bitmap = bitmap_0; break;
        case 1: bitmap = bitmap_1; break;
        case 2: bitmap = bitmap_2; break;
        case 3: bitmap = bitmap_3; break;
        case 4: bitmap = bitmap_4; break;
        case 5: bitmap = bitmap_5; break;
        case 6: bitmap = bitmap_6; break;
        case 7: bitmap = bitmap_7; break;
        case 8: bitmap = bitmap_8; break;
        case 9: bitmap = bitmap_9; break;
        default: break;
    }
    
    int word_width = 32;
    int start_row  = y;
    int start_word = x / 4;

    // Copy boot bitmap to spi_tx_data buffer
    for ( int row = 0; row < font_h; row++ ) {
        int cur_row = ( start_row + row ) * word_width;
        spi_tx_data [ cur_row + start_word ] = bitmap [ row ];
        a_core_pixel_buffer [ cur_row + start_word ] = bitmap [ row ];
    }

}

int render_period( int x, int y ) {
    int word_width = 32;
    int start_row  = y;
    int start_word = x / 4;

    // Copy boot bitmap to spi_tx_data buffer
    for ( int row = 0; row < font_h; row++ ) {
        int cur_row = ( start_row + row ) * word_width;
        spi_tx_data [ cur_row + start_word ] = bitmap_period [ row ];
        a_core_pixel_buffer [ cur_row + start_word ] = bitmap_period [ row ];
    }

    return 4;
}

int render_r( int x, int y ) {
    int word_width = 32;
    int start_row  = y;
    int start_word = x / 4;

    // Copy boot bitmap to spi_tx_data buffer
    for ( int row = 0; row < font_h; row++ ) {
        int cur_row = ( start_row + row ) * word_width;
        spi_tx_data [ cur_row + start_word ] = bitmap_r [ row ];
        a_core_pixel_buffer [ cur_row + start_word ] = bitmap_r [ row ];
    }

    return 4;
}

void update_display ( void )
{
    // PRINTF ( "update_display\n\r" );
    // At boot, we draw the splash screen then go to sleep until the A53 software wakes us up.
    // Pack the display buffer
    memcpy ( &spi_tx_data, a_core_pixel_buffer, SSD1322_PIXELCOUNT );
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
    xfer.rxData   = spi_rx_data;
    xfer.dataSize = 1;
    xfer.channel  = kECSPI_Channel0;
    ECSPI_MasterTransferNonBlocking(ECSPI2, &g_m_handle, &xfer);
}

// Note: Display SPI must not be in DMA mode
void send_display_byte ( uint8_t data )
{
    GPIO_PinWrite ( GPIO1, GPIO_PIN_DISPLAY_DAT_CMD, 1 ); // Dat/CMD to data

    uint8_t txData [ 1 ] = { data };
    ecspi_transfer_t xfer;
    xfer.txData   = ( uint32_t * )txData;
    xfer.rxData   = spi_rx_data;
    xfer.dataSize = 1;
    xfer.channel  = kECSPI_Channel0;
    ECSPI_MasterTransferNonBlocking(ECSPI2, &g_m_handle, &xfer);
}

// Note: Display SPI must be in DMA mode
void send_display_pixel_buf ( void )
{
    ecspi_transfer_t xfer;
    xfer.txData = spi_tx_data;
    xfer.rxData = spi_rx_data;
    xfer.dataSize = 2048;
    xfer.channel  = kECSPI_Channel0;    
    ECSPI_MasterTransferNonBlocking(ECSPI2, &g_m_handle, &xfer);
}