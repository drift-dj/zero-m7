/*
 * Copyright (c), (2025) Drift DJ Industries
 * All rights reserved.
 */

#include <mri/architectures/armv7-m/debug_cm3.h>
#include <mri/core/platforms.h>
#include <mri/core/try_catch.h>
#include <nxp/core/devices/MIMX8MN5/MIMX8MN5_cm7.h>
#include <nxp/core/utilities/debug_console_lite/fsl_debug_console.h>

#include "mri_debug.h"

//  BOARD_UART_IRQ
//  BOARD_UART_IRQ_HANDLER

/* The priority of the debug ISR */
// #define MRI_DEBUG_PRIORITY HAL_UART_ISR_PRIORITY
#define MRI_DEBUG_PRIORITY 0

void Platform_Init ( Token *pParameterTokens )
{
    __try
        mriCortexMInit ( pParameterTokens, MRI_DEBUG_PRIORITY, Reserved143_IRQn );
    __catch __rethrow;
}

const uint8_t *Platform_GetUid ( void ) { return NULL; }

size_t Platform_GetUidSize ( void ) { return 0; }

int Platform_CommHasReceiveData(void) {
    return DbgConsole_RxHasData();
}

int Platform_CommHasTransmitCompleted(void) {
    return DbgConsole_TxIsIdle();
}

int Platform_CommReceiveChar(void) {
    return GETCHAR();
}

void Platform_CommSendChar(int Character) {
    PUTCHAR(Character);
}