#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdlib.h>
#include "NiPoint3.h"
#include <new>
#include <string.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1424d6aa0
// DynamicNavmesh::~DynamicNavmesh   bsdynamicnavmesh.cpp:645
namespace f4m_1424d6ab0 {
class DynamicNavmesh;

extern "C" {
extern DynamicNavmesh* DAT_1458e0ae8;
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* alloc);
void BSTScatterTableBase_dtor(void* table);
void BSThread_Close(void* thread);
void DynamicNavmesh_BuildThread_Shutdown(void* thread);
void BSTArray_DestructItems(void* arr, uint32_t start, uint32_t count);
}

template <class T>
class BSTSingletonSDMBase {
public:
    ~BSTSingletonSDMBase() {
        DAT_1458e0ae8 = 0;
    }
};

struct BSTSetUint32 {
    ~BSTSetUint32() {
        BSTScatterTableBase_dtor(&tableStorage);
    }

    uint64_t pad0;
    uint8_t tableStorage[40];
};

template <class T, bool NeedsDestruct>
class LocalBSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ~LocalBSTArray() {
        if (data) {
            if (NeedsDestruct) {
                BSTArray_DestructItems(this, 0, size);
            }
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(static_cast<BSTArrayBase*>(this));
        BSTArrayHeapAllocator_dtor(static_cast<BSTArrayHeapAllocator*>(this));
    }
};

class DynamicNavmesh : public BSTSingletonSDMBase<DynamicNavmesh> {
public:
    struct PrecutActivationRecord {
        uint8_t pad[8];
    };

    struct OperationRecord {
        uint8_t pad[8];
    };

    class BuildThread {
    public:
        virtual ~BuildThread();

        uint8_t pad08[0x40];
        volatile bool bIsRunning;
    };

    ~DynamicNavmesh();

    uint64_t pad00;
    LocalBSTArray<PrecutActivationRecord, false> PrecutTogglesA;
    LocalBSTArray<uint32_t, false> NewNavmeshesToPrecutA;
    BSTSetUint32 ActivePrecutIDsA;
    LocalBSTArray<OperationRecord, true> OperationsA;
    BSSpinLock kUpdatePrecutLock;
    BSSpinLock kUpdateOperationsLock;
    BuildThread* pBuildThread;
    float LastModificationTime;
    bool bNeedsBuild;
    bool bWaitingForPathManager;
};

// src: PC_PDB_2019 0x1424d6ab0
DynamicNavmesh::~DynamicNavmesh() {
    if (pBuildThread) {
        if (pBuildThread->bIsRunning) {
            DynamicNavmesh_BuildThread_Shutdown(pBuildThread);
            BSThread_Close(pBuildThread);
        }
        delete pBuildThread;
        pBuildThread = 0;
    }
}
}   // namespace f4m_1424d6ab0

// @f4 0x1424d7a80
// DynamicNavmesh::RemoveNavmeshesForObject   bsdynamicnavmesh.cpp:908
namespace f4m_1424d7a90 {
// The thread's memory-context id.
extern __declspec(thread) uint32_t etMemContextS;
// The current time in milliseconds.
extern uint64_t DAT_145b5b6d8;

// Sets the thread's memory context for its lifetime.
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiSaved; }

    uint32_t uiSaved;
};

// src: PC_PDB_2019 (class name)
class TESForm {
public:
    void* unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
};

// src: PC_PDB_2019 (class name)
class TESObjectREFR : public TESForm {
};

// src: PC_PDB_2019 (class name)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() { return static_cast<T*>(this->data); }
    T& operator[](uint32_t index) { return begin()[index]; }

    void RemoveFast(uint32_t index, uint32_t count = 1)
    {
        uint32_t moveCount = count;
        if (size - index - count < moveCount) {
            moveCount = size - index - count;
        }
        DestructItems(index, count);
        MoveItems(this->data, index, size - moveCount, moveCount, sizeof(T));
        size -= count;
    }

private:
    void DestructItems(uint32_t index, uint32_t count);
};

// src: PC_PDB_2019 (class name)
class DynamicNavmesh {
public:
    // src: PC_PDB_2019 (class name)
    struct OperationRecord {
        uint32_t uiFormID;
        uint32_t unk04;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
        uint64_t unk60;
        uint64_t unk68;
        uint64_t unk70;
        uint64_t unk78;
        uint64_t unk80;
        uint64_t unk88;
        uint64_t unk90;
        uint64_t unk98;
        uint64_t unka0;
        uint64_t unka8;
        uint64_t unkb0;
        uint64_t unkb8;
    };

    void RemoveNavmeshesForObject(const TESObjectREFR* const apRef);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    BSTArray<OperationRecord> OperationsA;
    BSSpinLock kUpdatePrecutLock;
    BSSpinLock kUpdateOperationsLock;
    void* pBuildThread;
    float LastModificationTime;
    bool bNeedsBuild;
    bool bWaitingForPathManager;
};

// src: PC_PDB_2019 0x1424d7a90
void DynamicNavmesh::RemoveNavmeshesForObject(const TESObjectREFR* const apRef)
{
    MemoryContextScope kContext(0x4a);
    {
        uint32_t uiFormID = apRef->formID;
        BSAutoLock<BSSpinLock> kLock(kUpdateOperationsLock);
        for (int i = 0; i < (int)OperationsA.size; ++i) {
            if (OperationsA[i].uiFormID == uiFormID) {
                OperationsA.RemoveFast(i);
                --i;
                LastModificationTime = (float)DAT_145b5b6d8 * 0.001f;
                bNeedsBuild = true;
            }
        }
    }
}
}   // namespace f4m_1424d7a90

// @f4 0x1424d7ce0
// DynamicNavmesh::Update   bsdynamicnavmesh.cpp:688
namespace f4m_1424d7cf0 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long dwMilliseconds);

