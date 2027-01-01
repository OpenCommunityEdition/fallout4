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

// @f4 0x140391240
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140391250 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140391250

// @f4 0x140391290
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1403912a0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1403912a0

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

// @f4 0x140391540
// CellLoaderTask::~CellLoaderTask   exteriorcellloader.cpp:103
namespace f4m_140391550 {
extern "C" void* DAT_142c846f8;
extern "C" void IOTask_dtor(void* self);

struct RefCounted_140391550 {
    virtual void Release(uint32_t flags);
    uint64_t unk08[5];
    uint32_t refCount;
};

struct CellLoaderTask_140391550 {
    void* vtable;
    uint64_t unk08[12];
    RefCounted_140391550* unk68;
};

extern "C" void CellLoaderTask_dtor(CellLoaderTask_140391550* self)
{
    self->vtable = &DAT_142c846f8;
    RefCounted_140391550* ref = self->unk68;
    if (ref != nullptr) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&ref->refCount)) == 0) {
            ref->Release(1);
        }
    }
    IOTask_dtor(self);
}
}   // namespace f4m_140391550

// @f4 0x140391580
// CellLoaderTask::Run   exteriorcellloader.cpp:129
namespace f4m_140391590 {
class TESObjectCELL
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t flags;

    void QueueReferences(bool abImmediately);
};

class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3(float afX, float afY, float afZ)
        : x(afX), y(afY), z(afZ)
    {
    }
};

class Sky
{
public:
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
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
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
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint32_t unk360;
    uint32_t unk364;
    uint32_t unk368;
    uint32_t eMode;

    void Preload(TESObjectCELL* apCell, const NiPoint3& arLoc);
};

class TES
{
public:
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
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    Sky* pSky;

    void LoadCell(TESObjectCELL* apCell);
};

struct CELL_LOAD_DATA
{
    uint64_t unk00;
    TESObjectCELL* pCell;
    int32_t iX;
    int32_t iY;
    int32_t eState;
    bool bLowPriority;
    bool bUseCellPtr;
};

class ExteriorCellLoader
{
public:
    static void LoadCellData(CELL_LOAD_DATA& arData);
    bool CellIsQueued(TESObjectCELL* apCell) const;
    bool CellIsQueued(short asX, short asY) const;
};

class QueuedFile;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class IOTask
{
public:
    virtual ~IOTask();
    virtual void Cancel();
    virtual void Run() = 0;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

class CellLoaderTask : public IOTask
{
public:
    CELL_LOAD_DATA CellData;
    ExteriorCellLoader* pLoader;
    NiPointer<QueuedFile> spAuxLoadTask;

    // src: PC_PDB_2019 0x140391590
    virtual void Run();
};

extern TES* tes_f;
extern TES* DAT_1458cf080;

// src: PC_PDB_2019 0x140391590
void CellLoaderTask::Run()
{
    if (_InterlockedCompareExchange(reinterpret_cast<long*>(&CellData.eState), 1, 0) != 0)
    {
        return;
    }

    ExteriorCellLoader::LoadCellData(CellData);

    if (CellData.pCell)
    {
        CellData.pCell->QueueReferences(!CellData.bLowPriority);
        if ((CellData.pCell->flags & 1) == 0)
        {
            Sky* pSky = tes_f->pSky;
            if (pSky->eMode <= 1u)
            {
                NiPoint3 loc(static_cast<float>(CellData.iX), static_cast<float>(CellData.iY), 0.0f);
                pSky->Preload(CellData.pCell, loc);
            }
        }
    }

    bool bNotQueued;
    if (CellData.bUseCellPtr)
    {
        bNotQueued = !CellData.pCell || !pLoader->CellIsQueued(CellData.pCell);
    }
    else
    {
        bNotQueued = !pLoader->CellIsQueued(static_cast<short>(CellData.iX), static_cast<short>(CellData.iY));
    }

    if (bNotQueued)
    {
        TESObjectCELL* pCell = CellData.pCell;
        CellData.eState = 6;
        if (pCell)
        {
            DAT_1458cf080->LoadCell(pCell);
            CellData.pCell = 0;
        }
    }
    else
    {
        CellData.eState = 2;
    }
}
}   // namespace f4m_140391590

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

// @f4 0x140391820
// CellLoaderTask::GetDescription   exteriorcellloader.cpp:254
namespace f4m_140391830 {
extern "C" int BSsprintf(char* buffer, size_t size, const char* format, ...);
extern "C" const char DAT_142c84770[];
extern "C" const char DAT_142c847a0[];
extern "C" const char DAT_142c847d8[];

struct Cls_140391830 {
    uint8_t unk00[0x48];
    void* unk48;
    int32_t unk50;
    int32_t unk54;
    uint8_t unk58[5];
    uint8_t unk5d;
};

struct Sub_140391830 {
    uint8_t unk00[0x14];
    int32_t unk14;
};

extern "C" bool CellLoaderTask_GetDescription(Cls_140391830* self, char* buffer, uint32_t size)
{
    if (self->unk5d != 0) {
        void* p = self->unk48;
        if (p != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(p);
            int32_t ebx = reinterpret_cast<Sub_140391830*>(p)->unk14;
            const char* name = reinterpret_cast<const char*(*)(void*)>(vtbl[0x3a])(p);
            BSsprintf(buffer, size, DAT_142c84770, name, ebx);
            return true;
        }
        BSsprintf(buffer, size, DAT_142c847a0);
        return true;
    }
    BSsprintf(buffer, size, DAT_142c847d8, self->unk50, self->unk54);
    return true;
}
}   // namespace f4m_140391830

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

// @f4 0x140391910
// CellLoaderTask::GetKey   exteriorcellloader.cpp:112
namespace f4m_140391920 {
struct FUN_140391920_Data
{
    uint8_t  unk00[0x14];
    uint32_t id; // 0x14
};

// Reasoned: the id: from the data (0x48) when linked (0x5d), else packed from 0x50/0x54.
struct FUN_140391920_Object
{
    uint32_t CellLoaderTask_GetKey() const;

    uint8_t             unk00[0x48];
    FUN_140391920_Data* data;  // 0x48
    uint32_t            high;  // 0x50
    uint16_t            low;   // 0x54
    uint8_t             unk56[7];
    bool                linked; // 0x5d
};

uint32_t FUN_140391920_Object::CellLoaderTask_GetKey() const
{
    if (linked)
        return data ? data->id : 0;
    return (high << 16) | low;
}
}   // namespace f4m_140391920

// @f4 0x140391940
// CellLoaderTask::GetCanCancel   exteriorcellloader.cpp:276
namespace f4m_140391950 {
// Reasoned: moves the state from 0 to 6; true when it was 0.
struct FUN_140391950_Task
{
    bool CellLoaderTask_GetCanCancel();

    uint8_t       unk00[0x58];
    volatile long state; // 0x58
};

bool FUN_140391950_Task::CellLoaderTask_GetCanCancel()
{
    return _InterlockedCompareExchange(&state, 6, 0) == 0;
}
}   // namespace f4m_140391950

// @f4 0x140391960
// CellLoaderTask::GetCanAttach   exteriorcellloader.cpp:291
namespace f4m_140391970 {
// Reasoned: moves the state from 2 to 3; true when the state was 2 or 3.
struct FUN_140391970_Task
{
    bool CellLoaderTask_GetCanAttach();

    uint8_t       unk00[0x58];
    volatile long state; // 0x58
};

bool FUN_140391970_Task::CellLoaderTask_GetCanAttach()
{
    uint32_t previous = _InterlockedCompareExchange(&state, 3, 2);
    return previous - 2 <= 1;
}
}   // namespace f4m_140391970

// @f4 0x140391980
// CellLoaderTask::CancelAuxLoad   exteriorcellloader.cpp:224
namespace f4m_140391990 {
extern "C" {
    extern void* pIOManager;
    extern void IOManager_TryCancelTask(void* rcx, void* rdx, uint32_t r8);
}

struct FUN_140391990_Object
{
    uint8_t unk00[0x68];
    void* unk68;
};

extern "C" void CellLoaderTask_CancelAuxLoad(FUN_140391990_Object* rcx)
{
    void* rdx = rcx->unk68;

    if (rdx != nullptr)
    {
        void* rcx_param = pIOManager;
        IOManager_TryCancelTask(rcx_param, rdx, 0);
    }
}
}   // namespace f4m_140391990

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

