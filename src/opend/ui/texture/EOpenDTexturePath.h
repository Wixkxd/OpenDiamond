#pragma once

#include "EOpenDTextureId.h"

#ifndef __COMPILE_ELF__
extern const char *EOpenDTexturePath[OPEN_D_TEXTURE_COUNT];
#else
#include <utility>
extern std::pair<const char *, unsigned int> EOpenDTexturePath[OPEN_D_TEXTURE_COUNT];
#endif