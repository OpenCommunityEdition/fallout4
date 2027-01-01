#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <cstdint>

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
