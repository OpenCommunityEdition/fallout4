#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "NiPoint3.h"
#include <intrin.h>
#include "TESForm.h"
#include <type_traits>
#include <stdlib.h>
#include <float.h>
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include <xmmintrin.h>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include <stddef.h>

// @f4 0x1424d6980
// DynamicNavmesh::DynamicNavmesh   bsdynamicnavmesh.cpp:638
namespace f4m_1424d6990 {
// src: PC_PDB_2019 0x1424d6990

extern void* DAT_1458e0ae8;      // DynamicNavmesh* pinstanceS
extern uint8_t DAT_1438cc980;    // MemoryManager singleton / init buffer
extern uint32_t DAT_1438cce00;   // unsigned uiinitFence
extern const uint8_t DAT_1436d13e4;  // deadbeef sentinel of the empty scatter table

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

class DynamicNavmesh;

class MemoryManager
{
protected:
    void* Allocate(uint64_t size, uint32_t alignment, bool inPlace);
    static void UpdateInitState(char* buffer, uint32_t* fence);

    friend void* operator new(size_t size);
    friend class DynamicNavmesh;
};

// The engine's global operator new allocates through the memory manager.
inline void* operator new(size_t size)
{
    return reinterpret_cast<MemoryManager*>(&DAT_1438cc980)->Allocate(size, 0, false);
}

class BSThread
{
public:
    enum StackSize
    {
        kStackSize_64KB = 0x10000
    };

    bool Initialize(StackSize stackSize, const char* name);
};

// Static pointer of the engine's singleton base.  src: RTTI
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T, class Op>
class BSTSingletonSDM
{
public:
    BSTSingletonSDM()
    {
        DAT_1458e0ae8 = reinterpret_cast<void*>(this);
    }

    uint64_t unk00;
};

// BSTArray<T, BSTArrayHeapAllocator>: 24 bytes, allocator then element count.
template <class T>
class NavArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;

    NavArray()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(&base);
    }
};

// BSTSet<T, BSTScatterTableDefaultHashPolicy>: an empty scatter table with the shared sentinel.
#pragma pack(push, 4)
class NavSet
{
public:
    NavSet(const void* emptyTable)
        : unk0c(0), unk14(0), empty(emptyTable), unk28(0)
    {
    }

    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint64_t unk0c;
    uint32_t unk14;
    const void* empty;
    uint32_t unk20;
    uint32_t unk24;
    uint64_t unk28;
};
#pragma pack(pop)

// BSSpinLock, spelled out: the owning thread and the (volatile) lock count.
struct W6Lock
{
    W6Lock()
    {
        owningThread = 0;
        lockCount = 0;
    }

    uint32_t owningThread;
    volatile uint32_t lockCount;
};

class DynamicNavmesh : public BSTSingletonSDM<DynamicNavmesh, BSTSingletonSDMOpStaticBuffer>
{
public:
    class BuildThread : public BSThread
    {
    public:
        BuildThread() throw();

        uint8_t unk00[0xb8];
    };

    struct PrecutActivationRecord
    {
        uint32_t unk00;
    };

    struct OperationRecord
    {
        uint32_t unk00;
    };

    DynamicNavmesh();

    NavArray<PrecutActivationRecord> PrecutTogglesA;      // 0x08
    NavArray<uint32_t> NewNavmeshesToPrecutA;             // 0x20
    NavSet ActivePrecutIDsA;                              // 0x38
    NavArray<OperationRecord> OperationsA;                // 0x68
    W6Lock kUpdatePrecutLock;                             // 0x80
    W6Lock kUpdateOperationsLock;                         // 0x88
    BuildThread* pBuildThread;                            // 0x90
    float LastModificationTime;                           // 0x98
    bool bNeedsBuild;                                     // 0x9c
    bool bWaitingForPathManager;                          // 0x9d
};

DynamicNavmesh::DynamicNavmesh()
    : PrecutTogglesA()
    , NewNavmeshesToPrecutA()
    , ActivePrecutIDsA(&DAT_1436d13e4)
    , OperationsA()
    , kUpdatePrecutLock()
    , kUpdateOperationsLock()
    , LastModificationTime(0.0f)
    , bNeedsBuild(false)
    , bWaitingForPathManager(false)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }

    BuildThread* pThread = new BuildThread();
    pBuildThread = pThread;
    pThread->Initialize(BSThread::kStackSize_64KB, "DynamicNavmeshBuildThread");
}
}   // namespace f4m_1424d6990

// @f4 0x1424d6ba0
// DynamicNavmesh::Shutdown   bsdynamicnavmesh.cpp:651
namespace f4m_1424d6bb0 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x1424d6bb0 (declaration types; members are read and written at byte offsets)

void BSThread_Close(uint8_t*);
void DynamicNavmesh_BuildThread_Shutdown(uint8_t*);

struct Vol1424d6bb0_48_uint8_t
{
    uint8_t pad0[0x48];
    uint8_t volatile f;
};

void DynamicNavmesh_Shutdown(uint8_t* self)
{
    if ((*(uint64_t*)(self + 0x90) != (uint64_t)0)) {
        if (((uint8_t)((Vol1424d6bb0_48_uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x90)))->f != (uint8_t)0x0)) {
            DynamicNavmesh_BuildThread_Shutdown((uint8_t*)*(uint64_t*)(self + 0x90));
            BSThread_Close((uint8_t*)*(uint64_t*)(self + 0x90));
        }
        if ((*(uint64_t*)(self + 0x90) != (uint64_t)0)) {
            ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x90))))(*(uint64_t*)(self + 0x90), 1);
        }
        *(uint64_t*)(self + 0x90) = (uint64_t)0;
    }
}
}   // namespace f4m_1424d6bb0

// @f4 0x1424d7c30
// DynamicNavmesh::RemoveNavmeshesForCreatedObjects   bsdynamicnavmesh.cpp:927
namespace f4m_1424d7c40 {
extern __declspec(thread) uint32_t etMemContextS;

extern uint64_t DAT_145b5b6d8;
extern const float DAT_142c4b194;

struct SavedContext
{
    uint32_t value;
};

struct FoundVisitor
{
    bool* found;
};

struct VisitList
{
    void BSTArray_ConditionalRemove(const FoundVisitor& visitor, bool recurse);
};

struct TimedOwner
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    VisitList list;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    float time;
    bool timed;

    void DynamicNavmesh_RemoveNavmeshesForCreatedObjects();
};

// Visits the list and, when something was found, records the current time.
void TimedOwner::DynamicNavmesh_RemoveNavmeshesForCreatedObjects()
{
    SavedContext saved = {etMemContextS};
    etMemContextS = 0x4a;
    bool found = false;
    FoundVisitor visitor = {&found};
    list.BSTArray_ConditionalRemove(visitor, true);
    if (found)
    {
        float now = static_cast<float>(DAT_145b5b6d8) * DAT_142c4b194;
        timed = true;
        time = now;
    }
    etMemContextS = saved.value;
}
}   // namespace f4m_1424d7c40

// @f4 0x1424d7f30
// DynamicNavmesh::ForceUpdate   bsdynamicnavmesh.cpp:746
namespace f4m_1424d7f40 {
void DynamicNavmesh_Update(char* object);

// Sets the flag at offset 0x9C, clears the 32-bit value at offset 0x98 and continues in DynamicNavmesh_Update.
void DynamicNavmesh_ForceUpdate(char* object)
{
    object[0x9C] = 1;
    *reinterpret_cast<unsigned int*>(object + 0x98) = 0;
    DynamicNavmesh_Update(object);
}
}   // namespace f4m_1424d7f40

// @f4 0x1424d8360
// DynamicNavmesh::OperationRecord::operator=   bsdynamicnavmesh.cpp:2408
namespace f4m_1424d8370 {
struct NiPoint4 {
    float x, y, z, w;
};

struct NiMatrix3 {
    NiPoint4 m_pEntry[3];
};

struct NiTransform {
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

struct __declspec(align(16)) OrientedBoundingBox {
    NiTransform Transform;
    NiPoint3 MinLocalPos;
    NiPoint3 MaxLocalPos;
};

struct AxisAlignedBoundingBox {
    NiPoint3 Min;
    NiPoint3 Max;
};

struct NavMesh {
    virtual void dtr_BaseFormComponent(__int64 flags) = 0;  // src: PDB 1.10.155
    char pad[0x28];
    volatile long uiRefCount;
};

struct SmartPtr {
    NavMesh* pPtr;
};

struct ObstacleData;
struct ObstacleRef {
    ObstacleData* pPtr;
};
struct ObstacleArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct OperationRecord {
    unsigned int uiParentID;
    unsigned char Layer;
    OrientedBoundingBox Bounds;
    SmartPtr spNavmeshToInject;
    AxisAlignedBoundingBox NavmeshBounds;
    ObstacleArray spObstaclesA;
    ObstacleArray spUndercutObstaclesA;
};

extern "C" void BSTArray_CopyTo(const void* src, void* dst);

// src: PDB 1.10.155 DynamicNavmesh::OperationRecord::operator=
OperationRecord* DynamicNavmesh_OperationRecord_op_assign(OperationRecord* thisPtr, const OperationRecord* arOther)
{
    thisPtr->uiParentID = arOther->uiParentID;

    const NiTransform& srcT = arOther->Bounds.Transform;
    NiTransform& dstT = thisPtr->Bounds.Transform;
    {
        float w = srcT.m_Rotate.m_pEntry[0].w;
        float z = srcT.m_Rotate.m_pEntry[0].z;
        float y = srcT.m_Rotate.m_pEntry[0].y;
        float x = srcT.m_Rotate.m_pEntry[0].x;
        dstT.m_Rotate.m_pEntry[0].x = x;
        dstT.m_Rotate.m_pEntry[0].y = y;
        dstT.m_Rotate.m_pEntry[0].z = z;
        dstT.m_Rotate.m_pEntry[0].w = w;
    }
    {
        float x = srcT.m_Rotate.m_pEntry[1].x;
        float y = srcT.m_Rotate.m_pEntry[1].y;
        float z = srcT.m_Rotate.m_pEntry[1].z;
        float w = srcT.m_Rotate.m_pEntry[1].w;
        dstT.m_Rotate.m_pEntry[1].x = x;
        dstT.m_Rotate.m_pEntry[1].y = y;
        dstT.m_Rotate.m_pEntry[1].z = z;
        dstT.m_Rotate.m_pEntry[1].w = w;
    }
    {
        float x = srcT.m_Rotate.m_pEntry[2].x;
        float y = srcT.m_Rotate.m_pEntry[2].y;
        float z = srcT.m_Rotate.m_pEntry[2].z;
        float w = srcT.m_Rotate.m_pEntry[2].w;
        dstT.m_Rotate.m_pEntry[2].x = x;
        dstT.m_Rotate.m_pEntry[2].y = y;
        dstT.m_Rotate.m_pEntry[2].z = z;
        dstT.m_Rotate.m_pEntry[2].w = w;
    }
    dstT.m_Translate.x = srcT.m_Translate.x;
    dstT.m_Translate.y = srcT.m_Translate.y;
    dstT.m_Translate.z = srcT.m_Translate.z;
    dstT.m_fScale = srcT.m_fScale;

    thisPtr->Bounds.MinLocalPos.x = arOther->Bounds.MinLocalPos.x;
    thisPtr->Bounds.MinLocalPos.y = arOther->Bounds.MinLocalPos.y;
    thisPtr->Bounds.MinLocalPos.z = arOther->Bounds.MinLocalPos.z;
    thisPtr->Bounds.MaxLocalPos.x = arOther->Bounds.MaxLocalPos.x;
    thisPtr->Bounds.MaxLocalPos.y = arOther->Bounds.MaxLocalPos.y;
    thisPtr->Bounds.MaxLocalPos.z = arOther->Bounds.MaxLocalPos.z;

    NavMesh* pPtr = arOther->spNavmeshToInject.pPtr;
    NavMesh* oldPtr = thisPtr->spNavmeshToInject.pPtr;
    if (pPtr != oldPtr) {
        if (pPtr != nullptr) {
            _InterlockedIncrement(&pPtr->uiRefCount);
        }
        thisPtr->spNavmeshToInject.pPtr = pPtr;
        if (oldPtr != nullptr && _InterlockedDecrement(&oldPtr->uiRefCount) == 0) {
            oldPtr->dtr_BaseFormComponent(1);
        }
    }

    thisPtr->NavmeshBounds.Min.x = arOther->NavmeshBounds.Min.x;
    thisPtr->NavmeshBounds.Min.y = arOther->NavmeshBounds.Min.y;
    thisPtr->NavmeshBounds.Min.z = arOther->NavmeshBounds.Min.z;
    thisPtr->NavmeshBounds.Max.x = arOther->NavmeshBounds.Max.x;
    thisPtr->NavmeshBounds.Max.y = arOther->NavmeshBounds.Max.y;
    thisPtr->NavmeshBounds.Max.z = arOther->NavmeshBounds.Max.z;

    BSTArray_CopyTo(&arOther->spObstaclesA, &thisPtr->spObstaclesA);
    return thisPtr;
}
}   // namespace f4m_1424d8370

// @f4 0x1424d9ee0
// DynamicNavmesh::BuildThread::SetTask   bsdynamicnavmesh.cpp:2430
namespace f4m_1424d9ef0 {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* event);

struct TaskSlot
{
    void* task;
};

void BSTSmartPointer_op_assign(TaskSlot* slot);

// Worker that runs one task at a time and signals an event when started.
struct TaskWorker
{
    uint8_t unk00[0x98];
    void* startEvent;   // 0x98
    uint8_t unka0[8];
    TaskSlot current;   // 0xa8

    void DynamicNavmesh_BuildThread_ResetAllNavmeshReplacements();
    void DynamicNavmesh_BuildThread_CreateRecordsForOverlappedNavmeshes();
    bool DynamicNavmesh_BuildThread_SetTask();
};

// Starts the next task when idle; false while a task is still running.
bool TaskWorker::DynamicNavmesh_BuildThread_SetTask()
{
    TaskSlot* slot = &current;
    if (!slot->task)
    {
        BSTSmartPointer_op_assign(slot);
        DynamicNavmesh_BuildThread_ResetAllNavmeshReplacements();
        DynamicNavmesh_BuildThread_CreateRecordsForOverlappedNavmeshes();
        SetEvent(startEvent);
        return true;
    }
    return false;
}
}   // namespace f4m_1424d9ef0

// @f4 0x1424d9f30
// DynamicNavmesh::BuildThread::ClearTask   bsdynamicnavmesh.cpp:2456
namespace f4m_1424d9f40 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock_1424d9f40
{
    volatile long refCount;
};

// An object holding a reference-counted block at +0xa8.
struct BlockOwner_1424d9f40
{
    uint64_t unk00[21];
    RefCountedBlock_1424d9f40* block;
};

void DynamicNavmesh_BuildTask_dtor(RefCountedBlock_1424d9f40* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Detaches the held block; the last owner runs its finaliser and hands the
// block to the default allocator.
void DynamicNavmesh_BuildThread_ClearTask(BlockOwner_1424d9f40* owner)
{
    RefCountedBlock_1424d9f40* object = owner->block;
    if (object == nullptr)
        return;

    owner->block = nullptr;
    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    DynamicNavmesh_BuildTask_dtor(object);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, object, false);
}
}   // namespace f4m_1424d9f40

// @f4 0x1424d9fc0
// DynamicNavmesh::BuildThread::GetTaskCompleted   bsdynamicnavmesh.cpp:2463
namespace f4m_1424d9fd0 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long ms);

struct Waiter_1424d9fd0
{
    uint8_t pad[0xA0];
    void* handle;   // 0xA0

    bool DynamicNavmesh_BuildThread_GetTaskCompleted();
};

bool Waiter_1424d9fd0::DynamicNavmesh_BuildThread_GetTaskCompleted()
{
    return WaitForSingleObject(handle, 0) == 0;
}
}   // namespace f4m_1424d9fd0

// @f4 0x1424da010
// DynamicNavmesh::BuildThread::Shutdown   bsdynamicnavmesh.cpp:2494
namespace f4m_1424da020 {
struct Object;

struct Object
{
	char pad00[0x50];
	BSTArrayHeapAllocator k50;
	unsigned int u60;
	char pad64[0x34];
	unsigned __int64 u98;
	unsigned __int64 ua0;
	unsigned __int64 ua8;
	unsigned char ub0;
};

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void*, unsigned long, int);
void BSTArray_DestructItems(void*, unsigned int, unsigned int);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void*);

void DynamicNavmesh_BuildThread_Shutdown(Object* apThis, unsigned int auiArg1)
{
	apThis->ub0 = 1;
	if (apThis->ua8)
	{
	WaitForSingleObjectEx((void*)apThis->ua0, (unsigned int)auiArg1 | 0xffffffff, 0);
	}
	if (apThis->k50.data)
	{
	BSTArray_DestructItems(&apThis->k50, 0, apThis->u60);
	apThis->k50.Deallocate();
	apThis->u60 = 0;
	}
	SetEvent((void*)apThis->u98);
}
}   // namespace f4m_1424da020

// @f4 0x1424da090
// DynamicNavmesh::BuildThread::ThreadProc   bsdynamicnavmesh.cpp:2476
namespace f4m_1424da0a0 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* h, unsigned long ms, int alertable);
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void* h);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* h);

class BSEventFlag
{
public:
    void Wait()  { WaitForSingleObjectEx(handle, 0xFFFFFFFF, 0); }
    void Reset() { ResetEvent(handle); }
    void Set()   { SetEvent(handle); }

    void* handle;
};

class BSThread
{
public:
    virtual ~BSThread();
    virtual unsigned int ThreadProc();

    char pad08[0x40];
    bool IsRunning() const { return running; }
    volatile bool running;                   // 0x48
    char pad49[0x50 - 0x49];
};

namespace DynamicNavmesh
{
    class BuildTask;

    class BuildThread : public BSThread
    {
    public:
        virtual unsigned int ThreadProc();
        void Build();

        char arrays[0x98 - 0x50];
        BSEventFlag HasWork;        // 0x98
        BSEventFlag WorkComplete;   // 0xa0
        BuildTask* spBuildTask;     // 0xa8
        bool Exiting;               // 0xb0
    };

    // src: PC_PDB_2019 0x1424da0a0
    unsigned int BuildThread::ThreadProc()
    {
        while (running && !Exiting)
        {
            HasWork.Wait();
            HasWork.Reset();
            WorkComplete.Reset();
            if (spBuildTask && !Exiting)
                Build();
            WorkComplete.Set();
        }
        return 0;
    }
}
}   // namespace f4m_1424da0a0

// @f4 0x1424da1e0
// DynamicNavmesh::BuildThread::GetNavmeshReplacementRecord   bsdynamicnavmesh.cpp:1009
namespace f4m_1424da1f0 {
// src: RTTI
class BSThread {
public:
    virtual ~BSThread();

private:
    // The derived class layout gives the extent of the thread state.
    std::aligned_storage<0x48, 8>::type threadState;
};

class TESFile;

// src: RTTI
class TESChildCell {
public:
    virtual ~TESChildCell();
};

// src: RTTI
class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual unsigned int GetNavmeshID() const;  // src: reasoned name
};

// src: RTTI
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {};

class NavMeshInfo {
public:
    unsigned int GetNavmeshID() const { return navmeshID; }  // src: reasoned name

private:
    unsigned int navmeshID;
};

class BSNavmeshObstacleData;

template <class T>
class NiPointer {
    T* pointer;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pointer; }
    T* get() const { return pointer; }

private:
    T* pointer;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    T& operator[](unsigned int index) { return GetData()[index]; }
};

namespace DynamicNavmesh {
class BuildThread : public BSThread {
    struct NavmeshReplacementRecord {
        NavMeshInfo* pInfo;
        BSTSmartPointer<NavMesh> spNewNavmesh;
        BSTSmartPointer<NavMesh> spOriginalNavmesh;
        BSTArray<NiPointer<BSNavmeshObstacleData>> spObstaclesA;
    };

    NavmeshReplacementRecord* GetNavmeshReplacementRecord(unsigned int aNavmeshID);

    BSTArray<NavmeshReplacementRecord> CurrentNavmeshReplacementsA;
};
}

// src: PC_PDB_2019 0x1424da1f0
DynamicNavmesh::BuildThread::NavmeshReplacementRecord*
DynamicNavmesh::BuildThread::GetNavmeshReplacementRecord(unsigned int aNavmeshID)
{
    NavmeshReplacementRecord* result = nullptr;
    const unsigned int count = CurrentNavmeshReplacementsA.size;
    unsigned int i = 0;
    for (__int64 index = 0; index < count; ++i, ++index) {
        const NavmeshReplacementRecord& record = CurrentNavmeshReplacementsA.GetData()[index];
        if (record.spOriginalNavmesh->GetNavmeshID() == aNavmeshID ||
            (record.spNewNavmesh.get() && record.spNewNavmesh->GetNavmeshID() == aNavmeshID) ||
            record.pInfo->GetNavmeshID() == aNavmeshID) {
            result = &CurrentNavmeshReplacementsA[i];
            break;
        }
    }
    return result;
}
}   // namespace f4m_1424da1f0

// @f4 0x1424dd180
// DynamicNavmesh::BuildThread::BreakEdgeAndUpdateOpenEdgeList   bsdynamicnavmesh.cpp:1533
namespace f4m_1424dd190 {
struct Vec3_1424dd190
{
    Vec3_1424dd190(const Vec3_1424dd190& other) : x(other.x), y(other.y), z(other.z) {}
    float x, y, z;
};

class Target_1424dd190;

uint16_t BSNavmesh_AddVertex(Target_1424dd190* target, const Vec3_1424dd190& position);

class Owner_1424dd190
{
public:
    float DynamicNavmesh_BuildThread_BreakEdgeAndUpdateOpenEdgeList(Target_1424dd190* target, int a, uint16_t id, void* extra);
    float DynamicNavmesh_BuildThread_BreakEdgeAndUpdateOpenEdgeList_2(Target_1424dd190* target, int a, const Vec3_1424dd190* position, void* extra);
};

float Owner_1424dd190::DynamicNavmesh_BuildThread_BreakEdgeAndUpdateOpenEdgeList_2(Target_1424dd190* target, int a, const Vec3_1424dd190* position, void* extra)
{
    Vec3_1424dd190 pos(*position);
    uint16_t id = BSNavmesh_AddVertex(target, pos);
    return DynamicNavmesh_BuildThread_BreakEdgeAndUpdateOpenEdgeList(target, a, id, extra);
}
}   // namespace f4m_1424dd190

// @f4 0x1424deed0
// `anonymous namespace'::DisableTriangle   bsdynamicnavmesh.cpp:206
namespace f4m_1424deee0 {
struct NavTriangle
{
    uint16_t vertices[3];
    uint16_t neighbors[3];
    uint32_t edgeData;
    uint32_t flags;
    uint32_t triangleData;

    enum { Disconnected = 0xffff, Removed = 0x20 };

