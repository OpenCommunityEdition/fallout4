#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <stdlib.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <windows.h>
#include <stdint.h>
#include <string.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include <memory>
#include "BSSimpleList.h"
#include "Setting.h"

// @f4 0x1427acf00
// BSPrecomputedVisibility::InitSDM   bsprecomputedvisibility.cpp:2082
namespace f4m_1427acf10 {
extern float BSPrecomputedVisibility_fAccurateOcclusionThreshold;
extern uint8_t DAT_1438c4188;
extern float DAT_1438c41e8;
extern void* DAT_1458d0aa8;
extern unsigned char DAT_14671ec50[];

void* BSPrecomputedVisibility_MultiCellVisibilityData_ctor(void*);
void BSPrecomputedVisibility_BSVisDB_InitSDM();
void BSPreCulledObjects_SetWantEnabled(uint32_t);

void BSPrecomputedVisibility_InitSDM()
{
    BSPreCulledObjects_SetWantEnabled(DAT_1438c4188);
    BSPrecomputedVisibility_fAccurateOcclusionThreshold = DAT_1438c41e8;
    BSPrecomputedVisibility_BSVisDB_InitSDM();
    if (DAT_1458d0aa8 == 0) {
        DAT_1458d0aa8 = BSPrecomputedVisibility_MultiCellVisibilityData_ctor(DAT_14671ec50);
    }
}
}   // namespace f4m_1427acf10

// @f4 0x1427acf50
// BSPrecomputedVisibility::KillSDM   bsprecomputedvisibility.cpp:2093
namespace f4m_1427acf60 {
extern void* DAT_1458d0aa8;
void BSPrecomputedVisibility_MultiCellVisibilityData_dtor(void*);
void BSPrecomputedVisibility_DoorStateData_ClearData();
void BSPrecomputedVisibility_BSVisDB_KillSDM();

void BSPrecomputedVisibility_KillSDM()
{
    BSPrecomputedVisibility_DoorStateData_ClearData();
    if (DAT_1458d0aa8 != 0)
    {
        BSPrecomputedVisibility_MultiCellVisibilityData_dtor(DAT_1458d0aa8);
        DAT_1458d0aa8 = 0;
    }
    BSPrecomputedVisibility_BSVisDB_KillSDM();
}
}   // namespace f4m_1427acf60

// @f4 0x1427acf90
// BSPrecomputedVisibility::CellVisibilityData::CellVisibilityData   bsprecomputedvisibility.cpp:701
namespace f4m_1427acfa0 {
struct Object_1427acfa0 {
    uint32_t kind;  // 00
    void* data;     // 08
};

// Initializes to kind 0 with no data.
Object_1427acfa0* BSPrecomputedVisibility_CellVisibilityData_ctor(Object_1427acfa0* object)
{
    object->kind = 0;
    object->data = 0;
    return object;
}
}   // namespace f4m_1427acfa0

// @f4 0x1427acfb0
// BSPrecomputedVisibility::CellVisibilityData::CellVisibilityData   bsprecomputedvisibility.cpp:708
namespace f4m_1427acfc0 {
struct Object_1427acfc0 {
    uint32_t kind;  // 00
    void* data;     // 08
};

// Initializes to kind 0 with the given data.
Object_1427acfc0* BSPrecomputedVisibility_CellVisibilityData_ctor_2(Object_1427acfc0* object, void* data)
{
    object->kind = 0;
    object->data = data;
    return object;
}
}   // namespace f4m_1427acfc0

// @f4 0x1427acfd0
// BSPrecomputedVisibility::CellVisibilityData::~CellVisibilityData   bsprecomputedvisibility.cpp:713
namespace f4m_1427acfe0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct Object_1427acfe0 {
    char pad00[8];
    void* block;  // 08
};

// Frees the block at +8 on the engine heap and clears it.
void BSPrecomputedVisibility_CellVisibilityData_dtor(Object_1427acfe0* object)
{
    if (object->block) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object->block, true);
        object->block = 0;
    }
}
}   // namespace f4m_1427acfe0

// @f4 0x1427ad030
// BSPrecomputedVisibility::CellVisibilityData::ClearData   bsprecomputedvisibility.cpp:719
namespace f4m_1427ad040 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct Object_1427ad040 {
    char pad00[8];
    void* block;  // 08
};

// Frees the block at +8 on the engine heap and clears it.
void BSPrecomputedVisibility_CellVisibilityData_ClearData(Object_1427ad040* object)
{
    if (object->block) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object->block, true);
        object->block = 0;
    }
}
}   // namespace f4m_1427ad040

// @f4 0x1427ad090
// BSPrecomputedVisibility::CellVisibilityData::SetUmbraTome   bsprecomputedvisibility.cpp:732
namespace f4m_1427ad0a0 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);
unsigned int Umbra_Tome_getStatus(unsigned __int64);

unsigned char BSPrecomputedVisibility_CellVisibilityData_SetUmbraTome(Object* apThis, unsigned __int64 auiArg1)
{
	if (apThis->u8)
	{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)(apThis->u8), true);
	apThis->u8 = 0;
	}
	if (auiArg1)
	{
	apThis->u8 = auiArg1;
	unsigned int r2 = Umbra_Tome_getStatus(auiArg1);
	return !(unsigned int)r2;
	}
	return 0;
}
}   // namespace f4m_1427ad0a0

// @f4 0x1427ad330
// BSPrecomputedVisibility::TomeCollection::~TomeCollection   bsprecomputedvisibility.cpp:2114
namespace f4m_1427ad340 {
class MemoryManager;
void BSPrecomputedVisibility_TomeCollection_dtor(uint8_t *self);
class MemoryManager {
    friend void BSPrecomputedVisibility_TomeCollection_dtor(uint8_t *self);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) uint32_t etMemContextS;

void BSTArrayBase_dtor(uint8_t *);
void BSTArrayHeapAllocator_Deallocate(uint8_t *);
void BSTArrayHeapAllocator_dtor(uint8_t *);
void BSTArray_DestructItems(uint8_t *, uint32_t, uint32_t);
void Umbra_TomeCollection_dtor(uint8_t *);

void BSPrecomputedVisibility_TomeCollection_dtor(uint8_t *self)
{
    struct { uint32_t v; } w_v1;

    w_v1.v = etMemContextS;
    etMemContextS = 0x27;
    Umbra_TomeCollection_dtor(*(uint8_t **)(self + 8));
    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(*(uint8_t **)(self + 8)), true);
    etMemContextS = w_v1.v;
    if (*(int64_t *)(self + 0x10) != 0) {
        BSTArray_DestructItems((uint8_t *)(self + 0x10),0,*(uint32_t *)(self + 0x20));
        BSTArrayHeapAllocator_Deallocate((uint8_t *)(self + 0x10));
        *(uint32_t *)(self + 0x20) = 0;
    }
    BSTArrayBase_dtor((uint8_t *)(self + 0x20));
    BSTArrayHeapAllocator_dtor((uint8_t *)(self + 0x10));
    return;
}
}   // namespace f4m_1427ad340

// @f4 0x1427ad480
// BSPrecomputedVisibility::TomeCollection::UsesCellVisibilityData   bsprecomputedvisibility.cpp:2133
namespace f4m_1427ad490 {
// src: PC_PDB_2019 0x1427ad490
// The engine keeps the marker of the build pass that is running in a
// thread-local word; queries bump it while they touch the tables.
extern __declspec(thread) uint32_t etMemContextS;

// One entry of the precomputed cell visibility table: the cell id sits after
// a pair of bookkeeping words the collection fills in for the Umbra query.
struct CellVisibilityDataRecord
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t cellID;
    uint32_t unk0C;
};

// Holds the build marker for the length of one query and restores it after.
class ScopedBuildMarker
{
public:
    ScopedBuildMarker() : m_saved(etMemContextS) { etMemContextS = 0x27; }
    ~ScopedBuildMarker() { etMemContextS = m_saved; }

    uint32_t m_saved;
};

class BSPrecomputedVisibility
{
public:
    class TomeCollection
    {
    public:
        bool UsesCellVisibilityData(uint32_t aCellID) const;

        uint32_t refCount;                       // 0x00
        void* pUmbraTomeCollection;              // 0x08
        BSTArrayHeapAllocator dataAllocator;     // 0x10
        BSTArrayBase dataSize;                   // 0x20
        uint32_t eBuildResult;                   // 0x28
    };
};

bool BSPrecomputedVisibility::TomeCollection::UsesCellVisibilityData(uint32_t aCellID) const
{
    ScopedBuildMarker marker;

    // Walk the stored records; the search starts on an empty range so that a
    // collection without records never enters the loop.
    const CellVisibilityDataRecord* pEnd = NULL;
    const CellVisibilityDataRecord* pRecord = pEnd;
    if (dataSize.size)
    {
        pRecord = reinterpret_cast<const CellVisibilityDataRecord*>(dataAllocator.data);
        pEnd = pRecord + dataSize.size;
    }
    bool bFound = false;
    for (; pRecord != pEnd; ++pRecord)
    {
        if (pRecord->cellID == aCellID)
        {
            bFound = true;
            break;
        }
    }
    return bFound;
}
}   // namespace f4m_1427ad490

// @f4 0x1427adbe0
// BSPrecomputedVisibility::MultiCellVisibilityData::~MultiCellVisibilityData   bsprecomputedvisibility.cpp:1197
namespace f4m_1427adbf0 {
// src: PC_PDB_2019 0x1427adbf0 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_1458d0aa8;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
extern "C" __declspec(dllimport) void __stdcall CloseHandle(uint64_t);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(uint8_t*);
void MemoryManager_Deallocate(uint8_t*, uint8_t*, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);
void BSTArrayBase_dtor(uint8_t*);
void BSTArrayHeapAllocator_Deallocate(uint8_t*);
void BSTArrayHeapAllocator_dtor(uint8_t*);
void BSJobs_JobList_dtor(uint8_t*);
void BSPrecomputedVisibility_TomeCollection_dtor(uint8_t*);
void BSPrecomputedVisibility_MultiCellVisibilityData_ClearAllData(uint8_t*);
void BSTArray_dtor(uint8_t*);
void BSTScatterTableBase_dtor(uint8_t*);
void BSPrecomputedVisibility_BackgroundQuery_vector_deleting_destructor(uint64_t, uint32_t);
void BSPrecomputedVisibility_BackgroundShadowQuery_vector_deleting_destructor(uint64_t, uint32_t);
void BSTArray_DestructItems(uint8_t*, uint32_t, uint32_t);

void BSPrecomputedVisibility_MultiCellVisibilityData_dtor(uint64_t a0)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    uint64_t t5;
    int32_t r6;
    uint64_t t7;
    int32_t r8;
    uint64_t t9;
    int32_t r10;
    BSPrecomputedVisibility_MultiCellVisibilityData_ClearAllData((uint8_t*)a0);
    t0 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x48);
    if ((t0 != (uint64_t)0)) {
        BSJobs_JobList_dtor((uint8_t*)t0);
        if ((*(uint32_t*)DAT_1438cce00 != 2)) {
            MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, (uint8_t*)t0, false);
        v0 = t0;
    } else {
        v0 = (uint64_t)0;
    }
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x58);
    if ((t1 != (uint64_t)0)) {
        BSJobs_JobList_dtor((uint8_t*)t1);
        if ((*(uint32_t*)DAT_1438cce00 != 2)) {
            MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, (uint8_t*)t1, false);
        v1 = t1;
    } else {
        v1 = (uint64_t)0;
    }
    t2 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0xf0);
    if ((*(uint32_t*)DAT_1438cce00 != 2)) {
        MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, (uint8_t*)t2, false);
    t3 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0xf8);
    if ((*(uint32_t*)DAT_1438cce00 != 2)) {
        MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, (uint8_t*)t3, false);
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x108) != (uint64_t)0)) {
        BSPrecomputedVisibility_BackgroundQuery_vector_deleting_destructor(*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x108), 3);
    }
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x110) != (uint64_t)0)) {
        BSPrecomputedVisibility_BackgroundShadowQuery_vector_deleting_destructor(*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x110), 3);
    }
    t4 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x118);
    if ((*(uint32_t*)DAT_1438cce00 != 2)) {
        MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, (uint8_t*)t4, false);
    t5 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0xe8);
    if ((t5 != (uint64_t)0)) {
        r6 = _InterlockedDecrement((long*)(uint8_t*)t5);
        if ((r6 == 0)) {
            BSPrecomputedVisibility_TomeCollection_dtor((uint8_t*)t5);
            if ((*(uint32_t*)DAT_1438cce00 != 2)) {
                MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, (uint8_t*)t5, false);
        }
        v2 = t5;
    } else {
        v2 = (uint64_t)0;
    }
    t7 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0xe0);
    if ((t7 != (uint64_t)0)) {
        r8 = _InterlockedDecrement((long*)(uint8_t*)t7);
        if ((r8 == 0)) {
            BSPrecomputedVisibility_TomeCollection_dtor((uint8_t*)t7);
            if ((*(uint32_t*)DAT_1438cce00 != 2)) {
                MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, (uint8_t*)t7, false);
        }
        v3 = t7;
    } else {
        v3 = (uint64_t)0;
    }
    t9 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0xd0);
    if ((t9 != (uint64_t)0)) {
        r10 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t9 + 0x30));
        if ((r10 == 0)) {
            ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t9)))(t9, 1);
        }
    }
    BSTArray_dtor((uint8_t*)(a0 + (uint64_t)0xb8));
    BSTScatterTableBase_dtor((uint8_t*)(a0 + (uint64_t)0x90));
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x70) != (uint64_t)0)) {
        BSTArray_DestructItems((uint8_t*)(a0 + (uint64_t)0x70), 0, *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x80));
        BSTArrayHeapAllocator_Deallocate((uint8_t*)(a0 + (uint64_t)0x70));
        *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x80) = 0;
    }
    BSTArrayBase_dtor((uint8_t*)(a0 + (uint64_t)0x80));
    BSTArrayHeapAllocator_dtor((uint8_t*)(a0 + (uint64_t)0x70));
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x60) != (uint64_t)0)) {
        if ((*(uint32_t*)DAT_1438cce00 != 2)) {
            MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x60), true);
    }
    CloseHandle(*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x50));
    CloseHandle(*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x40));
    DeleteCriticalSection((uint8_t*)(a0 + (uint64_t)8));
    DAT_1458d0aa8 = (uint64_t)0;
}
}   // namespace f4m_1427adbf0

// @f4 0x1427adeb0
// BSPrecomputedVisibility::MultiCellVisibilityData::ClearCurrentVisibilityData   bsprecomputedvisibility.cpp:1210
namespace f4m_1427adec0 {
class MemoryManager {
public:
    void Deallocate(void* apMemory, bool abAligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    static MemoryManager& GetSingleton();
};

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

namespace BSJobs {
    class JobList {
    public:
        bool IsSubmitted() const;
        void BSJobs_JobList_Wait();   // Reset
    };
}

// A manual-reset event the worker threads signal.
class BSEventFlag {
public:
    void Wait() { WaitForSingleObjectEx(hEvent, INFINITE, FALSE); }

    HANDLE hEvent;
};

namespace BSPrecomputedVisibility {
    class TomeCollection {
    public:
        ~TomeCollection();

        volatile long uiRefCount;
    };

    class VisDB;

    // The functor the entry queue runs on each processed entry.
    struct ProcessEntryFunctor {
        VisDB* pDB;
    };

    class EntryQueue {
    public:
        void BSResource_EntryBucketQueue_Process(ProcessEntryFunctor& aFunctor);   // Process
    };

    class VisDB {
    public:
        void ProcessQueue()
        {
            ProcessEntryFunctor functor = { this };
            for (uint64_t i = 0; i < 32; ++i)
                kQueue.BSResource_EntryBucketQueue_Process(functor);
        }

        char pad0[0x2600];
        EntryQueue kQueue;
    };

    struct VisDBOwner {
        char pad0[0x100];
        VisDB kDB;
    };
}

extern BSPrecomputedVisibility::VisDBOwner* DAT_145975e20;

template <class T>
class BSTSmartPointer {
public:
    void reset()
    {
        T* p = ptr;
        if (p)
        {
            ptr = 0;
            if (_InterlockedDecrement(&p->uiRefCount) == 0)
            {
                p->~T();
                MemoryManager::GetSingleton().Deallocate(p, false);
            }
        }
    }

    T* ptr;
};

namespace BSPrecomputedVisibility {
    class MultiCellVisibilityData {
    public:
        enum QueryMode { QM_NONE = 0 };

        void ClearCurrentVisibilityData();

        char pad0[0x40];
        BSEventFlag QueryDoneEvent;                           // 40
        BSJobs::JobList* pQueryJobList;                       // 48
        char pad50[0xe0 - 0x50];
        BSTSmartPointer<TomeCollection> spUmbraTomeCollection; // e0
        char pade8[0x100 - 0xe8];
        QueryMode CurrentQueryMode;                           // 100
        char pad104[0x120 - 0x104];
    };
}

// src: PC_PDB_2019 0x1427adec0
void BSPrecomputedVisibility::MultiCellVisibilityData::ClearCurrentVisibilityData()
{
    CurrentQueryMode = QM_NONE;
    spUmbraTomeCollection.reset();
    DAT_145975e20->kDB.ProcessQueue();
    if (pQueryJobList && pQueryJobList->IsSubmitted())
    {
        QueryDoneEvent.Wait();
        pQueryJobList->BSJobs_JobList_Wait();
    }
}
}   // namespace f4m_1427adec0

// @f4 0x1427adfa0
// BSPrecomputedVisibility::MultiCellVisibilityData::ClearAllData   bsprecomputedvisibility.cpp:1223
namespace f4m_1427adfb0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x70];
    void* m70;
    uint8_t pad78[0x8];
    int m80;
    uint8_t pad84[0x10];
    int m94;
    void* m98;
    uint8_t pada0[0x10];
    void* mb0;
    void* mb8;
    uint8_t padc0[0x8];
    unsigned int mc8;
    uint8_t padcc[0x4];
    Object5* md0;
    uint8_t padd8[0x8];
    Object6* me0;
    Object7* me8;
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8;
};

struct Object3
{
    Object4* m0;
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object5
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30;
};

struct Object6
{
    int m0;
};

struct Object7
{
    int m0;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern "C" void* MemoryManager_Deallocate(void*, void*, int);
extern "C" void* MemoryManager_UpdateInitState(void*, void*);
extern "C" void* BSTArrayHeapAllocator_Deallocate(void*);
extern "C" void* BSPrecomputedVisibility_TomeCollection_dtor(void*);
extern "C" void* BSTArray_DestructItems(void*, int, int);
extern "C" void* BSTScatterTableKernel_NoOpFunctor(void*, void*);

void BSPrecomputedVisibility_MultiCellVisibilityData_ClearAllData(Object* apArg1)
{
    if (apArg1->m70 != 0)
    {
        BSTArray_DestructItems(&apArg1->m70, 0, apArg1->m80);
        BSTArrayHeapAllocator_Deallocate(&apArg1->m70);
        (&apArg1->m80)[0] = 0;
    }
    void* value12 = apArg1->mb0;
    if (value12 != 0)
    {
        int value3 = apArg1->m94;
        Object2* cur = (Object2*)value12;
        int count = value3;
        while (count != 0)
        {
            count = count - 1;
            if (cur->m8 != 0)
            {
                BSTScatterTableKernel_NoOpFunctor(cur, cur);
                (&cur->m8)[0] = 0;
            }
            cur = (Object2*)((uint8_t*)cur + 0x10);
        }
        void* value10 = apArg1->mb0;
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, value10, 0);
        (&apArg1->mb0)[0] = 0;
    }
    (&apArg1->m94)[0] = 0;
    (&apArg1->m98)[0] = 0;
    Object3* value21 = (Object3*)apArg1->mb8;
    if (value21 != 0)
    {
        if (apArg1->mc8 != 0)
        {
            void* value13 = value21;
            uint64_t value14 = (uint64_t)apArg1->mc8;
            uint64_t cur3 = value14;
            Object3* cur4 = (Object3*)value13;
            while (cur3 != 0)
            {
                if (cur4->m0 != 0)
                {
                    Object4* value17 = cur4->m0;
                    if (_InterlockedDecrement((long*)&cur4->m0->m8) == 0)
                    {
                        value17->vf1();
                    }
                }
                cur4 = (Object3*)((uint8_t*)cur4 + 0x10);
                cur3--;
            }
        }
        BSTArrayHeapAllocator_Deallocate(&apArg1->mb8);
        (&apArg1->mc8)[0] = 0;
    }
    if (apArg1->md0 != 0)
    {
        Object5* value22 = apArg1->md0;
        (&apArg1->md0)[0] = 0;
        if (_InterlockedDecrement((long*)&value22->m30) == 0)
        {
            value22->vf0(1);
        }
    }
    void* value28 = apArg1->me0;
    if (value28 != 0)
    {
        Object6* value24 = (Object6*)value28;
        (&apArg1->me0)[0] = 0;
        if (_InterlockedDecrement((long*)&value24->m0) == 0)
        {
            BSPrecomputedVisibility_TomeCollection_dtor(value24);
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, value24, 0);
        }
    }
    void* value33 = apArg1->me8;
    if (value33 != 0)
    {
        Object7* value29 = (Object7*)value33;
        (&apArg1->me8)[0] = 0;
        long count3 = _InterlockedDecrement((long*)&value29->m0);
        if (count3 == 0)
        {
            BSPrecomputedVisibility_TomeCollection_dtor(value29);
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, value29, 0);
        }
    }
}
}   // namespace f4m_1427adfb0

