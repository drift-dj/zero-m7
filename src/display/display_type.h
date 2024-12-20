#ifndef DISPLAY_TYPE_H
#define DISPLAY_TYPE_H

#include <stdint.h>

typedef enum {
    GPIO_PIN_DISPLAY_61093_EN   = 5,
    GPIO_PIN_DISPLAY_DAT_CMD    = 11,
    GPIO_PIN_DISPLAY_61093_RST  = 14
} gpio_pin_t;

// Pixel buffer shared between A+M cores.
// SDL wrties 32-bit pixels here from Linux side.
// Pack these into the SPI buffer (see pack_display_buffer).
extern uint32_t * a_core_pixel_buffer;

void init_display( void );
void update_display( void );

void draw_boot_screen( void );
void draw_error_screen( void );
void draw_drive_screen( void );
void draw_term_screen( void );
void draw_dev_screen( void );

void send_display_command( uint8_t cmd );
void send_display_byte( uint8_t data );
void send_display_buf( uint32_t *buf, int size );

void pack_display_buffer( uint32_t * in_pixels, uint32_t * out_pixels );

// SSD Type-Specific routines
void reset_display( void );
void shutdown_display( void );
#endif // DISPLAY_TYPE_H