extern __declspec(thread) int32_t etMemContextS;

struct MemoryContextScope {
    MemoryContextScope(int32_t aiContext)
    {
        iPrevious = etMemContextS;
        etMemContextS = aiContext;
    }
    ~MemoryContextScope() { etMemContextS = iPrevious; }

    int32_t iPrevious;
};

class BSPathManager {
public:
    static BSPathManager* QInstance();
    void RequestPause();
    bool QPaused();
    void Resume();
};

extern uint32_t DAT_1458cd0c8;
extern BSPathManager DAT_1458cd0a8;
void* BSPathManager_ctor(void* apThis);
void QInstance_2_destroy_instance();

class NavMeshObstacleManager {
public:
    void NavMeshObstacleManager_RequestPause();
    void NavMeshObstacleManager_Resume();
    void QueueUpdateAllObstacle();

    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2A0;
    int32_t eState;
};

extern NavMeshObstacleManager* DAT_1458d0af8;

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpReadScope {
    hknpReadScope(hknpThreadSafetyCheck& arCheck) : pCheck(&arCheck) { pCheck->acquireReadAccess(); }
    ~hknpReadScope() { pCheck->releaseReadAccess(); }

    hknpThreadSafetyCheck* pCheck;
};

class hknpWorld {
public:
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2A0;
    void* unk2A8;
    void* unk2B0;
    void* unk2B8;
    void* unk2C0;
    void* unk2C8;
    void* unk2D0;
    void* unk2D8;
    void* unk2E0;
    void* unk2E8;
    void* unk2F0;
    void* unk2F8;
    void* unk300;
    void* unk308;
    void* unk310;
    void* unk318;
    void* unk320;
    void* unk328;
    void* unk330;
    void* unk338;
    void* unk340;
    void* unk348;
    void* unk350;
    void* unk358;
    void* unk360;
    void* unk368;
    void* unk370;
    void* unk378;
    void* unk380;
    void* unk388;
    void* unk390;
    void* unk398;
    void* unk3A0;
    void* unk3A8;
    void* unk3B0;
    void* unk3B8;
    void* unk3C0;
    void* unk3C8;
    void* unk3D0;
    void* unk3D8;
    void* unk3E0;
    void* unk3E8;
    void* unk3F0;
    int32_t unk3F8;
    int32_t unk3FC;
    void* unk400;
    void* unk408;
    void* unk410;
    void* unk418;
    void* unk420;
    void* unk428;
    void* unk430;
    void* unk438;
    void* unk440;
    void* unk448;
    void* unk450;
    void* unk458;
    void* unk460;
    void* unk468;
    void* unk470;
    void* unk478;
    void* unk480;
    void* unk488;
    void* unk490;
    void* unk498;
    void* unk4A0;
    void* unk4A8;
    void* unk4B0;
    void* unk4B8;
    void* unk4C0;
    void* unk4C8;
    void* unk4D0;
    void* unk4D8;
    void* unk4E0;
    void* unk4E8;
    void* unk4F0;
    void* unk4F8;
    void* unk500;
    void* unk508;
    void* unk510;
    void* unk518;
    void* unk520;
    void* unk528;
    void* unk530;
    void* unk538;
    void* unk540;
    void* unk548;
    void* unk550;
    void* unk558;
    void* unk560;
    void* unk568;
    void* unk570;
    void* unk578;
    void* unk580;
    void* unk588;
    void* unk590;
    void* unk598;
    void* unk5A0;
    void* unk5A8;
    void* unk5B0;
    void* unk5B8;
    void* unk5C0;
    void* unk5C8;
    void* unk5D0;
    void* unk5D8;
    void* unk5E0;
    void* unk5E8;
    void* unk5F0;
    void* unk5F8;
    void* unk600;
    void* unk608;
    void* unk610;
    void* unk618;
    void* unk620;
    void* unk628;
    void* unk630;
    void* unk638;
    void* unk640;
    void* unk648;
    void* unk650;
    void* unk658;
    void* unk660;
    void* unk668;
    void* unk670;
    void* unk678;
    void* unk680;
    void* unk688;
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class bhkWorld {
public:
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    hknpWorld* pWorld;
};

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

class TES {
public:
    TESObjectCELL* GetCurrentCell();
};

extern TES* tes_f;
extern uint64_t DAT_145b5b6d8;

class DynamicNavmesh {
public:
    class BuildThread {
    public:
        void Finish();
        void ClearTask();
        bool HasTask() const { return pTask != 0; }
        bool IsFinished() const { return WaitForSingleObject(hFinishedEvent, 0) == 0; }

        void* unk000;
        void* unk008;
        void* unk010;
        void* unk018;
        void* unk020;
        void* unk028;
        void* unk030;
        void* unk038;
        void* unk040;
        void* unk048;
        void* unk050;
        void* unk058;
        void* unk060;
        void* unk068;
        void* unk070;
        void* unk078;
        void* unk080;
        void* unk088;
        void* unk090;
        void* unk098;
        void* hFinishedEvent;
        void* pTask;
    };

