#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "Setting.h"
#include <new>
#include "BSSpinLock.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include <string.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <float.h>
#include "MemoryManager.h"
#include <stddef.h>
#include <cstdint>

// @f4 0x1407617d0
// BSScrapArray<TESObjectCELL *>::BSScrapArray<TESObjectCELL *>   bsscraparray.inl:23
namespace f4m_1407617e0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1407617e0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1407617e0* BSScrapArray_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls1407617e0* Cls1407617e0::BSScrapArray_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1407617e0

// @f4 0x140761850
// BSTArray<TESObjectCELL *,BSScrapArrayAllocator>::BSTArray<TESObjectCELL *,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_140761860 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140761860 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140761860* BSTArray_ctor_2();
};

extern void BSTArrayBase_ctor(void*);

Cls140761860* Cls140761860::BSTArray_ctor_2()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_140761860
