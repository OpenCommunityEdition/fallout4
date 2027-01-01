#include "f4_common.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x14078a510
// BSNavmeshSearchHideFilter::BSNavmeshSearchHideFilter   navmeshsearchhide.cpp:105
namespace f4m_14078a520 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x1b8];
	unsigned __int64 u1c0;
};

extern void* DAT_142d002e0[];
void BSNavmeshSearchFilters_ctor();

Object* BSNavmeshSearchHideFilter_ctor(Object* apThis, void*, void*, void*, unsigned __int64 auiArg4)
{
	BSNavmeshSearchFilters_ctor();
	apThis->pVtable = DAT_142d002e0;
	apThis->u1c0 = auiArg4;
	return apThis;
}
}   // namespace f4m_14078a520

// @f4 0x14078a550
// BSNavmeshSearchFilters::~BSNavmeshSearchFilters
namespace f4m_14078a560 {
extern "C" void BSTArrayRefCounted_DecRefCount(void* self);
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArray_dtor(void* self);
extern "C" void INavmeshSearchFilterSet_dtor(void* self);

struct Cls_14078a560 {
    uint8_t unk00[0x10];
    uint8_t unk10[0x128];
    void* unk_138;
    uint8_t unk140[0x18];
    uint32_t unk_158;
    uint32_t unk_15c;
    void* unk_160;
    uint8_t unk168[0x48];
    void* unk_1b0;
};

struct RefCounted_14078a560 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void BSNavmeshSearchFilters_dtor(Cls_14078a560* self)
{
    void* p = self->unk_1b0;
    if (p != nullptr) {
        BSTArrayRefCounted_DecRefCount(p);
    }

    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x158;
    void* rax;
    if (*reinterpret_cast<uint32_t*>(rbx) & 0x80000000U) {
        rax = rbx + 8;
    } else {
        rax = *reinterpret_cast<void**>(rbx + 8);
    }
    if (rax != nullptr) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(rbx);
        *reinterpret_cast<uint32_t*>(rbx + 0x48) = 0;
    }
    BSTArrayBase_dtor(rbx + 0x48);

    void* rc = self->unk_138;
    if (rc != nullptr) {
        if (_InterlockedDecrement(&reinterpret_cast<RefCounted_14078a560*>(rc)->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
        }
    }

    BSTArray_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    INavmeshSearchFilterSet_dtor(self);
}
}   // namespace f4m_14078a560

// @f4 0x14078a600
// BSNavmeshSearchHideFilter::`scalar deleting destructor'
namespace f4m_14078a610 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSNavmeshSearchFilters_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSNavmeshSearchHideFilter_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSNavmeshSearchFilters_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14078a610
