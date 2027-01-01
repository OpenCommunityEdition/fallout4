#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include <stddef.h>
#include <new>
#include <atomic>
#include "BSSimpleList.h"
#include <emmintrin.h>
#include "BSTArray.h"

// @f4 0x140391490
// CellLoaderTask::CellLoaderTask   exteriorcellloader.cpp:97
namespace f4m_1403914a0 {
// addr: 0x1403914a0
// src: reasoned name (CellLoaderTask constructor, symbol map)

extern unsigned char DAT_142c846f8[];
extern void IOTask_ctor(void* self, int aePriority, bool bCreate);
extern int BGSCombinedCellGeometryDB_RequestPreload(unsigned int aiFormID, int a2, int a3, void* apWorld, void* arTask, int aePriority);

struct TESObjectCELL_1403914a0 {
    char pad_00[0x14];
    unsigned int iFormID;
};

struct IOTask_1403914a0 {
    IOTask_1403914a0(int aePriority, bool bCreate)
    {
        IOTask_ctor(this, aePriority, bCreate);
        vftable = DAT_142c846f8;
    }
    void* vftable;
    char pad_08[0x38];
};

struct CELL_LOAD_DATA_1403914a0 {
    void* pWorld;
    TESObjectCELL_1403914a0* pCell;
    int iX;
    int iY;
    int uiState;
    bool bFull3D;
    bool bInterior;
    bool bPreload;
    char pad_1F;
    CELL_LOAD_DATA_1403914a0(void* w, TESObjectCELL_1403914a0* c, bool f)
        : pWorld(w), pCell(c), iX(0), iY(0), uiState(0), bFull3D(f), bInterior(true), bPreload(false)
    {
    }
};

struct CellLoaderTask_1403914a0 : public IOTask_1403914a0 {
    CELL_LOAD_DATA_1403914a0 CellData;
    void* pLoader;
    void* spAuxLoadTask;
    CellLoaderTask_1403914a0(void* apLoader, TESObjectCELL_1403914a0* apInterior, bool abFull3D, int aePriority);
};

CellLoaderTask_1403914a0::CellLoaderTask_1403914a0(void* apLoader, TESObjectCELL_1403914a0* apInterior, bool abFull3D, int aePriority)
    : IOTask_1403914a0(aePriority, true), CellData(0, apInterior, abFull3D), pLoader(apLoader), spAuxLoadTask(0)
{
    BGSCombinedCellGeometryDB_RequestPreload(apInterior->iFormID, 0, 0, 0, &spAuxLoadTask, aePriority);
}
}   // namespace f4m_1403914a0

// @f4 0x140391680
// CellLoaderTask::Finish   exteriorcellloader.cpp:182
namespace f4m_140391690 {
extern "C" {
    extern void* pIOManager;
    extern void IOManager_AddPostProcessTask(void* rcx, void* rdx);
}

struct FUN_140391690_Object
{
    uint8_t unk00[0x58];
    long state;
};

extern "C" void CellLoaderTask_Finish(FUN_140391690_Object* self)
{
    long expected = 2;
    long desired = 3;
    if (_InterlockedCompareExchange(&self->state, desired, expected) == expected)
    {
        void* arg_rcx = pIOManager;
        void* arg_rdx = self;
        IOManager_AddPostProcessTask(arg_rcx, arg_rdx);
    }
}
}   // namespace f4m_140391690

