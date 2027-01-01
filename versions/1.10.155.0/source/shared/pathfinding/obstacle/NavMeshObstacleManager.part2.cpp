#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include "TESForm.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <string.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"
#include "Setting.h"

// @f4 0x140757d20
// NavMeshObstacleManager::Update   navmeshobstaclemanager.cpp:1245
namespace f4m_140757d30 {
class BSPathManager;
class BSReadWriteLock;
class NavMeshObstacleManager;
class BSPathManager {
public:
    static BSPathManager * QInstance();
    void RequestPause();
    bool QPaused();
    void Resume();
};
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
};
class NavMeshObstacleManager {
public:
    void Update();
private:
    void ProcessLostCollisionObjects();
    void ProcessNewReferences();
    void ProcessRemovedReferences();
    void ProcessActivatedObstacles();
    void ProcessDeactivatedObstacles();
    void ProcessAllObstacles();
    void ProcessAllClosedDoors();
    void ProcessMovingReferences();
    void QueueTasks();
    bool SwapNavmeshes();
    bool DeleteCurrentTasks();
    void ProcessOpenDoors();
    void ProcessClosedDoors();
    void ProcessRemovedDoors();
    unsigned int GetBackgroundTaskCount();
    unsigned int GetProcessedTaskCount();
};

extern uint8_t DAT_145a06010;
extern float DAT_145b5b6d0;
extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140757d30
void NavMeshObstacleManager::Update()
{
    uint8_t *self = (uint8_t *)this;
    uint32_t v5;
    uint32_t v6;

    MemoryContextScope ctx0(0x4b);
    ((BSReadWriteLock *)((uint8_t *)&DAT_145a06010))->LockForWrite();
    *(float *)(self + 0x2b0) = *(float *)(self + 0x2b0) - DAT_145b5b6d0;
    switch (*(int *)(self + 0x2a8)) {
    case 3:
        if (self[0x2ac] != 0) {
            ((BSPathManager *)(((uint8_t *)(BSPathManager::QInstance()))))->Resume();
            self[0x2ac] = 0;
        }
        break;
    case 2:
        if (((NavMeshObstacleManager *)(self))->GetBackgroundTaskCount() != 0) {
            v5 = ((NavMeshObstacleManager *)(self))->GetProcessedTaskCount();
            v6 = ((NavMeshObstacleManager *)(self))->GetBackgroundTaskCount();
            if (v5 != v6) break;
            if (self[0x2ac] == 0) {
                ((BSPathManager *)(((uint8_t *)(BSPathManager::QInstance()))))->RequestPause();
                self[0x2ac] = 1;
            }
            if (!((BSPathManager *)(((uint8_t *)(BSPathManager::QInstance()))))->QPaused()) break;
            ((NavMeshObstacleManager *)(self))->SwapNavmeshes();
            ((NavMeshObstacleManager *)(self))->DeleteCurrentTasks();
            if (self[0x2ac] != 0) {
                ((BSPathManager *)(((uint8_t *)(BSPathManager::QInstance()))))->Resume();
                self[0x2ac] = 0;
            }
        } else {
            ((NavMeshObstacleManager *)(self))->QueueTasks();
            if (((NavMeshObstacleManager *)(self))->GetBackgroundTaskCount() == 0) {
                *(uint32_t *)(self + 0x2a8) = 3;
            }
        }
        break;
    case 1:
        if (((BSPathManager *)(((uint8_t *)(BSPathManager::QInstance()))))->QPaused()) {
            ((NavMeshObstacleManager *)(self))->GetProcessedTaskCount();
            if (((NavMeshObstacleManager *)(self))->GetBackgroundTaskCount() != 0) {
                ((NavMeshObstacleManager *)(self))->SwapNavmeshes();
                ((NavMeshObstacleManager *)(self))->DeleteCurrentTasks();
            }
            ((NavMeshObstacleManager *)(self))->QueueTasks();
            if (self[0x2ac] != 0) {
                ((BSPathManager *)(((uint8_t *)(BSPathManager::QInstance()))))->Resume();
                self[0x2ac] = 0;
            }
            *(uint32_t *)(self + 0x2a8) = 0;
            *(uint32_t *)(self + 0x2b0) = 0x3f000000;
        }
        break;
    case 0:
        ((NavMeshObstacleManager *)(self))->ProcessLostCollisionObjects();
        ((NavMeshObstacleManager *)(self))->ProcessRemovedReferences();
        ((NavMeshObstacleManager *)(self))->ProcessNewReferences();
        ((NavMeshObstacleManager *)(self))->ProcessOpenDoors();
        ((NavMeshObstacleManager *)(self))->ProcessClosedDoors();
        ((NavMeshObstacleManager *)(self))->ProcessRemovedDoors();
        if (self[1] != 0) {
            ((NavMeshObstacleManager *)(self))->ProcessAllObstacles();
            ((NavMeshObstacleManager *)(self))->ProcessAllClosedDoors();
            self[1] = 0;
        } else {
            ((NavMeshObstacleManager *)(self))->ProcessDeactivatedObstacles();
            ((NavMeshObstacleManager *)(self))->ProcessActivatedObstacles();
        }
        ((NavMeshObstacleManager *)(self))->ProcessMovingReferences();
        v5 = ((NavMeshObstacleManager *)(self))->GetProcessedTaskCount();
        v6 = ((NavMeshObstacleManager *)(self))->GetBackgroundTaskCount();
        if ((int)(*(uint32_t *)(self + 0x24c) - *(uint32_t *)(self + 0x250)) != 0) {
            if (v6 != 0) goto chk;
            goto ready;
        } else {
            if (v6 == 0) break;
        }
    chk:
        if (v6 != v5) break;
    ready:
        if (0.0f >= *(float *)(self + 0x2b0)) {
            if (self[0x2ac] == 0) {
                ((BSPathManager *)(((uint8_t *)(BSPathManager::QInstance()))))->RequestPause();
                self[0x2ac] = 1;
            }
            *(uint32_t *)(self + 0x2a8) = 1;
        }
        break;
    }
    ((BSReadWriteLock *)((uint8_t *)&DAT_145a06010))->UnlockWrite();
}
}   // namespace f4m_140757d30

// @f4 0x1407582b0
// NavMeshObstacleManager::PrintDebugText   navmeshobstaclemanager.cpp:2334
namespace f4m_1407582c0 {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSContainer {
enum ForEachResult {
    kStop,
    kContinue
};
}

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& other)
    {
        T* object = other.m_pObject;
        if (object)
            object->IncRefCount();
        m_pObject = object;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t writerThread;
    uint32_t lockCount;
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& target) : lock(&target) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

struct BSTScatterTableDefaultKVStorage {
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    typedef V ValueType;

    bool IsEmpty() const { return !next; }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class E>
class BSTScatterTableIterator {
public:
    BSTScatterTableIterator() : entry(0), last(0) {}
    BSTScatterTableIterator(E* apTable, uint32_t size) : entry(0), last(0)
    {
        if (apTable) {
            entry = apTable;
            last = apTable + size;
            Skip();
        }
    }
    explicit BSTScatterTableIterator(E* apEnd) : entry(apEnd), last(apEnd) {}

    bool IsValid() const { return entry >= last || !entry->IsEmpty(); }
    void Skip()
    {
        while (!IsValid())
            ++entry;
    }

    BSTScatterTableIterator& operator++()
    {
        do {
            ++entry;
        } while (entry < last && entry->IsEmpty());
        return *this;
    }
    bool operator!=(const BSTScatterTableIterator& other) const { return entry != other.entry; }
    E* operator->() const { return entry; }
    E& operator*() const { return *entry; }

    E* entry;
    E* last;
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableIterator<Entry> iterator;

    iterator begin() const { return iterator(entries, size); }
    iterator end() const { return iterator(entries ? entries + size : 0); }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
    uint64_t unk20;
    Entry* entries;
};

enum DEBUGTEXT_LOCATION {
};

class IDebugText {
public:
    virtual ~IDebugText();
    virtual void Unk01();
    virtual void Unk02(DEBUGTEXT_LOCATION aeLocation, int aiCount);
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Print(DEBUGTEXT_LOCATION aeLocation, int aiColor, const char* apFormat, ...);
};

class ObstacleTaskData {
public:
    void PrintDebugText(DEBUGTEXT_LOCATION aeLocation, IDebugText* apText);
};

class BSNavmeshObstacleData : public NiRefObject {
public:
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
    unsigned int uiFormID;
};

class BSNavmeshObstacleUndoData : public NiRefObject {
public:
    int eType;
    NiPointer<BSNavmeshObstacleData> spObstacle;
};

class BSNavmesh : public NiRefObject {
public:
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
    BSTArray<NiPointer<BSNavmeshObstacleUndoData>, BSTArrayHeapAllocator> ObstacleUndoA;
};

class TESChildCell {
public:
    virtual ~TESChildCell();
};

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if (!_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)))
            delete this;
    }
};

extern BSReadWriteLock NavMeshArray_ArrayAccessLock;

class NavMeshArray : public BSTArray<NiPointer<NavMesh>, BSTArrayHeapAllocator> {
public:
    NiPointer<NavMesh> GetNavMesh(uint32_t auiIndex)
    {
        BSAutoReadLock lock(NavMeshArray_ArrayAccessLock);
        NavMesh* pNavMesh = auiIndex >= size ? 0 : (*this)[auiIndex].m_pObject;
        return NiPointer<NavMesh>(pNavMesh);
    }
};

class TESObjectCELL;

class TESWorldSpace {
public:
    TESObjectCELL* GetCellFromKey(unsigned int auiKey) const;
};