// @f4 0x1427ae2c0
// BSPrecomputedVisibility::MultiCellVisibilityData::GetQueryLaunched   bsprecomputedvisibility.cpp:1113
namespace f4m_1427ae2d0 {
struct FUN_1427ae2d0_Object;
bool BSJobs_JobList_IsSubmitted(FUN_1427ae2d0_Object* object);

// Reasoned: BSJobs_JobList_IsSubmitted of the object at 0x48, or false.
struct FUN_1427ae2d0_Owner
{
    bool BSPrecomputedVisibility_MultiCellVisibilityData_GetQueryLaunched() const;

    uint8_t               unk00[0x48];
    FUN_1427ae2d0_Object* object; // 0x48
};

bool FUN_1427ae2d0_Owner::BSPrecomputedVisibility_MultiCellVisibilityData_GetQueryLaunched() const
{
    return object ? BSJobs_JobList_IsSubmitted(object) : false;
}
}   // namespace f4m_1427ae2d0

// @f4 0x1427af3b0
// BSPrecomputedVisibility::MultiCellVisibilityData::IsDynamicObject   bsprecomputedvisibility.cpp:2044
namespace f4m_1427af3c0 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_1427af3c0 { uint64_t key; Entry_1427af3c0* next; };

struct Table_1427af3c0 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_1427af3c0* sentinel;
    uint8_t pad18[0x8];
    Entry_1427af3c0* entries;

    __forceinline Entry_1427af3c0* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_1427af3c0* result = 0;
        if (entries) {
            Entry_1427af3c0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_1427af3c0 {
    uint8_t pad0[0x90];
    Table_1427af3c0 table;
};

// src: reasoned name (hash-table membership test)
bool ScatterSetContains_1427af3c0(Owner_1427af3c0* table, uint64_t key)
{
    return table->table.find(key) ? true : false;
}
}   // namespace f4m_1427af3c0

// @f4 0x1427afb80
// BSPrecomputedVisibility::MultiCellVisibilityData::Pause   bsprecomputedvisibility.cpp:1903
namespace f4m_1427afb90 {
struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);

class CriticalSectionGuard
{
public:
    explicit CriticalSectionGuard(CRITICAL_SECTION* section) : section(section)
    {
        EnterCriticalSection(section);
    }
    ~CriticalSectionGuard()
    {
        if (section)
            LeaveCriticalSection(section);
    }

private:
    CRITICAL_SECTION* section;
};

// src: reasoned name; sets a state flag while holding the object's critical section.
void SetSynchronizedStateFlag(void* state)
{
    CriticalSectionGuard guard(reinterpret_cast<CRITICAL_SECTION*>(
        static_cast<char*>(state) + 8));
    *reinterpret_cast<bool*>(static_cast<char*>(state) + 0x104) = true;
}
}   // namespace f4m_1427afb90

// @f4 0x1427afbc0
// BSPrecomputedVisibility::MultiCellVisibilityData::Resume   bsprecomputedvisibility.cpp:1911
namespace f4m_1427afbd0 {
struct Obj {
    char m_pad_0x0[0x104];
    unsigned char m_value;
};

void BSPrecomputedVisibility_MultiCellVisibilityData_Resume(Obj* self) { self->m_value = 0; }
}   // namespace f4m_1427afbd0

// @f4 0x1427afbd0
// BSPrecomputedVisibility::MultiCellVisibilityData::IsCellVisibilityActive   bsprecomputedvisibility.cpp:1919
namespace f4m_1427afbe0 {
struct Object;
struct Type1_70;

struct Object
{
	char pad00[0x70];
	Type1_70* p70;
	char pad78[0x8];
	unsigned int u80;
	char pad84[0x5c];
	unsigned __int64 ue0;
};

struct Type1_70
{
	char pad00[0x8];
	unsigned int u8;
};

unsigned char BSPrecomputedVisibility_TomeCollection_UsesCellVisibilityData(unsigned __int64);

unsigned char BSPrecomputedVisibility_MultiCellVisibilityData_IsCellVisibilityActive(Object* apThis, unsigned int auiArg1)
{
	unsigned __int64 v0 = apThis->ue0;
	if (v0)
	{
	return BSPrecomputedVisibility_TomeCollection_UsesCellVisibilityData(v0);

	}
	if (apThis->u80 == 1)
	{
	return apThis->p70->u8 == (unsigned int)auiArg1;
	}
	return 0;
}
}   // namespace f4m_1427afbe0

// @f4 0x1427afc10
// BSPrecomputedVisibility::MultiCellVisibilityData::ExecuteDynamicObjectQuery   bsprecomputedvisibility.cpp:1362
namespace f4m_1427afc20 {
void BSPrecomputedVisibility_ExecuteDynamicObjectQueryImpl(void* object, void* context, void* source, uint8_t firstFlag, uint8_t secondFlag, uint64_t value, uint64_t count);

void BSPrecomputedVisibility_MultiCellVisibilityData_ExecuteDynamicObjectQuery(void* userData, void* object, void* context, void* source, uint8_t firstFlag, uint8_t secondFlag, uint64_t value, uint64_t count)
{
    BSPrecomputedVisibility_ExecuteDynamicObjectQueryImpl(object, context, source, firstFlag, secondFlag, value, count);
}
}   // namespace f4m_1427afc20

// @f4 0x1427afc60
// BSPrecomputedVisibility::MultiCellVisibilityData::ExecuteDynamicObjectQuery   bsprecomputedvisibility.cpp:1378
namespace f4m_1427afc70 {
void BSPrecomputedVisibility_ExecuteDynamicObjectQueryImpl_2(void* object, void* context, void* source, uint8_t firstFlag, uint8_t secondFlag, uint64_t value, uint64_t count);

void BSPrecomputedVisibility_MultiCellVisibilityData_ExecuteDynamicObjectQuery_2(void* userData, void* object, void* context, void* source, uint8_t firstFlag, uint8_t secondFlag, uint64_t value, uint64_t count)
{
    BSPrecomputedVisibility_ExecuteDynamicObjectQueryImpl_2(object, context, source, firstFlag, secondFlag, value, count);
}
}   // namespace f4m_1427afc70

// @f4 0x1427afcb0
// BSPrecomputedVisibility::MultiCellVisibilityData::ExecuteDynamicObjectQuery   bsprecomputedvisibility.cpp:1394
namespace f4m_1427afcc0 {
void BSPrecomputedVisibility_ExecuteDynamicObjectQueryImpl_3(void* object, void* context, void* source, uint8_t firstFlag, uint8_t secondFlag, uint64_t value, uint64_t count);

void BSPrecomputedVisibility_MultiCellVisibilityData_ExecuteDynamicObjectQuery_3(void* userData, void* object, void* context, void* source, uint8_t firstFlag, uint8_t secondFlag, uint64_t value, uint64_t count)
{
    BSPrecomputedVisibility_ExecuteDynamicObjectQueryImpl_3(object, context, source, firstFlag, secondFlag, value, count);
}
}   // namespace f4m_1427afcc0

// @f4 0x1427afd00
// BSPrecomputedVisibility::MultiCellVisibilityData::ExecuteDynamicObjectQuery   bsprecomputedvisibility.cpp:1410
namespace f4m_1427afd10 {
struct NiAVObject;
struct VisibilityQuery;
struct VisibilityContext;
struct VisibilityBounds;
struct VisibilityResult;

bool BSPrecomputedVisibility_ExecuteDynamicObjectQueryImpl_4(NiAVObject* object, VisibilityQuery* query, VisibilityContext* context,
                   bool updateFlags, bool updateChildren, const VisibilityBounds* bounds, VisibilityResult* result);

bool BSPrecomputedVisibility_MultiCellVisibilityData_ExecuteDynamicObjectQuery_4(void*, NiAVObject* object, VisibilityQuery* query, VisibilityContext* context,
                   bool updateFlags, bool updateChildren, const VisibilityBounds* bounds, VisibilityResult* result)
{
    return BSPrecomputedVisibility_ExecuteDynamicObjectQueryImpl_4(object, query, context, updateFlags, updateChildren, bounds, result);
}
}   // namespace f4m_1427afd10

// @f4 0x1427afd50
// BSPrecomputedVisibility::MultiCellVisibilityData::DoDynamicObjectQuery_OcclusionBuffer   bsprecomputedvisibility.cpp:1423
namespace f4m_1427afd60 {
struct Object;

struct Member88_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x88];
	Member88_Object k88;
};

unsigned char BSDynamicObjectQueryManager_QEnabled();
void BSDynamicObjectQueryManager_ExecuteQuery_OcclusionBuffer(void*, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64, unsigned __int64);
void BSPrecomputedVisibility_MultiCellVisibilityData_DoDynamicObjectQuery(Object*, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64, unsigned __int64);

void BSPrecomputedVisibility_MultiCellVisibilityData_DoDynamicObjectQuery_OcclusionBuffer(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5)
{
	unsigned char r0 = BSDynamicObjectQueryManager_QEnabled();
	if ((unsigned char)r0)
	{
	BSDynamicObjectQueryManager_ExecuteQuery_OcclusionBuffer(&apThis->k88, auiArg1, auiArg2, (unsigned char)((unsigned char)auiArg3), auiArg4, auiArg5);
	}
	else
	{
	BSPrecomputedVisibility_MultiCellVisibilityData_DoDynamicObjectQuery(apThis, auiArg1, auiArg2, (unsigned char)((unsigned char)auiArg3), auiArg4, auiArg5);
	}
}
}   // namespace f4m_1427afd60

// @f4 0x1427afdd0
// BSPrecomputedVisibility::MultiCellVisibilityData::DoDynamicObjectQuery_ShadowCullerExt   bsprecomputedvisibility.cpp:1443
namespace f4m_1427afde0 {
struct Object;

struct Member88_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x88];
	Member88_Object k88;
};

unsigned char BSDynamicObjectQueryManager_QEnabled();
void BSDynamicObjectQueryManager_ExecuteQuery_ShadowCullerExt(void*, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64, unsigned __int64);
void BSPrecomputedVisibility_MultiCellVisibilityData_DoDynamicObjectQuery_2(Object*, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64, unsigned __int64);

void BSPrecomputedVisibility_MultiCellVisibilityData_DoDynamicObjectQuery_ShadowCullerExt(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5)
{
	unsigned char r0 = BSDynamicObjectQueryManager_QEnabled();
	if ((unsigned char)r0)
	{
	BSDynamicObjectQueryManager_ExecuteQuery_ShadowCullerExt(&apThis->k88, auiArg1, auiArg2, (unsigned char)((unsigned char)auiArg3), auiArg4, auiArg5);
	}
	else
	{
	BSPrecomputedVisibility_MultiCellVisibilityData_DoDynamicObjectQuery_2(apThis, auiArg1, auiArg2, (unsigned char)((unsigned char)auiArg3), auiArg4, auiArg5);
	}
}
}   // namespace f4m_1427afde0

// @f4 0x1427afe50
// BSPrecomputedVisibility::MultiCellVisibilityData::LaunchQueryFn   bsprecomputedvisibility.cpp:1093
namespace f4m_1427afe60 {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSPrecomputedVisibility_BackgroundQuery_Query();

void BSPrecomputedVisibility_MultiCellVisibilityData_LaunchQueryFn(void)
{
    BSPrecomputedVisibility_BackgroundQuery_Query();
    return;
}
}   // namespace f4m_1427afe60

// @f4 0x1427afe60
// BSPrecomputedVisibility::MultiCellVisibilityData::LaunchShadowQueryFn   bsprecomputedvisibility.cpp:1102
namespace f4m_1427afe70 {
extern "C" void Umbra_QueryExt_queryStaticShadowCasters(void* self, void* a2, void* a3, uint32_t a4, uint32_t a5, uint32_t a6, uint64_t a7);

extern "C" void BSPrecomputedVisibility_MultiCellVisibilityData_LaunchShadowQueryFn(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint32_t v = *reinterpret_cast<uint32_t*>(p + 0x19034);
    void* q = *reinterpret_cast<void**>(p + 0x19000);
    Umbra_QueryExt_queryStaticShadowCasters(self, q, p + 0x19008, 0, v, 5, 0);
}
}   // namespace f4m_1427afe70

// @f4 0x1427afea0
// BSPrecomputedVisibility::MultiCellVisibilityData::SubmitTomeCollectionBuildJob   bsprecomputedvisibility.cpp:2004
namespace f4m_1427afeb0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();

static __forceinline MemoryManager* GetMemoryManager() throw() {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self) throw();  // BSTArrayHeapAllocator::BSTArrayHeapAllocator
extern void BSTArrayBase_ctor(BSTArrayBase* self) throw();           // BSTArrayBase::BSTArrayBase
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& arFunctor, uint32_t auiAllocSize,
                          uint32_t auiNewAllocSize, uint32_t auiElemSize) throw();  // BSTArrayBase::SetAllocSize

template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() throw() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    void SetAllocSize(uint32_t auiNewAllocSize) throw() {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        BSTArrayBase_SetAllocSize(&base, functor, allocator.capacity, auiNewAllocSize, sizeof(T));
    }
    uint32_t GetSize() const throw() { return base.size; }
    template <class U, class A>
    bool CopyTo(BSTArray<U, A>& arDestArray) const throw();

    Allocator allocator;
    BSTArrayBase base;
};

enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_3 = 3 };
enum BS_TASK_STATE : long { TASK_QUEUED = 0, TASK_FINISHED = 5 };

class IOTask {
public:
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable) throw();
    virtual ~IOTask();
    virtual void Unk08();
    virtual void DoTask();
    union {
        unsigned __int64 iKey;
        char cKeyBytes[8];
    };
    IOTask *pLeft, *pRight, **ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile long iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
    void IncRefCount() throw() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount() throw() {
        unsigned int uiCount = _InterlockedDecrement(&iRefCount);
        if (uiCount == 0)
            delete this;
    }
    void Run() throw() { DoTask(); }
};

class IOManager {
public:
    bool AddTask(IOTask* apTask) throw();
};
extern IOManager* pIOManager;

template <class T> class NiPointer {
public:
    NiPointer& operator=(T* apObject) throw() {
        T* pOld = pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const throw() { return pObject; }
    operator T*() const throw() { return pObject; }
    T* pObject;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() throw() : pObject(0) {}
    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs) throw();
    T* pObject;
};

namespace BSPrecomputedVisibility {
class TomeCollection;
struct CellVisibilityDataRecord {
    void* pCell;
    void* pData;
};

class MultiCellVisibilityData {
public:
    class TomeCollectionBuildTask : public IOTask {
    public:
        static void* operator new(size_t aSize) throw() { return GetMemoryManager()->Allocate(aSize, 0, false); }
        static void operator delete(void*) throw() {}
        TomeCollectionBuildTask() throw() : IOTask(IO_TASK_PRIORITY_3, false) {}
        virtual ~TomeCollectionBuildTask();
        virtual void DoTask();

        BSTSmartPointer<TomeCollection, BSTSmartPointerIntrusiveRefCount> spResultCollection;
        BSTSmartPointer<TomeCollection, BSTSmartPointerIntrusiveRefCount> spCollection;
        BSTArray<CellVisibilityDataRecord, BSTArrayHeapAllocator> CellVisibilityDataA;
    };

private:
    void SubmitTomeCollectionBuildJob(bool aBuildImmediately);

    char pad00[0x70];
    BSTArray<CellVisibilityDataRecord, BSTArrayHeapAllocator> ActiveCellVisibilityDataA;
    char pad88[0xd0 - 0x88];
    NiPointer<TomeCollectionBuildTask> spTomeCollectionBuildTask;
    const void* pSingleCellUmbraTome;
    BSTSmartPointer<TomeCollection, BSTSmartPointerIntrusiveRefCount> spUmbraTomeCollection;
};

// src: PC_PDB_2019 0x1427afeb0
void MultiCellVisibilityData::SubmitTomeCollectionBuildJob(bool aBuildImmediately)
{
    if (ActiveCellVisibilityDataA.GetSize() > 0) {
        spTomeCollectionBuildTask = new TomeCollectionBuildTask();
        spTomeCollectionBuildTask->cKeyBytes[7] = 0;
        spTomeCollectionBuildTask->spCollection = spUmbraTomeCollection;
        spTomeCollectionBuildTask->CellVisibilityDataA.SetAllocSize(ActiveCellVisibilityDataA.GetSize());
        ActiveCellVisibilityDataA.CopyTo(spTomeCollectionBuildTask->CellVisibilityDataA);
        if (!aBuildImmediately) {
            pIOManager->AddTask(spTomeCollectionBuildTask);
        } else {
            spTomeCollectionBuildTask->Run();
            spTomeCollectionBuildTask->eState = TASK_FINISHED;
        }
    }
}
}
}   // namespace f4m_1427afeb0

// @f4 0x1427b0280
// BSPrecomputedVisibility::MultiCellVisibilityData::TomeCollectionBuildTask::Finish   bsprecomputedvisibility.cpp:2191
namespace f4m_1427b0290 {
// Does nothing (an empty override or callback).
void MultiCellVisibilityData_TomeCollectionBuildTask_Finish()
{
}
}   // namespace f4m_1427b0290

// @f4 0x1427b0290
// BSPrecomputedVisibility::MultiCellVisibilityData::TomeCollectionBuildTask::GenerateKey   bsprecomputedvisibility.cpp:2186
namespace f4m_1427b02a0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern "C" long volatile IOTask_iStaticCounter;
extern "C" long volatile IOTask_iStaticOffset;

enum BS_TASK_STATE : int;

class IOTask {
public:
    virtual void GenerateKey_1427b02a0();

protected:
    union {
        uint64_t iKey;
        struct {
            uint16_t sequence;
            uint16_t serialLow;
            uint16_t serialHigh;
            uint8_t type;
            uint8_t priority;
        } keyFields;
    };
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};

class CellLoaderTask : public IOTask {
public:
    void GenerateKey_1427b02a0() override;
};

// src: PC_PDB_2019 0x1427b02a0
void CellLoaderTask::GenerateKey_1427b02a0()
{
    const unsigned int sequence = _InterlockedIncrement(&IOTask_iStaticCounter);
    const unsigned char priority = keyFields.priority;
    const unsigned int serial = _InterlockedIncrement(&IOTask_iStaticOffset);
    iKey = (int64_t(serial) << 16) + (uint64_t(priority) << 56) + static_cast<unsigned short>(sequence);
}
}   // namespace f4m_1427b02a0