// @f4 0x1403916b0
// CellLoaderTask::PostProcess   exteriorcellloader.cpp:191
namespace f4m_1403916c0 {
// Global filter table used by the ownership check.  src: reasoned name
extern "C" void* DAT_1458cee90;

// Global queue used by the reschedule path.  src: reasoned name
extern "C" void* pIOManager;

// Tells whether the object passes the filter.  src: reasoned name
bool ModelLoader_IsFileQueuedForCell(void* filter, void* object, uint8_t mode);

// Reschedules through the queue.  src: reasoned name
void IOManager_AddPostProcessTask(void* queue, void* task);

// Starts the next stage of the transfer.  src: reasoned name
void ExteriorCellLoader_RemoveCell(void* context, uint16_t first, uint16_t second);
void ExteriorCellLoader_RemoveCell_2(void* context, uint32_t value);
void ExteriorCellLoader_AttachLoadedCell(void* context, void* object, uint8_t mode);

// Packed progress word: 56 low bits plus the stage byte at the top.  src: reasoned name
struct Progress {
    uint64_t low : 56;
    uint64_t stage : 8;
};

// Transfer state machine.  src: reasoned name
struct Transfer {
    char pad000[8];
    uint64_t packed08;      // +8
    char pad010[0x38];
    void* object48;         // +0x48
    uint16_t first50;       // +0x50
    char pad052[2];
    uint16_t second54;      // +0x54
    volatile long state58;  // +0x58
    uint8_t pad05c;
    uint8_t flag5d;         // +0x5d
    uint8_t mode5e;         // +0x5e
    char pad05f;
    void* context60;        // +0x60
};

// Advances or restarts the transfer.  src: reasoned name
void CellLoaderTask_PostProcess(Transfer* self)
{
    void* object = self->object48;
    if (object) {
        uint32_t bits = *(uint32_t*)((char*)object + 0x10);
        bool flagged = ((bits >> 4) & 1) != 0;
        if (flagged) {
            if (ModelLoader_IsFileQueuedForCell(DAT_1458cee90, object, 1)) {
                uint8_t stage = *(uint8_t*)((char*)self + 0xf);
                if (stage < 5) {
                    ++stage;
                    self->packed08 = ((uint64_t)stage << 56) +
                                     (self->packed08 & 0x00ffffffffffffffULL);
                }
                IOManager_AddPostProcessTask(pIOManager, self);
                return;
            }
        }
    }

    if (_InterlockedCompareExchange(&self->state58, 4, 3) != 3)
        return;

    void* target = self->object48;
    if (self->flag5d != 0)
        ExteriorCellLoader_RemoveCell_2(self->context60, *(uint32_t*)((char*)target + 0x14));
    else
        ExteriorCellLoader_RemoveCell(self->context60, self->first50, self->second54);

    if (target)
        ExteriorCellLoader_AttachLoadedCell(self->context60, target, self->mode5e);

    self->state58 = 5;
}
}   // namespace f4m_1403916c0

// @f4 0x140391790
// CellLoaderTask::Cancel   exteriorcellloader.cpp:231
namespace f4m_1403917a0 {
struct Object;
struct Type1_48;

struct Object
{
	char pad00[0x48];
	Type1_48* p48;
	unsigned short u50;
	char pad52[0x2];
	unsigned short u54;
	char pad56[0x7];
	unsigned char u5d;
	char pad5e[0x2];
	unsigned __int64 u60;
};

struct Type1_48
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
	char pad18[0x30];
	unsigned __int64 u48;
};

extern unsigned __int64 tes_f;
extern unsigned __int64 DAT_1458cf080;
void ExteriorCellLoader_RemoveCell_2(unsigned __int64, unsigned int);
void ExtraDataList_RemoveExtra(unsigned __int64, unsigned char);
void ExteriorCellLoader_RemoveCell(unsigned __int64, unsigned int, unsigned int);
unsigned char TES_IsCellLoaded(unsigned __int64, Type1_48*, unsigned int);
void TESDataHandler_UnloadCell(unsigned __int64, Type1_48*);

void CellLoaderTask_Cancel(Object* apThis)
{
	Type1_48* v0 = apThis->p48;
	if (apThis->u5d)
	{
	if (!v0)
	{
	return;
	}
	ExteriorCellLoader_RemoveCell_2(apThis->u60, v0->u14);
	if (((unsigned char)(v0->u10 >> 4) & 1))
	{
	ExtraDataList_RemoveExtra(v0->u48, 0x7f);
	}
	}
	else
	{
	ExteriorCellLoader_RemoveCell(apThis->u60, apThis->u50, apThis->u54);
	}
	if (v0)
	{
	unsigned char r3 = TES_IsCellLoaded(tes_f, v0, 0);
	if ((unsigned char)r3)
	{
	TESDataHandler_UnloadCell(DAT_1458cf080, v0);
	return;
	}
	}
}
}   // namespace f4m_1403917a0

