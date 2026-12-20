#pragma once

#include <windows.h>

#include <cstring>

namespace files {

// Mod Loader 0.3.10 redirects the ASI's imported CreateFile even for an
// absolute path when the file does not exist. Only use this for files
// whose location next to the loaded module is already known.
inline HANDLE CreateBesideModule(const char* path, DWORD sharing, DWORD disposition) {
    static const auto create = [] {
        const auto address = GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "CreateFileA");
        decltype(&CreateFileA) function = nullptr;
        static_assert(sizeof(function) == sizeof(address));
        std::memcpy(&function, &address, sizeof(function));
        return function;
    }();
    if (!create)
        return INVALID_HANDLE_VALUE;

    return create(path, GENERIC_WRITE, sharing, nullptr, disposition,
                  FILE_ATTRIBUTE_NORMAL, nullptr);
}

}  // namespace files
