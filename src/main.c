/*
 * Copyright (c) 2015, Freescale Semiconductor, Inc.
 * Copyright 2016-2020 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <stdbool.h>
#include <stdio.h>

#include "fsl_debug_console.h"
#include "nxp/core/boards/evkmimx8mn/board.h"
#include "nxp/core/boards/evkmimx8mn/clock_config.h"
#include "mri/core/mri.h"
#include "pin_mux.h"

#include "rpmsg_lite.h"
#include "rpmsg_ns.h"
#include "rpmsg_queue.h"

#include "rsc_table.h"

#include "display_type.h"
#include "hmi_type.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define RPMSG_LITE_NS_ANNOUNCE_STRING "rpmsg-raw"
#define RPMSG_LITE_SHMEM_BASE         ( VDEV0_VRING_BASE )
#define SH_MEM_TOTAL_SIZE             ( VRING_SIZE )
#define RPMSG_LITE_LINK_ID            ( RL_PLATFORM_IMX8MN_M7_USER_LINK_ID )
#define LOCAL_EPT_ADDR                ( 30U )

/*******************************************************************************
 * Prototypes
 ******************************************************************************/
void init_rpmsg ( void );

/*******************************************************************************
 * Variables
 ******************************************************************************/
// static uint32_t remote_addr     = 1U;
struct rpmsg_lite_endpoint *my_ept;
struct rpmsg_lite_instance *my_rpmsg;

volatile bool activate_hmi_req      = false;
volatile bool deactivate_hmi_req    = false;
volatile bool flush_hmi_req         = false;
volatile bool update_display_req    = false;
volatile bool show_dev_screen_req   = false;
volatile bool show_term_screen_req  = false;
volatile bool show_drive_screen_req = false;
volatile bool show_error_screen_req = false;
volatile bool boot_sentinel         = false;
static bool hmi_is_active           = false;

// Process messages coming in from A-Cores over rpmsg
static int32_t my_ept_read_cb ( void *payload, uint32_t payload_len, uint32_t src, void *priv )
{
    char str [ payload_len ];
    ( void )memcpy ( ( void * )&str, payload, 3 );
    str [ 2 ] = '\0';

    // PRINTF( "M7 msg: %s\n\r", &str );

    if ( !strcmp ( str, "fh" ) ) { // Flush HMI Request
        flush_hmi_req = true;
    } else if ( !strcmp ( str, "ud" ) ) { // Update Display Request
        update_display_req = true;
    } else if ( !strcmp ( str, "ah" ) ) { // Activate HMI Request
        activate_hmi_req = true;
    } else if ( !strcmp ( str, "dh" ) ) { // Deactivate HMI Request
        deactivate_hmi_req = true;
    } else if ( !strcmp ( str, "bs" ) ) { // Boot Sentinel
        boot_sentinel = true;
    } else if ( !strcmp ( str, "de" ) ) { // Show Dev Mode Boot Screen
        show_dev_screen_req = true;
    } else if ( !strcmp ( str, "tm" ) ) { // Show Term Mode Boot Screen
        show_term_screen_req = true;
    } else if ( !strcmp ( str, "dr" ) ) { // Show Drive Mode Boot Screen
        show_drive_screen_req = true;
    } else if ( !strcmp ( str, "er" ) ) { // Show Error Screen
        show_error_screen_req = true;
    }

    return RL_RELEASE;
}

