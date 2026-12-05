#ifndef TWE_WINDOW_HPP
#define TWE_WINDOW_HPP

#include <TWAPI/TWAPI.h>
#include <TWOM/TWOM.h>

extern TWOM_Vector openWindows;
extern TWOM_Vector usedContexts;

bool Init_TWAPI( void );

bool CreateWindow(TWAPI_Window** window, int width, int height, const char* title, int fullscreen);

void Shutdown_TWAPI( void );

#endif