class TESObjectCELL : public TESForm {
public:
    void GetDataXandY(int& arX, int& arY) const;
    NavMeshArray* GetNavMeshArray();
    bool IsInterior() const { return (cCellFlags & 1) != 0; }

    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t cCellFlags;
    uint8_t unk41;
    uint8_t unk42;
    uint8_t unk43;
    uint8_t unk44;
    uint8_t unk45;
    uint8_t unk46;
    uint8_t unk47;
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
    TESWorldSpace* pWorldSpace;
};

class TES {
public:
    TESObjectCELL* GetCurrentCell();
};

extern TES* tes_f;

class BSNavmeshReferenceObstacleArray : public NiRefObject {
};

namespace {
struct DebugTextPrinterFunctor {
    DebugTextPrinterFunctor(IDebugText* apText) : pText(apText) {}
    BSContainer::ForEachResult DebugTextPrinterFunctor_op_call(unsigned int auiFormID, NiPointer<BSNavmeshReferenceObstacleArray> aspArray);

    IDebugText* pText;
};
}

class NavMeshObstacleManager {
public:
    void PrintDebugText(IDebugText* apText);

    bool unk00;
    bool bUpdateAllObstacles;
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTDefaultScatterTable> FormIDMap;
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
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    BSTHashMap<unsigned int, ObstacleTaskData*, BSTDefaultScatterTable> CurrentNavMeshTaskMap;
    BSTArray<ObstacleTaskData*, BSTArrayHeapAllocator> BackgroundTasks;
};