    void Update();

private:
    void SubmitBuildTask();

public:
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    BuildThread* pBuildThread;
    float LastModificationTime;
    bool bNeedsBuild;
    bool bWaitingForPathManager;
};

// src: PC_PDB_2019 0x1424d7cf0
void DynamicNavmesh::Update()
{
    MemoryContextScope scope(0x4a);
    if (pBuildThread->HasTask()) {
        if (pBuildThread->IsFinished()) {
            if (!bWaitingForPathManager) {
                BSPathManager::QInstance()->RequestPause();
                bWaitingForPathManager = true;
            }
            // Q14: BSPathManager::QInstance inlined here, with its function-local static "instance" written out by
            // hand, because the shared symbol map has no names for it or its guard yet
            if (!(DAT_1458cd0c8 & 1)) {
                DAT_1458cd0c8 |= 1;
                BSPathManager_ctor(&DAT_1458cd0a8);
                atexit(QInstance_2_destroy_instance);
            }
            if (DAT_1458cd0a8.QPaused()) {
                DAT_1458d0af8->NavMeshObstacleManager_RequestPause();
                if (DAT_1458d0af8->eState == 3) {
                    pBuildThread->Finish();
                    pBuildThread->ClearTask();
                    BSPathManager::QInstance()->Resume();
                    DAT_1458d0af8->NavMeshObstacleManager_Resume();
                    DAT_1458d0af8->QueueUpdateAllObstacle();
                    bWaitingForPathManager = false;
                }
            }
        }
    } else if (bNeedsBuild) {
        if (static_cast<float>(DAT_145b5b6d8) * 0.001f - LastModificationTime > 5.0f) {
            TES* pTES = tes_f;
            if (pTES) {
                TESObjectCELL* pCell = pTES->GetCurrentCell();
                if (pCell && pCell->GetHavokWorld() && pCell->GetHavokWorld()->pWorld) {
                    hknpWorld* pWorld = pCell->GetHavokWorld()->pWorld;
                    int32_t iValue;
                    {
                        hknpReadScope lock(pWorld->m_threadSafetyCheck);
                        iValue = pWorld->unk3FC;
                    }
                    if (iValue) {
                        DAT_1458d0af8->NavMeshObstacleManager_RequestPause();
                        if (DAT_1458d0af8->eState == 3) {
                            SubmitBuildTask();
                            DAT_1458d0af8->NavMeshObstacleManager_Resume();
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1424d7cf0

// @f4 0x1424d7f50
// DynamicNavmesh::SetPrecutActivation   bsdynamicnavmesh.cpp:951
namespace f4m_1424d7f60 {
extern __declspec(thread) unsigned etMemContextS;
struct ScopedMemoryContext {
  unsigned previous;
  ScopedMemoryContext(unsigned id) : previous(etMemContextS) {
    etMemContextS = id;
  }
  ~ScopedMemoryContext() { etMemContextS = previous; }
};
extern unsigned long long DAT_145b5b6d8;
extern const void *DAT_142c4a948[];
extern const void *DAT_142c496c8[];
namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, unsigned auiData, unsigned aInitialValue);
}
extern bool BSTScatterTableKernel_SetAt(void *, void *, unsigned, const unsigned &,
                          const unsigned &, void *);
extern void BSTScatterTableBase_Rehash(void *);
namespace BSNavmeshMath {
class __declspec(align(16)) OrientedBoundingBox {
public:
  float rotation[3][4];
  NiPoint3 translation;
  float scale;
  NiPoint3 MinLocalPos, MaxLocalPos;
  OrientedBoundingBox() : scale(1.0f) {}
  OrientedBoundingBox &operator=(const OrientedBoundingBox &);
};
} // namespace BSNavmeshMath
struct PrecutEntry {
  unsigned key;
  PrecutEntry *next;
};
struct PrecutTable {
  unsigned traits, capacity, freeCount, lastFree;
  PrecutEntry *sentinel;
  void *allocator;
  PrecutEntry *entries;
  static unsigned Hash(unsigned key) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    return hash;
  }
  __forceinline PrecutEntry *Find(unsigned key) const {
    unsigned hash = Hash(key);
    PrecutEntry *found = 0;
    if (entries) {
      PrecutEntry *entry = &entries[hash & (capacity - 1)];
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found;
  }
  __forceinline void Insert(const unsigned &key, unsigned hash) {
    struct NoOpPreviousValueFunctor {
    } ignore;
    while (!BSTScatterTableKernel_SetAt(this, entries, hash, key, key, &ignore))
      BSTScatterTableBase_Rehash(this);
  }
  __forceinline void Remove(unsigned key) {
    unsigned hash = Hash(key);
    if (!entries)
      return;
    PrecutEntry *entry = &entries[hash & (capacity - 1)];
    if (!entry->next)
      return;
    PrecutEntry *previous = 0;
    do {
      if (entry->key == key) {
        PrecutEntry *next = entry->next;
        if (next == sentinel) {
          if (previous)
            previous->next = sentinel;
          entry->next = 0;
        } else {
          entry->next = 0;
          memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
          next->next = 0;
        }
        ++freeCount;
        return;
      }
      previous = entry;
      entry = entry->next;
    } while (entry != sentinel);
  }
};
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T &Append() {
    struct HeapFunctor {
      const void *const *vtable;
      BSTArrayHeapAllocator *allocator;
    };
    HeapFunctor functor = {DAT_142c4a948, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<IAllocatorFunctor &>(functor), capacity, sizeof(T));
    functor.vtable = DAT_142c496c8;
    if (index != ~0u)
      new (static_cast<T *>(data) + index) T;
    return static_cast<T *>(data)[index];
  }
};
class DynamicNavmesh {
  struct PrecutActivationRecord {
    unsigned PrecutID;
    BSNavmeshMath::OrientedBoundingBox Bounds;
    bool SetActive;
  };
  char singletonState[8];
  BSTArray<PrecutActivationRecord> PrecutTogglesA;
  BSTArray<unsigned> NewNavmeshesToPrecutA;
  void *setState;
  PrecutTable ActivePrecutIDsA;
  char OperationsA[24];
  BSSpinLock kUpdatePrecutLock, kUpdateOperationsLock;
  void *pBuildThread;
  float LastModificationTime;
  bool bNeedsBuild;

public:
  void SetPrecutActivation(unsigned, BSNavmeshMath::OrientedBoundingBox &,
                           bool);
};

// src: PC_PDB_2019 0x1424d7f60
void DynamicNavmesh::SetPrecutActivation(
    unsigned aPrecutID, BSNavmeshMath::OrientedBoundingBox &arOBB,
    bool aIsActive) {
  unsigned id = aPrecutID;
  ScopedMemoryContext context(74);
  BSAutoLock<BSSpinLock> lock(kUpdatePrecutLock);
  if (static_cast<unsigned char>(aIsActive) !=
      static_cast<unsigned char>(ActivePrecutIDsA.Find(id) != 0)) {
    if (aIsActive)
      ActivePrecutIDsA.Insert(aPrecutID, PrecutTable::Hash(id));
    else
      ActivePrecutIDsA.Remove(id);
    PrecutActivationRecord &record = PrecutTogglesA.Append();
    record.PrecutID = id;
    record.Bounds = arOBB;
    record.SetActive = aIsActive;
    LastModificationTime = static_cast<float>(DAT_145b5b6d8) * 0.001f;
    bNeedsBuild = true;
  }
}
}   // namespace f4m_1424d7f60

// @f4 0x1424d8230
// DynamicNavmesh::ApplyActivePrecutsToNavmesh   bsdynamicnavmesh.cpp:978
namespace f4m_1424d8240 {
// The pathfinding side of a navmesh form; only the slot used here is named (name reasoned: it gives the form ID).
class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    virtual uint32_t QFormID() const;   // 0x08
};

// src: PC_PDB_2019 (NavMesh: the form part up to 0x28, then BSNavmesh; only that base is modelled)
class NavMesh
{
public:
    unsigned char pad_0000[0x28];
    BSNavmesh kNavmesh;   // 0x28
};

template<class T0> struct BSTSmartPointerIntrusiveRefCount;
template<class T0, template<class> class T1 = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    T0* operator->() const { return pPtr; }

    T0* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

// src: PC_PDB_2019 (DynamicNavmesh; the arrays not used here are kept as opaque blocks)
class DynamicNavmesh
{
public:
    unsigned char SingletonBase[0x8];                                 // 0x00
    unsigned char PrecutTogglesA[0x18];                               // 0x08
    BSTArray<uint32_t, BSTArrayHeapAllocator> NewNavmeshesToPrecutA;  // 0x20
    unsigned char ActivePrecutIDsA[0x30];                             // 0x38
    unsigned char OperationsA[0x18];                                  // 0x68
    BSSpinLock kUpdatePrecutLock;                                     // 0x80
    void ApplyActivePrecutsToNavmesh(const BSTSmartPointer<NavMesh>& arspNavmesh);
};

// The thread's memory context (declared the same way in Setting.h): allocations are filed under its current value.
extern __declspec(thread) uint32_t etMemContextS;

// Files the allocations of its scope under a memory context and restores the previous one at scope exit.
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};


// src: PC_PDB_2019 0x1424d8240
void DynamicNavmesh::ApplyActivePrecutsToNavmesh(const BSTSmartPointer<NavMesh>& arspNavmesh)
{
    MemoryContextScope kContext(0x4a);
    BSAutoLock<BSSpinLock> kLock(kUpdatePrecutLock);
    const uint32_t uiFormID = arspNavmesh->kNavmesh.QFormID();
    BSTArray<uint32_t, BSTArrayHeapAllocator>& rArray = NewNavmeshesToPrecutA;
    uint32_t uiIndex = 0xFFFFFFFF;
    const uint32_t uiSize = rArray.size;
    for (uint32_t i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (rArray[i] == uiFormID)
            uiIndex = i;
    }
    if (uiIndex == 0xFFFFFFFF)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kAllocator(&rArray);
        const uint32_t uiNew = rArray.AddUninitialized(kAllocator, rArray.capacity, sizeof(uint32_t));
        if (uiNew != 0xFFFFFFFF)
            new (&rArray[uiNew]) uint32_t(uiFormID);
    }
}
}   // namespace f4m_1424d8240

// @f4 0x1424d94e0
// DynamicNavmesh::BuildThread::BuildThread   bsdynamicnavmesh.cpp:2423
namespace f4m_1424d94f0 {
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* apAttributes, int abManualReset, int abInitialState, const char* apName);

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);
void BSTArrayBase_ctor(BSTArrayBase* apBase);

template <class T>
class BSTArray
{
public:
	BSTArray()
	{
		BSTArrayHeapAllocator_ctor(&allocator);
		BSTArrayBase_ctor(&base);
	}

	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;
};

class BSEventFlag
{
public:
	BSEventFlag() { hEvent = CreateEventA(0, 1, 0, 0); }

