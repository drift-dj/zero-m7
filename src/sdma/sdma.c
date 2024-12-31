#include "fsl_sdma.h"

#include "sdma.h"

#define EXAMPLE_DMA             SDMAARM3
#define EXAMPLE_CHANNEL         (1)

// AT_NONCACHEABLE_SECTION_ALIGN(sai_sdma_handle_t txHandle, 4);
// AT_NONCACHEABLE_SECTION_ALIGN(sdma_handle_t dmaHandle, 4);
// AT_NONCACHEABLE_SECTION_ALIGN(sdma_context_data_t context, 4);

void init_sdma( void ) {
    // sdma_config_t dmaConfig = {0};
    // SDMA_GetDefaultConfig(&dmaConfig);
    // dmaConfig.ratio = kSDMA_ARMClockFreq;

    // SDMA_Init(SDMAARM3, &dmaConfig);
    // SDMA_CreateHandle(&dmaHandle, SDMAARM3, 1, &context);
    // SDMA_SetChannelPriority(SDMAARM3, 1, 2);
}