// @f4 0x1427b02d0
// BSPrecomputedVisibility::EnableCameraBufferZone   bsprecomputedvisibility.cpp:657
namespace f4m_1427b02e0 {
// mov byte ptr [rip -> BSPrecomputedVisibility_bUseCameraBufferZone], cl. // src: reasoned name

extern "C" { extern unsigned char BSPrecomputedVisibility_bUseCameraBufferZone; }

void BSPrecomputedVisibility_EnableCameraBufferZone(char v)
{
    BSPrecomputedVisibility_bUseCameraBufferZone = v;
}
}   // namespace f4m_1427b02e0

// @f4 0x1427b02e0
// BSPrecomputedVisibility::EnableCameraZShift   bsprecomputedvisibility.cpp:664
namespace f4m_1427b02f0 {
// mov byte ptr [rip -> BSPrecomputedVisibility_bUseCameraZShift], cl. // src: reasoned name

extern "C" { extern unsigned char BSPrecomputedVisibility_bUseCameraZShift; }

void BSPrecomputedVisibility_EnableCameraZShift(char v)
{
    BSPrecomputedVisibility_bUseCameraZShift = v;
}
}   // namespace f4m_1427b02f0

// @f4 0x1427b02f0
// BSPrecomputedVisibility::QDefaultAccurateOcclusionThreshold   bsprecomputedvisibility.cpp:670
namespace f4m_1427b0300 {
extern float DAT_1438c41e8;

float BSPrecomputedVisibility_QDefaultAccurateOcclusionThreshold()
{
    return DAT_1438c41e8;
}
}   // namespace f4m_1427b0300

// @f4 0x1427b0300
// BSPrecomputedVisibility::SetAccurateOcclusionThreshold   bsprecomputedvisibility.cpp:677
namespace f4m_1427b0310 {
extern float BSPrecomputedVisibility_fAccurateOcclusionThreshold;

void BSPrecomputedVisibility_SetAccurateOcclusionThreshold(float value)
{
    BSPrecomputedVisibility_fAccurateOcclusionThreshold = value;
}
}   // namespace f4m_1427b0310

// @f4 0x1427b0310
// BSPrecomputedVisibility::DoorStateData::SetDoorIDOpen   bsprecomputedvisibility.cpp:818
namespace f4m_1427b0320 {
struct FormIdEntry {
  unsigned id;
  FormIdEntry *next;
  void set(unsigned value, FormIdEntry *following) {
    id = value;
    next = following;
  }
};
extern void BSCRC32_GenerateCRC_2(unsigned *result, unsigned id, unsigned seed);
struct FormIdSet {
  unsigned state, capacity, freeCount, lastFree;
  FormIdEntry *end;
  void *allocator;
  FormIdEntry *entries;
  void BSTScatterTableBase_Rehash();
  static unsigned hash(unsigned id) {
    unsigned result;
    BSCRC32_GenerateCRC_2(&result, id, 0);
    return result;
  }
  FormIdEntry *getFree(FormIdEntry *table, unsigned mask) {
    FormIdEntry *slot = 0;
    unsigned remaining = freeCount;
    if (!remaining)
      return 0;
    while (!slot) {
      lastFree = (lastFree - 1) & mask;
      FormIdEntry *probe = table + lastFree;
      if (!probe->next)
        slot = probe;
    }
    --freeCount;
    return slot;
  }
};
extern FormIdSet DAT_1438c4200;
extern unsigned char BSPrecomputedVisibility_DoorStateData_bDoorStateChanged;

struct FormId {
  unsigned value;
};
void BSPrecomputedVisibility_DoorStateData_SetDoorIDOpen(FormId form, bool remove) {
  const unsigned id = (form.value & 0x00ffffff) | 0xfe000000;
  if (remove) {
    size_t keyHash = DAT_1438c4200.hash(id);
    bool removed = false;
    FormIdEntry *table = DAT_1438c4200.entries;
    if (table) {
      FormIdEntry *entry = table + ((DAT_1438c4200.capacity - 1) & keyHash);
      if (entry->next) {
        FormIdEntry *previous = 0;
        do {
          if (entry->id == id) {
            removed = true;
            FormIdEntry *following = entry->next;
            if (following == DAT_1438c4200.end) {
              if (previous)
                previous->next = DAT_1438c4200.end;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(*entry), following, sizeof(*following));
              following->next = 0;
            }
            ++DAT_1438c4200.freeCount;
            break;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != DAT_1438c4200.end);
      }
    }
    BSPrecomputedVisibility_DoorStateData_bDoorStateChanged |= static_cast<unsigned char>(removed);
  } else {
    size_t keyHash = FormIdSet::hash(id);
    int result = 0;
    for (;;) {
      FormIdEntry *table = DAT_1438c4200.entries;
      if (table) {
        const size_t mask = DAT_1438c4200.capacity - 1;
        FormIdEntry *bucket = table + (mask & keyHash);
        if (!bucket->next) {
          bucket->set(id, DAT_1438c4200.end);
          --DAT_1438c4200.freeCount;
          result = 1;
          break;
        }
        FormIdEntry *found = bucket;
        do {
          if (found->id == id) {
            result = -1;
            break;
          }
          found = found->next;
        } while (found != DAT_1438c4200.end);
        if (result)
          break;
        FormIdEntry *slot =
            DAT_1438c4200.getFree(table, DAT_1438c4200.capacity - 1);
        if (slot) {
          FormIdEntry *home = table + ((DAT_1438c4200.capacity - 1) &
                                       size_t(DAT_1438c4200.hash(bucket->id)));

          if (bucket == home) {
            slot->set(id, bucket->next);
            bucket->next = slot;
          } else {
            while (home->next != bucket)
              home = home->next;
            memcpy_s(slot, sizeof(*slot), bucket, sizeof(*bucket));
            home->next = slot;
            bucket->set(id, DAT_1438c4200.end);
          }

          result = 1;
          break;
        }
      }
      DAT_1438c4200.BSTScatterTableBase_Rehash();
    }
    BSPrecomputedVisibility_DoorStateData_bDoorStateChanged |= static_cast<unsigned char>(result == 1);
  }
}
}   // namespace f4m_1427b0320

// @f4 0x1427b05e0
// `anonymous namespace'::IsAABBVisible<Umbra::OcclusionBuffer>   bsprecomputedvisibility.cpp:126
namespace f4m_1427b05f0 {
int32_t Umbra_OcclusionBuffer_testAABBVisibility(void* a, void* b, void* c, void* d, void* e);

// True when Umbra_OcclusionBuffer_testAABBVisibility with two null trailing arguments returns non-zero.
bool IsAABBVisible_f(void* a, void* b, void* c)
{
    return Umbra_OcclusionBuffer_testAABBVisibility(a, b, c, 0, 0) != 0;
}
}   // namespace f4m_1427b05f0

// @f4 0x1427b0620
// BSPrecomputedVisibility::SetupUmbraCameraTransform   bsprecomputedvisibility.cpp:783
namespace f4m_1427b0630 {
class NiCollisionObject;
class NiExtraDataContainer;
class NiNode;
class NiTimeController;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

template <class T, class Owner>
class NiTFlags
{
public:
    T uiUnknown00;  // meaning unknown
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class NiFrustum
{
public:
    float fUnknown00;  // meaning unknown
    float fUnknown04;  // meaning unknown
    float fUnknown08;  // meaning unknown
    float fUnknown0C;  // meaning unknown
    float fUnknown10;  // meaning unknown
    float fUnknown14;  // meaning unknown
};

class NiCamera : public NiAVObject
{
public:
    float m_aafWorldToCam[4][4];  // World-to-camera matrix.
    NiFrustum m_kViewFrustum;
};

namespace Umbra
{
    enum MatrixFormat : int;

    class Matrix4x4
    {
    public:
        // Four columns of the camera matrix.
        float fUnknown00[4][4];  // meaning unknown
    };

    class Frustum
    {
    public:
        float fUnknown00;  // meaning unknown
        float fUnknown04;  // meaning unknown
        float fUnknown08;  // meaning unknown
        float fUnknown0C;  // meaning unknown
        float fUnknown10;  // meaning unknown
        float fUnknown14;  // meaning unknown
        int iUnknown18;  // meaning unknown
    };

    class CameraTransform
    {
    public:
        CameraTransform(const Matrix4x4&, const Frustum&, MatrixFormat);

        unsigned char m_mem[512];  // Camera transform storage.
    };
}

extern Umbra::CameraTransform& Umbra_CameraTransform_op_assign(Umbra::CameraTransform*, const Umbra::CameraTransform&);
extern float DAT_1438c41a0;
extern float DAT_1438c41b8;
extern bool BSPrecomputedVisibility_bUseCameraBufferZone;
extern bool BSPrecomputedVisibility_bUseCameraZShift;

namespace BSPrecomputedVisibility
{
    // src: PC_PDB_2019 0x1427b0630
    void SetupUmbraCameraTransform(NiCamera* apCamera, Umbra::CameraTransform& arOUTUmbraCameraTransform)
    {
        const NiFrustum& rViewFrustum = apCamera->m_kViewFrustum;
        const NiTransform& rWorld = apCamera->m_kWorld;
        float fNear = rViewFrustum.fUnknown10;
        if (BSPrecomputedVisibility_bUseCameraBufferZone)
            fNear += DAT_1438c41a0;
        Umbra::Frustum frust = {
            fNear * rViewFrustum.fUnknown00, fNear * rViewFrustum.fUnknown04,
            fNear * rViewFrustum.fUnknown08, fNear * rViewFrustum.fUnknown0C,
            fNear, rViewFrustum.fUnknown14, 0
        };
        const NiPoint4* pEntry = rWorld.m_Rotate.m_pEntry;
        const NiPoint3 entry0 = {pEntry[0].v.x, pEntry[0].v.y, pEntry[0].v.z};  // Q14: Preserve grouped rotation loads.
        const NiPoint3 entry1 = {pEntry[1].v.x, pEntry[1].v.y, pEntry[1].v.z};  // Q14: Preserve grouped rotation loads.
        const NiPoint3 entry2 = {pEntry[2].v.x, pEntry[2].v.y, pEntry[2].v.z};  // Q14: Preserve grouped rotation loads.
        // Umbra uses the camera basis in reverse order and keeps the world translation.
        Umbra::Matrix4x4 cameraToWorld = {{
            {entry2.x, entry2.y, entry2.z, 0.0f},
            {entry1.x, entry1.y, entry1.z, 0.0f},
            {entry0.x, entry0.y, entry0.z, 0.0f},
            {rWorld.m_Translate.x, rWorld.m_Translate.y, rWorld.m_Translate.z, 1.0f},
        }};
        if (BSPrecomputedVisibility_bUseCameraZShift)
            cameraToWorld.fUnknown00[3][2] -= DAT_1438c41b8;

        // The constructor takes the matrix format for column-major storage.
        Umbra_CameraTransform_op_assign(&arOUTUmbraCameraTransform,
                     Umbra::CameraTransform(cameraToWorld, frust, static_cast<Umbra::MatrixFormat>(0)));
    }
}
}   // namespace f4m_1427b0630

// @f4 0x1427b07f0
// BSPrecomputedVisibility::DoorStateData::IsDoorIDOpen   bsprecomputedvisibility.cpp:829
namespace f4m_1427b0800 {
struct FormEntry {
    uint32_t key;
    uint32_t unk04;
    FormEntry* next;
};

extern FormEntry* DAT_1438c4220;
extern uint32_t DAT_1438c4204;
extern FormEntry* DAT_1438c4210;

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

bool BSPrecomputedVisibility_DoorStateData_IsDoorIDOpen(uint32_t formId)
{
    uint32_t key = (formId & 0xffffff) | 0xfe000000;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    FormEntry* found = 0;
    FormEntry* table = DAT_1438c4220;
    if (table) {
        FormEntry* e = table + ((DAT_1438c4204 - 1) & hash);
        if (e && e->next) {
            FormEntry* sentinel = DAT_1438c4210;
            do {
                if (e->key == key) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != sentinel);
        }
    }
    return found == 0;
}
}   // namespace f4m_1427b0800

// @f4 0x1427b08c0
// BSPrecomputedVisibility::DoorStateData::ClearData   bsprecomputedvisibility.cpp:853
namespace f4m_1427b08d0 {
// The memory manager's deallocation entry.  src: symbol
// (?Deallocate@MemoryManager@@QEAAXPEAX_N@Z)
extern "C" void MemoryManager_Deallocate(void* manager, void* memory, bool flag);

// Reads the pointer the gate vector holds.  src: symbol
// (?getPtr@GateStateVector@Umbra@@QEBAPEAXXZ)
extern "C" void* Umbra_GateStateVector_getPtr(void* stateVector);

// Initialises the memory manager once.  src: reasoned name
extern "C" void MemoryManager_UpdateInitState(void* manager, uint32_t* state);

// The memory manager and its initialisation guard.  src: reasoned name
extern "C" uint8_t DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

// The Umbra gate-state vector and the gate count that goes with it.
// src: symbol (Umbra::GateStateVector)
extern "C" void* BSPrecomputedVisibility_DoorStateData_pDoors;
extern "C" uint32_t BSPrecomputedVisibility_DoorStateData_uiDoorCount;

// Releases the Umbra gate-state vector and its storage.  src: reasoned name
void BSPrecomputedVisibility_DoorStateData_ClearData(void)
{
    if (BSPrecomputedVisibility_DoorStateData_pDoors != NULL) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

        void* gates = Umbra_GateStateVector_getPtr(BSPrecomputedVisibility_DoorStateData_pDoors);
        MemoryManager_Deallocate(DAT_1438cc980, gates, true);

        void* storage = BSPrecomputedVisibility_DoorStateData_pDoors;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

        MemoryManager_Deallocate(DAT_1438cc980, storage, false);

        BSPrecomputedVisibility_DoorStateData_pDoors = NULL;
        BSPrecomputedVisibility_DoorStateData_uiDoorCount = 0;
    }
}
}   // namespace f4m_1427b08d0

// @f4 0x1427b09c0
// <lambda_bc86ad17102754f0a20ffcfb4a56a18a>::operator()   bsprecomputedvisibility.cpp:1464
namespace f4m_1427b09d0 {
struct Object {
    uint8_t pad0[0x108];
    uint64_t flags;
};

struct Closure {
    void** a;
    void** b;
    uint8_t* c;
    void** d;
    void** e;
};

extern "C" bool GatherVisible3D_Recursive(void* a, Object* obj, void* b, uint8_t flag, void* d, void* e);
extern "C" void BSPreCulledObjects_TrackVisibility(Object* obj);

int lambda_bc86ad17_op_call(Closure* self, Object* obj)
{
    void* e = *self->e;
    void* d = *self->d;
    uint8_t flag = *self->c;
    void* b = *self->b;
    void* a = *self->a;
    bool result = GatherVisible3D_Recursive(a, obj, b, flag, d, e);
    if (flag)
    {
        if (result)
            obj->flags |= 0x40000000000ULL;
        else
            obj->flags &= 0xfffffbffffffffffULL;
    }
    if (result)
        BSPreCulledObjects_TrackVisibility(obj);
    return 1;
}
}   // namespace f4m_1427b09d0

// @f4 0x1427b0a90
// <lambda_e62ec2e0be05e037ef80c02dba90c5d0>::operator()   bsprecomputedvisibility.cpp:1464
namespace f4m_1427b0aa0 {
// src: reasoned
class NiAVObject { public: char pad[0x108]; unsigned __int64 flags; };
struct Lam {
    void** p0; void** p1; unsigned char* p2; void** p3; void** p4;
};
bool GatherVisible3D_Recursive_2(void* a, NiAVObject* obj, void* b, unsigned char c, void* d, void* e);
void BSPreCulledObjects_TrackVisibility(NiAVObject* obj);
int lambda_e62ec2e0_op_call(Lam* self, NiAVObject* obj)
{
    void* e = *self->p4;
    void* d = *self->p3;
    unsigned char b = *self->p2;
    void* p1 = *self->p1;
    void* p0 = *self->p0;
    bool r = GatherVisible3D_Recursive_2(p0, obj, p1, b, d, e);
    if (b) {
        if (r) {
            obj->flags |= 0x40000000000ULL;
        } else {
            obj->flags &= 0xfffffbffffffffffULL;
            return 1;
        }
    }
    if (r)
        BSPreCulledObjects_TrackVisibility(obj);
    return 1;
}
}   // namespace f4m_1427b0aa0

// @f4 0x1427b0b60
// <lambda_19e804bac9710f6c4d44edf136a92d57>::operator()   bsprecomputedvisibility.cpp:189
namespace f4m_1427b0b70 {
class NiAVObject;

namespace Umbra {

class OcclusionBuffer;

// src: PC_PDB_2019 (type name), reasoned component names
class Vector3 {
public:
    float x;
    float y;
    float z;
};

}  // namespace Umbra

namespace BSPreCulledObjects {

// src: PC_PDB_2019 (type name), reasoned member names
struct ObjectRecord {
    NiAVObject* object;
    uint32_t flags;
};

}  // namespace BSPreCulledObjects

// src: PC_PDB_2019
struct BSTObjectArenaScrapAlloc;

// src: PC_PDB_2019
template <class T, class Allocator, unsigned int PageSize>
class BSTObjectArena {
    void* Reserve();

public:
    void Add(const T& item)
    {
        if (void* storage = Reserve())
            ::new (storage) T(item);
    }
};

uint32_t BSTArray_Add(BSTArray<Umbra::Vector3, BSScrapArrayAllocator>* array,
                        const Umbra::Vector3& item);

int Umbra_OcclusionBuffer_testAABBVisibility(const Umbra::OcclusionBuffer* buffer, const Umbra::Vector3& minimum,
                  const Umbra::Vector3& maximum, uint32_t flags, float* contribution);

// src: reasoned from the sphere and object data consumed by the query
struct VisibilityRecordData {
    NiPoint3 center;
    float radius;
    BSPreCulledObjects::ObjectRecord record;
};

enum { kCulled = 1 };  // src: reasoned from the flag set when visibility fails

// src: PC_PDB_2019 (closure name), reasoned capture names
struct lambda_19e804bac9710f6c4d44edf136a92d57 {
    Umbra::Vector3& minimum;
    Umbra::Vector3& maximum;
    const Umbra::OcclusionBuffer*& occlusionBuffer;
    BSTObjectArena<BSPreCulledObjects::ObjectRecord, BSTObjectArenaScrapAlloc, 512>*& records;
    BSTArray<Umbra::Vector3, BSScrapArrayAllocator>*& visibleBounds;
    bool& anyVisible;

    bool operator()(const VisibilityRecordData& rdata) const;
};

// src: PC_PDB_2019 0x1427b0b70
bool lambda_19e804bac9710f6c4d44edf136a92d57::operator()(const VisibilityRecordData& rdata) const
{
    bool visible;
    if (!(rdata.record.flags & kCulled) && rdata.radius > 0.0f) {
        const float radius = rdata.radius;
        Umbra::Vector3& boundsMin = minimum;
        Umbra::Vector3& boundsMax = maximum;
        boundsMin.x = rdata.center.x - radius;
        boundsMin.y = rdata.center.y - radius;
        boundsMin.z = rdata.center.z - radius;
        boundsMax.x = radius + rdata.center.x;
        boundsMax.y = radius + rdata.center.y;
        boundsMax.z = radius + rdata.center.z;
        visible = Umbra_OcclusionBuffer_testAABBVisibility(std::addressof(*occlusionBuffer), boundsMin, boundsMax, 0, 0) != 0;
    } else {
        visible = false;
    }

    BSPreCulledObjects::ObjectRecord newRecord;
    newRecord.object = rdata.record.object;
    newRecord.flags = rdata.record.flags;
    if (!visible)
        newRecord.flags |= kCulled;

    records->Add(newRecord);
    BSTArray<Umbra::Vector3, BSScrapArrayAllocator>* const noBounds = nullptr;
    if (visible && memcmp(&visibleBounds, &noBounds, sizeof noBounds) != 0) {
        BSTArray_Add(visibleBounds, minimum);
        BSTArray_Add(visibleBounds, maximum);
    }
    anyVisible = anyVisible || visible;
    return true;
}
}   // namespace f4m_1427b0b70