// @f4 0x1403918d0
// CellLoaderTask::GenerateKey   exteriorcellloader.cpp:107
namespace f4m_1403918e0 {
extern "C" long volatile IOTask_iStaticCounter;
extern "C" long volatile IOTask_iStaticOffset;

enum BS_TASK_STATE : int;

class IOTask {
public:
    virtual void GenerateKey();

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
    void GenerateKey() override;
};

// src: PC_PDB_2019 0x1403918e0
void CellLoaderTask::GenerateKey()
{
    const unsigned int sequence = _InterlockedIncrement(&IOTask_iStaticCounter);
    const unsigned char priority = keyFields.priority;
    const unsigned int serial = _InterlockedIncrement(&IOTask_iStaticOffset);
    iKey = (int64_t(serial) << 16) + (uint64_t(priority) << 56) + static_cast<unsigned short>(sequence);
}
}   // namespace f4m_1403918e0

// @f4 0x1403919a0
// ExteriorCellLoader::ExteriorCellLoader   exteriorcellloader.cpp:304
namespace f4m_1403919b0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_1436e92f4;
void MemoryManager_UpdateInitState(void *manager, int *state) throw();
struct LockWord { volatile uint64_t word; };
LockWord *BSReadWriteLock_ctor(void *self) throw();

class MemoryManager {
public:
  void *Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct Entry {
  char data[0x10];
  Entry *next;
};

struct Table {
  char lock[0x14];
  uint32_t capacity;
  uint32_t freeCount;
  uint32_t mask;
  void *sentinel;
  char pad[0x8];
  Entry *entries;
  Table *ExteriorCellLoader_ctor();
};

Table *Table::ExteriorCellLoader_ctor() {
  LockWord *r = BSReadWriteLock_ctor(this);
  uint32_t n = 1;
  (void)r->word;
  uint32_t c = 31;
  do {
    if (c-- == 0)
      break;
    n += n;
  } while (n < 32);
  capacity = n;
  freeCount = n;
  sentinel = &DAT_1436e92f4;
  mask = n;
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
  entries = (Entry *)((MemoryManager *)&DAT_1438cc980)->Allocate((size_t)n * 24, 0, false);
  if (entries && capacity) {
    Entry *e = entries;
    uint32_t c = capacity;
    do {
      e->next = 0;
      ++e;
      --c;
    } while (c);
  }
  return this;
}
}   // namespace f4m_1403919b0

// @f4 0x140391a80
// ExteriorCellLoader::Initialize   exteriorcellloader.cpp:316
namespace f4m_140391a90 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* pExteriorCellLoader;

void* ExteriorCellLoader_ctor(void*);
void* MemoryManager_Allocate(void*, uint32_t, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void ExteriorCellLoader_Initialize()
{
    if (pExteriorCellLoader == 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        void* result = MemoryManager_Allocate(DAT_1438cc980, 56, 0, 0);
        if (result != 0) {
            pExteriorCellLoader = ExteriorCellLoader_ctor(result);
            return;
        }
        pExteriorCellLoader = 0;
    }
}
}   // namespace f4m_140391a90

// @f4 0x140391af0
// ExteriorCellLoader::Release   exteriorcellloader.cpp:323
namespace f4m_140391b00 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// Singleton manager with a container at 0x10.
struct ManagerSingleton
{
    uint8_t headerData[0x10];
    uint8_t container[0x30];  // 0x10
};

extern ManagerSingleton* pExteriorCellLoader;

void ExteriorCellLoader_ClearData(ManagerSingleton* manager);
void BSTScatterTableBase_dtor(void* container);

// Destroys the singleton instance, if any, and clears the pointer.
void ExteriorCellLoader_Release()
{
    ManagerSingleton* manager = pExteriorCellLoader;
    if (manager)
    {
        ExteriorCellLoader_ClearData(manager);
        BSTScatterTableBase_dtor(manager->container);
        GameHeapFree(manager);
        pExteriorCellLoader = 0;
    }
}
}   // namespace f4m_140391b00

// @f4 0x140391b60
// ExteriorCellLoader::CellIsQueued   exteriorcellloader.cpp:371
namespace f4m_140391b70 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
extern "C" void BSReadWriteLock_LockForRead(void* lock);
extern "C" void BSReadWriteLock_UnlockRead(void* lock);

