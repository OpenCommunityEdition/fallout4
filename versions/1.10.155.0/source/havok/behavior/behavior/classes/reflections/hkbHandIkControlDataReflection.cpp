#include "f4_common.h"
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141de9230
// finishLoadedObjecthkbHandIkControlData   hkbhandikcontroldatareflection.cpp:262
namespace f4m_141de9240 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbHandIkControlData_f() {
}
}   // namespace f4m_141de9240

// @f4 0x141de9240
// cleanupLoadedObjecthkbHandIkControlData   hkbhandikcontroldatareflection.cpp:268
namespace f4m_141de9250 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbHandIkControlData_f() {
}
}   // namespace f4m_141de9250

// @f4 0x141de9250
// hkbHandIkControlData::operator new   hkbhandikcontroldata.h:22
namespace f4m_141de9260 {
class hkbHandIkControlData {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbHandIkControlData::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de9260

// @f4 0x142b01250
// `dynamic initializer for 'hkbHandIkControlDataClass''   hkbhandikcontroldatareflection.cpp:252
namespace f4m_142b01260 {
extern const char hkbHandIkControlData_Default[];
extern unsigned char hkbHandIkControlDataEnums[];
extern unsigned char hkbHandIkControlDataClass_Members_f[];
extern unsigned char hkbHandIkControlDataClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_hkbHandIkControlDataClass()
{
    hkClass_ctor(hkbHandIkControlDataClass_f, "hkbHandIkControlData", 0, 96, 0, 0, hkbHandIkControlDataEnums, 1, hkbHandIkControlDataClass_Members_f, 12, hkbHandIkControlData_Default, 0, 0, 2);
}
}   // namespace f4m_142b01260

// @f4 0x142b012d0
// `dynamic initializer for 'hkbHandIkControlDataClass_Members''   hkbhandikcontroldatareflection.cpp:208
namespace f4m_142b012e0 {
extern void* hkbHandIkControlDataHandleChangeModeEnum;
extern void* DAT_14385a6c0;

void* init_hkbHandIkControlDataClass_Members()
{
    DAT_14385a6c0 = hkbHandIkControlDataHandleChangeModeEnum;
    return hkbHandIkControlDataHandleChangeModeEnum;
}
}   // namespace f4m_142b012e0