// @f4 0x140391a50
// ExteriorCellLoader::~ExteriorCellLoader   exteriorcellloader.cpp:310
namespace f4m_140391a60 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

void ExteriorCellLoader_ClearData();
void BSTScatterTableBase_dtor(void*);

void ExteriorCellLoader_dtor(Object* apThis)
{
	ExteriorCellLoader_ClearData();
	BSTScatterTableBase_dtor(&apThis->k10);
}
}   // namespace f4m_140391a60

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

// @f4 0x140392240
// ExteriorCellLoader::QueueCellLoad   exteriorcellloader.cpp:570
namespace f4m_140392250 {
extern void ExteriorCellLoader_QueueCellLoad(void *owner, uint32_t mode, void *object,
    uint16_t kind, uint16_t subtype, uint8_t options, uint32_t extra,
    bool immediate);
// src: reasoned forwarding with the default mode, extra value and delivery option.
void DispatchDefaultObjectRequest(void *owner, void *object, uint16_t kind,
                                  uint16_t subtype, uint8_t options) {
  ExteriorCellLoader_QueueCellLoad(owner, 0, object, kind, subtype, options, 0, false);
}
}   // namespace f4m_140392250

// @f4 0x140392280
// ExteriorCellLoader::CancelAllCellLoads   exteriorcellloader.cpp:575
namespace f4m_140392290 {
void ExteriorCellLoader_ClearData();

void ExteriorCellLoader_CancelAllCellLoads(void)
{
    ExteriorCellLoader_ClearData();
    return;
}
}   // namespace f4m_140392290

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

// @f4 0x140392f70
// ExteriorCellLoader::QueuedCellCount   exteriorcellloader.cpp:611
namespace f4m_140392f80 {
struct Obj {
    char m_pad_0x0[0x14];
    int m_a;
    int m_b;
};
int ExteriorCellLoader_QueuedCellCount(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_140392f80

// @f4 0x140392f80
// ExteriorCellLoader::FinishLoadingAllQueuedCells   exteriorcellloader.cpp:618
namespace f4m_140392f90 {
extern "C" void* pIOManager;
extern "C" void  IOManager_LoadQueuedPriority(void* a, uint32_t b);

// src: reasoned name
struct Self
{
    uint8_t  m_auGap00[0x14];
    uint32_t m_uField14;  // 0x14
    uint32_t m_uField18;  // 0x18
};

// src: reasoned name — drains the queue until the two indices meet.
void ExteriorCellLoader_FinishLoadingAllQueuedCells(Self* self)
{
    while ((self->m_uField14 - self->m_uField18) != 0)
        IOManager_LoadQueuedPriority(pIOManager, 0);
}
}   // namespace f4m_140392f90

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

// @f4 0x140393230
// ExteriorCellLoader::ClearData   exteriorcellloader.cpp:337
namespace f4m_140393240 {
struct CellLoaderTask
{
    virtual void Destroy(uint32_t deallocate);

    uint64_t requestState[5];
    long references;

    void Release()
    {
        long count0 = _InterlockedDecrement(&references);
        if (count0 == 0)
        {
            Destroy(1);
        }
    }
};

extern void IOManager_CancelTask(void* manager, CellLoaderTask* task, void* callback);

extern void* pIOManager;

struct CellLoaderEntry;

struct CellLoaderValue
{
    CellLoaderTask* task;
    CellLoaderEntry* next;
};

struct CellLoaderEntry
{
    uint64_t key;
    CellLoaderValue value;
};

extern CellLoaderEntry DAT_1436e92f4;

template<class T>
T Replace(T& field, T replacement)
{
    T old = field;
    field = replacement;
    return old;
}

struct CellLoaderTable
{
    uint32_t count;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchStart;
    CellLoaderEntry* sentinel;
    void* allocator;
    CellLoaderEntry* entries;

    void TakeFrom(CellLoaderTable* source, CellLoaderEntry* emptySentinel)
    {
        capacity = Replace(source->capacity, uint32_t(0));
        freeCount = Replace(source->freeCount, uint32_t(0));
        freeSearchStart = Replace(source->freeSearchStart, uint32_t(0));
        sentinel = Replace(source->sentinel, emptySentinel);
        entries = Replace(source->entries, static_cast<CellLoaderEntry*>(0));
    }
};

struct CellLoaderHash
{
    uint64_t hashPolicy;
};

struct CellLoaderMap : CellLoaderHash, CellLoaderTable
{
};

struct CellLoaderLock
{
    uint32_t owner;
    uint32_t depth;
};

extern "C" void BSReadWriteLock_LockForWrite(CellLoaderLock* lock);
extern "C" void BSReadWriteLock_UnlockWrite(CellLoaderLock* lock);
struct CellLoaderVisitor {};
extern "C" void BSTScatterTableBase_ConditionalRemoveImpl(CellLoaderTable* table, CellLoaderVisitor* visitor);
extern "C" void BSTScatterTableBase_dtor(CellLoaderTable* table);

struct ExteriorCellLoader
{
    CellLoaderLock MapLock;
    CellLoaderMap QueuedCellMap;

    void ClearData();
};

inline CellLoaderTable* GetTable(CellLoaderMap* map)
{
    if (map)
    {
        return static_cast<CellLoaderTable*>(map);
    }
    return 0;
}

// src: PC_PDB_2019 0x140393240
void ExteriorCellLoader::ClearData()
{
    CellLoaderMap localmap;
    CellLoaderLock* lock = &this->MapLock;
    BSReadWriteLock_LockForWrite(lock);
    CellLoaderTable* table = GetTable(&this->QueuedCellMap);
    localmap.TakeFrom(table, &DAT_1436e92f4);
    if (lock)
    {
        BSReadWriteLock_UnlockWrite(lock);
    }

    CellLoaderVisitor visitor;
    BSTScatterTableBase_ConditionalRemoveImpl(&localmap, &visitor);
    CellLoaderEntry* entry = localmap.entries;
    if (entry)
    {
        uint32_t remaining = localmap.capacity;
        while (remaining)
        {
            --remaining;
            CellLoaderValue& value = entry->value;
            if (value.next)
            {
                IOManager_CancelTask(pIOManager, value.task, 0);
                CellLoaderTask* task = value.task;
                value.next = 0;
                if (task)
                {
                    task->Release();
                }
            }
            ++entry;
        }
    }
    else
    {
        localmap.capacity = 0;
    }
    localmap.freeCount = localmap.capacity;
    localmap.freeSearchStart = localmap.capacity;

    BSTScatterTableBase_dtor(&localmap);
}
}   // namespace f4m_140393240

// @f4 0x140393350
// <lambda_8599f87e4ba0d999edb825bad81f7551>::operator()   exteriorcellloader.cpp:351
namespace f4m_140393360 {
extern "C" void* pIOManager;
extern "C" bool IOManager_TryCancelTask(void* self, void* ptr, int flag);

extern "C" int lambda_8599f87e_op_call(void* a1, void* a2, void** a3, bool* a4)
{
    void* v = *a3;
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(v) + 0x68);
    if (p != nullptr) {
        IOManager_TryCancelTask(pIOManager, p, 0);
    }
    bool r = IOManager_TryCancelTask(pIOManager, *a3, 0);
    *a4 = r;
    return 1;
}
}   // namespace f4m_140393360

// @f4 0x1403933b0
// <lambda_8599f87e4ba0d999edb825bad81f7551>::<helper_func_cdecl>   exteriorcellloader.cpp:356
namespace f4m_1403933c0 {
extern void *pIOManager;
extern bool IOManager_TryCancelTask(void *manager, void *task, bool wait);
// src: reasoned — processes a task dependency and records the task's completion
// result.
uint32_t RecordTaskCompletion(void *context, void **task, bool *result) {
  (void)context;
  void *dependency =
      *reinterpret_cast<void **>(static_cast<uint8_t *>(*task) + 0x68);
  if (dependency)
    IOManager_TryCancelTask(pIOManager, dependency, false);
  *result = IOManager_TryCancelTask(pIOManager, *task, false);
  return 1;
}
}   // namespace f4m_1403933c0

// @f4 0x140393420
// <lambda_390961f0868ac431f3c18be7cf3d9b8f>::operator()   exteriorcellloader.cpp:359
namespace f4m_140393430 {
struct Arg2;

struct Arg2
{
	unsigned __int64 u0;
};

extern unsigned __int64 pIOManager;
void IOManager_CancelTask(unsigned __int64, unsigned __int64, unsigned int);

unsigned int lambda_390961f0_op_call(void*, void*, Arg2* apArg2)
{
	IOManager_CancelTask(pIOManager, apArg2->u0, 0);
	return 1;
}
}   // namespace f4m_140393430

// @f4 0x140393450
// <lambda_390961f0868ac431f3c18be7cf3d9b8f>::<helper_func_cdecl>   exteriorcellloader.cpp:362
namespace f4m_140393460 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

extern unsigned __int64 pIOManager;
void IOManager_CancelTask(unsigned __int64, unsigned __int64, unsigned int);

unsigned int lambda_390961f0(void*, Arg1* apArg1)
{
	IOManager_CancelTask(pIOManager, apArg1->u0, 0);
	return 1;
}
}   // namespace f4m_140393460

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