struct QueuedCellEntry {
    uint32_t key;
    uint8_t pad04[0xc];
    QueuedCellEntry* next;
};

struct QueuedCellMap {
    uint8_t pad0[0xc];
    uint32_t capacity;
    uint8_t pad10[0x8];
    QueuedCellEntry* sentinel;
    uint8_t pad20[0x8];
    QueuedCellEntry* entries;

    QueuedCellEntry* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        QueuedCellEntry* result = 0;
        if (entries) {
            QueuedCellEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }
};

struct ExteriorCellLoader {
    uint8_t MapLock[8];
    QueuedCellMap QueuedCellMap;
    uint8_t pad38[0x18];

    bool CellIsQueued(short aiCellX, short aiCellY) const;
};

// src: PC_PDB_2019 0x140391b70
bool ExteriorCellLoader::CellIsQueued(short aiCellX, short aiCellY) const
{
    ExteriorCellLoader* loader = (ExteriorCellLoader*)this;
    uint32_t key = ((uint32_t)(int32_t)aiCellX << 0x10) | (uint32_t)(uint16_t)aiCellY;
    BSReadWriteLock_LockForRead(loader);
    QueuedCellEntry* entry = loader->QueuedCellMap.find(key);
    bool result = entry != 0;
    if (loader)
        BSReadWriteLock_UnlockRead(loader);
    return result;
}
}   // namespace f4m_140391b70

// @f4 0x140392ec0
// ExteriorCellLoader::TryCancelInterior   exteriorcellloader.cpp:601
namespace f4m_140392ed0 {
// addr: 0x140392ed0
// src: reasoned

struct Task140392ed0
{
    void** vtbl;
    char pad08[0x28];
    volatile long refCount;
    char pad34[0x24];
    long state;
};

struct Functor140392ed0
{
    Task140392ed0** out;
};

struct Map140392ed0 { char pad[0x20]; void* table; };
struct Loader140392ed0
{
    char lock[0x10];
    char map[0x20];
    void* table;
};

void BSReadWriteLock_LockForWrite(void* lock);
void BSReadWriteLock_UnlockWrite(void* lock);
void BSCRC32_GenerateCRC(unsigned int& out, unsigned int key, unsigned int extra);
void BSTScatterTableKernel_ConditionalRemoveAt(void* map, void* table, unsigned int hash, const unsigned int& key, Functor140392ed0& f);

void ExteriorCellLoader_TryCancelInterior(Loader140392ed0* self, unsigned int key)
{
    unsigned int k = key;
    Map140392ed0* m = (Map140392ed0*)self->map;
    BSReadWriteLock_LockForWrite(self);
    unsigned int crc;
    Task140392ed0* task = 0;
    BSCRC32_GenerateCRC(crc, k, 0);
    Functor140392ed0 f = { &task };
    BSTScatterTableKernel_ConditionalRemoveAt(m, m->table, crc, key, f);
    if (task)
    {
        _InterlockedCompareExchange(&task->state, 6, 0);
        Task140392ed0* t = task;
        if (t && _InterlockedDecrement(&t->refCount) == 0)
            ((void (*)(Task140392ed0*, int))t->vtbl[0])(t, 1);
    }
    if (self) BSReadWriteLock_UnlockWrite(self);
}
}   // namespace f4m_140392ed0

// @f4 0x140392fc0
// ExteriorCellLoader::LoadCellData   exteriorcellloader.cpp:629
namespace f4m_140392fd0 {
// src: PC_PDB_2019 0x140392fd0

class NiNode;
class TESObjectLAND;
class TESWorldSpace;
class TESObjectCELL;
class TESDataHandler;
class BGSAutoWater;

class NiPoint2
{
public:
    float x;
    float y;
};

struct CELL_LOAD_DATA
{
    TESWorldSpace* pWorld;      // 0x00
    TESObjectCELL* pCell;       // 0x08
    int iX;                     // 0x10
    int iY;                     // 0x14
    unsigned int uiState;       // 0x18
    bool bFull3D;               // 0x1c
    bool bInterior;             // 0x1d
    bool bPreload;              // 0x1e
};

struct LandBorderSettings
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6c;
    unsigned int unk70;
    unsigned int unk74;
    unsigned int unk78;
    unsigned int unk7c;
    unsigned int unk80;
    unsigned int unk84;
    unsigned int unk88;
    unsigned int unk8c;
    unsigned int unk90;
    unsigned int unk94;
    unsigned int unk98;
    unsigned int unk9c;
    unsigned int unkA0;
    unsigned int unkA4;
    unsigned int unkA8;
    unsigned int unkAC;
    unsigned int unkB0;
    unsigned int unkB4;
    unsigned int unkB8;
    unsigned int unkBC;
    unsigned char unkC0;
    bool bLandBorder;           // 0xc1
};