    void UnlinkNeighbor(uint16_t triangle)
    {
        uint32_t edgeFlags = flags;
        uint32_t edge = 0;
        size_t slot = 0;
        uint32_t mask = 1;
        for (; edge < 3; ++edge, ++slot, mask = _rotl(mask, 1))
        {
            if (!(edgeFlags & (1u << edge)) && neighbors[slot] == triangle)
            {
                flags = edgeFlags & ~mask;
                neighbors[slot] = Disconnected;
                neighbors[edge] = Disconnected;
                break;
            }
        }
    }
};

struct NavMeshData
{
    std::aligned_storage<0x50, 8>::type meshState;
    NavTriangle* triangles;
};

struct NavMesh
{
    NavMeshData* mesh;
};

void DisableTriangle_f(NavMesh* mesh, uint16_t triangleIndex)
{
    const uint16_t disconnected = NavTriangle::Disconnected;
    NavTriangle& triangle = mesh->mesh->triangles[triangleIndex];
    uint32_t edgeMask = 1;
    uint16_t* neighborIndex = triangle.neighbors;
    size_t edgesRemaining = 3;
    do
    {
        if (!(triangle.flags & edgeMask) && *neighborIndex != disconnected)
        {
            NavTriangle& neighbor = mesh->mesh->triangles[*neighborIndex];
            neighbor.UnlinkNeighbor(triangleIndex);
        }
        edgeMask = _rotl(edgeMask, 1);
        ++neighborIndex;
    } while (--edgesRemaining);
    triangle.flags |= NavTriangle::Removed;
}
}   // namespace f4m_1424deee0

// @f4 0x1424defb0
// `anonymous namespace'::GatherOpenEdges   bsdynamicnavmesh.cpp:234
namespace f4m_1424defc0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    // src: f4decomp_symbols.json (BSScrapArrayAllocator::Deallocate)
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1424defc0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// One triangle of a navmesh.  src: PC_PDB_2019 BSNavmeshTriangle
struct BSNavmeshTriangle {
    bool IsDeleted() const { return (TriangleFlags >> 5) & 1; }

    uint16_t Vertices[3];
    uint16_t Triangles[3];
    float fHeight;
    uint32_t TriangleFlags;
    uint8_t ucTraversalFlags;
};

// A BSTArray of triangles on the heap allocator.
struct Unknown1424defc0TriangleArray {
    BSNavmeshTriangle& operator[](uint32_t index) { return static_cast<BSNavmeshTriangle*>(allocator.data)[index]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A BSTArray of vertices on the heap allocator.
struct Unknown1424defc0VertexArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The pathing data of a navmesh.  src: PC_PDB_2019 BSNavmesh
class BSNavmesh {
public:
    virtual ~BSNavmesh();

    uint32_t refCount;
    Unknown1424defc0VertexArray Vertices;
    Unknown1424defc0TriangleArray Triangles;
};

// src: PC_PDB_2019 NavMesh (base TESChildCell)
class TESChildCell {
public:
    virtual ~TESChildCell();
};

// src: PC_PDB_2019 NavMesh
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    uint16_t GetTriangleCount() { return static_cast<uint16_t>(Triangles.base.size); }
};

// src: PC_PDB_2019 0x1424defc0 (BSTSmartPointer<NavMesh>)
struct Unknown1424defc0NavMeshPtr {
    NavMesh* operator->() const { return pointer; }
    operator NavMesh*() const { return pointer; }

    NavMesh* pointer;
};

// A triangle of a navmesh.  src: PC_PDB_2019 BSFastNavmeshTriHandle
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle(BSNavmesh* apNavMesh, uint16_t ausTriangle) : pNavMesh(apNavMesh), usTriangle(ausTriangle) {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : pNavMesh(other.pNavMesh), usTriangle(other.usTriangle) {}

    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

// An edge of a navmesh triangle.  src: PC_PDB_2019 BSFastNavmeshEdgeHandle
struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle {
    BSFastNavmeshEdgeHandle(BSNavmesh* apNavMesh, uint16_t ausTriangle, int aiEdgeIndex) : BSFastNavmeshTriHandle(apNavMesh, ausTriangle), iEdgeIndex(aiEdgeIndex) {}
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& other) : BSFastNavmeshTriHandle(other), iEdgeIndex(other.iEdgeIndex) {}

    int iEdgeIndex;
};

// A BSScrapArray of edges.  src: PC_PDB_2019 0x1424defc0 (BSScrapArray<BSFastNavmeshEdgeHandle>)
class Unknown1424defc0EdgeArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Clear()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
    }

    void Add(const BSFastNavmeshEdgeHandle& item)
    {
        Unknown1424defc0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(BSFastNavmeshEdgeHandle));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<BSFastNavmeshEdgeHandle*>(pBuffer) + index) BSFastNavmeshEdgeHandle(item);
        }
    }
};

// Collects the open edges (no neighbour, not a portal) of the navmesh's triangles from aStartTriIndex to aEndTriIndex.
// src: PC_PDB_2019 0x1424defc0 (GatherOpenEdges, file-local)
void GatherOpenEdges_f(const Unknown1424defc0NavMeshPtr& arspNavmesh, Unknown1424defc0EdgeArray& arOpenEdgesA, uint16_t aStartTriIndex, uint16_t aEndTriIndex)
{
    arOpenEdgesA.Clear();
    int count = arspNavmesh->GetTriangleCount();
    for (uint16_t tri = aStartTriIndex; tri < count && tri <= aEndTriIndex; ++tri) {
        BSNavmeshTriangle* pTri = &arspNavmesh->Triangles[tri];
        if (pTri && !pTri->IsDeleted()) {
            for (int edge = 0; edge < 3; ++edge) {
                if (!(pTri->TriangleFlags & (1 << edge)) && pTri->Triangles[edge] == 0xffff) {
                    NavMesh* navmesh = arspNavmesh;
                    arOpenEdgesA.Add(BSFastNavmeshEdgeHandle(navmesh, tri, edge));
                }
            }
        }
    }
}
}   // namespace f4m_1424defc0

// @f4 0x1424df6a0
// `anonymous namespace'::PartitionNavmeshInCells   bsdynamicnavmesh.cpp:335
namespace f4m_1424df6b0 {
extern unsigned char DAT_142c49db8[];
extern unsigned char DAT_1438a3fb0[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
extern unsigned char tes_f[];
__int64 TES_GetSkyCell(__int64);
__int64 GridCellArray_Get(__int64, int, int);
__int64 NavMesh_GetParentCell(__int64);
__int64 MemoryManager_GetThreadScrapHeap(__int64);
void MemoryManager_UpdateInitState(__int64, __int64);
int BSTArrayBase_AddUninitialized(__int64, __int64, int, int);
int lambda_0ac9e295_op_call(__int64, __int64);
void BSTScatterTableBase_dtor(__int64);

struct AllocFunctor {
    void* vtable;    // +0x0
    void* allocator; // +0x8
    AllocFunctor(void* a) : vtable((void*)DAT_142c49db8), allocator(a) {}
};

struct ZeroPair {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    ZeroPair() : a(0), b(0), c(0) {}
};

struct HeapPair {
    void* heap;
    uint64_t z;
    HeapPair(void* h) : heap(h), z(0) {}
};

void PartitionNavmeshInCells_f(__int64 a0, __int64 a1)
{
    struct { __int64 q[12]; } lframe;
    unsigned int v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1012;
    unsigned int v1013;
    unsigned int v1018;
    __int64 v1027;
    __int64 v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1032;
    __int64 v1037;
    __int64 v_lh0;
    __int64 v1046;
    __int64 v1048;
    __int64 v1049;
    __int64 v1063;
    __int64 v1068;
    __int64 v1077;
    __int64 v1078;
    __int64 v1079;
    __int64 v1080;
    __int64 v1081;
    __int64 v1095;
    unsigned int v1096;
    unsigned int v1097;
    unsigned int v1098;
    unsigned int v1099;
    unsigned int v1100;
    unsigned int v1101;
    __int64 v1102;
    __int64 v1107;
    __int64 v1116;
    __int64 v1117;
    unsigned int v1122;
    __int64 v1131;
    __int64 v1136;
    __int64 v1145;
    __int64 v1146;
    __int64 v1162;
    __int64 t6;
    __int64 t9;
    int t11;
    unsigned char t14;
    v1007 = (unsigned int)(*(int*)((char*)((__int64)(a1)) + 16));
    v1008 = (__int64)((__int64)(a0));
    v1009 = (__int64)((__int64)(a1));
    v1010 = (__int64)((__int64)(a1) + (__int64)24);
    new ((AllocFunctor*)&lframe) AllocFunctor((void*)a1);
    v1012 = (__int64)((__int64)&lframe);
    v1013 = (unsigned int)((int)8);
    v1018 = (int)BSTArrayBase_AddUninitialized((__int64)(v1010), (__int64)(v1012), (int)((int)(v1007)), (int)((int)(v1013)));
    if (v1018 != (unsigned int)(-1)) {
        v1027 = (unsigned int)(v1018);
        v1028 = (__int64)(*(__int64*)((char*)(v1009) + 8));
        t6 = (__int64)(v1027 << (int)3);
        v1029 = (__int64)(v1028 + t6);
        if (v1029 != (__int64)0) {
            v1030 = (__int64)(*(__int64*)((char*)(v1008)));
            *(__int64*)((char*)(v1029)) = (__int64)(v1030);
            v1031 = (__int64)(*(__int64*)((char*)(v1008)));
            if (v1031 != (__int64)0) {
                t9 = (__int64)((__int64)&*(int*)((char*)(v1031) + 48));
                t11 = (int)_InterlockedIncrement((long*)(t9));
            }
        }
    }
    v1032 = (__int64)(*(__int64*)((char*)(v1008)));
    v1037 = (__int64)NavMesh_GetParentCell((__int64)(v1032));
    v_lh0 = (__int64)(v1037);
    if (v1037 != (__int64)0) {
        t14 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(v1037) + 64) & (unsigned char)1);
        if (t14 == (unsigned char)0) {
            v1046 = (__int64)((__int64)DAT_1438a3fb0);
            new ((ZeroPair*)((char*)&lframe + 60)) ZeroPair();
            *(__int64*)((char*)((__int64)&lframe) + 72) = (__int64)(v1046);
            if ((int)(*(int*)DAT_1438cce00) != (int)2) {
                v1048 = (__int64)((__int64)DAT_1438cce00);
                v1049 = (__int64)((__int64)DAT_1438cc980);
                MemoryManager_UpdateInitState((__int64)(v1049), (__int64)(v1048));
            }
            v1063 = (__int64)((__int64)DAT_1438cc980);
            v1068 = (__int64)MemoryManager_GetThreadScrapHeap((__int64)(v1063));
            v1077 = (__int64)((__int64)(*(__int64*)tes_f));
            new ((HeapPair*)((char*)&lframe + 80)) HeapPair((void*)v1068);
            v1078 = (__int64)(*(__int64*)((char*)(v1077) + 88));
            v1079 = (__int64)((__int64)&v_lh0);
            *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1079);
            v1080 = (__int64)((__int64)&lframe + (__int64)48);
            *(__int64*)((char*)((__int64)&lframe) + 32) = (__int64)(v1008);
            *(__int64*)((char*)((__int64)&lframe) + 40) = (__int64)(v1009);
            *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1080);
            if (v1078 != (__int64)0) {
                v1081 = (__int64)((__int64)&lframe + (__int64)16);
                lambda_0ac9e295_op_call((__int64)(v1081), (__int64)(v1078));
            } else {
                v1095 = (__int64)(*(__int64*)((char*)(v1077) + 24));
                v1096 = (unsigned int)(*(int*)((char*)(v1095) + 16));
                v1097 = (unsigned int)((int)1);
                v1098 = (unsigned int)((unsigned int)0);
                if (v1096 != (unsigned int)0) {
                    do {
                        if (v1097 != (unsigned int)1) goto L1424df861;
                        v1099 = (unsigned int)((unsigned int)0);
                        if (v1096 != (unsigned int)0) {
                            L1424df800:;
                            if (v1097 == (unsigned int)1) {
                                v1100 = (unsigned int)(v1099);
                                v1101 = (unsigned int)(v1098);
                                v1102 = (__int64)(v1095);
                                v1107 = (__int64)GridCellArray_Get((__int64)(v1102), (int)((int)(v1101)), (int)((int)(v1100)));
                                v1116 = (__int64)(*(__int64*)((char*)(v1107)));
                                if (v1116 != (__int64)0) {
                                    if ((unsigned char)*(unsigned char*)((char*)(v1116) + 68) == (unsigned char)8) {
                                        v1117 = (__int64)((__int64)&lframe + (__int64)16);
                                        v1122 = (int)lambda_0ac9e295_op_call((__int64)(v1117), (__int64)(v1116));
                                        v1097 = (unsigned int)(v1122);
                                    }
                                }
                                v1099 = (unsigned int)(v1099 + (unsigned int)1);
                                if (v1099 < (unsigned int)*(int*)((char*)(v1095) + 16)) goto L1424df800;
                            }
                        }
                        v1096 = (unsigned int)(*(int*)((char*)(v1095) + 16));
                        v1098 = (unsigned int)(v1098 + (unsigned int)1);
                    } while (v1098 < v1096);
                    if (v1097 != (unsigned int)1) goto L1424df861;
                }
                v1131 = (__int64)(v1077);
                v1136 = (__int64)TES_GetSkyCell((__int64)(v1131));
                if (v1136 != (__int64)0) {
                    if ((unsigned char)*(unsigned char*)((char*)(v1136) + 68) == (unsigned char)8) {
                        v1145 = (__int64)((__int64)&lframe + (__int64)16);
                        v1146 = (__int64)(v1136);
                        lambda_0ac9e295_op_call((__int64)(v1145), (__int64)(v1146));
                    }
                }
                L1424df861:;
            }
            v1162 = (__int64)((__int64)&lframe + (__int64)56);
            BSTScatterTableBase_dtor((__int64)(v1162));
        }
    }
    return;
}
}   // namespace f4m_1424df6b0

// @f4 0x1424e01b0
// `anonymous namespace'::SwapNavmesh   bsdynamicnavmesh.cpp:494
namespace f4m_1424e01c0 {
extern "C" void* BSNavmesh_QNavmeshInfo(void* self);
extern "C" void NavMeshObstacleManager_RemoveTasksForNavmesh(void* a, void* b);
extern "C" void* BSNavmesh_QParentCell(void* self);
extern "C" void* PathingCell_GetCell(void* self);
extern "C" void TESObjectCELL_ReplaceNavmesh(void* self, void** a, void** b);
extern "C" void NavMesh_ForceSetFormID(void* self, uint32_t a);
extern "C" void* TESForm_GetFile(void* self, uint32_t a);
extern "C" void TESForm_SetFile(void* self, void* file);
extern "C" void BSNavmeshInfo_SetNavMesh(void* self, void* a);
extern "C" void* DAT_1458d0af8;

struct Cls_1424e01c0 {
    uint8_t unk00[0x28];
    uint8_t unk28[0x08];
};

struct RefCounted_1424e01c0 {
    uint8_t unk00[0x30];
    volatile long refCount;
};

extern "C" void SwapNavmesh_f(Cls_1424e01c0* self, void* arg)
{
    void* r14 = BSNavmesh_QNavmeshInfo(&self->unk28);
    NavMeshObstacleManager_RemoveTasksForNavmesh(DAT_1458d0af8, r14);
    uint32_t ebp = *reinterpret_cast<uint32_t*>(r14);
    void* rax = BSNavmesh_QParentCell(&self->unk28);
    void* rcx = *reinterpret_cast<void**>(rax);
    void* r = PathingCell_GetCell(rcx);
    if (r != nullptr) {
        void* slot1 = arg;
        if (arg != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_1424e01c0*>(arg)->refCount);
        }
        void* slot0 = self;
        if (self != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_1424e01c0*>(self)->refCount);
        }
        TESObjectCELL_ReplaceNavmesh(r, &slot0, &slot1);
        void* p0 = slot0;
        if (p0 != nullptr) {
            if (_InterlockedDecrement(&reinterpret_cast<RefCounted_1424e01c0*>(p0)->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(p0);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(p0, 1);
            }
        }
        void* p1 = slot1;
        if (p1 != nullptr) {
            if (_InterlockedDecrement(&reinterpret_cast<RefCounted_1424e01c0*>(p1)->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(p1);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(p1, 1);
            }
        }
    }
    NavMesh_ForceSetFormID(self, 0);
    NavMesh_ForceSetFormID(arg, ebp);
    void* file = TESForm_GetFile(self, 0xFFFFFFFFU);
    TESForm_SetFile(arg, file);
    void* edx;
    if (arg != nullptr) {
        edx = reinterpret_cast<uint8_t*>(arg) + 0x28;
    } else {
        edx = nullptr;
    }
    BSNavmeshInfo_SetNavMesh(r14, edx);
}
}   // namespace f4m_1424e01c0

// @f4 0x1424e0580
// `anonymous namespace'::BreakWouldInvertNormal   bsdynamicnavmesh.cpp:597
namespace f4m_1424e0590 {
struct Shape;
struct Transform;

// Output of the separation query.
struct SeparationResult
{
    uint64_t feature;
    float distance;  // 0x08
    float pad0c;
};

void BSNavmeshMath_CalculateTriangleNormalAndArea(const Shape* from, const Shape* to, const Transform* transform, SeparationResult* result);

// Returns false when the first shape is separated from both others along the query direction.
bool BreakWouldInvertNormal_f(const Shape* shape, const Shape* first, const Shape* second, const Transform* transform)
{
    bool overlaps = true;
    SeparationResult result;
    BSNavmeshMath_CalculateTriangleNormalAndArea(first, shape, transform, &result);
    if (result.distance > 0.0f)
    {
        BSNavmeshMath_CalculateTriangleNormalAndArea(shape, second, transform, &result);
        if (result.distance > 0.0f)
            overlaps = false;
    }
    return overlaps;
}
}   // namespace f4m_1424e0590

// @f4 0x1424e0810
// `DynamicNavmesh::BuildThread::InjectNewNavmeshes'::`5'::NavmeshInjection::GetMaxHeight   bsdynamicnavmesh.cpp:1223
namespace f4m_1424e0820 {
struct NavmeshInfo
{
    char m_pad0[0xF8];
    float fHeight;
};

struct NavmeshBuild
{
    char m_pad0[0xA8];
    NavmeshInfo** pNavmeshes;
    uint32_t uCapacity;
    char m_pad1[0x4];
    uint32_t uCount;
};

struct Cursor
{
    NavmeshInfo** pCur;
};

float f_5_NavmeshInjection_GetMaxHeight(NavmeshBuild** ppBuild)
{
    NavmeshBuild* pBuild = *ppBuild;
    float fMaxHeight = -FLT_MAX;
    NavmeshInfo** pEnd = 0;
    Cursor cur = { 0 };
    if (pBuild->uCount)
        cur.pCur = pBuild->pNavmeshes;
    if (pBuild->uCount)
        pEnd = pBuild->pNavmeshes + pBuild->uCount;
    for (; cur.pCur != pEnd; ++cur.pCur)
    {
        if ((*cur.pCur)->fHeight > fMaxHeight)
            fMaxHeight = (*cur.pCur)->fHeight;
    }
    return fMaxHeight;
}
}   // namespace f4m_1424e0820

// @f4 0x1424e0d60
// `DynamicNavmesh::BuildThread::ConnectExternalPortals'::`2'::ValidPortalLink::CompareScores   bsdynamicnavmesh.cpp:1666
namespace f4m_1424e0d70 {
// a portal between two navmeshes, collected by DynamicNavmesh::BuildThread::ConnectExternalPortals
struct ValidPortalLink
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    float sortKey;   // +0x30
    uint32_t unk34;
};

// sorts the links by falling key
int f_2_ValidPortalLink_CompareScores(const ValidPortalLink& a, const ValidPortalLink& b)
{
    if (a.sortKey > b.sortKey)
        return -1;
    return b.sortKey > a.sortKey ? 1 : 0;
}
}   // namespace f4m_1424e0d70

// @f4 0x1424e0e50
// `DynamicNavmesh::BuildThread::ConnectExternalPortals'::`2'::ValidPortalLink::CreatePortal   bsdynamicnavmesh.cpp:1712
namespace f4m_1424e0e60 {
struct Request_1424e0e60 {
    void* object;
    uint16_t first;
    uint16_t unused0A[3];
    uint32_t second;
    uint32_t unused14;
    void* third;
    uint16_t fourth;
    uint16_t unused22[3];
    uint32_t fifth;
};

void BSNavmesh_CreatePortal(void* object, uint16_t first, uint32_t second, void* third, uint16_t fourth, uint32_t fifth);

// Unpacks the request record into the arguments of BSNavmesh_CreatePortal.
void f_2_ValidPortalLink_CreatePortal(const Request_1424e0e60* request)
{
    BSNavmesh_CreatePortal(request->object, request->first, request->second, request->third, request->fourth, request->fifth);
}
}   // namespace f4m_1424e0e60

// @f4 0x1424e1220
// <lambda_04502ff36c5cee0902db77aff4fce39f>::operator()   bsdynamicnavmesh.cpp:2268
namespace f4m_1424e1230 {
// Stand-ins for the refcounted object and its holders (Q5 flagged until include/ has them).
struct RefObj_1424e1230 {
    virtual void Slot0(int);

    void* unk08;            // +0x08
    void* unk10;            // +0x10
    void* unk18;            // +0x18
    void* unk20;            // +0x20
    void* unk28;            // +0x28
    long refc;              // +0x30
};

struct Inner_1424e1230 {
    void* f00;              // +0x00
    void* f08;              // +0x08
    void* f10;              // +0x10
    void* f18;              // +0x18
    void* f20;              // +0x20
    void* f28;              // +0x28
    void* f30;              // +0x30
    void* f38;              // +0x38
    void* f40;              // +0x40
};

struct Arg2_1424e1230 {
    Inner_1424e1230* f00;   // +0x00
    void* unk08;            // +0x08
    void* f10;              // +0x10
    void* unk18;            // +0x18
    void* unk20;            // +0x20
    uint32_t f28;           // +0x28
};

extern bool SwapNavmesh_f(RefObj_1424e1230*, void*);
extern void NavMeshInfo_SetNavMesh(void*, void*);
extern void TESForm_SetDisabled(RefObj_1424e1230*, bool);

int lambda_04502ff3_op_call(void* p1, Arg2_1424e1230* a2, bool* out)
{
    *out = true;
    void* f = a2->f00->f40;
    if (f) {
        RefObj_1424e1230* o = (RefObj_1424e1230*)((char*)f - 0x28);
        if (o) {
            _InterlockedIncrement(&o->refc);
            if (a2->f28 == 0) {
                SwapNavmesh_f(o, a2->f10);
                NavMeshInfo_SetNavMesh(a2->f00, a2->f10);
                TESForm_SetDisabled(o, true);
            } else {
                *out = false;
            }
            if (_InterlockedDecrement(&o->refc) == 0) {
                o->Slot0(true);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1424e1230

// @f4 0x1424e12e0
// <lambda_e9cf34b31fc6662d5a28c8250e2b3c7b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1424e12f0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_e9cf34b3_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1424e12f0

// @f4 0x1424e1360
// <lambda_f46ba3a2fffb18361a41711adea9f72a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1424e1370 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_f46ba3a2_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1424e1370

// @f4 0x1424e13e0
// <lambda_9f90dfd4ffb6012330f6c3608fa791d7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1424e13f0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_9f90dfd4_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1424e13f0

// @f4 0x1424e14b0
// <lambda_ea62158f2f1a357f2b76203cadcb091c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1424e14c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_ea62158f_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1424e14c0

// @f4 0x1424e14d0
// <lambda_ea62158f2f1a357f2b76203cadcb091c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1424e14e0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_ea62158f(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_1424e14e0

// @f4 0x1424e1520
// <lambda_1b4b6d8b17e2b6f78095a4a69fff2270>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1424e1530 {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry
{
    void* registryState;
};

struct AssetManager
{
    std::aligned_storage<0x100, 8>::type managerState;
    AssetRegistry registry;
};

extern AssetManager* DAT_1458cd0a0;
void BSResource_EntryDBBase_ForceLoadEntry(AssetRegistry* registry, Asset* asset);

bool lambda_1b4b6d8b_op_call(const void* visitor, Asset* const& entry)
{
    Asset* asset = entry;
    AssetManager* manager = DAT_1458cd0a0;
    const uint32_t kind = asset->referenceState & 0x70000000u;
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        BSResource_EntryDBBase_ForceLoadEntry(&manager->registry, asset);
        (void)asset->referenceState;
    }
    return true;
}
}   // namespace f4m_1424e1530

// @f4 0x1424e1570
// <lambda_1b4b6d8b17e2b6f78095a4a69fff2270>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1424e1580 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_1b4b6d8b(ManagedObject* const& object)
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
}   // namespace f4m_1424e1580

// @f4 0x1424e15f0
// <lambda_c205902215628d8d0c1eabf83b912ed8>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1424e1600 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c2059022_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1424e1600

// @f4 0x1424e1640
// <lambda_c205902215628d8d0c1eabf83b912ed8>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1424e1650 {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry;
struct AssetManager
{
    uint8_t managerState[0x100];
    AssetRegistry* registry;
};

extern AssetManager* DAT_1438ccfd0;
void BSResource_EntryDBBase_ForceLoadEntry_2(AssetRegistry** registry, Asset* asset);

inline void NotifyChangedAsset(Asset* asset, AssetManager* manager)
{
    const uint32_t kind = asset->referenceState & 0x70000000u;
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(&manager->registry, asset);
        (void)asset->referenceState;
    }
}

bool lambda_c2059022(Asset* const& entry)
{
    NotifyChangedAsset(entry, DAT_1438ccfd0);
    return true;
}
}   // namespace f4m_1424e1650

