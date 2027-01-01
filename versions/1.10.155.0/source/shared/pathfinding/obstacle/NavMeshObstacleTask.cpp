#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <cstdint>

// @f4 0x140766500
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140766510 {
// Capture object for the obstacle-task navigation-mesh operation lambda.
struct ObstacleTaskCapture {
    const void* sourceHandleList;  // captured handle-list pointer (pEntry)
    const void* newEntry;          // captured resource-entry pointer
};

ObstacleTaskCapture* lambda_3763db3e_ctor(ObstacleTaskCapture* self, const void* sourceHandleList, const void* newEntry)
{
    self->sourceHandleList = sourceHandleList;
    self->newEntry = newEntry;
    return self;
}
}   // namespace f4m_140766510

// @f4 0x140766520
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140766530 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140766530

// @f4 0x140766560
// ObstacleTaskNavMeshOperation::PrintDebugText   navmeshobstacletask.cpp:50
namespace f4m_140766570 {
// src: PC_PDB_2019 (enum name)
enum DEBUGTEXT_LOCATION {
    DEBUGTEXT_LOCATION_0 = 0  // src: reasoned name
};

// src: PC_PDB_2019 (enum name), values from the debug strings
enum OBSTACLE_TASK_TYPE {
    OBSTACLE_TASK_ADD_OBSTACLE = 0x10,
    OBSTACLE_TASK_ADD_OBSTACLE_FOR_UPDATE = 0x11,
    OBSTACLE_TASK_REMOVE_OBSTACLE = 0x20,
    OBSTACLE_TASK_REMOVE_OBSTACLE_FOR_UPDATE = 0x21,
    OBSTACLE_TASK_ADD_DOOR = 0x30,
    OBSTACLE_TASK_REMOVE_DOOR = 0x40
};

// src: PC_PDB_2019 (class name)
class IDebugText {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    // src: reasoned name
    virtual void Printf(DEBUGTEXT_LOCATION location, uint32_t lineCount, const char* format, ...);
};

// src: PC_PDB_2019 (class name)
class BSNavmeshObstacleData {
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint32_t id;  // 118 // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class ObstacleTaskNavMeshOperation {
public:
    // src: PC_PDB_2019 0x140766570
    void PrintDebugText(DEBUGTEXT_LOCATION location, IDebugText* text);

    BSNavmeshObstacleData* obstacle;  // 00 NiPointer<BSNavmeshObstacleData>
    OBSTACLE_TASK_TYPE type;          // 08
};

// src: PC_PDB_2019 0x140766570
void ObstacleTaskNavMeshOperation::PrintDebugText(DEBUGTEXT_LOCATION location, IDebugText* text)
{
    const char* format;
    switch (type) {
    case OBSTACLE_TASK_ADD_OBSTACLE:
        format = "\tAdd Obstacle %08x";
        break;
    case OBSTACLE_TASK_ADD_OBSTACLE_FOR_UPDATE:
        format = "\tAdd Obstacle for Update %08x";
        break;
    case OBSTACLE_TASK_REMOVE_OBSTACLE:
        format = "\tRemove Obstacle %08x";
        break;
    case OBSTACLE_TASK_REMOVE_OBSTACLE_FOR_UPDATE:
        format = "\tRemove Obstacle for Update %08x";
        break;
    case OBSTACLE_TASK_ADD_DOOR:
        format = "\tAdd Door %08x";
        break;
    case OBSTACLE_TASK_REMOVE_DOOR:
        format = "\tRemove Door %08x";
        break;
    default:
        return;
    }
    text->Printf(location, 1, format, obstacle->id);
}
}   // namespace f4m_140766570

