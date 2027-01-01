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

// @f4 0x140bf9aa0
// <lambda_639634d0b98ca350e69f8ee43d8e07c2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bf9ab0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_639634d0_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140bf9ab0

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

// @f4 0x140bf9ca0
// <lambda_6eceace3bd3c93576ed3a977a158f2a6>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bf9cb0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_5(void* apList, void* apObject, unsigned int auiValue);

bool lambda_6eceace3_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_5(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bf9cb0

// @f4 0x140bf9d30
// <lambda_5cc3d3e4f6b4804038a1456e86e67a2d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bf9d40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5cc3d3e4_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140bf9d40

// @f4 0x140bf9d80
// <lambda_5cc3d3e4f6b4804038a1456e86e67a2d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140bf9d90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5cc3d3e4(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140bf9d90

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

// @f4 0x140bf9e90
// <lambda_fe78ffa1954bb4eef129ee5a43e68bb8>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bf9ea0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_fe78ffa1_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140bf9ea0

// @f4 0x140bf9eb0
// <lambda_fe78ffa1954bb4eef129ee5a43e68bb8>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140bf9ec0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458d0800;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_fe78ffa1(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1458d0800, sink);
    return true;
}
}   // namespace f4m_140bf9ec0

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

// @f4 0x140bf9f50
// <lambda_94bf4b688d55335a164e21fa8589cf48>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bf9f60 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_94bf4b68_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140bf9f60

// @f4 0x140bf9f70
// <lambda_94bf4b688d55335a164e21fa8589cf48>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140bf9f80 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force_3(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_94bf4b68(EventSink* sink)
{
    BSResource_EntryDB_Force_3(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140bf9f80

// @f4 0x140bfb990
// BSTArray<NiPoint3,BSTArrayHeapAllocator>::Add<float,float,float>   bstarray.inl:653
namespace f4m_140bfb9a0 {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	float f0;
	float f4;
	float f8;
};



unsigned int BSTArray_Add(Object* apThis, float afArg1, float afArg2, float afArg3)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm48(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm48, v0, 0xc);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->f0 = afArg1;
	v1->f4 = afArg2;
	v1->f8 = afArg3;
	}
	}
	return r0;
}
}   // namespace f4m_140bfb9a0

// @f4 0x140bfba20
// BSTArray<BSGFxShaderFXTarget *,BSTArrayHeapAllocator>::Add<WorkshopMenu::FXWorkshopMenu *>   bstarray.inl:629
namespace f4m_140bfba30 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_2(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140bfba30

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

// @f4 0x140bfe150
// BSGFxObject::make_unique_ptr<WorkshopMenu::FXWorkshopMenu,Scaleform::GFx::Value>   bsgfxobject.h:85
namespace f4m_140bfe160 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class Object_FUN_140bf66b0
{
public:
    Object_FUN_140bf66b0(void* arg) throw();
    virtual ~Object_FUN_140bf66b0() throw();
    char body[0x1e8 - 8];
};

struct OwnedPtr_140bfe160
{
    Object_FUN_140bf66b0* p;

    explicit OwnedPtr_140bfe160(Object_FUN_140bf66b0* object) throw() : p(object) {}
    ~OwnedPtr_140bfe160() throw() { if (p) delete p; }
    OwnedPtr_140bfe160& operator=(OwnedPtr_140bfe160& other) throw()
    {
        if (this != &other)
        {
            if (other.p != p)
            {
                if (p) delete p;
                p = other.p;
            }
            other.p = 0;
        }
        return *this;
    }
};

void BSGFxObject_make_unique_ptr(OwnedPtr_140bfe160* dst, void* arg)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x1e8, 0, false);
    OwnedPtr_140bfe160 made(memory ? new (memory) Object_FUN_140bf66b0(arg) : 0);
    *dst = made;
}
}   // namespace f4m_140bfe160