// @f4 0x1424e16c0
// <lambda_905bb86d06b427a1d6743b276de353a4>::operator()   setting.h:704
namespace f4m_1424e16d0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_905bb86d_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1424e16d0

// @f4 0x1424e1720
// <lambda_3b5ab9fdc68708673d19004b3a5f5d70>::operator()   setting.h:728
namespace f4m_1424e1730 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int lambda_3b5ab9fd_op_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_1424e1730

// @f4 0x1424e1760
// AddUnique<BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>   bstarrayalg.h:351
namespace f4m_1424e1770 {
struct Array_1424e1770
{
    char pad00[8];
    void** data;      // 0x08
    char pad10[8];
    uint32_t size;    // 0x18

    int BSTArray_Add(void** item) throw();   // push back
    int AddUnique_f(void** item);
};

int Array_1424e1770::AddUnique_f(void** item)
{
    int found = -1;
    for (uint32_t i = 0; i < size && found == -1; ++i)
    {
        if (data[i] == *item)
            found = i;
    }
    int result = found;
    if (found == -1)
        result = BSTArray_Add(item);
    return result;
}
}   // namespace f4m_1424e1770

// @f4 0x1424e18d0
// ArrayBuildHeap<`DynamicNavmesh::BuildThread::InjectNewNavmeshes'::`5'::NavmeshInjection,int __cdecl(`DynamicNavmesh::BuildThread::InjectNewNavmeshes'::`5'::NavmeshInjection const &,`DynamicNavmesh::Bu   bstarrayalg.inl:118
namespace f4m_1424e18e0 {
// One stored heap element.  src: reasoned name
struct HeapElement {
    void* m_pValue;
};

// A binary heap: the element storage starts at +8.  src: reasoned name
struct HeapStorage {
    uint8_t pad000[8];
    HeapElement* m_pData;       // 0x08
};

// Orders two elements; negative when the first sorts before the second.
// src: reasoned name
typedef int (*HeapCompareFn)(const void* left, const void* right);

// Moves the element at index down the heap until both children sort after it.
// src: reasoned name
void ArrayBuildHeap_f(HeapStorage* self, uint32_t index, uint32_t count, HeapCompareFn compare)
{
    HeapElement value = self->m_pData[index];
    uint32_t child = index * 2 + 1;

    if (child < count) {
        do {
            uint32_t right = child + 1;
            if (right < count && compare(&self->m_pData[child], &self->m_pData[right]) < 0)
                child = right;
            if (compare(&self->m_pData[child], &value) < 0)
                break;
            HeapElement* hole = self->m_pData + index;
            HeapElement* found = self->m_pData + child;
            *hole = *found;
            index = child;
            child = child * 2 + 1;
        } while (child < count);
    }

    self->m_pData[index] = value;
}
}   // namespace f4m_1424e18e0

// @f4 0x1424e1990
// ArrayBuildHeap<`DynamicNavmesh::BuildThread::ConnectExternalPortals'::`2'::ValidPortalLink,int __cdecl(`DynamicNavmesh::BuildThread::ConnectExternalPortals'::`2'::ValidPortalLink const &,`DynamicNavme   bstarrayalg.inl:118
namespace f4m_1424e19a0 {
// src: PC_PDB_2019 0x1424e19a0

class BSNavmesh;

struct BSFastNavmeshTriHandle {
	BSFastNavmeshTriHandle() {}
	BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : pNavMesh(other.pNavMesh), usTriangle(other.usTriangle) {}
	BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other)
	{
		pNavMesh = other.pNavMesh;
		usTriangle = other.usTriangle;
		return *this;
	}

	BSNavmesh* pNavMesh;
	unsigned short usTriangle;
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle {
	BSFastNavmeshEdgeHandle() {}
	BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& other) : BSFastNavmeshTriHandle(other), iEdgeIndex(other.iEdgeIndex) {}
	BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& other)
	{
		BSFastNavmeshTriHandle::operator=(other);
		iEdgeIndex = other.iEdgeIndex;
		return *this;
	}

	int iEdgeIndex;
};

// The array's element type is local to DynamicNavmesh::BuildThread::ConnectExternalPortals in the game.
struct ValidPortalLink {
	BSFastNavmeshEdgeHandle First;
	BSFastNavmeshEdgeHandle Second;
	float fScore;
};

struct ValidPortalLinkArray {
	void* allocator;
	ValidPortalLink* data;
};

void ArrayBuildHeap_2(ValidPortalLinkArray& array, unsigned int auiStart, unsigned int auiEnd, int (&compare)(const ValidPortalLink&, const ValidPortalLink&))
{
	ValidPortalLink value = array.data[auiStart];
	unsigned int hole = auiStart;
	unsigned int child = 2 * auiStart + 1;

	while (child < auiEnd) {
		if (child + 1 < auiEnd && compare(array.data[child], array.data[child + 1]) < 0)
			++child;
		if (compare(array.data[child], value) < 0)
			break;
		array.data[hole] = array.data[child];
		hole = child;
		child = 2 * child + 1;
	}
	array.data[hole] = value;
}
}   // namespace f4m_1424e19a0

// @f4 0x1424e1b10
// BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_04502ff36c5cee0902db77aff4fce39f> >   bstarray.h:614
namespace f4m_1424e1b20 {
struct NavmeshReplacementRecord
{
    void* owner;
    uint64_t field08;
    void* navMesh;
    uint64_t field18;
    uint64_t field20;
    uint32_t state;
    uint32_t field2c;
};

struct NavMeshRef
{
    void** vtable;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    volatile long refCount;
};

struct NavMeshPtr
{
    NavMeshRef* pPtr; // +0x0
};

void SwapNavmesh_f(NavMeshRef*, void*);
void NavMeshInfo_SetNavMesh(void*, void*);
void TESForm_SetDisabled(NavMeshRef*, bool);
void BSTArray_DestructItems(void*, uint32_t, uint32_t);
void BSTArrayBase_MoveItems(void*, void*, int, int, int, int);

struct RemoveFunctor
{
    bool operator()(NavmeshReplacementRecord& rec) const
    {
        bool remove = true;
        void* raw = *(void**)((uint8_t*)rec.owner + 0x40);
        if (raw != 0)
        {
            NavMeshPtr nav = { (NavMeshRef*)((uint8_t*)raw - 0x28) };
            if (nav.pPtr != 0)
            {
                _InterlockedIncrement(&nav.pPtr->refCount);
                if (rec.state == 0)
                {
                    SwapNavmesh_f(nav.pPtr, rec.navMesh);
                    NavMeshInfo_SetNavMesh(rec.owner, rec.navMesh);
                    TESForm_SetDisabled(nav.pPtr, true);
                }
                else
                {
                    remove = false;
                }
                if ((_InterlockedDecrement(&nav.pPtr->refCount)) == 0)
                    ((void (*)(NavMeshRef*, int))nav.pPtr->vtable[0])(nav.pPtr, 1);
            }
        }
        return remove;
    }
};

class NavmeshReplaceArray : public BSTArray<NavmeshReplacementRecord, BSTArrayHeapAllocator>
{
public:
    struct It
    {
        NavmeshReplacementRecord* pCurrent; // +0x0

        It(const NavmeshReplaceArray& a, uint32_t i) { pCurrent = !a.size ? 0 : (NavmeshReplacementRecord*)a.data + i; }
        It(const It& o) : pCurrent(o.pCurrent) {}
        ~It() {}
        It& operator=(const It& r) { if (this != &r) pCurrent = r.pCurrent; return *this; }
        bool operator!=(const It& r) const { return pCurrent != r.pCurrent; }
        NavmeshReplacementRecord& operator*() const { return *pCurrent; }
    };

    void BSTArray_ConditionalRemove_2(const RemoveFunctor& aFunctor, bool abRemoveFast);
};

void NavmeshReplaceArray::BSTArray_ConditionalRemove_2(const RemoveFunctor& aFunctor, bool abRemoveFast)
{
    It curr(*this, 0);

    while (curr != It(*this, size) && true)
    {
        if (aFunctor(*curr))
        {
            if (abRemoveFast)
            {
                uint32_t moveCount = 1;
                uint32_t index = (uint32_t)(curr.pCurrent - (NavmeshReplacementRecord*)data);
                uint32_t tail = size - index - 1;
                if (tail < moveCount)
                    moveCount = tail;

                BSTArray_DestructItems(this, index, 1);
                BSTArrayBase_MoveItems((uint8_t*)this + 0x10, data, (int)index, (int)(size - moveCount), (int)moveCount, 0x30);
                --size;
                curr = It(*this, index);
            }
            else
            {
                uint32_t index = (uint32_t)(curr.pCurrent - (NavmeshReplacementRecord*)data);
                if (size == 1)
                {
                    if (data != 0)
                    {
                        BSTArray_DestructItems(this, 0, 1);
                        size = 0;
                    }
                }
                else
                {
                    BSTArray_DestructItems(this, index, 1);
                    BSTArrayBase_MoveItems((uint8_t*)this + 0x10, data, (int)index, (int)(index + 1), (int)(size - index - 1), 0x30);
                    --size;
                }

                curr = It(*this, index);
            }
        }
        else
        {
            ++curr.pCurrent;
        }
    }
}
}   // namespace f4m_1424e1b20

// @f4 0x1424e1fe0
// BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord,BSTArrayHeapAllocator>::ConstructItems<DynamicNavmesh::BuildThread::NavmeshReplacementRecord const &>   bstarray.inl:1352
namespace f4m_1424e1ff0 {
class NavMesh {
    unsigned char formAndMeshBases[0x30];
    long refCount;
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }
};

template<class T> class NiPointer {
    T* ptr;
public:
    NiPointer(const NiPointer& other) : ptr(other.ptr) {
        if (other.ptr)
            other.ptr->IncRefCount();
    }
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> class BSTArray<NiPointer<NavMesh>, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void BSTArray_ctor(const BSTArray&) throw();
public:
    BSTArray(const BSTArray& other) { BSTArray_ctor(other); }
};

class DynamicNavmesh {
public:
    class BuildThread {
    public:
        struct NavmeshReplacementRecord {
            void* owner;
            NiPointer<NavMesh> original;
            NiPointer<NavMesh> replacement;
            BSTArray<NiPointer<NavMesh>, BSTArrayHeapAllocator> related;
        };
    };
};
typedef DynamicNavmesh::BuildThread::NavmeshReplacementRecord Record;

template<> template<>
// src: PC_PDB_2019 0x1424e1ff0
void BSTArray<Record, BSTArrayHeapAllocator>::ConstructItems<const Record&>(
    unsigned aiStartIndex, unsigned aiCount, const Record& aP0)
{
    Record* next = static_cast<Record*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Record(aP0);
}
}   // namespace f4m_1424e1ff0

// @f4 0x1424e21a0
// BSTArray<`DynamicNavmesh::BuildThread::ConnectExternalPortals'::`2'::ValidPortalLink,BSScrapArrayAllocator>::ConstructItems<`DynamicNavmesh::BuildThread::ConnectExternalPortals'::`2'::ValidPortalLink    bstarray.inl:1352
namespace f4m_1424e21b0 {
class ScrapHeap;
namespace DynamicNavmesh {
class BuildThread {
public:
    struct ValidPortalLink {
        struct Triangle {
            void* navmesh;
            unsigned short triangleIndex;
            Triangle(const Triangle& other)
                : navmesh(other.navmesh), triangleIndex(other.triangleIndex) {}
        };
        struct Edge {
            Triangle triangle;
            unsigned edgeIndex;
        };
        Edge injected, current;
        float distance;
        ValidPortalLink(const ValidPortalLink& link)
            : injected(link.injected), current(link.current), distance(link.distance) {}
    };
};
}
typedef DynamicNavmesh::BuildThread::ValidPortalLink ValidPortalLink;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned, unsigned, P0);
};

template<> template<>
// src: PC_PDB_2019 0x1424e21b0
void BSTArray<ValidPortalLink, BSScrapArrayAllocator>::ConstructItems<const ValidPortalLink&>(
    unsigned aiStartIndex, unsigned aiCount, const ValidPortalLink& aP0)
{
    ValidPortalLink* next = static_cast<ValidPortalLink*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) ValidPortalLink(aP0);
}
}   // namespace f4m_1424e21b0

// @f4 0x1424e2340
// BSTArray<DynamicNavmesh::OperationRecord,BSTArrayHeapAllocator>::CopyTo<DynamicNavmesh::OperationRecord,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_1424e2350 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1424e2350Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown1424e2350Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A point.  src: PC_PDB_2019 (NiPoint3)
struct Unknown1424e2350Point {
    float x;
    float y;
    float z;
};

// A rotation, translation and scale.  src: PC_PDB_2019 (NiTransform)
struct Unknown1424e2350Transform {
    __m128 rotate[3];
    Unknown1424e2350Point translate;
    float scale;
};

// An oriented box.  src: PC_PDB_2019 (BSNavmeshMath::OrientedBoundingBox)
struct Unknown1424e2350OrientedBox {
    Unknown1424e2350Transform Transform;
    Unknown1424e2350Point MinLocalPos;
    Unknown1424e2350Point MaxLocalPos;
};

// An axis-aligned box.  src: PC_PDB_2019 (BSNavmeshMath::AxisAlignedBoundingBox)
struct Unknown1424e2350AlignedBox {
    Unknown1424e2350Point Min;
    Unknown1424e2350Point Max;
};

class Unknown1424e2350Navmesh;

// A BSTArray of obstacle pointers on the heap allocator.
struct Unknown1424e2350ObstacleArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// One queued change of a dynamic navmesh.  src: PC_PDB_2019 (DynamicNavmesh::OperationRecord layout)
struct Unknown1424e2350Record {
    uint32_t uiParentID;
    uint8_t Layer;
    Unknown1424e2350OrientedBox Bounds;
    Unknown1424e2350Navmesh* spNavmeshToInject;
    Unknown1424e2350AlignedBox NavmeshBounds;
    Unknown1424e2350ObstacleArray spObstaclesA;
    Unknown1424e2350ObstacleArray spUndercutObstaclesA;
};

// DynamicNavmesh::OperationRecord::operator=.  src: f4decomp_symbols.json
void DynamicNavmesh_OperationRecord_op_assign(Unknown1424e2350Record* record, const Unknown1424e2350Record& other);

// A position in the array.
class Unknown1424e2350Iterator {
public:
    explicit Unknown1424e2350Iterator(Unknown1424e2350Record* item) : item(item) {}
    Unknown1424e2350Record& operator*() const { return *item; }
    Unknown1424e2350Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown1424e2350Iterator& other) const { return item != other.item; }

    Unknown1424e2350Record* item;
};

class Unknown1424e2350Array;

// BSTArray<DynamicNavmesh::OperationRecord>::SetSize and ConstructItems.  src: f4decomp_symbols.json
bool BSTArray_SetSize(Unknown1424e2350Array* array, uint32_t size);
void BSTArray_ConstructItems(Unknown1424e2350Array* array, uint32_t index, uint32_t count, const Unknown1424e2350Record& item);

// A BSTArray<DynamicNavmesh::OperationRecord> on the heap allocator.
class Unknown1424e2350Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown1424e2350Iterator begin()
    {
        Unknown1424e2350Record* first = nullptr;
        if (size) {
            first = static_cast<Unknown1424e2350Record*>(data);
        }
        return Unknown1424e2350Iterator(first);
    }
    Unknown1424e2350Iterator end()
    {
        Unknown1424e2350Record* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown1424e2350Record*>(data) + size;
        }
        return Unknown1424e2350Iterator(last);
    }

    Unknown1424e2350Record& operator[](uint32_t index) { return static_cast<Unknown1424e2350Record*>(data)[index]; }

    // Copies every record of this array into arDestArray; false when arDestArray cannot grow.
    bool BSTArray_CopyTo_2(Unknown1424e2350Array& arDestArray);
};

bool Unknown1424e2350Array::BSTArray_CopyTo_2(Unknown1424e2350Array& arDestArray)
{
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            Unknown1424e2350Record& dest = arDestArray[index++];
            DynamicNavmesh_OperationRecord_op_assign(&dest, item);
        }
        BSTArray_SetSize(&arDestArray, size);
        return true;
    } else {
        if (arDestArray.capacity < size) {
            Unknown1424e2350Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &arDestArray;
            if (!BSTArrayBase_SetAllocSize(&arDestArray, functor, arDestArray.capacity, size, sizeof(Unknown1424e2350Record))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = arDestArray.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                Unknown1424e2350Record& dest = arDestArray[index++];
                DynamicNavmesh_OperationRecord_op_assign(&dest, item);
            } else {
                Unknown1424e2350Functor functor;
                functor.vtable = DAT_142c4a948;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), arDestArray.capacity, sizeof(Unknown1424e2350Record));
                functor.vtable = DAT_142c496c8;
                if (added != 0xffffffff) {
                    BSTArray_ConstructItems(&arDestArray, added, 1, item);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_1424e2350

// @f4 0x1424e24c0
// BSTArray<NiPointer<BSNavmeshObstacleData>,BSTArrayHeapAllocator>::CopyTo<NiPointer<BSNavmeshObstacleData>,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_1424e24d0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1424e24d0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown1424e24d0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A reference-counted object whose count sits at 0x08.
class Unknown1424e24d0Object {
public:
    virtual ~Unknown1424e24d0Object();
    virtual void DeleteThis();

    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t refCount;
};

// Holds a reference to an Unknown1424e24d0Object.
class Unknown1424e24d0Ptr {
public:
    Unknown1424e24d0Ptr(const Unknown1424e24d0Ptr& other) : object(other.object)
    {
        Unknown1424e24d0Object* held = other.object;
        if (held) {
            held->IncRef();
        }
        object = held;
    }
    Unknown1424e24d0Ptr& operator=(const Unknown1424e24d0Ptr& other)
    {
        Unknown1424e24d0Object* old = object;
        Unknown1424e24d0Object* newObject = other.object;
        if (old != newObject) {
            if (newObject) {
                newObject->IncRef();
            }
            object = newObject;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    Unknown1424e24d0Object* object;
};

// A position in the array.
class Unknown1424e24d0Iterator {
public:
    explicit Unknown1424e24d0Iterator(Unknown1424e24d0Ptr* item) : item(item) {}
    Unknown1424e24d0Ptr& operator*() const { return *item; }
    Unknown1424e24d0Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown1424e24d0Iterator& other) const { return item != other.item; }

    Unknown1424e24d0Ptr* item;
};

class Unknown1424e24d0Array;

void BSTArray_SetSize_2(Unknown1424e24d0Array* array, uint32_t size);

// A BSTArray of references on the heap allocator.
class Unknown1424e24d0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown1424e24d0Iterator begin()
    {
        Unknown1424e24d0Ptr* first = nullptr;
        if (size) {
            first = static_cast<Unknown1424e24d0Ptr*>(data);
        }
        return Unknown1424e24d0Iterator(first);
    }
    Unknown1424e24d0Iterator end()
    {
        Unknown1424e24d0Ptr* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown1424e24d0Ptr*>(data) + size;
        }
        return Unknown1424e24d0Iterator(last);
    }

    Unknown1424e24d0Ptr& operator[](uint32_t index) { return static_cast<Unknown1424e24d0Ptr*>(data)[index]; }

    void Add(const Unknown1424e24d0Ptr& item)
    {
        Unknown1424e24d0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown1424e24d0Ptr));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown1424e24d0Ptr*>(data) + index) Unknown1424e24d0Ptr(item);
        }
    }

    // Copies every reference of this array into other; false when other cannot grow.
    bool BSTArray_CopyTo(Unknown1424e24d0Array& other);
};

