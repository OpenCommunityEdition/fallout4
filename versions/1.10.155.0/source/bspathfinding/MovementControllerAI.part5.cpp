#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"

// @f4 0x1424ef2c0
// BSTArray<BSTTuple<BSFixedString,IMovementInterface *>,BSTSmallArrayHeapAllocator<176> >::Add<BSFixedString const &,IMovementInterface *>   bstarray.inl:641
namespace f4m_1424ef2d0 {
extern void* DAT_14302f110;
extern void* DAT_142c496c8;
extern uint32_t BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void BSFixedString_ctor(void* a1, void* a2);

struct Functor_1424ef2d0 {
    void* m_o00;
    void* m_o08;
};

uint32_t BSTArray_Add(void* a1, void* a2, uint64_t a3) {
    Functor_1424ef2d0 functor;
    functor.m_o00 = &DAT_14302f110;
    functor.m_o08 = a1;
    uint32_t idx = BSTArrayBase_AddUninitialized((char*)a1 + 0xb8, &functor, *(uint32_t*)a1 & 0x7FFFFFFF, 0x10);
    functor.m_o00 = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        char* base = (*(uint32_t*)a1 & 0x80000000) ? ((char*)a1 + 8) : *(char**)((char*)a1 + 8);
        char* elem = base + (uint64_t)idx * 0x10;
        if (elem) {
            BSFixedString_ctor(elem, a2);
            *(uint64_t*)(elem + 8) = a3;
        }
    }
    return idx;
}
}   // namespace f4m_1424ef2d0