// @f4 0x140bfe200
// BSScrapArray<BGSPerk *>::BSScrapArray<BGSPerk *>   bsscraparray.inl:23
namespace f4m_140bfe210 {
extern void BSTArrayBase_ctor(void*);

// Record whose tail storage is handed to the allocator.
struct Rec140bfe210 {
    void* unk00;        // +0x00
    void* unk08;        // +0x08
    uint32_t unk10;     // +0x10
    uint32_t unk14;     // +0x14
    char slot18[1];     // +0x18, storage handed to the allocator
};

Rec140bfe210* BSScrapArray_ctor(Rec140bfe210* rec)
{
    rec->unk00 = 0;
    rec->unk08 = 0;
    rec->unk10 = 0;
    BSTArrayBase_ctor(rec->slot18);
    return rec;
}
}   // namespace f4m_140bfe210

// @f4 0x140bfe230
// BSTArray<BGSPerk *,BSScrapArrayAllocator>::BSTArray<BGSPerk *,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_140bfe240 {
extern void BSTArrayBase_ctor(void*);

// Record whose tail storage is handed to the allocator.
struct Rec140bfe240 {
    void* unk00;        // +0x00
    void* unk08;        // +0x08
    uint32_t unk10;     // +0x10
    uint32_t unk14;     // +0x14
    char slot18[1];     // +0x18, storage handed to the allocator
};

Rec140bfe240* BSTArray_ctor(Rec140bfe240* rec)
{
    rec->unk00 = 0;
    rec->unk08 = 0;
    rec->unk10 = 0;
    BSTArrayBase_ctor(rec->slot18);
    return rec;
}
}   // namespace f4m_140bfe240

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

// @f4 0x140bfe400
// BSTTuple<DisplayItemModel,TESObjectREFR *>::BSTTuple<DisplayItemModel,TESObjectREFR *>   bsttuple.h:31
namespace f4m_140bfe410 {
void BaseLoadedInventoryModel_ctor_2(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSTTuple_ctor(char* arg0, char* arg1)
{
    BaseLoadedInventoryModel_ctor_2(arg0);
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg1 + 0x40));
    *reinterpret_cast<uint32_t*>((arg0 + 0x40)) = value2;
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arg1 + 0x44));
    *reinterpret_cast<uint32_t*>((arg0 + 0x44)) = value3;
    uint16_t value4 = *reinterpret_cast<uint16_t*>((arg1 + 0x48));
    *reinterpret_cast<uint16_t*>((arg0 + 0x48)) = value4;
    uint16_t value5 = *reinterpret_cast<uint16_t*>((arg1 + 0x4A));
    *reinterpret_cast<uint16_t*>((arg0 + 0x4A)) = value5;
    uint16_t value6 = *reinterpret_cast<uint16_t*>((arg1 + 0x4C));
    *reinterpret_cast<uint16_t*>((arg0 + 0x4C)) = value6;
    char* value7 = *reinterpret_cast<char**>((arg1 + 0x50));
    *reinterpret_cast<char**>((arg0 + 0x50)) = value7;
    return arg0;
}
}   // namespace f4m_140bfe410

// @f4 0x140bfe580
// TMenuFactory<WorkshopMenu,&g_pWorkshopMenuNameA>::TMenuFactory<WorkshopMenu,&g_pWorkshopMenuNameA>   tmenufactory.h:39
namespace f4m_140bfe590 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the WorkshopMenu creator with the UI, creating the UI on first use.  src: STRING "WorkshopMenu"
Registration* TMenuFactory_ctor(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    UI_RegisterMenu(DAT_1458d0898, "WorkshopMenu", TMenuFactory_CreateMenu, argument);
    return registration;
}
}   // namespace f4m_140bfe590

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

// @f4 0x140bfea10
// BSTArray<BGSPerk *,BSScrapArrayAllocator>::~BSTArray<BGSPerk *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140bfea20 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140bfea20

// @f4 0x140bfeab0
// BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>,NiPoint3>,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>,NiPoi   bstarray.inl:155
namespace f4m_140bfeac0 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


void BSTArrayBase_dtor(BSTArrayBase*) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();

class Shared_140bfeac0
{
public:
    virtual void* Delete(uint32_t flags);
    char pad08[0x28];
    volatile long refCount;     // 0x30
};

struct Element_140bfeac0
{
    Shared_140bfeac0* object;
    char pad08[0x10];