bool Unknown1424e24d0Array::BSTArray_CopyTo(Unknown1424e24d0Array& other)
{
    if (other.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            other[index++] = item;
        }
        BSTArray_SetSize_2(&other, size);
        return true;
    } else {
        if (other.capacity < size) {
            Unknown1424e24d0Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &other;
            if (!BSTArrayBase_SetAllocSize(&other, functor, other.capacity, size, sizeof(Unknown1424e24d0Ptr))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = other.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                other[index++] = item;
            } else {
                Unknown1424e24d0Functor functor;
                functor.vtable = DAT_142c4a948;
                functor.allocator = &other;
                uint32_t added = other.AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), other.capacity, sizeof(Unknown1424e24d0Ptr));
                functor.vtable = DAT_142c496c8;
                if (added != 0xffffffff) {
                    new (&other[added]) Unknown1424e24d0Ptr(item);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_1424e24d0

// @f4 0x1424e26a0
// Find<BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>,ArrayEqualFunctor<BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount> >,B   bstarrayalg.h:197
namespace f4m_1424e26b0 {
int32_t Find_f(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_1424e26b0

// @f4 0x1424e26f0
// Find<BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator,BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount> >   bstarrayalg.h:220
namespace f4m_1424e2700 {
// BSTArray<BSTSmartPointer<NavMesh>,BSScrapArrayAllocator> // src: PDB 1.10.155
struct BSTArray_NavMesh_BSScrapArrayAllocator {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTSmartPointer<NavMesh> - single pointer member // src: PDB 1.10.155
struct BSTSmartPointer_NavMesh {
    void* pPtr;
};

// Find<BSTSmartPointer<NavMesh>,BSScrapArrayAllocator,BSTSmartPointer<NavMesh>> // src: PDB 1.10.155
int Find_2(const BSTArray_NavMesh_BSScrapArrayAllocator* arArray, const BSTSmartPointer_NavMesh* arValue) {
    uint32_t iSize = arArray->base.size;
    int result = -1;
    uint32_t v4 = 0;
    __int64 v5 = 0;

    if (iSize != 0) {
        v5 = 0;
        do {
            if (result != -1)
                break;
            if (*(void**)((char*)arArray->allocator.data + v5) == arValue->pPtr)
                result = v4;
            ++v4;
            v5 += 8;
        } while (v4 < iSize);
    }
    return result;
}
}   // namespace f4m_1424e2700

// @f4 0x1424e2740
// GridCellArray::ForEachAttachedCell<<lambda_0ac9e295bf1b961cc252268647ecf4be> >   gridcell.h:118
namespace f4m_1424e2750 {
// GridCellArray_ForEachAttachedCell: walks every cell of a square grid, column by column, and hands each occupant of kind 8 to lambda_0ac9e295_op_call
// with the visitor, as long as it answers 1. When a start occupant is given, the walk begins at it (the occupants
// before it are passed over). Returns the last answer, 1 when the grid is empty. The grid, its occupants and the
// visitor are private stand-ins in own words.

struct Occupant
{
    uint8_t unknown000[0x44];
    uint8_t kind;
};

struct Grid
{
    uint8_t unknown000[0x10];
    uint32_t dimension;
};

class Visitor;

Occupant** GridCellArray_Get(Grid* grid, uint32_t column, uint32_t row);
uint32_t lambda_0ac9e295_op_call(Visitor* visitor, Occupant* occupant);

uint32_t GridCellArray_ForEachAttachedCell(Grid* grid, Visitor* visitor, Occupant* start)
{
    uint32_t result = 1;
    for (uint32_t column = 0; column < grid->dimension && result == 1; ++column)
    {
        for (uint32_t row = 0; row < grid->dimension && result == 1; ++row)
        {
            Occupant* occupant = *GridCellArray_Get(grid, column, row);
            if (occupant && occupant->kind == 8)
            {
                if (start)
                {
                    if (start != occupant)
                        continue;
                    start = 0;
                }
                result = lambda_0ac9e295_op_call(visitor, occupant);
            }
        }
    }
    return result;
}
}   // namespace f4m_1424e2750

// @f4 0x1424e27f0
// TES::ForEachLoadedCell<<lambda_0ac9e295bf1b961cc252268647ecf4be> >   tes.h:522
namespace f4m_1424e2800 {
// addr: 0x140cf5760

namespace BSContainer
{
enum ForEachResult_140cf5760 { kStop = 0, kContinue = 1 };
}

struct LoadedCellLambda_140cf5760
{
    char data[8];
};

class TESObjectCELL_140cf5760
{
public:
    char pad00[0x44];
    uint8_t cCellState;
    bool IsAttached() const { return cCellState == 8; }
};

class GridCellArray_140cf5760;
BSContainer::ForEachResult_140cf5760 GridCellArray_ForEachAttachedCell(GridCellArray_140cf5760* apGrid, const LoadedCellLambda_140cf5760& arFunc);   // GridCellArray::ForEachAttachedCell
BSContainer::ForEachResult_140cf5760 lambda_0ac9e295_op_call(const LoadedCellLambda_140cf5760& arFunc, TESObjectCELL_140cf5760* apCell);   // lambda operator()

class TES_140cf5760
{
public:
    BSContainer::ForEachResult_140cf5760 TES_ForEachLoadedCell(const LoadedCellLambda_140cf5760& arFunc, TESObjectCELL_140cf5760* apStartCell) const;

    char pad00[0x18];
    GridCellArray_140cf5760* pGridCellA;
    char pad20[0x58 - 0x20];
    TESObjectCELL_140cf5760* pInteriorCell;
};

extern TES_140cf5760* tes_f;
TESObjectCELL_140cf5760* TES_GetSkyCell(const TES_140cf5760* apTES);   // TES::GetSkyCell

// src: public PC_PDB_2019 0x140cf5760 TES::ForEachLoadedCell
BSContainer::ForEachResult_140cf5760 TES_140cf5760::TES_ForEachLoadedCell(const LoadedCellLambda_140cf5760& arFunc, TESObjectCELL_140cf5760* apStartCell) const
{
    BSContainer::ForEachResult_140cf5760 result;
    TESObjectCELL_140cf5760* cell = tes_f->pInteriorCell;
    if (cell)
        result = lambda_0ac9e295_op_call(arFunc, cell);
    else
    {
        result = GridCellArray_ForEachAttachedCell(pGridCellA, arFunc);
        if (result == BSContainer::kContinue)
        {
            cell = TES_GetSkyCell(this);
            if (cell && cell->IsAttached())
                result = lambda_0ac9e295_op_call(arFunc, cell);
        }
    }
    return result;
}
}   // namespace f4m_1424e2800

// @f4 0x1424e28f0
// HeapSort<`DynamicNavmesh::BuildThread::InjectNewNavmeshes'::`5'::NavmeshInjection,int __cdecl(`DynamicNavmesh::BuildThread::InjectNewNavmeshes'::`5'::NavmeshInjection const &,`DynamicNavmesh::BuildThr   bstarrayalg.inl:148
namespace f4m_1424e2900 {
struct SortItem;
struct SortContext;

// Array of item pointers sorted in place.
struct SortArray
{
    void* allocator;
    SortItem** items;  // 0x08
    uint32_t capacity; // 0x10
    uint32_t pad14;
    uint32_t count;    // 0x18

    void HeapSort_f(SortContext* context);
};

void ArrayBuildHeap_f(SortArray* array, int index, uint32_t count, SortContext* context);

// Heap sort: builds the heap, then repeatedly moves the top item to the end and restores the heap.
void SortArray::HeapSort_f(SortContext* context)
{
    if (count <= 1)
        return;

    for (int i = (int)(count >> 1) - 1; i >= 0; --i)
        ArrayBuildHeap_f(this, i, count, context);

    for (int last = (int)count - 1; last > 0; --last)
    {
        SortItem*& first = items[0];
        SortItem*& end = items[last];
        SortItem* top = first;
        first = end;
        end = top;
        ArrayBuildHeap_f(this, 0, last, context);
    }
}
}   // namespace f4m_1424e2900

// @f4 0x1424e29a0
// HeapSort<`DynamicNavmesh::BuildThread::ConnectExternalPortals'::`2'::ValidPortalLink,int __cdecl(`DynamicNavmesh::BuildThread::ConnectExternalPortals'::`2'::ValidPortalLink const &,`DynamicNavmesh::Bu   bstarrayalg.inl:148
namespace f4m_1424e29b0 {
// src: PC_PDB_2019 0x1424e29b0

struct ValidPortalLink
{
	uint8_t data[0x38];
};

struct ValidPortalLinkArray
{
	void* allocatorHeader;   // 0x00
	ValidPortalLink* data;   // 0x08
	uint32_t capacity;       // 0x10
	uint32_t pad14;          // 0x14
	uint32_t size;           // 0x18
};

typedef int (*ValidPortalLinkCompare)(const ValidPortalLink&, const ValidPortalLink&);

void BSTArrayInternal_SwapElements(void* first, void* second, void* scratch, uint32_t elementSize);
void ArrayBuildHeap_2(ValidPortalLinkArray& array, uint32_t root, uint32_t count, ValidPortalLinkCompare& compare);

void HeapSort_2(ValidPortalLinkArray& array, ValidPortalLinkCompare& compare)
{
	uint32_t count = array.size;
	if (count > 1)
	{
		for (int32_t root = (int32_t)(count / 2) - 1; root >= 0; --root)
			ArrayBuildHeap_2(array, root, array.size, compare);

		for (int32_t last = (int32_t)array.size - 1; last > 0; --last)
		{
			ValidPortalLink scratch;
			BSTArrayInternal_SwapElements(array.data, &array.data[(uint32_t)last], &scratch, sizeof(ValidPortalLink));
			ArrayBuildHeap_2(array, 0, last, compare);
		}
	}
}
}   // namespace f4m_1424e29b0

// @f4 0x1424e2a30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableScrapAllocator<BSTScatterTableEn   bstscattertable.h:962
namespace f4m_1424e2a40 {
// Element: 0x10 stride, clear-flag dword at +0x08.
struct Elem119 {
    char pad1[8];           // Q4 debt (0x00-0x07)
    uint64_t f08;           // +0x08
};

typedef void (*Cb119)(Elem119*, void*);

extern void ScrapHeap_Deallocate(void*, void*);

// Stand-in (Q5 flagged until include/ has the class).
class Cls1424e2a40 {
public:
    char pad1[4];           // Q4 debt (0x00-0x03)
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08 mirror
    uint32_t f0c;           // +0x0c mirror
    char pad2[8];           // Q4 debt (0x10-0x17)
    void* f18;              // +0x18 allocator
    void* f20;              // +0x20 data

    uint32_t BSTScatterTableBase_KillTable(Cb119 cb, uint8_t flag);
};

uint32_t Cls1424e2a40::BSTScatterTableBase_KillTable(Cb119 cb, uint8_t flag)
{
    Elem119* e = (Elem119*)f20;
    if (e) {
        uint32_t i = f04;
        while (i != 0) {
            --i;
            if (e->f08 != 0) {
                cb(e, (char*)e + 2);
                e->f08 = 0;
            }
            ++e;
        }
        if (flag) {
            ScrapHeap_Deallocate(f18, f20);
            f04 = 0;
            f20 = 0;
        }
    } else {
        f04 = 0;
    }
    uint32_t r = f04;
    f08 = r;
    f0c = r;
    return r;
}
}   // namespace f4m_1424e2a40

// @f4 0x1424e2ad0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableScrapAllocator<BSTScatterTable   bstscattertable.h:438
namespace f4m_1424e2ae0 {
struct ScatterEntry_1424e2ae0 {
    uint16_t key;
    uint16_t value;
    ScatterEntry_1424e2ae0* next;

    void Set(const uint16_t& newKey, const uint16_t& newValue, ScatterEntry_1424e2ae0* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_1424e2ae0;
extern ScatterEntry_1424e2ae0* BSTScatterTableKernel_GetNewEntry(ScatterTable_1424e2ae0* table, ScatterEntry_1424e2ae0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint16_t key, uint32_t seed);

struct ScatterTable_1424e2ae0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1424e2ae0* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_1424e2ae0* entries, uint32_t hash, const uint16_t* key, const uint16_t* value);
};

bool ScatterTable_1424e2ae0::InsertEntry(ScatterEntry_1424e2ae0* entries, uint32_t hash, const uint16_t* key, const uint16_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1424e2ae0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1424e2ae0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1424e2ae0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1424e2ae0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1424e2ae0), entry, sizeof(ScatterEntry_1424e2ae0));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1424e2ae0

// @f4 0x1424e2c60
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableScrapAllocator<BSTScatterTableEn   bstscattertable.h:1058
namespace f4m_1424e2c70 {
extern "C" void BSCRC32_GenerateCRC(void* out, uint32_t value, uint32_t zero);
extern "C" bool BSTScatterTableKernel_SetAt(void* self, void* a, uint32_t b, void* c, void* d, void* e);
extern "C" void BSTScatterTableBase_Rehash(void* self);

extern "C" void BSTScatterTableBase_SetAtImpl(void* self, void* a, void* b, void* c)
{
    uint32_t local;
    BSCRC32_GenerateCRC(&local, *reinterpret_cast<uint16_t*>(a), 0);
    uint32_t r14d = local;
    while (!BSTScatterTableKernel_SetAt(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20), r14d, a, b, c)) {
        BSTScatterTableBase_Rehash(self);
    }
}
}   // namespace f4m_1424e2c70

// @f4 0x1424e2cf0
// BSScrapArray<`DynamicNavmesh::BuildThread::InjectNewNavmeshes'::`5'::NavmeshInjection>::BSScrapArray<`DynamicNavmesh::BuildThread::InjectNewNavmeshes'::`5'::NavmeshInjection>   bsscraparray.inl:23
namespace f4m_1424e2d00 {
struct InitializedOwner1424e2d00 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner1424e2d00* BSScrapArray_ctor(InitializedOwner1424e2d00* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_1424e2d00

// @f4 0x1424e2d20
// BSScrapArray<DynamicNavmesh::NavmeshPartition>::BSScrapArray<DynamicNavmesh::NavmeshPartition>   bsscraparray.inl:23
namespace f4m_1424e2d30 {
struct InitializedOwner1424e2d30 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner1424e2d30* BSScrapArray_ctor_2(InitializedOwner1424e2d30* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_1424e2d30

// @f4 0x1424e2d50
// BSScrapArray<`DynamicNavmesh::BuildThread::ConnectExternalPortals'::`2'::ValidPortalLink>::BSScrapArray<`DynamicNavmesh::BuildThread::ConnectExternalPortals'::`2'::ValidPortalLink>   bsscraparray.inl:23
namespace f4m_1424e2d60 {
struct InitializedOwner1424e2d60 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner1424e2d60* BSScrapArray_ctor_3(InitializedOwner1424e2d60* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_1424e2d60

// @f4 0x1424e2d80
// BSTArray<NavMeshInfo *,BSTArrayHeapAllocator>::BSTArray<NavMeshInfo *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1424e2d90 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1424e2d90

// @f4 0x1424e2da0
// BSTArray<DynamicNavmesh::BuildThread::InjectedNavmeshRecord,BSTArrayHeapAllocator>::BSTArray<DynamicNavmesh::BuildThread::InjectedNavmeshRecord,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1424e2db0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_3: construct the array allocator and base, then return it.
void* BSTArray_ctor_3(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1424e2db0

// @f4 0x1424e2dc0
// BSTArray<`DynamicNavmesh::BuildThread::InjectNewNavmeshes'::`5'::NavmeshInjection,BSScrapArrayAllocator>::BSTArray<`DynamicNavmesh::BuildThread::InjectNewNavmeshes'::`5'::NavmeshInjection,BSScrapArray   bstarray.inl:43
namespace f4m_1424e2dd0 {
struct InitializedOwner1424e2dd0 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner1424e2dd0* BSTArray_ctor_4(InitializedOwner1424e2dd0* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_1424e2dd0

// @f4 0x1424e2df0
// BSTArray<DynamicNavmesh::NavmeshPartition,BSScrapArrayAllocator>::BSTArray<DynamicNavmesh::NavmeshPartition,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1424e2e00 {
struct InitializedOwner1424e2e00 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner1424e2e00* BSTArray_ctor_5(InitializedOwner1424e2e00* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_1424e2e00

// @f4 0x1424e2e20
// BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord,BSTArrayHeapAllocator>::BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1424e2e30 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_6: construct the array allocator and base, then return it.
void* BSTArray_ctor_6(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1424e2e30

// @f4 0x1424e2e40
// BSTArray<DynamicNavmesh::OperationRecord,BSTArrayHeapAllocator>::BSTArray<DynamicNavmesh::OperationRecord,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1424e2e50 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_7: construct the array allocator and base, then return it.
void* BSTArray_ctor_7(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1424e2e50

// @f4 0x1424e2e60
// BSTArray<DynamicNavmesh::PrecutActivationRecord,BSTArrayHeapAllocator>::BSTArray<DynamicNavmesh::PrecutActivationRecord,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1424e2e70 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_8: construct the array allocator and base, then return it.
void* BSTArray_ctor_8(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1424e2e70

// @f4 0x1424e2e80
// BSTArray<`DynamicNavmesh::BuildThread::ConnectExternalPortals'::`2'::ValidPortalLink,BSScrapArrayAllocator>::BSTArray<`DynamicNavmesh::BuildThread::ConnectExternalPortals'::`2'::ValidPortalLink,BSScra   bstarray.inl:43
namespace f4m_1424e2e90 {
struct InitializedOwner1424e2e90 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner1424e2e90* BSTArray_ctor_9(InitializedOwner1424e2e90* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_1424e2e90

// @f4 0x1424e2eb0
// BSTArray<NiPointer<BSNavmeshObstacleData>,BSTArrayHeapAllocator>::BSTArray<NiPointer<BSNavmeshObstacleData>,BSTArrayHeapAllocator>   bstarray.inl:102
namespace f4m_1424e2ec0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1424e2ec0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve.
// src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown1424e2ec0Functor& functor, uint32_t count, uint32_t itemSize);

// The obstacle data of a dynamic navmesh; a reference-counted object.  src: PC_PDB_2019 (class name), RTTI (NiRefObject)
class BSNavmeshObstacleData {
public:
    virtual ~BSNavmeshObstacleData();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }

    uint32_t uiRefCount;
};

// A NiPointer<BSNavmeshObstacleData>.  src: PC_PDB_2019 (class name)
class Unknown1424e2ec0Ptr {
public:
    Unknown1424e2ec0Ptr(const Unknown1424e2ec0Ptr& other) : pObject(other.pObject)
    {
        BSNavmeshObstacleData* held = other.pObject;
        if (held) {
            held->IncRefCount();
        }
        pObject = held;
    }

    BSNavmeshObstacleData* pObject;
};

// A BSTArray<NiPointer<BSNavmeshObstacleData> > on the heap allocator.  src: PC_PDB_2019 0x1424e2ec0
class Unknown1424e2ec0 {
public:
    const Unknown1424e2ec0Ptr* begin() const
    {
        const Unknown1424e2ec0Ptr* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<const Unknown1424e2ec0Ptr*>(allocator.data);
        }
        return first;
    }
    const Unknown1424e2ec0Ptr* end() const
    {
        const Unknown1424e2ec0Ptr* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const Unknown1424e2ec0Ptr*>(allocator.data) + base.size;
        }
        return last;
    }

    void Add(const Unknown1424e2ec0Ptr& item)
    {
        Unknown1424e2ec0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1424e2ec0Ptr));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown1424e2ec0Ptr*>(allocator.data) + index) Unknown1424e2ec0Ptr(item);
        }
    }

    // Builds the array as a copy of aCopy.  src: PC_PDB_2019 0x1424e2ec0 (copy constructor)
    Unknown1424e2ec0* BSTArray_ctor(const Unknown1424e2ec0& aCopy);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Unknown1424e2ec0* Unknown1424e2ec0::BSTArray_ctor(const Unknown1424e2ec0& aCopy)
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    Unknown1424e2ec0Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = &allocator;
    BSTArrayBase_InitialReserve(&base, functor, aCopy.base.size, sizeof(Unknown1424e2ec0Ptr));
    const Unknown1424e2ec0Ptr* item = aCopy.begin();
    const Unknown1424e2ec0Ptr* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace f4m_1424e2ec0

// @f4 0x1424e30e0
// BSTDefaultScrapScatterTable<unsigned short,unsigned short>::BSTDefaultScrapScatterTable<unsigned short,unsigned short>   bstscraphashmap.h:61
namespace f4m_1424e30f0 {
extern const char DAT_1438a3fb0[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor(Entry* entry)
{
    entry->field_10 = DAT_1438a3fb0;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_1424e30f0

// @f4 0x1424e3140
// BSTHashMapBase<BSTHashMapTraits<unsigned short,unsigned short,BSTDefaultScrapScatterTable<unsigned short,unsigned short> > >::BSTHashMapBase<BSTHashMapTraits<unsigned short,unsigned short,BSTDefaultSc   bsthashmap.h:151
namespace f4m_1424e3150 {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438a3fb0;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor(InitObject* self)
{
    self->vtable = &DAT_1438a3fb0;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1424e3150

// @f4 0x1424e31a0
// BSTObjectArena<BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc   bstobjectarena.h:145
namespace f4m_1424e31b0 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1424e31b0

// @f4 0x1424e31e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableScrapAllocator<BSTScatterTableEn   bstscattertable.h:1004
namespace f4m_1424e31f0 {
extern const char DAT_1438a3fb0[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor(Entry* entry)
{
    entry->field_10 = DAT_1438a3fb0;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_1424e31f0

// @f4 0x1424e3260
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short,unsigned short,BS   bstscraphashmap.h:32
namespace f4m_1424e3270 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_1424e3270

// @f4 0x1424e32a0
// BSTScrapHashMap<unsigned short,unsigned short>::BSTScrapHashMap<unsigned short,unsigned short>   bstscraphashmap.h:81
namespace f4m_1424e32b0 {
// The two handles the object takes from the database.
struct DatabaseHandles_1424e32b0
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1424e32b0
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1424e32b0 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438a3fb0;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject_1424e32b0* BSTScrapHashMap_ctor(InitObject_1424e32b0* self)
{
    self->vtable = &DAT_1438a3fb0;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1424e32b0 handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1424e32b0

// @f4 0x1424e3380
// DynamicNavmesh::BuildTask::BuildTask
namespace f4m_1424e3390 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;

    ArrayStorage();
};

struct ArrayCount
{
    uint32_t count;

    ArrayCount();
};

struct Array
{
    ArrayStorage storage;
    ArrayCount length;
};

struct Collection
{
    uint32_t state;
    Array pending;
    Array active;
    Array completed;

    Collection() : state(0) {}
    Collection* DynamicNavmesh_BuildTask_ctor();
};

ArrayStorage* BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
ArrayCount* BSTArrayBase_ctor(ArrayCount* count);

inline ArrayStorage::ArrayStorage()
{
    BSTArrayHeapAllocator_ctor(this);
}

inline ArrayCount::ArrayCount()
{
    BSTArrayBase_ctor(this);
}

Collection* Collection::DynamicNavmesh_BuildTask_ctor()
{
    this->Collection::Collection();
    return this;
}
}   // namespace f4m_1424e3390

// @f4 0x1424e3470
// DynamicNavmesh::BuildThread::NavmeshReplacementRecord::NavmeshReplacementRecord
namespace f4m_1424e3480 {
extern "C" void BSTArray_ctor(void* dst, void* src);

struct Cls_1424e3480 {
    void* ptr00;
    void* ptr08;
    void* ptr10;
    uint8_t unk18[0x18];
};

struct RefCounted_1424e3480 {
    uint8_t unk00[0x30];
    volatile long refCount;
};

extern "C" Cls_1424e3480* BuildThread_NavmeshReplacementRecord_ctor(Cls_1424e3480* self, Cls_1424e3480* src)
{
    self->ptr00 = src->ptr00;
    self->ptr08 = src->ptr08;
    void* p08 = src->ptr08;
    if (p08 != nullptr) {
        _InterlockedIncrement(&static_cast<RefCounted_1424e3480*>(p08)->refCount);
    }
    self->ptr10 = src->ptr10;
    void* p10 = src->ptr10;
    if (p10 != nullptr) {
        _InterlockedIncrement(&static_cast<RefCounted_1424e3480*>(p10)->refCount);
    }
    BSTArray_ctor(reinterpret_cast<uint8_t*>(self) + 0x18, reinterpret_cast<uint8_t*>(src) + 0x18);
    return self;
}
}   // namespace f4m_1424e3480

// @f4 0x1424e34c0
// DynamicNavmesh::BuildThread::NavmeshReplacementRecord::NavmeshReplacementRecord
namespace f4m_1424e34d0 {
class NavMesh;
class BSNavmeshObstacleData;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy> class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(nullptr) {}
    ~BSTSmartPointer();

private:
    T* pointer;
};

template <class T> class NiPointer;

// The shared array declarations do not yet expose these constructors.
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);

template <class T, class Allocator> class BSTArray {
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&arrayBase);
    }
    ~BSTArray();

private:
    Allocator allocator;
    BSTArrayBase arrayBase;
};

class DynamicNavmesh {
    class BuildThread {
        struct NavmeshReplacementRecord {
            NavmeshReplacementRecord();

            uint64_t navmeshKey;
            BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> previousNavmesh;
            BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> replacementNavmesh;
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> obstacles;
        };
    };
};

// src: PC_PDB_2019 0x1424e34d0
DynamicNavmesh::BuildThread::NavmeshReplacementRecord::NavmeshReplacementRecord() {}
}   // namespace f4m_1424e34d0

// @f4 0x1424e3500
// DynamicNavmesh::OperationRecord::OperationRecord
namespace f4m_1424e3510 {
__declspec(align(16)) struct NiMatrix3 {
    float entry[3][4];

    void CopyFrom(const NiMatrix3& other)
    {
        _mm_store_ps(entry[0], _mm_load_ps(other.entry[0]));
        _mm_store_ps(entry[1], _mm_load_ps(other.entry[1]));
        _mm_store_ps(entry[2], _mm_load_ps(other.entry[2]));
    }
};

__declspec(align(16)) struct NiTransform {
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;

    void CopyFrom(const NiTransform& other)
    {
        rotate.CopyFrom(other.rotate);
        scale = 1.0f;
        _mm_store_ps(&translate.x, _mm_load_ps(&other.translate.x));
    }
};

// Object counted by an intrusive reference count at +0x30.
struct CountedObject;

// BSTArray of counted pointers; BSTArray_ctor is its copy constructor.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    PointerArray* BSTArray_ctor(const PointerArray& other);
};

struct Entry {
    uint32_t unk00;
    uint8_t unk04;
    NiTransform transform;
    NiPoint3 unk50;
    NiPoint3 unk5C;
    uint64_t unk68;
    CountedObject* unk70;
    NiPoint3 unk78;
    NiPoint3 unk84;
    PointerArray unk90;
    PointerArray unkA8;

    Entry* DynamicNavmesh_OperationRecord_ctor(const Entry& other);
};

// Copies every member of other into this entry, taking a reference on the counted object.
Entry* Entry::DynamicNavmesh_OperationRecord_ctor(const Entry& other)
{
    unk00 = other.unk00;
    unk04 = other.unk04;
    transform.CopyFrom(other.transform);
    unk50 = other.unk50;
    unk5C = other.unk5C;
    unk70 = other.unk70;
    if (other.unk70)
        _InterlockedIncrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(other.unk70) + 0x30));
    unk78 = other.unk78;
    unk84 = other.unk84;
    unk90.BSTArray_ctor(other.unk90);
    unkA8.BSTArray_ctor(other.unkA8);
    return this;
}
}   // namespace f4m_1424e3510

// @f4 0x1424e35e0
// DynamicNavmesh::OperationRecord::OperationRecord
namespace f4m_1424e35f0 {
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

namespace DynamicNavmesh {
// One change made to a navmesh at run time.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class OperationRecord {
public:
    OperationRecord();

    uint8_t unknown00[0x4c];
    float scale;
    uint8_t unknown50[0x20];
    void* navmesh;
    uint8_t unknown78[0x18];
    BSTArray triangles;
    BSTArray vertices;
};

// src: modding community (Buffout 4 PDB)
OperationRecord::OperationRecord() : scale(1.0f), navmesh(0)
{
}
}
}   // namespace f4m_1424e35f0

// @f4 0x1424e3650
// BSScrapArray<`DynamicNavmesh::BuildThread::InjectNewNavmeshes'::`5'::NavmeshInjection>::~BSScrapArray<`DynamicNavmesh::BuildThread::InjectNewNavmeshes'::`5'::NavmeshInjection>
namespace f4m_1424e3660 {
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

    void BSScrapArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1424e3660

// @f4 0x1424e3680
// BSScrapArray<DynamicNavmesh::NavmeshPartition>::~BSScrapArray<DynamicNavmesh::NavmeshPartition>
namespace f4m_1424e3690 {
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

    void BSScrapArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1424e3690

// @f4 0x1424e36b0
// BSScrapArray<`DynamicNavmesh::BuildThread::ConnectExternalPortals'::`2'::ValidPortalLink>::~BSScrapArray<`DynamicNavmesh::BuildThread::ConnectExternalPortals'::`2'::ValidPortalLink>
namespace f4m_1424e36c0 {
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

    void BSScrapArray_dtor_3();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor_3()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1424e36c0

// @f4 0x1424e36e0
// BSTArray<NavMeshInfo *,BSTArrayHeapAllocator>::~BSTArray<NavMeshInfo *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1424e36f0 {
struct NavMeshInfo;  // NavMeshInfo
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NavMeshInfo*, BSTArrayHeapAllocator>
struct NavMeshInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NavMeshInfoPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1424e36f0

// @f4 0x1424e3720
// BSTArray<DynamicNavmesh::BuildThread::InjectedNavmeshRecord,BSTArrayHeapAllocator>::~BSTArray<DynamicNavmesh::BuildThread::InjectedNavmeshRecord,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1424e3730 {
struct RefA {
    void** vtable;
    volatile long refCount;
};

struct RefB {
    void** vtable;
    uint8_t body[0x28];
    volatile long refCount;
};

struct Entry {
    RefA* first;
    RefB* second;
    uint8_t tail[0x10];
};

class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArrayBase_dtor(void* p);
void BSTArrayHeapAllocator_dtor(void* p);

typedef void (*DtorFnA)(RefA*, int);
typedef void (*DtorFnB)(RefB*, int);

static inline void ReleaseA(RefA* obj)
{
    if (obj) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            ((DtorFnA)obj->vtable[0])(obj, 1);
        }
    }
}

static inline void ReleaseB(RefB* obj)
{
    if (obj) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            ((DtorFnB)obj->vtable[0])(obj, 1);
        }
    }
}

void BSTArray_dtor_2(EntryArray* arr)
{
    if (arr->data) {
        if (arr->size) {
            uint8_t* base = (uint8_t*)arr->data + 8;
            Entry* e = (Entry*)base;
            uint64_t count = arr->size;
            do {
                ReleaseB(*(RefB**)((uint8_t*)e + 0x10));
                ReleaseA(*(RefA**)e);
                e = (Entry*)((uint8_t*)e + 0x20);
                --count;
            } while (count != 0);
        }
        arr->Deallocate();
        arr->size = 0;
    }
    BSTArrayBase_dtor((uint8_t*)arr + 0x10);
    BSTArrayHeapAllocator_dtor(arr);
}
}   // namespace f4m_1424e3730

// @f4 0x1424e37b0
// BSTArray<`DynamicNavmesh::BuildThread::InjectNewNavmeshes'::`5'::NavmeshInjection,BSScrapArrayAllocator>::~BSTArray<`DynamicNavmesh::BuildThread::InjectNewNavmeshes'::`5'::NavmeshInjection,BSScrapArra   bstarray.inl:155
namespace f4m_1424e37c0 {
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

    void BSTArray_dtor_3();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_3()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1424e37c0

// @f4 0x1424e37e0
// BSTArray<DynamicNavmesh::NavmeshPartition,BSScrapArrayAllocator>::~BSTArray<DynamicNavmesh::NavmeshPartition,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1424e37f0 {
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

    void BSTArray_dtor_4();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_4()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1424e37f0

// @f4 0x1424e3810
// BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord,BSTArrayHeapAllocator>::~BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1424e3820 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArray_DestructItems(Array* apThis, uint32_t auiStart, uint32_t auiCount);
void BSTArrayBase_dtor(BSTArrayBase* apThis);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apThis);

void BSTArray_dtor_5(Array* apThis)
{
	if (apThis->kAlloc.data)
	{
		BSTArray_DestructItems(apThis, 0, apThis->kBase.size);
		apThis->kAlloc.Deallocate();
		apThis->kBase.size = 0;
	}
	BSTArrayBase_dtor(&apThis->kBase);
	BSTArrayHeapAllocator_dtor(&apThis->kAlloc);
}
}   // namespace f4m_1424e3820

// @f4 0x1424e3850
// BSTArray<DynamicNavmesh::OperationRecord,BSTArrayHeapAllocator>::~BSTArray<DynamicNavmesh::OperationRecord,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1424e3860 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArray_DestructItems_2(Array* apThis, uint32_t auiStart, uint32_t auiCount);
void BSTArrayBase_dtor(BSTArrayBase* apThis);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apThis);

void BSTArray_dtor_6(Array* apThis)
{
	if (apThis->kAlloc.data)
	{
		BSTArray_DestructItems_2(apThis, 0, apThis->kBase.size);
		apThis->kAlloc.Deallocate();
		apThis->kBase.size = 0;
	}
	BSTArrayBase_dtor(&apThis->kBase);
	BSTArrayHeapAllocator_dtor(&apThis->kAlloc);
}
}   // namespace f4m_1424e3860

// @f4 0x1424e3890
// BSTArray<DynamicNavmesh::PrecutActivationRecord,BSTArrayHeapAllocator>::~BSTArray<DynamicNavmesh::PrecutActivationRecord,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1424e38a0 {
struct DynamicNavmesh_PrecutActivationRecord;  // DynamicNavmesh::PrecutActivationRecord
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<DynamicNavmesh::PrecutActivationRecord, BSTArrayHeapAllocator>
struct DynamicNavmesh_PrecutActivationRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_7();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void DynamicNavmesh_PrecutActivationRecordArray::BSTArray_dtor_7()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1424e38a0

// @f4 0x1424e38d0
// BSTArray<`DynamicNavmesh::BuildThread::ConnectExternalPortals'::`2'::ValidPortalLink,BSScrapArrayAllocator>::~BSTArray<`DynamicNavmesh::BuildThread::ConnectExternalPortals'::`2'::ValidPortalLink,BSScr   bstarray.inl:155
namespace f4m_1424e38e0 {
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

    void BSTArray_dtor_8();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_8()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1424e38e0

// @f4 0x1424e3a10
// BSTObjectArena<BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAllo   bstobjectarena.h:149
namespace f4m_1424e3a20 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);
struct RefObj_1424e3a20 {
    virtual void ReleaseThis(uint32_t flags) = 0;
    uint8_t pad08[0x28];
    long refCount;
};
struct SmartPtr_1424e3a20 {
    RefObj_1424e3a20* ptr;
    ~SmartPtr_1424e3a20() {
        RefObj_1424e3a20* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) p->ReleaseThis(1);
    }
};
struct Page_1424e3a20 { SmartPtr_1424e3a20 items[32]; Page_1424e3a20* next; };
// Releases remaining smart pointers and resets queue pages.
// src: reasoned name
struct ChunkQueue_1424e3a20 {
    uint64_t unk00; Page_1424e3a20* head; Page_1424e3a20** tailNext; Page_1424e3a20* tail;
    Page_1424e3a20* freeList; SmartPtr_1424e3a20* headPtr; SmartPtr_1424e3a20* curItem; uint32_t count;
    void PopFront() {
        Page_1424e3a20* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        BSTObjectArenaScrapAlloc_Deallocate(this, head); head = next;
    }
    ~ChunkQueue_1424e3a20();
};
ChunkQueue_1424e3a20::~ChunkQueue_1424e3a20() {
    while (count != 0) { curItem->~SmartPtr_1424e3a20(); ++curItem; if (curItem >= &head->items[32]) PopFront(); --count; }
    while (head != NULL) { PopFront(); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page_1424e3a20* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_1424e3a20

// @f4 0x1424e3b40
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableScrapAllocator<BSTScatterTableEn   bstscattertable.h:1024
namespace f4m_1424e3b50 {
struct ScatterEntry
{
    uint16_t key;
    uint16_t value;
    uint32_t unk04;
    ScatterEntry* next;
};

void BSTScatterTableKernel_NoOpFunctor(uint16_t* key, uint16_t* value);

struct ScrapHeap
{
    void ScrapHeap_Deallocate(void* memory);
};

struct ScatterTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    ScatterEntry* sentinel;
    ScrapHeap* heap;
    ScatterEntry* entries;

    void BSTScatterTableBase_dtor();
};

void ScatterTable::BSTScatterTableBase_dtor()
{
    ScatterEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor(&entry->key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        heap->ScrapHeap_Deallocate(entries);
        capacity = 0;
        free = 0;
        entries = 0;
    }
    else
    {
        capacity = 0;
        free = 0;
    }
    lastFree = 0;
}
}   // namespace f4m_1424e3b50

// @f4 0x1424e3c40
// BSTSmartPointer<DynamicNavmesh::BuildTask,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<DynamicNavmesh::BuildTask,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_1424e3c50 {
struct MemoryManager;
struct PathingData
{
    long references;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void DynamicNavmesh_BuildTask_dtor(PathingData* data);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* buffer, bool aligned);

struct PathingDataReference
{
    PathingData* data;

    void BSTSmartPointer_dtor();
};

void PathingDataReference::BSTSmartPointer_dtor()
{
    PathingData* held = data;
    if (held && !_InterlockedDecrement(&held->references))
    {
        DynamicNavmesh_BuildTask_dtor(held);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, held, false);
    }
}
}   // namespace f4m_1424e3c50

// @f4 0x1424e3ca0
// DynamicNavmesh::BuildTask::~BuildTask
namespace f4m_1424e3cb0 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray of plain elements.
struct PlainArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

// BSTArray whose elements have destructors.
struct ItemArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_DestructItems_2(uint32_t start, uint32_t count);

    void Destroy()
    {
        if (allocator.data)
        {
            BSTArray_DestructItems_2(0, base.size);
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

struct ArrayOwner
{
    const void* const* vtable;
    ItemArray items;
    PlainArray second;
    PlainArray third;

    void DynamicNavmesh_BuildTask_dtor();
};

// Tears the three arrays down in reverse order.
void ArrayOwner::DynamicNavmesh_BuildTask_dtor()
{
    third.Destroy();
    second.Destroy();
    items.Destroy();
}
}   // namespace f4m_1424e3cb0

// @f4 0x1424e3d50
// DynamicNavmesh::BuildThread::~BuildThread
namespace f4m_1424e3d60 {
struct Object;
struct Type1_a8;

struct Member68_Object
{
	char data[0x18];
};

struct Object
{
	char pad00[0x50];
	BSTArrayHeapAllocator k50;
	unsigned int u60;
	char pad64[0x4];
	Member68_Object k68;
	BSTArrayHeapAllocator k80;
	unsigned int u90;
	char pad94[0x4];
	unsigned __int64 u98;
	unsigned __int64 ua0;
	Type1_a8* pa8;
};

struct Type1_a8
{
	volatile long u0;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void DynamicNavmesh_BuildTask_dtor(Type1_a8*);
void MemoryManager_UpdateInitState(void*, void*);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void BSTArray_dtor_2(void*);
void BSTArray_DestructItems(void*, unsigned int, unsigned int);
void BSThread_dtor(Object*);

void DynamicNavmesh_BuildThread_dtor(Object* apThis)
{
	Type1_a8* v0 = apThis->pa8;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u0))
	{
	DynamicNavmesh_BuildTask_dtor(v0);
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(v0, false);
	}
	}
	CloseHandle((void*)apThis->ua0);
	CloseHandle((void*)apThis->u98);
	if (apThis->k80.data)
	{
	apThis->k80.Deallocate();
	apThis->u90 = 0;
	}
	BSTArrayBase_dtor(&apThis->u90);
	BSTArrayHeapAllocator_dtor(&apThis->k80);
	BSTArray_dtor_2(&apThis->k68);
	if (apThis->k50.data)
	{
	BSTArray_DestructItems(&apThis->k50, 0, apThis->u60);
	apThis->k50.Deallocate();
	apThis->u60 = 0;
	}
	BSTArrayBase_dtor(&apThis->u60);
	BSTArrayHeapAllocator_dtor(&apThis->k50);
	BSThread_dtor(apThis);
}
}   // namespace f4m_1424e3d60

// @f4 0x1424e3e50
// DynamicNavmesh::BuildThread::InjectedNavmeshRecord::~InjectedNavmeshRecord
namespace f4m_1424e3e60 {
struct Cls_1424e3e60_18 {
    void* vtable;
    uint8_t unk08[0x28];
    volatile long refCount;
};

struct Cls_1424e3e60_08 {
    void* vtable;
    volatile long refCount;
};

struct Cls_1424e3e60 {
    uint8_t unk00[0x8];
    Cls_1424e3e60_08* ptr08;
    uint8_t unk10[0x8];
    Cls_1424e3e60_18* ptr18;
};

extern "C" void BuildThread_InjectedNavmeshRecord_dtor(Cls_1424e3e60* self)
{
    Cls_1424e3e60_18* p18 = self->ptr18;
    if (p18 != nullptr) {
        if (_InterlockedDecrement(&p18->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p18);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(p18, 1);
        }
    }
    Cls_1424e3e60_08* p08 = self->ptr08;
    if (p08 != nullptr) {
        if (_InterlockedDecrement(&p08->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p08);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(p08, 1);
        }
    }
}
}   // namespace f4m_1424e3e60

// @f4 0x1424e3ea0
// DynamicNavmesh::BuildThread::NavmeshReplacementRecord::~NavmeshReplacementRecord
namespace f4m_1424e3eb0 {
extern "C" void BSTArray_dtor_9(void* self);

struct RefCounted_1424e3eb0 {
    virtual void FUN_0000(int flags);
    uint8_t unk08[0x28];
    volatile long refCount;
};

struct Cls_1424e3eb0 {
    uint8_t unk00[0x8];
    RefCounted_1424e3eb0* ptr08;
    RefCounted_1424e3eb0* ptr10;
    uint8_t unk18[0x8];
};

extern "C" void BuildThread_NavmeshReplacementRecord_dtor(Cls_1424e3eb0* self)
{
    BSTArray_dtor_9(reinterpret_cast<uint8_t*>(self) + 0x18);
    RefCounted_1424e3eb0* p10 = self->ptr10;
    if (p10 != nullptr) {
        if (_InterlockedDecrement(&p10->refCount) == 0) {
            p10->FUN_0000(1);
        }
    }
    RefCounted_1424e3eb0* p08 = self->ptr08;
    if (p08 != nullptr) {
        if (_InterlockedDecrement(&p08->refCount) == 0) {
            p08->FUN_0000(1);
        }
    }
}
}   // namespace f4m_1424e3eb0

// @f4 0x1424e3f00
// DynamicNavmesh::OperationRecord::~OperationRecord
namespace f4m_1424e3f10 {
extern "C" void BSTArray_dtor_9(void* self);

struct RefCounted_1424e3f10 {
    virtual void Release(uint32_t flags);
    uint32_t unk08[10];
    volatile long refCount;
};

struct Object_1424e3f10 {
    uint64_t unk00[14];
    RefCounted_1424e3f10* unk70;
    uint64_t unk78[3];
    uint64_t unk90[3];
    uint64_t unkA8[3];
};

extern "C" void DynamicNavmesh_OperationRecord_dtor(Object_1424e3f10* self)
{
    BSTArray_dtor_9(&self->unkA8);
    BSTArray_dtor_9(&self->unk90);
    RefCounted_1424e3f10* obj = self->unk70;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            obj->Release(1);
        }
    }
}
}   // namespace f4m_1424e3f10

// @f4 0x1424e3f70
// BSTSmartPointer<DynamicNavmesh::BuildTask,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1424e3f80 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void DynamicNavmesh_BuildTask_dtor(Counted* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* BSTSmartPointer_op_assign(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            DynamicNavmesh_BuildTask_dtor(previous);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace f4m_1424e3f80

// @f4 0x1424e3ff0
// BSTSmartPointer<DynamicNavmesh::BuildTask,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1424e4000 {
// A reference-counted engine object; the shared count is its first word.
// src: reasoned name
struct RefCountedObject
{
    volatile long refCount;  // 0x00
};

// A strong pointer that owns one reference to a RefCountedObject.  src: reasoned name
struct RefPtr
{
    RefCountedObject* ptr;  // 0x00

    RefPtr& operator=(RefCountedObject* object);
};

extern "C" unsigned char DAT_1438cc980[];
extern "C" int32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* heap, int32_t* state);
extern "C" void MemoryManager_Deallocate(void* heap, void* block, int32_t mode);
extern "C" void DynamicNavmesh_BuildTask_dtor(RefCountedObject* object);

// Takes a reference to the new object, drops the old one and frees the old object
// through the engine heap when its last reference goes away.
// src: reasoned name
RefPtr& RefPtr::operator=(RefCountedObject* object)
{
    RefCountedObject* old = this->ptr;
    if (object != old)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
        this->ptr = object;
        if (old)
        {
            if (_InterlockedDecrement(&old->refCount) == 0)
            {
                DynamicNavmesh_BuildTask_dtor(old);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(DAT_1438cc980, old, 0);
            }
        }
    }
    return *this;
}
}   // namespace f4m_1424e4000

