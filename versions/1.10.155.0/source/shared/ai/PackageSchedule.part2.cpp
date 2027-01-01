#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140728f60
// PackageSchedule::Compare   packageschedule.cpp:143
namespace f4m_140728f70 {
struct Entry
{
    uint8_t unknown000;
    uint8_t unknown001;
    uint8_t unknown002;
    uint8_t unknown003;
    uint8_t unknown004;
    uint8_t unknown005[3];
    uint32_t unknown008;
};

uint8_t PackageSchedule_Compare(Entry* first, Entry* second)
{
    if (second == nullptr)
        return 1;
    if (first->unknown001 != second->unknown001)
        return 1;
    if (first->unknown000 != second->unknown000)
        return 1;
    if (first->unknown002 != second->unknown002)
        return 1;
    if (first->unknown003 != second->unknown003)
        return 1;
    if (first->unknown004 != second->unknown004)
        return 1;
    return first->unknown008 != second->unknown008;
}
}   // namespace f4m_140728f70