int main ( void )
{
    ///////////////////////////////////////////
    // LEFTOVER NXP EXAMPLE/BOILERPLATE CODE //
    // * ick *                               //
    BOARD_InitMemory ( ); //
    //                                       //
    /* Board specific RDC settings */ //
    BOARD_RdcInit ( );                //
    //                                       //
    BOARD_InitBootPins ( );     //
    BOARD_BootClockRUN ( );     //
    BOARD_InitDebugConsole ( ); //
    //                                       //
    ///////////////////////////////////////////

    // Emplace resource table for remoteproc
    copyResourceTable ( );

    // Bring up subsystems
    init_hmi ( );
    init_display ( );

    // Show Drift logo immediately
    draw_boot_screen ( );

    // Scan HMI and flush state to shared mem.
    // (To be read by boot_util to detect boot mode.)
    // Cycle a couple times to stabilize model states before systems need them.
    scan_hmi ( );
    scan_hmi ( );
    flush_hmi ( );
    scan_hmi ( );
    flush_hmi ( );

    // Pause for ~2.5 sec.
    // This process started running at system power-on so we need to
    // wait until Linux has finished bringing up remoteproc.
    SDK_DelayAtLeastUs ( 2500000, SDK_DEVICE_MAXIMUM_CPU_CLOCK_FREQUENCY );

    // Once Linux has remoteproc up, we can bring up rpmsg on M7 core which will
    // trigger the Linux rpmsg system to create the endpoint.
    init_rpmsg ( );

    // Once Linux has finished booting and starts executing inittab, it will
    // launch boot_util which will check-in over rpmsg with "bs\0" - boot sentinel.
    // This is super-async, so loop for 10 seconds before timing out.
    int boot_sentinel_counter = 0;
    
    while ( !boot_sentinel ) {
        PRINTF( "boot_sentinel: %d\n\r", boot_sentinel );
        if ( boot_sentinel_counter++ > 10 ) {
            // Boot sentinel wait has timed out - show sad face and hang
            PRINTF ( "M7 timed-out waiting for boot sentinel\n\r" );
            draw_error_screen ( );
            while ( 1 ) { ; } // Make this more power efficient (processor sleep state?)
        }
        // No boot sentinel yet, wait 1 sec then check again.
        SDK_DelayAtLeastUs ( 1000000, SDK_DEVICE_MAXIMUM_CPU_CLOCK_FREQUENCY );
    }

#ifdef MRI_DEBUGGER_ENABLE
    // Enable MRI debugging monitor
    mriInit("0");
#endif

    // boot_util has checked in - Linux has booted and inittab is executing.
    // Assume Linux on A-Core is high-functioning - go operational.
    PRINTF ( "Zero M7 Core going active\n\r" );

    ////////////////////////////
    // Enter operational mode //
    ////////////////////////////

    // Every 100 microsec (1kHz),
    //  - sample the HMI
    //  - process requested HMI flush
    //  - process requested display update
    // The above 3 items are totally async - this system relies
    // on being able to serve the hmi/display requests in a timely
    // manner based on a fast loop here.
    while ( 1 ) {
        // Wait until next tick - rate should be around 1kHz
        // SDK_DelayAtLeastUs(10, SDK_DEVICE_MAXIMUM_CPU_CLOCK_FREQUENCY);

        if ( activate_hmi_req ) {
            activate_hmi_req = false;
            hmi_is_active    = true;
        }
        if ( deactivate_hmi_req ) {
            deactivate_hmi_req = false;
            hmi_is_active      = false;
        }
        // If HMI is active, handle requested flush and read the muxes
        if ( hmi_is_active ) {
            // HMI Mux loop
            scan_hmi ( );
            PRINTF ( "." );

            // If HMI Flush has been requested from A-Cores...
            // (Note this is async w/HMI scan cycle and will only
            // be requested by A-Cores every time an audio buffer ends)
            if ( flush_hmi_req ) {
                PRINTF ( "\n\r" );
                flush_hmi_req = false;
                // Update HMI model and write to shared mem.
                flush_hmi ( );
            }
        }

        // Handle any direct display requests
        if ( show_error_screen_req ) {
            show_error_screen_req = false;
            draw_error_screen ( );
        }
        if ( show_drive_screen_req ) {
            show_drive_screen_req = false;
            draw_drive_screen ( );
        }
        if ( show_dev_screen_req ) {
            show_dev_screen_req = false;
            draw_dev_screen ( );
        }
        if ( show_term_screen_req ) {
            show_term_screen_req = false;
            draw_term_screen ( );
        }

        // If a display update has been requested from A-Cores...
        // (Note that this is async w/HMI scan cycle and will happen
        // at set display frame rate (~50-100Hz))
        if ( update_display_req ) {
            PRINTF ( "upd_req\n\r" );
            update_display_req = false;
            update_display ( );
        }
    }
}

void init_rpmsg ( void )
{
    PRINTF ( "run_rpmsg init\n\r" );
    my_rpmsg             = rpmsg_lite_remote_init ( ( void * )RPMSG_LITE_SHMEM_BASE, RPMSG_LITE_LINK_ID, RL_NO_FLAGS );
    my_rpmsg->link_state = RL_TRUE;

    PRINTF ( "run_rpmsg create ept\n\r" );
    my_ept = rpmsg_lite_create_ept ( my_rpmsg, LOCAL_EPT_ADDR, my_ept_read_cb,
                                     // (void *)&has_received
                                     NULL );

    PRINTF ( "run_rpmsg NS announce\n\r" );
    ( void )rpmsg_ns_announce ( my_rpmsg, my_ept, RPMSG_LITE_NS_ANNOUNCE_STRING, ( uint32_t )RL_NS_CREATE );
}