// @f4 0x1407666a0
// ObstacleTaskData::~ObstacleTaskData   navmeshobstacletask.cpp:92
namespace f4m_1407666b0 {
struct RefCounted_1407666b0
{
    virtual void unk00(int flags) = 0;
    long refCount;
};

struct Child_1407666b0
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Object2_1407666b0;

extern uint8_t DAT_142cff338[];

void BSTArray_dtor(Child_1407666b0* child);
void BSTaskJobber_Task_dtor(Object2_1407666b0* obj);

static inline void ReleaseRef_1407666b0(RefCounted_1407666b0* obj)
{
    if (obj != 0 && _InterlockedDecrement(&obj->refCount) == 0)
        obj->unk00(1);
}

struct Object2_1407666b0
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RefCounted_1407666b0* unk20;
    RefCounted_1407666b0* unk28;
    Child_1407666b0 unk30;

    __forceinline ~Object2_1407666b0()
    {
        vtable = DAT_142cff338;
        BSTArray_dtor(&unk30);
        ReleaseRef_1407666b0(unk28);
        ReleaseRef_1407666b0(unk20);
        BSTaskJobber_Task_dtor(this);
    }
};

void ObstacleTaskData_dtor(Object2_1407666b0* obj)
{
    obj->~Object2_1407666b0();
}
}   // namespace f4m_1407666b0

// @f4 0x140766c90
// ObstacleTaskData::SortOperations   navmeshobstacletask.cpp:365
namespace f4m_140766ca0 {
class ObstacleTaskNavMeshOperation { char pad[0x20]; };

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T, A>& arArray, F& arCompare, unsigned aiLeft, unsigned aiRight);

template <class T, class F, class A>
void ArrayQuickSortRecursive(BSTArray<T, A>& arArray, F& arCompare, unsigned aiLeft, unsigned aiRight);

template <class T, class F, class A>
void ArrayQuickSort(BSTArray<T, A>& arArray, F& arCompare)
{
    if (arArray.size > 1)
    {
        unsigned right = arArray.size - 1;
        if (right == 0)
            return;
        unsigned pivot = ArrayPartitionRecursive<T, F, A>(arArray, arCompare, 0, right);
        if (pivot != 0)
            ArrayQuickSortRecursive<T, F, A>(arArray, arCompare, 0, pivot - 1);
        if (pivot < arArray.size - 1)
            ArrayQuickSortRecursive<T, F, A>(arArray, arCompare, pivot + 1, right);
    }
}

class ObstacleTaskData
{
public:
    char pad[0x30];
    BSTArray<ObstacleTaskNavMeshOperation, BSTArrayHeapAllocator> Operations;

    static int SortOperationsFunction(const ObstacleTaskNavMeshOperation& a, const ObstacleTaskNavMeshOperation& b);
    void SortOperations();
};

// src: PC_PDB_2019 0x140766ca0
void ObstacleTaskData::SortOperations()
{
    ArrayQuickSort<ObstacleTaskNavMeshOperation, int(const ObstacleTaskNavMeshOperation&, const ObstacleTaskNavMeshOperation&), BSTArrayHeapAllocator>(Operations, SortOperationsFunction);
}
}   // namespace f4m_140766ca0

// @f4 0x1407671a0
// ObstacleTaskData::GetSrcNavMesh   navmeshobstacletask.cpp:98
namespace f4m_1407671b0 {
struct RefCountedObject_1407671b0 {
    virtual void unk00(int flags) = 0;

