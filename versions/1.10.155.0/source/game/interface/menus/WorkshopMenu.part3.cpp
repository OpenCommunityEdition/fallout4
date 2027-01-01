#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include <intrin.h>
#include "TESForm.h"
#include <string.h>
#include <cstdint>
#include "NiRefObject.h"
#include <type_traits>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <math.h>
#include <cstring>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140bedde0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140beddf0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140beddf0

// @f4 0x140bede30
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bede40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140bede40

// @f4 0x140bf9b20
// <lambda_a19fbef3dd7a2fb3520778f9d0f18793>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bf9b30 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_a19fbef3_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bf9b30

// @f4 0x140bf9ba0
// <lambda_dd38faa96a7a814c2476c870b8bcc1ae>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bf9bb0 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_dd38faa9_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bf9bb0

// @f4 0x140bf9c20
// <lambda_bca58df6215d37a2d48613eba47e9c6e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bf9c30 {
extern unsigned char* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_4(void* apList, void* apObject, unsigned int auiValue);

bool lambda_bca58df6_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_4(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bf9c30

// @f4 0x140bf9de0
// <lambda_88470b574d7dbad0a43b55c45f800126>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bf9df0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_88470b57_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140bf9df0

// @f4 0x140bf9e30
// <lambda_88470b574d7dbad0a43b55c45f800126>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140bf9e40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_88470b57(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140bf9e40

// @f4 0x140bf9ee0
// <lambda_083309fed70abd63f213dd242525f285>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bf9ef0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_083309fe_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140bf9ef0

// @f4 0x140bf9f00
// <lambda_083309fed70abd63f213dd242525f285>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140bf9f10 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void BSResource_EntryDB_Force_2(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_083309fe(EventSink* sink)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140bf9f10

// @f4 0x140bfba80
// BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>,NiPoint3>,BSTArrayHeapAllocator>::Add<nsInventory3DManager::WorkshopMenuItemLoadTask *,NiPoint3>   bstarray.inl:641
namespace f4m_140bfba90 {
// addr: 0x140bfba90
// src: PC_PDB_2019 0x140bfba90
// src: public symbol BSTArray Add of a workshop menu item load task and a point

struct NiPoint3_140bfba90
{
    float x;  // 0x00
    float y;  // 0x04
    float z;  // 0x08
};

class WorkshopMenuItemLoadTask_140bfba90;

struct LoadTaskArray_140bfba90 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;  // 0x10
};

void BSTArray_ConstructItems(LoadTaskArray_140bfba90* arr, unsigned int auiIndex, unsigned int auiCount,
                   WorkshopMenuItemLoadTask_140bfba90* aP0, NiPoint3_140bfba90 const& aP1);

unsigned int BSTArray_Add_3(LoadTaskArray_140bfba90* arr, WorkshopMenuItemLoadTask_140bfba90* aP0,
                           NiPoint3_140bfba90 aP1)
{
    unsigned int cap = arr->capacity;
    unsigned int index = arr->base.AddUninitialized(
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(arr), cap, 0x18);
    if (index != 0xffffffff)
    {
        NiPoint3_140bfba90 point;
        point.x = aP1.x;
        point.y = aP1.y;
        point.z = aP1.z;
        BSTArray_ConstructItems(arr, index, 1, aP0, point);
    }
    return index;
}
}   // namespace f4m_140bfba90

// @f4 0x140bfbf40
// BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>,NiPoint3>,BSTArrayHeapAllocator>::ConstructItems<nsInventory3DManager::WorkshopMenuItemLoadTask *,NiPoint3>   bstarray.inl:1366
namespace f4m_140bfbf50 {
namespace nsInventory3DManager {
class NewInventoryMenuItemLoadTask {
public:
    virtual ~NewInventoryMenuItemLoadTask();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    long DecRefCount() {
        return _InterlockedDecrement(&refCount);
    }

private:
    unsigned char taskState[0x28];
    long refCount;
};
class WorkshopMenuItemLoadTask : public NewInventoryMenuItemLoadTask {};
}

template <class T> class NiPointer {
public:
    NiPointer(T* task) : ptr(task) {
        if (task)
            task->IncRefCount();
    }
    NiPointer(const NiPointer& other) : ptr(other.ptr) {
        T* task = other.ptr;
        if (task)
            task->IncRefCount();
        ptr = task;
    }

    ~NiPointer() {
        T* task = ptr;
        if (task) {
            const long newRefCount = task->DecRefCount();
            if (newRefCount == 0)
                delete task;
        }
    }

private:
    T* ptr;
};

class NiPoint3 { public: float x, y, z;
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};
template<class First, class Second>
struct BSTTuple {
    First first;
    Second second;
    BSTTuple(const First& a, const Second& b) : first(a), second(b) {}
};
typedef BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3> LoadEntry;

typedef nsInventory3DManager::WorkshopMenuItemLoadTask WorkshopTask;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1);
};

