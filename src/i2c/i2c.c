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

void init_i2c ( void ) {
    i2c_master_config_t masterConfig;
    I2C_MasterGetDefaultConfig(&masterConfig);
    masterConfig.baudRate_Bps = I2C_BAUDRATE;

    I2C_MasterInit( I2C2, &masterConfig, I2C_MASTER_CLK_FREQ );

    memset( &pcm_5122_i2c_xfer, 0, sizeof( i2c_master_transfer_t ));
}

void i2c_write( i2c_master_transfer_t * xfer ) {
    // PRINTF( "I2C write @0x%x reg: %d data: %d\n\r", xfer->slaveAddress, xfer->subaddress, xfer->data[0] );
    I2C_MasterTransferBlocking(I2C2, xfer);
}

void i2c_read( i2c_master_transfer_t * xfer ) { 
    I2C_MasterTransferBlocking(I2C2, xfer);
    // PRINTF( "I2C read @0x%x reg: %d data: %d\n\r", xfer->slaveAddress, xfer->subaddress, xfer->data[0] );
}

char i2c_pcm5122_read( char addr, uint32_t reg ) {
    // Write address byte + reg byte
    pcm_5122_i2c_xfer.slaveAddress = addr;
    pcm_5122_i2c_xfer.direction = kI2C_Write;
    pcm_5122_i2c_xfer.dataSize = 1;
    pcm_5122_i2c_xfer.subaddress = reg;
    pcm_5122_i2c_xfer.subaddressSize = 1;
    pcm_5122_i2c_xfer.data = &pcm_5122_tx_buf;
    pcm_5122_i2c_xfer.flags = kI2C_TransferDefaultFlag;
    pcm_5122_tx_buf[ 0 ] = reg;
    i2c_write( &pcm_5122_i2c_xfer );

    // Write address byte + read 1 byte
    pcm_5122_i2c_xfer.direction = kI2C_Read;
    pcm_5122_tx_buf[ 0 ] = 0;
    pcm_5122_rx_buf[ 0 ] = 0;
    pcm_5122_i2c_xfer.data = &pcm_5122_rx_buf;
    i2c_read( &pcm_5122_i2c_xfer );

    return pcm_5122_i2c_xfer.data[ 0 ];
}

void i2c_pcm5122_write( char addr, uint32_t reg, char val ) {
    // Write addr byte + reg byte + val byte
    pcm_5122_i2c_xfer.slaveAddress = addr;
    pcm_5122_i2c_xfer.direction = kI2C_Write;
    pcm_5122_i2c_xfer.dataSize = 2;
    // pcm_5122_i2c_xfer.subaddress = reg;
    // pcm_5122_i2c_xfer.subaddressSize = 1;
    pcm_5122_i2c_xfer.data = &pcm_5122_tx_buf;
    pcm_5122_i2c_xfer.flags = kI2C_TransferDefaultFlag;
    pcm_5122_tx_buf[ 0 ] = reg;
    pcm_5122_tx_buf[ 1 ] = val;

    i2c_write( &pcm_5122_i2c_xfer );
}