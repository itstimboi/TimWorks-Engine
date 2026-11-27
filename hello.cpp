#include <Windows.h>
#include <iostream>

int main()
{
    std::cout << "Attempting to load engine DLL..." << std::endl;

    HMODULE dll = LoadLibraryA(
        "TimWorks-Engine-0.0.1-x64.dll"
    );

    if (!dll)
    {
        DWORD error = GetLastError();

        std::cout << "FAILED!" << std::endl;
        std::cout << "Windows error: " << error << std::endl;

        char* message = nullptr;

        FormatMessageA(
            FORMAT_MESSAGE_ALLOCATE_BUFFER |
            FORMAT_MESSAGE_FROM_SYSTEM |
            FORMAT_MESSAGE_IGNORE_INSERTS,
            nullptr,
            error,
            0,
            (LPSTR)&message,
            0,
            nullptr
        );

        if (message)
        {
            std::cout << message << std::endl;
            LocalFree(message);
        }

        return 1;
    }

    std::cout << "Engine DLL loaded successfully!" << std::endl;

    FreeLibrary(dll);

    return 0;
}