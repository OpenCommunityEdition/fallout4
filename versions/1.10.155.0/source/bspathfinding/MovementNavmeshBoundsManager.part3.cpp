#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <cstdint>
#include "MemoryManager.h"
#include <new>
#include <string.h>

// @f4 0x142531d50
// MovementNavmeshBoundsManager::MovementNavmeshBoundsManager   movementnavmeshboundsmanager.cpp:28
namespace f4m_142531d60 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes the one object of a class reachable through a global.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
template <class T, T** Instance>
struct BSTSingletonSDM {
    BSTSingletonSDM() { *Instance = static_cast<T*>(this); }
};


class MovementNavmeshBoundsManager;
// The one MovementNavmeshBoundsManager.  src: reasoned (.data)
extern MovementNavmeshBoundsManager* DAT_145a6bdb0;

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// Keeps the bounds of loaded navmeshes.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class MovementNavmeshBoundsManager : public BSTSingletonSDM<MovementNavmeshBoundsManager, &DAT_145a6bdb0> {
public:
    MovementNavmeshBoundsManager();

    uint32_t unknown00;
    BSReadWriteLock lock;
    BSTArray bounds;
};

// src: modding community (Buffout 4 PDB)
MovementNavmeshBoundsManager::MovementNavmeshBoundsManager()
{
}
}   // namespace f4m_142531d60

// @f4 0x142531da0
// MovementNavmeshBoundsManager::~MovementNavmeshBoundsManager   movementnavmeshboundsmanager.cpp:34
namespace f4m_142531db0 {
extern void* DAT_145a6bdb0;  // the current instance

void BSTArray_Clear(void* member, bool flag);
void BSTArrayBase_dtor(void* array);  // the array base's destructor
void BSTArrayHeapAllocator_dtor(void* allocator);  // the heap allocator's destructor

// Tears the object down: clears the part at +0x10 (BSTArray_Clear), destroys its array, and clears the instance
// pointer DAT_145a6bdb0.
void MovementNavmeshBoundsManager_dtor(char* object)
{
    char* part = object + 0x10;
    BSTArray_Clear(part, true);
    BSTArrayBase_dtor(part + 0x10);
    BSTArrayHeapAllocator_dtor(part);
    DAT_145a6bdb0 = 0;
}
}   // namespace f4m_142531db0

// @f4 0x142531ea0
// MovementNavmeshBoundsManager::RemoveAllPendingOperations   movementnavmeshboundsmanager.cpp:56
namespace f4m_142531eb0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Node {
    volatile long refCount;
    uint32_t unk0;
    uint8_t m_08[0x2b0];
    uint32_t m_2b8;
    uint32_t unk1;
    uint8_t m_2c0[0x20];
};

extern "C" {
    void __fastcall BSPathingLocation_dtor(void* p);
    void __fastcall BSTArray_dtor(void* p);
    void __fastcall MemoryManager_UpdateInitState(void* a, int* b);
    void __fastcall MemoryManager_Deallocate(void* a, Node* p, int c);
    extern int DAT_1438cce00;
    extern uint8_t DAT_1438cc980;
}

struct Obj {
    uint32_t unk0;
    BSSpinLock m_04;
    uint32_t unk1;
    Node** m_data;
    uint32_t m_cap;
    uint32_t unk2;
    uint32_t m_size;

    void target();
};

void Obj::target() {
    LockGuard guard(&m_04);
    for (uint32_t i = 0; i < m_size; ++i) {
        m_data[i]->m_2b8 = 1;
    }
    Node** cur = m_data;
    if (cur) {
        uint32_t n = m_size;
        if (n) {
            uint64_t count = n;
            do {
                Node* p = *cur;
                if (p && _InterlockedDecrement(&p->refCount) == 0) {
                    BSPathingLocation_dtor(p->m_2c0);
                    BSTArray_dtor(p->m_08);
                    if (DAT_1438cce00 != 2) {
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    }
                    MemoryManager_Deallocate(&DAT_1438cc980, p, 0);
                }
                ++cur;
            } while (--count);
        }
        m_size = 0;
    }
}
}   // namespace f4m_142531eb0