// @f4 0x1427b0cd0
// <lambda_bc444eb2347b2f877a69513b65529770>::operator()   bsprecomputedvisibility.cpp:189
namespace f4m_1427b0ce0 {
// src: Umbra vector array symbol and coordinate accesses.
struct Umbra_Vector3
{
    float x;
    float y;
    float z;
};

// src: Add symbol for the array of bounding-box corners.
class Umbra_Vector3Array
{
public:
    uint32_t Add(const Umbra_Vector3& point);
};

// src: sibling object visibility callback.
namespace BSPreCulledObjects
{
    struct ObjectRecord
    {
        const void* object;
        uint32_t flags;
    };
}

// src: sibling object visibility callback.
struct VisibilityRenderData
{
    Umbra_Vector3 center;
    float radius;
    BSPreCulledObjects::ObjectRecord record;
};

// src: reasoned name for the output array of object records.
struct VisibilityRecordArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// src: sibling object visibility callback.
struct UmbraVisibilityQuery;
extern "C" int Umbra_OcclusionBuffer_testAABBVisibility(UmbraVisibilityQuery* query, const Umbra_Vector3& minimum,
                             const Umbra_Vector3& maximum, void* firstOutput, void* secondOutput);

// src: PC_PDB_2019 0x1427b0ce0
struct lambda_bc444eb2347b2f877a69513b65529770
{
    Umbra_Vector3& minimum;
    Umbra_Vector3& maximum;
    UmbraVisibilityQuery*& query;
    VisibilityRecordArray*& records;
    Umbra_Vector3Array*& corners;
    bool& anyVisible;

    bool operator()(const VisibilityRenderData& rdata) const;
};

// src: PC_PDB_2019 0x1427b0ce0
bool lambda_bc444eb2347b2f877a69513b65529770::operator()(const VisibilityRenderData& rdata) const
{
    bool visible;
    if (!(rdata.record.flags & 1) && rdata.radius > 0.0f)
    {
        const float radius = rdata.radius;
        Umbra_Vector3& lower = minimum;
        Umbra_Vector3& upper = maximum;
        UmbraVisibilityQuery* activeQuery = query;
        lower.x = rdata.center.x - radius;
        lower.y = rdata.center.y - radius;
        lower.z = rdata.center.z - radius;
        upper.x = radius + rdata.center.x;
        upper.y = radius + rdata.center.y;
        upper.z = radius + rdata.center.z;
        visible = Umbra_OcclusionBuffer_testAABBVisibility(activeQuery, lower, upper, nullptr, nullptr) != 0;
    }
    else
    {
        visible = false;
    }

    BSPreCulledObjects::ObjectRecord newRecord = {rdata.record.object, rdata.record.flags};
    if (!visible)
        newRecord.flags |= 1;

    VisibilityRecordArray* output = records;
    const uint32_t capacity = output->capacity;
    BSTArrayBase& base = *output;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(output);
    uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(BSPreCulledObjects::ObjectRecord));
    if (index != UINT32_MAX)
        new (static_cast<BSPreCulledObjects::ObjectRecord*>(output->data) + index) BSPreCulledObjects::ObjectRecord(newRecord);

    if (visible && corners)
    {
        minimum = minimum; // Q14: Retain the separate read of the optional array pointer.
        corners->Add(minimum);
        corners->Add(maximum);
    }

    if (anyVisible || visible)
        anyVisible = true;
    else
        anyVisible = visible;
    return true;
}
}   // namespace f4m_1427b0ce0

// @f4 0x1427b0e70
// <lambda_1b5e2df3ec943d514550d93ec9b8cbb2>::operator()   bsprecomputedvisibility.cpp:189
namespace f4m_1427b0e80 {
struct Umbra_Vector3
{
    float x, y, z;
};

struct Umbra_Vector3ArrayScrap
{
    unsigned int Add(const Umbra_Vector3& point);
};

struct UmbraVisibilityQuery;
extern "C" bool Umbra_ShadowCullerExt_isAABBActive(UmbraVisibilityQuery* query, const Umbra_Vector3& minimum,
                              const Umbra_Vector3& maximum);

namespace BSPreCulledObjects
{
    struct ObjectRecord
    {
        const void* object;
        uint32_t flags;
    };
}

struct BSTObjectArenaScrapAlloc;

template <class T, class Alloc, unsigned int PageSize>
class BSTObjectArena
{
    void* Reserve();

public:
    void Add(T item)
    {
        new (Reserve()) T(item);
    }
};

struct VisibilityRenderData
{
    Umbra_Vector3 center;
    float radius;
    BSPreCulledObjects::ObjectRecord record;
};

class lambda_1b5e2df3ec943d514550d93ec9b8cbb2
{
    typedef BSTObjectArena<BSPreCulledObjects::ObjectRecord, BSTObjectArenaScrapAlloc, 512> ObjectArena;

    Umbra_Vector3& minimum;
    Umbra_Vector3& maximum;
    UmbraVisibilityQuery*& query;
    ObjectArena*& records;
    Umbra_Vector3ArrayScrap*& bounds;
    bool& hasVisibleObjects;

public:
    bool operator()(const VisibilityRenderData& rdata) const;
};

// src: PC_PDB_2019 0x1427b0e80
bool lambda_1b5e2df3ec943d514550d93ec9b8cbb2::operator()(const VisibilityRenderData& rdata) const
{
    bool visible;
    if (!(rdata.record.flags & 1) && rdata.radius > 0.0f)
    {
        const float radius = rdata.radius;
        Umbra_Vector3& lower = minimum;
        Umbra_Vector3& upper = maximum;
        UmbraVisibilityQuery* visibilityQuery = query;
        lower.x = rdata.center.x - radius;
        lower.y = rdata.center.y - radius;
        lower.z = rdata.center.z - radius;
        upper.x = radius + rdata.center.x;
        upper.y = radius + rdata.center.y;
        upper.z = radius + rdata.center.z;
        visible = Umbra_ShadowCullerExt_isAABBActive(visibilityQuery, lower, upper);
    }
    else
    {
        visible = false;
    }

    BSPreCulledObjects::ObjectRecord newRecord;
    newRecord.object = rdata.record.object;
    newRecord.flags = rdata.record.flags;
    if (!visible)
        newRecord.flags |= 1;
    records->Add(newRecord);

    if (visible && bounds)
    {
        minimum = minimum;
        bounds->Add(minimum);
        bounds->Add(maximum);
    }

    hasVisibleObjects = hasVisibleObjects || visible;
    return true;
}
}   // namespace f4m_1427b0e80

// @f4 0x1427b0fd0
// <lambda_c57c01cdcf7597103e6d09a2b57f4430>::operator()   bsprecomputedvisibility.cpp:189
namespace f4m_1427b0fe0 {
// src: PC_PDB_2019 (array element in the Add declaration)
struct Umbra_Vector3
{
    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 0x1427b4d90
class Umbra_Vector3Array
{
public:
    unsigned int Add(const Umbra_Vector3& point);
};

namespace Umbra
{
    class OcclusionBuffer;
}

extern "C" bool Umbra_ShadowCullerExt_isAABBActive(const Umbra::OcclusionBuffer* query, const Umbra_Vector3& minimum,
                             const Umbra_Vector3& maximum);

namespace BSPreCulledObjects
{
    // src: PC_PDB_2019 (record array element)
    struct ObjectRecord
    {
        const void* object;
        uint32_t flags;
    };
}

// src: reasoned name for the input sphere and its object record
struct VisibilityRenderData
{
    Umbra_Vector3 center;
    float radius;
    BSPreCulledObjects::ObjectRecord record;
};

struct lambda_c57c01cdcf7597103e6d09a2b57f4430
{
    typedef BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator> ObjectArray;

    Umbra_Vector3& minimum;
    Umbra_Vector3& maximum;
    const Umbra::OcclusionBuffer*& query;
    ObjectArray* const& records;
    Umbra_Vector3Array* const& bounds;
    bool& hasVisibleObjects;

    bool operator()(const VisibilityRenderData& rdata) const;
};

// src: PC_PDB_2019 0x1427b0fe0
bool lambda_c57c01cdcf7597103e6d09a2b57f4430::operator()(const VisibilityRenderData& rdata) const
{
    const uint32_t kSkipBoundsTest = 1;
    bool visible;
    if (!(rdata.record.flags & kSkipBoundsTest) && rdata.radius > 0.0f)
    {
        const float radius = rdata.radius;
        Umbra_Vector3& lower = minimum;
        Umbra_Vector3& upper = maximum;
        const Umbra::OcclusionBuffer* visibilityQuery = query;
        lower.x = rdata.center.x - radius;
        lower.y = rdata.center.y - radius;
        lower.z = rdata.center.z - radius;
        upper.x = radius + rdata.center.x;
        upper.y = radius + rdata.center.y;
        upper.z = radius + rdata.center.z;
        visible = Umbra_ShadowCullerExt_isAABBActive(visibilityQuery, lower, upper);
    }
    else
    {
        visible = false;
    }

    BSPreCulledObjects::ObjectRecord newRecord;
    newRecord.object = rdata.record.object;
    newRecord.flags = rdata.record.flags;
    if (!visible)
        newRecord.flags |= kSkipBoundsTest;

    ObjectArray* output = records;
    // Q14: Read the capacity before constructing the allocator functor.
    const uint32_t capacity = output->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(output);
    const uint32_t index = output->AddUninitialized(allocator, capacity, sizeof(newRecord));
    if (index != UINT32_MAX)
        new (static_cast<BSPreCulledObjects::ObjectRecord*>(output->data) + index)
            BSPreCulledObjects::ObjectRecord(newRecord);

    if (visible && bounds)
    {
        // Q14: Preserve separate evaluation of the bounds capture for the first append.
        minimum = minimum;
        bounds->Add(minimum);
        bounds->Add(maximum);
    }

    hasVisibleObjects = hasVisibleObjects || visible;
    return true;
}
}   // namespace f4m_1427b0fe0

// @f4 0x1427b1140
// AddUnique<Umbra::Tome const *,BSScrapArrayAllocator>   bstarrayalg.h:351
namespace f4m_1427b1150 {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// One script functor the array keeps.  src: reasoned name
class ScriptFunctor;

// The array of script functors whose storage comes from a scrap heap.  src: reasoned name
class FunctorArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18

    inline uint32_t Find(ScriptFunctor* const& entry) const
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < base.size && found == UINT32_MAX; ++index)
        {
            if (static_cast<ScriptFunctor**>(items)[index] == entry)
                found = index;
        }
        return found;
    }

    inline uint32_t Append(ScriptFunctor* const& entry)
    {
        ScrapArrayAllocatorFunctor allocator(this);
        uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(ScriptFunctor*));
        if (index != UINT32_MAX)
        {
            ScriptFunctor** slot = static_cast<ScriptFunctor**>(items) + index;
            if (slot)
                *slot = entry;
        }
        return index;
    }
};

uint32_t AddUnique_f(FunctorArray* array, ScriptFunctor* const& entry)
{
    uint32_t found = array->Find(entry);
    if (found == UINT32_MAX)
        found = array->Append(entry);
    return found;
}
}   // namespace f4m_1427b1150

// @f4 0x1427b11f0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *   bstscattertable.h:606
namespace f4m_1427b1200 {
struct ScatterTableEntry1427b1200
{
    uint64_t key;
    ScatterTableEntry1427b1200* next;
};

struct ScatterTable1427b1200
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1427b1200* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove_1427b1200(ScatterTable1427b1200* table, ScatterTableEntry1427b1200* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1427b1200* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1427b1200* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1427b1200* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1427b1200

// @f4 0x1427b15a0
// BSPrecomputedVisibility::MultiCellVisibilityData::DoDynamicObjectQuery<Umbra::OcclusionBuffer>   bsprecomputedvisibility.cpp:1461
namespace f4m_1427b15b0 {
struct Params {
    uint64_t* a;
    uint64_t* b;
    uint8_t* c;
    uint64_t* d;
    uint64_t* e;
};

int lambda_bc86ad17_op_call(Params* p, uint64_t key);

struct Entry {
    uint64_t key;
    Entry* next;
};

struct TableIterator {
    Entry* cur;
    Entry* end;

    TableIterator(Entry* c, Entry* e) : cur(c), end(e) {}

    TableIterator& operator++() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
        return *this;
    }

    bool operator!=(const TableIterator& rhs) const {
        return cur != rhs.cur;
    }
};

struct Table {
    uint32_t pad0[37];
    uint32_t capacity;
    uint32_t pad98[6];
    Entry* entries;

    TableIterator begin() const {
        TableIterator it(0, 0);
        if (entries) {
            it.cur = entries;
            it.end = entries + capacity;
            while (it.cur < it.end ? !it.cur->next : false) {
                ++it.cur;
            }
        }
        return it;
    }

    TableIterator end() const {
        if (!entries) {
            return TableIterator(0, 0);
        }
        Entry* last = entries + capacity;
        return TableIterator(last, last);
    }
};

int BSPrecomputedVisibility_MultiCellVisibilityData_DoDynamicObjectQuery(Table* table, uint64_t a, uint64_t b, uint8_t c, uint64_t d, uint64_t e)
{
    Params p;
    p.a = &a;
    p.b = &b;
    p.c = &c;
    p.d = &d;
    p.e = &e;

    TableIterator it = table->begin();
    TableIterator last = table->end();
    int result = 1;
    while (it != last && result == 1) {
        result = lambda_bc86ad17_op_call(&p, it.cur->key);
        ++it;
    }
    return result;
}
}   // namespace f4m_1427b15b0

// @f4 0x1427b1660
// BSPrecomputedVisibility::MultiCellVisibilityData::DoDynamicObjectQuery<Umbra::ShadowCullerExt>   bsprecomputedvisibility.cpp:1461
namespace f4m_1427b1670 {
struct Params {
    uint64_t* a;
    uint64_t* b;
    uint8_t* c;
    uint64_t* d;
    uint64_t* e;
};

int lambda_e62ec2e0_op_call(Params* p, uint64_t key);

struct Entry {
    uint64_t key;
    Entry* next;
};

struct TableIterator {
    Entry* cur;
    Entry* end;

    TableIterator(Entry* c, Entry* e) : cur(c), end(e) {}

    TableIterator& operator++() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
        return *this;
    }

    bool operator!=(const TableIterator& rhs) const {
        return cur != rhs.cur;
    }
};

struct Table {
    uint32_t pad0[37];
    uint32_t capacity;
    uint32_t pad98[6];
    Entry* entries;

    TableIterator begin() const {
        TableIterator it(0, 0);
        if (entries) {
            it.cur = entries;
            it.end = entries + capacity;
            while (it.cur < it.end ? !it.cur->next : false) {
                ++it.cur;
            }
        }
        return it;
    }

    TableIterator end() const {
        if (!entries) {
            return TableIterator(0, 0);
        }
        Entry* last = entries + capacity;
        return TableIterator(last, last);
    }
};

int BSPrecomputedVisibility_MultiCellVisibilityData_DoDynamicObjectQuery_2(Table* table, uint64_t a, uint64_t b, uint8_t c, uint64_t d, uint64_t e)
{
    Params p;
    p.a = &a;
    p.b = &b;
    p.c = &c;
    p.d = &d;
    p.e = &e;

    TableIterator it = table->begin();
    TableIterator last = table->end();
    int result = 1;
    while (it != last && result == 1) {
        result = lambda_e62ec2e0_op_call(&p, it.cur->key);
        ++it;
    }
    return result;
}
}   // namespace f4m_1427b1670

// @f4 0x1427b1720
// BSPrecomputedVisibility::ExecuteDynamicObjectQueryImpl<Umbra::OcclusionBuffer,BSTArray<BSPreCulledObjects::ObjectRecord,BSTArrayHeapAllocator>,BSTArray<Umbra::Vector3,BSTArrayHeapAllocator> >   bsprecomputedvisibility.cpp:1335
namespace f4m_1427b1730 {
struct Object1427b1730
{
    void*    vtable;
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
    uint64_t flags;
};

bool GatherVisible3D_Recursive_3(void* a_arg, Object1427b1730* a_obj, void* a_data, bool a_update, void* a_extra1, void* a_extra2);
void BSPreCulledObjects_TrackVisibility(Object1427b1730* a_obj);

bool BSPrecomputedVisibility_ExecuteDynamicObjectQueryImpl_2(Object1427b1730* a_this, void* a_arg, void* a_data, bool a_update, bool a_notify, void* a_extra1, void* a_extra2)
{
    bool result = GatherVisible3D_Recursive_3(a_arg, a_this, a_data, a_update, a_extra1, a_extra2);
    if (a_update) {
        if (result) {
            a_this->flags |= 1ull << 42;
        } else {
            a_this->flags &= ~(1ull << 42);
        }
    }
    if (result && a_notify) {
        BSPreCulledObjects_TrackVisibility(a_this);
    }
    return result;
}
}   // namespace f4m_1427b1730

// @f4 0x1427b17d0
// BSPrecomputedVisibility::ExecuteDynamicObjectQueryImpl<Umbra::OcclusionBuffer,BSTObjectArena<BSPreCulledObjects::ObjectRecord,BSTObjectArenaScrapAlloc,512>,BSScrapArray<Umbra::Vector3> >   bsprecomputedvisibility.cpp:1335
namespace f4m_1427b17e0 {
struct Object1427b1730_1427b17e0
{
    void*    vtable;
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
    uint64_t flags;
};

bool GatherVisible3D_Recursive(void* a_arg, Object1427b1730_1427b17e0* a_obj, void* a_data, bool a_update, void* a_extra1, void* a_extra2);
void BSPreCulledObjects_TrackVisibility(Object1427b1730_1427b17e0* a_obj);

bool BSPrecomputedVisibility_ExecuteDynamicObjectQueryImpl(Object1427b1730_1427b17e0* a_this, void* a_arg, void* a_data, bool a_update, bool a_notify, void* a_extra1, void* a_extra2)
{
    bool result = GatherVisible3D_Recursive(a_arg, a_this, a_data, a_update, a_extra1, a_extra2);
    if (a_update) {
        if (result) {
            a_this->flags |= 1ull << 42;
        } else {
            a_this->flags &= ~(1ull << 42);
        }
    }
    if (result && a_notify) {
        BSPreCulledObjects_TrackVisibility(a_this);
    }
    return result;
}
}   // namespace f4m_1427b17e0

// @f4 0x1427b1880
// BSPrecomputedVisibility::ExecuteDynamicObjectQueryImpl<Umbra::ShadowCullerExt,BSTArray<BSPreCulledObjects::ObjectRecord,BSTArrayHeapAllocator>,BSTArray<Umbra::Vector3,BSTArrayHeapAllocator> >   bsprecomputedvisibility.cpp:1335
namespace f4m_1427b1890 {
// BSPrecomputedVisibility_ExecuteDynamicObjectQueryImpl_4
struct Object_1427b1890 {
    char pad[0x108];
    uint64_t flags;
};

bool GatherVisible3D_Recursive_4(void* a, Object_1427b1890* self, void* c, bool flag, void* d, void* e);
void BSPreCulledObjects_TrackVisibility(Object_1427b1890* self);

bool BSPrecomputedVisibility_ExecuteDynamicObjectQueryImpl_4(Object_1427b1890* self, void* a, void* c, bool flag, bool notify, void* d, void* e)
{
    bool result = GatherVisible3D_Recursive_4(a, self, c, flag, d, e);
    if (flag) {
        if (result)
            self->flags |= 0x40000000000ULL;
        else {
            self->flags &= 0xfffffbffffffffffULL;
        }
    }
    if (result && notify)
        BSPreCulledObjects_TrackVisibility(self);
    return result;
}
}   // namespace f4m_1427b1890