	void* hEvent;
};

template <class T>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : pObject(0) {}

	T* pObject;
};

class NavMeshInfo;

class BSThread
{
public:
	BSThread();
	virtual ~BSThread();
	virtual uint32_t ThreadProc();

	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	uint64_t unk20;
	uint64_t unk28;
	uint64_t unk30;
	uint64_t unk38;
	uint64_t unk40;
	uint64_t unk48;
};

class DynamicNavmesh
{
public:
	class BuildTask;

	class BuildThread : public BSThread
	{
	public:
		struct NavmeshReplacementRecord
		{
			uint64_t unk00;
		};

		struct InjectedNavmeshRecord
		{
			uint64_t unk00;
		};

		BuildThread();
		virtual uint32_t ThreadProc();

		BSTArray<NavmeshReplacementRecord> CurrentNavmeshReplacementsA;
		BSTArray<InjectedNavmeshRecord> InjectedNavmeshesA;
		BSTArray<NavMeshInfo*> PreviousInjectedNavmeshesA;
		BSEventFlag HasWork;
		BSEventFlag WorkComplete;
		BSTSmartPointer<BuildTask> spBuildTask;
		bool Exiting;
	};
};

// src: PC_PDB_2019 0x1424d94f0
DynamicNavmesh::BuildThread::BuildThread() : Exiting(false)
{
}
}   // namespace f4m_1424d94f0

