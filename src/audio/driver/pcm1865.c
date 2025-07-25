#include "pcm1865.h"
#include "shared_mem.h"
#include "audio_type.h"

#include "i2c_type.h"

void pcm1865_reset( void ) {
    PRINTF ( "pcm1865_reset\n\r" );

    // Send reg reset
    i2c_pcm1862_write( ADC_ADDR, 0x00, PCM186X_RESET );

    // SDK_DelayAtLeastUs ( 500000, SDK_DEVICE_MAXIMUM_CPU_CLOCK_FREQUENCY );

    // Read CLK control
    i2c_pcm1862_read( ADC_ADDR, PCM186X_CLK_CTRL );

    // Set TDM offset
    i2c_pcm1862_write( ADC_ADDR, PCM186X_TDM_TX_OFFSET, 0x00 );

    // Set PCM186X_TDM_TX_SEL
    // // 4ch
    i2c_pcm1862_write( ADC_ADDR, PCM186X_TDM_TX_SEL, 0x01 );

    // Set PCM186X_PCM_CFG
    // TDM, 32bit in, 32bit out, 50% LRCLK
    i2c_pcm1862_write( ADC_ADDR, PCM186X_PCM_CFG, 0x03 );

    // Set ADC 1 In
    i2c_pcm1862_write( ADC_ADDR, PCM186X_ADC1_INPUT_SEL_L, 0x01 );
    i2c_pcm1862_write( ADC_ADDR, PCM186X_ADC1_INPUT_SEL_R, 0x01 );

    // Set ADC 2 In
    i2c_pcm1862_write( ADC_ADDR, PCM186X_ADC2_INPUT_SEL_L, 0x02 );
    i2c_pcm1862_write( ADC_ADDR, PCM186X_ADC2_INPUT_SEL_R, 0x02 );

    pcm1865_print_debug( );
}


void pcm1865_print_debug( void ) {
    // Read clock/div status
    PRINTF( "ADC status\n\rPWR\n\r" );
    i2c_pcm1862_read( ADC_ADDR, PCM186X_POWER_CTRL );
    PRINTF( "PCM\n\r" );
    i2c_pcm1862_read( ADC_ADDR, PCM186X_PCM_CFG );
    PRINTF( "CLK\n\r" );
    i2c_pcm1862_read( ADC_ADDR, PCM186X_CLK_STATUS );
    PRINTF( "CLKDIV\n\r" );
    i2c_pcm1862_read( ADC_ADDR, PCM186X_DIV_STATUS );
}