// @f4 0x1427b1930
// BSPrecomputedVisibility::ExecuteDynamicObjectQueryImpl<Umbra::ShadowCullerExt,BSTObjectArena<BSPreCulledObjects::ObjectRecord,BSTObjectArenaScrapAlloc,512>,BSScrapArray<Umbra::Vector3> >   bsprecomputedvisibility.cpp:1335
namespace f4m_1427b1940 {
struct Object1427b1730_1427b1940
{
    void*    vtable;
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
    uint64_t flags;
};

bool GatherVisible3D_Recursive_2(void* a_arg, Object1427b1730_1427b1940* a_obj, void* a_data, bool a_update, void* a_extra1, void* a_extra2);
void BSPreCulledObjects_TrackVisibility(Object1427b1730_1427b1940* a_obj);

bool BSPrecomputedVisibility_ExecuteDynamicObjectQueryImpl_3(Object1427b1730_1427b1940* a_this, void* a_arg, void* a_data, bool a_update, bool a_notify, void* a_extra1, void* a_extra2)
{
    bool result = GatherVisible3D_Recursive_2(a_arg, a_this, a_data, a_update, a_extra1, a_extra2);
    if (a_update) {
        if (result) {
            a_this->flags |= 1ull << 42;
        } else {
            a_this->flags &= ~(1ull << 42);
        }
    }
    if (result && a_notify) {
        BSPreCulledObjects_TrackVisibility(a_this);
    }
    return result;
}
}   // namespace f4m_1427b1940

// @f4 0x1427b19e0
// Find<Umbra::Tome const *,ArrayEqualFunctor<Umbra::Tome const *,Umbra::Tome const *>,BSScrapArrayAllocator,Umbra::Tome const *>   bstarrayalg.h:197
namespace f4m_1427b19f0 {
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
}   // namespace f4m_1427b19f0

// @f4 0x1427b1a30
// Find<Umbra::Tome const *,BSScrapArrayAllocator,Umbra::Tome const *>   bstarrayalg.h:220
namespace f4m_1427b1a40 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_2(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_1427b1a40

// @f4 0x1427b1a80
// BSTSetBase<BSTSetTraits<NiAVObject *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_bc86ad17102754f0a20ffcfb4a56a18a> >   bstset.h:102
namespace f4m_1427b1a90 {
extern "C" uint32_t lambda_bc86ad17_op_call(void* visitor, uint64_t key);

struct _1427b1a90_Entry {
    uint64_t key;
    _1427b1a90_Entry* next;
};

struct _1427b1a90_Iter {
    _1427b1a90_Entry* cur;
    _1427b1a90_Entry* end;

    _1427b1a90_Iter(_1427b1a90_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _1427b1a90_Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    _1427b1a90_Entry* entries;

    _1427b1a90_Iter Begin() const {
        return _1427b1a90_Iter(entries, cap);
    }

    _1427b1a90_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until visitor returns 0.
// src: reasoned name
void _1427b1a90_TraverseEntries(_1427b1a90_Table* table, void* visitor) {
    _1427b1a90_Iter it = table->Begin();
    _1427b1a90_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = lambda_bc86ad17_op_call(visitor, it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_1427b1a90

// @f4 0x1427b1b20
// BSTSetBase<BSTSetTraits<NiAVObject *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_e62ec2e0be05e037ef80c02dba90c5d0> >   bstset.h:102
namespace f4m_1427b1b30 {
// src: modding community (BSTScatterTable layout)
struct ScatterTableEntry {
    void* value;
    ScatterTableEntry* next;
};

struct ScatterTableAllocator {
    uintptr_t state;
    ScatterTableEntry* entries;
};

struct ScatterTable {
    uintptr_t allocatorState;
    uint32_t sizePolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    const ScatterTableEntry* sentinel;
    ScatterTableAllocator allocator;

    ScatterTableEntry* End() const
    {
        return allocator.entries ? allocator.entries + capacity : nullptr;
    }
};

// src: modding community (container traversal result)
enum ForEachResult {
    kStop,
    kContinue
};

// src: reasoned name (receives the value in each occupied entry)
struct EntryVisitor;
ForEachResult lambda_e62ec2e0_op_call(EntryVisitor& visitor, void* value);

// src: reasoned name (visits occupied entries until the visitor stops)
ForEachResult ForEachOccupiedEntry(const ScatterTable& table, EntryVisitor& visitor)
{
    ScatterTableEntry* entry = nullptr;
    ScatterTableEntry* entryLimit = nullptr;
    if (table.allocator.entries) {
        entry = table.allocator.entries;
        entryLimit = entry + table.capacity;
        while (entry < entryLimit ? entry->next == nullptr : false)
            ++entry;
    }

    ScatterTableEntry* end = table.End();
    ForEachResult result = kContinue;
    for (; entry != end && result == kContinue;) {
        result = lambda_e62ec2e0_op_call(visitor, entry->value);
        do {
            ++entry;
        } while (entry < entryLimit && !entry->next);
    }
    return result;
}
}   // namespace f4m_1427b1b30

// @f4 0x1427b1bc0
// BSFadeNode::ForEachGeomArrayItem<<lambda_19e804bac9710f6c4d44edf136a92d57> >   bsfadenode.h:327
namespace f4m_1427b1bd0 {
struct Element
{
    uint8_t unknown000[0x20];
};

class Visitor
{
public:
    bool lambda_1b5e2df3_op_call(Element* element);
};

class ElementArray
{
public:
    void BSFadeNode_ForEachGeomArrayItem(Visitor* visitor);

    uint8_t unknown000[0x168];
    Element* data;
    uint8_t unknown170[0x8];
    uint32_t count;
};

void ElementArray::BSFadeNode_ForEachGeomArrayItem(Visitor* visitor)
{
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        if (!visitor->lambda_1b5e2df3_op_call(element))
            break;
    }
}
}   // namespace f4m_1427b1bd0

// @f4 0x1427b1c20
// BSFadeNode::ForEachGeomArrayItem<<lambda_1b5e2df3ec943d514550d93ec9b8cbb2> >   bsfadenode.h:327
namespace f4m_1427b1c30 {
struct Element
{
    uint8_t unknown000[0x20];
};

class Visitor
{
public:
    bool lambda_c57c01cd_op_call(Element* element);
};

class ElementArray
{
public:
    void BSFadeNode_ForEachGeomArrayItem_2(Visitor* visitor);

    uint8_t unknown000[0x168];
    Element* data;
    uint8_t unknown170[0x8];
    uint32_t count;
};

void ElementArray::BSFadeNode_ForEachGeomArrayItem_2(Visitor* visitor)
{
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        if (!visitor->lambda_c57c01cd_op_call(element))
            break;
    }
}
}   // namespace f4m_1427b1c30

// @f4 0x1427b1c80
// BSFadeNode::ForEachGeomArrayItem<<lambda_bc444eb2347b2f877a69513b65529770> >   bsfadenode.h:327
namespace f4m_1427b1c90 {
struct Element
{
    uint8_t unknown000[0x20];
};

class Visitor
{
public:
    bool lambda_bc444eb2_op_call(Element* element);
};

class ElementArray
{
public:
    void BSFadeNode_ForEachGeomArrayItem_3(Visitor* visitor);

    uint8_t unknown000[0x168];
    Element* data;
    uint8_t unknown170[0x8];
    uint32_t count;
};

void ElementArray::BSFadeNode_ForEachGeomArrayItem_3(Visitor* visitor)
{
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        if (!visitor->lambda_bc444eb2_op_call(element))
            break;
    }
}
}   // namespace f4m_1427b1c90

// @f4 0x1427b1ce0
// BSFadeNode::ForEachGeomArrayItem<<lambda_c57c01cdcf7597103e6d09a2b57f4430> >   bsfadenode.h:327
namespace f4m_1427b1cf0 {
struct Element
{
    uint8_t unknown000[0x20];
};

class Visitor
{
public:
    bool lambda_19e804ba_op_call(Element* element);
};

class ElementArray
{
public:
    void BSFadeNode_ForEachGeomArrayItem_4(Visitor* visitor);

    uint8_t unknown000[0x168];
    Element* data;
    uint8_t unknown170[0x8];
    uint32_t count;
};

void ElementArray::BSFadeNode_ForEachGeomArrayItem_4(Visitor* visitor)
{
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        if (!visitor->lambda_19e804ba_op_call(element))
            break;
    }
}
}   // namespace f4m_1427b1cf0

// @f4 0x1427b1d40
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *,N   bstscattertable.h:1505
namespace f4m_1427b1d50 {
extern "C" uint32_t lambda_bc86ad17_op_call(void* visitor, uint64_t key);

struct _1427b1d50_Entry {
    uint64_t key;
    _1427b1d50_Entry* next;
};

struct _1427b1d50_Iter {
    _1427b1d50_Entry* cur;
    _1427b1d50_Entry* end;

    _1427b1d50_Iter(_1427b1d50_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _1427b1d50_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _1427b1d50_Entry* entries;

    _1427b1d50_Iter Begin() const {
        return _1427b1d50_Iter(entries, cap);
    }

    _1427b1d50_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until indirect visitor returns 0.
// src: reasoned name
void _1427b1d50_TraverseEntries(_1427b1d50_Table* table, void** visitorPtr) {
    _1427b1d50_Iter it = table->Begin();
    _1427b1d50_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = lambda_bc86ad17_op_call(*visitorPtr, it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_1427b1d50

// @f4 0x1427b1de0
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *,N   bstscattertable.h:1505
namespace f4m_1427b1df0 {
extern "C" uint32_t lambda_e62ec2e0_op_call(void* visitor, uint64_t key);

struct _1427b1df0_Entry {
    uint64_t key;
    _1427b1df0_Entry* next;
};

struct _1427b1df0_Iter {
    _1427b1df0_Entry* cur;
    _1427b1df0_Entry* end;

    _1427b1df0_Iter(_1427b1df0_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _1427b1df0_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _1427b1df0_Entry* entries;

    _1427b1df0_Iter Begin() const {
        return _1427b1df0_Iter(entries, cap);
    }

    _1427b1df0_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until indirect visitor returns 0.
// src: reasoned name
void _1427b1df0_TraverseEntries(_1427b1df0_Table* table, void** visitorPtr) {
    _1427b1df0_Iter it = table->Begin();
    _1427b1df0_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = lambda_e62ec2e0_op_call(*visitorPtr, it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_1427b1df0

// @f4 0x1427b2c60
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *,N   bstscattertable.h:962
namespace f4m_1427b2c70 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1427b2c70

// @f4 0x1427b2d20
// BSPrecomputedVisibility::BackgroundQuery::PrepareForQuery<Umbra::Tome const >   bsprecomputedvisibility.cpp:981
namespace f4m_1427b2d30 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);

void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

namespace Umbra
{
    class Tome
    {
    public:
        int getObjectCount() const;
    };
}

struct Grid_1427b2d30
{
    char pad[0x19000];
    char block[0x200];
    uint32_t* bits;      // 0x19200
    char pad2[0x10];
    int capacity;        // 0x19218

    void BSPrecomputedVisibility_BackgroundQuery_PrepareForQuery(void* a, Umbra::Tome* c);
};

void Umbra_Query_init(Grid_1427b2d30* self, Umbra::Tome* c);
void BSPrecomputedVisibility_SetupUmbraCameraTransform(void* a, void* block);

static void* AllocBits_1427b2d30(int n)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    size_t words = (size_t)(int64_t)(n + 31);
    return MemoryManager_Allocate(&DAT_1438cc980, (words * 4) >> 5, 16, true);
}

static void FreeBits_1427b2d30(uint32_t*& p)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, p, true);
}

void Grid_1427b2d30::BSPrecomputedVisibility_BackgroundQuery_PrepareForQuery(void* a, Umbra::Tome* c)
{
    Umbra_Query_init(this, c);
    int n = c->getObjectCount();
    BSPrecomputedVisibility_SetupUmbraCameraTransform(a, block);
    if (capacity < n || !bits) {
        if (bits)
            FreeBits_1427b2d30(bits);
        bits = (uint32_t*)AllocBits_1427b2d30(n);
    }
    capacity = n;
}
}   // namespace f4m_1427b2d30

// @f4 0x1427b2e10
// BSPrecomputedVisibility::BackgroundShadowQuery::PrepareForQuery<Umbra::Tome const >   bsprecomputedvisibility.cpp:932
namespace f4m_1427b2e20 {
// src: PC_PDB_2019 0x1427b2e20 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
int32_t Umbra_Tome_getObjectCount(uint8_t*);
uint64_t Umbra_IndexList_ctor(uint8_t*, uint8_t*, uint32_t, uint32_t);
uint8_t* MemoryManager_Allocate(uint8_t*, uint64_t, uint32_t, bool);
void MemoryManager_Deallocate(uint8_t*, uint8_t*, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);
void Umbra_IndexList_op_assign(uint8_t*, uint64_t);
void Umbra_Query_init();

void BSPrecomputedVisibility_BackgroundShadowQuery_PrepareForQuery(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint64_t l28[4];
    int32_t r0;
    uint8_t* r1;
    uint64_t r2;
    Umbra_Query_init();
    r0 = Umbra_Tome_getObjectCount(a1);
    if (((int32_t)r0 > (int32_t)*(uint32_t*)(self + 0x19030))) {
        if ((*(uint64_t*)(self + 0x19028) != (uint64_t)0)) {
            if ((*(uint32_t*)DAT_1438cce00 != 2)) {
                MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, (uint8_t*)*(uint64_t*)(self + 0x19028), true);
        }
        if ((*(uint32_t*)DAT_1438cce00 != 2)) {
            MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
        }
        r1 = MemoryManager_Allocate(DAT_1438cc980, ((uint64_t)(int64_t)r0 << (uint8_t)0x2), 0x10, true);
        *(uint64_t*)(self + 0x19028) = (uint64_t)r1;
        r2 = Umbra_IndexList_ctor(((uint8_t*)l28), r1, (uint32_t)r0, 0);
        Umbra_IndexList_op_assign((self + 0x19008), r2);
    }
    *(uint64_t*)(self + 0x19000) = (uint64_t)a2;
    ((uint32_t*)(self + 0x19030))[0] = (uint32_t)r0;
}
}   // namespace f4m_1427b2e20

// @f4 0x1427b2f00
// BSPrecomputedVisibility::BackgroundQuery::PrepareForQuery<Umbra::TomeCollection>   bsprecomputedvisibility.cpp:981
namespace f4m_1427b2f10 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);

void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

struct Grid_1427b2f10
{
    char pad[0x19000];
    char block[0x200];
    uint32_t* bits;      // 0x19200
    char pad2[0x10];
    int capacity;        // 0x19218

    void BSPrecomputedVisibility_BackgroundQuery_PrepareForQuery_2(void* a, void* c);
};

void Umbra_Query_init_2(Grid_1427b2f10* self, void* c);
int Umbra_TomeCollection_getObjectCount(void* c);
void BSPrecomputedVisibility_SetupUmbraCameraTransform(void* a, void* block);

static void* AllocBits_1427b2f10(int n)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    size_t words = (size_t)(int64_t)(n + 31);
    return MemoryManager_Allocate(&DAT_1438cc980, (words * 4) >> 5, 16, true);
}

static void FreeBits_1427b2f10(uint32_t*& p)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, p, true);
}

void Grid_1427b2f10::BSPrecomputedVisibility_BackgroundQuery_PrepareForQuery_2(void* a, void* c)
{
    Umbra_Query_init_2(this, c);
    int n = Umbra_TomeCollection_getObjectCount(c);
    BSPrecomputedVisibility_SetupUmbraCameraTransform(a, block);
    if (capacity < n || !bits) {
        if (bits)
            FreeBits_1427b2f10(bits);
        bits = (uint32_t*)AllocBits_1427b2f10(n);
    }
    capacity = n;
}
}   // namespace f4m_1427b2f10

// @f4 0x1427b30e0
// BSResource::EntryBucketQueue<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB:   bsresourceentryqueue.h:275
namespace f4m_1427b30f0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t field_00[0x18];
    QueueNode* next;
};

struct QueueSlot {
    long lock;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[32];
    long cursor;
};

struct NodeSink {
    void* target;
};

void BSResource_EntryDBBase_ReleaseEntry(void* target, QueueNode* node, uint32_t index);

// Takes the next slot of a ring, pops one node under that slot's lock and hands it on; repeats while nodes remain.
void BSResource_EntryBucketQueue_Process(SlotRing* ring, NodeSink* sink)
{
    long oldValue;
    do {
        oldValue = ring->cursor;
    } while (_InterlockedCompareExchange(&ring->cursor, (oldValue + 1) & 0x1f, oldValue) != oldValue);

    uint32_t index = oldValue;
    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        unsigned int spins = 0;
        while (_InterlockedCompareExchange(&slot->lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        QueueNode* first = slot->head;
        bool found;
        if (first) {
            node = first;
            slot->head = first->next;
            first->next = 0;
            found = true;
            if (!slot->head)
                slot->tail = &slot->head;
        } else {
            found = false;
        }
        _mm_mfence();
        _InterlockedExchange(&slot->lock, 0);
        if (!found)
            break;
        BSResource_EntryDBBase_ReleaseEntry(sink->target, node, index);
    }
}
}   // namespace f4m_1427b30f0

// @f4 0x1427b31d0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *   bstscattertable.h:438
namespace f4m_1427b31e0 {
struct ScatterEntry_1427b31e0 {
    uint64_t key;
    ScatterEntry_1427b31e0* next;

    ScatterEntry_1427b31e0(const uint64_t& newKey, ScatterEntry_1427b31e0* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_1427b31e0;
extern ScatterEntry_1427b31e0* BSTScatterTableKernel_GetNewEntry(ScatterTable_1427b31e0* table, ScatterEntry_1427b31e0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1427b31e0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1427b31e0* sentinel;

    // src: reasoned name (insert 8-byte key into scatter set without growing)
    bool InsertEntry(ScatterEntry_1427b31e0* entries, uint32_t hash, const uint64_t* key);
};

bool ScatterTable_1427b31e0::InsertEntry(ScatterEntry_1427b31e0* entries, uint32_t hash, const uint64_t* key) {
    bool result = false;
    if (entries) {
        ScatterEntry_1427b31e0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1427b31e0(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1427b31e0* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1427b31e0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1427b31e0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1427b31e0(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1427b31e0), entry, sizeof(ScatterEntry_1427b31e0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1427b31e0(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1427b31e0

// @f4 0x1427b3300
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *,N   bstscattertable.h:1058
namespace f4m_1427b3310 {
struct HashPolicy;
struct EqualityPolicy;

struct HashEntry
{
    uintptr_t key;
    HashEntry* next;
};

struct HashTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    void* allocator;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* result, uintptr_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uintptr_t& key,
                   const HashPolicy* hashPolicy, const EqualityPolicy* equalityPolicy);
void BSTScatterTableBase_Rehash_2(HashTable* table);

void BSTScatterTableBase_SetAtImpl(HashTable* table, const uintptr_t& key, const HashPolicy* hashPolicy,
                   const EqualityPolicy* equalityPolicy)
{
    uint32_t computedHash;
    BSCRC32_GenerateCRC(&computedHash, key, 0);
    const uint32_t hash = computedHash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, hash, key, hashPolicy, equalityPolicy))
        BSTScatterTableBase_Rehash_2(table);
}
}   // namespace f4m_1427b3310

// @f4 0x1427b3650
// BSScrapArray<Umbra::Tome const *>::BSScrapArray<Umbra::Tome const *>   bsscraparray.inl:23
namespace f4m_1427b3660 {
// Two pointers and a count, then a member at +0x18.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    void* first;
    void* second;
    uint32_t count;
    uint32_t unknown014;
    Member member;

    Holder* BSScrapArray_ctor();
};

void BSTArrayBase_ctor(Member* member);

// Starts empty and constructs the member.
Holder* Holder::BSScrapArray_ctor()
{
    first = 0;
    second = 0;
    count = 0;
    BSTArrayBase_ctor(&member);
    return this;
}
}   // namespace f4m_1427b3660

// @f4 0x1427b3680
// BSScrapArray<Umbra::Vector3>::BSScrapArray<Umbra::Vector3>   bsscraparray.inl:35
namespace f4m_1427b3690 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<Umbra::Vector3>: a BSTArray<Umbra::Vector3, BSScrapArrayAllocator>.
class Umbra_Vector3ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    Umbra_Vector3ScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
Umbra_Vector3ScrapArray* Umbra_Vector3ScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 12  /* sizeof(Umbra::Vector3) */);
    return this;
}
}   // namespace f4m_1427b3690

// @f4 0x1427b36f0
// BSTArray<Umbra::Tome const *,BSScrapArrayAllocator>::BSTArray<Umbra::Tome const *,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1427b3700 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_ctor(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1427b3700

// @f4 0x1427b3720
// BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord,BSTArrayHeapAllocator>::BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1427b3730 {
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
}   // namespace f4m_1427b3730

// @f4 0x1427b3740
// BSTArray<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate,BSTArrayHeapAllocator>::BSTArray<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate,BSTA   bstarray.inl:43
namespace f4m_1427b3750 {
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
}   // namespace f4m_1427b3750

// @f4 0x1427b3760
// BSTArray<Umbra::Vector3,BSScrapArrayAllocator>::BSTArray<Umbra::Vector3,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_1427b3770 {
extern const void* const DAT_142c49db8[];
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes scrap-backed storage and reserves the requested element count.
uint8_t* InitializeScrapArrayForCByteEntries(uint8_t* fields, uint32_t count) {
    *reinterpret_cast<uint64_t*>(fields) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint32_t*>(fields + 0x10) = 0;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    BSTArrayBase_ctor(entries);
    const void* callback[] = {DAT_142c49db8, fields};
    BSTArrayBase_InitialReserve(entries, callback, count, 0xc);
    return fields;
}
}   // namespace f4m_1427b3770