// src: PC_PDB_2019 0x1407582c0
void NavMeshObstacleManager::PrintDebugText(IDebugText* apText)
{
    apText->Print(static_cast<DEBUGTEXT_LOCATION>(0), 1, "Background Tasks:");
    for (uint32_t i = 0; i < BackgroundTasks.size; ++i)
        BackgroundTasks[i]->PrintDebugText(static_cast<DEBUGTEXT_LOCATION>(0), apText);
    apText->Unk02(static_cast<DEBUGTEXT_LOCATION>(0), 3);
    apText->Print(static_cast<DEBUGTEXT_LOCATION>(0), 1, "Next Batch:");
    DebugTextPrinterFunctor ftor(apText);
    for (BSTHashMap<unsigned int, ObstacleTaskData*, BSTDefaultScatterTable>::iterator it = CurrentNavMeshTaskMap.begin(), itEnd = CurrentNavMeshTaskMap.end(); it != itEnd; ++it)
        it->second->PrintDebugText(static_cast<DEBUGTEXT_LOCATION>(0), apText);
    apText->Print(static_cast<DEBUGTEXT_LOCATION>(2), 1, "Current Navmeshes:");
    if (tes_f->GetCurrentCell()) {
        int cellx;
        int celly;
        tes_f->GetCurrentCell()->GetDataXandY(cellx, celly);
        TESObjectCELL* pCurrentCell = tes_f->GetCurrentCell();
        if (!pCurrentCell->IsInterior() && pCurrentCell->pWorldSpace) {
            TESWorldSpace* pWorldSpace = pCurrentCell->pWorldSpace;
            for (int x = cellx - 1; x <= cellx + 1; ++x) {
                for (int y = celly - 1; y <= celly + 1; ++y) {
                    TESObjectCELL* pCell = pWorldSpace->GetCellFromKey((static_cast<short>(x) << 16) | static_cast<unsigned short>(y));
                    if (pCell) {
                        NavMeshArray* pNavMeshes = pCell->GetNavMeshArray();
                        if (pNavMeshes) {
                            for (uint32_t i = 0; i < pNavMeshes->size; ++i) {
                                NiPointer<NavMesh> spNavMesh = pNavMeshes->GetNavMesh(i);
                                apText->Print(static_cast<DEBUGTEXT_LOCATION>(2), 1, "Navmesh %08x:", spNavMesh->iFormID);
                                for (uint32_t j = 0; j < spNavMesh->ObstacleUndoA.size; ++j) {
                                    NiPointer<BSNavmeshObstacleUndoData> spUndo = spNavMesh->ObstacleUndoA[j];
                                    switch (spUndo->eType) {
                                    case 1:
                                        apText->Print(static_cast<DEBUGTEXT_LOCATION>(2), 1, "\tObstacle %08x (ACTIVE)", spUndo->spObstacle ? spUndo->spObstacle->uiFormID : -1);
                                        break;
                                    case 2:
                                        apText->Print(static_cast<DEBUGTEXT_LOCATION>(2), 1, "\tObstacle %08x (UNDONE)", spUndo->spObstacle ? spUndo->spObstacle->uiFormID : -1);
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    apText->Print(static_cast<DEBUGTEXT_LOCATION>(1), 3, "Current Obstacles:");
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTDefaultScatterTable>::iterator it = FormIDMap.begin(), itEnd = FormIDMap.end(); it != itEnd && result == BSContainer::kContinue; ++it)
        result = ftor.DebugTextPrinterFunctor_op_call(it->first, it->second);
}
}   // namespace f4m_1407582c0

// @f4 0x140758730
// NavMeshObstacleManager::AddProcessedTask   navmeshobstaclemanager.cpp:1874
namespace f4m_140758740 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContextScope {
    unsigned previous;
    explicit MemoryContextScope(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
};

struct SafeSleep {
    unsigned spins;
    SafeSleep() : spins(0) {}
    void Wait() {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

class ObstacleTaskData;
template<class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Add(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        unsigned index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != unsigned(-1))
            new (static_cast<T*>(data) + index) T(value);
    }
};

class NavMeshObstacleManager {
public:
    char obstacleState[648];
    BSTArray<ObstacleTaskData*> ProcessedTasks;
    BSSpinLock ProcessedTaskLock;
    void AddProcessedTask(ObstacleTaskData* apTaskData);
};

// src: PC_PDB_2019 0x140758740
void NavMeshObstacleManager::AddProcessedTask(ObstacleTaskData* apTaskData)
{
    MemoryContextScope context(0x4b);
    unsigned thread = GetCurrentThreadId();
    long* count = reinterpret_cast<long*>(const_cast<uint32_t*>(&ProcessedTaskLock.lockCount));
    if (ProcessedTaskLock.owningThread == thread) {
        _InterlockedIncrement(count);
    } else {
        SafeSleep backoff;
        while (_InterlockedCompareExchange(count, 1, 0)) {
            backoff.Wait();
        }
        ProcessedTaskLock.owningThread = thread;
        _mm_mfence();
    }
    ProcessedTasks.Add(apTaskData);
    ProcessedTaskLock.Unlock();
}
}   // namespace f4m_140758740

// @f4 0x140758d00
// NavMeshObstacleManager::AddObstacleToUpdateList   navmeshobstaclemanager.cpp:822
namespace f4m_140758d10 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_140758d10
{
    explicit ScopedMemoryContext_140758d10(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140758d10() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class bhkNPCollisionObject;

class CollisionObjectArray_140758d10 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;
};

extern BSSpinLock DAT_145a06040;    // AddObstaclesLock

class NavMeshObstacleManager
{
public:
    void AddObstacleToUpdateList(const bhkNPCollisionObject* apColObj);

    char pad00[0x80];
    CollisionObjectArray_140758d10 ObstaclesToAddToUpdateA;     // 0x80
};

// src: PC_PDB_2019 0x140758d10
void NavMeshObstacleManager::AddObstacleToUpdateList(const bhkNPCollisionObject* apColObj)
{
    ScopedMemoryContext_140758d10 context(0x4b);
    DAT_145a06040.Lock();
    CollisionObjectArray_140758d10* array = &ObstaclesToAddToUpdateA;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, array->capacity, sizeof(void*));
    if (index != 0xffffffff)
    {
        const bhkNPCollisionObject** slot = (const bhkNPCollisionObject**)array->data + index;
        if (slot)
            *slot = apColObj;
    }
    DAT_145a06040.Unlock();
}
}   // namespace f4m_140758d10

// @f4 0x140758de0
// NavMeshObstacleManager::RemoveObstacleFromUpdateList   navmeshobstaclemanager.cpp:836
namespace f4m_140758df0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_140758df0
{
    explicit ScopedMemoryContext_140758df0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140758df0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class bhkNPCollisionObject;

class CollisionObjectArray_140758df0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;
};

extern BSSpinLock DAT_145a06048;    // RemoveObstaclesLock

class NavMeshObstacleManager
{
public:
    void RemoveObstacleFromUpdateList(const bhkNPCollisionObject* apColObj);

    char pad00[0x98];
    CollisionObjectArray_140758df0 ObstaclesToRemoveFromUpdateA;     // 0x98
};

// src: PC_PDB_2019 0x140758df0
void NavMeshObstacleManager::RemoveObstacleFromUpdateList(const bhkNPCollisionObject* apColObj)
{
    ScopedMemoryContext_140758df0 context(0x4b);
    DAT_145a06048.Lock();
    CollisionObjectArray_140758df0* array = &ObstaclesToRemoveFromUpdateA;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, array->capacity, sizeof(void*));
    if (index != 0xffffffff)
    {
        const bhkNPCollisionObject** slot = (const bhkNPCollisionObject**)array->data + index;
        if (slot)
            *slot = apColObj;
    }
    DAT_145a06048.Unlock();
}
}   // namespace f4m_140758df0

// @f4 0x140758ec0
// NavMeshObstacleManager::OnLostCollisionObject   navmeshobstaclemanager.cpp:851
namespace f4m_140758ed0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

class BSCriticalSection {
public:
    void Lock() { EnterCriticalSection(&criticalSection); }
    void Unlock() { LeaveCriticalSection(&criticalSection); }

    CRITICAL_SECTION criticalSection;
};

struct BSTSetKeyValuePolicy {
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
        return hash;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return first; }
    K& GetValue() { return first; }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V&, BSTScatterTableEntry* nextEntry)
    {
        first = key;
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    BSTScatterTableEntry* next;
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }
    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140761080
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, template <class> class HashPolicy>
class BSTSet {
public:
    __forceinline void Insert(const K& key) { table.SetAt(key, key); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, K, BSTSetKeyValuePolicy, HashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, K, BSTSetKeyValuePolicy> >, 8> > table;
};

class bhkNPCollisionObject;

extern BSCriticalSection DAT_145a06018;

class NavMeshObstacleManager {
private:
    void OnLostCollisionObject(const bhkNPCollisionObject* apColObj);

public:
    uint64_t unk000[34];
    BSTSet<const bhkNPCollisionObject*, BSTScatterTableDefaultHashPolicy> LostCollisionObjectSet;
};

// src: PC_PDB_2019 0x140758ed0
void NavMeshObstacleManager::OnLostCollisionObject(const bhkNPCollisionObject* apColObj)
{
    AutoMemContext context(0x4b);
    BSAutoLock<BSCriticalSection> lock(DAT_145a06018);
    LostCollisionObjectSet.Insert(apColObj);
}
}   // namespace f4m_140758ed0

// @f4 0x140759160
// NavMeshObstacleManager::ProcessNewReferences   navmeshobstaclemanager.cpp:1646
namespace f4m_140759170 {
class TESObjectREFR;

template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* p) : current(p) {}
    ~BSTArrayIterator() {}
    T& operator*() const { return *current; }
    bool operator!=(const BSTArrayIterator& rhs) const { return current != rhs.current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
    T* current;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator At(uint32_t i) {
        // Q14: handle the empty array first rather than using a conditional pointer expression.
        if (size == 0)
            return iterator(nullptr);
        return iterator(static_cast<T*>(this->data) + i);
    }
    iterator begin() { return At(0); }
    iterator end() { return At(size); }
    iterator RemoveFast(iterator it) {
        T* items = static_cast<T*>(this->data);
        uint32_t index = static_cast<uint32_t>(it.current - items);
        uint32_t remaining = size - index - 1;
        uint32_t count = remaining < 1 ? remaining : 1;
        MoveItems(items, index, size - count, count, sizeof(T));
        --size;
        return At(index);
    }
};

class NavMeshObstacleManager {
    bool singletonStorage;
    bool bUpdateAllObstacles;
    __declspec(align(8)) uint8_t FormIDMap[48];
    BSTArray<TESObjectREFR*> QueuedRefsToAddA;
    void ProcessNewReferences();
};

namespace BSContainer {
    enum ForEachResult { kStop, kContinue };
}

// src: PC_PDB_2019 0x14075de00 (ProcessNewReferences lambda)
BSContainer::ForEachResult lambda_700f89ad_op_call(NavMeshObstacleManager* const*, TESObjectREFR*&, bool&);

// src: PC_PDB_2019 0x140759170
void NavMeshObstacleManager::ProcessNewReferences()
{
    NavMeshObstacleManager* manager = this;
    // Q14: initialize the iterator before the loop result.
    BSTArray<TESObjectREFR*>::iterator it = QueuedRefsToAddA.begin();
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (it != QueuedRefsToAddA.end() && result == BSContainer::kContinue) {
        bool remove = false;
        result = lambda_700f89ad_op_call(&manager, *it, remove);
        if (remove)
            it = QueuedRefsToAddA.RemoveFast(it);
        else
            ++it;
    }
}
}   // namespace f4m_140759170

// @f4 0x140759270
// NavMeshObstacleManager::ProcessRemovedReferences   navmeshobstaclemanager.cpp:1691
namespace f4m_140759280 {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& other)
    {
        if (m_pObject != other.m_pObject) {
            T* old = m_pObject;
            m_pObject = other.m_pObject;
            if (m_pObject)
                m_pObject->IncRefCount();
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    bool operator==(const NiPointer& other) const { return m_pObject == other.m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() { if (!size) return 0; return static_cast<T*>(this->data); }
    T* end() { if (!size) return 0; return static_cast<T*>(this->data) + size; }
    class iterator {
    public:
        iterator(T* apItem) : item(apItem) {}
        T& operator*() const { return *item; }
        bool operator!=(const iterator& other) const { return item != other.item; }
        iterator& operator++()
        {
            ++item;
            return *this;
        }

        T* item;
    };

    iterator ibegin() { return iterator(begin()); }
    iterator iend() { return iterator(end()); }
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }

    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t tail = size - index - count;
        uint32_t moved = tail < count ? tail : count;
        for (uint32_t i = 0; i < count; ++i)
            static_cast<T*>(this->data)[index + i].~T();
        MoveItems(this->data, index, size - moved, moved, sizeof(T));
        size -= count;
    }
    void Clear()
    {
        if (this->data)
            size = 0;
    }
};

template <class T, class Allocator, class U>
uint32_t Find(BSTArray<T, Allocator>& array, const U& item)
{
    uint32_t found = 0xffffffff;
    uint32_t count = array.size;
    for (uint32_t i = 0; i < count && found == 0xffffffff; ++i) {
        if (array[i] == item)
            found = i;
    }
    return found;
}

template <class T, class Allocator, class U>
bool RemoveFirstEqualFast(BSTArray<T, Allocator>& array, const U& item)
{
    uint32_t index = Find(array, item);
    if (index != 0xffffffff)
        array.RemoveFast(index, 1);
    return index != 0xffffffff;
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }


private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class BSNavmeshObstacleData : public NiRefObject {
};

class BSNavmeshReferenceObstacleArray : public NiRefObject {
public:
    uint64_t unk10;
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> ObstacleA;
};

class TESObjectREFR;

class NavMeshObstacleManager {
public:
    void ProcessRemovedReferences();

private:
    void ReallyRemoveObstaclesForReference(unsigned int auiFormID);

public:
    bool unk00;
    bool bUpdateAllObstacles;
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTDefaultScatterTable> FormIDMap;
    BSTArray<TESObjectREFR*, BSTArrayHeapAllocator> QueuedRefsToAddA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> QueuedRefsToRemoveA;
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> ObstaclesUpdateA;
};

// src: PC_PDB_2019 0x140759280
void NavMeshObstacleManager::ProcessRemovedReferences()
{
    unsigned int* it = QueuedRefsToRemoveA.begin();
    unsigned int* itEnd = QueuedRefsToRemoveA.end();
    unsigned int*& iter = it;   // Q14: the walk goes through a reference
    for (; iter != itEnd; ++iter) {
        unsigned int uiFormID = *iter;
        NiPointer<BSNavmeshReferenceObstacleArray> spArray;
        if (FormIDMap.GetAt(uiFormID, spArray)) {
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::iterator it2 = spArray->ObstacleA.ibegin();
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::iterator itEnd2 = spArray->ObstacleA.iend();
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::iterator& iter2 = it2;   // Q14: the walk goes through a reference
            for (; iter2 != itEnd2; ++iter2)
                RemoveFirstEqualFast(ObstaclesUpdateA, *iter2);
        }
        ReallyRemoveObstaclesForReference(uiFormID);
    }
    QueuedRefsToRemoveA.Clear();
}
}   // namespace f4m_140759280

// @f4 0x1407594d0
// NavMeshObstacleManager::ProcessActivatedObstacles   navmeshobstaclemanager.cpp:1748
namespace f4m_1407594e0 {
class bhkNPCollisionObject;
class BSNavmeshObstacleData {
public:
    virtual ~BSNavmeshObstacleData();
    virtual void DeleteThis();
    long refCount;
    void DecRefCount() { long count = _InterlockedDecrement(&refCount); if (!count) DeleteThis(); }
};
template<class T> struct NiPointer {
    T *ptr;
    NiPointer() : ptr(0) {}
    NiPointer(const NiPointer& rhs) : ptr(rhs.ptr) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
        ptr = rhs.ptr;
    }
    ~NiPointer() { if (ptr) ptr->DecRefCount(); }
    void Set(T *next) {
        if (ptr != next) {
            T *old = ptr;
            ptr = next;
            if (next) _InterlockedIncrement(&next->refCount);
            if (old) old->DecRefCount();
        }
    }
};
typedef NiPointer<BSNavmeshObstacleData> ObstaclePtr;
extern void BSCRC32_GenerateCRC(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
struct ObstacleMap {
    struct Entry { const bhkNPCollisionObject *key; ObstaclePtr value; Entry *next; };
    char policy[12];
    unsigned capacity;
    unsigned freeCount, freeOffset;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
    bool GetAt(const bhkNPCollisionObject *const &key, ObstaclePtr &out) {
        unsigned crc;
        BSCRC32_GenerateCRC(crc, reinterpret_cast<size_t>(key), 0);
        Entry *found = 0;
        if (entries) {
            Entry *entry = &entries[crc & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) { found = entry; break; }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool success = found != 0;
        if (success) out.Set(found->value.ptr);
        return success;
    }
};
extern const void *DAT_142c4a948[], *DAT_142c496c8[];
struct HeapFunctor {
    const void **vtable;
    BSTArrayHeapAllocator *allocator;
};
template<class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    T& operator[](unsigned i) { return static_cast<T*>(data)[i]; }
    void AddUnique(const T& item) {
        unsigned index = -1;
        for (unsigned i = 0; i < size && index == -1; ++i)
            if ((*this)[i].ptr == item.ptr) index = i;
        if (index == -1) {
            HeapFunctor functor = {DAT_142c4a948, this};
            index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
            functor.vtable = DAT_142c496c8;
            if (index != -1)
                new (&(*this)[index]) T(item);
        }
    }
};
extern BSSpinLock DAT_145a06040;
class NavMeshObstacleManager {
    char managerData[0x68];
    BSTArray<ObstaclePtr> ObstaclesUpdateA;
    BSTArray<const bhkNPCollisionObject*> ObstaclesToAddToUpdateA, ObstaclesToRemoveFromUpdateA;
    ObstacleMap ColObjToObstacleMap;
    void ProcessActivatedObstacles();
};
// src: PC_PDB_2019 0x1407594e0
void NavMeshObstacleManager::ProcessActivatedObstacles()
{
    BSAutoLock<BSSpinLock> lock(DAT_145a06040);
    unsigned count = ObstaclesToAddToUpdateA.size;
    for (unsigned i = 0; i < count; ++i) {
        ObstaclePtr spObstacle;
        if (ColObjToObstacleMap.GetAt(ObstaclesToAddToUpdateA[i], spObstacle))
            ObstaclesUpdateA.AddUnique(spObstacle);
    }
    if (ObstaclesToAddToUpdateA.data)
        ObstaclesToAddToUpdateA.size = 0;
}
}   // namespace f4m_1407594e0

// @f4 0x1407596d0
// NavMeshObstacleManager::ProcessDeactivatedObstacles   navmeshobstaclemanager.cpp:1767
namespace f4m_1407596e0 {
class bhkNPCollisionObject;
class TESObjectREFR;
class BSNavmeshReferenceObstacleArray;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    long DecRefCount()
    {
        long lRefCount = _InterlockedDecrement(&uiRefCount);
        if (lRefCount == 0)
            DeleteSelf();
        return lRefCount;
    }

    long uiRefCount;
};

class BSNavmeshObstacleData : public NiRefObject
{
public:
    bool CheckMoved() const;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer& operator=(const NiPointer& arPointer)
    {
        if (m_pObject != arPointer.m_pObject)
        {
            T* pOld = m_pObject;
            NiPointer kTemp(arPointer.m_pObject);
            m_pObject = kTemp.m_pObject;
            kTemp.m_pObject = pOld;
        }
        return *this;
    }
    bool operator==(const NiPointer& arPointer) const { return m_pObject == arPointer.m_pObject; }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() const { return static_cast<T*>(this->data); }

    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pEntry = GetData() + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i)
        {
            pEntry->~T();
            ++pEntry;
        }
    }

    // Destroys the entries and fills their place with the ones from the end.
    void RemoveFast(uint32_t auiIndex, uint32_t auiNum)
    {
        uint32_t uiAfter = size - auiIndex - auiNum;
        uint32_t uiCount = uiAfter < auiNum ? uiAfter : auiNum;
        DestructItems(auiIndex, auiNum);
        MoveItems(this->data, auiIndex, size - uiCount, uiCount, sizeof(T));
        size -= auiNum;
    }

    void Clear(bool abFreeMemory)
    {
        if (this->data)
        {
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }
};