// @f4 0x1425321c0
// BSTArray<BSTSmartPointer<NavmeshBoundsBuildObstacleOperation,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::BSTArray<BSTSmartPointer<NavmeshBoundsBuildObstacleOperation,BSTSmartPointerIntru   bstarray.inl:43
namespace f4m_1425321d0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor: construct the array allocator and base, then return it.
void* BSTArray_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1425321d0

// @f4 0x142532230
// BSTArray<BSTSmartPointer<NavmeshBoundsBuildObstacleOperation,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::~BSTArray<BSTSmartPointer<NavmeshBoundsBuildObstacleOperation,BSTSmartPointerIntr   bstarray.inl:155
namespace f4m_142532240 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_2(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace f4m_142532240

// @f4 0x142532330
// BSTSmartPointer<NavmeshBoundsBuildObstacleOperation,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<NavmeshBoundsBuildObstacleOperation,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_142532340 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void BSPathingLocation_dtor(char*);
void BSTArray_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointer_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            BSPathingLocation_dtor((value1 + 0x2c0));
            BSTArray_dtor((value1 + 0x8));
            int value5 = DAT_1438cce00;
            if (value5 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_142532340

// @f4 0x1425323a0
// NavmeshBoundsBuildObstacleOperation::~NavmeshBoundsBuildObstacleOperation   movementnavmeshboundsmanager.h:67
namespace f4m_1425323b0 {
// src: reasoned name
struct First {
    char unknown000[1];
};

struct Second {
    char unknown000[1];
};

// An object with members at +0x8 and +0x2c0.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    First first;
    char unknown009[0x2b7];
    Second second;

    void NavmeshBoundsBuildObstacleOperation_dtor();
};

void BSPathingLocation_dtor(Second* second);
void BSTArray_dtor(First* first);

// Tears the members down, last first.
void Owner::NavmeshBoundsBuildObstacleOperation_dtor()
{
    BSPathingLocation_dtor(&second);
    BSTArray_dtor(&first);
}
}   // namespace f4m_1425323b0

// @f4 0x1425323f0
// BSTSmartPointer<NavmeshBoundsBuildObstacleOperation,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'
namespace f4m_142532400 {
// A reference-counted engine object.  The count lives at +0; two subobjects at +0x08 and +0x2c0 are
// torn down when the count reaches zero.  src: reasoned name (layout from the call sites).
struct RefObject {
    long refCount;                 // +0x00
    char pad04[4];                 // +0x04
    char subObject08[0x2b8];       // +0x08 .. +0x2bf
    char subObject2c0[0x40];       // +0x2c0
};

// An owner that holds a pointer to the reference-counted object.  src: reasoned name.
struct Owner {
    RefObject* object;             // +0x00
};

extern "C" void BSPathingLocation_dtor(void* subObject);
extern "C" void BSTArray_dtor(void* subObject);
extern "C" void MemoryManager_UpdateInitState(void* manager, void* state);
extern "C" void MemoryManager_Deallocate(void* manager, void* object, int flags);
extern "C" int DAT_1438cce00;
extern "C" int DAT_1438cc980;

// Hand an object back to the global pool, making sure the pool is primed first.  src: call site.
static void ReleaseToPool(void* object)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
}

// Release the held reference; the flag requests that the owner be released as well.  src: reasoned name.
Owner* BSTSmartPointer_scalar_deleting_destructor(Owner* self, int flags)
{
    RefObject* object = self->object;
    if (object)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            BSPathingLocation_dtor(&object->subObject2c0);
            BSTArray_dtor(&object->subObject08);
            ReleaseToPool(object);
        }
    }
    if (flags & 1)
        ReleaseToPool(self);
    return self;
}
}   // namespace f4m_142532400

// @f4 0x1425324a0
// NavmeshBoundsBuildObstacleOperation::`scalar deleting destructor'
namespace f4m_1425324b0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member8
{
	char data[0x2b8];
};

struct Member2c0
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8 k8;
	Member2c0 k2c0;
};
void BSPathingLocation_dtor(void* apThis);
void BSTArray_dtor(void* apThis);

Object* NavmeshBoundsBuildObstacleOperation_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	BSPathingLocation_dtor(&apThis->k2c0);
	BSTArray_dtor(&apThis->k8);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1425324b0