// @f4 0x1424d9590
// DynamicNavmesh::BuildThread::Build   bsdynamicnavmesh.cpp:1358
namespace f4m_1424d95a0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1400030d0 (the game's global new over the memory manager, and its parameter)
inline void* operator new(unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PDB 1.10.155 (base, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameters): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) static_cast<BSIntrusiveRefCounted*>(apPtr)->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && static_cast<BSIntrusiveRefCounted*>(apPtr)->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the assignment operators, the dereference and the
// arrow): the count is the object's reference-counted base
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer();
    BSTSmartPointer(const BSTSmartPointer& arspOther);
    BSTSmartPointer(BSTSmartPointer&& arspOther);
    BSTSmartPointer(T* apPtr);
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apRhs)
    {
        T* apOldPtr = pPtr;
        if (apRhs != apOldPtr)
        {
            RefCountPolicy<T>::Acquire(apRhs);
            pPtr = apRhs;
            RefCountPolicy<T>::Release(apOldPtr);
        }
        return *this;
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs);
    const BSTSmartPointer& operator=(BSTSmartPointer&& aRhs);

    T& operator*() const { return *pPtr; }
    T* operator->() const { return pPtr; }
    T* GetPtr() const;

    T* pPtr;
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer();
    NiPointer(T* apObject);
    ~NiPointer();

    operator T*() const;
    T* operator->() const;

    T* m_pObject;
};

// src: PDB 1.10.155 (class template BSTArrayIterator: the pointer member, the pointer constructor, the
// destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayIterator() {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayIterator(T* apItem) : pCurrent(apItem) {}

    T* pCurrent;
};

// src: PDB 1.10.155 (class template BSTArrayConstIterator: the pointer member, the pointer constructor, the
// destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const;
    BSTArrayConstIterator& operator++();

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the constructor, the destructor, begin and
// end, operator[], AddUninitialized, Add and Clear with their parameters)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray();
    ~BSTArray();

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    BSTArrayConstIterator<T> begin() const;
    BSTArrayConstIterator<T> end() const;

    T& operator[](unsigned int aiIndex) { return static_cast<T*>(this->QBuffer())[aiIndex]; }
    const T& operator[](unsigned int aiIndex) const;

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff)
        {
            T* pItem = &(*this)[uiIndex];
            if (pItem)
                *pItem = arItem;
        }
        return uiIndex;
    }

    void Clear(bool abFreeMemory = true)
    {
        if (QBuffer())
        {
            DestructItems(0, size);
            if (abFreeMemory)
                Deallocate();
            size = 0;
        }
    }

private:
    void DestructItems(unsigned int auiStart, unsigned int auiCount)
    {
        T* pItem = static_cast<T*>(QBuffer()) + auiStart;
        for (unsigned int i = 0; i < auiCount; ++i)
            pItem[i].~T();
    }
};

// src: PDB 1.10.155 (class BSScrapArray: base BSTArray over the scrap allocator)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

class BSNavmeshInfo;
class BSNavmeshCoverEdge;
class BSNavmeshObstacleData;
class BSNavmeshObstacleUndoData;
struct BSNavmeshEdgeExtraInfo;
struct BSNavmeshClosedDoorInfo;
struct BSNavmeshTriangleDoorPortal;
struct BSNavmeshWaypoint;
class TESObjectCELL;
class NavMeshInfo;

// src: PDB 1.10.155 (base, the destructor, virtual slot 1, the size, 0x10)
class BSPathingCell : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingCell();
    virtual unsigned int GetType() const = 0;
};

// src: PDB 1.10.155 (the constructor, members at their offsets, the size, 0x30)
struct BSNavmeshGrid
{
    BSNavmeshGrid();

    unsigned int iGridSize;
    float fColumnSectionLen;
    float fRowSectionLen;
    NiPoint3 GridBoundsMin;
    NiPoint3 GridBoundsMax;
    BSTArray<unsigned short, BSTArrayHeapAllocator>* GridData;
};

// src: PDB 1.10.155 (member at its offset, the size, 0xc)
struct BSNavmeshVertex
{
    NiPoint3 Location;
};

// src: PDB 1.10.155 (static member, members at their offsets, GetFlag with its parameter, the size, 0x18)
struct BSNavmeshTriangle
{
    bool GetFlag(unsigned int aFlag) const { return (TriangleFlags >> aFlag) & 1; }

    unsigned short Vertices[3];
    unsigned short Triangles[3];
    float fHeight;
    unsigned int TriangleFlags;
    unsigned char ucTraversalFlags;
};

// BSNavmeshTriangle::fMinHeightS (PDB name; the shared symbol map does not bind it yet)
extern float BSNavmeshTriangle_fMinHeightS;

// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slot 1, GetTriangleCount, the members at
// their offsets and the size, 0x208; the maps are gaps named by their offset)
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    struct DisabledLink;

    BSNavmesh();

    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;

    unsigned int GetTriangleCount() const { return Triangles.size; }
    BSNavmeshVertex* GetVertex(unsigned short asVertexIndex);
    BSNavmeshTriangle* GetTriangle_Safe(unsigned short asTriangleIndex);

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
    BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> ExtraEdgeInfo;
    BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator> DoorPortals;
    BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator> ClosedDoors;
    BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator> CoverArray;
    unsigned char unknown0a0[0x30];
    BSNavmeshGrid MeshGrid;
    BSTArray<NiPointer<BSNavmeshObstacleUndoData>, BSTArrayHeapAllocator> Obstacles;
    unsigned char unknown118[0x8];
    BSTArray<unsigned short, BSTArrayHeapAllocator> ObstaclePOVs;
    unsigned char unknown138[0x90];
    BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator> DisabledLinksA;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spParentCell;
    BSNavmeshInfo* pNavmeshInfo;
    BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator> WaypointsA;
};