struct CellFlags40
{
    unsigned short bInterior : 1;
    unsigned short bWater : 1;
    unsigned short rest : 14;
};

class TESObjectCELL
{
public:
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    CellFlags40 flags;          // 0x40
    unsigned char unk42;
    unsigned char unk43;
    unsigned char unk44;
    unsigned char uc45;         // 0x45

    bool LoadAllTempData();
    NiNode* Load3D();
    TESObjectLAND* GetLand();
    float GetExteriorWaterHeight();
};

class TESObjectLAND
{
public:
    bool LoadVertices(bool abFirst, bool abSecond);
    void DrawLandBorder(bool abBorder, unsigned int auiColor);
    NiPoint2 GetMinMaxLandHeight();
};

class TESWorldSpace
{
public:
    TESObjectCELL* LoadCell(int aiX, int aiY);
};

class TESDataHandler
{
public:
    TESObjectCELL* NewCell(const char* apName, int aiX, int aiY, TESWorldSpace* apWorld);
};

class BGSAutoWater
{
public:
    void GeneratePlaceableWaterForCell(TESObjectCELL* apCell);
};

extern TESDataHandler* DAT_1458cf080;
extern BGSAutoWater* DAT_1458d0ab8;
extern bool DAT_14374a5c0;
extern LandBorderSettings* tes_f;

class ExteriorCellLoader
{
public:
    static void LoadCellData(CELL_LOAD_DATA& arCellData);
};

// src: PC_PDB_2019 0x140392fd0
void ExteriorCellLoader::LoadCellData(CELL_LOAD_DATA& arCellData)
{
    if (arCellData.bInterior)
    {
        arCellData.pCell->LoadAllTempData();
    }
    else if (!arCellData.pCell)
    {
        arCellData.pCell = arCellData.pWorld->LoadCell(arCellData.iX, arCellData.iY);
    }

    if (!arCellData.pCell)
    {
        arCellData.pCell = DAT_1458cf080->NewCell(0, arCellData.iX, arCellData.iY, arCellData.pWorld);
    }

    if (!arCellData.pCell)
        return;

    arCellData.pCell->Load3D();

    if (arCellData.bInterior)
        return;

    TESObjectLAND* pLand = arCellData.pCell->GetLand();
    if (pLand)
    {
        pLand->LoadVertices(true, true);
        pLand->DrawLandBorder(tes_f->bLandBorder, 0);
    }

    if (arCellData.pCell->uc45)
        return;

    NiPoint2 extents = arCellData.pCell->GetLand()->GetMinMaxLandHeight();
    float fWaterHeight = arCellData.pCell->GetExteriorWaterHeight();
    TESObjectCELL* pCell = arCellData.pCell;
    bool bWater = fWaterHeight > extents.x;
    if (bWater)
        pCell->flags.bWater = 1;
    if (!bWater)
        pCell->flags.bWater = 0;

    bool bHasWater = arCellData.pCell->flags.bWater;
    if (DAT_14374a5c0 && bHasWater && !arCellData.pCell->uc45)
    {
        DAT_1458d0ab8->GeneratePlaceableWaterForCell(arCellData.pCell);
    }

    arCellData.pCell->uc45 = 1;
}
}   // namespace f4m_140392fd0

