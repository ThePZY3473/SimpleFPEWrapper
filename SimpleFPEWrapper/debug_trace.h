// Temporary diagnostic sink for the SDL/Cleanroom context-adoption failure on
// Android 7 + MobileGlues. Writes to the launcher's external files dir so the
// trace is readable with adb pull even when logcat is unavailable (VMOS).
#pragma once

namespace SfpewDebug {
void Trace(const char* fmt, ...);
}