// src: PDB 1.10.155 (the destructor, virtual slot 1, the size, 0x8)
class TESChildCell
{
public:
    virtual ~TESChildCell();
    virtual TESObjectCELL* GetSaveParentCell() const = 0;
};

// src: PDB 1.10.155 (bases, the destructor, the constructor, the overrides declared, the size, 0x230)
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh
{
public:
    NavMesh();

    virtual ~NavMesh();
    virtual void Save();
    virtual bool SavesBefore(TESForm* apForm);
    virtual bool SavesBefore(FORM* apGroupFORM);
    virtual void ProcessBeforeSave();
    virtual TESObjectCELL* GetSaveParentCell() const;
    virtual unsigned int QNavmeshID() const;

    void MakeCopy(BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh) const;
};

// src: PC_PDB_2019 0x14255b100, 0x14255b140, 0x14255b1a0; src: PDB 1.10.155 (the destructor, the constructor,
// CutNavmesh with its parameters, members at their offsets, the size, 0x28)
class BSNavmeshObstacleCutter
{
public:
    BSNavmeshObstacleCutter();
    ~BSNavmeshObstacleCutter();

    bool CutNavmesh(BSNavmesh& arNavmesh, const NiPointer<BSNavmeshObstacleData>& arBox, const bool abRemoveOverlapped,
                    const bool abAddUndoData);

    NiPointer<BSNavmeshObstacleData> spObstacle;
    BSNavmeshObstacleUndoData* pUndoData;
    BSTArray<unsigned short, BSTArrayHeapAllocator> OverlappedTriangles;
};

// src: PDB 1.10.155 (the base, virtual slot 1, the size, 0x50; the members are one gap named by their offset)
class BSThread
{
public:
    BSThread(const BSThread&);
    BSThread();
    BSThread& operator=(const BSThread&);

    virtual ~BSThread();
    virtual unsigned int ThreadProc();

    unsigned char unknown008[0x48];
};

// src: PDB 1.10.155 (the constructor, the destructor, members at their offsets, the size, 0x8)
class BSEventFlag
{
public:
    BSEventFlag(bool abManual, bool abInitialState, const char* apName);
    ~BSEventFlag();

    void* hEvent;
};

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_NM_PATH = 0x4a
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

namespace DynamicNavmesh
{
    class BuildTask;

    // src: PDB 1.10.155 (base, the constructor, members at their offsets, the size, 0xb8; the nested records)
    class BuildThread : public BSThread
    {
    public:
        struct InjectedNavmeshRecord;
        struct NavmeshReplacementRecord;

        BuildThread();

        void Build();

    private:
        void InjectNewNavmeshes();
        void ConnectExternalPortals();
        void CutInjectedNavmeshes();

    public:
        BSTArray<NavmeshReplacementRecord, BSTArrayHeapAllocator> CurrentNavmeshReplacementsA;      // 50
        BSTArray<InjectedNavmeshRecord, BSTArrayHeapAllocator> InjectedNavmeshesA;                  // 68
        BSTArray<NavMeshInfo*, BSTArrayHeapAllocator> PreviousInjectedNavmeshesA;                   // 80
        BSEventFlag HasWork;                                                                        // 98
        BSEventFlag WorkComplete;                                                                   // a0
        BSTSmartPointer<BuildTask, BSTSmartPointerIntrusiveRefCount> spBuildTask;                 // a8
        bool Exiting;                                                                               // b0
    };

    // src: PDB 1.10.155 (members at their offsets, the size, 0x20)
    struct BuildThread::InjectedNavmeshRecord
    {
        unsigned int uiNavmeshID;
        BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spParentCell;
        NavMeshInfo* pInfo;
        BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> spNavmesh;
    };

    // src: PDB 1.10.155 (members at their offsets, the size, 0x30)
    struct BuildThread::NavmeshReplacementRecord
    {
        NavMeshInfo* pInfo;
        BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> spNewNavmesh;
        BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> spOriginalNavmesh;
        BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> spObstaclesA;
    };

    // src: PC_PDB_2019 0x1424d95a0
    void BuildThread::Build()
    {
        AutoMemContext memContext(MC_NM_PATH, false, __FILE__, __LINE__);

        for (InjectedNavmeshRecord& record : InjectedNavmeshesA)
        {
            if (record.pInfo)
                PreviousInjectedNavmeshesA.Add(record.pInfo);
        }

        InjectedNavmeshesA.Clear(true);

        for (NavmeshReplacementRecord& record : CurrentNavmeshReplacementsA)
        {
            if (record.spObstaclesA.size > 0)
            {
                record.spNewNavmesh = new NavMesh;

                record.spOriginalNavmesh->MakeCopy(record.spNewNavmesh);

                unsigned short usTriangleCount = static_cast<unsigned short>(record.spNewNavmesh->GetTriangleCount());
                // Q14: the game counts with a signed 16-bit index (movsx for the compare) and indexes the triangles with
                // it as an unsigned 16-bit triangle index (movzx)
                for (short sTriangleIndex = 0; sTriangleIndex < usTriangleCount; ++sTriangleIndex)
                    record.spNewNavmesh->Triangles[(unsigned short)sTriangleIndex].fHeight = BSNavmeshTriangle_fMinHeightS;
            }
        }

        BSNavmeshObstacleCutter cutter;
        for (NavmeshReplacementRecord& record : CurrentNavmeshReplacementsA)
        {
            if (record.spNewNavmesh.pPtr && record.spNewNavmesh->GetTriangleCount() > 0)
            {
                for (NiPointer<BSNavmeshObstacleData>& spObstacle : record.spObstaclesA)
                    cutter.CutNavmesh(*record.spNewNavmesh, spObstacle, true, false);
            }
        }

        InjectNewNavmeshes();
        ConnectExternalPortals();
        CutInjectedNavmeshes();
    }
}
}   // namespace f4m_1424d95a0

