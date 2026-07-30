#pragma once

#define MC_IS_HOST_IN_MINI_GAME (*(int *) 0x109CD8E4 != 0 && *(int *) (*(int *) 0x109CD8E4 + 0x34) != 0 && (*(unsigned int *) 0x10A2B3B4 == 0xEA801C8BU || *(unsigned int *) 0x10A2B3B4 == 0xFB801C8BU))