template<> template<>
// src: PC_PDB_2019 0x140bfbf50
void BSTArray<LoadEntry, BSTArrayHeapAllocator>::ConstructItems<WorkshopTask*, NiPoint3>(
    unsigned aiStartIndex, unsigned aiCount, WorkshopTask* aP0, NiPoint3 aP1)
{
    LoadEntry* next = static_cast<LoadEntry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) LoadEntry(aP0, aP1);
}
}   // namespace f4m_140bfbf50

// @f4 0x140bfe2c0
// BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>,NiPoint3>,BSTArrayHeapAllocator>::BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>,NiPoin   bstarray.inl:43
namespace f4m_140bfe2d0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140bfe2d0

// @f4 0x140bfe810
// nsInventory3DManager::NewInventoryMenuItemLoadTask::NewInventoryMenuItemLoadTask   inventory3dmanager.h:258
namespace f4m_140bfe820 {
struct NewInventoryMenuItemLoadTask;

struct NewInventoryMenuItemLoadTask
{
    void* m0; // +0x0
    uint8_t pad8[0x58];
    void* m60; // +0x60
    uint8_t pad68[0x20];
    unsigned int m88; // +0x88
    uint8_t pad8c[0x1c];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0x7];
    unsigned int mb0; // +0xb0
    uint8_t padb4[0x4];
    void* mb8; // +0xb8
    void* mc0; // +0xc0
    void* mc8; // +0xc8
    void* md0; // +0xd0
    void* md8; // +0xd8
    void* me0; // +0xe0
    float me8; // +0xe8
    int mec; // +0xec
    int mf0; // +0xf0
};

extern unsigned char DAT_142c6f038[];
extern unsigned char DAT_142c6f0f0[];
extern unsigned char DAT_142d28c78[];
extern unsigned char DAT_142d28d30[];
void BSTArrayBase_ctor(void*);
void BSQueuedResourceCollectionBase_ctor(void*, int, int, unsigned char);

void* nsInventory3DManager_NewInventoryMenuItemLoadTask_ctor(NewInventoryMenuItemLoadTask* apThis, void* apFormToLoad, void* apBound, void* apTempRef, int auiUniqueIndex, float afAlpha, int aCount)
{
    BSQueuedResourceCollectionBase_ctor(apThis, 0 + 3, 0, 1);
    apThis->m0 = DAT_142c6f038;
    apThis->m60 = DAT_142c6f0f0;
    apThis->m88 = 0x80000000;
    BSTArrayBase_ctor(&apThis->ma8);
    apThis->mb0 = 0xffffffff;
    apThis->m0 = DAT_142d28c78;
    apThis->m60 = DAT_142d28d30;
    apThis->mb8 = 0;
    apThis->mc0 = 0;
    apThis->mc8 = 0;
    (&apThis->me8)[0] = afAlpha;
    apThis->md0 = apFormToLoad;
    apThis->mec = auiUniqueIndex;
    apThis->md8 = apBound;
    apThis->me0 = apTempRef;
    apThis->mf0 = aCount;
    return apThis;
}
}   // namespace f4m_140bfe820