    ~Element_140bfeac0() throw()
    {
        Shared_140bfeac0* p = object;
        if (p && AtomicDecrement(&p->refCount) == 0)
            p->Delete(1);
    }
};

struct StoredArray_140bfeac0
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void BSTArray_dtor_3();
};

void StoredArray_140bfeac0::BSTArray_dtor_3()
{
    if (allocator.data)
    {
        Element_140bfeac0* it = (Element_140bfeac0*)allocator.data;
        if (entries.size)
        {
            uint64_t i = entries.size;
            do
            {
                it->~Element_140bfeac0();
                ++it;
                --i;
            } while (i != 0);
        }
        allocator.Deallocate();
        entries.size = 0;
    }
    BSTArrayBase_dtor(&entries);
    BSTArrayHeapAllocator_dtor(&allocator);
}
}   // namespace f4m_140bfeac0

// @f4 0x140bff050
// nsInventory3DManager::NewInventoryMenuItemLoadTask::~NewInventoryMenuItemLoadTask
namespace f4m_140bff060 {
struct VObject {
    virtual void Unk_00(int);
};
struct VObject2 {
    virtual void Unk_00(int);
};

void BSTArray_Clear(__int64, unsigned char);
void BSTArrayBase_dtor(__int64);
void IEntryDB_PostFlushNotify_dtor(__int64);
__int64 QueuedFile_dtor(__int64);

__int64 nsInventory3DManager_NewInventoryMenuItemLoadTask_dtor(__int64 obj, unsigned char unused)
{
    int value;
    __int64 ptr = *(__int64*)((char*)obj + 0xc8);
    if (ptr != 0) {
        value = _InterlockedDecrement((long*)((char*)ptr + 0x30));
        if (value == 0) {
            ((VObject*)ptr)->Unk_00(1);
        }
    }
    __int64 ptr2 = *(__int64*)((char*)obj + 0xc0);
    if (ptr2 != 0) {
        if (_InterlockedDecrement((long*)((char*)ptr2 + 0x30)) == 0) {
            ((VObject2*)ptr2)->Unk_00(1);
        }
    }
    BSTArray_Clear(obj + 136, 1);
    BSTArrayBase_dtor(obj + 168);
    IEntryDB_PostFlushNotify_dtor(obj + 96);
    return QueuedFile_dtor(obj);
}
}   // namespace f4m_140bff060

// @f4 0x140bff0d0
// WorkshopMenuGeometry::~WorkshopMenuGeometry
namespace f4m_140bff0e0 {
void SimpleAnimationGraphManagerHolder_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void WorkshopMenuGeometry_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x28));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
        if (value2 == 0) {
            char* value3 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*)>(value1))[1](value1);
        }
    }
    char* value5 = *reinterpret_cast<char**>((arg0 + 0x20));
    if (value5 != 0) {
        long value6 = _InterlockedDecrement(reinterpret_cast<long*>((value5 + 0x8)));
        if (value6 == 0) {
            char* value7 = *reinterpret_cast<char**>(value5);
            (*reinterpret_cast<void (***)(char*)>(value5))[1](value5);
        }
    }
    SimpleAnimationGraphManagerHolder_dtor(arg0);
}
}   // namespace f4m_140bff0e0

