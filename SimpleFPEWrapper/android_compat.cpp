// Android 7 (API 24/25) compatibility shims.
//
// libc adds nl_langinfo in API 26, but libc++'s locale glue - pulled in by
// glslang and SPIRV-Cross - references it unconditionally even when the
// library is built with a lower platform. The AAR declares minSdk 26, while
// the launcher this build ships with runs on a 24 floor, so the .so would
// fail to load on Android 7 with "cannot locate symbol nl_langinfo".
//
// Only the codeset answer is meaningful here: the translator never localizes
// user text, and "UTF-8" is what Android uses anyway. Defining the symbol in
// the library itself keeps the linker's --no-undefined check satisfied and
// lets the same binary load on both 7.0+ and 8.0+.
#include <cstddef>

extern "C" char *nl_langinfo(int item) {
    (void) item;
    return (char *) "UTF-8";
}