// Compares an array entry with the searched value.
template <class T, class Value>
struct ArrayEqualFunctor
{
    bool operator()(const T& arItem, const Value& arValue) const { return arItem == arValue; }
};

// Index of the first entry from auiStart on that the functor accepts, or -1.
template <class T, class Functor, class Allocator, class Value>
uint32_t Find(const BSTArray<T, Allocator>& arArray, const Value& arValue, uint32_t auiStart, const Functor& arFunctor)
{
    uint32_t uiIndex = 0xFFFFFFFF;
    for (uint32_t i = auiStart; i < arArray.size && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (arFunctor(arArray.GetData()[i], arValue))
            uiIndex = i;
    }
    return uiIndex;
}

struct BSTDefaultScatterTable;

// Entry names are the real ones; the table fields named uiUnknown are guesses. Offsets are the real ones.
template <class K, class V>
struct BSTScatterTableEntry
{
    K Key;
    V Value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, class Table = BSTDefaultScatterTable>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    const Entry* GetAt(const Entry* apTable, unsigned int auiHash, const Key& arKey) const
    {
        const Entry* pFound = 0;
        if (apTable)
        {
            const Entry* pEntry = &apTable[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    bool GetAtImpl(const Key& arKey, Value& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arKey, 0);
        const Entry* pEntry = GetAt(pTable, uiHash, arKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
    }

    uint64_t uiUnknown00;     // meaning unknown
    unsigned int uiUnknown08; // meaning unknown
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
    uint64_t uiAllocator;     // meaning unknown (allocator state)
    Entry* pTable;
};

extern BSSpinLock DAT_145a06048;   // RemoveObstaclesLock

class NavMeshObstacleManager
{
private:
    void UpdateObstacle(NiPointer<BSNavmeshObstacleData>& spObstacle);
    void ProcessDeactivatedObstacles();

public:
    uint8_t uiUnknown00;   // meaning unknown (the BSTSingletonSDM base)
    bool bUpdateAllObstacles;
    BSTHashMap<uint32_t, NiPointer<BSNavmeshReferenceObstacleArray> > FormIDMap;
    BSTArray<TESObjectREFR*, BSTArrayHeapAllocator> QueuedRefsToAddA;
    BSTArray<uint32_t, BSTArrayHeapAllocator> QueuedRefsToRemoveA;
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> ObstaclesUpdateA;
    BSTArray<const bhkNPCollisionObject*, BSTArrayHeapAllocator> ObstaclesToAddToUpdateA;
    BSTArray<const bhkNPCollisionObject*, BSTArrayHeapAllocator> ObstaclesToRemoveFromUpdateA;
    BSTHashMap<const bhkNPCollisionObject*, NiPointer<BSNavmeshObstacleData> > ColObjToObstacleMap;
};

// src: PC_PDB_2019 0x1407596e0
void NavMeshObstacleManager::ProcessDeactivatedObstacles()
{
    DAT_145a06048.Lock();
    const uint32_t uiCount = ObstaclesToRemoveFromUpdateA.size;
    for (uint32_t i = 0; i < uiCount; ++i)
    {
        const bhkNPCollisionObject* pCollisionObject = ObstaclesToRemoveFromUpdateA.GetData()[i];
        NiPointer<BSNavmeshObstacleData> spObstacle;
        if (ColObjToObstacleMap.GetAtImpl(pCollisionObject, spObstacle))
        {
            if (spObstacle->CheckMoved())
                UpdateObstacle(spObstacle);
            uint32_t uiIndex = Find(ObstaclesUpdateA, spObstacle, 0,
                ArrayEqualFunctor<NiPointer<BSNavmeshObstacleData>, NiPointer<BSNavmeshObstacleData> >());
            if (uiIndex != 0xFFFFFFFF)
                ObstaclesUpdateA.RemoveFast(uiIndex, 1);
        }
    }
    ObstaclesToRemoveFromUpdateA.Clear(false);
    DAT_145a06048.Unlock();
}
}   // namespace f4m_1407596e0

// @f4 0x140759920
// NavMeshObstacleManager::ProcessAllObstacles   navmeshobstaclemanager.cpp:1794
namespace f4m_140759930 {
class BSNavmeshObstacleData : public NiRefObject {
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& other)
    {
        if (m_pObject != other.m_pObject) {
            T* old = m_pObject;
            m_pObject = other.m_pObject;
            if (m_pObject)
                m_pObject->IncRefCount();
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
class BSTArray {
public:
    T& operator[](uint32_t i) { return data[i]; }
    uint32_t GetSize() const { return size; }

    T* data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;
};

class BSNavmeshReferenceObstacleArray : public NiRefObject {
public:
    uint64_t unk10;
    BSTArray<NiPointer<BSNavmeshObstacleData> > ObstacleA;
};

template <class K, class V>
struct BSTScatterTableEntry {
    K first;
    V second;
    BSTScatterTableEntry* next;
    bool IsEmpty() const { return !next; }
};

template <class E>
class BSTScatterTableIterator {
public:
    BSTScatterTableIterator(E* apEntry, E* apLast) : entry(apEntry), last(apLast) {}

    BSTScatterTableIterator& operator++()
    {
        do {
            ++entry;
        } while (entry < last && entry->IsEmpty());
        return *this;
    }
    bool operator!=(const BSTScatterTableIterator& other) const { return entry != other.entry; }
    E* operator->() const { return entry; }

    E* entry;
    E* last;
};
template <class K, class V>
class BSTHashMap {
public:
    typedef BSTScatterTableEntry<K, V> Entry;
    typedef BSTScatterTableIterator<Entry> iterator;

    static bool IsValidEntry(const Entry* e, const Entry* l) { return e >= l || !e->IsEmpty(); }
    iterator begin() const
    {
        Entry* entry = 0;
        Entry* last = 0;
        if (entries) {
            entry = entries;
            last = entries + size;
            while (!IsValidEntry(entry, last))
                ++entry;
        }
        return iterator(entry, last);
    }
    iterator end() const { Entry* e = entries ? entries + size : 0; return iterator(e, e); }
    void GetAt(const iterator& aIter, V& aValue) const
    {
        if (aIter.entry)
            aValue = aIter.entry->second;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t size;
    uint32_t free;
    uint32_t lastFree;
    Entry* sentinel;
    uint64_t unk20;
    Entry* entries;
};


class NavMeshObstacleManager {
public:
    void ProcessAllObstacles();

private:
    void UpdateObstacle(NiPointer<BSNavmeshObstacleData>& apObstacle);

public:
    bool unk00;
    bool bUpdateAllObstacles;
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray> > FormIDMap;
};

// src: PC_PDB_2019 0x140759930
void NavMeshObstacleManager::ProcessAllObstacles()
{
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray> >::iterator itEnd = FormIDMap.end();
    NiPointer<BSNavmeshReferenceObstacleArray> spArray;
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray> >::iterator it = FormIDMap.begin();
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray> >::iterator& iter = it;   // Q14: the walk goes through a reference
    for (; iter != itEnd; ++iter) {
        FormIDMap.GetAt(iter, spArray);
        BSTArray<NiPointer<BSNavmeshObstacleData> >& obstacles = spArray->ObstacleA;
        for (uint32_t i = 0; i < obstacles.GetSize(); ++i)
            UpdateObstacle(obstacles[i]);
    }
}
}   // namespace f4m_140759930

// @f4 0x14075a470
// NavMeshObstacleManager::ProcessRemovedDoors   navmeshobstaclemanager.cpp:1948
namespace f4m_14075a480 {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        Assign(other.m_pObject);
    }
    void Assign(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        m_pObject = apObject;
    }
    ~NiPointer()
    {
        T* object = m_pObject;
        if (object)
            object->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& other)
    {
        if (m_pObject != other.m_pObject) {
            T* old = m_pObject;
            m_pObject = other.m_pObject;
            if (m_pObject)
                m_pObject->IncRefCount();
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apItem) : item(apItem) {}
        T& operator*() const { return *item; }
        bool operator!=(const iterator& other) const { return item != other.item; }
        iterator& operator++()
        {
            ++item;
            return *this;
        }

        T* item;
    };

    T* begin() { if (!size) return 0; return static_cast<T*>(this->data); }
    T* end() { if (!size) return 0; return static_cast<T*>(this->data) + size; }
    iterator ibegin() { return iterator(begin()); }
    iterator iend() { return iterator(end()); }
    void Clear()
    {
        if (this->data)
            size = 0;
    }
};

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    ~BSTScatterTableEntry() { next = 0; }
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    struct AlwaysMatchFunctor {
        bool operator()(const Value&) const { return true; }
    };

    template <class F>
    bool ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x14075ee30
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key, F& functor)
{
    bool removed = false;
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (!entry->IsEmpty()) {
            Entry* previous = 0;
            do {
                if (Traits::Hasher::Equal(entry->GetKey(), key)) {
                    if (functor(entry->GetValue())) {
                        Entry* next = entry->GetNext();
                        removed = true;
                        if (next == sentinel) {
                            if (previous)
                                previous->SetNext(sentinel);
                            entry->~Entry();
                        } else {
                            entry->~Entry();
                            entry->Relocate(*next);
                            next->SetNext(0);
                        }
                        ++freeCount;
                    }
                    break;
                }
                previous = entry;
                entry = entry->GetNext();
            } while (entry != sentinel);
        }
    }
    return removed;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    bool RemoveAt(const typename Kernel::Key& key)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::AlwaysMatchFunctor functor;
        return Kernel::ConditionalRemoveAt(this->entries, hash, key, functor);
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }
    bool RemoveAt(const K& key) { return table.RemoveAt(key); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class BSNavmeshInfo;

class BSNavmeshObstacleData : public NiRefObject {
public:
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
    uint64_t unk118;
    uint64_t unk120;
    BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator> NavmeshInfoA;
};

enum OBSTACLE_TASK_TYPE {
};

class ObstacleTaskData {
public:
    bool AddOperation(const NiPointer<BSNavmeshObstacleData>& aspObstacle, OBSTACLE_TASK_TYPE aeType);
};

class BSNavmeshReferenceObstacleArray : public NiRefObject {
public:
    uint64_t unk10;
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> ObstacleA;
};

class NavMeshObstacleManager {
public:
    void ProcessRemovedDoors();

private:
    ObstacleTaskData* GetTaskForNavMesh(BSNavmeshInfo* apNavmeshInfo);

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
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    BSTArray<unsigned int, BSTArrayHeapAllocator> QueuedRemovedDoorA;
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTDefaultScatterTable> OpenDoorMap;
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTDefaultScatterTable> ClosedDoorMap;
};

// src: PC_PDB_2019 0x14075a480
void NavMeshObstacleManager::ProcessRemovedDoors()
{
    unsigned int* it = QueuedRemovedDoorA.begin();
    unsigned int* itEnd = QueuedRemovedDoorA.end();
    unsigned int*& iter = it;   // Q14: the walk goes through a reference
    for (; iter != itEnd; ++iter) {
        unsigned int doorId = *iter;
        NiPointer<BSNavmeshReferenceObstacleArray> spArray;
        if (ClosedDoorMap.GetAt(doorId, spArray)) {
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::iterator it2 = spArray->ObstacleA.ibegin();
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::iterator itEnd2 = spArray->ObstacleA.iend();
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::iterator& iter2 = it2;   // Q14: the walk goes through a reference
            for (; iter2 != itEnd2; ++iter2) {
                NiPointer<BSNavmeshObstacleData> obst = *iter2;
                BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>::iterator it3 = obst->NavmeshInfoA.ibegin();
                BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>::iterator itEnd3 = obst->NavmeshInfoA.iend();
                BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>::iterator& iter3 = it3;   // Q14: the walk goes through a reference
                for (; iter3 != itEnd3; ++iter3)
                    GetTaskForNavMesh(*iter3)->AddOperation(obst, static_cast<OBSTACLE_TASK_TYPE>(0x40));
            }
            ClosedDoorMap.RemoveAt(doorId);
        } else {
            OpenDoorMap.RemoveAt(doorId);
        }
    }
    QueuedRemovedDoorA.Clear();
}
}   // namespace f4m_14075a480

// @f4 0x14075a7e0
// NavMeshObstacleManager::UpdateObstacle   navmeshobstaclemanager.cpp:688
namespace f4m_14075a7f0 {
extern const void *DAT_142c4a948[], *DAT_142c496c8[];

template <class T> struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {
  void clearAndFree() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  T *entries() const { return static_cast<T *>(data); }
  const T &operator[](unsigned i) const { return entries()[i]; }
  unsigned find(const T &object) const {
    unsigned index = ~0u;
    for (unsigned i = 0; i < size && index == ~0u; ++i)
      if ((*this)[i] == object)
        index = i;
    return index;
  }
  void addUnique(const T &item) {
    if (find(item) != ~0u)
      return;
    struct Functor {
      const void **vtable;
      BSTArrayHeapAllocator *allocator;
    } functor = {DAT_142c4a948, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<IAllocatorFunctor &>(functor), capacity, sizeof(T));
    functor.vtable = DAT_142c496c8;
    if (index != ~0u)
      new (entries() + index) T(item);
  }
};
class BSNavmeshInfo;
class BSNavmeshObstacleData {
public:
  char geometryAndTransforms[224];
  __m128 aabbMin, aabbMax;
  __m128 Rotation;
  unsigned __int64 iLastUpdateTime;
  unsigned SourceFormID;
  float SourceScale;
  bool bActive, bExterior, bExternallyControlled;
  EntryArray<BSNavmeshInfo *> Navmeshes;
};
template <class T> class NiPointer {
public:
  T *ptr;
  T *operator->() const { return ptr; }
};
template <class T> class BSTSmartPointer {
public:
  T *ptr;
  explicit BSTSmartPointer(T *p) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->references);
  }
  ~BSTSmartPointer() {
    if (ptr)
      ptr->release();
  }
  T *operator->() const { return ptr; }
};
class NavMeshObstacleManager;
class ObstacleTaskData;

extern ObstacleTaskData *NavMeshObstacleManager_GetTaskForNavMesh(NavMeshObstacleManager *,
                                       BSNavmeshInfo *);
extern bool ObstacleTaskData_AddOperation(ObstacleTaskData *,
                          const NiPointer<BSNavmeshObstacleData> &, int);
class NavMeshObstacleManager {
  void UpdateObstacle(NiPointer<BSNavmeshObstacleData> &spObstacle);
};
class BSNavmesh;
extern BSNavmeshInfo *BSNavmesh_QNavmeshInfo(const BSNavmesh *);
struct NavMesh {
  virtual ~NavMesh();
  char formState[0x20];
  void *navmeshMethods;
  long references;
  BSNavmeshInfo *info() const {
    return BSNavmesh_QNavmeshInfo(reinterpret_cast<const BSNavmesh *>(&navmeshMethods));
  }
  void release() {
    if (!_InterlockedDecrement(&references))
      delete this;
  }
};
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSScrapArrayAllocator_Deallocate(void *);
struct MeshArray {
  void *pScrapHeap;
  NavMesh **data;
  unsigned capacity;
  unsigned char allocatorTail[4];
  BSTArrayBase elements;
  MeshArray() {
    pScrapHeap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(&elements);
  }
  ~MeshArray() {
    if (data) {
      NavMesh **mesh = data;
      if (elements.size) {
        size_t left = elements.size;
        do {
          NavMesh *p = *mesh;
          if (p)
            p->release();
          ++mesh;
        } while (--left);
      }
      BSScrapArrayAllocator_Deallocate(this);
      elements.size = 0;
    }
    BSTArrayBase_dtor(&elements);
  }
  struct IteratorBase {
    ~IteratorBase() {}
  };
  struct Iterator : IteratorBase {
    NavMesh **p;
    Iterator(NavMesh **p) : p(p) {}
    NavMesh *const &operator*() const { return *p; }
    bool operator!=(const Iterator &rhs) const { return p != rhs.p; }
    void operator++() { ++p; }
  };
  Iterator begin() {
    NavMesh **p = data;
    if (!elements.size)
      p = 0;
    return Iterator(p);
  }
  Iterator end() {
    NavMesh **p = 0;
    if (elements.size)
      p = data + elements.size;
    return Iterator(p);
  }
};
extern bool GetNavMeshListForObstacle(const NiPointer<BSNavmeshObstacleData> &,
                          MeshArray &);
extern bool NavMeshObstacleManager_UpdateObstacleData(BSNavmeshObstacleData *);
extern float DAT_1437442f8, DAT_143744310;

// src: PC_PDB_2019 0x14075a7f0
void NavMeshObstacleManager::UpdateObstacle(
    NiPointer<BSNavmeshObstacleData> &spObstacle) {
  if (spObstacle->bActive) {
    for (unsigned i = 0; i < spObstacle->Navmeshes.size; ++i)
      ObstacleTaskData_AddOperation(NavMeshObstacleManager_GetTaskForNavMesh(this, spObstacle->Navmeshes[i]), spObstacle,
                    33);
    spObstacle->Navmeshes.clearAndFree();
  }
  NavMeshObstacleManager_UpdateObstacleData(spObstacle.ptr);
  float minHeight = DAT_1437442f8, minWidth = DAT_143744310;
  __m128 extent = _mm_sub_ps(spObstacle->aabbMax, spObstacle->aabbMin);
  float height = extent.m128_f32[2];
  spObstacle->bActive =
      height >= 2.f * minHeight ||
      (height >= minHeight &&
       (extent.m128_f32[0] >= minWidth || extent.m128_f32[1] >= minWidth));
  if (spObstacle->bActive) {
    MeshArray navmeshes;
    GetNavMeshListForObstacle(spObstacle, navmeshes);
    for (MeshArray::Iterator it = navmeshes.begin(), end = navmeshes.end();
         it != end; ++it) {
      BSTSmartPointer<NavMesh> mesh(*it);
      ObstacleTaskData_AddOperation(NavMeshObstacleManager_GetTaskForNavMesh(this, mesh->info()), spObstacle, 17);
      spObstacle->Navmeshes.addUnique(mesh->info());
    }
  }
}
}   // namespace f4m_14075a7f0