// @f4 0x140bff140
// BSTSmartPointer<WorkshopMenuGeometry,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_140bff150 {
// A reference-counted object with a virtual destructor; the count lives at +0x18.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    char unknown008[0x10];
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_op_assign(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_op_assign(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_140bff150

// @f4 0x140bff1c0
// std::unique_ptr<WorkshopMenu::FXWorkshopMenu,std::default_delete<WorkshopMenu::FXWorkshopMenu> >::operator=   memory:1381
namespace f4m_140bff1d0 {
struct _140bff1d0_Base {
    virtual void* ScalarDtor(uint32_t flags) = 0;
};

struct _140bff1d0_Ptr {
    _140bff1d0_Base* p;

    // src: reasoned name
    _140bff1d0_Ptr* __fastcall MoveAssign(_140bff1d0_Ptr* rhs);
};

_140bff1d0_Ptr* __fastcall _140bff1d0_Ptr::MoveAssign(_140bff1d0_Ptr* rhs) {
    if (this != rhs) {
        _140bff1d0_Base* np = rhs->p;
        rhs->p = 0;
        _140bff1d0_Base* cur = p;
        if (np != cur) {
            if (cur) {
                cur->ScalarDtor(1);
            }
            p = np;
        }
    }
    return this;
}
}   // namespace f4m_140bff1d0

// @f4 0x140bff440
// BSTEventSink<Workshop::BuildableAreaEvent>::`scalar deleting destructor'
namespace f4m_140bff450 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace Workshop {
    struct BuildableAreaEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UBuildableAreaEvent@Workshop@@@@)
template <>
class BSTEventSink<Workshop::BuildableAreaEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<Workshop::BuildableAreaEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<Workshop::BuildableAreaEvent>* object, unsigned int flags)
{
    object->BSTEventSink<Workshop::BuildableAreaEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140bff450

// @f4 0x140bff490
// BSTEventSink<Workshop::PlacementStatusEvent>::`scalar deleting destructor'
namespace f4m_140bff4a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace Workshop {
    struct PlacementStatusEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPlacementStatusEvent@Workshop@@@@)
template <>
class BSTEventSink<Workshop::PlacementStatusEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<Workshop::PlacementStatusEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<Workshop::PlacementStatusEvent>* object, unsigned int flags)
{
    object->BSTEventSink<Workshop::PlacementStatusEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140bff4a0

// @f4 0x140bff4e0
// BSTEventSink<UserEventEnabledEvent>::`scalar deleting destructor'
namespace f4m_140bff4f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class UserEventEnabledEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@VUserEventEnabledEvent@@@@)
template <>
class BSTEventSink<UserEventEnabledEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<UserEventEnabledEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<UserEventEnabledEvent>* object, unsigned int flags)
{
    object->BSTEventSink<UserEventEnabledEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140bff4f0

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

// @f4 0x140bff8b0
// BSTArray<BGSPerk *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_140bff8c0 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_Add_5(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_140bff8c0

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

// @f4 0x140bffa70
// BSTArray<BGSPerk *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140bffa80 {
struct BGSPerk;  // BGSPerk
class ScrapHeap;

// BSTArray<BGSPerk*, BSScrapArrayAllocator>
struct BGSPerkPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSPerkPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSPerk*));
}
}   // namespace f4m_140bffa80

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

// @f4 0x140bffb30
// WorkshopMenuGeometry::BackgroundTaskFinishedLoading   workshopmenu.h:250
namespace f4m_140bffb40 {
// Reasoned: hands the object at 0x20 to IAnimationGraphManagerHolder_SetAnimationGraphTargets (with the flag set) when there is one.
struct FUN_140bffb40_Owner
{
    void IAnimationGraphManagerHolder_SetAnimationGraphTargets(void* object, bool flag);
    void WorkshopMenuGeometry_BackgroundTaskFinishedLoading();

    uint8_t unk00[0x20];
    void*   object; // 0x20
};

void FUN_140bffb40_Owner::WorkshopMenuGeometry_BackgroundTaskFinishedLoading()
{
    if (object)
        IAnimationGraphManagerHolder_SetAnimationGraphTargets(object, true);
}
}   // namespace f4m_140bffb40

// @f4 0x140bffb50
// BSTArray<BGSPerk *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140bffb60 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_2(bool enable);
};

void NiCamera::BSTArray_Clear_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140bffb60

// @f4 0x140bffbf0
// BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>,NiPoint3>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140bffc00 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NewInventoryMenuItemLoadTask
{
public:
    virtual ~NewInventoryMenuItemLoadTask();

    char pad08[0x30 - 0x8];
    volatile long refCount;           // 0x30
};

struct ItemTuple
{
    NewInventoryMenuItemLoadTask* task;   // 0x00
    NiPoint3 position;                    // 0x08
};

template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    void BSTArray_Clear_4(bool abFreeMemory);

    BSTArrayBase base;                    // 0x10
};

