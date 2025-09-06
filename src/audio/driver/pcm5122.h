#pragma once
#include <stdint.h>

#include "pcm5122_regmap.h"

extern int pcm5122_id;

#define PCM5122_POWER_RESUME 0 //
#define PCM5122_POWER_STBY 16 //
#define PCM5122_POWER_OFF 1 //

#define PCM5122_I2S_FORMAT_32_TDM 19 // 32-bit TDM mode
#define PCM5122_I2S_FORMAT_16_TDM 16 // 16-bit TDM mode
#define PCM5122_I2S_FORMAT_TDM_SLOT_0 0 // TDM Slot 0
#define PCM5122_I2S_FORMAT_TDM_SLOT_16 16 // TDM Slot 0
#define PCM5122_I2S_FORMAT_TDM_SLOT_32 32 // TDM Slot 0

void pcm5122_reset( void );
void pcm5122_unmute( void );
void pcm5122_configure( void );

void pcm5122_print_debug( void );