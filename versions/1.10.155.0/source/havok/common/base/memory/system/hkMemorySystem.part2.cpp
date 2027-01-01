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
