#include "f4_common.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x14078a010
// NavMeshSearchHide::NavMeshSearchHide   navmeshsearchhide.cpp:139
namespace f4m_14078a020 {
// src: RTTI
struct NavMeshSearchHide;

void BSNavmeshSearch_ctor(NavMeshSearchHide* self);

// src: RTTI
struct NavMeshSearchHide
{
    void* vtable;
    uint8_t unk08[0x1b0 - 0x08];
    void* unk1b0;                 
    void* unk1b8;                 
    uint8_t unk1c0[0x1e0 - 0x1c0];
    void* unk1e0;                 
    void* unk1e8;                 
};

extern char DAT_142d002c0;

NavMeshSearchHide* NavMeshSearchHide_ctor(NavMeshSearchHide* self, void* arg1, void* arg2, void* arg3, void* arg4)
{
    BSNavmeshSearch_ctor(self);
    self->vtable = &DAT_142d002c0;
    self->unk1b8 = arg1;
    self->unk1e0 = arg3;
    self->unk1e8 = arg2;
    return self;
}
}   // namespace f4m_14078a020

// @f4 0x14078a080
// NavMeshSearchHide::~NavMeshSearchHide   navmeshsearchhide.cpp:145
namespace f4m_14078a090 {
struct DispatchObject14078a090 { const void* dispatch; };
extern const char DAT_142d002c0[];
void BSNavmeshSearch_dtor(DispatchObject14078a090* self);

void NavMeshSearchHide_dtor(DispatchObject14078a090* self)
{
    self->dispatch = DAT_142d002c0;
    BSNavmeshSearch_dtor(self);
}
}   // namespace f4m_14078a090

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

// @f4 0x14078a660
// NavMeshSearchHide::`scalar deleting destructor'
namespace f4m_14078a670 {
// NavMeshSearchHide, virtual slot 0 (scalar deleting destructor): resets the vtable, runs the base search teardown
// and, when bit 0 of the flags is set, returns the object's memory to the pooled heap.

struct HeapPool14078a670
{
	void MemoryManager_UpdateInitState(int32_t* a_initState);
	void MemoryManager_Deallocate(void* a_memory, int32_t a_flags);
};

extern HeapPool14078a670 DAT_1438cc980;
extern int32_t DAT_1438cce00;

class NavMeshSearchHide
{
public:
	virtual NavMeshSearchHide* NavMeshSearchHide_scalar_deleting_destructor(uint32_t a_flags);

	~NavMeshSearchHide() { BSNavmeshSearch_dtor(); }

	void BSNavmeshSearch_dtor();

	uint64_t unk08;  // 08
};

// src: RTTI (NavMeshSearchHide, virtual slot 0)
NavMeshSearchHide* NavMeshSearchHide::NavMeshSearchHide_scalar_deleting_destructor(uint32_t a_flags)
{
	this->NavMeshSearchHide::~NavMeshSearchHide();
	if (a_flags & 1) {
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
		DAT_1438cc980.MemoryManager_Deallocate(this, 0);
	}
	return this;
}
}   // namespace f4m_14078a670

// @f4 0x14078a6c0
// BSNavmeshSearchHideFilter::CanCrossEdge   navmeshsearchhide.cpp:113
namespace f4m_14078a6d0 {
// First-stage hide-filter test on the search object.
extern bool BSNavmeshSearchFilters_CanCrossEdge(void* self, void* arg1, void* arg2);

// Second-stage test performed on the nested filter state at offset 0x1c0.
extern bool NavmeshSearchHideFilter_CanCrossEdge(void* state, void* arg1, void* arg2);

bool BSNavmeshSearchHideFilter_CanCrossEdge(void* self, void* arg1, void* arg2)
{
    if (BSNavmeshSearchFilters_CanCrossEdge(self, arg1, arg2))
        if (NavmeshSearchHideFilter_CanCrossEdge((char*)self + 0x1c0, arg1, arg2))
            return true;
    return false;
}
}   // namespace f4m_14078a6d0

// @f4 0x142a65d00
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a65d10 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a65d10

// @f4 0x142a65d20
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a65d30 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a65d30

// @f4 0x142a65d40
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a65d50 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a65d50

// @f4 0x142a65d60
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a65d70 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a65d70

// @f4 0x142a65d80
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a65d90 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a65d90