    long refCount;
};

struct RefHolderSource_1407671b0 {
    uint64_t field00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RefCountedObject_1407671b0* object;
};

bool ObstacleTaskData_GetSrcNavMesh(RefHolderSource_1407671b0* source, RefCountedObject_1407671b0** target)
{
    RefCountedObject_1407671b0* incoming = source->object;
    if (incoming != 0) {
        RefCountedObject_1407671b0* previous = *target;
        if (incoming != previous) {
            _InterlockedIncrement(&incoming->refCount);
            *target = incoming;
            if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
                previous->unk00(1);
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1407671b0

// @f4 0x1407671f0
// ObstacleTaskData::GetNewNavMesh   navmeshobstacletask.cpp:113
namespace f4m_140767200 {
struct RefObject
{
    virtual void unknown000(uint32_t decrement) = 0;
    long refCount;
};

struct Slot
{
    RefObject* pointer;
};

struct Holder
{
    uint8_t unknown000[0x28];
    RefObject* pointer;
};

bool ObstacleTaskData_GetNewNavMesh(Holder* object, Slot* slot)
{
    RefObject* next = object->pointer;
    if (next != NULL)
    {
        RefObject* previous = slot->pointer;
        if (next != previous)
        {
            _InterlockedIncrement(&next->refCount);
            slot->pointer = next;
            if (previous != NULL)
            {
                if (_InterlockedDecrement(&previous->refCount) == 0)
                    previous->unknown000(1);
            }
        }
        return true;
    }
    return false;
}
}   // namespace f4m_140767200

// @f4 0x140767240
// ObstacleTaskData::PrintDebugText   navmeshobstacletask.cpp:551
namespace f4m_140767250 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x18];
    Object3* m18;
    uint8_t pad20[0x10];
    void* m30;
    uint8_t pad38[0x8];
    unsigned int m40;
};

struct Object2
{
    virtual void vf0();
    virtual void vf2();
    virtual void vf1();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6(int, int, const char*, int);
};

struct Object3
{
    int m0;
};

extern char DAT_142cff168[];

void ObstacleTaskNavMeshOperation_PrintDebugText(void*, int, Object2*);

void ObstacleTaskData_PrintDebugText(Object* apArg1, int apArg2, Object2* apText)
{
    apText->vf6(apArg2, 1, DAT_142cff168, apArg1->m18->m0);
    unsigned int i = 0;
    if (i < apArg1->m40)
    {
        do
        {
            ObstacleTaskNavMeshOperation_PrintDebugText((uint8_t*)apArg1->m30 + (((unsigned __int64)i * 3) * 8), apArg2, apText);
            i++;
        } while (i < apArg1->m40);
    }
}
}   // namespace f4m_140767250

// @f4 0x1407672e0
// <lambda_7acd94d29d7b9aa05ab99b2517bfcc77>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407672f0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_7acd94d2_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407672f0

// @f4 0x140767360
// <lambda_eca1eacd3b968b65cc591e7146a0f6e3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140767370 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_eca1eacd_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140767370

// @f4 0x140767450
// <lambda_3e3cb610d927dd665244be50a07f7c98>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140767460 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3e3cb610_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140767460

// @f4 0x1407674a0
// <lambda_3e3cb610d927dd665244be50a07f7c98>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407674b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3e3cb610(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407674b0

// @f4 0x140767520
// <lambda_fb4f52465ed920c43774c69c3bc2d515>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140767530 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_fb4f5246_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140767530

// @f4 0x140767540
// <lambda_fb4f52465ed920c43774c69c3bc2d515>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140767550 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_fb4f5246(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140767550

// @f4 0x1407675b0
// ArrayPartitionRecursive<ObstacleTaskNavMeshOperation,int __cdecl(ObstacleTaskNavMeshOperation const &,ObstacleTaskNavMeshOperation const &),BSTArrayHeapAllocator>   bstarrayalg.inl:49
namespace f4m_1407675c0 {
class BSNavmeshObstacleData;
class BSNavmesh;
template<class T> class NiPointer { T* ptr; };
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer { T* pPtr; };
enum OBSTACLE_TASK_TYPE : int;
enum OBSTACLE_TASK_RESULT : int;
class ObstacleTaskNavMeshOperation {
    NiPointer<BSNavmeshObstacleData> spObstacle;
    OBSTACLE_TASK_TYPE eType;
    OBSTACLE_TASK_RESULT eResult;
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spNavMesh;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

extern void BSTArrayInternal_SwapElements(void* apBuffer1, void* apBuffer2, void* apBufferTemp, unsigned int aiElemSize);

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T, A>&, F&, unsigned, unsigned);

typedef int OperationOrder(const ObstacleTaskNavMeshOperation&, const ObstacleTaskNavMeshOperation&);

template <>
// src: PC_PDB_2019 0x1407675c0
unsigned ArrayPartitionRecursive(BSTArray<ObstacleTaskNavMeshOperation, BSTArrayHeapAllocator>& arArray,
                                 OperationOrder& arFunctor, unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ObstacleTaskNavMeshOperation& pivot = arArray[aiLowIndex];
    unsigned char temporary[sizeof(ObstacleTaskNavMeshOperation)];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < last)
            BSTArrayInternal_SwapElements(&arArray[left], &arArray[last], temporary, sizeof(temporary));
    }
    BSTArrayInternal_SwapElements(&arArray[aiLowIndex], &arArray[last], temporary, sizeof(temporary));
    return last;
}
}   // namespace f4m_1407675c0

