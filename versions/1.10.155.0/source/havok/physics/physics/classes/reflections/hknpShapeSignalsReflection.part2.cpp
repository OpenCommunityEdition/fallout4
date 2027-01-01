#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141994770
// hknpShapeSignals::staticClass   hknpshapesignalsreflection.cpp:77
namespace f4m_141994780 {
extern unsigned char hknpShapeSignalsClass_f[];

void* hknpShapeSignals_staticClass()
{
    return hknpShapeSignalsClass_f;
}
}   // namespace f4m_141994780

// @f4 0x141994780
// cleanupLoadedObjecthknpShapeSignals   hknpshapesignalsreflection.cpp:84
namespace f4m_141994790 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkSignal_destroy(void*);

void cleanupLoadedObjecthknpShapeSignals_f(Object* apArg1)
{
    hkSignal_destroy(&apArg1->m8);
    hkSignal_destroy(apArg1);
}
}   // namespace f4m_141994790

// @f4 0x1419947e0
// hknpShapeSignals::`scalar deleting destructor'
namespace f4m_1419947f0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkSignal_destroy(void* object);

struct ThreadContext_1419947f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* allocator;
};

struct AllocatorDispatch_1419947f0
{
    virtual void unk00();
    virtual void unk08();
    virtual void release(void* object, uint32_t flags);
};

void* hknpShapeSignals_scalar_deleting_destructor(void* object, uint32_t flags)
{
    hkSignal_destroy((char*)object + 8);
    hkSignal_destroy(object);

    if ((flags & 1) != 0 && object != 0)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadContext_1419947f0* context = (ThreadContext_1419947f0*)tls;
        AllocatorDispatch_1419947f0* dispatch = (AllocatorDispatch_1419947f0*)context->allocator;
        void** vtable = *(void***)dispatch;
        ((void (*)(void*, void*, uint32_t))vtable[2])(dispatch, object, 0x10);
    }

    return object;
}
}   // namespace f4m_1419947f0

// @f4 0x142ae3c80
// `dynamic initializer for 'hknpShapeSignalsClass''   hknpshapesignalsreflection.cpp:74
namespace f4m_142ae3c90 {
extern unsigned char hknpShapeSignalsEnums[];
extern unsigned char hknpShapeSignalsClass_Members[];
extern unsigned char hknpShapeSignalsClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpShapeSignalsClass()
{
    hkClass_ctor(hknpShapeSignalsClass_f, "hknpShapeSignals", 0, 16, 0, 0, hknpShapeSignalsEnums, 1, hknpShapeSignalsClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae3c90
