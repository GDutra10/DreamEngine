#define WIN32_LEAN_AND_MEAN
#define NOMINMAX

#include <Windows.h>

extern "C"
{
    __declspec(dllexport) DWORD NvOptimusEnablement = 1;
}