// src: PC_PDB_2019 0x140bffc00 (BSTArray<...>::Clear)
template <class T, class Allocator>
void BSTArray<T, Allocator>::BSTArray_Clear_4(bool abFreeMemory)
{
    T* items = static_cast<T*>(this->data);
    if (items)
    {
        uint32_t size = base.size;
        if (size != 0)
        {
            uint64_t count = size;
            T* it = items;
            do
            {
                NewInventoryMenuItemLoadTask* task = it->task;
                if (task && AtomicDecrement(&task->refCount) == 0)
                    delete task;
                ++it;
            } while (--count != 0);
        }
        if (abFreeMemory)
            this->Deallocate();
        base.size = 0;
    }
}

template class BSTArray<ItemTuple, BSTArrayHeapAllocator>;
}   // namespace f4m_140bffc00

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

// @f4 0x140bffdd0
// BSTInterpolator<float,EaseOutInterpolator,GetCurrentPositionFunctor>::GetCurrent   bstinterpolator.inl:49
namespace f4m_140bffde0 {
extern "C" float BSTInterpolator_GetInterpolationValue(void* self);

extern "C" void BSTInterpolator_GetCurrent(void* self, float* out)
{
    float t = BSTInterpolator_GetInterpolationValue(self);
    float lo = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(self) + 4);
    float hi = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(self) + 8);
    *out = lo + (hi - lo) * t;
}
}   // namespace f4m_140bffde0

// @f4 0x140bffe50
// BSTInterpolator<float,EaseOutInterpolator,GetCurrentPositionFunctor>::GetInterpolationValue   bstinterpolator.inl:81
namespace f4m_140bffe60 {
extern uint64_t DAT_145b5b6d8;

class GetCurrentPositionFunctor {};
class EaseOutInterpolator {
public:
    float operator()(float fraction) const {
        const float pi = 3.14159265358979323846f;
        return cosf((pi - fraction * pi) * 0.5f);
    }
};

template<class T, class Ease, class ReadCurrent>
class BSTInterpolator {
protected:
    float GetInterpolationValue();
    Ease Interpolate;
    ReadCurrent GetCurr;
    T Start, Finish;
    float fDuration, fStartTime;
    bool bFinished;
};

// src: PC_PDB_2019 0x140bffe60
template<>
float BSTInterpolator<float, EaseOutInterpolator, GetCurrentPositionFunctor>::GetInterpolationValue()
{
    if (bFinished)
        return 1.0f;
    float fraction = 1.0f;
    float current = static_cast<float>(DAT_145b5b6d8);
    float end = fStartTime + fDuration;
    if (!(current >= end))
        fraction = (current - fStartTime) / (end - fStartTime);
    bFinished = current >= end;
    float value = Interpolate(fraction);
    if (value > 1.0f)
        value = 1.0f;
    else if (!(value >= 0.0f))
        value = 0.0f;
    return value;
}
}   // namespace f4m_140bffe60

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

// @f4 0x140c00310
// BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>,NiPoint3>,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140c00320 {
extern "C" long _InterlockedDecrement(long volatile* value);

namespace nsInventory3DManager {
class NewInventoryMenuItemLoadTask {
public:
    virtual ~NewInventoryMenuItemLoadTask();

    long DecRefCount() {
        return _InterlockedDecrement(&refCount);
    }

private:
    unsigned char taskState[0x28];
    long refCount;
};
}

template <class T> class NiPointer {
public:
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

template<class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};
typedef BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3> LoadEntry;

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<LoadEntry, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Remove(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x140c00320
void BSTArray<LoadEntry, BSTArrayHeapAllocator>::Remove(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef LoadEntry Item;
    if (aiHowMany == size) {
        Item* item = static_cast<Item*>(data);
        if (item) {
            const unsigned total = size;
            for (unsigned i = 0; i < total; ++i)
                item[i].~Item();
            size = 0;
        }
    } else {
        Item* item = static_cast<Item*>(data) + aiIndex;
        if (aiHowMany) {
            size_t count = aiHowMany;
            do {
                item->~Item();
                ++item;
            } while (--count);
        }
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(Item));
        size -= aiHowMany;
    }
}
}   // namespace f4m_140c00320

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

// @f4 0x140c00520
// BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>,NiPoint3>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140c00530 {
extern "C" long _InterlockedDecrement(long volatile* value);

