#include <windows.h>
#include "havok/common/base/system/hardware/hkhardwareinfo.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"

hkCriticalSection::hkCriticalSection(int spinCount) {
    int count = spinCount;
    if (!count)
        count = hkHardwareInfo::calcNumHardwareThreads() * 1000;
    InitializeCriticalSectionAndSpinCount(&m_section, count);
}
