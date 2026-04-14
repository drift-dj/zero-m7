#include "pin_mux.h"
#include "fsl_common.h"
#include "fsl_iomuxc.h"

void init_pinmux ( void )
{
    IOMUXC_SetPinMux ( IOMUXC_UART1_RXD_UART1_RX, 0U );
    IOMUXC_SetPinConfig ( 
        IOMUXC_UART1_RXD_UART1_RX,
        IOMUXC_SW_PAD_CTL_PAD_PUE ( 1U ) | IOMUXC_SW_PAD_CTL_PAD_PE ( 1U ) |
        IOMUXC_SW_PAD_CTL_PAD_DSE ( 0U ) | IOMUXC_SW_PAD_CTL_PAD_FSEL ( 2U ) 
    );
    IOMUXC_SetPinMux ( IOMUXC_UART1_TXD_UART1_TX, 0U );
    IOMUXC_SetPinConfig ( 
        IOMUXC_UART1_TXD_UART1_TX,
        IOMUXC_SW_PAD_CTL_PAD_PUE ( 1U ) | IOMUXC_SW_PAD_CTL_PAD_PE ( 1U ) |
        IOMUXC_SW_PAD_CTL_PAD_DSE ( 0U ) | IOMUXC_SW_PAD_CTL_PAD_FSEL ( 2U ) 
    );

    IOMUXC_SetPinMux ( IOMUXC_ECSPI2_SCLK_ECSPI2_SCLK, 0U );
    IOMUXC_SetPinConfig ( 
        IOMUXC_ECSPI2_SCLK_ECSPI2_SCLK,
        IOMUXC_SW_PAD_CTL_PAD_PUE ( 1U ) | IOMUXC_SW_PAD_CTL_PAD_PE ( 1U ) |
        IOMUXC_SW_PAD_CTL_PAD_DSE ( 0U ) | IOMUXC_SW_PAD_CTL_PAD_PE ( 0U ) | 
        IOMUXC_SW_PAD_CTL_PAD_FSEL ( 2U )
    );
    IOMUXC_SetPinMux ( IOMUXC_ECSPI2_MOSI_ECSPI2_MOSI, 0U );
    IOMUXC_SetPinConfig ( 
        IOMUXC_ECSPI2_MOSI_ECSPI2_MOSI,
        IOMUXC_SW_PAD_CTL_PAD_DSE ( 0U ) | IOMUXC_SW_PAD_CTL_PAD_PE ( 0U ) | 
        IOMUXC_SW_PAD_CTL_PAD_FSEL ( 2U )
    );
    IOMUXC_SetPinMux ( IOMUXC_ECSPI2_SS0_ECSPI2_SS0, 0U );
    IOMUXC_SetPinConfig ( 
        IOMUXC_ECSPI2_SS0_ECSPI2_SS0,
        IOMUXC_SW_PAD_CTL_PAD_DSE ( 0U ) | IOMUXC_SW_PAD_CTL_PAD_PE ( 0U ) | 
        IOMUXC_SW_PAD_CTL_PAD_FSEL ( 2U )
    );

    IOMUXC_SetPinMux ( IOMUXC_I2C2_SCL_I2C2_SCL, 1U );
    IOMUXC_SetPinConfig ( 
        IOMUXC_I2C2_SCL_I2C2_SCL, 
        IOMUXC_SW_PAD_CTL_PAD_DSE( 0U ) | 
        IOMUXC_SW_PAD_CTL_PAD_FSEL( 2U ) |
        IOMUXC_SW_PAD_CTL_PAD_HYS_MASK 
    );
    IOMUXC_SetPinMux ( IOMUXC_I2C2_SDA_I2C2_SDA, 1U );
    IOMUXC_SetPinConfig (
        IOMUXC_I2C2_SDA_I2C2_SDA, 
        IOMUXC_SW_PAD_CTL_PAD_DSE( 0U ) |
        IOMUXC_SW_PAD_CTL_PAD_FSEL( 2U ) |
        IOMUXC_SW_PAD_CTL_PAD_HYS_MASK 
    );

    // IOMUXC_SetPinMux( IOMUXC_SAI3_MCLK_SAI3_MCLK, 0U );
    // IOMUXC_SetPinConfig( 
    //     IOMUXC_SAI3_MCLK_SAI3_MCLK, 
    //     IOMUXC_SW_PAD_CTL_PAD_DSE( 0U ) |
    //     IOMUXC_SW_PAD_CTL_PAD_FSEL( 0U )/* |
    //     IOMUXC_SW_PAD_CTL_PAD_HYS_MASK*/
    // );
    // IOMUXC_SetPinMux( IOMUXC_SAI3_TXC_SAI3_TX_BCLK, 0U );
    // IOMUXC_SetPinConfig( 
    //     IOMUXC_SAI3_TXC_SAI3_TX_BCLK, 
    //     IOMUXC_SW_PAD_CTL_PAD_DSE( 0U ) |
    //     IOMUXC_SW_PAD_CTL_PAD_FSEL( 0U )/* |
    //     IOMUXC_SW_PAD_CTL_PAD_HYS_MASK*/
    // );
    // IOMUXC_SetPinMux( IOMUXC_SAI3_TXD_SAI3_TX_DATA0, 0U );
    // IOMUXC_SetPinConfig( 
    //     IOMUXC_SAI3_TXD_SAI3_TX_DATA0, 
    //     IOMUXC_SW_PAD_CTL_PAD_DSE( 0U ) |
    //     IOMUXC_SW_PAD_CTL_PAD_FSEL( 0U )/* |
    //     IOMUXC_SW_PAD_CTL_PAD_HYS_MASK*/
    // );
    // IOMUXC_SetPinMux( IOMUXC_SAI3_TXFS_SAI3_TX_SYNC, 0U );
    // IOMUXC_SetPinConfig( 
    //     IOMUXC_SAI3_TXFS_SAI3_TX_SYNC, 
    //     IOMUXC_SW_PAD_CTL_PAD_DSE( 0U ) | 
    //     IOMUXC_SW_PAD_CTL_PAD_FSEL( 0U )/* |
    //     IOMUXC_SW_PAD_CTL_PAD_HYS_MASK*/
    // );

    IOMUXC_SetPinMux( IOMUXC_SAI5_MCLK_SAI5_MCLK, 0U );
    IOMUXC_SetPinConfig( 
        IOMUXC_SAI5_MCLK_SAI5_MCLK, 
        IOMUXC_SW_PAD_CTL_PAD_DSE( 0U ) |
        IOMUXC_SW_PAD_CTL_PAD_FSEL( 2U ) |
        IOMUXC_SW_PAD_CTL_PAD_HYS_MASK 
    );
    IOMUXC_SetPinMux( IOMUXC_SAI5_RXC_SAI5_RX_BCLK, 0U );
    IOMUXC_SetPinConfig( 
        IOMUXC_SAI5_RXC_SAI5_RX_BCLK, 
        IOMUXC_SW_PAD_CTL_PAD_DSE( 0U ) |
        IOMUXC_SW_PAD_CTL_PAD_FSEL( 2U ) |
        IOMUXC_SW_PAD_CTL_PAD_HYS_MASK 
    );
    IOMUXC_SetPinMux( IOMUXC_SAI5_RXD0_SAI5_RX_DATA0, 0U );
    IOMUXC_SetPinConfig( 
        IOMUXC_SAI5_RXD0_SAI5_RX_DATA0, 
        IOMUXC_SW_PAD_CTL_PAD_DSE( 0U ) |
        IOMUXC_SW_PAD_CTL_PAD_FSEL( 2U ) |
        IOMUXC_SW_PAD_CTL_PAD_HYS_MASK 
    );
    IOMUXC_SetPinMux( IOMUXC_SAI5_RXFS_SAI5_RX_SYNC, 0U );
    IOMUXC_SetPinConfig( 
        IOMUXC_SAI5_RXFS_SAI5_RX_SYNC, 
        IOMUXC_SW_PAD_CTL_PAD_DSE( 0U ) | 
        IOMUXC_SW_PAD_CTL_PAD_FSEL( 2U ) |
        IOMUXC_SW_PAD_CTL_PAD_HYS_MASK 
    );
}

void ECSPI2_InitPins(void) { }
void ECSPI2_DeinitPins(void) { }

/***********************************************************************************************************************
 * EOF
 **********************************************************************************************************************/