// @f4 0x1424e1d80
// BSTArray<DynamicNavmesh::OperationRecord,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_a1fc535be24e142f0557127160205835> >   bstarray.h:614
namespace f4m_1424e1d90 {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    // The iterator to an index (null in an empty array).
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex)
    {
        if (!arArray.size)
            pEntry = 0;
        else
            pEntry = static_cast<T*>(arArray.data) + auiIndex;
    }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    // Removes items, keeping the order of the rest.
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (this->data)
            {
                DestructItems(0, auiCount);
                size = 0;
            }
        }
        else
        {
            DestructItems(auiIndex, auiCount);
            MoveItems(this->data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    // Removes items by moving as many of the last ones into their place.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMoveCount = auiCount;
        const uint32_t uiAvailable = size - auiIndex - auiCount;
        if (uiAvailable < uiMoveCount)
            uiMoveCount = uiAvailable;
        DestructItems(auiIndex, auiCount);
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        RemoveFast(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes every item the functor marks, until it says stop.
    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (it != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*it, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    it = RemoveFast(it);
                else
                    it = RemoveAt(it);
            }
            else
            {
                ++it;
            }
        }
    }

private:
    void DestructItems(uint32_t auiIndex, uint32_t auiCount);
};

namespace DynamicNavmesh
{
// One queued navmesh operation (0xC0 bytes; only the operation type is read here).
struct OperationRecord
{
    ~OperationRecord();

    uint32_t uiOperationType;      // 0x00
    unsigned char pad_0004[0xBC];
};
}

// The predicate of the navmesh cleanup: marks the operations whose type is 0xFF000000 or above (meaning reasoned) and notes
// that something was removed.  src: PC_PDB_2019 (<lambda_a1fc535be24e142f0557127160205835>, a reference capture)
struct lambda_a1fc535be24e142f0557127160205835
{
    BSContainer::ForEachResult operator()(const DynamicNavmesh::OperationRecord& arRecord, bool& abShouldDelete) const
    {
        if (arRecord.uiOperationType >= 0xFF000000)
        {
            abShouldDelete = true;
            bAnyOperationsRemoved = true;
        }
        return BSContainer::kContinue;
    }

    bool& bAnyOperationsRemoved;
};

// src: PC_PDB_2019 0x1424e1d90
template void BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>::ConditionalRemove<lambda_a1fc535be24e142f0557127160205835>(
    const lambda_a1fc535be24e142f0557127160205835& aFunctor, bool abRemoveFast);
}   // namespace f4m_1424e1d90

// @f4 0x1424e2070
// BSTArray<DynamicNavmesh::OperationRecord,BSTArrayHeapAllocator>::ConstructItems<DynamicNavmesh::OperationRecord const &>   bstarray.inl:1352
namespace f4m_1424e2080 {
class BSNavmeshObstacleData;
template<class T> class NiPointer { T* ptr; };

class TESForm {
public:
    virtual ~TESForm();
    void* SourceFiles;
    unsigned iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class TESChildCell {
public:
    virtual void* GetChildCell() = 0;
};
struct BSIntrusiveRefCounted { long refCount; };
class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
};
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {};
struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class P> class BSTSmartPointer {
    T* ptr;
public:
    BSTSmartPointer(const BSTSmartPointer& rhs) : ptr(rhs.ptr) {
        if (rhs.ptr)
            _InterlockedIncrement(&rhs.ptr->refCount);
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray(const BSTArray&);
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
};
struct NiMatrix3 {
    __declspec(align(16)) float rows[3][4];
    NiMatrix3(const NiMatrix3& rhs) {
        _mm_store_ps(rows[0], _mm_load_ps(rhs.rows[0]));
        _mm_store_ps(rows[1], _mm_load_ps(rhs.rows[1]));
        _mm_store_ps(rows[2], _mm_load_ps(rhs.rows[2]));
    }
};
struct NiTransform {
    NiMatrix3 rotate;
    union {
        struct { float x, y, z, scale; };
        float translationAndScale[4];
    };
    NiTransform(const NiTransform& rhs) : rotate(rhs.rotate), scale(1.0f) {
        _mm_store_ps(translationAndScale, _mm_load_ps(rhs.translationAndScale));
    }
};
namespace BSNavmeshMath {
struct OrientedBoundingBox { NiTransform Transform; NiPoint3 MinLocalPos, MaxLocalPos; };
struct AxisAlignedBoundingBox { NiPoint3 min, max; };
}
class DynamicNavmesh {
public:
    struct OperationRecord {
        unsigned uiParentID;
        unsigned char Layer;
        BSNavmeshMath::OrientedBoundingBox Bounds;
        BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> spNavmeshToInject;
        BSNavmeshMath::AxisAlignedBoundingBox NavmeshBounds;
        BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> spObstaclesA, spUndercutObstaclesA;
    };
};

typedef DynamicNavmesh::OperationRecord Record;
typedef BSTArray<Record, BSTArrayHeapAllocator> OperationArray;

template<> template<>
// src: PC_PDB_2019 0x1424e2080
void OperationArray::ConstructItems<const Record&>(unsigned aiStartIndex, unsigned aiCount, const Record& aP0) {
    Record* next = static_cast<Record*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Record(aP0);
}
}   // namespace f4m_1424e2080

// @f4 0x1424e4950
// BSTArray<DynamicNavmesh::OperationRecord,BSTArrayHeapAllocator>::Add   bstarray.inl:616
namespace f4m_1424e4960 {
// src: PDB 1.10.155

extern "C" void BSTArrayHeapAllocator_ctor(void* p);
extern "C" void BSTArrayBase_ctor(void* p);
extern "C" void* DAT_142c4a948[];
extern "C" void* DAT_142c496c8[];

struct RawBSTArray_1424e4960 {
    uint8_t alloc[0x10];
    uint8_t base[0x08];
    __forceinline RawBSTArray_1424e4960() {
        BSTArrayHeapAllocator_ctor(alloc);
        BSTArrayBase_ctor(base);
    }
};

struct DynamicNavmesh {
    struct OperationRecord {
        uint8_t unk00[0x4c];
        float f4c;
        uint8_t unk50[0x20];
        uint64_t f70;
        uint8_t unk78[0x18];
        RawBSTArray_1424e4960 arr1;
        RawBSTArray_1424e4960 arr2;
        __forceinline OperationRecord() : f4c(1.0f), f70(0), arr1(), arr2() {}
    };
};

struct LocalFunctor_1424e4960 {
    void* vftable;
    BSTArrayHeapAllocator* allocator;
    __forceinline LocalFunctor_1424e4960(BSTArrayHeapAllocator* a) : vftable(DAT_142c4a948), allocator(a) {}
    __forceinline ~LocalFunctor_1424e4960() { vftable = DAT_142c496c8; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add_1424e4960();
};

template <>
uint32_t BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>::Add_1424e4960() {
    uint32_t idx;
    {
        LocalFunctor_1424e4960 func(this);
        idx = AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&func), capacity, sizeof(DynamicNavmesh::OperationRecord));
    }
    if (idx != 0xffffffffu) {
        ::new (static_cast<DynamicNavmesh::OperationRecord*>(data) + idx) DynamicNavmesh::OperationRecord();
    }
    return idx;
}
}   // namespace f4m_1424e4960