// @f4 0x1407676a0
// ArrayQuickSortRecursive<ObstacleTaskNavMeshOperation,int __cdecl(ObstacleTaskNavMeshOperation const &,ObstacleTaskNavMeshOperation const &),BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_1407676b0 {
struct SortContext;

// Array sorted in place by a quicksort (BSTArray layout).
struct SortableArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void ArrayQuickSortRecursive_f(SortContext* context, uint32_t low, uint32_t high);
};

uint32_t ArrayPartitionRecursive_f(SortableArray* array, SortContext* context, uint32_t low, uint32_t high);

// Quicksorts the elements in [low, high]: partitions, then sorts each side.
void SortableArray::ArrayQuickSortRecursive_f(SortContext* context, uint32_t low, uint32_t high)
{
    if (low < high)
    {
        uint32_t pivot = ArrayPartitionRecursive_f(this, context, low, high);
        if (pivot != 0)
            ArrayQuickSortRecursive_f(context, low, pivot - 1);
        if (pivot < size - 1)
            ArrayQuickSortRecursive_f(context, pivot + 1, high);
    }
}
}   // namespace f4m_1407676b0

// @f4 0x140767730
// QuickSort<ObstacleTaskNavMeshOperation,int __cdecl(ObstacleTaskNavMeshOperation const &,ObstacleTaskNavMeshOperation const &),BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_140767740 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_f(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_f(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_f(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_f(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_140767740

// @f4 0x1407677c0
// BSTArray<ObstacleTaskNavMeshOperation,BSTArrayHeapAllocator>::BSTArray<ObstacleTaskNavMeshOperation,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1407677d0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1407677d0

// @f4 0x140767840
// ObstacleTaskNavMeshOperation::ObstacleTaskNavMeshOperation   navmeshobstacletask.h:80
namespace f4m_140767850 {
// src: PC_PDB_2019 0x140767850

class NiRefObject {
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	uint32_t m_uiRefCount;
};

class BSNavmeshObstacleData : public NiRefObject {
};

class BSNavmesh {
public:
	virtual ~BSNavmesh();

	uint32_t uiRefCount;
};

// Pointer member volatile so assign keeps DecRef of a prior null (L0345-style counted assign).
template <class T>
class NiPointer {
public:
	T* volatile m_pObject;
};

template <class T>
class BSTSmartPointer {
public:
	T* volatile pPtr;
};

enum OBSTACLE_TASK_TYPE {};
enum OBSTACLE_TASK_RESULT {};

// Layout from pack PDB / matched Clear 0x140767c00.  src: PC_PDB_2019 0x140767850
class ObstacleTaskNavMeshOperation {
public:
	ObstacleTaskNavMeshOperation(
		const NiPointer<BSNavmeshObstacleData>& apObstacle,
		OBSTACLE_TASK_TYPE aeType,
		BSTSmartPointer<BSNavmesh>& aspNavMesh);

