#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <cstdint>

// @f4 0x1419b9eb0
// hkRefPtr<hkbBoneWeightArray>::operator=   hkrefptr.inl:73
namespace f4m_1419b9ec0 {
// src: PC_PDB_2019 0x14165cd30 (twin 0x1419b9ec0)

struct hkRefObj_1419b9ec0 {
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
                typedef void (*DtorFn)(const hkRefObj_1419b9ec0*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr_1419b9ec0 {
    const hkRefObj_1419b9ec0* m_pntr;

    void hkRefPtr_op_assign(const hkRefPtr_1419b9ec0& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call_1419b9ec0(hkRefPtr_1419b9ec0* a, const hkRefPtr_1419b9ec0& b) {
    a->hkRefPtr_op_assign(b);
}
}   // namespace f4m_1419b9ec0