// @f4 0x1427b3980
// BSPrecomputedVisibility::BackgroundQuery::BackgroundQuery   bsprecomputedvisibility.cpp:972
namespace f4m_1427b3990 {
struct Object;

struct Member19000_Object
{
	char data[0x200];
};

struct Object
{
	char pad00[0x19000];
	Member19000_Object k19000;
	unsigned __int64 u19200;
	unsigned __int64 u19208;
	char pad19210[0x8];
	unsigned int u19218;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void Umbra_QueryExt_ctor();
void Umbra_CameraTransform_ctor(void*);
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 Umbra_OcclusionBuffer_ctor(unsigned __int64);

Object* BSPrecomputedVisibility_BackgroundQuery_ctor(Object* apThis)
{
	Umbra_QueryExt_ctor();
	Umbra_CameraTransform_ctor(&apThis->k19000);
	apThis->u19200 = 0;
	apThis->u19218 = 0;
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r3 = (unsigned __int64)DAT_1438cc980.Allocate(0x10800, 0, false);
	if (r3)
	{
	unsigned __int64 r4 = Umbra_OcclusionBuffer_ctor(r3);
	apThis->u19208 = r4;
	return apThis;
	}
	apThis->u19208 = 0;
	return apThis;
}
}   // namespace f4m_1427b3990

// @f4 0x1427b3a20
// BSPrecomputedVisibility::BackgroundShadowQuery::BackgroundShadowQuery   bsprecomputedvisibility.cpp:909
namespace f4m_1427b3a30 {
struct Member19008
{
	char data[0x20];
};

struct Object
{
	char pad00[0x19000];
	unsigned __int64 u19000;
	Member19008 k19008;
	unsigned __int64 u19028;
	unsigned int u19030;
	unsigned int u19034;
};
void Umbra_QueryExt_ctor(Object* apThis);
void Umbra_IndexList_ctor_2(void* apThis);

Object* BSPrecomputedVisibility_BackgroundShadowQuery_ctor(Object* apThis)
{
	Umbra_QueryExt_ctor(apThis);
	apThis->u19000 = 0;
	Umbra_IndexList_ctor_2(&apThis->k19008);
	apThis->u19028 = 0;
	apThis->u19030 = 0;
	apThis->u19034 = 0xffffffff;
	return apThis;
}
}   // namespace f4m_1427b3a30

// @f4 0x1427b3b30
// BSPrecomputedVisibility::MultiCellVisibilityData::TomeCollectionBuildTask::TomeCollectionBuildTask   bsprecomputedvisibility.h:298
namespace f4m_1427b3b40 {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);

enum IO_TASK_PRIORITY {
    IO_TASK_PRIORITY_LOW = 3
};

class IOTask {
public:
    IOTask(IO_TASK_PRIORITY priority, bool init);
    virtual void GenerateKey();
    char pad[0x38];
};

struct CellArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
    CellArray() {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

namespace BSPrecomputedVisibility {
namespace MultiCellVisibilityData {

class TomeCollectionBuildTask : public IOTask {
public:
    void* spTomeCollection;
    void* spPreviousTomeCollection;
    CellArray cell;
    TomeCollectionBuildTask();
    virtual void GenerateKey() {}
};

// src: PC_PDB_2019 0x1427b3b40
TomeCollectionBuildTask::TomeCollectionBuildTask()
    : IOTask(IO_TASK_PRIORITY_LOW, false), spTomeCollection(0), spPreviousTomeCollection(0) {
}

} // namespace MultiCellVisibilityData
} // namespace BSPrecomputedVisibility
}   // namespace f4m_1427b3b40

// @f4 0x1427b3b80
// BSScrapArray<Umbra::Tome const *>::~BSScrapArray<Umbra::Tome const *>
namespace f4m_1427b3b90 {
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
}   // namespace f4m_1427b3b90

// @f4 0x1427b3bb0
// BSScrapArray<Umbra::Vector3>::~BSScrapArray<Umbra::Vector3>
namespace f4m_1427b3bc0 {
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
}   // namespace f4m_1427b3bc0

// @f4 0x1427b3be0
// BSTArray<Umbra::Tome const *,BSScrapArrayAllocator>::~BSTArray<Umbra::Tome const *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1427b3bf0 {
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

    void BSTArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1427b3bf0

// @f4 0x1427b3c10
// BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord,BSTArrayHeapAllocator>::~BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1427b3c20 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArray_DestructItems(Array* apThis, uint32_t auiStart, uint32_t auiCount);
void BSTArrayBase_dtor(BSTArrayBase* apThis);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apThis);

void BSTArray_dtor_3(Array* apThis)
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
}   // namespace f4m_1427b3c20

// @f4 0x1427b3c50
// BSTArray<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate,BSTArrayHeapAllocator>::~BSTArray<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate,BST   bstarray.inl:155
namespace f4m_1427b3c60 {
struct RefBase_1427b3c60 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_1427b3c60 { RefBase_1427b3c60* obj; uint64_t unk08; };

struct ScrapArr_1427b3c60 {
    Elem_1427b3c60* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1427b3c60::BSTArray_dtor() {
    Elem_1427b3c60* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace f4m_1427b3c60

// @f4 0x1427b3cc0
// BSTArray<Umbra::Vector3,BSScrapArrayAllocator>::~BSTArray<Umbra::Vector3,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1427b3cd0 {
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
}   // namespace f4m_1427b3cd0

// @f4 0x1427b3d40
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *,N   bstscattertable.h:1024
namespace f4m_1427b3d50 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace f4m_1427b3d50

// @f4 0x1427b3e90
// BSTSmartPointer<BSPrecomputedVisibility::TomeCollection,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BSPrecomputedVisibility::TomeCollection,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_1427b3ea0 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void BSPrecomputedVisibility_TomeCollection_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_dtor(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    BSPrecomputedVisibility_TomeCollection_dtor(object);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, object, false);
}
}   // namespace f4m_1427b3ea0

// @f4 0x1427b3f10
// BSPrecomputedVisibility::BackgroundQuery::~BackgroundQuery   bsprecomputedvisibility.cpp:1006
namespace f4m_1427b3f20 {
struct Object;

struct Object
{
	char pad00[0x19200];
	unsigned __int64 u19200;
	unsigned __int64 u19208;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);
void Umbra_Query_dtor(Object*);

void BSPrecomputedVisibility_BackgroundQuery_dtor(Object* apThis)
{
	unsigned __int64 v0 = apThis->u19208;
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)(apThis->u19200), true);
	Umbra_Query_dtor(apThis);
}
}   // namespace f4m_1427b3f20

// @f4 0x1427b3fa0
// BSPrecomputedVisibility::BackgroundShadowQuery::~BackgroundShadowQuery   bsprecomputedvisibility.cpp:914
namespace f4m_1427b3fb0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct Object_1427b3a30 {
    char pad00[0x19000];
    void* pointer;   // 19000
    char member[0x20];  // 19008
    void* other;     // 19028
    uint32_t count;  // 19030
    int32_t index;   // 19034
};
void Umbra_Query_dtor(Object_1427b3a30* object);

// Frees the block at +0x19028 on the engine heap, then destroys the rest (Umbra_Query_dtor).
void BSPrecomputedVisibility_BackgroundShadowQuery_dtor(Object_1427b3a30* object)
{
    if (object->other) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object->other, true);
    }
    Umbra_Query_dtor(object);
}
}   // namespace f4m_1427b3fb0

// @f4 0x1427b4000
// BitBuffer::~BitBuffer   bsprecomputedvisibility.h:76
namespace f4m_1427b4010 {
extern "C" void MemoryManager_UpdateInitState(void* self, void* arg);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, uint8_t flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void BitBuffer_dtor(void** self)
{
    if (*self != nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, *self, 1);
    }
}
}   // namespace f4m_1427b4010

// @f4 0x1427b40b0
// BSPrecomputedVisibility::MultiCellVisibilityData::TomeCollectionBuildTask::~TomeCollectionBuildTask
namespace f4m_1427b40c0 {
class MemoryManager;
void MultiCellVisibilityData_TomeCollectionBuildTask_dtor(uint8_t *self);
class MemoryManager {
    friend void MultiCellVisibilityData_TomeCollectionBuildTask_dtor(uint8_t *self);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void BSTArrayBase_dtor(uint8_t *);
void BSTArrayHeapAllocator_Deallocate(uint8_t *);
void BSTArrayHeapAllocator_dtor(uint8_t *);
void IOTask_dtor(uint8_t *);
void BSPrecomputedVisibility_TomeCollection_dtor(uint8_t *);
void BSTArray_DestructItems(uint8_t *, uint32_t, uint32_t);

void MultiCellVisibilityData_TomeCollectionBuildTask_dtor(uint8_t *self)
{
    struct { uint8_t *v; } w_v1;

    if (*(int64_t *)(self + 0x50) != 0) {
        BSTArray_DestructItems((uint8_t *)(self + 0x50),0,*(uint32_t *)(self + 0x60));
        BSTArrayHeapAllocator_Deallocate((uint8_t *)(self + 0x50));
        *(uint32_t *)(self + 0x60) = 0;
    }
    BSTArrayBase_dtor((uint8_t *)(self + 0x60));
    BSTArrayHeapAllocator_dtor((uint8_t *)(self + 0x50));
    w_v1.v = *(uint8_t **)(self + 0x48);
    if (w_v1.v != (uint8_t *)0x0) {
        if (_InterlockedDecrement((long *)&*(int *)w_v1.v) == 0) {
            BSPrecomputedVisibility_TomeCollection_dtor(w_v1.v);
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(w_v1.v), false);
        }
    }
    w_v1.v = *(uint8_t **)(self + 0x40);
    if (w_v1.v != (uint8_t *)0x0) {
        if (_InterlockedDecrement((long *)&*(int *)w_v1.v) == 0) {
            BSPrecomputedVisibility_TomeCollection_dtor(w_v1.v);
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(w_v1.v), false);
        }
    }
    IOTask_dtor((uint8_t *)self);
    return;
}
}   // namespace f4m_1427b40c0

// @f4 0x1427b41a0
// BSTSmartPointer<BSPrecomputedVisibility::TomeCollection,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1427b41b0 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void BSPrecomputedVisibility_TomeCollection_dtor(Counted* object);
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
            BSPrecomputedVisibility_TomeCollection_dtor(previous);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace f4m_1427b41b0

// @f4 0x1427b4220
// BSTSmartPointer<BSPrecomputedVisibility::TomeCollection,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1427b4230 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSPrecomputedVisibility_TomeCollection_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void** BSTSmartPointer_op_assign_2(void** self, long* rhs) {
    long* old = static_cast<long*>(*self);
    if (rhs != old) {
        if (rhs != nullptr) {
            _InterlockedIncrement(rhs);
        }
        *self = rhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            BSPrecomputedVisibility_TomeCollection_dtor(old);
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace f4m_1427b4230

// @f4 0x1427b4290
// NiPointer<BSPrecomputedVisibility::MultiCellVisibilityData::TomeCollectionBuildTask>::operator=   nismartpointer.h:155
namespace f4m_1427b42a0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** NiPointer_op_assign(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_1427b42a0

// @f4 0x1427b42d0
// BSPrecomputedVisibility::CellVisibilityDataRecord::operator=
namespace f4m_1427b42e0 {
struct SharedRefObject
{
    long refCount;
};

struct RefHolder
{
    SharedRefObject* object;
    uint32_t flags;
};

void BSPrecomputedVisibility_CellVisibilityData_scalar_deleting_destructor(SharedRefObject* object, int destroy);

RefHolder* BSPrecomputedVisibility_CellVisibilityDataRecord_op_assign(RefHolder* self, RefHolder* source)
{
    SharedRefObject* previous = self->object;
    SharedRefObject* incoming = source->object;

    if (incoming != previous)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        self->object = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            BSPrecomputedVisibility_CellVisibilityData_scalar_deleting_destructor(previous, 1);
    }

    self->flags = source->flags;
    return self;
}
}   // namespace f4m_1427b42e0

// @f4 0x1427b44f0
// BSPrecomputedVisibility::BackgroundQuery::`vector deleting destructor'
namespace f4m_1427b4500 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
void MemoryManager_UpdateInitState(void*,int*);
void MemoryManager_Deallocate(void*,void*,bool);

struct Object_1427b4500
{
    uint8_t unk00[0x19200];
    void* unk19200;
    void* unk19208;
    uint8_t unk19210[0x10];
};

struct Header_1427b4500
{
    int32_t count;
    int32_t unk04;
};

void Umbra_Query_dtor(Object_1427b4500* object);
void BSPrecomputedVisibility_BackgroundQuery_dtor(Object_1427b4500* objects, uint32_t flags);

static inline void EnsureAllocator_1427b4500()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState((void*)(reinterpret_cast<uint64_t*>(&DAT_1438cc980)), &DAT_1438cce00);
}

void* BSPrecomputedVisibility_BackgroundQuery_vector_deleting_destructor(Object_1427b4500* objects, uint32_t flags)
{
    if (flags & 2)
    {
        int32_t count = ((Header_1427b4500*)objects)[-1].count;
        Header_1427b4500* header = (Header_1427b4500*)objects - 1;
        Object_1427b4500* object = objects + count;
        while (--count >= 0)
        {
            --object;
            void* second = object->unk19208;
            EnsureAllocator_1427b4500();
            MemoryManager_Deallocate((void*)(reinterpret_cast<uint64_t*>(&DAT_1438cc980)), second, false);
            EnsureAllocator_1427b4500();
            MemoryManager_Deallocate((void*)(reinterpret_cast<uint64_t*>(&DAT_1438cc980)), object->unk19200, true);
            Umbra_Query_dtor(object);
        }
        if (flags & 1)
        {
            EnsureAllocator_1427b4500();
            MemoryManager_Deallocate((void*)(reinterpret_cast<uint64_t*>(&DAT_1438cc980)), header, false);
        }
        return header;
    }
    BSPrecomputedVisibility_BackgroundQuery_dtor(objects, flags);
    if (flags & 1)
    {
        EnsureAllocator_1427b4500();
        MemoryManager_Deallocate((void*)(reinterpret_cast<uint64_t*>(&DAT_1438cc980)), objects, false);
    }
    return objects;
}
}   // namespace f4m_1427b4500

// @f4 0x1427b47b0
// BSTScatterTableEntry<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy>::`scalar deleting destructor'
namespace f4m_1427b47c0 {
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

void* BSTScatterTableEntry_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1427b47c0

// @f4 0x1427b4800
// BSPrecomputedVisibility::CellVisibilityDataRecord::`scalar deleting destructor'
namespace f4m_1427b4810 {
extern "C" void BSPrecomputedVisibility_CellVisibilityData_scalar_deleting_destructor(void* self, int flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_141472ad0_Struct
{
    long* refCount;
};

extern "C" FUN_141472ad0_Struct* BSPrecomputedVisibility_CellVisibilityDataRecord_scalar_deleting_destructor(FUN_141472ad0_Struct* self, int flags)
{
    long* rc = self->refCount;
    if (rc != nullptr) {
        if (_InterlockedDecrement(rc) == 0) {
            BSPrecomputedVisibility_CellVisibilityData_scalar_deleting_destructor(rc, 1);
        }
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1427b4810

// @f4 0x1427b4870
// BSPrecomputedVisibility::MultiCellVisibilityData::`scalar deleting destructor'
namespace f4m_1427b4880 {
extern "C" {
void BSPrecomputedVisibility_MultiCellVisibilityData_dtor(void* self, uint32_t flags);
void MemoryManager_UpdateInitState(void* a, uint32_t* b);
void MemoryManager_Deallocate(void* a, void* sink, uint32_t c);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

// BSPrecomputedVisibility_MultiCellVisibilityData_scalar_deleting_destructor: constructor with optional event registration.
void* BSPrecomputedVisibility_MultiCellVisibilityData_scalar_deleting_destructor(void* self, uint32_t flags)
{
    BSPrecomputedVisibility_MultiCellVisibilityData_dtor(self, flags);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1427b4880

// @f4 0x1427b48d0
// BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate::`scalar deleting destructor'
namespace f4m_1427b48e0 {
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

void* MultiCellVisibilityData_PendingDynamicObjectUpdate_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1427b48e0

// @f4 0x1427b4940
// Umbra::QueryExt::`scalar deleting destructor'
namespace f4m_1427b4950 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void Umbra_Query_dtor(void*, int);

void* Umbra_QueryExt_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Umbra_Query_dtor(apArg1, apArg2);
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
}   // namespace f4m_1427b4950

// @f4 0x1427b49a0
// BSPrecomputedVisibility::TomeCollection::`scalar deleting destructor'
namespace f4m_1427b49b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPrecomputedVisibility_TomeCollection_dtor(void*, int);

void* BSPrecomputedVisibility_TomeCollection_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSPrecomputedVisibility_TomeCollection_dtor(apArg1, apArg2);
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
}   // namespace f4m_1427b49b0

// @f4 0x1427b4a00
// Umbra::TomeCollection::`scalar deleting destructor'
namespace f4m_1427b4a10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void Umbra_TomeCollection_dtor(void*, int);

void* Umbra_TomeCollection_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Umbra_TomeCollection_dtor(apArg1, apArg2);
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
}   // namespace f4m_1427b4a10

// @f4 0x1427b4a60
// BSPrecomputedVisibility::MultiCellVisibilityData::TomeCollectionBuildTask::`scalar deleting destructor'
namespace f4m_1427b4a70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MultiCellVisibilityData_TomeCollectionBuildTask_dtor(void*, int);

void* MultiCellVisibilityData_TomeCollectionBuildTask_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MultiCellVisibilityData_TomeCollectionBuildTask_dtor(apArg1, apArg2);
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
}   // namespace f4m_1427b4a70

// @f4 0x1427b4ae0
// BSTArray<Umbra::Tome const *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1427b4af0 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_Add_2(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_1427b4af0

// @f4 0x1427b4b40
// BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1427b4b50 {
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
};

struct Elem2_0
{
	Type3_0* p0;
	unsigned int u8;
	char pad0c[0x4];
};

struct Type3_0
{
	volatile long u0;
};



unsigned int BSTArray_Add_3(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x10);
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
	_InterlockedIncrement(&v3->u0);
	}
	v2->u8 = apArg1->u8;
	}
	}
	return v1;
}
}   // namespace f4m_1427b4b50