// @f4 0x14075b040
// NavMeshObstacleManager::GetTaskForNavMesh   navmeshobstaclemanager.cpp:2188
namespace f4m_14075b050 {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140760d40
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class BSNavmeshInfo {
public:
    unsigned int GetID() const { return NavMeshID; }

    unsigned int NavMeshID;
};

class ObstacleTaskData {
public:
    ObstacleTaskData(BSNavmeshInfo* apInfo);

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    BSNavmeshInfo* pInfo;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

class NavMeshObstacleManager {
private:
    ObstacleTaskData* GetTaskForNavMesh(BSNavmeshInfo* apNavMesh);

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
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    BSTHashMap<unsigned int, ObstacleTaskData*, BSTDefaultScatterTable> TaskMap;
};

// src: PC_PDB_2019 0x14075b050
ObstacleTaskData* NavMeshObstacleManager::GetTaskForNavMesh(BSNavmeshInfo* apNavMesh)
{
    ObstacleTaskData* ptask;
    if (!TaskMap.GetAt(apNavMesh->GetID(), ptask)) {
        ptask = new ObstacleTaskData(apNavMesh);
        TaskMap.SetAt(apNavMesh->GetID(), ptask);
    }
    return ptask;
}
}   // namespace f4m_14075b050

// @f4 0x14075b890
// NavMeshObstacleManager::ReallyRemoveObstaclesForReference   navmeshobstaclemanager.cpp:640
namespace f4m_14075b8a0 {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        Assign(other.m_pObject);
    }
    void Assign(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        m_pObject = apObject;
    }
    ~NiPointer()
    {
        T* object = m_pObject;
        if (object)
            object->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& other)
    {
        if (m_pObject != other.m_pObject) {
            T* old = m_pObject;
            m_pObject = other.m_pObject;
            if (m_pObject)
                m_pObject->IncRefCount();
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    bool operator==(const NiPointer& other) const { return m_pObject == other.m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apItem) : item(apItem) {}
        T& operator*() const { return *item; }
        bool operator!=(const iterator& other) const { return item != other.item; }
        iterator& operator++()
        {
            ++item;
            return *this;
        }

        T* item;
    };

