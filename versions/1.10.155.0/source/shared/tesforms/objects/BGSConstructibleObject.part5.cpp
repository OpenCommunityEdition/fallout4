#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1402e9820
// BSScrapArray<CALCED_OBJECT>::BSScrapArray<CALCED_OBJECT>   bsscraparray.inl:23
namespace f4m_1402e9830 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1402e9830 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1402e9830* BSScrapArray_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls1402e9830* Cls1402e9830::BSScrapArray_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1402e9830

// @f4 0x1402e9850
// BSTArray<CALCED_OBJECT,BSScrapArrayAllocator>::BSTArray<CALCED_OBJECT,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1402e9860 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1402e9860 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1402e9860* BSTArray_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls1402e9860* Cls1402e9860::BSTArray_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1402e9860
