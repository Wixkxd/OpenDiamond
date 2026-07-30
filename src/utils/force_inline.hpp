#include "OpenDiamondConfig.h"

#ifdef COMPILE_DEBUG_MODE_ENABLED
#define FORCE_INLINE inline
#else
#define FORCE_INLINE __attribute__((always_inline)) inline
#endif