// @f4 0x1427b4bc0
// BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord,BSTArrayHeapAllocator>::Add   bstarray.inl:616
namespace f4m_1427b4bd0 {
// BSPrecomputedVisibility::CellVisibilityDataRecord  src: modding community (Buffout 4 PDB, name); layout src: reasoned (from the default constructor)
struct CellVisibilityDataRecord {
    CellVisibilityDataRecord() : data(0) {}

    void* data;  // src: reasoned (cleared by the constructor)
    uint64_t unset08;  // src: reasoned (not set by the constructor)
};

// BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>
struct CellVisibilityDataRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add();  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a default item at the end; returns its index, or -1 when the block could not grow.
uint32_t CellVisibilityDataRecordArray::Add()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CellVisibilityDataRecord));
    if (index != (uint32_t)-1) {
        new (&static_cast<CellVisibilityDataRecord*>(data)[index]) CellVisibilityDataRecord;
    }
    return index;
}
}   // namespace f4m_1427b4bd0

// @f4 0x1427b4c10
// BSTArray<BSPreCulledObjects::ObjectRecord,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1427b4c20 {
// One element of the array: two words.  src: reasoned name
struct PairEntry
{
    void* first;
    void* second;
};

// BSTArray<PairEntry, BSTArrayHeapAllocator>
struct PairEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a copy of the element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_Add_4(PairEntryArray* array, const PairEntry& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(value));
    if (index != uint32_t(-1))
        ::new (static_cast<PairEntry*>(array->data) + index) PairEntry(value);
    return index;
}
}   // namespace f4m_1427b4c20

// @f4 0x1427b4c80
// BSTArray<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1427b4c90 {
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
	unsigned char u8;
};

struct Elem2_0
{
	Type3_0* p0;
	unsigned char u8;
	char pad09[0x7];
};

struct Type3_0
{
	char pad00[0x8];
	volatile long u8;
};



unsigned int BSTArray_Add_5(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x10);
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
	_InterlockedIncrement(&v3->u8);
	}
	v2->p0 = v3;
	v2->u8 = (unsigned char)apArg1->u8;
	}
	}
	return v1;
}
}   // namespace f4m_1427b4c90

// @f4 0x1427b4d00
// BSTArray<Umbra::Vector3,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1427b4d10 {
// Umbra::Vector3
struct Umbra_Vector3 {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};
class ScrapHeap;

// BSTArray<Umbra::Vector3, BSScrapArrayAllocator>
struct Umbra_Vector3ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const Umbra_Vector3& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t Umbra_Vector3ArrayScrap::Add(const Umbra_Vector3& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Umbra_Vector3));
    if (index != (uint32_t)-1) {
        new (&static_cast<Umbra_Vector3*>(data)[index]) Umbra_Vector3(item);
    }
    return index;
}
}   // namespace f4m_1427b4d10

// @f4 0x1427b4d80
// BSTArray<Umbra::Vector3,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1427b4d90 {
// Umbra::Vector3
struct Umbra_Vector3 {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};

// BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>
struct Umbra_Vector3Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const Umbra_Vector3& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t Umbra_Vector3Array::Add(const Umbra_Vector3& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Umbra_Vector3));
    if (index != (uint32_t)-1) {
        new (&static_cast<Umbra_Vector3*>(data)[index]) Umbra_Vector3(item);
    }
    return index;
}
}   // namespace f4m_1427b4d90

// @f4 0x1427b4e00
// BSTObjectArena<BSPreCulledObjects::ObjectRecord,BSTObjectArenaScrapAlloc,512>::Add   bstobjectarena.h:176
namespace f4m_1427b4e10 {
struct Pair_1427b4e10
{
    uint64_t first;
    uint64_t second;
};

struct Container_1427b4e10
{
    char pad00[0x38];
    uint32_t count;         // 0x38

    uint32_t BSTObjectArena_Add(const Pair_1427b4e10* value);
};

Pair_1427b4e10* BSTObjectArena_Reserve(Container_1427b4e10* self);

uint32_t Container_1427b4e10::BSTObjectArena_Add(const Pair_1427b4e10* value)
{
    Pair_1427b4e10* slot = BSTObjectArena_Reserve(this);
    if (slot)
    {
        slot->first = value->first;
        slot->second = value->second;
    }
    return count - 1;
}
}   // namespace f4m_1427b4e10

// @f4 0x1427b4e50
// BSTArray<Umbra::Tome const *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1427b4e60 {
struct Umbra_Tome;  // Umbra::Tome
class ScrapHeap;

// BSTArray<Umbra::Tome*, BSScrapArrayAllocator>
struct Umbra_TomePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Umbra_TomePtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Umbra_Tome*));
}
}   // namespace f4m_1427b4e60

// @f4 0x1427b4e90
// BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1427b4ea0 {
struct BSPrecomputedVisibility_CellVisibilityDataRecord;  // BSPrecomputedVisibility::CellVisibilityDataRecord

// BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>
struct BSPrecomputedVisibility_CellVisibilityDataRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPrecomputedVisibility_CellVisibilityDataRecordArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSPrecomputedVisibility::CellVisibilityDataRecord) */);
}
}   // namespace f4m_1427b4ea0

// @f4 0x1427b4ed0
// BSTArray<BSPreCulledObjects::ObjectRecord,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1427b4ee0 {
struct BSPreCulledObjects_ObjectRecord;  // BSPreCulledObjects::ObjectRecord

// BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>
struct BSPreCulledObjects_ObjectRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPreCulledObjects_ObjectRecordArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSPreCulledObjects::ObjectRecord) */);
}
}   // namespace f4m_1427b4ee0

// @f4 0x1427b4f10
// BSTArray<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1427b4f20 {
struct BSPrecomputedVisibility_MultiCellVisibilityData_PendingDynamicObjectUpdate;  // BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate

// BSTArray<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate, BSTArrayHeapAllocator>
struct BSPrecomputedVisibility_MultiCellVisibilityData_PendingDynamicObjectUpdateArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPrecomputedVisibility_MultiCellVisibilityData_PendingDynamicObjectUpdateArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate) */);
}
}   // namespace f4m_1427b4f20

// @f4 0x1427b4f50
// BSTArray<Umbra::Vector3,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1427b4f60 {
struct Umbra_Vector3;  // Umbra::Vector3
class ScrapHeap;

// BSTArray<Umbra::Vector3, BSScrapArrayAllocator>
struct Umbra_Vector3ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Umbra_Vector3ArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(Umbra::Vector3) */);
}
}   // namespace f4m_1427b4f60

// @f4 0x1427b4f90
// BSTArray<Umbra::Vector3,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1427b4fa0 {
struct Umbra_Vector3;  // Umbra::Vector3

// BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>
struct Umbra_Vector3Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Umbra_Vector3Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(Umbra::Vector3) */);
}
}   // namespace f4m_1427b4fa0

// @f4 0x1427b4fd0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy> >::Allocate   bstscattertable.h:1665
namespace f4m_1427b4fe0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1427b4fe0

// @f4 0x1427b5060
// BSTArray<Umbra::Tome const *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1427b5070 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1427b5070

// @f4 0x1427b5090
// BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1427b50a0 {
// BSTArray_Clear_2: empties a heap array: when it has a buffer, destroys its elements (BSTArray_DestructItems over the whole
// range), gives the buffer back when asked, and sets the size to 0. The array uses include/ BSTArray.h; the owning
// struct is a private stand-in in own words.