    T* begin() { if (!size) return 0; return static_cast<T*>(this->data); }
    T* end() { if (!size) return 0; return static_cast<T*>(this->data) + size; }
    iterator ibegin() { return iterator(begin()); }
    iterator iend() { return iterator(end()); }
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t tail = size - index - count;
        uint32_t moved = tail < count ? tail : count;
        for (uint32_t i = 0; i < count; ++i)
            static_cast<T*>(this->data)[index + i].~T();
        MoveItems(this->data, index, size - moved, moved, sizeof(T));
        size -= count;
    }
    void Free()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
};

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    ~BSTScatterTableEntry() { next = 0; }
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class T>
struct BSTScatterTableDefaultHashPolicy<T*> {
    static bool Equal(T* const& left, T* const& right) { return left == right; }
    static unsigned int Hash(T* const& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
        return hash;
    }
};


template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    struct AlwaysMatchFunctor {
        bool operator()(const Value&) const { return true; }
    };

    template <class F>
    bool ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x14075ee30
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key, F& functor)
{
    bool removed = false;
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (!entry->IsEmpty()) {
            Entry* previous = 0;
            do {
                if (Traits::Hasher::Equal(entry->GetKey(), key)) {
                    if (functor(entry->GetValue())) {
                        Entry* next = entry->GetNext();
                        removed = true;
                        if (next == sentinel) {
                            if (previous)
                                previous->SetNext(sentinel);
                            entry->~Entry();
                        } else {
                            entry->~Entry();
                            entry->Relocate(*next);
                            next->SetNext(0);
                        }
                        ++freeCount;
                    }
                    break;
                }
                previous = entry;
                entry = entry->GetNext();
            } while (entry != sentinel);
        }
    }
    return removed;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    bool RemoveAt(const typename Kernel::Key& key)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::AlwaysMatchFunctor functor;
        return Kernel::ConditionalRemoveAt(this->entries, hash, key, functor);
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }
    bool RemoveAt(const K& key) { return table.RemoveAt(key); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class BSNavmeshInfo;
class bhkNPCollisionObject;

template <class T, class Allocator, class U>
uint32_t Find(BSTArray<T, Allocator>& array, const U& item)
{
    uint32_t found = 0xffffffff;
    uint32_t count = array.size;
    for (uint32_t i = 0; i < count && found == 0xffffffff; ++i) {
        if (array[i] == item)
            found = i;
    }
    return found;
}

template <class T, class Allocator, class U>
bool RemoveFirstEqualFast(BSTArray<T, Allocator>& array, const U& item)
{
    uint32_t index = Find(array, item);
    if (index != 0xffffffff)
        array.RemoveFast(index, 1);
    return index != 0xffffffff;
}

class BSNavmeshObstacleData : public NiRefObject {
public:
    const bhkNPCollisionObject* GetCollisionObject() const { return pCollisionObject; }

    const bhkNPCollisionObject* pCollisionObject;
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
    uint64_t unk118;
    uint64_t unk120;
    BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator> NavmeshInfoA;
};

enum OBSTACLE_TASK_TYPE {
};

class ObstacleTaskData {
public:
    bool AddOperation(const NiPointer<BSNavmeshObstacleData>& aspObstacle, OBSTACLE_TASK_TYPE aeType);
};

class BSNavmeshReferenceObstacleArray : public NiRefObject {
public:
    uint64_t unk10;
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> ObstacleA;
};

class TESObjectREFR;

class NavMeshObstacleManager {
public:
private:
    void ReallyRemoveObstaclesForReference(unsigned int aiFormID);
    ObstacleTaskData* GetTaskForNavMesh(BSNavmeshInfo* apNavmeshInfo);

public:
    bool unk00;
    bool bUpdateAllObstacles;
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTDefaultScatterTable> FormIDMap;
    BSTArray<TESObjectREFR*, BSTArrayHeapAllocator> QueuedRefsToAddA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> QueuedRefsToRemoveA;
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> ObstaclesUpdateA;
    BSTArray<const bhkNPCollisionObject*, BSTArrayHeapAllocator> ObstaclesToAddToUpdateA;
    BSTArray<const bhkNPCollisionObject*, BSTArrayHeapAllocator> ObstaclesToRemoveFromUpdateA;
    BSTHashMap<const bhkNPCollisionObject*, NiPointer<BSNavmeshObstacleData>, BSTDefaultScatterTable> ColObjToObstacleMap;
};

// src: PC_PDB_2019 0x14075b8a0
void NavMeshObstacleManager::ReallyRemoveObstaclesForReference(unsigned int aiFormID)
{
    NiPointer<BSNavmeshReferenceObstacleArray> spArray;
    if (FormIDMap.GetAt(aiFormID, spArray)) {
        FormIDMap.RemoveAt(aiFormID);
        for (uint32_t i = 0; i < spArray->ObstacleA.size; ++i) {
            NiPointer<BSNavmeshObstacleData>& spObstacle = spArray->ObstacleA[i];
            ColObjToObstacleMap.RemoveAt(spObstacle->GetCollisionObject());
            RemoveFirstEqualFast(ObstaclesUpdateA, spObstacle);
            if (spObstacle->NavmeshInfoA.size) {
                for (uint32_t j = 0; j < spObstacle->NavmeshInfoA.size; ++j)
                    GetTaskForNavMesh(spObstacle->NavmeshInfoA[j])->AddOperation(spObstacle, static_cast<OBSTACLE_TASK_TYPE>(0x20));
                spObstacle->NavmeshInfoA.Free();
            }
        }
    }
}
}   // namespace f4m_14075b8a0

// @f4 0x14075bb00
// NavMeshObstacleManager::AddActivationListener   navmeshobstaclemanager.cpp:864
namespace f4m_14075bb10 {
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<unsigned int, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

struct hknpEventType
{
    enum Enum
    {
        BODY_DEACTIVATED = 11
    };
};

struct hknpEventHandlerInput;
struct hknpEvent;
class NavMeshObstacleManager;

// stand-in for hkSignal2<const hknpEventHandlerInput&, const hknpEvent&> (only the member used here)
struct hknpEventSignal
{
public:
    struct Slot;