	NiPointer<BSNavmeshObstacleData> spObstacle;  // 00
	OBSTACLE_TASK_TYPE eType;                     // 08
	OBSTACLE_TASK_RESULT eResult;                 // 0C
	BSTSmartPointer<BSNavmesh> spNavMesh;         // 10
};

ObstacleTaskNavMeshOperation::ObstacleTaskNavMeshOperation(
	const NiPointer<BSNavmeshObstacleData>& apObstacle,
	OBSTACLE_TASK_TYPE aeType,
	BSTSmartPointer<BSNavmesh>& aspNavMesh)
{
	spObstacle.m_pObject = nullptr;
	spNavMesh.pPtr = nullptr;

	{
		BSNavmeshObstacleData* pOld = spObstacle.m_pObject;
		BSNavmeshObstacleData* pNew = apObstacle.m_pObject;
		if (pOld != pNew) {
			if (pNew) {
				_InterlockedIncrement(reinterpret_cast<long*>(&pNew->m_uiRefCount));
			}
			spObstacle.m_pObject = pNew;
			if (pOld) {
				uint32_t uiNew = _InterlockedDecrement(reinterpret_cast<long*>(&pOld->m_uiRefCount));
				if (uiNew == 0) {
					pOld->DeleteThis();
				}
			}
		}
	}

	eType = aeType;

	{
		BSNavmesh* pNew = aspNavMesh.pPtr;
		BSNavmesh* pOld = spNavMesh.pPtr;
		if (pNew != pOld) {
			if (pNew) {
				_InterlockedIncrement(reinterpret_cast<long*>(&pNew->uiRefCount));
			}
			spNavMesh.pPtr = pNew;
			if (pOld) {
				uint32_t uiNewRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount));
				if (uiNewRefCount == 0) {
					delete pOld;
				}
			}
		}
	}
}
}   // namespace f4m_140767850

// @f4 0x1407678e0
// BSTArray<ObstacleTaskNavMeshOperation,BSTArrayHeapAllocator>::~BSTArray<ObstacleTaskNavMeshOperation,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1407678f0 {
// NiRefObject: vtable at 0, count at +8.  src: PC_PDB_2019 (usage in 0x140767c00)
class NiRefObject {
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	uint32_t m_uiRefCount;
};

// Navmesh: vtable at 0, intrusive count at +8.  src: PC_PDB_2019 0x1424aca20
class BSNavmesh {
public:
	virtual ~BSNavmesh();

	uint32_t uiRefCount;
};

class BSNavmeshObstacleData : public NiRefObject {
};

// Element layout from the PDB (via ctor 0x140767850) / matched Clear 0x140767c00.
// src: PC_PDB_2019 0x140767850
struct ObstacleTaskNavMeshOperation {
	BSNavmeshObstacleData* spObstacle; // 00
	uint32_t eType;                    // 08
	uint32_t eResult;                  // 0C
	BSNavmesh* spNavMesh;              // 10
};

// Base destructors are not in the shared header yet; call by pack placeholder.
void BSTArrayBase_dtor(BSTArrayBase* apSelf);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apSelf);

// src: PC_PDB_2019 0x1407678f0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	~BSTArray();
};

// Destroys every element, frees the heap block, clears the count, then runs the two base destructors.
// Release order matches the verified Clear at 0x140767c00.
// src: PC_PDB_2019 0x1407678f0
template <>
BSTArray<ObstacleTaskNavMeshOperation, BSTArrayHeapAllocator>::~BSTArray()
{
	if (data) {
		uint32_t n32 = size;
		if (n32) {
			ObstacleTaskNavMeshOperation* item = static_cast<ObstacleTaskNavMeshOperation*>(data);
			size_t count = n32;
			do {
				BSNavmesh* pNav = item->spNavMesh;
				if (pNav) {
					uint32_t uiNewRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&pNav->uiRefCount));
					if (uiNewRefCount == 0) {
						delete pNav;
					}
				}
				BSNavmeshObstacleData* pObs = item->spObstacle;
				if (pObs) {
					uint32_t uiNewRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&pObs->m_uiRefCount));
					if (uiNewRefCount == 0) {
						pObs->DeleteThis();
					}
				}
				++item;
				--count;
			} while (count);
		}
		Deallocate();
		size = 0;
	}
	BSTArrayBase_dtor(this);
	BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1407678f0

