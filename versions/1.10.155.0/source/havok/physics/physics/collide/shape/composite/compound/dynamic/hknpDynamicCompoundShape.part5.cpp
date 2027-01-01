#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include <xmmintrin.h>
#include <cstdint>
#include <emmintrin.h>
#include "havok_base.h"

// @f4 0x14165ccd0
// hknpDynamicCompoundShape::operator delete   hknpdynamiccompoundshape.h:28
namespace f4m_14165cce0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hknpDynamicCompoundShape_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14165cce0

// @f4 0x14165cd20
// hkRefPtr<hknpShape const >::operator=   hkrefptr.inl:73
namespace f4m_14165cd30 {
// src: PC_PDB_2019 0x14165cd30 (twin 0x14165cd30)

struct hkRefObj_14165cd30 {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj_14165cd30*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr_14165cd30 {
    const hkRefObj_14165cd30* m_pntr;

    void hkRefPtr_op_assign(const hkRefPtr_14165cd30& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call_14165cd30(hkRefPtr_14165cd30* a, const hkRefPtr_14165cd30& b) {
    a->hkRefPtr_op_assign(b);
}
}   // namespace f4m_14165cd30

// @f4 0x14165cfe0
// hknpDynamicCompoundShape::getType   hknpdynamiccompoundshape.h:98
namespace f4m_14165cff0 {
// Virtual slot 1 of CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>:
// a constant accessor returning 8.
int hknpDynamicCompoundShape_getType()
{
    return 8;
}
}   // namespace f4m_14165cff0

// @f4 0x14165cff0
// hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>::invalid   hkhandle.h:78
namespace f4m_14165d000 {
struct Object;

struct Object
{
    unsigned short m0; // +0x0
};


Object* hkHandle_invalid(Object* apArg1)
{
    apArg1->m0 = 0x7fff;
    return apArg1;
}
}   // namespace f4m_14165d000
