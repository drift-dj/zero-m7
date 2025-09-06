#pragma once
#include <stdint.h>

#include "pcm186x_regmap.h"

#define PCM1865_TDM_FRAME_BITS 256
#define PCM1865_TDM_FRAME_BYTES 32
#define PCM1865_TDM_FRAME_WORDS 8

extern int pcm1865_id;

void pcm1865_reset( void );
void pcm1865_configure( void );
void pcm1865_print_debug( void );