// @f4 0x140767970
// ObstacleTaskNavMeshOperation::~ObstacleTaskNavMeshOperation
namespace f4m_140767980 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class DeletedRefObject
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The part of an object that this teardown touches: a reference-counted pointer at +0 (deleted through its
// second virtual) and one at +0x10 (deleted through its first virtual, the deleting destructor).
struct RefPointerPair_140767980
{
	NiPointer<NiRefObject>      m_first;   // 0
	uint64_t unk8;  // 8
	NiPointer<DeletedRefObject> m_second;  // 10

	void ObstacleTaskNavMeshOperation_dtor();
};

// The teardown written out: the pointers are released last to first (members in reverse order).
void RefPointerPair_140767980::ObstacleTaskNavMeshOperation_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_140767980

// @f4 0x1407679c0
// BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1407679d0 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted1407679d0 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer1407679d0 {
    RefCounted1407679d0* object;

    SmartPointer1407679d0* BSTSmartPointer_op_assign(const SmartPointer1407679d0& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer1407679d0* SmartPointer1407679d0::BSTSmartPointer_op_assign(const SmartPointer1407679d0& other)
{
    RefCounted1407679d0* newObject = other.object;
    RefCounted1407679d0* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_1407679d0

// @f4 0x140767a30
// ObstacleTaskData::`scalar deleting destructor'
namespace f4m_140767a40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void ObstacleTaskData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ObstacleTaskData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ObstacleTaskData_dtor(apArg1, apArg2);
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
}   // namespace f4m_140767a40

// @f4 0x140767a90
// ObstacleTaskNavMeshOperation::`scalar deleting destructor'
namespace f4m_140767aa0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ObstacleTaskNavMeshOperation_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        Object2* value = apArg1->m10;
        long count0 = _InterlockedDecrement((long*)&apArg1->m10->m8);
        if (count0 == 0)
        {
            value->vf0(1);
        }
    }
    if (apArg1->m0 != 0)
    {
        Object3* value2 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value2->vf1();
        }
    }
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
}   // namespace f4m_140767aa0

// @f4 0x140767b20
// BSTArray<ObstacleTaskNavMeshOperation,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_140767b30 {
struct RefCounted {
    uint64_t vtable;
    uint32_t refCount;
};

struct Entry {
    RefCounted* first;
    uint32_t a;
    uint32_t b;
    RefCounted* second;
};

class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t Add(const Entry* src);
};

uint32_t EntryArray::Add(const Entry* src)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, 0x18);
    Entry* dest = (Entry*)((uint8_t*)data + (uint64_t)index * 0x18);
    if (dest) {
        dest->first = src->first;
        RefCounted* p = src->first;
        if (p) {
            _InterlockedIncrement((long*)&p->refCount);
        }
        dest->first = p;
        dest->a = src->a;
        dest->b = src->b;
        dest->second = src->second;
        RefCounted* q = src->second;
        if (q) {
            _InterlockedIncrement((long*)&q->refCount);
        }
    }
    return index;
}
}   // namespace f4m_140767b30

// @f4 0x140767bb0
// BSTArray<ObstacleTaskNavMeshOperation,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140767bc0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 24);
}
}   // namespace f4m_140767bc0

// @f4 0x140767bf0
// BSTArray<ObstacleTaskNavMeshOperation,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140767c00 {
// NiRefObject: vtable at 0, count at +8.  src: PC_PDB_2019 (usage in 0x140767c00)
class NiRefObject {
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	uint32_t m_uiRefCount;
};

// Navmesh: vtable at 0, intrusive count at +8.  src: PC_PDB_2019 0x1424aca20
class BSNavmesh {
public:
	virtual ~BSNavmesh();

	uint32_t uiRefCount;
};

class BSNavmeshObstacleData : public NiRefObject {
};