// @f4 0x1424e40a0
// BSNavmeshMath::OrientedBoundingBox::operator=
namespace f4m_1424e40b0 {
struct NiPoint4 {
    float x, y, z, w;
    void Set(float fX, float fY, float fZ, float fW) { x = fX; y = fY; z = fZ; w = fW; }
    NiPoint4& operator=(const NiPoint4& pt) { Set(pt.x, pt.y, pt.z, pt.w); return *this; }
};

struct NiMatrix3 {
    NiPoint4 m_pEntry[3];
};

struct NiTransform {
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

namespace BSNavmeshMath {
class OrientedBoundingBox {
public:
    OrientedBoundingBox& operator=(const OrientedBoundingBox& __that);
    NiTransform Transform;
    NiPoint3 MinLocalPos;
    NiPoint3 MaxLocalPos;
    float pad;
};

// src: PC_PDB_2019 0x1424e40b0
OrientedBoundingBox& OrientedBoundingBox::operator=(const OrientedBoundingBox& __that)
{
    Transform = __that.Transform;
    MinLocalPos = __that.MinLocalPos;
    MaxLocalPos = __that.MaxLocalPos;
    return *this;
}
}
}   // namespace f4m_1424e40b0

// @f4 0x1424e4150
// BSTSmartPointer<DynamicNavmesh::BuildTask,BSTSmartPointerIntrusiveRefCount>::operator!   bstsmartpointer.h:258
namespace f4m_1424e4160 {
struct Object_1424e4160
{
    bool BSTSmartPointer_op_not() const;