struct ElementArray
{
    void BSTArray_Clear_2(bool release);
    void BSTArray_DestructItems(uint32_t first, uint32_t count);   // destroys a range of elements

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void ElementArray::BSTArray_Clear_2(bool release)
{
    if (allocator.data)
    {
        BSTArray_DestructItems(0, base.size);
        if (release)
            allocator.Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_1427b50a0

// @f4 0x1427b50d0
// BSTArray<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1427b50e0 {
struct RefBase_1427b50e0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_1427b50e0 {
    RefBase_1427b50e0* obj;
};
struct Elem16_1427b50e0 {
    RefBase_1427b50e0* obj;
    uint64_t unk08;
};

struct ScrapArr_1427b50e0 {
    Elem16_1427b50e0* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear_3(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1427b50e0::BSTArray_Clear_3(bool freeMem) {
    Elem16_1427b50e0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1427b50e0

// @f4 0x1427b5150
// BSTArray<Umbra::Vector3,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1427b5160 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_4(bool enable);
};

void NiCamera::BSTArray_Clear_4(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1427b5160

// @f4 0x1427b51d0
// BSPrecomputedVisibility::BackgroundQuery::CombineResult   bsprecomputedvisibility.cpp:1032
namespace f4m_1427b51e0 {
class Bits_1427b51e0
{
public:
    void BSPrecomputedVisibility_BackgroundQuery_CombineResult(const Bits_1427b51e0* other);

    char pad00[0x19200];
    uint32_t* words;            // 0x19200
    void* tree;                 // 0x19208
    uint32_t count;             // 0x19210
    uint32_t pad19214;
    int numBits;                // 0x19218
};

void Umbra_OcclusionBuffer_combine(void* dst, void* src) throw();

void Bits_1427b51e0::BSPrecomputedVisibility_BackgroundQuery_CombineResult(const Bits_1427b51e0* other)
{
    Umbra_OcclusionBuffer_combine(tree, other->tree);
    uint32_t* dst = words;
    const uint32_t* src = other->words;
    for (int i = 0; i < (numBits + 31) / 32; ++i)
        dst[i] |= src[i];
    if (other->count)
        count = other->count;
}
}   // namespace f4m_1427b51e0

// @f4 0x1427b52c0
// BSPrecomputedVisibility::ConvertNiTransformToUmbra4x4   bsprecomputedvisibility.cpp:686
namespace f4m_1427b52d0 {
struct MatrixRow
{
    float x;
    float y;
    float z;
    float w;
};

struct SourceTransform
{
    MatrixRow rows[3];
    NiPoint3 position;
};

struct TargetTransform
{
    MatrixRow rows[3];
    MatrixRow position;
};

// Copies a transform into a 4x4 form with rows 0 and 2 exchanged; rows get w = 0, the position w = 1.
void BSPrecomputedVisibility_ConvertNiTransformToUmbra4x4(const SourceTransform* source, TargetTransform* target)
{
    float x0 = source->rows[0].x;
    float y0 = source->rows[0].y;
    float z0 = source->rows[0].z;
    float x1 = source->rows[1].x;
    float y1 = source->rows[1].y;
    float z1 = source->rows[1].z;
    float x2 = source->rows[2].x;
    float y2 = source->rows[2].y;
    float z2 = source->rows[2].z;
    target->rows[0].w = 0.0f;
    target->rows[1].w = 0.0f;
    target->rows[2].w = 0.0f;
    target->rows[0].x = x2;
    target->rows[0].y = y2;
    target->rows[0].z = z2;
    target->rows[1].x = x1;
    target->rows[1].y = y1;
    target->rows[1].z = z1;
    target->rows[2].x = x0;
    target->rows[2].y = y0;
    target->rows[2].z = z0;
    target->position.x = source->position.x;
    target->position.y = source->position.y;
    target->position.z = source->position.z;
    target->position.w = 1.0f;

}
}   // namespace f4m_1427b52d0

// @f4 0x1427b5380
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy> >::Deallocate   bstscattertable.h:1666
namespace f4m_1427b5390 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1427b5390

// @f4 0x1427b53f0
// BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1427b5400 {
class MemoryManager {
public:
    void Deallocate(void*, bool);
    static MemoryManager& GetSingleton();
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);

inline MemoryManager& MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

namespace Umbra { class Tome; }
namespace BSPrecomputedVisibility {
class CellVisibilityData {
public:
    long refCount;
    Umbra::Tome* tome;
    ~CellVisibilityData() {
        if (tome) {
            MemoryManager::GetSingleton().Deallocate(tome, true);
            tome = 0;
        }
    }
    static void operator delete(void* p) {
        MemoryManager::GetSingleton().Deallocate(p, false);
    }
};
struct CellVisibilityDataRecord {
    CellVisibilityData* visibilityData;
    unsigned cellID;
    ~CellVisibilityDataRecord() {
        CellVisibilityData* old = visibilityData;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
};
}

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x1427b5400
void BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    typedef BSPrecomputedVisibility::CellVisibilityDataRecord Record;
    Record* next = static_cast<Record*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~Record();
}
}   // namespace f4m_1427b5400

// @f4 0x1427b54c0
// BSTArray<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1427b54d0 {
// BSTArray<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate,
// BSTArrayHeapAllocator>::DestructItems  // src: PDB 1.10.155
// Releases the intrusive reference held by each pending dynamic-object update.

// Object referenced by a pending update: vtable, intrusive reference count, then payload.  // src: PDB 1.10.155
struct PendingObject  // src: PDB 1.10.155
{
    virtual void firstVirtual();
    virtual void ReleaseRef();
    volatile long m_uiRefCount;  // src: PDB 1.10.155
};

void BSTArray_DestructItems_2(BSTArrayHeapAllocator* pArray, unsigned int aiStartIndex, unsigned int aiCount)
{
    // One pending update is 16 bytes: an intrusive object pointer and a removal flag.  // src: PDB 1.10.155
    PendingObject** pUpdate = reinterpret_cast<PendingObject**>((char*)pArray->data + (size_t)aiStartIndex * 16);
    if (aiCount != 0)
    {
        unsigned __int64 remaining = aiCount;
        do
        {
            PendingObject* pObject = *pUpdate;
            if (pObject != nullptr && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
                pObject->ReleaseRef();
            pUpdate += 2;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_1427b54d0

// @f4 0x1427b55b0
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *,N   bstscattertable.h:1133
namespace f4m_1427b55c0 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct _1427b55c0_Entry {
    uint64_t val;
    _1427b55c0_Entry* next;
};

struct _1427b55c0_Table {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    _1427b55c0_Entry* sentinel;
    uint64_t f18;
    _1427b55c0_Entry* entries;

    // Looks up a 64-bit key in the scatter table and stores it on hit.
    // src: reasoned name
    bool Find_1427b55c0(const uint64_t* key, uint64_t* out);
};

bool _1427b55c0_Table::Find_1427b55c0(const uint64_t* key, uint64_t* out) {
    uint32_t h;
    BSCRC32_GenerateCRC(&h, *key, 0);
    _1427b55c0_Entry* found = 0;
    if (entries) {
        _1427b55c0_Entry* cur = &entries[h & (capacity - 1)];
        if (cur && cur->next) {
            uint64_t k = *key;
            do {
                if (cur->val == k) {
                    found = cur;
                    break;
                }
                cur = cur->next;
            } while (cur && cur != sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *out = found->val;
    }
    return ok;
}
}   // namespace f4m_1427b55c0

// @f4 0x1427b5640
// BSTSetBase<BSTSetTraits<NiAVObject *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::GetIsElement   bstset.h:68
namespace f4m_1427b5650 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_1427b5650 { uint64_t key; ScatterEntry_1427b5650* next; };

struct ScatterTable_1427b5650 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_1427b5650* sentinel;
    uint8_t pad18[8];
    ScatterEntry_1427b5650* entries;

    __forceinline ScatterEntry_1427b5650* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        ScatterEntry_1427b5650* result = 0;
        if (entries) {
            ScatterEntry_1427b5650* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_1427b5650 {
    uint8_t pad0[0x8];
    ScatterTable_1427b5650 table;
};

// src: reasoned name (hash-set membership test)
bool ScatterSetContains_1427b5650(Owner_1427b5650* owner, const uint64_t& key)
{
    return owner->table.find(key) ? true : false;
}
}   // namespace f4m_1427b5650

// @f4 0x1427b56e0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *   bstscattertable.h:236
namespace f4m_1427b56f0 {
struct HashEntry_1427b56f0
{
    uint64_t value;     // 00
    HashEntry_1427b56f0* next;    // 08
};

struct HashTable_1427b56f0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_1427b56f0* BSTScatterTableKernel_GetNewEntry(HashTable_1427b56f0* table, HashEntry_1427b56f0* entries)
{
    HashEntry_1427b56f0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_1427b56f0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_1427b56f0

// @f4 0x1427b5730
// BSPrecomputedVisibility::GetOcclusionObjectID   bsprecomputedvisibility.h:330
namespace f4m_1427b5740 {
// Keeps the low 24 bits and sets the top seven.
uint32_t BSPrecomputedVisibility_GetOcclusionObjectID(uint32_t value)
{
    return (value & 0xFFFFFF) | 0xFE000000;
}
}   // namespace f4m_1427b5740

// @f4 0x1427b5740
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *   bstscattertable.h:171
namespace f4m_1427b5750 {
// BSTScatterTableKernel_GetOccupied: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_1427b5750 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_1427b5750(const Entry_1427b5750* a_it, const Entry_1427b5750* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_1427b5750* BSTScatterTableKernel_GetOccupied(Entry_1427b5750* a_begin, Entry_1427b5750* a_end)
{
    while (IsEmpty_1427b5750(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_1427b5750

// @f4 0x1427b5760
// BSPrecomputedVisibility::CellVisibilityData::GetUmbraTome   bsprecomputedvisibility.h:169
namespace f4m_1427b5770 {
// Answers the block's secondary link.
void* BSPrecomputedVisibility_CellVisibilityData_GetUmbraTome(void** block)
{
    return block[1];
}
}   // namespace f4m_1427b5770

// @f4 0x1427b5770
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *   bstscattertable.h:217
namespace f4m_1427b5780 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_1427b5780

// @f4 0x1427b5790
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *   bstscattertable.h:215
namespace f4m_1427b57a0 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_2(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_1427b57a0

// @f4 0x1427b57b0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *   bstscattertable.h:213
namespace f4m_1427b57c0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1427b57c0

// @f4 0x1427b57c0
// BSTSingletonSDM<BSPrecomputedVisibility::MultiCellVisibilityData,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_1427b57d0 {
extern unsigned char DAT_14671ec50[];
extern void* DAT_1458d0aa8;
void* BSPrecomputedVisibility_MultiCellVisibilityData_ctor(void*);

void BSTSingletonSDM_InitSDM()
{
    if (DAT_1458d0aa8 == 0)
    {
        DAT_1458d0aa8 = BSPrecomputedVisibility_MultiCellVisibilityData_ctor(DAT_14671ec50);
    }
}
}   // namespace f4m_1427b57d0

// @f4 0x1427b57f0
// BSTSingletonSDMBase<BSTSDMTraits<BSPrecomputedVisibility::MultiCellVisibilityData,BSTSingletonSDMOpStaticBuffer<BSPrecomputedVisibility::MultiCellVisibilityData> > >::InitSDM   bstsingleton.h:101
namespace f4m_1427b5800 {
extern unsigned char DAT_14671ec50[];
extern void* DAT_1458d0aa8;
void* BSPrecomputedVisibility_MultiCellVisibilityData_ctor(void*);

void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_1458d0aa8 == 0)
    {
        DAT_1458d0aa8 = BSPrecomputedVisibility_MultiCellVisibilityData_ctor(DAT_14671ec50);
    }
}
}   // namespace f4m_1427b5800

// @f4 0x1427b5820
// BSTArray<Umbra::Vector3,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1427b5830 {
// BSTArray_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 12-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_1427b5830 {
    void BSTArray_InitialReserve(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array_1427b5830::BSTArray_InitialReserve(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 12);
}
}   // namespace f4m_1427b5830

// @f4 0x1427b5880
// BSTSingletonSDM<BSPrecomputedVisibility::MultiCellVisibilityData,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_1427b5890 {
extern void* DAT_1458d0aa8;
void BSPrecomputedVisibility_MultiCellVisibilityData_dtor(void*);

void BSTSingletonSDM_KillSDM()
{
    if (DAT_1458d0aa8 != 0)
    {
        BSPrecomputedVisibility_MultiCellVisibilityData_dtor(DAT_1458d0aa8);
        DAT_1458d0aa8 = 0;
    }
}
}   // namespace f4m_1427b5890

// @f4 0x1427b58b0
// BSTSingletonSDMBase<BSTSDMTraits<BSPrecomputedVisibility::MultiCellVisibilityData,BSTSingletonSDMOpStaticBuffer<BSPrecomputedVisibility::MultiCellVisibilityData> > >::KillSDM   bstsingleton.h:128
namespace f4m_1427b58c0 {
extern void* DAT_1458d0aa8;
void BSPrecomputedVisibility_MultiCellVisibilityData_dtor(void*);

void BSTSingletonSDMBase_KillSDM()
{
    if (DAT_1458d0aa8 != 0)
    {
        BSPrecomputedVisibility_MultiCellVisibilityData_dtor(DAT_1458d0aa8);
        DAT_1458d0aa8 = 0;
    }
}
}   // namespace f4m_1427b58c0

// @f4 0x1427b58e0
// BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1427b58f0 {
struct BSPrecomputedVisibility_CellVisibilityDataRecord;  // BSPrecomputedVisibility::CellVisibilityDataRecord

// BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>
struct BSPrecomputedVisibility_CellVisibilityDataRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSPrecomputedVisibility_CellVisibilityDataRecordArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BSPrecomputedVisibility::CellVisibilityDataRecord) */);
}
}   // namespace f4m_1427b58f0

// @f4 0x1427b5910
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *   bstscattertable.h:148
namespace f4m_1427b5920 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1427b5920

// @f4 0x1427b5920
// BSTObjectArena<BSPreCulledObjects::ObjectRecord,BSTObjectArenaScrapAlloc,512>::PageEnd   bstobjectarena.h:66
namespace f4m_1427b5930 {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEnd(Obj* self) { return (Obj*)((char*)self + 0x2000); }
}   // namespace f4m_1427b5930

// @f4 0x1427b5930
// BSPrecomputedVisibility::BackgroundQuery::PopulateObjects   bsprecomputedvisibility.cpp:1052
namespace f4m_1427b5940 {
extern "C" int Umbra_IndexList_getSize(void* self);
extern "C" void Umbra_IndexList_setSize(void* self, int count);
extern "C" void* Umbra_IndexList_getPtr(void* self);

struct Cls_1427b5940 {
    uint8_t unk00[0x19200];
    uint32_t* unk_19200;
    uint8_t unk_19208[0x10];
    int unk_19218;
};

extern "C" void BSPrecomputedVisibility_BackgroundQuery_PopulateObjects(Cls_1427b5940* self, void* other)
{
    uint32_t* bits = self->unk_19200;
    int i = 0;
    if (self->unk_19218 > 0) {
        do {
            int64_t word = (int64_t)i >> 5;
            uint32_t mask = 1U << (i & 0x1f);
            if (bits[word] & mask) {
                int n = Umbra_IndexList_getSize(other);
                Umbra_IndexList_setSize(other, n + 1);
                int m = Umbra_IndexList_getSize(other);
                int64_t off = (int64_t)m * 4 - 4;
                uint8_t* arr = static_cast<uint8_t*>(Umbra_IndexList_getPtr(other));
                *reinterpret_cast<int*>(arr + off) = i;
            }
            ++i;
        } while (i < self->unk_19218);
    }
}
}   // namespace f4m_1427b5940

// @f4 0x1427b5a80
// BSPrecomputedVisibility::BackgroundQuery::Query   bsprecomputedvisibility.cpp:1013
namespace f4m_1427b5a90 {
extern void* BSPrecomputedVisibility_DoorStateData_pDoors;
extern uint8_t BSPrecomputedVisibility_bUseCameraBufferZone;
extern uint8_t BSPrecomputedVisibility_bUseCameraZShift;
extern float BSPrecomputedVisibility_fUncertaintyDistance;
extern float DAT_1438c41b8;
extern float BSPrecomputedVisibility_fAccurateOcclusionThreshold;

void Umbra_Query_setGateStates(void* self, void* arg);
void Umbra_Visibility_ctor(void* state);
void Umbra_Visibility_setOutputBuffer(void* state, void* value);
void Umbra_Visibility_setOutputObjectMask(void* state, void* value);
int Umbra_Query_queryPortalVisibility(void* self, int mode, void* state, void* block, float a, float b, void* c, uint32_t d, int e, int f);

int BSPrecomputedVisibility_BackgroundQuery_Query(uint8_t* self)
{
    uint8_t state[0x80];
    if (BSPrecomputedVisibility_DoorStateData_pDoors) {
        Umbra_Query_setGateStates(self, BSPrecomputedVisibility_DoorStateData_pDoors);
    }
    Umbra_Visibility_ctor(state);
    Umbra_Visibility_setOutputBuffer(state, *(void**)(self + 0x19208));
    Umbra_Visibility_setOutputObjectMask(state, *(void**)(self + 0x19200));
    int mode = BSPrecomputedVisibility_bUseCameraBufferZone ? 2 : 0;
    float a = BSPrecomputedVisibility_bUseCameraZShift ? DAT_1438c41b8 : BSPrecomputedVisibility_fUncertaintyDistance;
    int result = Umbra_Query_queryPortalVisibility(self, mode, state, self + 0x19000, a, BSPrecomputedVisibility_fAccurateOcclusionThreshold, 0, *(uint32_t*)(self + 0x19214), 4, 0);
    *(int*)(self + 0x19210) = result;
    return result;
}
}   // namespace f4m_1427b5a90

// @f4 0x1427b5b50
// BSPrecomputedVisibility::BackgroundShadowQuery::Query   bsprecomputedvisibility.cpp:950
namespace f4m_1427b5b60 {
extern "C" void Umbra_QueryExt_queryStaticShadowCasters(void* self, void* a2, void* a3, uint32_t a4, uint32_t a5, uint32_t a6, uint64_t a7);

extern "C" void BSPrecomputedVisibility_BackgroundShadowQuery_Query(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint32_t v = *reinterpret_cast<uint32_t*>(p + 0x19034);
    void* q = *reinterpret_cast<void**>(p + 0x19000);
    Umbra_QueryExt_queryStaticShadowCasters(self, q, p + 0x19008, 0, v, 5, 0);
}
}   // namespace f4m_1427b5b60

// @f4 0x1427b5b90
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *,N   bstscattertable.h:916
namespace f4m_1427b5ba0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_FUN_1427b5ba0
{
    unsigned __int64 key;
    Entry_FUN_1427b5ba0* next;
};

struct Table_FUN_1427b5ba0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_1427b5ba0* entries;
};

void BSTScatterTableKernel_SetAt_2(Table_FUN_1427b5ba0* table, Entry_FUN_1427b5ba0* entries, unsigned int hash, Entry_FUN_1427b5ba0* source);

void BSTScatterTableBase_Rehash_2(Table_FUN_1427b5ba0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_1427b5ba0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_1427b5ba0* entries = (Entry_FUN_1427b5ba0*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_1427b5ba0), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_1427b5ba0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_2(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1427b5ba0

// @f4 0x1427b5ca0
// BSTSmartPointerIntrusiveRefCount<BSPrecomputedVisibility::TomeCollection>::Release   bstsmartpointer.h:428
namespace f4m_1427b5cb0 {
class MemoryManager;

struct ReferencedResourceStorag1427b5cb0 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void BSPrecomputedVisibility_TomeCollection_dtor(ReferencedResourceStorag1427b5cb0* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_1427b5cb0(ReferencedResourceStorag1427b5cb0* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        BSPrecomputedVisibility_TomeCollection_dtor(resource);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_1427b5cb0

// @f4 0x1427b5d10
// BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1427b5d20 {
struct FUN_1427b5d20_Array {
    void* data;
    uint32_t capacity;
    uint32_t pad;
    BSTArrayBase base;
};

void BSTArray_DestructItems(FUN_1427b5d20_Array* array, uint32_t index, uint32_t count);

// Destroys and removes a range of 16-byte elements, shifting the tail down.
void BSTArray_Remove(FUN_1427b5d20_Array* array, uint32_t index, uint32_t count)
{
    if (count == array->base.size) {
        if (array->data) {
            BSTArray_DestructItems(array, 0, array->base.size);
            array->base.size = 0;
        }
    } else {
        BSTArray_DestructItems(array, index, count);
        array->base.MoveItems(array->data, index, index + count, array->base.size - index - count, 0x10);
        array->base.size -= count;
    }
}
}   // namespace f4m_1427b5d20

// @f4 0x1427b5da0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *   bstscattertable.h:691
namespace f4m_1427b5db0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_1427b5db0

// @f4 0x1427b5dc0
// BSTSetBase<BSTSetTraits<NiAVObject *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::RemoveElement   bstset.h:84
namespace f4m_1427b5dd0 {
struct UnkTable_1427b5dd0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1427b5dd0
{
    uint64_t unk00;
    UnkTable_1427b5dd0 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_1427b5dd0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTSetBase_RemoveElement(UnkOwner_1427b5dd0* owner, uint64_t* key)
{
    UnkTable_1427b5dd0* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1427b5dd0

// @f4 0x1427b5e10
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *,N   bstscattertable.h:1159
namespace f4m_1427b5e20 {
// The owning hash table; its entry block hangs off the object.  src: reasoned name
struct HashTableOwner {
    uint8_t unknown00[0x20];
    void* entries;   // 0x20
};

// The tag the removal helper takes but does not use.  src: reasoned name
struct RemoveTag {
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(HashTableOwner* owner, void* entries, uint32_t hash, const uint64_t* key, const RemoveTag& tag);

// Hashes the key and erases its entry.  src: reasoned name
void eraseEntry(HashTableOwner* owner, const uint64_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    RemoveTag tag;
    BSTScatterTableKernel_ConditionalRemoveAt(owner, owner->entries, hash, key, tag);
}
}   // namespace f4m_1427b5e20

// @f4 0x1427b5e60
// BSTObjectArena<BSPreCulledObjects::ObjectRecord,BSTObjectArenaScrapAlloc,512>::Reserve   bstobjectarena.h:72
namespace f4m_1427b5e70 {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x2000];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x2000) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x2008);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x10;
    return slot;
}
}   // namespace f4m_1427b5e70

// @f4 0x1427b5ef0
// BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1427b5f00 {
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
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 16);
}
}   // namespace f4m_1427b5f00

// @f4 0x1427b5f30
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *   bstscattertable.h:370
namespace f4m_1427b5f40 {
struct SetEntry
{
    uint64_t key;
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

extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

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
}   // namespace f4m_1427b5f40

// @f4 0x1427b60d0
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *,N   bstscattertable.h:1077
namespace f4m_1427b60e0 {
struct HashMap_1427b60e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1427b60e0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_1427b60e0* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_1427b60e0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_1427b60e0

// @f4 0x1427b61b0
// BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1427b61c0 {
namespace BSPrecomputedVisibility
{
    struct CellVisibilityDataRecord
    {
        CellVisibilityDataRecord() : first(0) {}

        uint64_t first;
        uint64_t second;
    };
}

bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* a, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* a, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t aiNewSize);
private:
    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* p = (T*)data + index;
        if (count) {
            size_t i = count;
            do {
                new (p) T;
                ++p;
            } while (--i);
        }
    }
    void DestructItems(uint32_t index, uint32_t count);
};

// src: PC_PDB_2019 0x1427b61c0
template <>
bool BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (data) {
            DestructItems(0, size);
            size = 0;
        }
    } else if (aiNewSize == size) {
        ok = true;
    } else {
        if (aiNewSize > capacity) {
            if (capacity == 0)
                ok = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(BSPrecomputedVisibility::CellVisibilityDataRecord));
            else
                ok = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(BSPrecomputedVisibility::CellVisibilityDataRecord));
            if (ok)
                ConstructDefaultItems(size, aiNewSize - size);
        } else if (aiNewSize < size) {
            DestructItems(aiNewSize, size - aiNewSize);
        } else {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    }
    if (ok)
        size = aiNewSize;
    return ok;
}
}   // namespace f4m_1427b61c0

// @f4 0x1427b62b0
// BitBuffer::SetSize   bsprecomputedvisibility.h:85
namespace f4m_1427b62c0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

struct PackedStateBuffer
{
    void* data;
    int32_t capacity;

    void BitBuffer_SetSize(int32_t count);
};

void PackedStateBuffer::BitBuffer_SetSize(int32_t count)
{
    int32_t bytes = static_cast<int32_t>((static_cast<uint64_t>(count) + 3) >> 2);
    if (bytes > capacity || !data)
    {
        if (data)
            MemoryManager_Deallocate(GetMemoryManager(), data, true);
        void* replacement = MemoryManager_Allocate(GetMemoryManager(), bytes, 16, true);
        capacity = bytes;
        data = replacement;
    }
    if (data)
        memset(data, 0, capacity);
}
}   // namespace f4m_1427b62c0

// @f4 0x1427b64c0
// Umbra::OcclusionBuffer::isAABBVisible   umbraquery.hpp:576
namespace f4m_1427b64d0 {
int32_t Umbra_OcclusionBuffer_testAABBVisibility(void* a, void* b, void* c, void* d, void* e);

// True when Umbra_OcclusionBuffer_testAABBVisibility with two null trailing arguments returns non-zero.
bool Umbra_OcclusionBuffer_isAABBVisible(void* a, void* b, void* c)
{
    return Umbra_OcclusionBuffer_testAABBVisibility(a, b, c, 0, 0) != 0;
}
}   // namespace f4m_1427b64d0

// @f4 0x142b49910
// BSPrecomputedVisibility::DoorStateData::`dynamic initializer for 'ClosedDoorSet''   bsprecomputedvisibility.cpp:812
namespace f4m_142b49920 {
void atexit_f(void (*)());
void BSPrecomputedVisibility_DoorStateData_destroy_ClosedDoorSet();

void BSPrecomputedVisibility_DoorStateData_init_ClosedDoorSet()
{
    atexit_f(BSPrecomputedVisibility_DoorStateData_destroy_ClosedDoorSet);
}
}   // namespace f4m_142b49920

// @f4 0x142b49920
// BSPrecomputedVisibility::`dynamic initializer for 'DoMultithreadedVisQuery''   bsprecomputedvisibility.cpp:268
namespace f4m_142b49930 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting BSPrecomputedVisibility_DoMultithreadedVisQuery;   // INISetting "bDoMultithreadedVisQuery:General"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void BSPrecomputedVisibility_destroy_DoMultithreadedVisQuery();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDoMultithreadedVisQuery:General": registers it with the INISettingCollection.
// src: STRING "bDoMultithreadedVisQuery:General" (the key of the setting at BSPrecomputedVisibility_DoMultithreadedVisQuery)
void InitINISetting_bDoMultithreadedVisQuery_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&BSPrecomputedVisibility_DoMultithreadedVisQuery);
    etMemContextS = uiSaved;
    atexit_f(BSPrecomputedVisibility_destroy_DoMultithreadedVisQuery);
}
}   // namespace f4m_142b49930

// @f4 0x142b49980
// BSPrecomputedVisibility::`dynamic initializer for 'bPreCulledObjectsEnabled''   bsprecomputedvisibility.cpp:265
namespace f4m_142b49990 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting BSPrecomputedVisibility_bPreCulledObjectsEnabled;   // INISetting "bPreCulledObjectsEnabled:General"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void BSPrecomputedVisibility_destroy_bPreCulledObjectsEnabled();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bPreCulledObjectsEnabled:General": registers it with the INISettingCollection.
// src: STRING "bPreCulledObjectsEnabled:General" (the key of the setting at BSPrecomputedVisibility_bPreCulledObjectsEnabled)
void InitINISetting_bPreCulledObjectsEnabled_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&BSPrecomputedVisibility_bPreCulledObjectsEnabled);
    etMemContextS = uiSaved;
    atexit_f(BSPrecomputedVisibility_destroy_bPreCulledObjectsEnabled);
}
}   // namespace f4m_142b49990

// @f4 0x142c07e40
// BSPrecomputedVisibility::DoorStateData::`dynamic atexit destructor for 'ClosedDoorSet''
namespace f4m_142c07e50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1438c4200;
void BSTScatterTableBase_dtor_2(void *object);

void BSPrecomputedVisibility_DoorStateData_destroy_ClosedDoorSet() { BSTScatterTableBase_dtor_2(&DAT_1438c4200); }
}   // namespace f4m_142c07e50

// @f4 0x142c07e50
// BSPrecomputedVisibility::`dynamic atexit destructor for 'DoMultithreadedVisQuery''
namespace f4m_142c07e60 {
struct Setting
{
    const void* const* vtable;
};

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void AddSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern const void* DAT_142c4a930[];
extern Setting BSPrecomputedVisibility_DoMultithreadedVisQuery;
extern INISettingCollection* SettingT_pCollection;
void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// Unregisters the static INI setting from the collection and destroys it.
void BSPrecomputedVisibility_destroy_DoMultithreadedVisQuery()
{
    BSPrecomputedVisibility_DoMultithreadedVisQuery.vtable = DAT_142c4a930;
    SettingT_InitCollection();
    SettingT_pCollection->RemoveSetting(&BSPrecomputedVisibility_DoMultithreadedVisQuery);
    Setting_dtor(&BSPrecomputedVisibility_DoMultithreadedVisQuery);
}
}   // namespace f4m_142c07e60

// @f4 0x142c07e90
// BSPrecomputedVisibility::`dynamic atexit destructor for 'bPreCulledObjectsEnabled''
namespace f4m_142c07ea0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* BSPrecomputedVisibility_bPreCulledObjectsEnabled;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bPreCulledObjectsEnabled:General" (the key of the setting at BSPrecomputedVisibility_bPreCulledObjectsEnabled)
void DestroyINISetting_bPreCulledObjectsEnabled_General()
{
	BSPrecomputedVisibility_bPreCulledObjectsEnabled = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&BSPrecomputedVisibility_bPreCulledObjectsEnabled));
	Setting_dtor(&BSPrecomputedVisibility_bPreCulledObjectsEnabled);
}
}   // namespace f4m_142c07ea0

// @f4 0x142c07ed0
// BSPrecomputedVisibility::`dynamic atexit destructor for 'fAccurateOcclusionThresholdDefault''
namespace f4m_142c07ee0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* BSPrecomputedVisibility_fAccurateOcclusionThresholdDefault;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fAccurateOcclusionThreshold:General" (the key of the setting at BSPrecomputedVisibility_fAccurateOcclusionThresholdDefault)
void DestroyINISetting_fAccurateOcclusionThreshold_General()
{
	BSPrecomputedVisibility_fAccurateOcclusionThresholdDefault = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&BSPrecomputedVisibility_fAccurateOcclusionThresholdDefault));
	Setting_dtor(&BSPrecomputedVisibility_fAccurateOcclusionThresholdDefault);
}
}   // namespace f4m_142c07ee0

// @f4 0x142c07f10
// BSPrecomputedVisibility::`dynamic atexit destructor for 'fPreVisCameraBufferNear''
namespace f4m_142c07f20 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* BSPrecomputedVisibility_fPreVisCameraBufferNear;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fPreVisCameraBufferNear:General" (the key of the setting at BSPrecomputedVisibility_fPreVisCameraBufferNear)
void DestroyINISetting_fPreVisCameraBufferNear_General()
{
	BSPrecomputedVisibility_fPreVisCameraBufferNear = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&BSPrecomputedVisibility_fPreVisCameraBufferNear));
	Setting_dtor(&BSPrecomputedVisibility_fPreVisCameraBufferNear);
}
}   // namespace f4m_142c07f20

// @f4 0x142c07f50
// BSPrecomputedVisibility::`dynamic atexit destructor for 'fPreVisCameraZShift''
namespace f4m_142c07f60 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* BSPrecomputedVisibility_fPreVisCameraZShift;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fPreVisCameraZShift:General" (the key of the setting at BSPrecomputedVisibility_fPreVisCameraZShift)
void DestroyINISetting_fPreVisCameraZShift_General()
{
	BSPrecomputedVisibility_fPreVisCameraZShift = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&BSPrecomputedVisibility_fPreVisCameraZShift));
	Setting_dtor(&BSPrecomputedVisibility_fPreVisCameraZShift);
}
}   // namespace f4m_142c07f60