namespace nsInventory3DManager {
class NewInventoryMenuItemLoadTask {
public:
    virtual ~NewInventoryMenuItemLoadTask();

    long DecRefCount() {
        return _InterlockedDecrement(&refCount);
    }

private:
    unsigned char taskState[0x28];
    long refCount;
};
}

template <class T> class NiPointer {
public:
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

template<class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};
typedef BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3> LoadEntry;

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<LoadEntry, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x140c00530
void BSTArray<LoadEntry, BSTArrayHeapAllocator>::RemoveFast(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef LoadEntry Item;
    const unsigned remaining = size - aiIndex - aiHowMany;
    const unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    Item* item = static_cast<Item*>(data) + aiIndex;
    for (unsigned int i = 0; i < aiHowMany; ++i)
        item[i].~Item();
    MoveItems(data, aiIndex, size - moved, moved, sizeof(Item));
    size -= aiHowMany;
}
}   // namespace f4m_140c00530

// @f4 0x140c00700
// WorkshopMenuGeometry::Update   workshopmenu.h:233
namespace f4m_140c00710 {
extern int64_t DAT_145b5b6d8;
extern const float DAT_142c4b1ec;
extern const float DAT_142c4b194;

void* NiAVObject_Update(void*, void*);

struct UpdateData
{
    float m0; // +0x0
    uint64_t m8; // +0x8
    uint64_t m10; // +0x10
    uint32_t m18; // +0x18
};

class WorkshopMenuGeometry
{
public:
    bool IAnimationGraphManagerHolder_UpdateAnimationGraphManager(float a);
    void WorkshopMenuGeometry_Update(float afDeltaTime);

    bool pad0[0x20];
    void* spdbGlass;
    void* spDisplay3DRoot;
};

void WorkshopMenuGeometry::WorkshopMenuGeometry_Update(float afDeltaTime)
{
    IAnimationGraphManagerHolder_UpdateAnimationGraphManager(afDeltaTime);
    UpdateData updateData;
    updateData.m0 = (float)DAT_145b5b6d8;
    if (DAT_145b5b6d8 < 0)
        updateData.m0 += DAT_142c4b1ec;
    updateData.m0 *= DAT_142c4b194;
    updateData.m10 = 1;
    updateData.m8 = 0;
    updateData.m18 = 0;
    NiAVObject_Update(spdbGlass, &updateData);
}
}   // namespace f4m_140c00710

// @f4 0x140c00950
// std::unique_ptr<WorkshopMenu::FXWorkshopMenu,std::default_delete<WorkshopMenu::FXWorkshopMenu> >::reset   memory:1432
namespace f4m_140c00960 {
class Owned_140c00960
{
public:
    virtual void* DeletingDtor(uint32_t flags);
};

struct Holder_140c00960
{
    Owned_140c00960* ptr;
};

void std_unique_ptr_reset(Holder_140c00960* self, Owned_140c00960* value)
{
    if (value != self->ptr)
    {
        if (self->ptr)
            self->ptr->DeletingDtor(1);
        self->ptr = value;
    }
}
}   // namespace f4m_140c00960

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

// @f4 0x142a8dc40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a8dc50 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a8dc50

// @f4 0x142a8dc50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a8dc60 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_5();

void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a8dc60

// @f4 0x142a8dcb0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a8dcc0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a8dcc0

// @f4 0x142a8dd20
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a8dd30 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a8dd30

// @f4 0x142a8dd40
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a8dd50 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a8dd50

// @f4 0x142a8dd60
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a8dd70 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a8dd70

// @f4 0x142a8dd80
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a8dd90 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a8dd90

// @f4 0x142a8e530
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a8e540 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a69194;
extern float DAT_145a69198;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a69194 = fBS2HkScaleSC_f;
    DAT_145a69198 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a8e540

// @f4 0x142a8e560
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a8e570 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a69184;
extern float DAT_145a69188;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a69184 = fHk2BSScaleSC;
    DAT_145a69188 = fHk2BSScaleSC;
}
}   // namespace f4m_142a8e570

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

// @f4 0x142bd1e10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bd1e20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bd1e20

// @f4 0x142bd1e20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd1e30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bd1e30