    // hkSignal2<..>::subscribe<NavMeshObstacleManager, void (NavMeshObstacleManager::*)(const hknpEventHandlerInput&, const hknpEvent&)>
    Slot* hkSignal2_subscribe(NavMeshObstacleManager* apInstance, void (NavMeshObstacleManager::*apMethod)(const hknpEventHandlerInput&, const hknpEvent&), const char* apName);
};

class hknpWorld
{
public:
    hknpEventSignal& getEventSignal(hknpEventType::Enum aeType, hknpBodyId aBodyId);
};

// stand-in for the Bethesda hknpWorld subclass (only the members used here)
class hknpBSWorld : public hknpWorld
{
public:
    void hknpBSWorld_markForWrite();   // markForWrite
    void hknpBSWorld_markForRead();   // markForRead
    void hknpBSWorld_unmarkForWrite();   // unmarkForWrite
    void hknpBSWorld_unmarkForRead();   // unmarkForRead
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141d993f0 / 0x141dcb240)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->hknpBSWorld_markForRead();
        else
            pWorld->hknpBSWorld_markForWrite();
    }

    bhkWorldLock(hknpBSWorld* apWorld, LockType aeType) : pWorld(apWorld), eType(aeType)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (pWorld)
                Lock();
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->hknpBSWorld_unmarkForRead();
            else
                pWorld->hknpBSWorld_unmarkForWrite();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

class bhkPhysicsSystem
{
public:
    hknpBSWorld* accessWorld();
};

class bhkNPCollisionObject
{
public:
    hknpBSWorld* bhkNPCollisionObject_GetWorld() const;   // bhkNPCollisionObject::AccessWorld
    hknpBodyId GetBodyId() const;

    unsigned char pad00[0x20];
    NiPointer<bhkPhysicsSystem> spSystem;   // 20
    unsigned int uiSystemBodyIdx;           // 28
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

struct BSTSetKeyValuePolicy {
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
        return hash;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return first; }
    K& GetValue() { return first; }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V&, BSTScatterTableEntry* nextEntry)
    {
        first = key;
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    BSTScatterTableEntry* next;
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }
    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140761080
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, template <class> class HashPolicy>
class BSTSet {
public:
    __forceinline void Insert(const K& key) { table.SetAt(key, key); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, K, BSTSetKeyValuePolicy, HashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, K, BSTSetKeyValuePolicy> >, 8> > table;
};

// stand-ins for BSTSingletonSDM<NavMeshObstacleManager, BSTSingletonSDMOpStaticBuffer> (two empty bases: the
// game passes the member-function pointer as a 16-byte multiple-inheritance pointer)
struct BSTSingletonSDMBase
{
};

struct BSTSingletonSDMOpStaticBuffer
{
};

class NavMeshObstacleManager : public BSTSingletonSDMBase, public BSTSingletonSDMOpStaticBuffer
{
public:
    void AddActivationListener(const bhkNPCollisionObject* apColObj);

private:
    void onBodyDeactivatedEvent(const hknpEventHandlerInput& arInput, const hknpEvent& arEvent);

public:
    unsigned char pad001[0xd8];
    BSTSet<const bhkNPCollisionObject*, BSTScatterTableDefaultHashPolicy> RemoveSignalSet;   // E0
};

typedef char CheckRemoveSignalSet[offsetof(NavMeshObstacleManager, RemoveSignalSet) == 0xe0 ? 1 : -1];

// src: PC_PDB_2019 0x14075bb10
void NavMeshObstacleManager::AddActivationListener(const bhkNPCollisionObject* apColObj)
{
    const bhkNPCollisionObject* pColObj = apColObj;
    bhkWorldLock lock(pColObj->bhkNPCollisionObject_GetWorld(), bhkWorldLock::kWrite);
    hknpBSWorld* pWorld = pColObj->spSystem->accessWorld();
    if (pWorld)
    {
        hknpEventSignal& signal = pWorld->getEventSignal(hknpEventType::BODY_DEACTIVATED, pColObj->GetBodyId());
        signal.hkSignal2_subscribe(this, &NavMeshObstacleManager::onBodyDeactivatedEvent, "NavMeshObstacleManager");
        RemoveSignalSet.Insert(apColObj);
    }
}
}   // namespace f4m_14075bb10

// @f4 0x14075ddf0
// <lambda_700f89ad3a33a86e4c9814f153a12d91>::operator()   navmeshobstaclemanager.cpp:1650
namespace f4m_14075de00 {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

namespace BSContainer {
enum ForEachResult {
    kStop,
    kContinue,
};
}

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            pPtr->DecRef();
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            if (object)
                object->IncRef();
            pPtr = object;
            if (previous)
                previous->DecRef();
        }
        return *this;
    }

    T* pPtr;
};

class NiAVObject;
class BGSKeyword;
class TBO_InstanceData;

struct hknpBodyId {
    bool isValid() const { return m_serialAndIndex != 0x7fffffff; }

    unsigned int m_serialAndIndex;
};

class hknpBody {
public:
    bool IsAddedToWorld() const { return unk6C + 1 != 0; }

    uint64_t unk00[13];
    unsigned int unk68;
    unsigned int unk6C;
};

class bhkNPCollisionObject {
public:
    hknpBodyId GetBodyId() const;
    const hknpBody* GetBody() const;
};

class BSNavmeshObstacleData {
public:
    BSNavmeshObstacleData();
    virtual ~BSNavmeshObstacleData();

    uint64_t unk08;
    bhkNPCollisionObject* pCollisionObject;
    uint64_t unk18[33];
    uint16_t unk120;
    bool bAlwaysCut;
    uint8_t unk123;
    uint32_t unk124;
    uint64_t unk128[4];
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class TESObjectREFR : public TESForm {
public:
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05A();
    virtual void Unk05B();
    virtual void Unk05C();
    virtual void Unk05D();
    virtual void Unk05E();
    virtual void Unk05F();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06A();
    virtual void Unk06B();
    virtual void Unk06C();
    virtual void Unk06D();
    virtual void Unk06E();
    virtual void Unk06F();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07A();
    virtual void Unk07B();
    virtual void Unk07C();
    virtual void Unk07D();
    virtual void Unk07E();
    virtual void Unk07F();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk08A();
    virtual void Unk08B();
    virtual NiAVObject* Get3D() const;
    virtual void Unk08D();
    virtual void Unk08E();
    virtual void Unk08F();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk09A();
    virtual void Unk09B();
    virtual void Unk09C();
    virtual void Unk09D();
    virtual void Unk09E();
    virtual void Unk09F();
    virtual void Unk0A0();
    virtual void Unk0A1();
    virtual void Unk0A2();
    virtual void Unk0A3();
    virtual void Unk0A4();
    virtual void Unk0A5();
    virtual void Unk0A6();
    virtual void Unk0A7();
    virtual void Unk0A8();
    virtual void Unk0A9();
    virtual void Unk0AA();
    virtual void Unk0AB();
    virtual void Unk0AC();
    virtual void Unk0AD();
    virtual void Unk0AE();
    virtual void Unk0AF();
    virtual void Unk0B0();
    virtual void Unk0B1();
    virtual void Unk0B2();
    virtual void Unk0B3();
    virtual void Unk0B4();
    virtual void Unk0B5();
    virtual void Unk0B6();
    virtual void Unk0B7();
    virtual void Unk0B8();
    virtual void Unk0B9();
    virtual void Unk0BA();
    virtual void Unk0BB();
    virtual void Unk0BC();
    virtual void Unk0BD();
    virtual void Unk0BE();
    virtual void Unk0BF();
    virtual bool IsDynamic(bool abCheck);

    uint64_t unk20[6];
    IKeywordFormBase keywords;
};

extern "C" bool TESForm_IsCreated(const TESForm* apForm);
struct CollisionVisitor;
extern "C" void BSVisit_TraverseScenegraphNPCollision(NiAVObject* apRoot, const CollisionVisitor& arFunctor);

extern "C" BGSKeyword* PowerArmor_GetFurnitureKeyword();
extern "C" BGSKeyword* InteractionUtils_GetCutNavmeshWhenLandedKeyword();

class ObstacleRefData {
public:
    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

    virtual ~ObstacleRefData();
    virtual void DeleteThis();

    volatile long refCount;
};

struct AddObstaclesFunctor;

class NavMeshObstacleManager {
    friend struct AddObstaclesFunctor;

public:
    virtual ~NavMeshObstacleManager();

private:
    void UpdateObstaclesForReference(unsigned int auiFormID, TESObjectREFR* apRef);
    void ReallyAddObstaclesForReference(TESObjectREFR* apRef);

    BSTHashMap<unsigned int, BSTSmartPointer<ObstacleRefData>, BSTDefaultScatterTable> RefMap;
};

struct CollisionVisitor {
    CollisionVisitor(BSNavmeshObstacleData& arData) : tempData(arData) {}

    BSNavmeshObstacleData& tempData;
};

struct AddObstaclesFunctor {
    BSContainer::ForEachResult lambda_700f89ad_op_call(TESObjectREFR* const& pref, bool& abRemove) const;

