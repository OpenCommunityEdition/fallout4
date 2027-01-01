#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1400de990
// MapMarkerData::Compare   mapmarkerdata.cpp:210
namespace f4m_1400de990 {
bool TESFullName_CompareComponent(void*, void*);

bool MapMarkerData_Compare(void* apArg1, void* apArg2)
{
    bool result = TESFullName_CompareComponent(apArg1, apArg2);
    if (result)
    {
        return true;
    }

    uint8_t flag1 = *(uint8_t*)((uint8_t*)apArg1 + 0x10);
    uint8_t flag2 = *(uint8_t*)((uint8_t*)apArg2 + 0x10);
    if (flag1 != flag2)
    {
        return true;
    }

    uint16_t type1 = *(uint16_t*)((uint8_t*)apArg1 + 0x12);
    uint16_t type2 = *(uint16_t*)((uint8_t*)apArg2 + 0x12);
    if (type1 != type2)
    {
        return true;
    }

    return false;
}
}   // namespace f4m_1400de990