// @f4 0x140393100
// ExteriorCellLoader::AttachLoadedCell   exteriorcellloader.cpp:689
namespace f4m_140393110 {
class NiNode;
class ExteriorCellLoader;

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t unk00;
    uint32_t unk04;
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class TESObjectCELL {
public:
    NiNode* Get3D() const;

    uint64_t unk00;
    uint64_t unk08;
    uint32_t flags;
};

struct GridCell {
    TESObjectCELL* pCell;
};

class TES {
protected:
    friend class ExteriorCellLoader;

    void AddToPreloadedExtCellBuffer(TESObjectCELL& cell);
    void AddToBuffer(TESObjectCELL* cell);

public:
    GridCell* GetGridCellForCell(TESObjectCELL* cell);
};

struct CellAttachMap {
    uint64_t unk00;
    uint64_t kernel;
};

struct CellAttachLoader {
    BSReadWriteLock MapLock;
    CellAttachMap QueuedCells;
};

struct CellAttachState {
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

    CellAttachLoader Loader;
};

struct CellAttachFunctor {
    TESObjectCELL*& pCell;
};

class ExteriorCellLoader {
public:
    void AttachLoadedCell(TESObjectCELL* apCell, bool abPreload);
};

extern TES* tes_f;
extern CellAttachState* pLoadedReferenceCollection;
extern "C" void BSTScatterTableBase_ForEachImpl(void* pTable, CellAttachFunctor** ppFunctor);

// src: PC_PDB_2019 0x140393110
void ExteriorCellLoader::AttachLoadedCell(TESObjectCELL* apCell, bool abPreload)
{
    if (!apCell)
        return;

    if (!apCell->Get3D())
        return;

    if (abPreload)
        tes_f->AddToPreloadedExtCellBuffer(*apCell);
    else
        tes_f->AddToBuffer(apCell);

    GridCell* pGridCell = tes_f->GetGridCellForCell(apCell);
    if (pGridCell && !pGridCell->pCell)
        pGridCell->pCell = apCell;

    const bool bAttach = ((apCell->flags >> 4) & 1) != 0;
    if (bAttach) {
        CellAttachState* pState = pLoadedReferenceCollection;
        CellAttachLoader* pLoader = &pState->Loader;
        CellAttachFunctor functor = { apCell };
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(pLoader->MapLock);
        CellAttachFunctor* pFunctor = &functor;
        BSTScatterTableBase_ForEachImpl(&pLoader->QueuedCells.kernel, &pFunctor);
    }
}
}   // namespace f4m_140393110