// @f4 0x142532520
// BSTArray<BSTSmartPointer<NavmeshBoundsBuildObstacleOperation,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_142532530 {
struct RefCounted_142532530
{
    volatile long refCount;         // 0x00
};

struct SmartPointer_142532530
{
    SmartPointer_142532530(const SmartPointer_142532530& other)
    {
        pointer = other.pointer;
        RefCounted_142532530* p = other.pointer;
        if (p)
            _InterlockedIncrement(&p->refCount);
    }

    RefCounted_142532530* pointer;
};

struct PointerArray_142532530
{
    uint32_t BSTArray_Add(const SmartPointer_142532530* item);

    SmartPointer_142532530* data;   // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    BSTArrayBase base;              // 0x10
};

uint32_t PointerArray_142532530::BSTArray_Add(const SmartPointer_142532530* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)this);
    uint32_t index = base.AddUninitialized(functor, capacity, 8);
    if (index != 0xffffffff)
    {
        SmartPointer_142532530* slot = &data[index];
        if (slot)
            new (slot) SmartPointer_142532530(*item);
    }
    return index;
}
}   // namespace f4m_142532530

// @f4 0x142532590
// BSTArray<BSTSmartPointer<NavmeshBoundsBuildObstacleOperation,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1425325a0 {
struct BSTSmartPointerNavmeshBoundsBuildObstacleOperationBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<NavmeshBoundsBuildObstacleOperation,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<NavmeshBoundsBuildObstacleOperation,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerNavmeshBoundsBuildObstacleOperationBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerNavmeshBoundsBuildObstacleOperationBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<NavmeshBoundsBuildObstacleOperation,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_1425325a0

// @f4 0x1425325d0
// BSTArray<BSTSmartPointer<NavmeshBoundsBuildObstacleOperation,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1425325e0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
    uint8_t pad9[0x2b7];
    unsigned char m2c0; // +0x2c0
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayHeapAllocator_Deallocate(Object*);
void* BSPathingLocation_dtor(void*);
void* BSTArray_dtor(void*);

void BSTArray_Clear(Object* apArg1, unsigned char apArg2)
{
    Object2* value13 = (Object2*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value11 = (Object2*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = apArg1->m0;
            int value2 = apArg1->m10;
            Object2* cur = (Object2*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            void* value10;
            do
            {
                value10 = cur->m0;
                if (cur->m0 != 0)
                {
                    Object3* value5 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->m0) == 0)
                    {
                        BSPathingLocation_dtor(&value5->m2c0);
                        BSTArray_dtor(&value5->m8);
                        if (DAT_1438cce00 != 2)
                        {
                            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                        }
                        MemoryManager_Deallocate(DAT_1438cc980, value5, 0);
                    }
                    value10 = value5;
                }
                cur = (Object2*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value11 = cur;
        }
        if (apArg2 != 0)
        {
            BSTArrayHeapAllocator_Deallocate(apArg1);
        }
        apArg1->m10 = 0;
        value13 = value11;
    }
}
}   // namespace f4m_1425325e0

// @f4 0x142532810
// BSTArray<BSTSmartPointer<NavmeshBoundsBuildObstacleOperation,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_142532820 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_MoveItems(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_142532820

// @f4 0x142532860
// BSTSmartPointerIntrusiveRefCount<NavmeshBoundsBuildObstacleOperation>::Release   bstsmartpointer.h:428
namespace f4m_142532870 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct ShapeCache;
struct ShapeList;
void BSPathingLocation_dtor(ShapeCache* cache);
void BSTArray_dtor(ShapeList* list);

struct SharedShape {
    volatile long refCount;
    uint32_t unk04;
    uint8_t list[0x2b8];
    uint8_t cache[8];
};

// Drops a reference, destroying and freeing the shape on the last one.
void BSTSmartPointerIntrusiveRefCount_Release(SharedShape* shape) {
    if (shape && _InterlockedDecrement(&shape->refCount) == 0) {
        BSPathingLocation_dtor(reinterpret_cast<ShapeCache*>(shape->cache));
        BSTArray_dtor(reinterpret_cast<ShapeList*>(shape->list));
        GetMemoryManager()->Deallocate(shape, false);
    }
}
}   // namespace f4m_142532870
