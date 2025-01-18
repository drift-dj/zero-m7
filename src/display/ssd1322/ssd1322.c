#ifdef DISPLAY_SSD1322

#include <stdlib.h>
#include <string.h>

#include "fsl_clock.h"
#include "fsl_debug_console.h"
#include "fsl_gpio.h"
#include "pin_mux.h"

#include "display_type.h"
#include "ssd1322.h"

void _clear_display ( void );

void pack_display_buffer ( uint32_t *in_pixels, uint32_t *out_pixels )
{
    PRINTF ( "pack_display_buffer\n\r" );
    // Pack 4 32-bit pixels into 1 32-bit item
    // clang-format off
    for( int i=0; i<SSD1322_PIXELCOUNT/4; i++ ){ 
        out_pixels[ i ] = (in_pixels[ i*4 ] & 0xFF) + 
                    ((in_pixels[ i*4+1 ] & 0xFF) << 2) + 
                    ((in_pixels[ i*4+1 ] & 0xFF) << 4) + 
                    ((in_pixels[ i*4+1 ] & 0xFF) << 6);
    }
    // clang-format on
    PRINTF ( "pack_display_buffer done\n\r" );
}

void reset_display ( void )
{
    // for debug, cycle led power
    // write( display_61093_enable, "0", 2 );
    // set_gpio( GPIO_PIN_DISPLAY_61093_EN, 0 );
    GPIO_PinWrite ( GPIO1, GPIO_PIN_DISPLAY_61093_EN, 0 );
    // msleep( 10 );
    SDK_DelayAtLeastUs ( 10000, SDK_DEVICE_MAXIMUM_CPU_CLOCK_FREQUENCY );

    // cycle chip reset
    // write( display_reset_line, "1", 2 );
    // set_gpio( GPIO_PIN_DISPLAY_61093_RST, 1 );
    GPIO_PinWrite ( GPIO1, GPIO_PIN_DISPLAY_61093_RST, 1 );
    // msleep( 10 );
    SDK_DelayAtLeastUs ( 10000, SDK_DEVICE_MAXIMUM_CPU_CLOCK_FREQUENCY );
    // write( display_reset_line, "0", 2 );
    // set_gpio( GPIO_PIN_DISPLAY_61093_RST, 0 );
    GPIO_PinWrite ( GPIO1, GPIO_PIN_DISPLAY_61093_RST, 0 );
    // msleep( 5 );
    SDK_DelayAtLeastUs ( 5000, SDK_DEVICE_MAXIMUM_CPU_CLOCK_FREQUENCY );
    // write( display_reset_line, "1", 2 );
    // set_gpio( GPIO_PIN_DISPLAY_61093_RST, 1 );
    GPIO_PinWrite ( GPIO1, GPIO_PIN_DISPLAY_61093_RST, 1 );
    // msleep( 200 );

    // turn on 61093 LED driver
    // write( display_61093_enable, "1", 2 );
    // set_gpio( GPIO_PIN_DISPLAY_61093_EN, 1 );
    GPIO_PinWrite ( GPIO1, GPIO_PIN_DISPLAY_61093_EN, 1 );
    // msleep( 300 );
    SDK_DelayAtLeastUs ( 300000, SDK_DEVICE_MAXIMUM_CPU_CLOCK_FREQUENCY );

    send_display_command ( SSD1322_SETCOMMANDLOCK ); // 0xFD
    send_display_byte ( 0x12 );                      // Unlock OLED driver IC

    send_display_command ( SSD1322_DISPLAYOFF ); // 0xAE

    send_display_command ( SSD1322_SETCLOCKDIVIDER ); // 0xB3
    send_display_byte ( 0xB1 );                       // 0xB3

    send_display_command ( SSD1322_SETMUXRATIO ); // 0xCA
    send_display_byte ( 0x3F );                   // duty = 1/64

    send_display_command ( SSD1322_SETDISPLAYOFFSET ); // 0xA2
    send_display_byte ( 0x00 );

    send_display_command ( SSD1322_SETSTARTLINE ); // 0xA1
    send_display_byte ( 0x00 );

    send_display_command ( SSD1322_SETROWADDR );
    send_display_byte ( 0x00 );
    send_display_byte ( 0x3F );

    send_display_command ( SSD1322_SETCOLUMNADDR );
    send_display_byte ( 0x1C );
    send_display_byte ( 0x5B );

    send_display_command ( SSD1322_SETREMAP ); // 0xA0
    send_display_byte ( 0x16 );
    send_display_byte ( 0x11 );

    // send_display_command(SSD1322_SETGPIO);// 0xB5
    // send_display_byte(0x00);// Disable GPIO Pins Input

    send_display_command ( SSD1322_FUNCTIONSEL ); // 0xAB
    send_display_byte ( 0x01 );                   // selection external vdd

    // send_display_command(SSD1322_DISPLAYENHANCE);// 0xB4
    // send_display_byte(0xA0);// enables the external VSL
    // send_display_byte(0xFD);// 0xfFD,Enhanced low GS display quality;default is 0xb5(normal),

    send_display_command ( SSD1322_SETCONTRASTCURRENT ); // 0xC1
    send_display_byte ( 0xFF );                          // 0xFF - default is 0x7f

    // send_display_command(SSD1322_MASTERCURRENTCONTROL);// 0xC7
    // send_display_byte(0x0F);// default is 0x0F

    // Set grayscale
    // send_display_command(SSD1322_SELECTDEFAULTGRAYSCALE); // 0xB9

    // send_display_command(SSD1322_SETPHASELENGTH);// 0xB1
    // send_display_byte(0xE2);// default is 0x74

    send_display_command ( SSD1322_DISPLAYENHANCEB ); // 0xD1
    send_display_byte ( 0x2 );                        // Reserved;default is 0xa2(normal)
    send_display_byte ( 0x20 );                       //

    // send_display_command(SSD1322_SETPRECHARGEVOLTAGE);// 0xBB
    // send_display_byte(0x1F);// 0.6xVcc

    // send_display_command(SSD1322_SETSECONDPRECHARGEPERIOD);// 0xB6
    // send_display_byte(0x08);// default

    // send_display_command(SSD1322_SETVCOMH);// 0xBE
    // send_display_byte(0x07);// 0.86xVcc;default is 0x04

    send_display_command ( SSD1322_NORMALDISPLAY ); // 0xA6

    send_display_command ( SSD1322_EXITPARTIALDISPLAY ); // 0xA9

    _clear_display ( );

    send_display_command ( SSD1322_DISPLAYON ); // 0xAF

    // msleep( 300 );
    SDK_DelayAtLeastUs ( 300000, SDK_DEVICE_MAXIMUM_CPU_CLOCK_FREQUENCY );
}

void _clear_display ( void )
{
    send_display_command ( SSD1322_WRITERAM );

    for ( int r = 0; r < ( 128 * 64 ); r++ ) { send_display_byte ( 0x0 ); }
}

void shutdown_display ( void )
{
    send_display_command ( SSD1322_DISPLAYOFF );
    // msleep( 200 );
    SDK_DelayAtLeastUs ( 200000, SDK_DEVICE_MAXIMUM_CPU_CLOCK_FREQUENCY );
    // write( display_61093_enable, "0", 2 );
    // set_gpio( GPIO_PIN_DISPLAY_61093_EN, 0 );
    GPIO_PinWrite ( GPIO1, GPIO_PIN_DISPLAY_61093_EN, 0 );
}

#endif // DISPLAY_SSD1322
