#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#include "i2c_type.h"



#define I2C_MASTER_SLAVE_ADDR_7BIT 0xccU
#define I2C_BAUDRATE               100000U
#define I2C_DATA_LENGTH            32U

// uint8_t g_master_txBuff[I2C_DATA_LENGTH];
// uint8_t g_master_rxBuff[I2C_DATA_LENGTH];
// volatile bool g_MasterCompletionFlag = false;

static i2c_master_transfer_t pcm_5122_i2c_xfer;
uint8_t pcm_5122_tx_buf[ 8 ];
uint8_t pcm_5122_rx_buf[ 8 ];

static i2c_master_transfer_t pcm_1862_i2c_xfer;
uint8_t pcm_1862_tx_buf[ 8 ];
uint8_t pcm_1862_rx_buf[ 8 ];

static i2c_master_transfer_t max_11601_i2c_xfer;
uint8_t max_11601_tx_buf[ 8 ];
uint8_t max_11601_rx_buf[ 8 ];

void init_i2c ( void ) {
    i2c_master_config_t masterConfig;
    I2C_MasterGetDefaultConfig(&masterConfig);
    masterConfig.baudRate_Bps = I2C_BAUDRATE;

    I2C_MasterInit( I2C2, &masterConfig, I2C_MASTER_CLK_FREQ );

    memset( &pcm_5122_i2c_xfer, 0, sizeof( i2c_master_transfer_t ));
    memset( &pcm_1862_i2c_xfer, 0, sizeof( i2c_master_transfer_t ));
    memset( &max_11601_i2c_xfer, 0, sizeof( i2c_master_transfer_t ));
}

char i2c_pcm5122_read( char addr, uint32_t reg ) {
    // PRINTF( "i2c_pcm5122_read @0x%x reg: %d\n\r", addr, reg );
    // Write address byte + reg byte
    pcm_5122_i2c_xfer.slaveAddress = addr;
    pcm_5122_i2c_xfer.direction = kI2C_Read;
    pcm_5122_i2c_xfer.dataSize = 1;
    pcm_5122_i2c_xfer.subaddressSize = 1;
    pcm_5122_i2c_xfer.subaddress = reg;
    pcm_5122_i2c_xfer.data = pcm_5122_rx_buf;
    pcm_5122_i2c_xfer.flags = kI2C_TransferDefaultFlag;
    pcm_5122_rx_buf[ 0 ] = 0x00;
    // i2c_write( &pcm_5122_i2c_xfer );
    I2C_MasterTransferBlocking( I2C2, &pcm_5122_i2c_xfer );

    // PRINTF( "i2c_pcm5122_read @0x%x done\n\r", addr );
    // PRINTF( "DAC rd 0x%x: 0x%x\n\r", reg, pcm_5122_i2c_xfer.data[ 0 ] );

    return pcm_5122_i2c_xfer.data[ 0 ];
}

void i2c_pcm5122_write( char addr, uint32_t reg, char val ) {
    // PRINTF( "i2c_pcm5122_write @0x%x reg: %d data: %d\n\r", addr, reg, val );
    // Write addr byte + reg byte + val byte
    pcm_5122_i2c_xfer.slaveAddress = addr;
    pcm_5122_i2c_xfer.direction = kI2C_Write;
    pcm_5122_i2c_xfer.dataSize = 2;
    pcm_1862_i2c_xfer.subaddressSize = 1;
    pcm_1862_i2c_xfer.subaddress = reg;
    pcm_5122_i2c_xfer.data = pcm_5122_tx_buf;
    pcm_5122_i2c_xfer.flags = kI2C_TransferDefaultFlag;
    pcm_5122_tx_buf[ 0 ] = reg;
    pcm_5122_tx_buf[ 1 ] = val;
    // i2c_write( &pcm_5122_i2c_xfer );
    I2C_MasterTransferBlocking( I2C2, &pcm_5122_i2c_xfer );

    // PRINTF( "i2c_pcm5122_write @0x%x done\n\r", addr );
}