    void* value; // 0x00
};

// Compares the field with zero.
bool Object_1424e4160::BSTSmartPointer_op_not() const
{
    return value == NULL;
}
}   // namespace f4m_1424e4160

// @f4 0x1424e4160
// BSTObjectArena<BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::Iterator::operator==   bstobjectarena.h:485
namespace f4m_1424e4170 {
class NiObject {
public:
    bool BSTObjectArena_Iterator_op_equals(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTObjectArena_Iterator_op_equals(const NiObject* other)
{
    return vtable == other->vtable;
}
}   // namespace f4m_1424e4170

// @f4 0x1424e4170
// BSTArrayConstIterator<NavMeshInfo *>::operator!=   bstarray.inl:1595
namespace f4m_1424e4180 {
class NiObject {
public:
    bool BSTArrayConstIterator_op_differs(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_op_differs(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1424e4180

// @f4 0x1424e4180
// BSTArrayConstIterator<DynamicNavmesh::BuildThread::InjectedNavmeshRecord>::operator!=   bstarray.inl:1595
namespace f4m_1424e4190 {
class NiObject {
public:
    bool BSTArrayConstIterator_op_differs_2(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_op_differs_2(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1424e4190

// @f4 0x1424e4190
// BSTArrayConstIterator<`DynamicNavmesh::BuildThread::InjectNewNavmeshes'::`5'::NavmeshInjection>::operator!=   bstarray.inl:1595
namespace f4m_1424e41a0 {
class NiObject {
public:
    bool BSTArrayConstIterator_op_differs_3(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_op_differs_3(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1424e41a0

// @f4 0x1424e41a0
// BSTArrayConstIterator<DynamicNavmesh::NavmeshPartition>::operator!=   bstarray.inl:1595
namespace f4m_1424e41b0 {
class NiObject {
public:
    bool BSTArrayConstIterator_op_differs_4(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_op_differs_4(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1424e41b0

// @f4 0x1424e41b0
// BSTArrayConstIterator<DynamicNavmesh::BuildThread::NavmeshReplacementRecord>::operator!=   bstarray.inl:1595
namespace f4m_1424e41c0 {
class NiObject {
public:
    bool BSTArrayConstIterator_op_differs_5(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_op_differs_5(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1424e41c0

// @f4 0x1424e41c0
// BSTArrayConstIterator<DynamicNavmesh::OperationRecord>::operator!=   bstarray.inl:1595
namespace f4m_1424e41d0 {
class NiObject {
public:
    bool BSTArrayConstIterator_op_differs_6(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_op_differs_6(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1424e41d0

// @f4 0x1424e41d0
// BSTArrayConstIterator<DynamicNavmesh::PrecutActivationRecord>::operator!=   bstarray.inl:1595
namespace f4m_1424e41e0 {
class NiObject {
public:
    bool BSTArrayConstIterator_op_differs_7(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_op_differs_7(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1424e41e0

// @f4 0x1424e41e0
// BSTObjectArena<BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::Iterator::operator!=   bstobjectarena.h:488
namespace f4m_1424e41f0 {
class NiObject {
public:
    bool BSTObjectArena_Iterator_op_differs(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTObjectArena_Iterator_op_differs(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1424e41f0

// @f4 0x1424e41f0
// BSTArray<`DynamicNavmesh::BuildThread::InjectNewNavmeshes'::`5'::NavmeshInjection,BSScrapArrayAllocator>::operator[]   bstarray.inl:462
namespace f4m_1424e4200 {
struct Object_1424e4200
{
    uint64_t* BSTArray_op_at(uint32_t index) const;

    uint8_t unk00[0x8];
    uint64_t* items; // 0x08
};

// The address of the item at the index.
uint64_t* Object_1424e4200::BSTArray_op_at(uint32_t index) const
{
    return &items[index];
}
}   // namespace f4m_1424e4200

// @f4 0x1424e4200
// BSTArray<DynamicNavmesh::NavmeshPartition,BSScrapArrayAllocator>::operator[]   bstarray.inl:462
namespace f4m_1424e4210 {
// src: REASONED returns the address of the indexed entry in the referenced array.
const uint32_t* GetDwordArrayEntryAt8Stride24(const uint32_t* const* fields, uint32_t index) {
    return fields[1] + static_cast<size_t>(index) * 9;
}
}   // namespace f4m_1424e4210

// @f4 0x1424e4210
// BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord,BSTArrayHeapAllocator>::operator[]   bstarray.inl:462
namespace f4m_1424e4220 {
// src: reasoned - returns *self + idx*48
void* BSTArray_op_at_2(void* self, int idx)
{
    return (char*)*(void**)self + (unsigned long long)(unsigned int)idx * 48ULL;
}
}   // namespace f4m_1424e4220

// @f4 0x1424e4220
// BSTArray<DynamicNavmesh::OperationRecord,BSTArrayHeapAllocator>::operator[]   bstarray.inl:462
namespace f4m_1424e4230 {
// src: reasoned - returns *self + idx*192
void* BSTArray_op_at_3(void* self, int idx)
{
    return (char*)*(void**)self + (unsigned long long)(unsigned int)idx * 192ULL;
}
}   // namespace f4m_1424e4230

// @f4 0x1424e4230
// BSTArray<DynamicNavmesh::PrecutActivationRecord,BSTArrayHeapAllocator>::operator[]   bstarray.inl:462
namespace f4m_1424e4240 {
struct Entry128 {
    char bytes[0x80];
};

// Returns the address of entry `index` in the array of 0x80-byte entries the object points to.
Entry128* BSTArray_op_at_4(Entry128** entries, unsigned int index)
{
    return *entries + index;
}
}   // namespace f4m_1424e4240

// @f4 0x1424e4240
// BSTArray<`DynamicNavmesh::BuildThread::ConnectExternalPortals'::`2'::ValidPortalLink,BSScrapArrayAllocator>::operator[]   bstarray.inl:462
namespace f4m_1424e4250 {
// src: REASONED returns the address of the indexed entry using the observed byte stride.
const uint8_t* GetArrayEntryAt8Stride38(const uint8_t* const* fields, uint32_t index) {
    return fields[1] + static_cast<size_t>(index) * 0x38;
}
}   // namespace f4m_1424e4250

// @f4 0x1424e4250
// BSTArray<BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::operator[]   bstarray.inl:462
namespace f4m_1424e4260 {
struct Object_1424e4260
{
    uint64_t* BSTArray_op_at_5(uint32_t index) const;

    uint8_t unk00[0x8];
    uint64_t* items; // 0x08
};

// The address of the item at the index.
uint64_t* Object_1424e4260::BSTArray_op_at_5(uint32_t index) const
{
    return &items[index];
}
}   // namespace f4m_1424e4260

// @f4 0x1424e4260
// BSTArray<BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::operator[]   bstarray.inl:471
namespace f4m_1424e4270 {
struct Object_1424e4270
{
    uint64_t* BSTArray_op_at_6(uint32_t index) const;

    uint8_t unk00[0x8];
    uint64_t* items; // 0x08
};

// The address of the item at the index.
uint64_t* Object_1424e4270::BSTArray_op_at_6(uint32_t index) const
{
    return &items[index];
}
}   // namespace f4m_1424e4270

// @f4 0x1424e4270
// BSTSmartPointer<DynamicNavmesh::BuildTask,BSTSmartPointerIntrusiveRefCount>::operator void (__cdecl*)(void)   bstsmartpointer.h:264
namespace f4m_1424e4280 {
void BSTSmartPointerPrivate_IfHelperDummy();

typedef void (*TestFunction)();

// The "safe bool" conversion of a handle: BSTSmartPointerPrivate_IfHelperDummy when the handle's pointer is set, otherwise null.
TestFunction BSTSmartPointer_op_convert(void** handle)
{
    if (*handle == 0) {
        return 0;
    }
    return &BSTSmartPointerPrivate_IfHelperDummy;
}
}   // namespace f4m_1424e4280

// @f4 0x1424e4290
// BSTSmartPointer<DynamicNavmesh::BuildTask,BSTSmartPointerIntrusiveRefCount>::operator->   bstsmartpointer.h:255
namespace f4m_1424e42a0 {
__int64 BSTSmartPointer_op_arrow(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1424e42a0

// @f4 0x1424e42a0
// BSTArrayConstIterator<DynamicNavmesh::OperationRecord>::operator*   bstarray.inl:1602
namespace f4m_1424e42b0 {
__int64 BSTArrayConstIterator_op_times(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1424e42b0

// @f4 0x1424e42b0
// BSTArrayConstIterator<NiPointer<BSNavmeshObstacleData> >::operator*   bstarray.inl:1602
namespace f4m_1424e42c0 {
__int64 BSTArrayConstIterator_op_times_2(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1424e42c0

// @f4 0x1424e42c0
// BSTArrayIterator<NavMeshInfo *>::operator*   bstarray.inl:1707
namespace f4m_1424e42d0 {
struct Object_1424e42d0
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t BSTArrayIterator_op_times(const Object_1424e42d0* object)
{
    return object->value;
}
}   // namespace f4m_1424e42d0

// @f4 0x1424e42d0
// BSTArrayIterator<BSFastNavmeshEdgeHandle>::operator*   bstarray.inl:1707
namespace f4m_1424e42e0 {
__int64 BSTArrayIterator_op_times_2(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1424e42e0

// @f4 0x1424e42e0
// BSTArrayIterator<DynamicNavmesh::BuildThread::InjectedNavmeshRecord>::operator*   bstarray.inl:1707
namespace f4m_1424e42f0 {
__int64 BSTArrayIterator_op_times_3(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1424e42f0

// @f4 0x1424e42f0
// BSTArrayIterator<`DynamicNavmesh::BuildThread::InjectNewNavmeshes'::`5'::NavmeshInjection>::operator*   bstarray.inl:1707
namespace f4m_1424e4300 {
__int64 BSTArrayIterator_op_times_4(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1424e4300

// @f4 0x1424e4300
// BSTArrayIterator<DynamicNavmesh::NavmeshPartition>::operator*   bstarray.inl:1707
namespace f4m_1424e4310 {
struct Object_1424e4310
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t BSTArrayIterator_op_times_5(const Object_1424e4310* object)
{
    return object->value;
}
}   // namespace f4m_1424e4310

// @f4 0x1424e4310
// BSTArrayIterator<DynamicNavmesh::BuildThread::NavmeshReplacementRecord>::operator*   bstarray.inl:1707
namespace f4m_1424e4320 {
__int64 BSTArrayIterator_op_times_6(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1424e4320

// @f4 0x1424e4320
// BSTArrayIterator<DynamicNavmesh::OperationRecord>::operator*   bstarray.inl:1707
namespace f4m_1424e4330 {
__int64 BSTArrayIterator_op_times_7(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1424e4330

// @f4 0x1424e4330
// BSTArrayIterator<DynamicNavmesh::PrecutActivationRecord>::operator*   bstarray.inl:1707
namespace f4m_1424e4340 {
__int64 BSTArrayIterator_op_times_8(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1424e4340

// @f4 0x1424e4340
// BSTObjectArena<BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::Iterator::operator*   bstobjectarena.h:517
namespace f4m_1424e4350 {
struct Object_1424e4350
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t BSTObjectArena_Iterator_op_times(const Object_1424e4350* object)
{
    return object->value;
}
}   // namespace f4m_1424e4350

// @f4 0x1424e4350
// BSTArrayConstIterator<DynamicNavmesh::OperationRecord>::operator++   bstarray.inl:1627
namespace f4m_1424e4360 {
struct Object_1424e4360
{
    Object_1424e4360& BSTArrayConstIterator_op_increment();

    uint64_t value; // 0x00
};

// Advances the value by 0xc0 and returns the object.
Object_1424e4360& Object_1424e4360::BSTArrayConstIterator_op_increment()
{
    value += 0xc0;
    return *this;
}
}   // namespace f4m_1424e4360

// @f4 0x1424e4360
// BSTArrayConstIterator<NiPointer<BSNavmeshObstacleData> >::operator++   bstarray.inl:1627
namespace f4m_1424e4370 {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayConstIterator_op_increment_2(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_1424e4370

// @f4 0x1424e4370
// BSTArrayIterator<NavMeshInfo *>::operator++   bstarray.inl:1729
namespace f4m_1424e4380 {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_op_increment(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_1424e4380

// @f4 0x1424e4380
// BSTArrayIterator<BSFastNavmeshEdgeHandle>::operator++   bstarray.inl:1729
namespace f4m_1424e4390 {
struct Obj {
    unsigned __int64 m_value;
};
Obj* BSTArrayIterator_op_increment_2(Obj* self) { self->m_value += 0x18; return self; }
}   // namespace f4m_1424e4390

// @f4 0x1424e4390
// BSTArrayIterator<DynamicNavmesh::BuildThread::InjectedNavmeshRecord>::operator++   bstarray.inl:1729
namespace f4m_1424e43a0 {
struct Obj {
    unsigned __int64 m_value;
};
Obj* BSTArrayIterator_op_increment_3(Obj* self) { self->m_value += 0x20; return self; }
}   // namespace f4m_1424e43a0

// @f4 0x1424e43a0
// BSTArrayIterator<`DynamicNavmesh::BuildThread::InjectNewNavmeshes'::`5'::NavmeshInjection>::operator++   bstarray.inl:1729
namespace f4m_1424e43b0 {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_op_increment_4(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_1424e43b0

// @f4 0x1424e43b0
// BSTArrayIterator<DynamicNavmesh::NavmeshPartition>::operator++   bstarray.inl:1729
namespace f4m_1424e43c0 {
struct Obj {
    unsigned __int64 m_value;
};
Obj* BSTArrayIterator_op_increment_5(Obj* self) { self->m_value += 0x24; return self; }
}   // namespace f4m_1424e43c0

// @f4 0x1424e43c0
// BSTArrayIterator<DynamicNavmesh::BuildThread::NavmeshReplacementRecord>::operator++   bstarray.inl:1729
namespace f4m_1424e43d0 {
struct Obj {
    unsigned __int64 m_value;
};
Obj* BSTArrayIterator_op_increment_6(Obj* self) { self->m_value += 0x30; return self; }
}   // namespace f4m_1424e43d0

// @f4 0x1424e43d0
// BSTArrayIterator<DynamicNavmesh::OperationRecord>::operator++   bstarray.inl:1729
namespace f4m_1424e43e0 {
struct Object_1424e43e0
{
    Object_1424e43e0& BSTArrayIterator_op_increment_7();

    uint64_t value; // 0x00
};

// Advances the value by 0xc0 and returns the object.
Object_1424e43e0& Object_1424e43e0::BSTArrayIterator_op_increment_7()
{
    value += 0xc0;
    return *this;
}
}   // namespace f4m_1424e43e0

// @f4 0x1424e43e0
// BSTArrayIterator<DynamicNavmesh::PrecutActivationRecord>::operator++   bstarray.inl:1729
namespace f4m_1424e43f0 {
// BSTArrayIterator_op_increment_8: adds 0x80 to the qword it points to, returns the pointer.
__int64 *BSTArrayIterator_op_increment_8(__int64 *x)
{
    *x += 0x80;
    return x;
}
}   // namespace f4m_1424e43f0

// @f4 0x1424e43f0
// BSTObjectArena<BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::Iterator::operator++   bstobjectarena.h:491
namespace f4m_1424e4400 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy8ToBoundary100_1424e4400(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x8;
    const uintptr_t end = chunk + 0x100;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace f4m_1424e4400

// @f4 0x1424e4420
// DynamicNavmesh::BuildTask::`scalar deleting destructor'
namespace f4m_1424e4430 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void DynamicNavmesh_BuildTask_dtor(void*, int);

void* DynamicNavmesh_BuildTask_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    DynamicNavmesh_BuildTask_dtor(apArg1, apArg2);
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
}   // namespace f4m_1424e4430

// @f4 0x1424e4480
// DynamicNavmesh::BuildThread::`scalar deleting destructor'
namespace f4m_1424e4490 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void DynamicNavmesh_BuildThread_dtor(void*, int);

void* DynamicNavmesh_BuildThread_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    DynamicNavmesh_BuildThread_dtor(apArg1, apArg2);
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
}   // namespace f4m_1424e4490

// @f4 0x1424e44e0
// DynamicNavmesh::BuildThread::InjectedNavmeshRecord::`scalar deleting destructor'
namespace f4m_1424e44f0 {
struct RenderResource
{
    virtual ~RenderResource();
    long references;
};

struct RenderBuffer
{
    virtual ~RenderBuffer();
    uint64_t bufferState[5];
    long references;
};

struct RenderBinding
{
    const void* dispatch;
    RenderResource* resource;
    uint64_t bindingState;
    RenderBuffer* buffer;
};

template <class Resource>
inline void ReleaseResource(Resource* resource)
{
    if (resource && !_InterlockedDecrement(&resource->references))
        delete resource;
}

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

RenderBinding* BuildThread_InjectedNavmeshRecord_scalar_deleting_destructor(RenderBinding* binding, uint32_t deletionFlags)
{
    ReleaseResource(binding->buffer);
    ReleaseResource(binding->resource);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, binding, false);
    }
    return binding;
}
}   // namespace f4m_1424e44f0

// @f4 0x1424e4570
// DynamicNavmesh::BuildThread::NavmeshReplacementRecord::`scalar deleting destructor'
namespace f4m_1424e4580 {
extern int DAT_1438cce00;struct Allocator{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};extern Allocator DAT_1438cc980;
struct Ref{virtual void DeleteThis(unsigned);void* field08;void* field10;void* field18;void* field20;void* field28;long count;};struct Part{void BSTArray_dtor_9();};struct Object{void* field0;Ref* first;Ref* second;Part part;Object* BuildThread_NavmeshReplacementRecord_scalar_deleting_destructor(unsigned);};Object* Object::BuildThread_NavmeshReplacementRecord_scalar_deleting_destructor(unsigned flags){part.BSTArray_dtor_9();Ref* p=second;if(p&&!_InterlockedDecrement(&p->count))p->DeleteThis(1);p=first;if(p&&!_InterlockedDecrement(&p->count))p->DeleteThis(1);if(flags&1){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);DAT_1438cc980.MemoryManager_Deallocate(this,false);}return this;}
}   // namespace f4m_1424e4580

// @f4 0x1424e4610
// DynamicNavmesh::OperationRecord::`scalar deleting destructor'
namespace f4m_1424e4620 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x70];
    Object2* m70; // +0x70
    uint8_t pad78[0x18];
    unsigned char m90; // +0x90
    uint8_t pad91[0x17];
    unsigned char ma8; // +0xa8
};

struct Object2
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* BSTArray_dtor_9(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* DynamicNavmesh_OperationRecord_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    BSTArray_dtor_9(&apArg1->ma8);
    BSTArray_dtor_9(&apArg1->m90);
    if (apArg1->m70 != 0)
    {
        Object2* value3 = apArg1->m70;
        if (_InterlockedDecrement((long*)&apArg1->m70->m30) == 0)
        {
            value3->vf0(1);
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
}   // namespace f4m_1424e4620

// @f4 0x1424e46b0
// BSTArray<NavMeshInfo *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1424e46c0 {
struct NavMeshInfo;  // NavMeshInfo

// BSTArray<NavMeshInfo*, BSTArrayHeapAllocator>
struct NavMeshInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(NavMeshInfo* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t NavMeshInfoPtrArray::Add(NavMeshInfo* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(NavMeshInfo*));
    if (index != (uint32_t)-1) {
        new (&static_cast<NavMeshInfo**>(data)[index]) NavMeshInfo*(item);
    }
    return index;
}
}   // namespace f4m_1424e46c0

// @f4 0x1424e4710
// BSTArray<DynamicNavmesh::BuildThread::InjectedNavmeshRecord,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1424e4720 {
struct Object;
struct Arg1;
struct Elem2_0;
struct Type3_8;
struct Type4_18;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	Type3_8* p8;
	unsigned __int64 u10;
	Type4_18* p18;
};

struct Elem2_0
{
	unsigned int u0;
	char pad04[0x4];
	Type3_8* p8;
	unsigned __int64 u10;
	Type4_18* p18;
};

struct Type3_8
{
	char pad00[0x8];
	volatile long u8;
};

struct Type4_18
{
	char pad00[0x30];
	volatile long u30;
};



unsigned int BSTArray_Add_2(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x20);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->u0 = apArg1->u0;
	v2->p8 = apArg1->p8;
	Type3_8* v3 = (Type3_8*)apArg1->p8;
	if (v3)
	{
	_InterlockedIncrement(&v3->u8);
	}
	v2->u10 = apArg1->u10;
	v2->p18 = apArg1->p18;
	Type4_18* v4 = (Type4_18*)apArg1->p18;
	if (v4)
	{
	_InterlockedIncrement(&v4->u30);
	}
	}
	}
	return v1;
}
}   // namespace f4m_1424e4720

// @f4 0x1424e47b0
// BSTArray<`DynamicNavmesh::BuildThread::InjectNewNavmeshes'::`5'::NavmeshInjection,BSScrapArrayAllocator>::Add   bstarray.inl:616
namespace f4m_1424e47c0 {
// The allocator a scratch array takes its blocks from: block, count and capacity, then two more words.
// src: RTTI (the symbol map names the vtable of BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator
{
public:
    void* data;         // 0x00
    uint32_t count;     // 0x08
    uint32_t unk0C;     // 0x0C
    uint32_t capacity;  // 0x10
    uint32_t unk14;     // 0x14
};

// An array of 8-byte items grown on demand; the element count lives in its base.
class ItemArray_1424e47c0 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;  // 0x18
};

// Adds one uninitialised element and returns its index.
uint32_t BSTArray_Add_3(ItemArray_1424e47c0* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->base.AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_1424e47c0

// @f4 0x1424e47f0
// BSTArray<DynamicNavmesh::NavmeshPartition,BSScrapArrayAllocator>::Add   bstarray.inl:616
namespace f4m_1424e4800 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_Add_4();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_Add_4()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 36);
}
}   // namespace f4m_1424e4800

// @f4 0x1424e4830
// BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1424e4840 {
extern const unsigned char DAT_142c496c8[];  // BSTArrayBase::IAllocatorFunctor vftable
extern const unsigned char DAT_142c4a948[];  // BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> vftable

// BSTArray<NiPointer<BSNavmeshObstacleData>,BSTArrayHeapAllocator>::BSTArray(copy)  // src: PDB 1.10.155
extern void BSTArray_ctor(void* aDst, const void* aSrc);

// NavMesh  // src: PDB 1.10.155
struct NavMesh
{
    char pad[0x30];
    volatile long refCount;  // 0x30
};

// The dynamic list of obstacles carried by a replacement record.  // src: PDB 1.10.155
struct ObstacleArray
{
    char data[0x18];
};

// DynamicNavmesh::BuildThread::NavmeshReplacementRecord  // src: PDB 1.10.155
struct NavmeshReplacementRecord
{
    void* pInfo;                 // 0x00
    NavMesh* spNewNavmesh;       // 0x08
    NavMesh* spOriginalNavmesh;  // 0x10
    ObstacleArray spObstaclesA;  // 0x18
};

// BSTArray<NavmeshReplacementRecord,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct ReplacementArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct AllocatorFunctorStorage
{
    const unsigned char* vftable;
    ReplacementArray* allocator;
};

// BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord,BSTArrayHeapAllocator>::Add  // src: PDB 1.10.155
uint32_t BSTArray_Add_5(ReplacementArray* array, const NavmeshReplacementRecord* aValue)
{
    AllocatorFunctorStorage arFunctor;
    arFunctor.vftable = DAT_142c4a948;
    arFunctor.allocator = array;
    uint32_t index = array->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&arFunctor),
        array->allocator.capacity, sizeof(NavmeshReplacementRecord));
    arFunctor.vftable = DAT_142c496c8;

    if (index != 0xFFFFFFFFu)
    {
        NavmeshReplacementRecord* element =
            reinterpret_cast<NavmeshReplacementRecord*>(array->allocator.data) + index;
        if (element != nullptr)
        {
            element->pInfo = aValue->pInfo;
            element->spNewNavmesh = aValue->spNewNavmesh;
            if (aValue->spNewNavmesh != nullptr)
                _InterlockedIncrement(&aValue->spNewNavmesh->refCount);
            element->spOriginalNavmesh = aValue->spOriginalNavmesh;
            if (aValue->spOriginalNavmesh != nullptr)
                _InterlockedIncrement(&aValue->spOriginalNavmesh->refCount);
            BSTArray_ctor(&element->spObstaclesA, &aValue->spObstaclesA);
        }
    }
    return index;
}
}   // namespace f4m_1424e4840

// @f4 0x1424e48e0
// BSTArray<DynamicNavmesh::OperationRecord,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1424e48f0 {
extern void BSTArray_ConstructItems(uint8_t*, uint32_t, uint32_t, const void*);

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertHeapArrayValueOfSizeC0(uint8_t* fields, const void* value) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(callback, heap->capacity, 0xc0);
    if (index != UINT32_MAX) {
        BSTArray_ConstructItems(fields, index, 1, value);
    }
    return index;
}
}   // namespace f4m_1424e48f0

// @f4 0x1424e4a10
// BSTArray<DynamicNavmesh::PrecutActivationRecord,BSTArrayHeapAllocator>::Add   bstarray.inl:616
namespace f4m_1424e4a20 {
// DynamicNavmesh::PrecutActivationRecord  src: modding community (Buffout 4 PDB, name); layout src: reasoned (from the default constructor)
struct PrecutActivationRecord {
    PrecutActivationRecord() : weight(1.0f) {}

    uint8_t unset00[0x4C];  // src: reasoned (not set by the constructor)
    float weight;  // src: reasoned (1 by default)
    uint8_t unset50[0x30];
};

// BSTArray<DynamicNavmesh::PrecutActivationRecord, BSTArrayHeapAllocator>
struct PrecutActivationRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add();  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a default item at the end; returns its index, or -1 when the block could not grow.
uint32_t PrecutActivationRecordArray::Add()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(PrecutActivationRecord));
    if (index != (uint32_t)-1) {
        new (&static_cast<PrecutActivationRecord*>(data)[index]) PrecutActivationRecord;
    }
    return index;
}
}   // namespace f4m_1424e4a20

// @f4 0x1424e4a60
// BSTArray<`DynamicNavmesh::BuildThread::ConnectExternalPortals'::`2'::ValidPortalLink,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1424e4a70 {
struct Object;
struct Arg1;
struct Elem2_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned short u8;
	char pad0a[0x6];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	unsigned short u20;
	char pad22[0x6];
	unsigned int u28;
	char pad2c[0x4];
	unsigned int u30;
};

struct Elem2_8
{
	unsigned __int64 u0;
	unsigned short u8;
	char pad0a[0x6];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	unsigned short u20;
	char pad22[0x6];
	unsigned int u28;
	char pad2c[0x4];
	unsigned int u30;
	char pad34[0x4];
};



unsigned int BSTArray_Add_6(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, v0, 0x38);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_8* v2 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->u0 = apArg1->u0;
	v2->u8 = (unsigned short)apArg1->u8;
	v2->u10 = apArg1->u10;
	v2->u18 = apArg1->u18;
	v2->u20 = (unsigned short)apArg1->u20;
	v2->u28 = apArg1->u28;
	v2->u30 = apArg1->u30;
	}
	}
	return v1;
}
}   // namespace f4m_1424e4a70

// @f4 0x1424e4af0
// BSNavmeshInfo::AddAdjacentDynamicMesh   bsnavmeshinfo.h:204
namespace f4m_1424e4b00 {
void AddUnique_2(void* member, const uint32_t* key);

// Hands the key it is given, by address, to AddUnique_2 for the object's member at +0x20.
void BSNavmeshInfo_AddAdjacentDynamicMesh(char* object, uint32_t key)
{
    AddUnique_2(object + 0x20, &key);
}
}   // namespace f4m_1424e4b00

// @f4 0x1424e4b10
// BSTArray<NavMeshInfo *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1424e4b20 {
struct NavMeshInfo;  // NavMeshInfo

// BSTArray<NavMeshInfo*, BSTArrayHeapAllocator>
struct NavMeshInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NavMeshInfoPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NavMeshInfo*));
}
}   // namespace f4m_1424e4b20

// @f4 0x1424e4b50
// BSTArray<DynamicNavmesh::BuildThread::InjectedNavmeshRecord,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1424e4b60 {
struct DynamicNavmesh_BuildThread_InjectedNavmeshRecord;  // DynamicNavmesh::BuildThread::InjectedNavmeshRecord

// BSTArray<DynamicNavmesh::BuildThread::InjectedNavmeshRecord, BSTArrayHeapAllocator>
struct DynamicNavmesh_BuildThread_InjectedNavmeshRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t DynamicNavmesh_BuildThread_InjectedNavmeshRecordArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(DynamicNavmesh::BuildThread::InjectedNavmeshRecord) */);
}
}   // namespace f4m_1424e4b60

// @f4 0x1424e4b90
// BSTArray<`DynamicNavmesh::BuildThread::InjectNewNavmeshes'::`5'::NavmeshInjection,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1424e4ba0 {
struct DynamicNavmesh_BuildThread_InjectNewNavmeshesVoid_5_NavmeshInjection;  // `DynamicNavmesh::BuildThread::InjectNewNavmeshes(void)'::`5'::NavmeshInjection
class ScrapHeap;

// BSTArray<`DynamicNavmesh::BuildThread::InjectNewNavmeshes(void)'::`5'::NavmeshInjection, BSScrapArrayAllocator>
struct DynamicNavmesh_BuildThread_InjectNewNavmeshesVoid_5_NavmeshInjectionArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t DynamicNavmesh_BuildThread_InjectNewNavmeshesVoid_5_NavmeshInjectionArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(`DynamicNavmesh::BuildThread::InjectNewNavmeshes(void)'::`5'::NavmeshInjection) */);
}
}   // namespace f4m_1424e4ba0

// @f4 0x1424e4bd0
// BSTArray<DynamicNavmesh::NavmeshPartition,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1424e4be0 {
struct DynamicNavmesh_NavmeshPartition;  // DynamicNavmesh::NavmeshPartition
class ScrapHeap;

// BSTArray<DynamicNavmesh::NavmeshPartition, BSScrapArrayAllocator>
struct DynamicNavmesh_NavmeshPartitionArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t DynamicNavmesh_NavmeshPartitionArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 36  /* sizeof(DynamicNavmesh::NavmeshPartition) */);
}
}   // namespace f4m_1424e4be0

// @f4 0x1424e4c10
// BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1424e4c20 {
struct DynamicNavmesh_BuildThread_NavmeshReplacementRecord;  // DynamicNavmesh::BuildThread::NavmeshReplacementRecord

// BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord, BSTArrayHeapAllocator>
struct DynamicNavmesh_BuildThread_NavmeshReplacementRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t DynamicNavmesh_BuildThread_NavmeshReplacementRecordArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(DynamicNavmesh::BuildThread::NavmeshReplacementRecord) */);
}
}   // namespace f4m_1424e4c20

// @f4 0x1424e4c50
// BSTArray<DynamicNavmesh::OperationRecord,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1424e4c60 {
struct DynamicNavmesh_OperationRecord;  // DynamicNavmesh::OperationRecord

// BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>
struct DynamicNavmesh_OperationRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t DynamicNavmesh_OperationRecordArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 192  /* sizeof(DynamicNavmesh::OperationRecord) */);
}
}   // namespace f4m_1424e4c60

// @f4 0x1424e4c90
// BSTArray<DynamicNavmesh::PrecutActivationRecord,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1424e4ca0 {
struct DynamicNavmesh_PrecutActivationRecord;  // DynamicNavmesh::PrecutActivationRecord

// BSTArray<DynamicNavmesh::PrecutActivationRecord, BSTArrayHeapAllocator>
struct DynamicNavmesh_PrecutActivationRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t DynamicNavmesh_PrecutActivationRecordArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 128  /* sizeof(DynamicNavmesh::PrecutActivationRecord) */);
}
}   // namespace f4m_1424e4ca0

// @f4 0x1424e4cd0
// BSTArray<`DynamicNavmesh::BuildThread::ConnectExternalPortals'::`2'::ValidPortalLink,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1424e4ce0 {
struct DynamicNavmesh_BuildThread_ConnectExternalPortalsVoid_2_ValidPortalLink;  // `DynamicNavmesh::BuildThread::ConnectExternalPortals(void)'::`2'::ValidPortalLink
class ScrapHeap;

// BSTArray<`DynamicNavmesh::BuildThread::ConnectExternalPortals(void)'::`2'::ValidPortalLink, BSScrapArrayAllocator>
struct DynamicNavmesh_BuildThread_ConnectExternalPortalsVoid_2_ValidPortalLinkArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t DynamicNavmesh_BuildThread_ConnectExternalPortalsVoid_2_ValidPortalLinkArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 56  /* sizeof(`DynamicNavmesh::BuildThread::ConnectExternalPortals(void)'::`2'::ValidPortalLink) */);
}
}   // namespace f4m_1424e4ce0

// @f4 0x1424e4d30
// BSTObjectArena<BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_1424e4d40 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1424e4d40

// @f4 0x1424e4ed0
// BSTArray<NavMeshInfo *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1424e4ee0 {
struct NavMeshInfo;  // NavMeshInfo

// BSTArray<NavMeshInfo*, BSTArrayHeapAllocator>
struct NavMeshInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NavMeshInfoPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1424e4ee0

// @f4 0x1424e4f00
// BSTArray<DynamicNavmesh::BuildThread::InjectedNavmeshRecord,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1424e4f10 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object3
{
    Object5* m0; // +0x0
    uint8_t pad8[0x8];
    Object4* m10; // +0x10
};

struct Object4
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};

struct Object5
{
    virtual void vf0(int);
    int m8; // +0x8
};


void BSTArrayHeapAllocator_Deallocate(Object*);

void BSTArray_Clear(Object* apArg1, unsigned char apArg2)
{
    Object3* value8 = (Object3*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object3* value7 = (Object3*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = &apArg1->m0->m8;
            int value2 = apArg1->m10;
            Object3* cur = (Object3*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m10 != 0)
                {
                    Object4* value5 = cur->m10;
                    if (_InterlockedDecrement((long*)&cur->m10->m30) == 0)
                    {
                        value5->vf0(1);
                    }
                }
                if (cur->m0 != 0)
                {
                    Object5* value6 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->m8) == 0)
                    {
                        value6->vf0(1);
                    }
                }
                cur = (Object3*)((uint8_t*)cur + 0x20);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        if (apArg2 != 0)
        {
            BSTArrayHeapAllocator_Deallocate(apArg1);
        }
        apArg1->m10 = 0;
        value8 = value7;
    }
}
}   // namespace f4m_1424e4f10

// @f4 0x1424e4fa0
// BSTArray<`DynamicNavmesh::BuildThread::InjectNewNavmeshes'::`5'::NavmeshInjection,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1424e4fb0 {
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
}   // namespace f4m_1424e4fb0

// @f4 0x1424e4fd0
// BSTArray<DynamicNavmesh::NavmeshPartition,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1424e4fe0 {
struct ScrapHeap;

struct ScrapArrayStorage
{
    ScrapHeap* heap;
    void* entries;
    uint32_t capacity;
};

void BSScrapArrayAllocator_Deallocate(ScrapArrayStorage* storage);

struct ScrapArray
{
    ScrapArrayStorage storage;
    uint32_t count;

    void BSTArray_Clear_3(bool freeStorage);
};

void ScrapArray::BSTArray_Clear_3(bool freeStorage)
{
    if (storage.entries)
    {
        if (freeStorage)
            BSScrapArrayAllocator_Deallocate(&storage);
        count = 0;
    }
}
}   // namespace f4m_1424e4fe0

// @f4 0x1424e5000
// BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1424e5010 {
struct Array_1424e5010 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArray_DestructItems(Array_1424e5010* array, uint32_t start, uint32_t count);  // destroys items

// Clears the array: destroys every item (BSTArray_DestructItems), frees the block when asked and sets the size to 0.
void BSTArray_Clear_4(Array_1424e5010* array, bool release)
{
    if (array->data) {
        BSTArray_DestructItems(array, 0, array->size);
        if (release) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace f4m_1424e5010

// @f4 0x1424e5040
// BSTArray<DynamicNavmesh::OperationRecord,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1424e5050 {
struct Array_1424e5050 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArray_DestructItems_2(Array_1424e5050* array, uint32_t start, uint32_t count);  // destroys items

// Empties the array: destroys its items (BSTArray_DestructItems_2), frees its block when asked and resets the size.
void BSTArray_Clear_5(Array_1424e5050* array, bool release)
{
    if (array->data) {
        BSTArray_DestructItems_2(array, 0, array->size);
        if (release) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace f4m_1424e5050

// @f4 0x1424e5080
// BSTArray<DynamicNavmesh::PrecutActivationRecord,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1424e5090 {
// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the element pointers need no destructor, so only the
// block is released, and only when freeMemory is set.
void BSTArray_Clear_6(BGSKeywordPtrArray* array, bool freeMemory)
{
    if (array->data) {
        if (freeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace f4m_1424e5090

// @f4 0x1424e50b0
// BSTArray<`DynamicNavmesh::BuildThread::ConnectExternalPortals'::`2'::ValidPortalLink,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1424e50c0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_7(bool enable);
};

void NiCamera::BSTArray_Clear_7(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1424e50c0

// @f4 0x1424e50f0
// BSTObjectArena<BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_1424e5100 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
struct RefObj_1424e5100 {
    virtual void ReleaseThis(uint32_t flags) = 0;
    uint8_t pad08[0x28];
    long refCount;
};
struct SmartPtr_1424e5100 {
    RefObj_1424e5100* ptr;
    ~SmartPtr_1424e5100() {
        RefObj_1424e5100* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) p->ReleaseThis(1);
    }
};
struct Page_1424e5100 { SmartPtr_1424e5100 items[32]; Page_1424e5100* next; };
// Releases remaining smart pointers and resets queue pages.
// src: reasoned name
struct ChunkQueue_1424e5100 {
    uint64_t unk00; Page_1424e5100* head; Page_1424e5100** tailNext; Page_1424e5100* tail;
    Page_1424e5100* freeList; SmartPtr_1424e5100* headPtr; SmartPtr_1424e5100* curItem; uint32_t count;
    void PopFront(bool freePages) {
        Page_1424e5100* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        if (freePages) { BSTObjectArenaScrapAlloc_Deallocate(this, head); }
        else { head->next = freeList; freeList = head; }
        head = next;
    }
    void Clear(bool freePages);
};
void ChunkQueue_1424e5100::Clear(bool freePages) {
    while (count != 0) { curItem->~SmartPtr_1424e5100(); ++curItem; if (curItem >= &head->items[32]) PopFront(freePages); --count; }
    while (head != NULL) { PopFront(freePages); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    if (freePages) {
        while (freeList != NULL) { Page_1424e5100* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    }
}
}   // namespace f4m_1424e5100

// @f4 0x1424e5250
// BSTObjectArena<BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_1424e5260 {
extern "C" void BSTObjectArena_RemoveHeadPage(void* self, uint8_t flag);

struct Cls_1424e5260 {
    uint8_t unk00[8];
    uint64_t unk08;
    uint8_t unk10[0x20];
    uint64_t unk30;
    uint32_t unk38;
};

struct RefCounted_1424e5260 {
    void** vtable;
    uint8_t unk08[0x28];
    volatile long refCount;
};

extern "C" void BSTObjectArena_ClearFront(Cls_1424e5260* self, uint8_t flag)
{
    RefCounted_1424e5260* p = *reinterpret_cast<RefCounted_1424e5260**>(self->unk30);
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            reinterpret_cast<void(__fastcall*)(RefCounted_1424e5260*, int)>(p->vtable[0])(p, 1);
        }
    }
    uint64_t limit = self->unk08 + 0x100;
    self->unk30 += 8;
    if (self->unk30 >= limit) {
        BSTObjectArena_RemoveHeadPage(self, flag);
    }
    --self->unk38;
}
}   // namespace f4m_1424e5260

// @f4 0x1424e52b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableScrapAllocator<BSTScatterTableEn   bstscattertable.h:1176
namespace f4m_1424e52c0 {
extern "C" void BSTScatterTableKernel_NoOpFunctor(void* self, void* a);
extern "C" void ScrapHeap_Deallocate(void* a, void* b);

struct Cls_1424e52c0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[8];
    void* unk18;
    void* unk20;
};

struct Node_1424e52c0 {
    uint8_t unk00[8];
    void* unk08;
};

extern "C" uint32_t BSTScatterTableBase_ClearImpl(Cls_1424e52c0* self, uint8_t flag)
{
    Node_1424e52c0* node = static_cast<Node_1424e52c0*>(self->unk20);
    if (node != nullptr) {
        uint32_t count = self->unk04;
        if (count != 0) {
            do {
                --count;
                if (node->unk08 != nullptr) {
                    BSTScatterTableKernel_NoOpFunctor(node, reinterpret_cast<uint8_t*>(node) + 2);
                    node->unk08 = nullptr;
                }
                node = reinterpret_cast<Node_1424e52c0*>(reinterpret_cast<uint8_t*>(node) + 0x10);
            } while (count != 0);
        }
        if (flag != 0) {
            ScrapHeap_Deallocate(self->unk18, self->unk20);
            self->unk04 = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->unk04 = 0;
    }
    uint32_t eax = self->unk04;
    self->unk08 = eax;
    self->unk0c = eax;
    return eax;
}
}   // namespace f4m_1424e52c0

// @f4 0x1424e5370
// BSTArray<DynamicNavmesh::OperationRecord,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_1424e5380 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator&) throw();
extern void BSTArrayBase_ctor(uint32_t*) throw();

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(*this);
        BSTArrayBase_ctor(&size);
    }
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

struct __declspec(align(16)) NiMatrix3 { float rows[3][4]; };
struct NiTransform {
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
    NiTransform() : scale(1.0f) {}
};
namespace BSNavmeshMath {
struct OrientedBoundingBox { NiTransform Transform; NiPoint3 MinLocalPos, MaxLocalPos; };
struct AxisAlignedBoundingBox { NiPoint3 min, max; };
}
class NavMesh;
class BSNavmeshObstacleData;
template<class T> struct NiPointer {
    T* ptr;
    NiPointer() : ptr(0) {}
};
class DynamicNavmesh {
public:
    struct OperationRecord {
        unsigned uiParentID;
        unsigned char Layer;
        BSNavmeshMath::OrientedBoundingBox Bounds;
        NiPointer<NavMesh> spNavmeshToInject;
        BSNavmeshMath::AxisAlignedBoundingBox NavmeshBounds;
        BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> spObstaclesA, spUndercutObstaclesA;
    };
};
typedef BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator> OperationArray;

template<>
// src: PC_PDB_2019 0x1424e5380
void OperationArray::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount) {
    DynamicNavmesh::OperationRecord* next = static_cast<DynamicNavmesh::OperationRecord*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) DynamicNavmesh::OperationRecord;
}
}   // namespace f4m_1424e5380

// @f4 0x1424e5500
// BSTArray<DynamicNavmesh::BuildThread::InjectedNavmeshRecord,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1424e5510 {
class ReferencedObject {
public:
    virtual ~ReferencedObject() throw();
    long refCount;
};

class ReferencedNavmesh {
public:
    virtual ~ReferencedNavmesh() throw();
    unsigned char navmeshState[0x28];
    long refCount;
};

template<class T>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() throw() {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
private:
    T* ptr;
};

struct DynamicNavmesh {
    struct BuildThread {
        struct InjectedNavmeshRecord {
            unsigned char recordState[8];
            BSTSmartPointer<ReferencedObject> firstReference;
            unsigned char injectionState[8];
            BSTSmartPointer<ReferencedNavmesh> secondReference;
        };
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x1424e5510
void BSTArray<DynamicNavmesh::BuildThread::InjectedNavmeshRecord, BSTArrayHeapAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount) {
    DynamicNavmesh::BuildThread::InjectedNavmeshRecord* next = static_cast<DynamicNavmesh::BuildThread::InjectedNavmeshRecord*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~InjectedNavmeshRecord();
}
}   // namespace f4m_1424e5510

// @f4 0x1424e5870
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableScrapAllocator<BSTScatterTableEn   bstscattertable.h:1133
namespace f4m_1424e5880 {
// One bucket of the table: a 16-bit key, a 16-bit value, and the next entry of
// the bucket's collision chain.  src: reasoned from the target listing
struct HashEntry
{
    uint16_t key;
    uint16_t value;
    uint32_t unk04;
    HashEntry* next;
};

// The lookup side of the table.  src: reasoned from the target listing
struct HashTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC(uint32_t* hash, uint16_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl(HashTable* table, uint16_t* key, uint16_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry* result = 0;
    HashEntry* entry = 0;
    if (table->entries != 0)
        entry = &table->entries[hash & (table->capacity - 1)];

    if (entry != 0 && entry->next != 0) {
        do {
            if (entry->key == *key) {
                result = entry;
                break;
            }
            entry = entry->next;
        } while (entry != 0 && entry != table->sentinel);
    }

    bool found = result != 0;
    if (found)
        *out = result->value;
    return found;
}
}   // namespace f4m_1424e5880

// @f4 0x1424e59c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableScrapAllocator<BSTScatterTable   bstscattertable.h:236
namespace f4m_1424e59d0 {
struct HashEntry_1424e59d0
{
    uint64_t value;     // 00
    HashEntry_1424e59d0* next;    // 08
};

struct HashTable_1424e59d0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_1424e59d0* BSTScatterTableKernel_GetNewEntry(HashTable_1424e59d0* table, HashEntry_1424e59d0* entries)
{
    HashEntry_1424e59d0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_1424e59d0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_1424e59d0

// @f4 0x1424e5a10
// BSTSmartPointer<DynamicNavmesh::BuildTask,BSTSmartPointerIntrusiveRefCount>::GetPtr   bstsmartpointer.h:76
namespace f4m_1424e5a20 {
__int64 BSTSmartPointer_GetPtr(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1424e5a20

// @f4 0x1424e5a20
// BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>::GetPtr   bstsmartpointer.h:76
namespace f4m_1424e5a30 {
__int64 BSTSmartPointer_GetPtr_2(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1424e5a30

// @f4 0x1424e5a30
// BSNavmesh::GetVertexArray   bsnavmesh.h:454
namespace f4m_1424e5a40 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* BSNavmesh_GetVertexArray(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_1424e5a40

// @f4 0x1424e5a40
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableScrapAllocator<BSTScatterTable   bstscattertable.h:217
namespace f4m_1424e5a50 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_1424e5a50

// @f4 0x1424e5a60
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableScrapAllocator<BSTScatterTable   bstscattertable.h:215
namespace f4m_1424e5a70 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_2(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_1424e5a70

// @f4 0x1424e5a80
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableScrapAllocator<BSTScatterTable   bstscattertable.h:213
namespace f4m_1424e5a90 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1424e5a90

// @f4 0x1424e5a90
// BSTArray<NiPointer<BSNavmeshObstacleData>,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1424e5aa0 {
// src: modding community (BSTArray allocator functor / IAllocatorFunctor helper)
bool BSTArrayBase_InitialReserve(void* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// src: modding community (BSTArray stores its heap allocator ahead of the array base)
struct BSTArrayWithHeapAllocator : BSTArrayHeapAllocator {
    BSTArrayBase base;
};

void BSTArray_InitialReserve(BSTArrayWithHeapAllocator* array, uint32_t count) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    BSTArrayBase_InitialReserve(&array->base, allocator, count, 8);
}
}   // namespace f4m_1424e5aa0

// @f4 0x1424e5b30
// BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1424e5b40 {
struct DynamicNavmesh_BuildThread_NavmeshReplacementRecord;  // DynamicNavmesh::BuildThread::NavmeshReplacementRecord

// BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord, BSTArrayHeapAllocator>
struct DynamicNavmesh_BuildThread_NavmeshReplacementRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void DynamicNavmesh_BuildThread_NavmeshReplacementRecordArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 48  /* sizeof(DynamicNavmesh::BuildThread::NavmeshReplacementRecord) */);
}
}   // namespace f4m_1424e5b40

// @f4 0x1424e5b60
// BSTArray<DynamicNavmesh::OperationRecord,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1424e5b70 {
struct DynamicNavmesh_OperationRecord;  // DynamicNavmesh::OperationRecord

// BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>
struct DynamicNavmesh_OperationRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void DynamicNavmesh_OperationRecordArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 192  /* sizeof(DynamicNavmesh::OperationRecord) */);
}
}   // namespace f4m_1424e5b70

// @f4 0x1424e5b90
// BSTArray<`DynamicNavmesh::BuildThread::ConnectExternalPortals'::`2'::ValidPortalLink,BSScrapArrayAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1424e5ba0 {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize38_1424e5ba0(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x18)->MoveItems(*reinterpret_cast<void**>(array + 8), dest, source, count, 0x38);
}
}   // namespace f4m_1424e5ba0

// @f4 0x1424e5bc0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableScrapAllocator<BSTScatterTable   bstscattertable.h:148
namespace f4m_1424e5bd0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1424e5bd0

// @f4 0x1424e5bd0
// BSTObjectArena<BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::PageEndT   bstobjectarena.h:68
namespace f4m_1424e5be0 {
void* BSTObjectArena_PageEndT(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1424e5be0

// @f4 0x1424e5be0
// DynamicNavmesh::QActivePrecuts   bsdynamicnavmesh.h:64
namespace f4m_1424e5bf0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
};

void* DynamicNavmesh_QActivePrecuts(UnkObject* self) {
    return &self->unk38;
}
}   // namespace f4m_1424e5bf0

// @f4 0x1424e5bf0
// BSTArray<DynamicNavmesh::OperationRecord,BSTArrayHeapAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_1424e5c00 {
struct Record_1424e5c00
{
    int unk00;
    int unk04;
    int unk08;
};
int BSTArray_QAllocSize(const Record_1424e5c00* record)
{
    return record->unk08;
}
}   // namespace f4m_1424e5c00

// @f4 0x1424e5c00
// BSTArray<NiPointer<BSNavmeshObstacleData>,BSTArrayHeapAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_1424e5c10 {
struct Object_1424e5c10
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t BSTArray_QAllocSize_2(const Object_1424e5c10* object)
{
    return object->value;
}
}   // namespace f4m_1424e5c10

// @f4 0x1424e5c10
// BSTObjectArena<BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::QEmpty   bstobjectarena.h:157
namespace f4m_1424e5c20 {
class NiAVObject {
public:
    bool BSTObjectArena_QEmpty();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_QEmpty()
{
    return flags == 0;
}
}   // namespace f4m_1424e5c20

// @f4 0x1424e5c20
// NavMeshObstacleManager::QIsPaused   navmeshobstaclemanager.h:119
namespace f4m_1424e5c30 {
bool NavMeshObstacleManager_QIsPaused(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x2a8) == 0x3u;
}
}   // namespace f4m_1424e5c30

// @f4 0x1424e5c30
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableScrapAllocator<BSTScatterTable   bstscattertable.h:163
namespace f4m_1424e5c40 {
extern char DAT_1438a3fb0;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr() const
{
    return &DAT_1438a3fb0;
}
}   // namespace f4m_1424e5c40

// @f4 0x1424e5c40
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableScrapAllocator<BSTScatterTableEn   bstscattertable.h:916
namespace f4m_1424e5c50 {
class ScrapHeap;

struct ShortKeyScatterBucket1424e5c50 {
    uint16_t key;
    uint16_t unknown02;
    uint32_t value;
    ShortKeyScatterBucket1424e5c50* next;
};

struct ShortKeyScrapScatterTable1424e5c50 {
    uint32_t unknown00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    ShortKeyScatterBucket1424e5c50* chainEnd;
    ScrapHeap* heap;
    ShortKeyScatterBucket1424e5c50* buckets;
};

void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, size_t alignment);
void ScrapHeap_Deallocate(ScrapHeap* heap, void* storage);
void BSCRC32_GenerateCRC(uint32_t* hash, uint16_t key, uint32_t seed);
void BSTScatterTableKernel_SetAt_2(ShortKeyScrapScatterTable1424e5c50* table, ShortKeyScatterBucket1424e5c50* buckets,
                   uint32_t hash, const ShortKeyScatterBucket1424e5c50* entry);

// src: reasoned name from doubling the bucket capacity and reinserting occupied short-key entries.
void GrowShortKeyScrapScatterTable_1424e5c50(ShortKeyScrapScatterTable1424e5c50* table)
{
    const uint32_t oldCapacity = table->capacity;
    ShortKeyScatterBucket1424e5c50* oldBuckets = table->buckets;
    const uint32_t capacity = oldCapacity != 0 ? 2 * oldCapacity : 8;

    ShortKeyScatterBucket1424e5c50* buckets = static_cast<ShortKeyScatterBucket1424e5c50*>(
        ScrapHeap_Allocate(table->heap, size_t(capacity) * sizeof(ShortKeyScatterBucket1424e5c50), 16));
    table->capacity = capacity;
    table->freeCount = capacity;
    table->buckets = buckets;
    table->nextFree = capacity;

    if (buckets) {
        for (uint32_t remaining = capacity; remaining != 0; --remaining, ++buckets) {
            buckets->next = nullptr;
        }
    }

    if (oldBuckets) {
        ShortKeyScatterBucket1424e5c50* entry = oldBuckets;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_2(table, table->buckets, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->heap, oldBuckets);
    }
}
}   // namespace f4m_1424e5c50

// @f4 0x1424e5d10
// BSTSmartPointerIntrusiveRefCount<DynamicNavmesh::BuildTask>::Release   bstsmartpointer.h:428
namespace f4m_1424e5d20 {
class MemoryManager;

struct ReferencedResourceStorag1424e5d20 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void DynamicNavmesh_BuildTask_dtor(ReferencedResourceStorag1424e5d20* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_1424e5d20(ReferencedResourceStorag1424e5d20* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        DynamicNavmesh_BuildTask_dtor(resource);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_1424e5d20

// @f4 0x1424e5d60
// BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1424e5d70 {
extern void BSTArray_DestructItems(uint8_t*, uint32_t, uint32_t);

// src: REASONED destroys the selected elements before moving the survivors and updating the count.
void DestroyAndEraseRangeOfItemSize30(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    if (count == entries->size) {
        if (heap->data) {
            BSTArray_DestructItems(fields, 0, entries->size);
            entries->size = 0;
        }
        return;
    }
    BSTArray_DestructItems(fields, first, count);
    uint32_t remaining = entries->size - first - count;
    entries->MoveItems(heap->data, first, first + count, remaining, 0x30);
    entries->size -= count;
}
}   // namespace f4m_1424e5d70

// @f4 0x1424e5df0
// BSTArray<DynamicNavmesh::OperationRecord,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1424e5e00 {
extern void BSTArray_DestructItems_2(uint8_t*, uint32_t, uint32_t);

// src: REASONED destroys the selected elements before moving the survivors and updating the count.
void DestroyAndEraseRangeOfItemSizeC0(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    if (count == entries->size) {
        if (heap->data) {
            BSTArray_DestructItems_2(fields, 0, entries->size);
            entries->size = 0;
        }
        return;
    }
    BSTArray_DestructItems_2(fields, first, count);
    uint32_t remaining = entries->size - first - count;
    entries->MoveItems(heap->data, first, first + count, remaining, 0xc0);
    entries->size -= count;
}
}   // namespace f4m_1424e5e00

// @f4 0x1424e5e80
// BSTArray<`DynamicNavmesh::BuildThread::ConnectExternalPortals'::`2'::ValidPortalLink,BSScrapArrayAllocator>::Remove   bstarray.inl:1040
namespace f4m_1424e5e90 {
void BSTArray_Remove(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 0x8) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, index + count, base->size - index - count, 0x38);
        base->size -= count;
    }
}
}   // namespace f4m_1424e5e90

// @f4 0x1424e5ef0
// BSNavmeshInfo::RemoveAdjacentDynamicMesh   bsnavmeshinfo.h:209
namespace f4m_1424e5f00 {
struct DWordList_1424e5f00 {
    uint64_t unk00;                   
    uint64_t unk08;                   
    uint64_t unk10;                   
    uint64_t unk18;                   
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;                
};

void BSNavmeshInfo_RemoveAdjacentDynamicMesh(DWordList_1424e5f00* list, uint32_t value)
{
    uint32_t count = list->base.size;
    uint32_t index = ~0u;
    for (uint32_t i = 0; i < count && index == ~0u; ++i) {
        if (((uint32_t*)list->allocator.data)[i] == value)
            index = i;
    }

    if (index != ~0u) {
        if (count == 1) {
            if (((uint32_t*)list->allocator.data) != 0)
                list->base.size = 0;
        } else {
            list->base.MoveItems(((uint32_t*)list->allocator.data), index, index + 1,
                                 count - index - 1, sizeof(uint32_t));
            --list->base.size;
        }
    }
}
}   // namespace f4m_1424e5f00

// @f4 0x1424e5f80
// BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_1424e5f90 {
extern "C" void BSTArray_Remove_2(void* self, uint32_t index, uint32_t count);

struct Container_1424e5f90 {
    void* begin;
    void* end;
    uint32_t size;
};

extern "C" void** BSTArray_RemoveAt(Container_1424e5f90* self, void** result, void** range)
{
    intptr_t diff = reinterpret_cast<intptr_t>(*reinterpret_cast<uint8_t**>(range))
                  - reinterpret_cast<intptr_t>(*reinterpret_cast<uint8_t**>(self));
    int64_t quotient = diff / 48;
    uint32_t index = static_cast<uint32_t>(quotient);
    BSTArray_Remove_2(self, index, 1);
    if (self->size == 0) {
        *result = nullptr;
        return result;
    }
    uint64_t offset = static_cast<uint64_t>(index) * 48;
    *result = reinterpret_cast<uint8_t*>(self->begin) + offset;
    return result;
}
}   // namespace f4m_1424e5f90

// @f4 0x1424e6010
// BSTArray<DynamicNavmesh::OperationRecord,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_1424e6020 {
// One element of the table; 0xc0 bytes each.  src: reasoned name
struct TableElement {
    char pad00[0xc0];
};

// The table the element belongs to.  src: reasoned name
struct ElementTable {
    TableElement* data;  // +0x00
    char pad08[8];
    uint32_t count;  // +0x10
};

extern "C" void BSTArray_Remove_3(ElementTable* self, uint32_t index, uint32_t mode);

// Locates the element's slot in the table and hands it back through the out
// pointer (NULL when the table is empty).  src: reasoned name
TableElement** FindElement(ElementTable* self, TableElement** out, TableElement* const* element)
{
    uint32_t index = (uint32_t)(*element - self->data);

    BSTArray_Remove_3(self, index, 1);

    if (self->count == 0)
        *out = NULL;
    else
        *out = self->data + index;

    return out;
}
}   // namespace f4m_1424e6020

