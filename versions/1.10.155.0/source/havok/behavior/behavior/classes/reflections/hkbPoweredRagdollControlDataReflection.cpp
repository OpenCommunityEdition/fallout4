#include "f4_common.h"
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141de9aa0
// finishLoadedObjecthkbPoweredRagdollControlData   hkbpoweredragdollcontroldatareflection.cpp:158
namespace f4m_141de9ab0 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbPoweredRagdollControlData_f() {
}
}   // namespace f4m_141de9ab0

// @f4 0x141de9ab0
// cleanupLoadedObjecthkbPoweredRagdollControlData   hkbpoweredragdollcontroldatareflection.cpp:164
namespace f4m_141de9ac0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbPoweredRagdollControlData_f() {
}
}   // namespace f4m_141de9ac0

// @f4 0x141de9ac0
// hkbPoweredRagdollControlData::hkbPoweredRagdollControlData   hkbpoweredragdollcontroldata.h:47
namespace f4m_141de9ad0 {
struct Obj_141de9ad0
{
    void* hkbPoweredRagdollControlData_ctor();
};

void* Obj_141de9ad0::hkbPoweredRagdollControlData_ctor()
{
    return this;
}
}   // namespace f4m_141de9ad0

// @f4 0x141de9ad0
// hkbPoweredRagdollControlData::operator new   hkbpoweredragdollcontroldata.h:20
namespace f4m_141de9ae0 {
// src: PC_PDB_2019 0x141de9ae0
class hkbPoweredRagdollControlData {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbPoweredRagdollControlData::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de9ae0

// @f4 0x142b01a10
// `dynamic initializer for 'hkbPoweredRagdollControlDataClass''   hkbpoweredragdollcontroldatareflection.cpp:148
namespace f4m_142b01a20 {
extern unsigned char hkbPoweredRagdollControlData_Default[];
extern unsigned char hkbPoweredRagdollControlDataClass_Members[];
extern unsigned char hkbPoweredRagdollControlDataClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbPoweredRagdollControlDataClass()
{
    hkClass_ctor(hkbPoweredRagdollControlDataClass_f, "hkbPoweredRagdollControlData", 0, 32, 0, 0, 0, 0, hkbPoweredRagdollControlDataClass_Members, 5, hkbPoweredRagdollControlData_Default, 0, 0, 3);
}
}   // namespace f4m_142b01a20
