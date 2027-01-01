#include "f4_common.h"
#include <typeinfo>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESObjectREFR.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <type_traits>
#include <stdint.h>
#include <intrin.h>
#include <atomic>
#include "BSFixedString.h"
#include "BSExtraData.h"

// @f4 0x140058760
// hknpLinearSurfaceVelocity::operator new   hknplinearsurfacevelocity.h:29
namespace f4m_140058760 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hknpLinearSurfaceVelocity_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_140058760

// @f4 0x1400587e0
// hkRefPtr<hknpLinearSurfaceVelocity>::operator=   hkrefptr.inl:109
namespace f4m_1400587e0 {
struct RefObj {
    void** vt;
    volatile long ref;
};

struct Holder {
    RefObj* ptr;
};

void hkRefPtr_op_assign(Holder* self, RefObj* obj)
{
    if (obj && *(uint16_t*)((char*)obj + 0xa) != 0) {
        long old, nv;
        for (;;) {
            old = obj->ref;
            nv = (long)(((((uint32_t)old + 1u) ^ (uint32_t)old) & 0xffffu) ^ (uint32_t)old);
            if (_InterlockedCompareExchange(&obj->ref, nv, old) == old)
                break;
        }
    }
    RefObj* old = self->ptr;
    if (old && *(uint16_t*)((char*)old + 0xa) != 0) {
        long o, nv;
        for (;;) {
            o = old->ref;
            nv = (long)(((((uint32_t)o - 1u) ^ (uint32_t)o) & 0xffffu) ^ (uint32_t)o);
            if (_InterlockedCompareExchange(&old->ref, nv, o) == o)
                break;
        }
        if ((uint16_t)nv == 0) {
            void** vt = old->vt;
            ((void(*)(RefObj*))vt[3])(old);
        }
    }
    self->ptr = obj;
}
}   // namespace f4m_1400587e0

// @f4 0x140059890
// hkRefPtr<hknpLinearSurfaceVelocity>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_140059890 {
struct VT_140059890 { char pad[0x18]; void (*dtor)(void*); };
struct Obj_140059890 { VT_140059890* vt; uint32_t ref; };

void hkRefPtr_setAndDontIncrementRefCount(Obj_140059890** self, Obj_140059890* p)
{
    Obj_140059890* old = *self;
    if (old && old != p && (uint16_t)(old->ref >> 16) != 0) {
        uint32_t o, n;
        do {
            o = old->ref;
            n = (o & 0xffff0000u) | ((o - 1) & 0xffffu);
        } while (_InterlockedCompareExchange((long*)&old->ref, n, o) != o);
        if ((uint16_t)n == 0)
            old->vt->dtor(old);
    }
    *self = p;
}
}   // namespace f4m_140059890