// @f4 0x1424e60a0
// BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_1424e60b0 {
extern "C" void BSTArray_RemoveFast(void* self, uint32_t index, uint32_t count);

struct Container_1424e5f90 {
    void* begin;
    void* end;
    uint32_t size;
};

extern "C" void** BSTArray_RemoveFast_2(Container_1424e5f90* self, void** result, void** range)
{
    intptr_t diff = reinterpret_cast<intptr_t>(*reinterpret_cast<uint8_t**>(range))
                  - reinterpret_cast<intptr_t>(*reinterpret_cast<uint8_t**>(self));
    int64_t quotient = diff / 48;
    uint32_t index = static_cast<uint32_t>(quotient);
    BSTArray_RemoveFast(self, index, 1);
    if (self->size == 0) {
        *result = nullptr;
        return result;
    }
    uint64_t offset = static_cast<uint64_t>(index) * 48;
    *result = reinterpret_cast<uint8_t*>(self->begin) + offset;
    return result;
}
}   // namespace f4m_1424e60b0

// @f4 0x1424e6130
// BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1424e6140 {
extern void BSTArray_DestructItems(void* self, uint32_t index, uint32_t count);

void BSTArray_RemoveFast(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    BSTArray_DestructItems(self, index, count);
    base->MoveItems(*reinterpret_cast<void**>(raw), index, base->size - moveCount, moveCount, 0x30);
    base->size -= count;
}
}   // namespace f4m_1424e6140