// @f4 0x140bfe900
// nsInventory3DManager::WorkshopMenuItemLoadTask::WorkshopMenuItemLoadTask   inventory3dmanager.h:299
namespace f4m_140bfe910 {
uint64_t nsInventory3DManager_NewInventoryMenuItemLoadTask_ctor(float, uint64_t, uint64_t, uint64_t, uint32_t, float, uint32_t);

extern unsigned char DAT_142d28d58[];
extern unsigned char DAT_142d28e10[];

uint64_t nsInventory3DManager_WorkshopMenuItemLoadTask_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, float arg6, uint64_t arg7)
{
    nsInventory3DManager_NewInventoryMenuItemLoadTask_ctor(arg6, arg2, arg3, arg4, static_cast<uint32_t>(arg5), arg6, static_cast<uint32_t>(arg7));
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d28d58);
    *reinterpret_cast<uint64_t*>(arg1 + 0x60) = reinterpret_cast<uintptr_t>(DAT_142d28e10);
    return arg1;
}
}   // namespace f4m_140bfe910

// @f4 0x140bff590
// BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>,NiPoint3>::`scalar deleting destructor'
namespace f4m_140bff5a0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTTuple_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 48)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140bff5a0

// @f4 0x140bff660
// nsInventory3DManager::NewInventoryMenuItemLoadTask::`scalar deleting destructor'
namespace f4m_140bff670 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace nsInventory3DManager {
    class NewInventoryMenuItemLoadTask;
}

void nsInventory3DManager_NewInventoryMenuItemLoadTask_dtor(nsInventory3DManager::NewInventoryMenuItemLoadTask* object);  // nsInventory3DManager::NewInventoryMenuItemLoadTask's destructor

// src: RTTI (slot 0 of nsInventory3DManager::NewInventoryMenuItemLoadTask's vtable, .?AVNewInventoryMenuItemLoadTask@nsInventory3DManager@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(nsInventory3DManager::NewInventoryMenuItemLoadTask* object, unsigned int flags)
{
    nsInventory3DManager_NewInventoryMenuItemLoadTask_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140bff670

// @f4 0x140bff790
// nsInventory3DManager::WorkshopMenuItemLoadTask::`scalar deleting destructor'
namespace f4m_140bff7a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace nsInventory3DManager {
    class WorkshopMenuItemLoadTask;
}

void nsInventory3DManager_WorkshopMenuItemLoadTask_dtor(nsInventory3DManager::WorkshopMenuItemLoadTask* object);  // nsInventory3DManager::WorkshopMenuItemLoadTask's destructor

// src: RTTI (slot 0 of nsInventory3DManager::WorkshopMenuItemLoadTask's vtable, .?AVWorkshopMenuItemLoadTask@nsInventory3DManager@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(nsInventory3DManager::WorkshopMenuItemLoadTask* object, unsigned int flags)
{
    nsInventory3DManager_WorkshopMenuItemLoadTask_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140bff7a0

// @f4 0x140bff9e0
// BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>,NiPoint3>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140bff9f0 {
struct Object;
struct Arg1;
struct Elem2_0;
struct Type3_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	Type3_0* p0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
};

struct Elem2_0
{
	Type3_0* p0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	char pad14[0x4];
};

struct Type3_0
{
	char pad00[0x30];
	volatile long u30;
};



unsigned int BSTArray_Add_4(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x18);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->p0 = apArg1->p0;
	Type3_0* v3 = (Type3_0*)apArg1->p0;
	if (v3)
	{
	_InterlockedIncrement(&v3->u30);
	}
	v2->p0 = v3;
	v2->u8 = apArg1->u8;
	v2->uc = apArg1->uc;
	v2->u10 = apArg1->u10;
	}
	}
	return v1;
}
}   // namespace f4m_140bff9f0

// @f4 0x140bffaf0
// BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>,NiPoint3>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140bffb00 {
struct BSTTupleNiPointerNsInventory3DManager_NewInventoryMenuItemLoadTaskNiPoint3;  // BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>,NiPoint3>

// BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>,NiPoint3>, BSTArrayHeapAllocator>
struct BSTTupleNiPointerNsInventory3DManager_NewInventoryMenuItemLoadTaskNiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleNiPointerNsInventory3DManager_NewInventoryMenuItemLoadTaskNiPoint3Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>,NiPoint3>) */);
}
}   // namespace f4m_140bffb00

// @f4 0x140bffd80
// BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>,NiPoint3>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140bffd90 {
class RefCounted {
public:
    virtual void DeleteThis(int32_t flags);
    uint8_t m_pad08[0x28];
    long m_count;
};
struct Element { RefCounted* m_pRef; uint8_t m_pad08[0x10]; };
struct ElementArray { Element* m_pData; };

