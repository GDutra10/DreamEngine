#include "Platform.h"

#include <stdexcept>
#include <string>

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX

#include <Windows.h>

using namespace DreamEngine::Core::Platform;

std::filesystem::path Platform::GetExecutablePath()
{
    std::wstring buffer(260, L'\0');

    while (true)
    {
        const DWORD length = GetModuleFileNameW(nullptr, buffer.data(), static_cast<DWORD>(buffer.size()));

        if (length == 0)
        {
            throw std::runtime_error("Failed to resolve executable path. Error code: " + std::to_string(GetLastError()));
        }

        if (length < buffer.size())
        {
            buffer.resize(length);

            return std::filesystem::path(buffer);
        }

        buffer.resize(buffer.size() * 2);
    }
}

std::filesystem::path Platform::GetExecutableDirectory()
{
    return GetExecutablePath().parent_path();
}

bool Platform::ArePathComponentsEqual(const std::filesystem::path& first, const std::filesystem::path& second)
{
    const int result = CompareStringOrdinal(first.c_str(), -1, second.c_str(), -1, TRUE);

    if (result == 0)
        throw std::runtime_error("Could not compare path components");

    return result == CSTR_EQUAL;
}
