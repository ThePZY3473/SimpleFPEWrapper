// Temporary diagnostic sink; see debug_trace.h.
#include "debug_trace.h"

#include <cstdarg>
#include <cstdio>
#include <cstring>

namespace {
char g_path[256];
bool g_initialized = false;
int g_lines = 0;

void init_path() {
    if (g_initialized) return;
    g_initialized = true;
    char cmd[128] = {};
    FILE* f = fopen("/proc/self/cmdline", "rb");
    if (f) {
        (void) fread(cmd, 1, sizeof(cmd) - 1, f);
        fclose(f);
    }
    char* colon = strchr(cmd, ':');
    if (colon) *colon = '\0';
    if (cmd[0]) snprintf(g_path, sizeof(g_path), "/sdcard/Android/data/%s/files/sfpew_dbg.log", cmd);
}
} // namespace

namespace SfpewDebug {
void Trace(const char* fmt, ...) {
    init_path();
    if (!g_path[0] || g_lines >= 1000) return;
    FILE* f = fopen(g_path, "a");
    if (!f) return;
    ++g_lines;
    va_list args;
    va_start(args, fmt);
    vfprintf(f, fmt, args);
    va_end(args);
    fputc('\n', f);
    fclose(f);
}
} // namespace SfpewDebug