// Element as plain fields so Clear can release them in the game's order.
// src: PC_PDB_2019 0x140767850
struct ObstacleTaskNavMeshOperation {
	BSNavmeshObstacleData* spObstacle; // 00
	uint32_t eType;                    // 08
	uint32_t eResult;                  // 0C
	BSNavmesh* spNavMesh;              // 10
};

// src: PC_PDB_2019 0x140767c00
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	void Clear(bool abFreeMemory);
};

// src: PC_PDB_2019 0x140767c00
template <>
void BSTArray<ObstacleTaskNavMeshOperation, BSTArrayHeapAllocator>::Clear(bool abFreeMemory)
{
	if (data) {
		uint32_t n32 = size;
		if (n32) {
			ObstacleTaskNavMeshOperation* item = static_cast<ObstacleTaskNavMeshOperation*>(data);
			size_t count = n32;
			do {
				BSNavmesh* pNav = item->spNavMesh;
				if (pNav) {
					uint32_t uiNewRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&pNav->uiRefCount));
					if (uiNewRefCount == 0) {
						delete pNav;
					}
				}
				BSNavmeshObstacleData* pObs = item->spObstacle;
				if (pObs) {
					uint32_t uiNewRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&pObs->m_uiRefCount));
					if (uiNewRefCount == 0) {
						pObs->DeleteThis();
					}
				}
				++item;
				--count;
			} while (count);
		}
		if (abFreeMemory) {
			Deallocate();
		}
		size = 0;
	}
}
}   // namespace f4m_140767c00

// @f4 0x140767c80
// BSTArray<ObstacleTaskNavMeshOperation,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140767c90 {
struct Object_140767c90
{
    virtual void unk00(int flags) = 0;
    virtual void unk08() = 0;

    long refCount;
};

struct RefPairEntry_140767c90
{
    Object_140767c90* second;
    uint64_t unk08;
    Object_140767c90* first;
};

struct RefPairArray_140767c90
{
    RefPairEntry_140767c90* entries;
};

void BSTArray_DestructItems(RefPairArray_140767c90* array, uint32_t startIndex, uint32_t count)
{
    RefPairEntry_140767c90* entry = &array->entries[startIndex];
    for (uint32_t i = 0; i < count; ++i)
    {
        Object_140767c90* first = entry->first;
        if (first != 0 && _InterlockedDecrement(&first->refCount) == 0)
            first->unk00(1);

        Object_140767c90* second = entry->second;
        if (second != 0 && _InterlockedDecrement(&second->refCount) == 0)
            second->unk08();

        ++entry;
    }
}
}   // namespace f4m_140767c90

// @f4 0x140767d00
// BSTArray<ObstacleTaskNavMeshOperation,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140767d10 {
struct ObstacleTaskNavMeshOperation;  // ObstacleTaskNavMeshOperation

// BSTArray<ObstacleTaskNavMeshOperation, BSTArrayHeapAllocator>
struct ObstacleTaskNavMeshOperationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void ObstacleTaskNavMeshOperationArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 24  /* sizeof(ObstacleTaskNavMeshOperation) */);
}
}   // namespace f4m_140767d10

// @f4 0x140767d30
// BSTArray<ObstacleTaskNavMeshOperation,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140767d40 {
class BSNavmeshObstacleData {
public:
    virtual ~BSNavmeshObstacleData() throw();
    virtual void DeleteThis() throw();
    long refCount;
    unsigned DecRefCount() {
        unsigned newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
        return newRefCount;
    }
};

class BSNavmesh {
public:
    virtual ~BSNavmesh() throw();
    long refCount;
};

class ObstacleTaskNavMeshOperation {
public:
    BSNavmeshObstacleData* spObstacle;
    unsigned eType;
    unsigned eResult;
    BSNavmesh* spNavMesh;

