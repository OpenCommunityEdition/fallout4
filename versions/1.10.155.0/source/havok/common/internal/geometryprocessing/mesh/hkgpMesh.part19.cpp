#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include <cstdint>
#include <windows.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <type_traits>

// @f4 0x141962c00
// hkInplaceArray<unsigned __int64,2,hkContainerHeapAllocator>::operator=   hkarray.inl:648
namespace f4m_141962c10 {
struct hkMemoryAllocator_141962c10 {
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" {
    extern char hkContainerHeapAllocator_s_alloc[];
}

struct hkArray_141962c10 {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray_141962c10& operator=(const hkArray_141962c10& a);
};

// src: PC_PDB_2019 0x141962c10
hkArray_141962c10& hkArray_141962c10::operator=(const hkArray_141962c10& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator_141962c10*)hkContainerHeapAllocator_s_alloc)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator_141962c10*)hkContainerHeapAllocator_s_alloc)->bufAlloc(req);
        m_capacityAndFlags = req / (int)sizeof(void*);
    }
    int n = a.m_size;
    m_size = n;
    void** dst = m_data;
    void** src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace f4m_141962c10
