#include "log.h"

#include <cstdarg>
#include <cstdio>
#include <cstring>

#include "absolute_file.h"

namespace logging {
namespace {

// Only the plugin worker owns this handle. Keep path lookups out of the
// individual writes between patch operations during SA-MP startup.
HANDLE g_file = INVALID_HANDLE_VALUE;

}  // namespace

void Enable(HMODULE module) {
    Disable();
    char path[MAX_PATH] = {};
    const DWORD length = GetModuleFileNameA(module, path, MAX_PATH);
    if (length == 0 || length >= MAX_PATH)
        return;

    char* dot = std::strrchr(path, '.');
    if (!dot)
        return;

    const size_t used = static_cast<size_t>(dot - path);
    if (used + 5 > MAX_PATH)
        return;

    std::memcpy(dot, ".log", 5);

    g_file = files::CreateBesideModule(path, FILE_SHARE_READ, CREATE_ALWAYS);
}

void Disable() {
    if (g_file != INVALID_HANDLE_VALUE) {
        CloseHandle(g_file);
        g_file = INVALID_HANDLE_VALUE;
    }
}

void Write(const char* format, ...) {
    if (g_file == INVALID_HANDLE_VALUE)
        return;

    char line[512] = {};
    va_list arguments;
    va_start(arguments, format);
    const int length = std::vsnprintf(line, sizeof(line) - 2, format, arguments);
    va_end(arguments);
    if (length <= 0 || static_cast<size_t>(length) >= sizeof(line) - 2)
        return;

    std::memcpy(line + length, "\r\n", 2);

    DWORD written = 0;
    WriteFile(g_file, line, static_cast<DWORD>(length) + 2, &written, nullptr);
}

}  // namespace logging