    ~ObstacleTaskNavMeshOperation() throw() {
        BSNavmesh* mesh = spNavMesh;
        if (mesh && _InterlockedDecrement(&mesh->refCount) == 0)
            delete mesh;
        BSNavmeshObstacleData* obstacle = spObstacle;
        if (obstacle)
            obstacle->DecRefCount();
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void Remove(unsigned aiIndex, unsigned aiHowMany);
};

extern void BSTArray_DestructItems(void *self, unsigned int aiStartIndex, unsigned int aiCount);

template<>
// src: PC_PDB_2019 0x140767d40
void BSTArray<ObstacleTaskNavMeshOperation, BSTArrayHeapAllocator>::Remove(unsigned aiIndex, unsigned aiHowMany)
{
    if (aiHowMany == size) {
        ObstacleTaskNavMeshOperation* item = static_cast<ObstacleTaskNavMeshOperation*>(data);
        if (item) {
            const unsigned count = size;
            for (unsigned i = 0; i < count; ++i, ++item)
                item->~ObstacleTaskNavMeshOperation();
            size = 0;
        }
    } else {
        BSTArray_DestructItems(this, aiIndex, aiHowMany);
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(ObstacleTaskNavMeshOperation));
        size -= aiHowMany;
    }
}
}   // namespace f4m_140767d40

// @f4 0x140767df0
// BSTArray<ObstacleTaskNavMeshOperation,BSTArrayHeapAllocator>::Swap   bstarray.inl:1300
namespace f4m_140767e00 {
struct Entry
{
    uint8_t unknown000[0x18];
};

struct Container
{
    Entry* entries;
};

void BSTArrayInternal_SwapElements(const Entry* first, const Entry* second, uint8_t* result, uint32_t size);

void BSTArray_Swap(Container* object, uint32_t firstIndex, uint32_t secondIndex)
{
    uint8_t result[0x18];
    BSTArrayInternal_SwapElements(&object->entries[firstIndex], &object->entries[secondIndex], result, 0x18);
}
}   // namespace f4m_140767e00

// @f4 0x140767e30
// BSTArrayInternal::SwapItems<ObstacleTaskNavMeshOperation,24>::Swap   bstarray.inl:1231
namespace f4m_140767e40 {
void BSTArrayInternal_SwapElements(void* apA, void* apB, void* apBuffer, unsigned int auiSize);

void BSTArrayInternal_SwapItems_Swap(void* apA, void* apB)
{
	char acBuffer[24];
	BSTArrayInternal_SwapElements(apA, apB, acBuffer, 24);
}
}   // namespace f4m_140767e40

// @f4 0x142a65190
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a651a0 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a651a0

// @f4 0x142a651c0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a651d0 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a651d0

// @f4 0x142a651d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a651e0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a651e0

// @f4 0x142a651e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a651f0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a651f0

// @f4 0x142a651f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a65200 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a65200

// @f4 0x142a65200
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a65210 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a65210

// @f4 0x142a65210
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a65220 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a65220

// @f4 0x142a65220
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a65230 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a65230

// @f4 0x142a65230
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a65240 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a65240

// @f4 0x142a65250
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a65260 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a06094;
extern float DAT_145a06098;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a06094 = fBS2HkScaleSC_f;
    DAT_145a06098 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a65260

// @f4 0x142a65280
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a65290 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a06084;
extern float DAT_145a06088;

void bhkConvert_init_vHk2BSScaleSC()
{
    const float initialValue = fHk2BSScaleSC;
    vHk2BSScaleSC_f = initialValue;
    DAT_145a06084 = initialValue;
    DAT_145a06088 = initialValue;
}
}   // namespace f4m_142a65290

// @f4 0x142bbdea0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bbdeb0 {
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
void DestroyNiPtrArray_142bbdeb0() {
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
}   // namespace f4m_142bbdeb0

// @f4 0x142bbdf00
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbdf10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bbdf10

// @f4 0x142bbdf10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bbdf20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bbdf20

// @f4 0x142bbdf20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bbdf30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bbdf30

// @f4 0x142bbdf30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bbdf40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bbdf40

// @f4 0x142bbdf40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bbdf50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bbdf50