// @f4 0x140393510
// <lambda_f57a1424a0b81d482fe09e647760f7e2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140393520 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_f57a1424_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140393520

// @f4 0x140393590
// <lambda_7b22be9cd9eae1ab0dd8b8d4fdbe889c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1403935a0 {
extern void* DAT_1458d08a8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_7b22be9c_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1458d08a8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403935a0

// @f4 0x140393610
// <lambda_e2875505eb5f0758cb18c87ccfe296cd>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140393620 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_4(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_e2875505_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_4(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140393620

// @f4 0x1403936c0
// <lambda_17b00bed1eb1740c09fc6748ff3480bd>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1403936d0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_17b00bed_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1403936d0

// @f4 0x1403936e0
// <lambda_17b00bed1eb1740c09fc6748ff3480bd>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1403936f0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_17b00bed(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1403936f0

// @f4 0x140393730
// <lambda_89844855cfe1fd30b30c646433f51863>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140393740 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458d08a8;

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_89844855_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458d08a8;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140393740

// @f4 0x140393780
// <lambda_89844855cfe1fd30b30c646433f51863>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140393790 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a8;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_89844855(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a8);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140393790

// @f4 0x140393840
// <lambda_ae255a08abe876d6f55898dbda256071>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140393850 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_3(DispatchSink* sink, Record* record);

bool lambda_ae255a08_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_3(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140393850

// @f4 0x140393890
// <lambda_ae255a08abe876d6f55898dbda256071>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1403938a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_3(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ae255a08(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_3(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1403938a0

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

// @f4 0x1403939e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<CellLoaderTask>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:606
namespace f4m_1403939f0 {
struct RefObj_1403939f0 {
    virtual ~RefObj_1403939f0();
    uint8_t unk08[0x28];
    volatile long refCount;
};

struct NiPtr_1403939f0 {
    RefObj_1403939f0* ptr;

    __forceinline ~NiPtr_1403939f0() {
        RefObj_1403939f0* p = ptr;
        if (p) {
            long c = _InterlockedDecrement(&p->refCount);
            if (c == 0) {
                delete p;
            }
        }
    }

    __forceinline NiPtr_1403939f0& operator=(const NiPtr_1403939f0& o) {
        RefObj_1403939f0* old = ptr;
        RefObj_1403939f0* np = o.ptr;
        if (old != np) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (old) {
                long c = _InterlockedDecrement(&old->refCount);
                if (c == 0) {
                    delete old;
                }
            }
        }
        return *this;
    }
};

struct ScatterEntry_1403939f0 {
    uint32_t key;
    NiPtr_1403939f0 value;
    ScatterEntry_1403939f0* next;

    __forceinline ~ScatterEntry_1403939f0() {
        next = 0;
    }
};

struct ExtractFunctor_1403939f0 {
    NiPtr_1403939f0* outValue;
};

struct ScatterTable_1403939f0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1403939f0* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_1403939f0* entries, uint32_t hash, const uint32_t* key, ExtractFunctor_1403939f0* pred);
};

// src: PC_PDB_2019 0x1403939f0
bool ScatterTable_1403939f0::ConditionalRemoveAt(ScatterEntry_1403939f0* entries, uint32_t hash, const uint32_t* key, ExtractFunctor_1403939f0* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_1403939f0* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_1403939f0* prev = 0;
            do {
                if (cur->key == *key) {
                    *pred->outValue = cur->value;
                    ScatterEntry_1403939f0* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_1403939f0();
                    } else {
                        cur->~ScatterEntry_1403939f0();
                        memcpy_s(cur, sizeof(ScatterEntry_1403939f0), next, sizeof(ScatterEntry_1403939f0));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1403939f0

// @f4 0x140393b40
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<CellLoaderTask>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:606
namespace f4m_140393b50 {
struct RefObj_140393b50 {
    virtual ~RefObj_140393b50();
    uint8_t unk08[0x28];
    volatile long refCount;
};

struct NiPtr_140393b50 {
    RefObj_140393b50* ptr;

    __forceinline ~NiPtr_140393b50() {
        RefObj_140393b50* p = ptr;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->refCount, -1) - 1;
            if (c == 0) {
                delete p;
            }
        }
    }

};

struct ScatterEntry_140393b50 {
    uint32_t key;
    NiPtr_140393b50 value;
    ScatterEntry_140393b50* next;

    __forceinline ~ScatterEntry_140393b50() {
        next = 0;
    }
};

struct AlwaysMatch_140393b50 {};

struct ScatterTable_140393b50 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140393b50* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_140393b50* entries, uint32_t hash, const uint32_t* key, AlwaysMatch_140393b50* pred);
};