// @f4 0x1424e61b0
// BSTArray<DynamicNavmesh::OperationRecord,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_1424e61c0 {
template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    void BSTArray_RemoveFast_3(unsigned, unsigned);
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
struct __declspec(align(16)) NiMatrix3 { float rows[3][4]; };
struct NiTransform {
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};
namespace BSNavmeshMath {
struct OrientedBoundingBox { NiTransform Transform; NiPoint3 MinLocalPos, MaxLocalPos; };
struct AxisAlignedBoundingBox { NiPoint3 min, max; };
}
class NavMesh;
class BSNavmeshObstacleData;
template<class T> struct NiPointer { T* ptr; };
class DynamicNavmesh {
public:
    struct OperationRecord {
        unsigned uiParentID;
        unsigned char Layer;
        BSNavmeshMath::OrientedBoundingBox Bounds;
        NavMesh* spNavmeshToInject;
        BSNavmeshMath::AxisAlignedBoundingBox NavmeshBounds;
        BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> spObstaclesA, spUndercutObstaclesA;
    };
};
typedef BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator> OperationArray;
typedef BSTArrayIterator<DynamicNavmesh::OperationRecord> OperationIterator;

template<>
// src: PC_PDB_2019 0x1424e61c0
OperationIterator OperationArray::RemoveFast(OperationIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    BSTArray_RemoveFast_3(index, 1);
    return OperationIterator(*this, index);
}
}   // namespace f4m_1424e61c0

// @f4 0x1424e6240
// BSTArray<DynamicNavmesh::OperationRecord,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1424e6250 {
extern void BSTArray_DestructItems_2(void* self, uint32_t index, uint32_t count);

void BSTArray_RemoveFast_3(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    BSTArray_DestructItems_2(self, index, count);
    base->MoveItems(*reinterpret_cast<void**>(raw), index, base->size - moveCount, moveCount, 0xc0);
    base->size -= count;
}
}   // namespace f4m_1424e6250

// @f4 0x1424e62c0
// BSTObjectArena<BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1424e62d0 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_1424e62d0

// @f4 0x1424e6340
// BSTArray<DynamicNavmesh::OperationRecord,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1424e6350 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 192);
}
}   // namespace f4m_1424e6350

// @f4 0x1424e6380
// BSTArray<NiPointer<BSNavmeshObstacleData>,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1424e6390 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_2(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_2(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_1424e6390

// @f4 0x1424e63d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableScrapAllocator<BSTScatterTable   bstscattertable.h:370
namespace f4m_1424e63e0 {
struct SetEntry
{
    uint16_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_2(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_1424e63e0

// @f4 0x1424e6570
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableScrapAllocator<BSTScatterTableEn   bstscattertable.h:1077
namespace f4m_1424e6580 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& aCRC, unsigned int auiData, unsigned int auiSeed);
} // namespace BSCRC32

struct BSTScatterTableDefaultKVStorage {};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    unsigned int operator()(const Key& aKey) const {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
class BSTScatterTableScrapAllocator {
public:
    void* pScrapHeap;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int MinSize>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef HashPolicy hasher;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor {};

    unsigned int CalculateHash(const key_type& aKey) const { return typename Traits::hasher()(aKey); }

    template <class Functor>
    bool SetAt(entry_type* apTable, unsigned int auiHash, const key_type& aKey, const mapped_type& aValue,
               Functor& arFunctor);

    uint32_t uiUnknown00;
    uint32_t uiUnknown04;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint32_t uiUnknown14;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Kernel::key_type key_type;
    typedef typename Kernel::mapped_type mapped_type;
    typedef typename Kernel::entry_type entry_type;

protected:
    bool SetAtImpl(const key_type& aKey, const mapped_type& aValue);

private:
    void Rehash();

public:
    entry_type* pTable;
};

template <class Traits>
bool BSTScatterTableBase<Traits>::SetAtImpl(const key_type& aKey, const mapped_type& aValue) {
    typename Kernel::NoOpPreviousValueFunctor functor;
    const unsigned int uiHash = this->CalculateHash(aKey);
    bool bResult;
    while (!(bResult = this->SetAt(pTable, uiHash, aKey, aValue, functor))) {
        Rehash();
    }
    return bResult;
}

typedef BSTScatterTableTraits<unsigned short, unsigned short, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<unsigned short>,
                              BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short, unsigned short,
                                                                                 BSTScatterTableDefaultKVStorage> >,
                              8>
    ShortScrapTraits;

// src: PC_PDB_2019 0x1424e6580
template bool BSTScatterTableBase<ShortScrapTraits>::SetAtImpl(const unsigned short& aKey, const unsigned short& aValue);
}   // namespace f4m_1424e6580

// @f4 0x1424e6600
// BSTArray<DynamicNavmesh::OperationRecord,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1424e6610 {
extern "C" bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* alloc, uint32_t count, uint32_t itemSize);
extern "C" bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

namespace bst_ss_1424e6610 {

struct Arr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

} // namespace bst_ss_1424e6610

extern "C" void BSTArray_ConstructDefaultItems(bst_ss_1424e6610::Arr* self, uint32_t startIdx, uint32_t count);
extern "C" void BSTArray_DestructItems_2(bst_ss_1424e6610::Arr* self, uint32_t startIdx, uint32_t count);

extern "C" bool BSTArray_SetSize(bst_ss_1424e6610::Arr* self, uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        if (self->alloc.data) {
            BSTArray_DestructItems_2(self, 0, self->base.size);
            self->base.size = 0;
        }
    } else if (newSize == self->base.size) {
        ok = true;
    } else {
        uint32_t oldSize = self->base.size;
        if (newSize > self->alloc.capacity) {
            if (self->alloc.capacity == 0) {
                ok = BSTArrayHeapAllocator_Allocate(&self->alloc, newSize, 0xc0);
            } else {
                ok = BSTArrayHeapAllocator_Reallocate(&self->alloc, newSize, oldSize, 0, 0, 0xc0);
            }
            if (ok) {
                BSTArray_ConstructDefaultItems(self, self->base.size, newSize - self->base.size);
            }
        } else if (newSize < oldSize) {
            BSTArray_DestructItems_2(self, newSize, oldSize - newSize);
        } else {
            BSTArray_ConstructDefaultItems(self, oldSize, newSize - oldSize);
        }
    }
    if (ok) {
        self->base.size = newSize;
    }
    return ok;
}
}   // namespace f4m_1424e6610

// @f4 0x1424e66c0
// BSTArray<NiPointer<BSNavmeshObstacleData>,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1424e66d0 {
// src: PC_PDB_2019 0x141b10ff0 (BSTArrayHeapAllocator::Allocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// src: PC_PDB_2019 0x141b11070 (BSTArrayHeapAllocator::Reallocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    NiPointer() : object(0) {}

    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// src: PC_PDB_2019 (class name)
class BSNavmeshObstacleData : public NiRefObject
{
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

private:
    // src: PC_PDB_2019
    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            new (&items[i]) T();
        }
    }
    // src: PC_PDB_2019
    void DestructItems(uint32_t index, uint32_t count);
};

// Sets the element count, growing the block and building or destroying elements as needed.
// src: PC_PDB_2019 0x1424e66d0
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > this->capacity) {
        if (this->capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(T));
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize < size) {
        DestructItems(newSize, size - newSize);
    } else {
        ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}

template bool BSTArray<NiPointer<BSNavmeshObstacleData> , BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace f4m_1424e66d0

// @f4 0x1424e6890
// BSTArray<`DynamicNavmesh::BuildThread::ConnectExternalPortals'::`2'::ValidPortalLink,BSScrapArrayAllocator>::Swap   bstarray.inl:1300
namespace f4m_1424e68a0 {
struct Item_1424e68a0 {
    char bytes[0x38];
};

void BSTArrayInternal_SwapElements(void* target, void* source, void* scratch, uint32_t itemSize);

// Swaps two 0x38-byte items of the array whose storage is at +0x8, through a scratch item on the stack.
void BSTArray_Swap(char* array, uint32_t first, uint32_t second)
{
    Item_1424e68a0* items = *reinterpret_cast<Item_1424e68a0**>(array + 8);
    char scratch[0x38];
    BSTArrayInternal_SwapElements(&items[first], &items[second], scratch, 0x38);
}
}   // namespace f4m_1424e68a0

// @f4 0x1424e68e0
// BSTArrayInternal::SwapItems<`DynamicNavmesh::BuildThread::ConnectExternalPortals'::`2'::ValidPortalLink,56>::Swap   bstarray.inl:1231
namespace f4m_1424e68f0 {
void BSTArrayInternal_SwapElements(void* target, void* source, void* scratch, uint32_t itemSize);

// Calls BSTArrayInternal_SwapElements for 0x38-byte items with a one-item scratch buffer on the stack.
void BSTArrayInternal_SwapItems_Swap(void* target, void* source)
{
    char scratch[0x38];
    BSTArrayInternal_SwapElements(target, source, scratch, 0x38);
}
}   // namespace f4m_1424e68f0

// @f4 0x1424e6a40
// BSTObjectArena<BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_1424e6a50 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1424e6a50

// @f4 0x142b39400
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142b39410 {
extern char destroy_MaxKeyValue;

int atexit_f(void* entry);

// Static initialiser: passes one static entry to its handler.
int init_MaxKeyValue()
{
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142b39410

// @f4 0x142b39410
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142b39420 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142b39420

// @f4 0x142b39420
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142b39430 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142b39430

// @f4 0x142b39430
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142b39440 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142b39440

// @f4 0x142b39440
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142b39450 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142b39450

// @f4 0x142b39450
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b39460 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b39460

// @f4 0x142b39470
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b39480 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b39480

// @f4 0x142b39490
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142b394a0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142b394a0

// @f4 0x142b394a0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142b394b0 {
extern float DAT_142c48d60;
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

void bhkConvert_init_fBS2HkScaleSC()
{
	fBS2HkScaleSC_f = DAT_142c48d60 / fHk2BSScaleSC;
}
}   // namespace f4m_142b394b0

// @f4 0x142b394c0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b394d0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b394d0

// @f4 0x142b394e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b394f0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b394f0

// @f4 0x142b39500
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b39510 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b39510

// @f4 0x142b39520
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142b39530 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_146593fb4;
extern float DAT_146593fb8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_146593fb4 = fBS2HkScaleSC_f;
	DAT_146593fb8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142b39530

// @f4 0x142b39550
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142b39560 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_146593fa4;
extern float DAT_146593fa8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_146593fa4 = fHk2BSScaleSC;
	DAT_146593fa8 = fHk2BSScaleSC;
}
}   // namespace f4m_142b39560

// @f4 0x142c02210
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142c02220 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142c02220

// @f4 0x142c02220
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142c02230 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142c02230

// @f4 0x142c02230
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142c02240 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142c02240

// @f4 0x142c02240
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142c02250 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142c02250

// @f4 0x142c02250
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142c02260 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142c02260