    NavMeshObstacleManager* pManager;
};

// src: PC_PDB_2019 0x14075de00
BSContainer::ForEachResult AddObstaclesFunctor::lambda_700f89ad_op_call(TESObjectREFR* const& pref, bool& abRemove) const
{
    BSTSmartPointer<ObstacleRefData> spData;
    unsigned int uiformID = pref->iFormID;
    if (pManager->RefMap.GetAt(uiformID, spData)) {
        pManager->UpdateObstaclesForReference(pref->iFormID, pref);
        abRemove = true;
    } else if (pref->Get3D()) {
        BSNavmeshObstacleData tempData;
        if (pref->keywords.HasKeyword(PowerArmor_GetFurnitureKeyword(), 0)
            || (!pref->IsDynamic(false) && pref->keywords.HasKeyword(InteractionUtils_GetCutNavmeshWhenLandedKeyword(), 0)))
            tempData.bAlwaysCut = true;
        else {
            tempData.bAlwaysCut = false;
            tempData.bAlwaysCut = TESForm_IsCreated(pref) && !pref->IsDynamic(false);
        }
        NiAVObject* p3D = pref->Get3D();
        BSVisit_TraverseScenegraphNPCollision(p3D, CollisionVisitor(tempData));
        bool bAdd = false;
        if (!tempData.pCollisionObject) {
            if (tempData.bAlwaysCut)
                goto add;
        } else {
            if (tempData.pCollisionObject->GetBodyId().isValid())
                bAdd = tempData.pCollisionObject->GetBody()->IsAddedToWorld();
            if (bAdd || tempData.bAlwaysCut) {
add:
                pManager->ReallyAddObstaclesForReference(pref);
                abRemove = true;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_14075de00

// @f4 0x140761ed0
// BSNavmeshReferenceObstacleArray::BSNavmeshReferenceObstacleArray   bsnavmeshobstacledata.h:145
namespace f4m_140761ee0 {
// src: PC_PDB_2019 0x140761ee0
// Shared/Pathfinding/Obstacle/NavMeshObstacleManager.cpp

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase (not declared in BSTArray.h yet; see there)
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* pAllocator);
void BSTArrayBase_ctor(BSTArrayBase* pBase);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // The real constructor runs both base constructors; they are called by placeholder (see BSTArray.h).
    // __assume stands in for base-subobject construction, which never null-checks this.
    BSTArray()
    {
        __assume(this != 0);
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }
};

extern unsigned int NiRefObject_ms_uiObjects;  // NiRefObject::ms_uiObjects

class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(reinterpret_cast<long*>(&NiRefObject_ms_uiObjects)); }
    virtual ~NiRefObject();

    unsigned int m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class BSNavmeshObstacleData;

class BSNavmeshReferenceObstacleArray : public NiRefObject
{
public:
    BSNavmeshReferenceObstacleArray();
    virtual ~BSNavmeshReferenceObstacleArray();

    unsigned int SourceFormID;
    float SourceScale;
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> Obstacles;
};

BSNavmeshReferenceObstacleArray::BSNavmeshReferenceObstacleArray() : SourceFormID(0xFFFFFFFF), SourceScale(1.0f)
{
}
}   // namespace f4m_140761ee0

// @f4 0x140762700
// BSNavmeshReferenceObstacleArray::~BSNavmeshReferenceObstacleArray   bsnavmeshobstacledata.h:148
namespace f4m_140762710 {
extern volatile long NiRefObject_ms_uiObjects; // NiRefObject's count of live objects

// src: RTTI (NiRefObject)
class NiRefObject {
public:
    // Counts the object out.
    virtual ~NiRefObject() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }

    uint32_t m_uiRefCount;
};

// The member destroyed by BSNavmeshReferenceObstacleArray's destructor.  src: reasoned
struct BSNavmeshReferenceObstacleArrayMember {
    void* data;
};

// destructor of the member
void BSTArray_dtor(BSNavmeshReferenceObstacleArrayMember* member);

// src: RTTI (BSNavmeshReferenceObstacleArray)
class BSNavmeshReferenceObstacleArray : public NiRefObject {
public:
    virtual ~BSNavmeshReferenceObstacleArray();
    uint8_t unk10[0x8];
    BSNavmeshReferenceObstacleArrayMember member;
};

// src: RTTI (BSNavmeshReferenceObstacleArray vtable, then NiRefObject's)
BSNavmeshReferenceObstacleArray::~BSNavmeshReferenceObstacleArray()
{
    BSTArray_dtor(&member);
}
}   // namespace f4m_140762710

// @f4 0x140762da0
// `anonymous namespace'::DebugTextPrinterFunctor::operator()   navmeshobstaclemanager.cpp:2309
namespace f4m_140762db0 {
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    uint32_t GetSize() const { return size; }
};

inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void DecRefCount()
    {
        if (AtomicDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& rhs);
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class TESForm {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual const char* GetFormEditorID() const;   // slot 0x1d0/8
    char pad08[0x14 - 0x8];
    uint32_t formID;    // 0x14
    uint32_t GetFormID() const { return formID; }
};

class Pathing {
public:
    TESForm* GetFormByNumericID(unsigned int auiFormID) const;
};

extern Pathing* DAT_1458cd038;   // Pathing::pinstanceS

struct NavMeshEntry_140762db0 {
    uint32_t uiNavMeshID;
};

struct ObstacleData_140762db0 {
    char pad00[0x128];
    BSTArray<NavMeshEntry_140762db0*> NavMeshArray;   // 0x128
};

class BSNavmeshReferenceObstacleArray : public NiRefObject {
public:
    char pad10[0x18 - 0x10];
    BSTArray<ObstacleData_140762db0*> ObstacleArray;   // 0x18
};

class DebugTextPrinter_140762db0 {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void Print(int a, int b, const char* format, ...);   // slot 0x30/8
};

namespace BSContainer {
enum ForEachResult { STOP = 0, CONTINUE = 1 };
}

class DebugTextPrinterFunctor {
public:
    BSContainer::ForEachResult DebugTextPrinterFunctor_op_call(unsigned int auiFormID, NiPointer<BSNavmeshReferenceObstacleArray> arspArray);
    DebugTextPrinter_140762db0* pPrinter;
};

// src: PC_PDB_2019 0x140762db0  `anonymous namespace'::DebugTextPrinterFunctor::operator()
BSContainer::ForEachResult DebugTextPrinterFunctor::DebugTextPrinterFunctor_op_call(unsigned int auiFormID, NiPointer<BSNavmeshReferenceObstacleArray> arspArray)
{
    TESForm* pform = DAT_1458cd038->GetFormByNumericID(auiFormID);
    if (pform)
        pPrinter->Print(1, 3, "Reference: %s(%08x)", pform->GetFormEditorID(), pform->GetFormID());
    for (uint32_t i = 0; i < arspArray->ObstacleArray.GetSize(); ++i) {
        for (uint32_t j = 0; j < arspArray->ObstacleArray[i]->NavMeshArray.GetSize(); ++j)
            pPrinter->Print(1, 3, "Navmesh %08x", arspArray->ObstacleArray[i]->NavMeshArray[j]->uiNavMeshID);
    }
    return BSContainer::CONTINUE;
}
}   // namespace f4m_140762db0

// @f4 0x142a64e30
// `dynamic initializer for 'bBackgroundNavmeshUpdate''   navmeshobstaclemanager.cpp:100
namespace f4m_142a64e40 {
// src: PC_PDB_2019 0x142a64e40: bBackgroundNavmeshUpdate. One definition, two functions: its dynamic initializer 0x142a64e40 and its atexit
// destructor 0x142bbdd30.
SettingT<INISettingCollection> bBackgroundNavmeshUpdate("bBackgroundNavmeshUpdate:Pathfinding", true);
}   // namespace f4m_142a64e40

// @f4 0x142a64e90
// `dynamic initializer for 'bCutDoors''   navmeshobstaclemanager.cpp:103
namespace f4m_142a64ea0 {
// src: PC_PDB_2019 0x142a64ea0: bCutDoors. One definition, two functions: its dynamic initializer 0x142a64ea0 and its atexit
// destructor 0x142bbdd70.
SettingT<INISettingCollection> bCutDoors("bCutDoors:Pathfinding", true);
}   // namespace f4m_142a64ea0

// @f4 0x142bbdd20
// `dynamic atexit destructor for 'bBackgroundNavmeshUpdate''
namespace f4m_142bbdd30 {
// src: PC_PDB_2019 0x142a64e40: bBackgroundNavmeshUpdate. One definition, two functions: its dynamic initializer 0x142a64e40 and its atexit
// destructor 0x142bbdd30.
SettingT<INISettingCollection> bBackgroundNavmeshUpdate("bBackgroundNavmeshUpdate:Pathfinding", true);
}   // namespace f4m_142bbdd30

// @f4 0x142bbdd60
// `dynamic atexit destructor for 'bCutDoors''
namespace f4m_142bbdd70 {
// src: PC_PDB_2019 0x142a64ea0: bCutDoors. One definition, two functions: its dynamic initializer 0x142a64ea0 and its atexit
// destructor 0x142bbdd70.
SettingT<INISettingCollection> bCutDoors("bCutDoors:Pathfinding", true);
}   // namespace f4m_142bbdd70

// @f4 0x142bbde20
// `dynamic atexit destructor for 'fObstacleUpdateDeltaWhenMoving''
namespace f4m_142bbde30 {
// src: PC_PDB_2019 0x142a65020: fObstacleUpdateDeltaWhenMoving. One definition, two functions: its dynamic initializer 0x142a65020 and its atexit
// destructor 0x142bbde30.
SettingT<INISettingCollection> fObstacleUpdateDeltaWhenMoving("fObstacleUpdateDeltaWhenMoving:Pathfinding", 1.0f);
}   // namespace f4m_142bbde30

// @f4 0x142bbde60
// `dynamic atexit destructor for 'fObstacleUpdateDeltaWhenUnknown''
namespace f4m_142bbde70 {
// src: PC_PDB_2019 0x142a65090: fObstacleUpdateDeltaWhenUnknown. One definition, two functions: its dynamic initializer 0x142a65090 and its atexit
// destructor 0x142bbde70.
SettingT<INISettingCollection> fObstacleUpdateDeltaWhenUnknown("fObstacleUpdateDeltaWhenUnknown:Pathfinding", 5.0f);
}   // namespace f4m_142bbde70
