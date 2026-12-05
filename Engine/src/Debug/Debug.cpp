#include "Debug.hpp"
#include <iostream>

static uint32_t Debug_Level = DEBUG_LEVEL_PRINT;

bool SetDebugLevel(uint32_t debugLevel)
{
    Debug_Level = debugLevel;

    if(debugLevel != DEBUG_LEVEL_NONE || debugLevel != DEBUG_LEVEL_PRINT)
    {
        return false;
    }

    return true;
}

bool Debug_Print(std::string message, bool endLine)
{
    if(Debug_Level == DEBUG_LEVEL_NONE)
    {
        return false;
    }
    else
    {
        if (endLine)
        {
            std::cout << message << std::endl;
        }
        else
        {
            std::cout << message;
        }
    }

    return true;
}