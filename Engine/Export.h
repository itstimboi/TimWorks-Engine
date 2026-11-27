#ifndef TWE_EXPORT_H
#define TWE_EXPORT_H

#ifdef TWE_BUILD_DLL
    #define TWE_API __declspec(dllexport)
#else
    #define TWE_API __declspec(dllimport)
#endif

#endif