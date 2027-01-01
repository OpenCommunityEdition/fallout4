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

// @f4 0x1424e4240
// BSTArray<`DynamicNavmesh::BuildThread::ConnectExternalPortals'::`2'::ValidPortalLink,BSScrapArrayAllocator>::operator[]   bstarray.inl:462
namespace f4m_1424e4250 {
// src: REASONED returns the address of the indexed entry using the observed byte stride.
const uint8_t* GetArrayEntryAt8Stride38(const uint8_t* const* fields, uint32_t index) {
    return fields[1] + static_cast<size_t>(index) * 0x38;
}
}   // namespace f4m_1424e4250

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

// @f4 0x1424e5b90
// BSTArray<`DynamicNavmesh::BuildThread::ConnectExternalPortals'::`2'::ValidPortalLink,BSScrapArrayAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1424e5ba0 {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize38_1424e5ba0(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x18)->MoveItems(*reinterpret_cast<void**>(array + 8), dest, source, count, 0x38);
}
}   // namespace f4m_1424e5ba0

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
