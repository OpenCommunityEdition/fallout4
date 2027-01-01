#include <windows.h>

extern _RTL_CRITICAL_SECTION g_Lock;
static bool criticalSectionInitialized = false;

void InitCriticalSection() {
    int guard = criticalSectionInitialized;
    if (!guard) {
        InitializeCriticalSection(&g_Lock);
        criticalSectionInitialized = static_cast<unsigned char>(guard | 1);
    }
}
