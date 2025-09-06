#include "pcm5122.h"
#include "shared_mem.h"
#include "audio_type.h"

#include "i2c_type.h"

void pcm5122_reset( void ) {
    PRINTF ( "pcm5122_reset\n\r" );

    // Send reset
    i2c_pcm5122_write( DAC_LR_ADDR, PCM512x_POWER, PCM5122_POWER_STBY );
    i2c_pcm5122_write( DAC_HP_ADDR, PCM512x_POWER, PCM5122_POWER_STBY );
    i2c_pcm5122_write( DAC_LR_ADDR, PCM512x_RESET, (PCM512x_RSTR | PCM512x_RSTM) );
    i2c_pcm5122_write( DAC_HP_ADDR, PCM512x_RESET, (PCM512x_RSTR | PCM512x_RSTM) );

    // TDM/32-bit word length
    i2c_pcm5122_write( DAC_LR_ADDR, PCM512x_I2S_1, 0x13 );
    // TDM/32-bit word length + 2-word (64-bit) shift
    i2c_pcm5122_write( DAC_HP_ADDR, PCM512x_I2S_1, 0x13 );
    i2c_pcm5122_write( DAC_HP_ADDR, PCM512x_I2S_2, 0x40 );

    // Long clock misssing detect window
    i2c_pcm5122_write( DAC_LR_ADDR, PCM512x_CLKDET, 0x7 );
    i2c_pcm5122_write( DAC_HP_ADDR, PCM512x_CLKDET, 0x7 );

    // Disable auto mute
    i2c_pcm5122_write( DAC_LR_ADDR, PCM512x_AUTO_MUTE, 0x77 );
    i2c_pcm5122_write( DAC_HP_ADDR, PCM512x_AUTO_MUTE, 0x77 );
    i2c_pcm5122_write( DAC_LR_ADDR, PCM512x_DIGITAL_MUTE_3, 0x4 );
    i2c_pcm5122_write( DAC_HP_ADDR, PCM512x_DIGITAL_MUTE_3, 0x4 );

    i2c_pcm5122_write( DAC_LR_ADDR, PCM512x_ANALOG_MUTE_CTRL, 0x0 );
    i2c_pcm5122_write( DAC_HP_ADDR, PCM512x_ANALOG_MUTE_CTRL, 0x0 );

    // Send resume
    i2c_pcm5122_write( DAC_LR_ADDR, PCM512x_POWER, PCM5122_POWER_RESUME );
    i2c_pcm5122_write( DAC_HP_ADDR, PCM512x_POWER, PCM5122_POWER_RESUME );
}

void pcm5122_unmute( void ) {
    i2c_pcm5122_write( DAC_LR_ADDR, PCM512x_MUTE, 0x0 );
    i2c_pcm5122_write( DAC_HP_ADDR, PCM512x_MUTE, 0x0 );
}

void pcm5122_configure( void ) {
    PRINTF ( "pcm5122_configure\n\r" );
}


void pcm5122_print_debug( void ) {
    // Read clock/div status
    PRINTF( "DAC status FS/SCK Ratio (91)\n\r" );
    i2c_pcm5122_read( DAC_LR_ADDR, PCM512x_RATE_DET_1 );
    i2c_pcm5122_read( DAC_HP_ADDR, PCM512x_RATE_DET_1 );

    PRINTF( "DAC status BCK Ratio (93)\n\r" );
    i2c_pcm5122_read( DAC_LR_ADDR, PCM512x_RATE_DET_3 );
    i2c_pcm5122_read( DAC_HP_ADDR, PCM512x_RATE_DET_3 );
    
    PRINTF( "DAC status Rate Valid (94)\n\r" );
    i2c_pcm5122_read( DAC_LR_ADDR, PCM512x_RATE_DET_4 );
    i2c_pcm5122_read( DAC_HP_ADDR, PCM512x_RATE_DET_4 );

    PRINTF( "DAC status CLK (95)\n\r" );
    i2c_pcm5122_read( DAC_LR_ADDR, PCM512x_CLOCK_STATUS );
    i2c_pcm5122_read( DAC_HP_ADDR, PCM512x_CLOCK_STATUS );

    PRINTF( "DAC status PWR (118)\n\r" );
    i2c_pcm5122_read( DAC_LR_ADDR, PCM512x_POWER_STATE );
    i2c_pcm5122_read( DAC_HP_ADDR, PCM512x_POWER_STATE );

    PRINTF( "DAC status Ana MUT (108)\n\r" );
    i2c_pcm5122_read( DAC_LR_ADDR, PCM512x_ANALOG_MUTE_DET );
    i2c_pcm5122_read( DAC_HP_ADDR, PCM512x_ANALOG_MUTE_DET );

    PRINTF( "DAC status D Auto MUT (120)\n\r" );
    i2c_pcm5122_read( DAC_LR_ADDR, PCM512x_DIGITAL_MUTE_DET );
    i2c_pcm5122_read( DAC_HP_ADDR, PCM512x_DIGITAL_MUTE_DET );
}