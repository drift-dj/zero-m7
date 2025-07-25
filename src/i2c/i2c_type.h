#pragma once

#include "fsl_i2c.h"
#include "fsl_debug_console.h"

// #define EXAMPLE_I2C_MASTER_BASEADDR I2C2
#define I2C_MASTER_CLK_FREQ                                                                 \
    (CLOCK_GetPllFreq(kCLOCK_SystemPll1Ctrl) / (CLOCK_GetRootPreDivider(kCLOCK_RootI2c2)) / \
     (CLOCK_GetRootPostDivider(kCLOCK_RootI2c2)) / 5) /* SYSTEM PLL1 DIV5 */



void init_i2c ( void );

void i2c_write( i2c_master_transfer_t * xfer );
void i2c_read( i2c_master_transfer_t * xfer );

char i2c_pcm5122_read( char addr, uint32_t reg );
void i2c_pcm5122_write( char addr, uint32_t reg, char val );

char i2c_pcm1862_read( char addr, uint32_t reg );
void i2c_pcm1862_write( char addr, uint32_t reg, char val );