// src: PC_PDB_2019 0x140393b50
bool ScatterTable_140393b50::ConditionalRemoveAt(ScatterEntry_140393b50* entries, uint32_t hash, const uint32_t* key, AlwaysMatch_140393b50* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_140393b50* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_140393b50* prev = 0;
            do {
                if (cur->key == *key) {
                    ScatterEntry_140393b50* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_140393b50();
                    } else {
                        cur->~ScatterEntry_140393b50();
                        memcpy_s(cur, sizeof(ScatterEntry_140393b50), next, sizeof(ScatterEntry_140393b50));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140393b50

// @f4 0x140393c60
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<CellLoaderTask>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:1181
namespace f4m_140393c70 {
struct LoadTask {
  virtual ~LoadTask();
  char state[0x28];
  long references;
  unsigned status;
  char taskData[0x30];
  LoadTask *related;
  void retain() { _InterlockedIncrement(&references); }
  void release() {
    unsigned int uRefs = _InterlockedDecrement(&references);
    if (!uRefs)
      delete this;
  }
};
struct StoredObject {
  LoadTask *ptr;
  void assign(const StoredObject &other) {
    LoadTask *old = ptr;
    LoadTask *value = other.ptr;
    if (old != value) {
      if (value)
        value->retain();
      ptr = value;
      if (old)
        old->release();
    }
  }
};
struct ObjectEntry {
  unsigned key;
  StoredObject object;
  ObjectEntry *next;
};
struct ObjectIterator {
  ObjectEntry *current, *end;
  ObjectIterator(ObjectEntry *p = 0, ObjectEntry *e = 0) : current(p), end(e) {}
  ObjectIterator(const ObjectIterator &o) : current(o.current), end(o.end) {}
  static bool occupiedOrEnd(ObjectEntry *entry, ObjectEntry *limit) {
    return entry >= limit || entry->next != 0;
  }
  void skipEmpty() {
    while (!occupiedOrEnd(current, end))
      ++current;
  }
  void advance() {
    do {
      ++current;
    } while (current < end && !current->next);
  }
};
extern void BSCRC32_GenerateCRC(unsigned *, unsigned, unsigned);
struct ObjectTable {
  unsigned flags, capacity, freeCount, lastFree;
  ObjectEntry *sentinel;
  void *allocator;
  ObjectEntry *entries;
  ObjectEntry *end() const { return entries ? entries + capacity : 0; }
  ObjectIterator begin() const {
    ObjectIterator it;
    if (entries) {
      it.current = entries;
      it.end = entries + capacity;
      it.skipEmpty();
    }
    return ObjectIterator(it);
  }
};
struct ResourceManager;
struct TaskContext;
extern ResourceManager *pIOManager;
extern bool IOManager_TryCancelTask(ResourceManager *, LoadTask *, TaskContext *);
struct LoadTaskVisitor {
  bool operator()(ObjectEntry &entry) const {
    StoredObject &object = entry.object;
    if (object.ptr->related)
      IOManager_TryCancelTask(pIOManager, object.ptr->related, 0);
    return IOManager_TryCancelTask(pIOManager, object.ptr, 0);
  }
};
void BSTScatterTableBase_ConditionalRemoveImpl(ObjectTable *table, const LoadTaskVisitor &visit) {
  ObjectIterator it = table->begin();
  ObjectEntry *end = table->end();
  while (it.current != end) {
    if (visit(*it.current)) {
      ObjectEntry *cursor = it.current;
      ObjectEntry *const &entry = it.current;
      if (entry) {
        ObjectEntry *removed = entry->next;
        if (removed) {
          if (removed == table->sentinel) {
            unsigned hash;
            BSCRC32_GenerateCRC(&hash, entry->key, 0);
            ObjectEntry *prev =
                table->entries + (size_t(table->capacity - 1) & hash);
            if (prev != entry) {
              while (prev->next != entry)
                prev = prev->next;
              prev->next = table->sentinel;
            }
            removed = entry;
            ++cursor;
          } else {
            entry->key = removed->key;
            entry->object.assign(removed->object);
            entry->next = removed->next;
            if (removed < entry)
              ++cursor;
          }
          removed->next = 0;
          LoadTask *value = removed->object.ptr;
          if (value)
            value->release();
          ++table->freeCount;
        }
        while (!ObjectIterator::occupiedOrEnd(cursor, it.end))
          ++cursor;
      }
      it.current = cursor;
    } else
      it.advance();
  }
}
}   // namespace f4m_140393c70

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

// @f4 0x140393fd0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<CellLoaderTask>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:342
namespace f4m_140393fe0 {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_GetAt(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140393fe0

// @f4 0x140394030
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<CellLoaderTask>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:342
namespace f4m_140394040 {
// Reference-counted object whose release goes through the vtable's first slot.
struct RefObject
{
    virtual void Delete(uint32_t flags);

    uint8_t reserved08[0x28];   // 0x08 - 0x2F
    long refCount;              // +0x30
};

// One entry of the chained bucket array: key, referenced object, chain link.
struct HashEntry
{
    uint32_t key;               // +0x00
    uint32_t reserved04;        // +0x04
    RefObject* value;           // +0x08
    HashEntry* next;            // +0x10
};

// The owner of the bucket array.
struct HashTable
{
    uint32_t reserved00;        // +0x00
    uint32_t bucketCount;       // +0x04
    uint32_t reserved08;        // +0x08
    uint32_t reserved0C;        // +0x0C
    HashEntry* lastEntry;       // +0x10
};

bool BSTScatterTableKernel_GetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, RefObject** out)
{
    HashEntry* found = 0;
    if (entries)
    {
        uint64_t index = (uint64_t)(table->bucketCount - 1) & hash;
        HashEntry* entry = &entries[index];
        if (entry)
        {
            if (entry->next)
            {
                uint32_t id = *key;
                do
                {
                    if (entry->key == id)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != table->lastEntry);
            }
        }
    }

    bool result = found != 0;
    if (result)
    {
        RefObject* value = found->value;
        RefObject* old = *out;
        if (old != value)
        {
            if (value)
                _InterlockedIncrement(&value->refCount);
            *out = value;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->Delete(1);
        }
    }
    return result;
}
}   // namespace f4m_140394040

// @f4 0x1403940d0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<CellLoaderTask>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:962
namespace f4m_1403940e0 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class Resource_1403940e0
{
public:
    virtual void* Delete(uint32_t flags);
    char pad08[0x28];
    long refCount;      // 0x30
};

struct Entry_1403940e0
{
    char pad0[8];
    Resource_1403940e0* value;  // 0x08
    uint64_t used;              // 0x10
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

typedef void (*Callback_1403940e0)(Entry_1403940e0*, Resource_1403940e0**);

struct Table_1403940e0
{
    char pad0[4];
    uint32_t count;             // 0x04
    uint32_t a;                 // 0x08
    uint32_t b;                 // 0x0c
    char pad10[0x10];
    Entry_1403940e0* entries;   // 0x20

    void BSTScatterTableBase_KillTable(Callback_1403940e0 callback, bool freeEntries);
};

void Table_1403940e0::BSTScatterTableBase_KillTable(Callback_1403940e0 callback, bool freeEntries)
{
    Entry_1403940e0* e = entries;
    if (e) {
        uint32_t n = count;
        if (n) {
            do {
                --n;
                if (e->used != 0) {
                    callback(e, &e->value);
                    Resource_1403940e0* r = e->value;
                    e->used = 0;
                    if (r && AtomicDecrement(&r->refCount) == 0)
                        r->Delete(1);
                }
                ++e;
            } while (n != 0);
        }
        if (freeEntries) {
            Entry_1403940e0* p = entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(p, false);
            count = 0;
            entries = 0;
        }
    } else {
        count = 0;
    }
    a = count;
    b = count;
}
}   // namespace f4m_1403940e0

// @f4 0x1403941b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<CellLoaderTask>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:962
#pragma push_macro("IOManager_1403941c0")
#pragma push_macro("IOTask_1403941c0")
#pragma push_macro("MemoryManager_1403941c0")
namespace f4m_1403941c0 {
// addr: 0x1403941c0
// src: public symbol name, PC_PDB_2019 0x1403941c0

extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];

#define MemoryManager_1403941c0 MemoryManager
#define IOManager_1403941c0 IOManager
#define IOTask_1403941c0 IOTask

class IOTask_1403941c0;
class IOManager_1403941c0;

class MemoryManager_1403941c0
{
public:
    static MemoryManager_1403941c0& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager_1403941c0*)DAT_1438cc980;
    }
    void Deallocate(void* apMemory, bool abAligned);
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

class IOManager_1403941c0
{
public:
    void CancelTask(IOTask_1403941c0* apTask, void* apUserData);
};

class IOTask_1403941c0
{
public:
    virtual ~IOTask_1403941c0();
    unsigned char auc08[0x28];
    volatile long iRefCount;
};

extern IOManager_1403941c0* pIOManager;

class CellLoaderTask_1403941c0 : public IOTask_1403941c0
{
};

template <class T>
class NiPointer_1403941c0
{
public:
    ~NiPointer_1403941c0()
    {
        T* pObject = m_pObject;
        if (pObject)
        {
            long ref = _InterlockedDecrement(&pObject->iRefCount);
            if (ref == 0)
                delete pObject;
        }
    }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

struct BSTScatterTableEntry_1403941c0
{
    unsigned int uiKey;
    NiPointer_1403941c0<CellLoaderTask_1403941c0> spTask;
    BSTScatterTableEntry_1403941c0* pNext;
};

struct CancelFunctor_1403941c0
{
    void operator()(const unsigned int& auiKey, NiPointer_1403941c0<CellLoaderTask_1403941c0>& aspTask) const
    {
        pIOManager->CancelTask(aspTask, 0);
    }
};

struct CellLoaderTaskMap_1403941c0
{
    unsigned char auc00[4];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    BSTScatterTableEntry_1403941c0* pSentinel;
    unsigned __int64 uiAllocSize;
    BSTScatterTableEntry_1403941c0* pTable;

    void BSTScatterTableBase_KillTable_2(CancelFunctor_1403941c0& aFunctor, bool abFreeMemory);
};

void CellLoaderTaskMap_1403941c0::BSTScatterTableBase_KillTable_2(CancelFunctor_1403941c0& aFunctor, bool abFreeMemory)
{
    if (pTable)
    {
        BSTScatterTableEntry_1403941c0* pEntry = pTable;
        for (unsigned int i = uiSize; i; )
        {
            --i;
            if (pEntry->pNext)
            {
                aFunctor(pEntry->uiKey, pEntry->spTask);
                pEntry->pNext = 0;
                pEntry->~BSTScatterTableEntry_1403941c0();
            }
            ++pEntry;
        }
        if (abFreeMemory)
        {
            pEntry = pTable;
            MemoryManager_1403941c0::GetSingleton().Deallocate(pEntry, false);
            uiSize = 0;
            pTable = 0;
        }
    }
    else
    {
        uiSize = 0;
    }
    uiFree = uiSize;
    uiLastFree = uiSize;
}
}   // namespace f4m_1403941c0
#pragma pop_macro("IOManager_1403941c0")
#pragma pop_macro("IOTask_1403941c0")
#pragma pop_macro("MemoryManager_1403941c0")

// @f4 0x140394280
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<CellLoaderTask>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:438
namespace f4m_140394290 {
struct RefTarget {
    virtual ~RefTarget() = 0;
    uint8_t pad08[0x28];
    volatile long refCount;
};
struct SmartVal {
    RefTarget* ptr;
    __forceinline SmartVal(const SmartVal& o) {
        ptr = o.ptr;
        RefTarget* p = o.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
    __forceinline SmartVal& operator=(const SmartVal& o) {
        RefTarget* op = ptr;
        RefTarget* np = o.ptr;
        if (op != np) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (op) {
                if (_InterlockedDecrement(&op->refCount) == 0) {
                    delete op;
                }
            }
        }
        return *this;
    }
};
typedef uint32_t ScatterKey;
typedef SmartVal ScatterVal;
struct ScatterEntry {
    ScatterKey key;
    uint32_t pad04;
    ScatterVal val;
    ScatterEntry* next;
    __forceinline ScatterEntry(ScatterKey k, const ScatterVal& v, ScatterEntry* n)
        : key(k), val(v), next(n) {}
};

extern "C" {
ScatterEntry* __fastcall BSTScatterTableKernel_GetNewEntry(void* table, ScatterEntry* entries);
void __fastcall BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);
}

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // src: PC_PDB_2019 0x140394290
    bool SetAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor);
};

bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor) {
    (void)functor;
    bool inserted = false;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & hash];
        ScatterKey k = key;
        if (!slot->next) {
            new (slot) ScatterEntry(k, val, sentinel);
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry* cur = slot;
            bool found = false;
            do {
                if (cur->key == k) {
                    cur->val = val;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                ScatterEntry* spare = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC(&homeHash, slot->key, 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        new (spare) ScatterEntry(key, val, slot->next);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        new (slot) ScatterEntry(key, val, sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140394290

// @f4 0x140394450
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<CellLoaderTask>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:1058
namespace f4m_140394460 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_140394460

// @f4 0x140394500
// BSTDefaultScatterTable<unsigned int,NiPointer<CellLoaderTask> >::BSTDefaultScatterTable<unsigned int,NiPointer<CellLoaderTask> >   bstscattertable.h:1679
namespace f4m_140394510 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTDefaultScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_140394510

// @f4 0x140394540
// BSTHashMap<unsigned int,NiPointer<CellLoaderTask>,BSTDefaultScatterTable>::BSTHashMap<unsigned int,NiPointer<CellLoaderTask>,BSTDefaultScatterTable>   bsthashmap.h:455
namespace f4m_140394550 {
void BSTScatterTableBase_ctor(void*);

void* BSTHashMap_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_140394550

// @f4 0x140394580
// BSTHashMapBase<BSTHashMapTraits<unsigned int,NiPointer<CellLoaderTask>,BSTDefaultScatterTable<unsigned int,NiPointer<CellLoaderTask> > > >::BSTHashMapBase<BSTHashMapTraits<unsigned int,NiPointer<CellL   bsthashmap.h:153
namespace f4m_140394590 {
void BSTScatterTableBase_ctor(void*);

void* BSTHashMapBase_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_140394590

// @f4 0x1403945c0
// BSTObjectArena<NiPointer<CellLoaderTask>,BSTObjectArenaScrapAlloc,64>::BSTObjectArena<NiPointer<CellLoaderTask>,BSTObjectArenaScrapAlloc,64>   bstobjectarena.h:145
namespace f4m_1403945d0 {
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
}   // namespace f4m_1403945d0

// @f4 0x140394600
// BSTScatterTable<unsigned int,NiPointer<CellLoaderTask>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator,8>::BSTScatterTable<unsigned int,NiPointer<CellLoad   bstscattertable.h:1593
namespace f4m_140394610 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_140394610

// @f4 0x140394640
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<CellLoaderTask>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:1012
namespace f4m_140394650 {
extern char DAT_1436e92f4;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* manager, void* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t capacity;
    uint32_t mask;
    void* field_10;
    uint64_t field_18;
    Entry* entries;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* BSTScatterTableBase_ctor(Table* table, uint32_t requested)
{
    uint32_t capacity;
    if (requested != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < requested) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->count = capacity;
    table->capacity = capacity;
    table->mask = capacity;
    table->field_10 = &DAT_1436e92f4;
    Entry* entries;
    if (requested != 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        entries = static_cast<Entry*>(MemoryManager_Allocate(&DAT_1438cc980, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (requested != 0 && entries != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->field_10 = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace f4m_140394650

// @f4 0x140394930
// BSTObjectArena<NiPointer<CellLoaderTask>,BSTObjectArenaScrapAlloc,64>::~BSTObjectArena<NiPointer<CellLoaderTask>,BSTObjectArenaScrapAlloc,64>   bstobjectarena.h:149
namespace f4m_140394940 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);
struct RefObj_140394940 {
    virtual void ReleaseThis(uint32_t flags) = 0;
    uint8_t pad08[0x28];
    long refCount;
    uint32_t DecRef() {
        uint32_t r = (uint32_t)_InterlockedDecrement(&refCount);
        if (r == 0) ReleaseThis(1);
        return r;
    }
};
struct SmartPtr_140394940 {
    RefObj_140394940* ptr;
    ~SmartPtr_140394940() { if (ptr) ptr->DecRef(); }
};
struct Page_140394940 { SmartPtr_140394940 items[64]; Page_140394940* next; };
// Releases remaining smart pointers and resets queue pages.
// src: reasoned name
struct ChunkQueue_140394940 {
    uint64_t unk00; Page_140394940* head; Page_140394940** tailNext; Page_140394940* tail;
    Page_140394940* freeList; SmartPtr_140394940* headPtr; SmartPtr_140394940* curItem; uint32_t count;
    void PopFront() {
        Page_140394940* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        BSTObjectArenaScrapAlloc_Deallocate(this, head); head = next;
    }
    ~ChunkQueue_140394940();
};
ChunkQueue_140394940::~ChunkQueue_140394940() {
    while (count != 0) { curItem->~SmartPtr_140394940(); ++curItem; if (curItem >= &head->items[64]) PopFront(); --count; }
    while (head != NULL) { PopFront(); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page_140394940* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_140394940

// @f4 0x140394a70
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<CellLoaderTask>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:1024
namespace f4m_140394a80 {
struct OwnedObject;

struct RefObject_140394a80
{
    virtual void unk00(int flags) = 0;
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    uint64_t unk28;                  
    long refCount;                   
};

struct MapEntry_140394a80
{
    uint64_t unk00;                  
    RefObject_140394a80* value;      
    MapEntry_140394a80* next;        
};

struct HashMap_140394a80
{
    uint32_t unk00;                  
    uint32_t count;                  
    uint32_t unk08;                  
    uint32_t unk0c;                  
    uint32_t unk10;                  
    uint32_t unk14;                  
    void* allocator;                 
    MapEntry_140394a80* buckets;     
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void BSTScatterTableKernel_NoOpFunctor(MapEntry_140394a80* entry, RefObject_140394a80** value);
void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

void BSTScatterTableBase_dtor(HashMap_140394a80* map)
{
    MapEntry_140394a80* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor(entry, &entry->value);
                    RefObject_140394a80* value = entry->value;
                    entry->next = 0;
                    if (value != 0) {
                        long count0 = _InterlockedDecrement(&value->refCount);
                        if (count0 == 0)
                            value->unk00(1);
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = map->buckets;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState((uint64_t*)(reinterpret_cast<uint8_t*>(&DAT_1438cc980)), &DAT_1438cce00);
        MemoryManager_Deallocate((uint64_t*)(reinterpret_cast<uint8_t*>(&DAT_1438cc980)), (OwnedObject*)block, false);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace f4m_140394a80

// @f4 0x140394c10
// BSTScatterTableEntry<unsigned int,NiPointer<CellLoaderTask>,BSTScatterTableDefaultKVStorage>::operator=   bstscattertable.h:75
namespace f4m_140394c20 {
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

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class RefObjectCountAt30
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

	void*         unk08;       // 08
	void*         unk10;       // 10
	void*         unk18;       // 18
	void*         unk20;       // 20
	void*         unk28;       // 28
	volatile long m_refCount;  // 30
};

// A dword, a pointer to such an object and a word; BSTScatterTableEntry_op_assign copies another one into it (the copy assignment).
struct PointerRecordeaee0_140394c20
{
	unsigned int                  m_key;     // 00
	NiPointer<RefObjectCountAt30> m_object;  // 08
	void*                         m_value;   // 10

	PointerRecordeaee0_140394c20& BSTScatterTableEntry_op_assign(const PointerRecordeaee0_140394c20& a_other);
};

PointerRecordeaee0_140394c20& PointerRecordeaee0_140394c20::BSTScatterTableEntry_op_assign(const PointerRecordeaee0_140394c20& a_other)
{
	m_key = a_other.m_key;
	RefObjectCountAt30* old = m_object.m_object;
	RefObjectCountAt30* object = a_other.m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	m_value = a_other.m_value;
	return *this;
}
}   // namespace f4m_140394c20

// @f4 0x140394c70
// NiPointer<CellLoaderTask>::operator=   nismartpointer.h:143
namespace f4m_140394c80 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** NiPointer_op_assign(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apThis = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_140394c80

// @f4 0x140394cb0
// NiPointer<CellLoaderTask>::operator=   nismartpointer.h:155
namespace f4m_140394cc0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** NiPointer_op_assign_2(RefCounted** apThis, RefCounted* apObject)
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
}   // namespace f4m_140394cc0

// @f4 0x140394dd0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<CellLoaderTask>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:137
namespace f4m_140394de0 {
// Reference-counted object: vtable pointer, payload, then the count.
struct RefObject
{
    virtual void Release(int flags) = 0;

    char pad08[0x28];
    long refCount;              // 0x30
};

// Replaces the object a handle points at, keeping the reference counts right.
bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_op_call(RefObject*** handle, void* unusedTag, RefObject** source)
{
    RefObject** slot = *handle;
    RefObject* previous = *slot;
    RefObject* incoming = *source;

    if (previous != incoming)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        *slot = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->Release(1);
    }

    return true;
}
}   // namespace f4m_140394de0

// @f4 0x140394e20
// BSTScatterTableEntry<unsigned int,NiPointer<CellLoaderTask>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140394e30 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The engine's heap, set up on first use.
inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// A shared object: its reference count is at 0x30 and its first virtual function destroys it.
class SharedObject {
public:
    virtual void Destroy(uint32_t flags);

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            Destroy(1);
        }
    }

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    volatile long refCount;
};

// A counted reference to a shared object.
struct SharedPointer {
    ~SharedPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    SharedObject* object;
};

struct Holder {
    ~Holder() { unk10 = 0; }

    Holder* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);

    void* unk00;
    SharedPointer shared;
    void* unk10;
};

// Destroys the holder and, when bit 0 of `flags` is set, frees its memory; returns the holder's address.
Holder* Holder::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    this->~Holder();
    if (flags & 1) {
        MemoryManager_Deallocate(GetMemoryManager(), this, false);
    }
    return this;
}
}   // namespace f4m_140394e30

// @f4 0x140394ea0
// NiPointer<CellLoaderTask>::`scalar deleting destructor'
namespace f4m_140394eb0 {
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

void* NiPointer_scalar_deleting_destructor(void** self, uint32_t flags) {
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
}   // namespace f4m_140394eb0

// @f4 0x140394f10
// CellLoaderTask::`scalar deleting destructor'
namespace f4m_140394f20 {
extern "C" void* DAT_142c846f8;
extern "C" void IOTask_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct CellLoaderTask_140394f20 {
    void* vtable;
    uint64_t unk08[12];
    void* unk68;
};

struct RefCounted_140394f20 {
    void** vtable;
    uint64_t unk08[5];
    volatile long refCount;
};

extern "C" CellLoaderTask_140394f20* CellLoaderTask_scalar_deleting_destructor(CellLoaderTask_140394f20* self, int flags)
{
    self->vtable = &DAT_142c846f8;
    RefCounted_140394f20* ref = static_cast<RefCounted_140394f20*>(self->unk68);
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            typedef void (*ReleaseFn)(void*, int);
            ReleaseFn fn = reinterpret_cast<ReleaseFn>(ref->vtable[0]);
            fn(ref, 1);
        }
    }
    IOTask_dtor(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140394f20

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

// @f4 0x140395000
// BSTObjectArena<NiPointer<CellLoaderTask>,BSTObjectArenaScrapAlloc,64>::Add   bstobjectarena.h:176
namespace f4m_140395010 {
extern "C" void* BSTObjectArena_Reserve(void* self);

struct RefCounted_140395010 {
    uint8_t unk00[0x30];
    volatile long refCount;
};

struct Cls_140395010 {
    uint8_t unk00[0x38];
    uint32_t count;
};

extern "C" uint32_t BSTObjectArena_Add(Cls_140395010* self, RefCounted_140395010** src)
{
    void* p = BSTObjectArena_Reserve(self);
    if (p != nullptr) {
        RefCounted_140395010* v = *src;
        *static_cast<RefCounted_140395010**>(p) = v;
        RefCounted_140395010* r = *src;
        if (r != nullptr) {
            _InterlockedIncrement(&r->refCount);
        }
        *static_cast<RefCounted_140395010**>(p) = r;
    }
    return self->count - 1;
}
}   // namespace f4m_140395010

// @f4 0x140395040
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,NiPointer<CellLoaderTask>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140395050 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, NiPointer<CellLoaderTask>>: one slot of the hash table.
struct UintNiPointerCellLoaderTaskEntry {
    uint32_t key;
    void* value;
    UintNiPointerCellLoaderTaskEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, NiPointer<CellLoaderTask>>>
struct UintNiPointerCellLoaderTaskEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintNiPointerCellLoaderTaskEntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(UintNiPointerCellLoaderTaskEntry), 0, false);
}
}   // namespace f4m_140395050

// @f4 0x1403950d0
// BSTObjectArena<NiPointer<CellLoaderTask>,BSTObjectArenaScrapAlloc,64>::Begin   bstobjectarena.h:554
namespace f4m_1403950e0 {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair BSTObjectArena_Begin();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::BSTObjectArena_Begin() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace f4m_1403950e0

// @f4 0x140395180
// BSTObjectArena<NiPointer<CellLoaderTask>,BSTObjectArenaScrapAlloc,64>::Clear   bstobjectarena.h:367
namespace f4m_140395190 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct RefObj_140395190 {
    virtual void Destroy(uint32_t flags) = 0;
    uint64_t pad08[5];
    volatile long refCount;

    uint32_t DecRef() {
        uint32_t r = (uint32_t)_InterlockedDecrement(&refCount);
        if (r == 0) {
            Destroy(1);
        }
        return r;
    }
};

struct Item_140395190 {
    RefObj_140395190* ptr;

    ~Item_140395190() {
        RefObj_140395190* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page_140395190 {
    Item_140395190 items[64];
    Page_140395190* next;
};

struct ChunkQueue_140395190 {
    uint64_t unk00;
    Page_140395190* head;
    Page_140395190** tailNext;
    Page_140395190* tail;
    Page_140395190* freeList;
    Item_140395190* headPtr;
    Item_140395190* curItem;
    uint32_t count;

    void PopFrontPage(Page_140395190* cur, Page_140395190* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Releases queued smart pointers and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue_140395190::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_140395190();
        Page_140395190* cur = head;
        ++curItem;
        if (curItem >= &cur->items[64]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_140395190* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_140395190

// @f4 0x1403952e0
// BSTObjectArena<NiPointer<CellLoaderTask>,BSTObjectArenaScrapAlloc,64>::ClearFront   bstobjectarena.h:346
namespace f4m_1403952f0 {
uint64_t BSTObjectArena_RemoveHeadPage(uint64_t, uint32_t);
struct InterlockedWord4At30 {
    uint8_t precedingFields[48];
    volatile long value;
};
class DispatchInterface1403952f0_2a {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t BSTObjectArena_ClearFront(uint64_t arg1, uint8_t arg2)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    const uint64_t value201 = *reinterpret_cast<const uint64_t*>(value101);
    if (!(value201 == 0)) {
        const uint32_t atomicValue281 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At30*>(value201)->value));
        if (!(atomicValue281 != 0)) {
            const uint64_t value341 = *reinterpret_cast<const uint64_t*>(value201);
            reinterpret_cast<DispatchInterface1403952f0_2a*>(value201)->Invoke(1);
        }
    }
    const uint64_t value441 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x30) + 8);
    const uint64_t value591 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (value591 < (value441 + 0x200)) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) - 1);
        return (value441 + 0x200);
    } else {
        const uint64_t callResult721 = BSTObjectArena_RemoveHeadPage(arg1, static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(arg2))));
        *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) - 1);
        return callResult721;
    }
}
}   // namespace f4m_1403952f0

// @f4 0x140395370
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,NiPointer<CellLoaderTask>,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140395380 {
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
}   // namespace f4m_140395380

// @f4 0x140395480
// BSTHashMapBase<BSTHashMapTraits<unsigned int,NiPointer<CellLoaderTask>,BSTDefaultScatterTable<unsigned int,NiPointer<CellLoaderTask> > > >::GetAt   bsthashmap.h:211
namespace f4m_140395490 {
// BSTHashMapBase_GetAt: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_140395490
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_2(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
};

struct Owner_140395490
{
	void*           vtbl;   // 00
	Table_140395490 table;  // 08

	void BSTHashMapBase_GetAt(const uint32_t& a_key, void* a_value);
};
void Owner_140395490::BSTHashMapBase_GetAt(const uint32_t& a_key, void* a_value)
{
	Table_140395490* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_2(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_140395490

// @f4 0x1403954e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<CellLoaderTask>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:301
namespace f4m_1403954f0 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_3(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_3(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1403954f0

// @f4 0x140395540
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<CellLoaderTask>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:1133
namespace f4m_140395550 {
// BSTScatterTableBase_GetAtImpl: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_140395550
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_2(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl(const uint32_t& a_key, void* a_value);
};

void Table_140395550::BSTScatterTableBase_GetAtImpl(const uint32_t& a_key, void* a_value)
{
	Table_140395550* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_2(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_140395550

// @f4 0x140395590
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<CellLoaderTask>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:236
namespace f4m_1403955a0 {
// BSTScatterTableEntry<uint, NiPointer<CellLoaderTask>>: one slot of the hash table.
struct UintNiPointerCellLoaderTaskEntry {
    uint32_t key;
    void* value;
    UintNiPointerCellLoaderTaskEntry* next;
};

// BSTScatterTableKernel for keys uint and values NiPointer<CellLoaderTask>: the counts of a hash table.
struct UintNiPointerCellLoaderTaskEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintNiPointerCellLoaderTaskEntry* BSTScatterTableKernel_GetNewEntry(UintNiPointerCellLoaderTaskEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintNiPointerCellLoaderTaskEntry* UintNiPointerCellLoaderTaskEntryKernel::BSTScatterTableKernel_GetNewEntry(UintNiPointerCellLoaderTaskEntry* entries)
{
    UintNiPointerCellLoaderTaskEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1403955a0

// @f4 0x140395720
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<CellLoaderTask>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:148
namespace f4m_140395730 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140395730

// @f4 0x140395730
// BSTObjectArena<NiPointer<CellLoaderTask>,BSTObjectArenaScrapAlloc,64>::PageEnd   bstobjectarena.h:66
namespace f4m_140395740 {
void* BSTObjectArena_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace f4m_140395740

// @f4 0x140395740
// BSTObjectArena<NiPointer<CellLoaderTask>,BSTObjectArenaScrapAlloc,64>::PageEndT   bstobjectarena.h:68
namespace f4m_140395750 {
void* BSTObjectArena_PageEndT(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace f4m_140395750

// @f4 0x140395750
// BSTHashMapBase<BSTHashMapTraits<unsigned int,NiPointer<CellLoaderTask>,BSTDefaultScatterTable<unsigned int,NiPointer<CellLoaderTask> > > >::QContainsKey   bsthashmap.h:216
namespace f4m_140395760 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl(void*);

void BSTHashMapBase_QContainsKey(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl(&apArg1->m8);
}
}   // namespace f4m_140395760

// @f4 0x140395760
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<CellLoaderTask>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:360
namespace f4m_140395770 {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_QContainsKey(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140395770

// @f4 0x1403957c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<CellLoaderTask>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:1138
namespace f4m_1403957d0 {
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, int unused);

struct HashEntry
{
    unsigned int key;     // 0x00
    void* value;          // 0x08
    HashEntry* next;      // 0x10
};

struct HashTable
{
    unsigned int pad;     // 0x00
    unsigned int capacity; // 0x04
    unsigned int free;    // 0x08
    unsigned int grow;    // 0x0C
    HashEntry* eol;       // 0x10
    void* allocator;      // 0x18
    HashEntry* entries;   // 0x20
};

bool BSTScatterTableBase_QContainsKeyImpl(HashTable* table, const unsigned int* key)
{
    unsigned int hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->eol);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_1403957d0

// @f4 0x1403958e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<CellLoaderTask>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1403958f0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_2(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1403958f0
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140395a10
// BSTHashMapBase<BSTHashMapTraits<unsigned int,NiPointer<CellLoaderTask>,BSTDefaultScatterTable<unsigned int,NiPointer<CellLoaderTask> > > >::Remove   bsthashmap.h:238
namespace f4m_140395a20 {
struct UnkMap_140395a20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_140395a20
{
    uint64_t unk00;
    UnkMap_140395a20 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_2(UnkMap_140395a20* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove(UnkOwner_140395a20* a_this, const uint32_t* a_key)
{
    UnkMap_140395a20* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_2(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_140395a20

// @f4 0x140395a60
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<CellLoaderTask>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:691
namespace f4m_140395a70 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_2(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_2(self, a, b, c, scratch);
}
}   // namespace f4m_140395a70

// @f4 0x140395a80
// BSTHashMapBase<BSTHashMapTraits<unsigned int,NiPointer<CellLoaderTask>,BSTDefaultScatterTable<unsigned int,NiPointer<CellLoaderTask> > > >::RemoveAt   bsthashmap.h:410
namespace f4m_140395a90 {
void BSTScatterTableBase_RemoveAtImpl(void*, void*);

void* BSTHashMapBase_RemoveAt(void* apArg1, void* apArg2)
{
    BSTScatterTableBase_RemoveAtImpl(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace f4m_140395a90

// @f4 0x140395aa0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,NiPointer<CellLoaderTask>,BSTDefaultScatterTable<unsigned int,NiPointer<CellLoaderTask> > > >::RemoveAt   bsthashmap.h:228
namespace f4m_140395ab0 {
void BSCRC32_GenerateCRC(uint32_t& crc, uint32_t key, uint32_t seed);

struct RefCounted;

struct RefPointer {
    RefCounted* object;
};

struct ScatterEntry {
    uint32_t key;
    RefPointer value;
    ScatterEntry* next;
};

struct CopyValue {
    RefPointer* out;
};

struct RefScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t unk0C;
    ScatterEntry* sentinel;
    uint64_t unk18;
    ScatterEntry* entries;

    bool BSTScatterTableKernel_ConditionalRemoveAt(ScatterEntry* table, uint32_t hash, const uint32_t& key, const CopyValue& copy);
};

struct RefScatterOwner {
    const void* const* vtable;
    RefScatterTable table;

    bool BSTHashMapBase_RemoveAt_2(const uint32_t& key, RefPointer& out);
};

bool RefScatterOwner::BSTHashMapBase_RemoveAt_2(const uint32_t& key, RefPointer& out)
{
    RefScatterTable& map = table;
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, key, 0);
    CopyValue copy = {&out};
    return map.BSTScatterTableKernel_ConditionalRemoveAt(map.entries, hash, key, copy);
}
}   // namespace f4m_140395ab0

// @f4 0x140395b00
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<CellLoaderTask>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:681
namespace f4m_140395b10 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt(a, b, c, d, &value);
}
}   // namespace f4m_140395b10

// @f4 0x140395b30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<CellLoaderTask>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:1442
namespace f4m_140395b40 {
extern "C" {
    void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, int seed);
    void BSTScatterTableEntry_op_assign(void* dst, const void* src);
}

struct ValObj_140395b40 {
    void (**vtbl)(...);
    uint8_t pad08[0x28];
    volatile long uiRefCount;
    void Destroy(uint32_t flag) {
        reinterpret_cast<void (*)(ValObj_140395b40*, uint32_t)>(vtbl[0])(this, flag);
    }
};
struct Entry_140395b40 {
    uint32_t key;
    uint32_t pad04;
    ValObj_140395b40* val;
    Entry_140395b40* next;
};

struct Iter_140395b40 {
    Entry_140395b40* cur;
    Entry_140395b40* end;
};

struct Table_140395b40 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry_140395b40* sentinel;
    uint64_t pad18;
    Entry_140395b40* entries;

    Iter_140395b40 RemoveAtImpl(Iter_140395b40 pos);
};

// Erases an occupied entry from the scatter table and returns the next valid iterator.
// src: PC_PDB_2019 0x140395b40
Iter_140395b40 Table_140395b40::RemoveAtImpl(Iter_140395b40 pos)
{
    Entry_140395b40* cur = pos.cur;
    if (cur) {
        Entry_140395b40* next = cur->next;
        if (next) {
            Entry_140395b40* toFree;
            if (next == sentinel) {
                uint32_t h;
                BSCRC32_GenerateCRC(&h, cur->key, 0);
                Entry_140395b40* bucket = &entries[h & (capacity - 1)];
                if (bucket != cur) {
                    if (bucket->next != cur) {
                        do {
                            bucket = bucket->next;
                        } while (bucket->next != cur);
                    }
                    bucket->next = sentinel;
                }
                toFree = cur;
                ++cur;
            } else {
                BSTScatterTableEntry_op_assign(cur, next);
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            ValObj_140395b40* v = toFree->val;
            toFree->next = 0;
            if (v && _InterlockedDecrement(&v->uiRefCount) == 0) {
                v->Destroy(1);
            }
            ++freeCount;
        }
        bool go = true;
        Entry_140395b40* end = pos.end;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Iter_140395b40 ret;
    ret.cur = cur;
    ret.end = pos.end;
    return ret;
}
}   // namespace f4m_140395b40

// @f4 0x140395c30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<CellLoaderTask>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:1150
namespace f4m_140395c40 {
// BSTScatterTableBase_RemoveAtImpl_2: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_140395c40
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_2(const uint32_t& a_key, void* a_value);
};

void Table_140395c40::BSTScatterTableBase_RemoveAtImpl_2(const uint32_t& a_key, void* a_value)
{
	Table_140395c40* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_140395c40

// @f4 0x140395c90
// BSTObjectArena<NiPointer<CellLoaderTask>,BSTObjectArenaScrapAlloc,64>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140395ca0 {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage(Object* object, bool flag)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (flag)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_140395ca0

// @f4 0x140395d10
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<CellLoaderTask>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:1159
namespace f4m_140395d20 {
struct UnkMap_140395d20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_2(UnkMap_140395d20* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl(UnkMap_140395d20* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_2(map, map->entries, hash, key, &found);
}
}   // namespace f4m_140395d20

// @f4 0x140395d60
// BSTObjectArena<NiPointer<CellLoaderTask>,BSTObjectArenaScrapAlloc,64>::Reserve   bstobjectarena.h:72
namespace f4m_140395d70 {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x200];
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
    if (!t || q->cur == (char*)t + 0x200) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x208);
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
    q->cur += 0x8;
    return slot;
}
}   // namespace f4m_140395d70

// @f4 0x140395eb0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<CellLoaderTask>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:370
namespace f4m_140395ec0 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140395ec0

// @f4 0x140396000
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<CellLoaderTask>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:1077
namespace f4m_140396010 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140396010
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140396010* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_140396010* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_2(HashMap_140396010* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_140396010

// @f4 0x140396240
// BSTObjectArena<NiPointer<CellLoaderTask>,BSTObjectArenaScrapAlloc,64>::begin   bstobjectarena.h:555
namespace f4m_140396250 {
struct QueueRecord
{
    void* payload;
};

struct QueuePage
{
    QueueRecord records[64];
    QueuePage* next;
};

struct QueueIterator
{
    QueueRecord* record;
    QueuePage* page;

    QueueIterator(QueueRecord* position, QueuePage* owner)
        : record(owner ? position : 0), page(owner) {}

    explicit QueueIterator(QueueRecord* finish) : record(finish), page(0) {}
};

struct PagedQueue
{
    QueuePage** appendLink;
    QueuePage* firstPage;
    QueuePage* freePages;
    QueuePage* lastPage;
    QueuePage* recycledPages;
    QueueRecord* writeCursor;
    QueueRecord* readCursor;

    QueueRecord* EndPosition(QueueRecord* finish) const
    {
        if (lastPage && finish >= lastPage->records + 64 && lastPage->next)
        {
            finish = lastPage->next->records;
        }
        return finish;
    }

    QueueIterator BSTObjectArena_begin() const;
};

QueueIterator PagedQueue::BSTObjectArena_begin() const
{
    QueueRecord* position = readCursor;
    QueueRecord* finish = writeCursor;
    const QueueIterator& iterator = position == finish
        ? QueueIterator(EndPosition(finish))
        : QueueIterator(position, firstPage);
    return iterator;
}
}   // namespace f4m_140396250

// @f4 0x1429cb160
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429cb170 {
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
}   // namespace f4m_1429cb170

// @f4 0x1429cb190
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429cb1a0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429cb1a0

// @f4 0x1429cb1a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429cb1b0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_1429cb1b0

// @f4 0x1429cb1b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429cb1c0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429cb1c0

// @f4 0x1429cb1c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429cb1d0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429cb1d0

// @f4 0x1429cb1d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResourc   bsresourcestreamer.h:162
namespace f4m_1429cb1e0 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429cb1e0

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

// @f4 0x1429cb210
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429cb220 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429cb220

// @f4 0x142b68690
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b686a0 {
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
void DestroyNiPtrArray_142b686a0() {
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
}   // namespace f4m_142b686a0

// @f4 0x142b686f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b68700 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142b68700

// @f4 0x142b68700
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b68710 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142b68710

// @f4 0x142b68710
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b68720 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b68720

// @f4 0x142b68720
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSR
namespace f4m_142b68730 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b68730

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
