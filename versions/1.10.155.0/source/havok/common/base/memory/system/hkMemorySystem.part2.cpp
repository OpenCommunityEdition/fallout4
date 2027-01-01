#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141a7ea80
// hkMemorySystem::garbageCollect   hkmemorysystem.cpp:78
namespace f4m_141a7ea90 {
// addr: 0x141a7ea90
// src: reasoned

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct DispatchObject_141a7ea90
{
    virtual void vf00() = 0;
    virtual void vf01() = 0;
    virtual void vf02() = 0;
    virtual void vf03() = 0;
    virtual void vf04() = 0;
    virtual void vf05() = 0;
    virtual void vf06() = 0;
    virtual void vf07() = 0;
    virtual void vf08() = 0;
    virtual void vf09() = 0;
    virtual void vf0a() = 0;
    virtual void vf0b() = 0;
    virtual void first(void* value) = 0;
    virtual void second() = 0;
};

void hkMemorySystem_garbageCollect(DispatchObject_141a7ea90* self)
{
    void* value = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    self->first(value);
    self->second();
}
}   // namespace f4m_141a7ea90

// @f4 0x141a7eb20
// hkMemorySystem::advanceFrame   hkmemorysystem.h:142
namespace f4m_141a7eb30 {
void hkMemorySystem_advanceFrame()
{
}
}   // namespace f4m_141a7eb30

// @f4 0x141a7eb30
// hkMemorySystem::getAllocationCallStack   hkmemorysystem.h:156
namespace f4m_141a7eb40 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkMemorySystem_getAllocationCallStack(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_141a7eb40

// @f4 0x141a7eb40
// hkMemorySystem::getDebugInterface   hkmemorysystem.h:147
namespace f4m_141a7eb50 {
// hkMemorySystem virtual function 16.
int hkMemorySystem_getDebugInterface()
{
    return 0;
}
}   // namespace f4m_141a7eb50

// @f4 0x141a7eb50
// hkMemorySystem::getMemorySnapshot   hkmemorysystem.h:150
namespace f4m_141a7eb60 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkMemorySystem_getMemorySnapshot(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_141a7eb60

// @f4 0x141a7eb60
// hkMemorySystem::isOk   hkmemorysystem.h:168
namespace f4m_141a7eb70 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int hkMemorySystem_isOk()
{
    return 1;
}
}   // namespace f4m_141a7eb70

// @f4 0x141a7eb70
// hkMemorySystem::setHeapScrubValues   hkmemorysystem.h:165
namespace f4m_141a7eb80 {
struct Obj_141a7eb80
{
    void hkMemorySystem_setHeapScrubValues();
};

void Obj_141a7eb80::hkMemorySystem_setHeapScrubValues()
{
}
}   // namespace f4m_141a7eb80