// @f4 0x1424e5590
// BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1424e55a0 {
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

template<class T, class A>
class BSTArray : public A, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
public:
    ~BSTArray() {
        T* entries = static_cast<T*>(this->data);
        if (entries) {
            const unsigned count = size;
            for (unsigned i = 0; i < count; ++i)
                entries[i].~T();
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
    void DecRefCount() {
        const unsigned newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
    }
};

class BSNavmeshObstacleData : public NiRefObject {};
template<class T>
class NiPointer {
    T* ptr;
public:
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }
};

class TESFileContainer;
class TESForm {
public:
    virtual ~TESForm();
    TESFileContainer* SourceFiles;
    unsigned iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class TESChildCell { public: virtual ~TESChildCell(); };
class BSNavmesh {
public:
    virtual ~BSNavmesh();
    long refCount;
};
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {};
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class P>
class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* object = pPtr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
};

class NavMeshInfo;
class DynamicNavmesh {
public:
    class BuildThread {
    public:
        struct NavmeshReplacementRecord {
            NavMeshInfo* pInfo;
            BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> spNewNavmesh, spOriginalNavmesh;
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> spObstaclesA;
        };
    };
};

typedef DynamicNavmesh::BuildThread::NavmeshReplacementRecord Replacement;
template <>
// src: PC_PDB_2019 0x1424e55a0
void BSTArray<Replacement, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    Replacement* next = static_cast<Replacement*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~Replacement();
}
}   // namespace f4m_1424e55a0

// @f4 0x1424e5680
// BSTArray<DynamicNavmesh::OperationRecord,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1424e5690 {
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
class BSNavmeshObstacleData : public NiRefObject {};
template<class T> class NiPointer {
    T* ptr;
public:
    ~NiPointer() {
        T* old = ptr;
        if (old) {
            unsigned newRefCount = _InterlockedDecrement(&old->refCount);
            if (newRefCount == 0)
                old->DeleteThis();
        }
    }
};

class TESForm {
public:
    virtual ~TESForm();
    void* SourceFiles;
    unsigned iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class TESChildCell {
public:
    virtual void* GetChildCell() = 0;
};
struct BSIntrusiveRefCounted { long refCount; };
class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
};
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {};
struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class P> class BSTSmartPointer {
    T* ptr;
public:
    ~BSTSmartPointer() {
        T* old = ptr;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
public:
    ~BSTArray() {
        T* item = static_cast<T*>(this->data);
        if (item) {
            unsigned count = size;
            for (unsigned i = 0; i < count; ++i, ++item)
                item->~T();
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct __declspec(align(16)) NiMatrix3 { float rows[3][4]; };
struct NiTransform { NiMatrix3 rotate; NiPoint3 translate; float scale; };
namespace BSNavmeshMath {
struct OrientedBoundingBox { NiTransform Transform; NiPoint3 MinLocalPos, MaxLocalPos; };
struct AxisAlignedBoundingBox { NiPoint3 min, max; };
}
class DynamicNavmesh {
public:
    struct OperationRecord {
        unsigned uiParentID;
        unsigned char Layer;
        BSNavmeshMath::OrientedBoundingBox Bounds;
        BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> spNavmeshToInject;
        BSNavmeshMath::AxisAlignedBoundingBox NavmeshBounds;
        BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> spObstaclesA, spUndercutObstaclesA;
    };
};

template<>
// src: PC_PDB_2019 0x1424e5690
void BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    DynamicNavmesh::OperationRecord* item = static_cast<DynamicNavmesh::OperationRecord*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++item)
        item->~OperationRecord();
}
}   // namespace f4m_1424e5690