void ReleaseRange(ElementArray* self, uint32_t index, uint32_t count)
{
    Element* element = self->m_pData + index;
    if (count == 0)
        return;
    size_t remaining = count;
    do {
        RefCounted* ref = element->m_pRef;
        if (ref != NULL) {
            long left = _InterlockedDecrement(&ref->m_count);
            if (left == 0)
                ref->DeleteThis(1);
        }
        element = (Element*)((char*)element + 0x18);
    } while (--remaining);
}
}   // namespace f4m_140bffd90

// @f4 0x140bfffd0
// BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>,NiPoint3>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140bfffe0 {
struct BSTTupleNiPointerNsInventory3DManager_NewInventoryMenuItemLoadTaskNiPoint3;  // BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>,NiPoint3>

// BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>,NiPoint3>, BSTArrayHeapAllocator>
struct BSTTupleNiPointerNsInventory3DManager_NewInventoryMenuItemLoadTaskNiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleNiPointerNsInventory3DManager_NewInventoryMenuItemLoadTaskNiPoint3Array::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 24  /* sizeof(BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>,NiPoint3>) */);
}
}   // namespace f4m_140bfffe0

// @f4 0x140c00400
// BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>,NiPoint3>,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_140c00410 {
// An element of 24 bytes.
struct Entry18
{
	uint64_t m_value00;
	uint64_t m_value08;
	uint64_t m_value10;
};

// An iterator over the array: a pointer to the element.
struct EntryIterator
{
	EntryIterator(Entry18* a_entry) : m_entry(a_entry) {}

	Entry18* m_entry;
};

// A BSTArray of 24-byte elements.
struct EntryArray_140c00410 : public BSTArrayHeapAllocator, public BSTArrayBase
{

	void BSTArray_Remove_2(uint32_t a_index, uint32_t a_count);
	EntryIterator BSTArray_RemoveAt(const EntryIterator& a_where);
};

// Removes the element the iterator points at and returns an iterator to the element that took its place.
EntryIterator EntryArray_140c00410::BSTArray_RemoveAt(const EntryIterator& a_where)
{
	uint32_t index = (uint32_t)(a_where.m_entry - (Entry18*)data);
	BSTArray_Remove_2(index, 1);
	if (size == 0)
		return EntryIterator(0);
	return EntryIterator((Entry18*)data + index);
}
}   // namespace f4m_140c00410

// @f4 0x140c00490
// BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>,NiPoint3>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_140c004a0 {
// An element of 24 bytes.
struct Entry18
{
	uint64_t m_value00;
	uint64_t m_value08;
	uint64_t m_value10;
};

// An iterator over the array: a pointer to the element.
struct EntryIterator
{
	EntryIterator(Entry18* a_entry) : m_entry(a_entry) {}

	Entry18* m_entry;
};

// A BSTArray of 24-byte elements.
struct EntryArray_140c004a0 : public BSTArrayHeapAllocator, public BSTArrayBase
{

	void BSTArray_RemoveFast(uint32_t a_index, uint32_t a_count);
	EntryIterator BSTArray_RemoveFast_2(const EntryIterator& a_where);
};

// Removes the element the iterator points at and returns an iterator to the element that took its place.
EntryIterator EntryArray_140c004a0::BSTArray_RemoveFast_2(const EntryIterator& a_where)
{
	uint32_t index = (uint32_t)(a_where.m_entry - (Entry18*)data);
	BSTArray_RemoveFast(index, 1);
	if (size == 0)
		return EntryIterator(0);
	return EntryIterator((Entry18*)data + index);
}
}   // namespace f4m_140c004a0

// @f4 0x142a8dc10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a8dc20 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a8dc20

// @f4 0x142a8dc20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a8dc30 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a8dc30

// @f4 0x142a8dc30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTrait   bsresourcestreamer.h:162
namespace f4m_142a8dc40 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a8dc40

// @f4 0x142bd1de0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd1df0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd1df0

// @f4 0x142bd1df0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd1e00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd1e00

// @f4 0x142bd1e00
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::D
namespace f4m_142bd1e10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd1e10