char i2c_pcm1862_read( char addr, uint32_t reg ) {
    // PRINTF( "i2c_pcm5122_read @0x%x reg: %d\n\r", addr, reg );
    // Write address byte + reg byte
    pcm_1862_i2c_xfer.slaveAddress = addr;
    pcm_1862_i2c_xfer.direction = kI2C_Read;
    pcm_1862_i2c_xfer.dataSize = 1;
    pcm_1862_i2c_xfer.subaddressSize = 1;
    pcm_1862_i2c_xfer.subaddress = reg;
    pcm_1862_i2c_xfer.data = pcm_1862_rx_buf;
    pcm_1862_i2c_xfer.flags = kI2C_TransferDefaultFlag;
    pcm_1862_rx_buf[ 0 ] = 0x00;
    // i2c_write( &pcm_1862_i2c_xfer );
    I2C_MasterTransferBlocking( I2C2, &pcm_1862_i2c_xfer );
    // PRINTF( "ADC rd 0x%x: 0x%x\n\r", reg, pcm_1862_i2c_xfer.data[ 0 ] );

    return pcm_1862_i2c_xfer.data[ 0 ];
}

void i2c_pcm1862_write( char addr, uint32_t reg, char val ) {
    // PRINTF( "i2c_pcm1862_write @0x%x reg: %d data: 0x%x\n\r", addr, reg, val );
    // Write addr byte + reg byte + val byte
    pcm_1862_i2c_xfer.slaveAddress = addr;
    pcm_1862_i2c_xfer.direction = kI2C_Write;
    pcm_1862_i2c_xfer.dataSize = 1;
    pcm_1862_i2c_xfer.subaddressSize = 1;
    pcm_1862_i2c_xfer.subaddress = reg;
    pcm_1862_i2c_xfer.data = pcm_1862_tx_buf;
    pcm_1862_i2c_xfer.flags = kI2C_TransferDefaultFlag;
    pcm_1862_tx_buf[ 0 ] = val;
    // i2c_write( &pcm_1862_i2c_xfer );
    I2C_MasterTransferBlocking( I2C2, &pcm_1862_i2c_xfer );

    // PRINTF( "i2c_pcm1862_write @0x%x done\n\r", addr );
}

char i2c_max11601_read( char addr, uint32_t reg ) {
    // PRINTF( "i2c_max11601_read @0x%x reg: %d\n\r", addr, reg );
    // Write address byte + reg byte
    max_11601_i2c_xfer.slaveAddress = addr;
    max_11601_i2c_xfer.direction = kI2C_Read;
    max_11601_i2c_xfer.dataSize = 1;
    max_11601_i2c_xfer.subaddressSize = 1;
    max_11601_i2c_xfer.subaddress = reg;
    max_11601_i2c_xfer.data = max_11601_rx_buf;
    max_11601_i2c_xfer.flags = kI2C_TransferDefaultFlag;
    max_11601_rx_buf[ 0 ] = 0x00;
    I2C_MasterTransferBlocking( I2C2, &max_11601_i2c_xfer );
    // PRINTF( "Pot rd 0x%x: 0x%x\n\r", reg, max_11601_i2c_xfer.data[ 0 ] );

    return max_11601_i2c_xfer.data[ 0 ];
}

void i2c_max11601_write( char addr, uint32_t reg, char val ) {
    // PRINTF( "i2c_max11601_write @0x%x reg: %d data: 0x%x\n\r", addr, reg, val );
    // Write addr byte + reg byte + val byte
    max_11601_i2c_xfer.slaveAddress = addr;
    max_11601_i2c_xfer.direction = kI2C_Write;
    max_11601_i2c_xfer.dataSize = 1;
    max_11601_i2c_xfer.subaddressSize = 1;
    max_11601_i2c_xfer.subaddress = reg;
    max_11601_i2c_xfer.data = max_11601_tx_buf;
    max_11601_i2c_xfer.flags = kI2C_TransferDefaultFlag;
    max_11601_tx_buf[ 0 ] = val;
    I2C_MasterTransferBlocking( I2C2, &max_11601_i2c_xfer );

    // PRINTF( "i2c_max11601_write @0x%x done\n\r", addr );
}