// @f4 0x1403931d0
// ExteriorCellLoader::QQueuedCells   exteriorcellloader.cpp:730
namespace f4m_1403931e0 {
struct BSReadWriteLock {
    uint32_t writerThread;
    uint32_t lock;
};

extern "C" void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern "C" void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct BSAutoReadLock {
    BSReadWriteLock* lock;
    BSAutoReadLock(BSReadWriteLock* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoReadLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
    BSAutoReadLock& operator=(const BSAutoReadLock& rhs) {
        if (lock != rhs.lock) {
            BSReadWriteLock* old = lock;
            lock = rhs.lock;
            if (old) {
                BSReadWriteLock_UnlockRead(old);
            }
        }
        return *this;
    }
};

struct ExteriorCellLoader {
    BSReadWriteLock MapLock;
    uint8_t QueuedCellMap[0x30];
};

// src: PC_PDB_2019 0x1403931e0
const void* fn_1403931e0(ExteriorCellLoader* self, BSAutoReadLock& arLockAcqire) {
    BSAutoReadLock tmp(&self->MapLock);
    BSReadWriteLock* old = arLockAcqire.lock;
    if (tmp.lock != old) {
        tmp.lock = old;
        arLockAcqire.lock = &self->MapLock;
    }
    return &self->QueuedCellMap;
}
}   // namespace f4m_1403931e0

// @f4 0x1403934a0
// <lambda_eac3d95a62db768e6b365201cf32e19c>::operator()   exteriorcellloader.cpp:714
namespace f4m_1403934b0 {
extern "C" int BGSOpenCloseForm_GetOpenState(void* self);
extern "C" void* TESObjectREFR_GetTeleport(void* self);
extern "C" void TESObjectDOOR_AttachTransitionCell(void* self);

extern "C" int lambda_eac3d95a_op_call(void** self, void* arg)
{
    if (BGSOpenCloseForm_GetOpenState(arg) == 1) {
        void* p = TESObjectREFR_GetTeleport(arg);
        if (p != nullptr) {
            void* v = *static_cast<void**>(*self);
            if (*static_cast<void**>(p) == v) {
                TESObjectDOOR_AttachTransitionCell(arg);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1403934b0

// @f4 0x140393900
// <lambda_67051cf450bbd97d8509da78b2530e03>::operator()   bgsloadedreferencecollection.h:59
namespace f4m_140393910 {
// src: reasoned name unknown; kept as the placeholder.

class TESForm {
public:
    virtual ~TESForm();
    uint8_t unk08[0x20 - 0x08];
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

class DoorTeleportData {
public:
    TESForm* pLinkedDoor;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    DoorTeleportData* GetTeleport() const;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

template <int A, int B>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class HandleManager;

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

class BGSOpenCloseForm {
public:
    enum OPEN_STATE { };
    static OPEN_STATE GetOpenState(const TESObjectREFR* apRef);
};

class TESObjectDOOR {
public:
    static void AttachTransitionCell(TESObjectREFR& arRef);
};

struct Context140393910 {
    TESForm** ppDoor;
};

// Attaches the transition cell to each open door that links to the given door. Always continues.
struct LinkedDoors140393910 {
    Context140393910* pContext;

    uint32_t lambda_67051cf4_op_call(void* apUnused, BSPointerHandle<TESObjectREFR>& arHandle);
};

uint32_t LinkedDoors140393910::lambda_67051cf4_op_call(void*, BSPointerHandle<TESObjectREFR>& arHandle)
{
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arHandle, spRef);
    TESObjectREFR* pRef = spRef;
    if (pRef) {
        Context140393910* pCtx = pContext;
        if (BGSOpenCloseForm::GetOpenState(pRef) == 1) {
            DoorTeleportData* pTeleport = pRef->GetTeleport();
            if (pTeleport && pTeleport->pLinkedDoor == *pCtx->ppDoor)
                TESObjectDOOR::AttachTransitionCell(*pRef);
        }
        pRef->DecRefCount();
    }
    return 1;
}
}   // namespace f4m_140393910

// @f4 0x140393f90
// LoadedReferenceMap::ForEachRef<<lambda_eac3d95a62db768e6b365201cf32e19c> >   bgsloadedreferencecollection.h:59
namespace f4m_140393fa0 {
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
void BSTScatterTableBase_ForEachImpl(void* entry, void** value);

struct LockRef {
    void* owner;
};

struct EntrySlot {
    char unk00[0x08];
};

struct Registration {
    LockRef lock;              // 0x00
    char unk08[0x08];
    EntrySlot entry;           // 0x10

    void LoadedReferenceMap_ForEachRef(void* value);
};

void Registration::LoadedReferenceMap_ForEachRef(void* value)
{
    BSReadWriteLock_LockForRead(this);
    void* copy = value;
    BSTScatterTableBase_ForEachImpl(&this->entry, &copy);
    if (this != 0) {
        BSReadWriteLock_UnlockRead(this);
    }
}
}   // namespace f4m_140393fa0

// @f4 0x140394f90
// ExteriorCellLoader::`scalar deleting destructor'
namespace f4m_140394fa0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member10
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10 k10;
};
void ExteriorCellLoader_ClearData(Object* apThis);
void BSTScatterTableBase_dtor(void* apThis);

Object* ExteriorCellLoader_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	ExteriorCellLoader_ClearData(apThis);
	BSTScatterTableBase_dtor(&apThis->k10);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140394fa0

// @f4 0x1429cb1e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeomet   bsresourcestreamer.h:162
namespace f4m_1429cb1f0 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_1429cb1f0

// @f4 0x1429cb1f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429cb200 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_1429cb200

// @f4 0x1429cb200
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429cb210 {
void destroy_MaxKeyValue_7();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_7()
{
    atexit_f(destroy_MaxKeyValue_7);
}
}   // namespace f4m_1429cb210

// @f4 0x142b68730
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCell
namespace f4m_142b68740 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b68740

// @f4 0x142b68740
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b68750 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b68750

// @f4 0x142b68750
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b68760 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b68760
