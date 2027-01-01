#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <atomic>
#include "BSFixedString.h"

// @f4 0x140a772d0
// BSGFxObject::InvokeT<char const *>   bsgfxobject.h:163
namespace f4m_140a772e0 {
uint64_t BSGFxObject_Invoke(uint64_t, uint64_t, uint32_t, uint64_t, uint32_t);
uint64_t Value_ObjectInterface_ObjectRelease(uint64_t, uint64_t, uint64_t);

void BSGFxObject_InvokeT(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint32_t value2;
        uint64_t value3;
    };
    LocalHelperState1 localState1;
    localState1.value3 = arg3;
    localState1.value1 = 0;
    localState1.value2 = 6;
    BSGFxObject_Invoke(arg1, arg2, 0, reinterpret_cast<uintptr_t>(&localState1), 1);
    const uint32_t value5 = localState1.value2;
    if ((static_cast<uint8_t>((value5 >> 6)) & 1) == 0) {
        return;
    }
    const uint64_t value6 = localState1.value3;
    const uint64_t value7 = localState1.value1;
    Value_ObjectInterface_ObjectRelease(value7, reinterpret_cast<uintptr_t>(&localState1), value6);
    return;
}
}   // namespace f4m_140a772e0

// @f4 0x142bca770
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bca780 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bca780() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bca780
