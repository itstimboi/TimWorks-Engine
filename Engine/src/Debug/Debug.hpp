#ifndef TWE_DEBUG_HPP
#define TWE_DEBUG_HPP

#include <string>
#include <stdint.h>

#define DEBUG_LEVEL_NONE    0x00000000
#define DEBUG_LEVEL_PRINT   0x00000001

bool SetDebugLevel(uint32_t debugLevel);

bool Debug_Print(std::string message, bool endLine = true);

#endif