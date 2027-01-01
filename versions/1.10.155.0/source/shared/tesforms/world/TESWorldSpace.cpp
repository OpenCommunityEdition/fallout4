#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include <string.h>
#include "BaseFormComponent.h"
#include "NiPoint3.h"
#include <stdlib.h>
#include "BSFixedString.h"
#include "BSSimpleList.h"
#include <emmintrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <limits.h>
#include <math.h>
#include "Setting.h"
#include <stddef.h>
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include <windows.h>
#include <xmmintrin.h>

// @f4 0x140490150
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140490160 {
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
}   // namespace f4m_140490160

// @f4 0x1404901a0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1404901b0 {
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
}   // namespace f4m_1404901b0

// @f4 0x140490210
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_140490220 {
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

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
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
}   // namespace f4m_140490220

// @f4 0x140490270
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_140490280 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_140490280;

class Checker_140490280 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_140490280* a_item);  // 20
};

struct Callback_140490280 {
    bool*              result;   // 00
    Checker_140490280* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_140490280* a_item);
};

uint32_t Callback_140490280::lambda_8070c6ed_op_call(void* a_key, Item_140490280* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_140490280

// @f4 0x1404907f0
// TESWorldSpace::InitializeData   tesworldspace.cpp:243
namespace f4m_140490800 {
// addr: 0x140490800

// src: PC_PDB_2019 0x140490800 (stand-in layouts; offsets from PDB)
struct PortalGraphStub_140490800 { virtual void Slot0(); virtual void DeleteThis(); long refCount; void DecRefCount() { uint32_t n = _InterlockedDecrement(&refCount); if (n == 0) DeleteThis(); } }; // src: reasoned
class FormBase_140490800 { public: virtual void Slot0(); char pad[0x18]; };
class TESForm : public FormBase_140490800 { public: bool IsDefaultForm() const; };
class TESTextureStub_140490800 { public: virtual void Slot0(); virtual void Slot1(); virtual void Clear(); char pad[8]; }; // src: reasoned

struct PortalPtr_140490800 {
    static void Reset(PortalGraphStub_140490800*& p) {
        PortalGraphStub_140490800* g = p;
        if (g) {
            p = 0;
            g->DecRefCount();
        }
    }
};
#pragma pack(push,4)
class TESWorldSpace : public TESForm {
public:
    char pad20[0x60];            // 0x20..0x80
    void* pClimate;              // 0x80
    unsigned char cFlags;        // 0x88
    unsigned short sParentUseFlags; // 0x8a
    unsigned char cWorldFlags;   // 0x8c
    char pad8d[0x160 - 0x8d];
    PortalGraphStub_140490800* spPortalGraph; // 0x160
    void* pMultiboundRefMap;     // 0x168
    void* pRefMultiboundMap;     // 0x170
    char pad178[0x188 - 0x178];
    void* pParentWorld;          // 0x188
    void* pLightingTemplate;     // 0x190
    void* pWorldWater;           // 0x198
    void* pLODWater;             // 0x1a0
    float fLODWaterHeight;       // 0x1a8
    char pad1ac[0x1bc - 0x1ac];
    unsigned long long WorldMapOffset; // 0x1bc
    unsigned long long WorldMapOffset2; // 0x1c4
    char pad1cc[4];
    void* pMusicType;            // 0x1d0
    char pad1d8[0x218 - 0x1d8];
    float fDefaultLandHeight;    // 0x218
    float fDefaultWaterHeight;   // 0x21c
    float fDistantLODMult;       // 0x220
    char pad224[4];
    void* pEncounterZone;        // 0x228
    void* pLocation;             // 0x230
    TESTextureStub_140490800 CanopyShadowTexture; // 0x238
    TESTextureStub_140490800 WaterEnvMap;  // 0x248
    char pad258[0x2b8 - 0x258];
    unsigned long long fNorthRotation; // 0x2b8 (float + level data bytes)
    void* pLvlDataCellA;         // 0x2c0

    void ClearSharableData();
    void TESWorldSpace_InitializeData();
    
};
#pragma pack(pop)

void TESWorldSpace::TESWorldSpace_InitializeData()
{
    pParentWorld = 0;
    pEncounterZone = 0;
    pLocation = 0;
    cFlags = 0;
    sParentUseFlags = 0;
    cWorldFlags = 0;
    if (!IsDefaultForm())
        cFlags |= 1;
    pClimate = 0;
    pWorldWater = 0;
    pLODWater = 0;
    fLODWaterHeight = 0;
    WorldMapOffset = 0x3f800000;
    WorldMapOffset2 = 0;
    ClearSharableData();
    pMusicType = 0;
    pLightingTemplate = 0;
    fDefaultLandHeight = -2048.0f;
    fDefaultWaterHeight = 0;
    PortalPtr_140490800::Reset(spPortalGraph);
    pMultiboundRefMap = 0;
    pRefMultiboundMap = 0;
    CanopyShadowTexture.Clear();
    WaterEnvMap.Clear();
    fNorthRotation = 0;
    fDistantLODMult = 1.0f;
    pLvlDataCellA = 0;
}
}   // namespace f4m_140490800

// @f4 0x140490900
// TESWorldSpace::ClearData   tesworldspace.cpp:318
namespace f4m_140490910 {
// src: PC_PDB_2019 0x140490910

extern "C" {
void TESWorldSpace_ClearPortalGraph(void*);
void BSTScatterTableBase_dtor(void*);
void BSTScatterTableBase_dtor_2(void*);
void MemoryManager_UpdateInitState(void*, uint32_t*);
void MemoryManager_Deallocate(void*, void*, bool);
void BSTArrayHeapAllocator_Deallocate(void*);

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
}

static inline void* GetMemMgr() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

struct RefObj {
    virtual void Dtor() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct ScatterHolder1 {
    uint64_t pad0;
    uint64_t table;
    ~ScatterHolder1() {
        BSTScatterTableBase_dtor(&table);
    }
    void operator delete(void* p) {
        MemoryManager_Deallocate(GetMemMgr(), p, false);
    }
};

struct ScatterHolder2 {
    uint64_t pad0;
    uint64_t table;
    ~ScatterHolder2() {
        BSTScatterTableBase_dtor_2(&table);
    }
    void operator delete(void* p) {
        MemoryManager_Deallocate(GetMemMgr(), p, false);
    }
};

struct WorldSpaceLayout {
    uint8_t pad0[0x148];
    struct Arr {
        void* data;
        uint32_t cap;
        uint32_t pad;
        uint32_t size;
        void Release() {
            if (data) {
                BSTArrayHeapAllocator_Deallocate(&data);
                size = 0;
            }
        }
    } arr;
    RefObj* obj160;
    ScatterHolder1* map168;
    ScatterHolder2* map170;
    uint8_t pad178[0x148];
    void* buf2c0;
    void* buf2c8;
};

extern "C" void TESWorldSpace_ClearData(WorldSpaceLayout* self) {
    TESWorldSpace_ClearPortalGraph(self);

    RefObj* p = self->obj160;
    if (p) {
        self->obj160 = 0;
        uint32_t newRefCount = _InterlockedDecrement(&p->refCount);
        if (newRefCount == 0) {
            p->DeleteThis();
        }
    }

    if (self->map168) {
        delete self->map168;
        self->map168 = 0;
    }

    if (self->map170) {
        delete self->map170;
        self->map170 = 0;
    }

    void* b1 = self->buf2c0;
    MemoryManager_Deallocate(GetMemMgr(), b1, false);
    self->buf2c0 = 0;

    void* b2 = self->buf2c8;
    MemoryManager_Deallocate(GetMemMgr(), b2, false);
    self->buf2c8 = 0;

    self->arr.Release();
}
}   // namespace f4m_140490910

// @f4 0x140490a80
// TESWorldSpace::GetFormEditorID   tesworldspace.cpp:772
namespace f4m_140490a90 {
extern "C" {
    extern uint64_t DAT_142c4bb83;
}

struct TargetStruct {
    uint8_t unk00[0x208];
    uint64_t unk208;
};

uint64_t TESWorldSpace_GetFormEditorID(TargetStruct* self) {
    uint64_t rdx = self->unk208;
    uint64_t rax = (uint64_t)&DAT_142c4bb83;

    if (rdx >= 1) {
        rax = rdx;
    }

    return rax;
}
}   // namespace f4m_140490a90

// @f4 0x140490aa0
// TESWorldSpace::SetFormEditorID   tesworldspace.cpp:779
namespace f4m_140490ab0 {
struct BSString
{
    char* data;
    uint16_t length;
    uint16_t capacity;
};

struct TESWorldSpace
{
    unsigned char worldSpaceFields[0x208];
    BSString editorID;

    bool TESWorldSpace_SetFormEditorID(const char* name);
};

extern __declspec(thread) int32_t etMemContextS;
bool BSStringT_Set(BSString* string, const char* text, size_t limit);

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

bool TESWorldSpace::TESWorldSpace_SetFormEditorID(const char* name)
{
    AllocationContextScope context;
    context.Enter(0x62);
    BSStringT_Set(&editorID, name, 0);
    context.Leave();
    return true;
}
}   // namespace f4m_140490ab0

// @f4 0x140491ee0
// TESWorldSpace::FindCellInFile   tesworldspace.cpp:1648
namespace f4m_140491ef0 {
extern "C" {
extern uint32_t DAT_1436d6810;
extern uint32_t DAT_1436d6dc8;
extern uint32_t DAT_1436d6f18;
}

unsigned int PackCellBlockCoordinates(int aiX, int aiY);
unsigned int PackCellSubBlockCoordinates(int aiX, int aiY);

struct FileBlock64 {
    uint64_t Q0;
    uint64_t Q1;
    uint64_t Q2;
    uint64_t Q3;
    uint64_t Q4;
    uint64_t Q5;
    uint64_t Q6;
    uint64_t Q7;
};

struct FORM {
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t iForm;
    uint32_t iVersionControlID1;
    uint16_t sFormVersion;
    uint16_t sVCVersion;
};

struct FORM_GROUP {
    uint32_t form;
    uint32_t iGroupSize;
    uint32_t iLabel;
    uint32_t iGroupType;
    uint32_t iVersionControlID1;
    uint32_t iVersionControlID2;
};

struct EXTERIOR_DATA {
    union {
        struct {
            int32_t iCellX;
            int32_t iCellY;
        };
        uint64_t uiCoordKey;
    };
    uint32_t uiLandHideFlags;
};

class TESFile {
public:
    bool FindForm(TESForm* apForm);
    bool NextGroup();
    void TESRewindChunk();
    bool NextForm(bool abSkipGroup);
    bool SetOffset(unsigned int auiOffset);
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* apData, unsigned int auiMaxSize);
    bool GetMaster() const;

    FileBlock64 Chunk0;
    FileBlock64 Chunk1;
    FileBlock64 Chunk2;
    FileBlock64 Chunk3;
    FileBlock64 Chunk4;
    FileBlock64 Chunk5;
    FileBlock64 Chunk6;
    FileBlock64 Chunk7;
    FileBlock64 Chunk8;
    FileBlock64 Chunk9;
    uint64_t Field280;
    uint64_t Field288;
    uint64_t Field290;
    uint32_t Field298;
    FORM m_currentform;
};

class TESWorldSpace : public TESForm {
public:
    struct OFFSET_DATA {
        uint32_t* pCellFileOffsets;
        uint64_t Field08;
        uint64_t Field10;
        uint64_t Field18;
        uint32_t uiFileOffset;
    };

    bool FindCellInFile(TESFile* apFile, int aiX, int aiY);
    int GetIndexForCellCoord(TESFile* apFile, int aiX, int aiY);

protected:
    OFFSET_DATA* GetOffsetData(TESFile* apFile);
};

// src: PC_PDB_2019 0x140491ef0
bool TESWorldSpace::FindCellInFile(TESFile* apFile, int aiX, int aiY) {
    if (apFile != NULL && apFile->GetMaster()) {
        OFFSET_DATA* pOffsetData = GetOffsetData(apFile);
        if (pOffsetData != NULL && pOffsetData->pCellFileOffsets != NULL) {
            int iIndex = GetIndexForCellCoord(apFile, aiX, aiY);
            if (iIndex != -1) {
                uint32_t uiOffset = pOffsetData->pCellFileOffsets[iIndex];
                if (uiOffset != 0) {
                    apFile->SetOffset(uiOffset + pOffsetData->uiFileOffset);
                    return true;
                }
            }
            return false;
        }
    }

    bool bFound = false;
    uint32_t uiBlock = PackCellBlockCoordinates(aiX, aiY);
    uint32_t uiSubBlock = PackCellSubBlockCoordinates(aiX, aiY);

    if (apFile != NULL && apFile->FindForm(this)) {
        apFile->NextForm(true);
        FORM* pForm = &apFile->m_currentform;
        bool bDone = false;
        while (pForm != NULL && !bDone) {
            if (pForm->form == DAT_1436d6810) {
                FORM_GROUP* pGroup = reinterpret_cast<FORM_GROUP*>(pForm);
                bool bSkip = true;
                bDone = true;
                switch (pGroup->iGroupType) {
                case 1:
                    bSkip = false;
                case 4:
                    if (uiBlock == pGroup->iLabel) {
                        bSkip = false;
                    }
                case 5:
                    if (uiSubBlock == pGroup->iLabel) {
                        bSkip = false;
                    }
                case 6:
                case 8:
                case 9:
                    bDone = false;
                    if (bSkip) {
                        apFile->NextGroup();
                    } else {
                        apFile->NextForm(true);
                    }
                    break;
                }
            } else if (pForm->form == DAT_1436d6dc8) {
                EXTERIOR_DATA coorddata;
                memset(&coorddata, 0, 12);
                if ((pForm->flags & 0x400) != 0) {
                    coorddata.iCellX = 0x7FFFFFFF;
                } else {
                    bool bGotCoord = false;
                    CHUNK_ID eChunk = apFile->GetTESChunk();
                    while (eChunk != static_cast<CHUNK_ID>(0) && !bGotCoord) {
                        if (eChunk == static_cast<CHUNK_ID>(0x434C4358)) {
                            apFile->GetChunkData(&coorddata, 12);
                            bGotCoord = true;
                        }
                        if (!apFile->NextChunk()) {
                            break;
                        }
                        eChunk = apFile->GetTESChunk();
                    }
                }
                if (coorddata.iCellX == aiX && coorddata.iCellY == aiY) {
                    bFound = true;
                    bDone = true;
                    apFile->TESRewindChunk();
                } else {
                    apFile->NextForm(true);
                }
            } else if (pForm->form == DAT_1436d6f18) {
                apFile->NextForm(true);
            } else {
                bDone = true;
            }
        }
    }
    return bFound;
}
}   // namespace f4m_140491ef0

// @f4 0x140492150
// TESWorldSpace::PrefetchCellData   tesworldspace.cpp:5112
namespace f4m_140492160 {
// src: PC_PDB_2019 0x140492160

extern "C" const uint32_t DAT_1436eb230;
extern uint32_t MaskDwordAt334By1(const uint32_t* p);

class BSFile {
public:
    bool Prefetch(uint64_t offset, uint64_t size, uint32_t priority);
};

class TESFile {
public:
    uint8_t unk00[0x50];
    BSFile* pFile; // +0x50

    TESFile* GetThreadSafeFile(uint32_t flags);
};

struct TESFormSourceFiles_140492160 {
    uint64_t unk00;
    uint32_t count; // +0x08
};

class TESForm {
public:
    uint8_t unk00[0x08];
    TESFormSourceFiles_140492160* pSourceFiles; // +0x08

    TESFile* GetFile(int index);
};

class TESWorldSpace : public TESForm {
public:
    struct OFFSET_DATA {
        uint32_t* pCellFileOffsets; // +0x00
        uint32_t* pCellFileSizes;   // +0x08
        uint64_t OffsetMinCoords;   // +0x10
        uint64_t OffsetMaxCoords;   // +0x18
        uint32_t iFileOffset;       // +0x20
    };

protected:
    OFFSET_DATA* GetOffsetData(TESFile* file);
public:
    int GetIndexForCellCoord(TESFile* file, int aiX, int aiY);
    void PrefetchCellData(int aiX, int aiY, uint32_t aPriority);
};

void TESWorldSpace::PrefetchCellData(int aiX, int aiY, uint32_t aPriority)
{
    uint32_t count = pSourceFiles ? pSourceFiles->count : 0;
    for (uint32_t i = 0; i < count; ++i) {
        TESFile* tsFile = GetFile(static_cast<int>(i))->GetThreadSafeFile(0x4000);
        if (!tsFile) {
            continue;
        }
        if (!static_cast<uint8_t>(MaskDwordAt334By1(reinterpret_cast<const uint32_t*>(tsFile)))) {
            continue;
        }
        OFFSET_DATA* od = GetOffsetData(tsFile);
        if (!od || !od->pCellFileOffsets) {
            continue;
        }
        int idx = GetIndexForCellCoord(tsFile, aiX, aiY);
        if (idx == -1) {
            continue;
        }
        uint32_t off = od->pCellFileOffsets[idx];
        if (!off) {
            continue;
        }
        uint32_t sz = od->pCellFileSizes ? od->pCellFileSizes[idx] : DAT_1436eb230;
        tsFile->pFile->Prefetch(off + od->iFileOffset, sz, aPriority);
    }
}
}   // namespace f4m_140492160

// @f4 0x140492260
// TESWorldSpace::GetIndexForCellCoord   tesworldspace.cpp:1271
#pragma push_macro("OFFSET_DATA_140492270")
#pragma push_macro("TESWorldSpace_140492270")
namespace f4m_140492270 {
// addr: 0x140492270
// src: reasoned from PC_PDB_2019 0x140492270

#define TESWorldSpace_140492270 TESWorldSpace
#define OFFSET_DATA_140492270 OFFSET_DATA

class TESFile;

class TESWorldSpace_140492270
{
public:
    // Bounds of the offset data, in world units.
    struct OFFSET_DATA_140492270
    {
        unsigned long long unk00;
        unsigned long long unk08;
        float fMinX;
        float fMinY;
        float fMaxX;
        float fMaxY;
    };

    int TESWorldSpace_GetIndexForCellCoord(TESFile* apFile, int aiX, int aiY);

protected:
    OFFSET_DATA_140492270* GetOffsetData(TESFile* apFile);
};

// Rounds toward negative infinity.
inline float FloorF_140492270(float afValue)
{
    float fTrunc = (float)(int)afValue;
    return afValue - fTrunc >= 0.0f ? fTrunc : fTrunc - 1.0f;
}

// Returns the linear index of cell (aiX, aiY) within the file's offset grid, or -1.
int TESWorldSpace_140492270::TESWorldSpace_GetIndexForCellCoord(TESFile* apFile, int aiX, int aiY)
{
    OFFSET_DATA_140492270* pData = GetOffsetData(apFile);
    if (!pData)
        return -1;

    int iMinX = (int)FloorF_140492270(pData->fMinX) >> 12;
    int iMinY = (int)FloorF_140492270(pData->fMinY) >> 12;
    int iMaxX = (int)FloorF_140492270(pData->fMaxX) >> 12;
    int iMaxY = (int)FloorF_140492270(pData->fMaxY) >> 12;
    if (aiX <= iMaxX && aiX >= iMinX && aiY <= iMaxY && aiY >= iMinY)
        return (iMaxX - iMinX + 1) * (aiY - iMinY) - iMinX + aiX;
    return -1;
}
}   // namespace f4m_140492270
#pragma pop_macro("OFFSET_DATA_140492270")
#pragma pop_macro("TESWorldSpace_140492270")

// @f4 0x140492360
// TESWorldSpace::AdjustCellOffsets   tesworldspace.cpp:1809
namespace f4m_140492370 {
// src: PC_PDB_2019 0x140492370
class TESFile;extern const float DAT_142c48d60;
struct GridOffsets{unsigned*offsets;void*field8;float minX,minY,maxX,maxY;unsigned base;};
inline int Coordinate(float value){float integer=(float)(int)value;return(int)(value-integer>=0.f?integer:integer-1.f)>>12;}
class TESWorldSpace{public:GridOffsets*TESWorldSpace_GetOffsetData(TESFile*);int TESWorldSpace_GetIndexForCellCoord(TESFile*,int,int);void AdjustCellOffsets(TESFile*,int);};
void TESWorldSpace::AdjustCellOffsets(TESFile*apFile,int aiDelta){GridOffsets*grid=TESWorldSpace_GetOffsetData(apFile);if(grid&&grid->offsets&&aiDelta){int startX=Coordinate(grid->minX),startY=Coordinate(grid->minY),endX=Coordinate(grid->maxX),endY=Coordinate(grid->maxY);for(int x=startX;x<=endX;++x){for(int y=startY;y<=endY;++y){int index=TESWorldSpace_GetIndexForCellCoord(apFile,x,y);if(index<0)continue;unsigned offset=grid->offsets[index];if(offset)grid->offsets[index]=offset+aiDelta;}}}}
}   // namespace f4m_140492370

// @f4 0x1404924c0
// TESWorldSpace::FindInFileFast   tesworldspace.cpp:1841
namespace f4m_1404924d0 {
struct FormRecord
{
    unsigned char formState[0x20];
    uint32_t formId;
};

struct LoadedObject
{
    unsigned char loadState[0x2a8];
    uint32_t expectedId;
};

struct ObjectCondition
{
    unsigned char conditionState[0x14];
    uint32_t expectedId;

    bool TESWorldSpace_FindInFileFast(LoadedObject* object);
};

extern uint8_t DAT_1436d6ec0;

FormRecord* TESWorldSpace_GetOffsetData(ObjectCondition* condition, LoadedObject* object);
bool TESFile_GetMaster(LoadedObject* object);
bool TESFile_SetOffset(LoadedObject* object, uint32_t formId);
uint32_t TESFile_GetTESForm(LoadedObject* object);

bool ObjectCondition::TESWorldSpace_FindInFileFast(LoadedObject* object)
{
    const FormRecord* form = TESWorldSpace_GetOffsetData(this, object);
    if (object && TESFile_GetMaster(object) && form && form->formId &&
        TESFile_SetOffset(object, form->formId) && TESFile_GetTESForm(object) == DAT_1436d6ec0 &&
        object->expectedId == expectedId)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_1404924d0

// @f4 0x140492cb0
// TESWorldSpace::FreeLoadedWorldData   tesworldspace.cpp:2109
namespace f4m_140492cc0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* TESWorldSpace_GetSkyCell(void* self);
extern "C" bool TES_IsCellLoaded(void* self, void* ptr, uint32_t flags);
extern "C" void TESDataHandler_UnloadCell(void* self, void* cell);

extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" void* tes_f;
extern "C" void* DAT_1458cf080;

struct Cls_140492cc0 {
    uint8_t unk00[0x2c8];
    void* unk_2c8;
};

extern "C" void TESWorldSpace_FreeLoadedWorldData(Cls_140492cc0* self)
{
    void* rdi = self->unk_2c8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, rdi, false);
    self->unk_2c8 = nullptr;
    void* rbx = TESWorldSpace_GetSkyCell(self);
    if (rbx != nullptr) {
        if (TES_IsCellLoaded(tes_f, rbx, 0)) {
            TESDataHandler_UnloadCell(DAT_1458cf080, rbx);
        }
    }
}
}   // namespace f4m_140492cc0

// @f4 0x140492d50
// TESWorldSpace::FindLandDataInFile   tesworldspace.cpp:2128
namespace f4m_140492d60 {
// src: PC_PDB_2019 0x140492d60 (function name)
// src: PDB 1.10.155 (class, enumeration, member, method and parameter names, bases, layouts and sizes of the
// stand-in types; untouched ranges are gaps named by their offset)

class TESFile;

// src: PDB 1.10.155 (the class template, the used members and their offsets, the size)
template <class TStaticArrayElem>
class BSStaticArray
{
public:
    unsigned int QNumElements() const { return uiNumElements; }

    TStaticArrayElem* pElements;
    unsigned int uiNumElements;
};

// src: PDB 1.10.155 (the class and its base)
class TESFileArray : public BSStaticArray<TESFile*>
{
};

// src: PDB 1.10.155 (the class, the member, GetFileCount with its parameter; the kit's TESFileContainer header
// lacks the method, so this private stand-in carries it)
class TESFileContainer
{
public:
    unsigned int GetFileCount() const { return pArray ? pArray->QNumElements() : 0; }

    const TESFileArray* pArray;
};

// src: PDB 1.10.155 (base, the constructor, the members used at their offsets, the size, 0x20; the kit's TESForm
// header is flag-only and lacks GetFile and GetFileCount, so this private stand-in carries them)
class TESForm : public BaseFormComponent
{
public:
    TESForm();

    TESFile* GetFile(int aiIndex) const;
    unsigned int GetFileCount() { return SourceFiles.GetFileCount(); }

    TESFileContainer SourceFiles;
    unsigned char unknown010[0x10];
};

// src: PDB 1.10.155 (base, virtual slots 7 to 8, the size, 0x10)
class TESFullName : public BaseFormComponent
{
public:
    virtual unsigned int GetFullNameLength() const;
    virtual const char* GetFullName() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();

    unsigned char unknown008[0x8];
};

template <class TStringElem, int TStringSize, template <class, class> class TStringPolicy> class BSStringT;
template <class TMemPolicyElem, class TMemPolicySize> class DynamicMemoryManagementPol;

// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slots 7 to 9, the size, 0x10)
class TESTexture : public BaseFormComponent
{
public:
    TESTexture();

    virtual ~TESTexture();
    virtual unsigned int GetMaxAllowedSize();
    virtual const char* GetAsNormalFile(BSStringT<char, -1, DynamicMemoryManagementPol>& aOutFilename) const;
    virtual const char* GetDefaultPath() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();

    unsigned char unknown008[0x8];
};

// src: PDB 1.10.155 (the members used at their offsets, the constructor, methods GetOffset and
// GetThreadSafeFile with their parameters, the size, 0x3c0)
class TESFile
{
public:
    unsigned int GetOffset() { return m_fileoffset; }
    TESFile* GetThreadSafeFile(unsigned int auiBufferSize);

    unsigned char unknown000[0x2c0];
    unsigned int m_fileoffset;
    unsigned char unknown2c4[0xfc];
};

// src: PDB 1.10.155 (bases, the constructor, the size, 0xf0, gaps named by their offset)
class TESObjectCELL : public TESForm, public TESFullName
{
public:
    TESObjectCELL();

    static bool FindLandDataInFile(TESFile* apFile);

    unsigned char unknown030[0xc0];
};

// src: PDB 1.10.155 (the class, its bases, the members used at their offsets and the size)
class TESWorldSpace : public TESForm, public TESFullName, public TESTexture
{
public:
    // src: PDB 1.10.155 (enumeration, the enumerators)
    enum PARENT_USE_FLAG
    {
        PU_LAND = 0,
        PU_LOD = 1,
        PU_MAP = 2,
        PU_WATER = 3,
        PU_CLIMATE = 4,
        PU_UNUSED = 5,
        PU_SKYCELL = 6,
        PU_COUNT = 7
    };

    TESWorldSpace();

    bool FindCellInFile(TESFile* apFile, int aiX, int aiY);
    bool FindLandDataInFile(int aiX, int aiY, TESFile*& apOutFile, unsigned int& aiOutOffset);
    bool GetParentUseFlag(PARENT_USE_FLAG aeFlag) const;
    TESWorldSpace* GetParentWorld(PARENT_USE_FLAG aeFlags) const
    {
        if (pParentWorld && (unsigned int)aeFlags <= PU_SKYCELL &&
            (sParentUseFlags & static_cast<unsigned char>(1 << aeFlags)) == 0)
            return 0;
        return pParentWorld;
    }

    unsigned char unknown040[0x4a];
    unsigned short sParentUseFlags;
    unsigned char unknown08c[0xfc];
    TESWorldSpace* pParentWorld;
    unsigned char unknown190[0x140];
};

bool TESWorldSpace::FindLandDataInFile(int aiX, int aiY, TESFile*& apOutFile, unsigned int& aiOutOffset)
{
    apOutFile = 0;
    aiOutOffset = 0;

    bool bFound = false; // Q14: carried result flag, kept for the bytes (the PDB lists no such local); 295 B with it, 249 B with direct returns (does not match)
    if (!GetParentWorld(PU_LAND))
    {
        unsigned int uiFileCount = GetFileCount();
        if (uiFileCount != 0)
        {
            for (int iIndex = static_cast<int>(uiFileCount) - 1; iIndex >= 0; --iIndex)
            {
                TESFile* pThreadSafeFile = GetFile(iIndex)->GetThreadSafeFile(0x4000);
                if (pThreadSafeFile && FindCellInFile(pThreadSafeFile, aiX, aiY) &&
                    TESObjectCELL::FindLandDataInFile(pThreadSafeFile))
                {
                    apOutFile = pThreadSafeFile;
                    aiOutOffset = pThreadSafeFile->GetOffset();
                    bFound = true;
                    break;
                }
            }
        }
    }
    else
    {
        bFound = GetParentWorld(PU_LAND)->FindLandDataInFile(aiX, aiY, apOutFile, aiOutOffset);
    }
    return bFound;
}
}   // namespace f4m_140492d60

// @f4 0x140492f60
// TESWorldSpace::IsCoordValidForFixedWorld   tesworldspace.cpp:2169
namespace f4m_140492f70 {
extern const float DAT_142c48d60;   // the floor's step of one (a shared float constant)
extern int32_t DAT_1436d9b50;       // the fixed world's size in cells (its name is not known)

// src: PC_PDB_2019 (layout)
class TESWorldSpace : public TESForm {
public:
    struct ShortPoint {
        short x;
        short y;
    };

    bool IsCoordValidForFixedWorld(const NiPoint3& arCoord) const;

    void* pFullNameVtable;          // 0x20 TESFullName
    const char* pFullName;          // 0x28
    void* pTextureVtable;           // 0x30 TESTexture
    const char* pTextureName;       // 0x38
    void* CellMap[6];               // 0x40 BSTHashMap<int, TESObjectCELL*>
    void* pPersistentCell;          // 0x70
    void* pTerrainManager;          // 0x78
    void* pClimate;                 // 0x80
    unsigned char cFlags;           // 0x88
    unsigned short sParentUseFlags; // 0x8a
    unsigned char cWorldFlags;      // 0x8c
    ShortPoint FixedCenter;         // 0x8e
};

// Rounds down to a whole number.
inline float FloorFloat(float afValue)
{
    float fResult = (float)(int)afValue;
    if (afValue - fResult >= 0.0f)
        return fResult;
    return fResult - DAT_142c48d60;
}

// src: PC_PDB_2019 0x140492f70
bool TESWorldSpace::IsCoordValidForFixedWorld(const NiPoint3& arCoord) const
{
    bool bValid = true;
    if (cFlags & 0x40) {
        const int iCellX = (int)FloorFloat(arCoord.x) >> 12;
        const int iCellY = (int)FloorFloat(arCoord.y) >> 12;
        const int iHalfGrid = DAT_1436d9b50 >> 1;
        bValid = abs(iCellX - FixedCenter.x) <= iHalfGrid && abs(iCellY - FixedCenter.y) <= iHalfGrid;
    }
    return bValid;
}
}   // namespace f4m_140492f70

// @f4 0x140493010
// TESWorldSpace::GetClimate   tesworldspace.cpp:2187
namespace f4m_140493020 {
// src: PC_PDB_2019 0x140493020
// Returns this world's climate, or walks parent worldspaces that inherit climate.

class TESClimate;

// Q5: private type the shared headers lack; field offsets from the PDB.
class TESWorldSpace {
public:
	enum PARENT_USE_FLAG {
		PU_LAND = 0,
		PU_LOD = 1,
		PU_MAP = 2,
		PU_WATER = 3,
		PU_CLIMATE = 4,
		PU_IMAGESPACE = 5
	};

	TESClimate* GetClimate() const;

	TESWorldSpace* GetParentWorld(PARENT_USE_FLAG aeFlags) const;

private:
	uint8_t _pad0[0x80];
	TESClimate* pClimate;
	unsigned char cFlags;
	uint8_t _pad1;
	unsigned short sParentUseFlags;
	uint8_t _pad2[0x188 - 0x8c];
	TESWorldSpace* pParentWorld;
};

inline TESWorldSpace* TESWorldSpace::GetParentWorld(PARENT_USE_FLAG aeFlags) const
{
	if (pParentWorld && !(sParentUseFlags & static_cast<unsigned short>(1 << aeFlags))) {
		return nullptr;
	}
	return pParentWorld;
}

TESClimate* TESWorldSpace::GetClimate() const
{
	if (GetParentWorld(PU_CLIMATE)) {
		return GetParentWorld(PU_CLIMATE)->GetClimate();
	}
	return pClimate;
}
}   // namespace f4m_140493020

// @f4 0x140493050
// TESWorldSpace::SetClimate   tesworldspace.cpp:2198
namespace f4m_140493060 {
struct Obj {
    char m_pad_0x0[0x80];
    void* m_value;
};

void TESWorldSpace_SetClimate(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_140493060

// @f4 0x140493150
// TESWorldSpace::CantTravelFrom   tesworldspace.cpp:2389
namespace f4m_140493160 {
struct Flags
{
	char pad00[0x88];
	unsigned char ucLow : 1;
	unsigned char ucField : 1;
};

bool TESWorldSpace_CantTravelFrom(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_140493160

// @f4 0x140493170
// TESWorldSpace::SetCantTravelFrom   tesworldspace.cpp:2399
namespace f4m_140493180 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt88Mask2(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[136] |= 0x2;
    } else {
        fields[136] &= ~0x2;
    }
}
}   // namespace f4m_140493180

// @f4 0x140493190
// TESWorldSpace::GetCantWaitHere   tesworldspace.cpp:2431
namespace f4m_1404931a0 {
// src: RTTI
class TESWorldSpace {
public:
    bool GetCantWaitHere();

    uint8_t pad00[0x10];
    uint32_t flags;
};

// Bit 19 of the flags at +0x10.  src: modding community (Buffout 4 PDB)
bool TESWorldSpace::GetCantWaitHere()
{
    return ((flags >> 19) & 1) ? true : false;
}
}   // namespace f4m_1404931a0

// @f4 0x1404931a0
// TESWorldSpace::SetCantWaitHere   tesworldspace.cpp:2442
namespace f4m_1404931b0 {
extern "C" void TESWorldSpace_SetCantWaitHere(void* rcx, uint8_t r8)
{
    uint32_t* target = (uint32_t*)((uint8_t*)rcx + 0x10);

    if (r8 != 0)
    {
        *target |= 0x80000;
    }
    else
    {
        *target &= 0xfff7ffff;
    }
}
}   // namespace f4m_1404931b0

// @f4 0x1404931c0
// TESWorldSpace::PlayerFollowersCantWarpHere   tesworldspace.cpp:2410
namespace f4m_1404931d0 {
struct Object_1404931d0
{
    bool TESWorldSpace_PlayerFollowersCantWarpHere() const;

    uint8_t unk00[0x8C];
    bool flag : 1; // 0x8C, bit 0
};

// Whether flag bit 0 is set.
bool Object_1404931d0::TESWorldSpace_PlayerFollowersCantWarpHere() const
{
    return flag;
}
}   // namespace f4m_1404931d0

// @f4 0x1404931d0
// TESWorldSpace::SetPlayerFollowersCantWarpHere   tesworldspace.cpp:2420
namespace f4m_1404931e0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt8CMask1(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[140] |= 0x1;
    } else {
        fields[140] &= ~0x1;
    }
}
}   // namespace f4m_1404931e0

// @f4 0x1404931f0
// TESWorldSpace::GetHasBorderRegion   tesworldspace.cpp:2449
namespace f4m_140493200 {
struct Flags
{
	char pad00[0x88];
	unsigned char ucLow : 2;
	unsigned char ucField : 1;
};

bool TESWorldSpace_GetHasBorderRegion(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_140493200

// @f4 0x140493210
// TESWorldSpace::SetHasBorderRegion   tesworldspace.cpp:2459
namespace f4m_140493220 {
void TESWorldSpace_SetHasBorderRegion(void* worldSpace, bool enabled)
{
    char* record = static_cast<char*>(worldSpace);
    uint8_t& flags = *reinterpret_cast<uint8_t*>(record + 0x88);
    if (enabled)
        flags |= 4;
    else
        flags &= ~4;
}
}   // namespace f4m_140493220

// @f4 0x140493230
// TESWorldSpace::GetBorderRegion   tesworldspace.cpp:2471
namespace f4m_140493240 {
// src: PC_PDB_2019 0x140493240

// Types this unit uses that the shared headers do not declare yet (standards Q5 debt).
struct TESObjectCELL;
struct BGSTerrainManager;
struct TESClimate;
struct TESRegionDataList;
struct TESRegionPointList;
struct TESWeather;

// TESFullName and TESTexture: the base classes of TESWorldSpace between offsets 32 and 64.
// Their contents are not touched by this unit, so only their sizes are modelled.
struct TESFullName {
    void* unk00;
    void* unk08;
};

struct TESTexture {
    void* unk00;
    void* unk08;
};

// NiColor: an RGB triple.
struct NiColor {
    float red;
    float green;
    float blue;
};

// The form-state bits of TESForm::flags, read one at a time.
struct TESFormFlagBits {
    unsigned int bit0 : 5;
    unsigned int bit5 : 1;
    unsigned int bit6 : 1;
    unsigned int bit7 : 25;
};

// TESForm: the base of every plugin form.
class TESForm {
public:
    void* vtbl;
    void* pStatic;
    union {
        unsigned int flags;
        TESFormFlagBits flagBits;
    };
    unsigned char formFlags;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned int formID;
    unsigned int referenceID;
};

class TESWorldSpace;

// TESRegion: one climate/land region of a world space.  src: PC_PDB_2019 0x140493240
class TESRegion : public TESForm {
public:
    TESRegionDataList* pDataList;
    BSSimpleList<TESRegionPointList*>* pPointLists;
    TESWorldSpace* pWorldSpace;
    TESWeather* pCurrentWeather;
    NiColor EmittanceColor;
    float LODDistanceModifier;
    float OcclusionAccuracy;
};

// A node of the registry's border-region list. The list links through pData, so a node's pNext
// points at the pData member of the following node.
struct BorderRegionNode {
    void* unk00;
    TESRegion* pData;
    BorderRegionNode* pNext;
};

// TESDataHandler: the plugin form registry singleton. Only the head of the border-region list is
// modelled here; it sits at offset 0xF50 in the original layout.
struct TESDataHandlerLayout {
    char data[0xF50];
};

class TESDataHandler {
public:
    TESDataHandlerLayout unk000;
    BorderRegionNode* pBorderRegionList;
};

extern TESDataHandler* DAT_1458cf080;

// TESWorldSpace: a world, its cells and its climate.  src: PC_PDB_2019 0x140493240
class TESWorldSpace : public TESForm {
public:
    TESFullName fullName;
    TESTexture texture;
    // CellMap (BSTHashMap<int, TESObjectCELL*, BSTDefaultScatterTable>, 48 bytes): internals not modelled.
    void* CellMap_a;
    void* CellMap_b;
    void* CellMap_c;
    void* CellMap_d;
    void* CellMap_e;
    void* CellMap_f;
    TESObjectCELL* pPersistentCell;
    BGSTerrainManager* pTerrainManager;
    TESClimate* pClimate;
    unsigned char cFlags;

    TESRegion* GetBorderRegion(bool abForceCheck) const;
};

TESRegion* TESWorldSpace::GetBorderRegion(bool abForceCheck) const {
    TESRegion* pRegion = NULL;
    if (((cFlags & 4) != 0) || abForceCheck) {
        BorderRegionNode* pNode = DAT_1458cf080->pBorderRegionList;
        while (pNode != NULL) {
            TESRegion* pCandidate = pNode->pData;
            if (pCandidate == NULL) {
                break;
            }
            pNode = (pNode->pNext != NULL) ? reinterpret_cast<BorderRegionNode*>(reinterpret_cast<char*>(pNode->pNext) - offsetof(BorderRegionNode, pData)) : NULL;
            const unsigned int& uiFlags = pCandidate->flags;
            pRegion = (static_cast<unsigned char>((uiFlags >> 6) & 1) != 0 && static_cast<unsigned char>((uiFlags >> 5) & 1) == 0 && pCandidate->pWorldSpace == this) ? pCandidate : pRegion;
            if (pRegion == NULL) {
                continue;
            }
            break;
        }
    }
    return pRegion;
}
}   // namespace f4m_140493240

// @f4 0x1404932a0
// TESWorldSpace::GetNoLODWater   tesworldspace.cpp:2492
namespace f4m_1404932b0 {
struct Flags
{
	char pad00[0x88];
	unsigned char ucLow : 3;
	unsigned char ucField : 1;
};

bool TESWorldSpace_GetNoLODWater(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_1404932b0

// @f4 0x1404932c0
// TESWorldSpace::SetNoLODWater   tesworldspace.cpp:2502
namespace f4m_1404932d0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt88Mask8(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[136] |= 0x8;
    } else {
        fields[136] &= ~0x8;
    }
}
}   // namespace f4m_1404932d0

// @f4 0x1404932e0
// TESWorldSpace::GetNoLand   tesworldspace.cpp:2512
namespace f4m_1404932f0 {
// An object with packed flags at +0x88.  src: reasoned name
struct Flags {
    char unknown000[0x88];
    uint8_t bits;

    uint32_t TESWorldSpace_GetNoLand() const;
};

// The 1-bit field at bit 4.
uint32_t Flags::TESWorldSpace_GetNoLand() const
{
    return (bits >> 4) & 1;
}
}   // namespace f4m_1404932f0

// @f4 0x140493300
// TESWorldSpace::SetNoLand   tesworldspace.cpp:2519
namespace f4m_140493310 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt88Mask10(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[136] |= 0x10;
    } else {
        fields[136] &= ~0x10;
    }
}
}   // namespace f4m_140493310

// @f4 0x140493320
// TESWorldSpace::GetNoSky   tesworldspace.cpp:2529
namespace f4m_140493330 {
// An object with packed flags at +0x88.  src: reasoned name
struct Flags {
    char unknown000[0x88];
    uint8_t bits;

    uint32_t TESWorldSpace_GetNoSky() const;
};

// The 1-bit field at bit 5.
uint32_t Flags::TESWorldSpace_GetNoSky() const
{
    return (bits >> 5) & 1;
}
}   // namespace f4m_140493330

// @f4 0x140493340
// TESWorldSpace::SetNoSky   tesworldspace.cpp:2536
namespace f4m_140493350 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt88Mask20(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[136] |= 0x20;
    } else {
        fields[136] &= ~0x20;
    }
}
}   // namespace f4m_140493350

// @f4 0x140493360
// TESWorldSpace::GetNoGrass   tesworldspace.cpp:2546
namespace f4m_140493370 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t ShiftRightByteAt88By7(const uint8_t* fields) {
    return static_cast<uint32_t>(fields[136]) >> 0x7;
}
}   // namespace f4m_140493370

// @f4 0x140493380
// TESWorldSpace::SetNoGrass   tesworldspace.cpp:2553
namespace f4m_140493390 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt88Mask80(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[136] |= 0x80;
    } else {
        fields[136] &= ~0x80;
    }
}
}   // namespace f4m_140493390

// @f4 0x1404933a0
// TESWorldSpace::GetDefaultLandHeight   tesworldspace.cpp:2286
namespace f4m_1404933b0 {
// src: PC_PDB_2019 0x1404933b0

class TESWorldSpace
{
    enum PARENT_USE_FLAG
    {
        PU_LAND,
        PU_LOD,
        PU_MAP,
        PU_WATER,
        PU_CLIMATE,
        PU_UNUSED,
        PU_SKYCELL,
        PU_COUNT
    };

    char pad0[0x8a];
    unsigned short sParentUseFlags;
    char pad8c[0x188 - 0x8c];
    TESWorldSpace* pParentWorld;
    char pad190[0x218 - 0x190];
    float fDefaultLandHeight;
    float fDefaultWaterHeight;

    bool GetParentUseFlag(PARENT_USE_FLAG aeFlag) const
    {
        if (static_cast<unsigned int>(aeFlag) < PU_COUNT)
            return (sParentUseFlags & (1 << aeFlag)) != 0;
        return true;
    }

    TESWorldSpace* GetParentWorld(PARENT_USE_FLAG aeFlags) const
    {
        if (pParentWorld)
        {
            if (!GetParentUseFlag(aeFlags))
                return nullptr;
        }
        return pParentWorld;
    }

public:
    float GetDefaultLandHeight();
};

float TESWorldSpace::GetDefaultLandHeight()
{
    if (GetParentWorld(PU_LAND))
        return GetParentWorld(PU_LAND)->GetDefaultLandHeight();
    return fDefaultLandHeight;
}
}   // namespace f4m_1404933b0

// @f4 0x1404933e0
// TESWorldSpace::SetDefaultLandHeight   tesworldspace.cpp:2297
namespace f4m_1404933f0 {
void TESWorldSpace_SetDefaultLandHeight(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x218) = value;
}
}   // namespace f4m_1404933f0

// @f4 0x1404933f0
// TESWorldSpace::GetDefaultWaterHeight   tesworldspace.cpp:2304
namespace f4m_140493400 {
// src: PC_PDB_2019 0x140493400

class TESWorldSpace
{
    enum PARENT_USE_FLAG
    {
        PU_LAND,
        PU_LOD,
        PU_MAP,
        PU_WATER,
        PU_CLIMATE,
        PU_UNUSED,
        PU_SKYCELL,
        PU_COUNT
    };

    char pad0[0x8a];
    unsigned short sParentUseFlags;
    char pad8c[0x188 - 0x8c];
    TESWorldSpace* pParentWorld;
    char pad190[0x218 - 0x190];
    float fDefaultLandHeight;
    float fDefaultWaterHeight;

    bool GetParentUseFlag(PARENT_USE_FLAG aeFlag) const
    {
        if (static_cast<unsigned int>(aeFlag) < PU_COUNT)
            return (sParentUseFlags & (1 << aeFlag)) != 0;
        return true;
    }

    TESWorldSpace* GetParentWorld(PARENT_USE_FLAG aeFlags) const
    {
        if (pParentWorld)
        {
            if (!GetParentUseFlag(aeFlags))
                return nullptr;
        }
        return pParentWorld;
    }

public:
    float GetDefaultWaterHeight();
};

float TESWorldSpace::GetDefaultWaterHeight()
{
    if (GetParentWorld(PU_LAND))
        return GetParentWorld(PU_LAND)->GetDefaultWaterHeight();
    return fDefaultWaterHeight;
}
}   // namespace f4m_140493400

// @f4 0x140493430
// TESWorldSpace::SetDefaultWaterHeight   tesworldspace.cpp:2315
namespace f4m_140493440 {
void TESWorldSpace_SetDefaultWaterHeight(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x21c) = value;
}
}   // namespace f4m_140493440

// @f4 0x140493440
// TESWorldSpace::GetEncounterZone   tesworldspace.cpp:2322
namespace f4m_140493450 {
extern void *TESWorldSpace_GetLocation(void *object);
extern void *BGSLocation_GetEncounterZone(void *source, bool create);
// src: reasoned — uses cached data or requests a creatable fallback from the
// object.
void *ResolveCachedOrCreatedData(void *object) {
  void *cached =
      *reinterpret_cast<void **>(static_cast<uint8_t *>(object) + 0x228);
  if (!cached) {
    void *source = TESWorldSpace_GetLocation(object);
    if (source)
      return BGSLocation_GetEncounterZone(source, true);
  }
  return cached;
}
}   // namespace f4m_140493450

// @f4 0x140493480
// TESWorldSpace::GetWaterHeight   tesworldspace.cpp:2270
namespace f4m_140493490 {
extern "C" void BSSpinLock_Lock(BSSpinLock* self, uint32_t a);
extern "C" void* TESWorldSpace_GetCellFromWorldCoord(void* self, void* a);
extern "C" bool TESObjectCELL_GetWaterHeight(void* self, void* a, void* b, uint32_t c);
extern "C" BSSpinLock DAT_1459d97d8;
extern "C" volatile long DAT_1459d97dc;

extern "C" bool TESWorldSpace_GetWaterHeight(void* self, void* a, void* b)
{
    BSSpinLock_Lock(&DAT_1459d97d8, 0);
    bool result = false;
    void* found = TESWorldSpace_GetCellFromWorldCoord(self, a);
    if (found != nullptr) {
        result = TESObjectCELL_GetWaterHeight(found, a, b, 0);
    }
    long val = DAT_1459d97dc;
    long next = val - 1;
    if (next == 0) {
        DAT_1459d97d8.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_1459d97dc, 0, val);
    } else {
        _InterlockedDecrement(&DAT_1459d97dc);
    }
    return result;
}
}   // namespace f4m_140493490

// @f4 0x140493590
// TESWorldSpace::GetParentWorld   tesworldspace.cpp:2599
namespace f4m_1404935a0 {
struct Object
{
    uint8_t unknown000[0x8a];
    uint8_t unknown08a;
    uint8_t unknown08b[0xfd];
    void* unknown188;
};

void* TESWorldSpace_GetParentWorld(Object* object, uint32_t index)
{
    void* result = object->unknown188;
    if (result != nullptr && index <= 6) {
        uint8_t mask = 1 << index;
        if ((object->unknown08a & mask) == 0)
            return nullptr;
    }
    return result;
}
}   // namespace f4m_1404935a0

// @f4 0x1404935d0
// TESWorldSpace::GetParentWorldSimple   tesworldspace.cpp:2612
namespace f4m_1404935e0 {
struct Obj {
    char m_pad_0x0[0x188];
    void* m_value;
};

void* TESWorldSpace_GetParentWorldSimple(Obj* self) { return self->m_value; }
}   // namespace f4m_1404935e0

// @f4 0x1404935e0
// TESWorldSpace::SetParentWorld   tesworldspace.cpp:2619
namespace f4m_1404935f0 {
struct TargetStruct
{
    uint8_t unk00[0x8a];
    uint16_t unk8a;
    uint8_t unk8c[0x188 - 0x8c];
    void* unk188;
};

extern "C" void TESWorldSpace_SetParentWorld(TargetStruct* self, void* value)
{
    self->unk188 = value;

    if (value == nullptr)
    {
        self->unk8a = 0;
    }
}
}   // namespace f4m_1404935f0

// @f4 0x140493600
// TESWorldSpace::GetWorldMapData   tesworldspace.cpp:2629
namespace f4m_140493610 {
// src: PC_PDB_2019 0x140493610
// Returns this world's map data, or walks parent worldspaces that inherit map data.

struct WORLD_MAP_DATA {
	uint8_t _opaque[16];
};

// Q5: private type the shared headers lack; field offsets from the PDB.
class TESWorldSpace {
public:
	enum PARENT_USE_FLAG {
		PU_LAND = 0,
		PU_LOD = 1,
		PU_MAP = 2,
		PU_WATER = 3,
		PU_CLIMATE = 4,
		PU_IMAGESPACE = 5
	};

	WORLD_MAP_DATA* GetWorldMapData();

	TESWorldSpace* GetParentWorld(PARENT_USE_FLAG aeFlags);

private:
	uint8_t _pad0[0x8a];
	unsigned short sParentUseFlags;
	uint8_t _pad1[0x188 - 0x8c];
	TESWorldSpace* pParentWorld;
	uint8_t _pad2[0x1ac - 0x190];
	WORLD_MAP_DATA WorldMapData;
};

inline TESWorldSpace* TESWorldSpace::GetParentWorld(PARENT_USE_FLAG aeFlags)
{
	if (pParentWorld && !(sParentUseFlags & static_cast<unsigned short>(1 << aeFlags))) {
		return nullptr;
	}
	return pParentWorld;
}

WORLD_MAP_DATA* TESWorldSpace::GetWorldMapData()
{
	if (GetParentWorld(PU_MAP)) {
		return GetParentWorld(PU_MAP)->GetWorldMapData();
	}
	return &WorldMapData;
}
}   // namespace f4m_140493610

// @f4 0x140493680
// TESWorldSpace::GetWorldMapTextureName   tesworldspace.cpp:2646
namespace f4m_140493690 {
// src: PC_PDB_2019 0x140493690
// Returns the world-map texture name, using the parent when map data is inherited.

// Q5: private types the shared headers lack.
class TESWorldSpace {
public:
	enum PARENT_USE_FLAG {
		PU_LAND = 0,
		PU_LOD = 1,
		PU_MAP = 2,
		PU_WATER = 3,
		PU_CLIMATE = 4,
		PU_IMAGESPACE = 5
	};

	const char* GetWorldMapTextureName();

	TESWorldSpace* GetParentWorld(PARENT_USE_FLAG aeFlags);

private:
	uint8_t _pad0[0x38];
	BSFixedString mapTextureName;
	uint8_t _pad1[0x8a - 0x40];
	unsigned short sParentUseFlags;
	uint8_t _pad2[0x188 - 0x8c];
	TESWorldSpace* pParentWorld;
};

inline TESWorldSpace* TESWorldSpace::GetParentWorld(PARENT_USE_FLAG aeFlags)
{
	if (pParentWorld && !(sParentUseFlags & static_cast<unsigned short>(1 << aeFlags))) {
		return nullptr;
	}
	return pParentWorld;
}

const char* TESWorldSpace::GetWorldMapTextureName()
{
	if (GetParentWorld(PU_MAP)) {
		return GetParentWorld(PU_MAP)->mapTextureName.QString();
	}
	return mapTextureName.QString();
}
}   // namespace f4m_140493690

// @f4 0x140493880
// TESWorldSpace::GetLocation   tesworldspace.cpp:2204
namespace f4m_140493890 {
class TESFile;
class BGSLocation;

class TESForm {
public:
    uint8_t pad00[0x10];
    uint32_t uiFormFlags;
    uint8_t pad14[0x0C];

    bool GetInitialized() const {
        return (uiFormFlags & 8) != 0;
    }

    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(unsigned int& auiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class BGSEncounterZone : public TESForm {
public:
    uint8_t pad20[0x08];
    BGSLocation* pLocation;
};

extern BGSEncounterZone* BGSEncounterZone_pNoZone;

class TESWorldSpace : public TESForm {
public:
    uint8_t pad20[0x208];
    BGSEncounterZone* pEncounterZone;
    BGSLocation* pLocation;

    BGSLocation* GetLocation() const;
};

// src: PC_PDB_2019 0x140493890
BGSLocation* TESWorldSpace::GetLocation() const {
    BGSLocation* pLoc = pLocation;
    if (!pLoc && pEncounterZone) {
        BGSEncounterZone* pZone = pEncounterZone;
        if (!GetInitialized()) {
            unsigned int uitempint = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(pZone));
            TESForm::AddCompileIndex(uitempint, const_cast<TESWorldSpace*>(this)->GetFile(-1));
            pZone = static_cast<BGSEncounterZone*>(TESForm::GetFormByNumericID(uitempint));
        }
        if (pZone && pZone != BGSEncounterZone_pNoZone) {
            return pZone->pLocation;
        }
    }
    return pLoc;
}
}   // namespace f4m_140493890

// @f4 0x140493900
// TESWorldSpace::GetWaterType   tesworldspace.cpp:2226
namespace f4m_140493910 {
// src: PC_PDB_2019 0x140493910
// Returns this world's water type, walking parents that inherit water, else a default.

class TESWaterForm;

extern TESWaterForm* g_1459d9690;

// Q5: private type the shared headers lack; field offsets from the PDB.
class TESWorldSpace {
public:
	enum PARENT_USE_FLAG {
		PU_LAND = 0,
		PU_LOD = 1,
		PU_MAP = 2,
		PU_WATER = 3,
		PU_CLIMATE = 4,
		PU_IMAGESPACE = 5
	};

	TESWaterForm* GetWaterType() const;

	TESWorldSpace* GetParentWorld(PARENT_USE_FLAG aeFlags) const;

private:
	uint8_t _pad0[0x8a];
	unsigned short sParentUseFlags;
	uint8_t _pad1[0x188 - 0x8c];
	TESWorldSpace* pParentWorld;
	uint8_t _pad2[0x198 - 0x190];
	TESWaterForm* pWorldWater;
};

inline TESWorldSpace* TESWorldSpace::GetParentWorld(PARENT_USE_FLAG aeFlags) const
{
	if (pParentWorld && !(sParentUseFlags & static_cast<unsigned short>(1 << aeFlags))) {
		return nullptr;
	}
	return pParentWorld;
}

TESWaterForm* TESWorldSpace::GetWaterType() const
{
	if (GetParentWorld(PU_WATER)) {
		return GetParentWorld(PU_WATER)->GetWaterType();
	}
	if (pWorldWater) {
		return pWorldWater;
	}
	return g_1459d9690;
}
}   // namespace f4m_140493910

// @f4 0x140493950
// TESWorldSpace::SetWaterType   tesworldspace.cpp:2240
namespace f4m_140493960 {
struct Obj {
    char m_pad_0x0[0x198];
    void* m_value;
};

void TESWorldSpace_SetWaterType(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_140493960

// @f4 0x140493960
// TESWorldSpace::GetLODWaterType   tesworldspace.cpp:2247
namespace f4m_140493970 {
// src: PC_PDB_2019 0x140493970
// Returns this world's LOD water type, walking parents that inherit LOD water, else a default.

class TESWaterForm;

extern TESWaterForm* g_1459d9690;

// Q5: private type the shared headers lack; field offsets from the PDB.
class TESWorldSpace {
public:
	enum PARENT_USE_FLAG {
		PU_LAND = 0,
		PU_LOD = 1,
		PU_MAP = 2,
		PU_WATER = 3,
		PU_CLIMATE = 4,
		PU_IMAGESPACE = 5
	};

	TESWaterForm* GetLODWaterType() const;

	TESWorldSpace* GetParentWorld(PARENT_USE_FLAG aeFlags) const;

private:
	uint8_t _pad0[0x8a];
	unsigned short sParentUseFlags;
	uint8_t _pad1[0x188 - 0x8c];
	TESWorldSpace* pParentWorld;
	uint8_t _pad2[0x1a0 - 0x190];
	TESWaterForm* pLODWater;
};

inline TESWorldSpace* TESWorldSpace::GetParentWorld(PARENT_USE_FLAG aeFlags) const
{
	if (pParentWorld && !(sParentUseFlags & static_cast<unsigned short>(1 << aeFlags))) {
		return nullptr;
	}
	return pParentWorld;
}

TESWaterForm* TESWorldSpace::GetLODWaterType() const
{
	if (GetParentWorld(PU_LOD)) {
		return GetParentWorld(PU_LOD)->GetLODWaterType();
	}
	if (pLODWater) {
		return pLODWater;
	}
	return g_1459d9690;
}
}   // namespace f4m_140493970

// @f4 0x1404939b0
// TESWorldSpace::SetLODWaterType   tesworldspace.cpp:2261
namespace f4m_1404939c0 {
struct Obj {
    char m_pad_0x0[0x1a0];
    void* m_value;
};

void TESWorldSpace_SetLODWaterType(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1404939c0

// @f4 0x1404939c0
// TESWorldSpace::GetMusicType   tesworldspace.cpp:2337
namespace f4m_1404939d0 {
struct Obj {
    char m_pad_0x0[0x1d0];
    void* m_value;
};

void* TESWorldSpace_GetMusicType(Obj* self) { return self->m_value; }
}   // namespace f4m_1404939d0

// @f4 0x1404939d0
// TESWorldSpace::SetMusicType   tesworldspace.cpp:2344
namespace f4m_1404939e0 {
struct Obj {
    char m_pad_0x0[0x1d0];
    void* m_value;
};

void TESWorldSpace_SetMusicType(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1404939e0

// @f4 0x140493d70
// TESWorldSpace::GetKeyForWorldCoord   tesworldspace.cpp:2993
namespace f4m_140493d80 {
struct Point2
{
    float x;
    float y;
};

inline float Floor(float value)
{
    float result = static_cast<float>(static_cast<int>(value));
    return value - result >= 0.0f ? result : result - 1.0f;
}

// Packs the 4096-unit cell coordinates of a point into one key: x in the high half, y in the low half.
uint32_t TESWorldSpace_GetKeyForWorldCoord(const Point2& point)
{
    int cellX = static_cast<int>(Floor(point.x)) >> 12;
    int cellY = static_cast<int>(Floor(point.y)) >> 12;
    return (cellX << 16) | static_cast<uint16_t>(cellY);
}
}   // namespace f4m_140493d80

// @f4 0x140493de0
// TESWorldSpace::GetCellFromWorldCoord   tesworldspace.cpp:3003
namespace f4m_140493df0 {
extern "C" int TESWorldSpace_GetCellFromKey(void* a1, int a2);

// TESWorldSpace_GetCellFromWorldCoord: packs a world X/Z position into a signed 16.16 grid cell key
// and hands it to the cell lookup; positions outside the key range are rejected.
int TESWorldSpace_GetCellFromWorldCoord(void* a1, const float* pos)
{
    float x = pos[0];
    float tx = (float)(int)x;
    float fracX = x - tx;
    if (!(fracX >= 0.0f))
        tx -= 1.0f;
    int cellX = (int)tx >> 12;

    float z = pos[1];
    float tz = (float)(int)z;
    float fracZ = z - tz;
    if (!(fracZ >= 0.0f))
        tz -= 1.0f;
    int cellZ = (int)tz >> 12;

    if (cellX > 32767 || cellZ > 32767 || cellX < -32768 || cellZ < -32768)
        return 0;

    int packed = ((short)cellX << 16) | (unsigned short)cellZ;
    return TESWorldSpace_GetCellFromKey(a1, packed);
}
}   // namespace f4m_140493df0

// @f4 0x140493e70
// TESWorldSpace::GetCellByIndex   tesworldspace.cpp:3935
namespace f4m_140493e80 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

class TESForm
{
public:
    virtual ~TESForm();
    char cFormData[0x18];
};
class TESFullName
{
public:
    virtual ~TESFullName();
    const char* pName;
};
class TESTexture
{
public:
    virtual ~TESTexture();
    const char* pTexture;
};
class TESObjectCELL;

class TESWorldSpace : public TESForm, public TESFullName, public TESTexture
{
public:
    TESObjectCELL* GetCellByIndex(unsigned int aiIndex) const;

    BSTHashMap<int, TESObjectCELL*, BSTDefaultScatterTable> CellMap;
};

// src: PC_PDB_2019 0x140493e80
TESObjectCELL* TESWorldSpace::GetCellByIndex(unsigned int aiIndex) const
{
    TESObjectCELL* pCell = 0;
    for (BSTHashMap<int, TESObjectCELL*, BSTDefaultScatterTable>::const_iterator it = CellMap.begin(), itEnd = CellMap.end(); it != itEnd && !pCell; ++it)
    {
        const BSTScatterTableEntry<int, TESObjectCELL*, BSTScatterTableDefaultKVStorage>* pEntry = it.operator->();
        if (pEntry && pEntry->kValue)
        {
            if (aiIndex == 0)
                pCell = pEntry->kValue;
            else
                --aiIndex;
        }
    }
    return pCell;
}
}   // namespace f4m_140493e80

// @f4 0x140493f00
// TESWorldSpace::GetCellCount   tesworldspace.cpp:3925
namespace f4m_140493f10 {
struct Obj {
    char m_pad_0x0[0x4c];
    int m_a;
    int m_b;
};
int TESWorldSpace_GetCellCount(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_140493f10

// @f4 0x1404940e0
// TESWorldSpace::ReleaseCell   tesworldspace.cpp:3089
namespace f4m_1404940f0 {
class TESWorldSpace;

class TESObjectCELL {
public:
    bool IsInterior() const { return (cellFlags & 1) != 0; }
    void GetDataXandY(int& x, int& y) const;
    void SetWorldSpace(TESWorldSpace* world);

    uint8_t unknown00[0x40];
    uint16_t cellFlags;
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint32_t input, uint32_t initial);
}

extern __declspec(thread) uint32_t etMemContextS;
extern BSSpinLock DAT_1459d97d8;

class MemoryContextChange {
public:
    explicit MemoryContextChange(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    void Restore() const { etMemContextS = previous; }

private:
    uint32_t previous;
};

class TESWorldSpace {
public:
    void ReleaseCell(TESObjectCELL* cell);

private:
    struct CellTable {
        struct Entry {
            uint32_t key;
            TESObjectCELL* cell;
            Entry* next;
        };

        uint32_t unknown00;
        uint32_t capacity;
        uint32_t freeCount;
        uint32_t lastFree;
        Entry* sentinel;
        uint8_t unknown18[8];
        Entry* entries;
    };

    uint8_t unknown00[0x48];
    CellTable exteriorCells;
};

// src: PC_PDB_2019 0x1404940f0
void TESWorldSpace::ReleaseCell(TESObjectCELL* cell) {
    const MemoryContextChange context(0x68);
    if (cell && !cell->IsInterior()) {
        int x;
        int y;
        cell->GetDataXandY(x, y);
        const uint32_t key = (static_cast<uint32_t>(static_cast<int16_t>(x)) << 16) | static_cast<uint16_t>(y);
        DAT_1459d97d8.Lock();
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        if (exteriorCells.entries) {
            CellTable::Entry* entry = &exteriorCells.entries[hash & (exteriorCells.capacity - 1)];
            if (entry->next) {
                CellTable::Entry* previous = nullptr;
                bool matches = false;
                do {
                    if (entry->key == key) {
                        matches = entry->cell == cell;
                        if (matches) {
                            break;
                        }
                        entry = exteriorCells.sentinel;
                    } else {
                        previous = entry;
                        entry = entry->next;
                    }
                } while (entry != exteriorCells.sentinel);

                if (matches) {
                    CellTable::Entry* next = entry->next;
                    if (next == exteriorCells.sentinel) {
                        if (previous) {
                            previous->next = exteriorCells.sentinel;
                        }
                        entry->next = nullptr;
                    } else {
                        entry->next = nullptr;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                        next->next = nullptr;
                    }
                    ++exteriorCells.freeCount;
                    cell->SetWorldSpace(nullptr);
                }
            }
        }
        DAT_1459d97d8.Unlock();
    }
    context.Restore();
}
}   // namespace f4m_1404940f0

// @f4 0x140494310
// TESWorldSpace::UpdateLargeRefData   tesworldspace.cpp:759
namespace f4m_140494320 {
uint64_t BGSLargeRefData_ClearAllOverlapData(uint64_t);
uint64_t TESWorldSpace_ForEachCell(uint64_t, uint64_t, uint32_t);

uint64_t TESWorldSpace_UpdateLargeRefData(uint64_t arg1)
{
    uint64_t outputValue1;
    uint64_t outputValue2;
    BGSLargeRefData_ClearAllOverlapData(arg1 + 0x258);
    outputValue2 = reinterpret_cast<uintptr_t>(&outputValue1);
    outputValue1 = arg1 + 0x258;
    const uint64_t callResult2 = TESWorldSpace_ForEachCell(arg1, reinterpret_cast<uintptr_t>(&outputValue2), 0);
    return callResult2;
}
}   // namespace f4m_140494320

// @f4 0x140494360
// TESWorldSpace::GetOverlappedMultiBoundRefs   tesworldspace.cpp:3131
namespace f4m_140494370 {
class TESObjectREFR;

class TESObjectCELL {
public:
    void GetDataXandY(int& aiX, int& aiY) const;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned int auiData, unsigned int auiSeed);
}

// Only what the lookup reads (names are guesses except those from the symbols).
class TESWorldSpace {
public:
    struct Entry {
        unsigned int uiKey;                  // 00
        BSSimpleList<TESObjectREFR*>* pValue;  // 08
        Entry* pNext;                        // 10
    };

    struct OverlapTable {
        uint64_t uiHashPolicy;  // 00 (placeholder: the empty hash policy base)
        uint32_t uiPad08;       // 08 (placeholder)
        uint32_t uiCapacity;    // 0C
        uint32_t uiFree;        // 10
        uint32_t uiLastFree;    // 14
        Entry* pTerminator;     // 18
        uint64_t uiAllocator;   // 20 (placeholder: the allocator's state)
        Entry* pTable;          // 28

        // The number of live entries (the capacity minus the free slots).
        unsigned int size() const { return uiCapacity - uiFree; }

        Entry* Find(unsigned int auiHash, unsigned int auiKey) const
        {
            Entry* pFound = 0;
            if (pTable) {
                Entry* pEntry = &pTable[auiHash & (uiCapacity - 1)];
                if (pEntry && pEntry->pNext) {
                    do {
                        if (pEntry->uiKey == auiKey) {
                            pFound = pEntry;
                            break;
                        }
                        pEntry = pEntry->pNext;
                    } while (pEntry && pEntry != pTerminator);
                }
            }
            return pFound;
        }
    };

    BSSimpleList<TESObjectREFR*>* GetOverlappedMultiBoundRefs(TESObjectCELL* apCell);

    uint64_t uiUnknown00;  // meaning unknown (TESForm, TESFullName, TESTexture bases, CellMap and other fields)
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint64_t uiUnknown60;  // meaning unknown
    uint64_t uiUnknown68;  // meaning unknown
    uint64_t uiUnknown70;  // meaning unknown
    uint64_t uiUnknown78;  // meaning unknown
    uint64_t uiUnknown80;  // meaning unknown
    uint64_t uiUnknown88;  // meaning unknown
    uint64_t uiUnknown90;  // meaning unknown
    uint64_t uiUnknown98;  // meaning unknown
    uint64_t uiUnknownA0;  // meaning unknown
    uint64_t uiUnknownA8;  // meaning unknown
    uint64_t uiUnknownB0;  // meaning unknown
    uint64_t uiUnknownB8;  // meaning unknown
    uint64_t uiUnknownC0;  // meaning unknown
    uint64_t uiUnknownC8;  // meaning unknown
    uint64_t uiUnknownD0;  // meaning unknown
    uint64_t uiUnknownD8;  // meaning unknown
    OverlapTable OverlappedMultiboundMap;  // E0
};

// src: PC_PDB_2019 0x140494370
BSSimpleList<TESObjectREFR*>* TESWorldSpace::GetOverlappedMultiBoundRefs(TESObjectCELL* apCell)
{
    BSSimpleList<TESObjectREFR*>* pResult = 0;
    if (OverlappedMultiboundMap.size() != 0) {
        int icellx;
        int icelly;
        apCell->GetDataXandY(icellx, icelly);
        unsigned int uiKey = ((short)icellx << 16) | (unsigned short)icelly;
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, uiKey, 0);
        Entry* pEntry = OverlappedMultiboundMap.Find(uiHash, uiKey);
        if (pEntry)
            pResult = pEntry->pValue;
    }
    return pResult;
}
}   // namespace f4m_140494370

// @f4 0x1404948b0
// TESWorldSpace::ClearMultiBoundRefs   tesworldspace.cpp:3201
#pragma push_macro("MemoryManager_1404948c0")
namespace f4m_1404948c0 {
// addr: 0x1404948c0
// src: reasoned from PC_PDB_2019 0x1404948c0

#define MemoryManager_1404948c0 MemoryManager

// The memory context of the current thread; scopes set it while they run.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for the lifetime of the scope.
class ScopedMemoryContext_1404948c0 {
public:
    explicit ScopedMemoryContext_1404948c0(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext_1404948c0() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager_1404948c0 {
public:
    static MemoryManager_1404948c0& GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager_1404948c0*>(DAT_1438cc980);
    }

    void Deallocate(void* apMemory, bool abAligned) throw();

    static void Free(void* apMemory) { GetSingleton().Deallocate(apMemory, false); }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence) throw();
};

class TESObjectCELL_1404948c0;
class TESObjectREFR_1404948c0;
class BGSTerrainManager_1404948c0;
class TESClimate_1404948c0;

template <class T>
class BSSimpleList_1404948c0;

template <class T>
class NiPointer_1404948c0 {
public:
    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray_1404948c0 : public Allocator, public BSTArrayBase {};

// BSTHashMap with the default scatter table: an open hash table with chained overflow entries.
template <class Key, class Value>
class BSTHashMap_1404948c0 {
public:
    struct Entry_1404948c0 {
        Key key;
        Value value;
        Entry_1404948c0* pNext;
    };

    uint64_t uiUnknown00;
    uint32_t uiUnknown08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry_1404948c0* pSentinel;
    void* pAllocator;
    Entry_1404948c0* pTable;
};

// The clearRefList lambda of TESWorldSpace::ClearMultiBoundRefs.
void lambda_93906626_op_call(const void* apLambda, unsigned int auiKey, BSSimpleList_1404948c0<TESObjectREFR_1404948c0*>* apList) throw();

struct ClearRefList_1404948c0 {
    void operator()(unsigned int auiKey, BSSimpleList_1404948c0<TESObjectREFR_1404948c0*>* apList) const {
        lambda_93906626_op_call(this, auiKey, apList);
    }
};

class TESForm_1404948c0 {
public:
    virtual ~TESForm_1404948c0();

    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t cUnknown1B;
    uint32_t uiUnknown1C;
};

class TESFullName_1404948c0 {
public:
    virtual ~TESFullName_1404948c0();

    const char* pFullName;
};

class TESTexture_1404948c0 {
public:
    virtual ~TESTexture_1404948c0();

    const char* pTextureName;
};

class TESWorldSpace_1404948c0 : public TESForm_1404948c0, public TESFullName_1404948c0, public TESTexture_1404948c0 {
public:
    struct ShortPoint_1404948c0 {
        short x;
        short y;
    };

    void TESWorldSpace_ClearMultiBoundRefs();

    BSTHashMap_1404948c0<int, TESObjectCELL_1404948c0*> CellMap;
    TESObjectCELL_1404948c0* pPersistentCell;
    BGSTerrainManager_1404948c0* pTerrainManager;
    TESClimate_1404948c0* pClimate;
    unsigned char cFlags;
    unsigned short sParentUseFlags;
    unsigned char cWorldFlags;
    ShortPoint_1404948c0 FixedCenter;
    BSTHashMap_1404948c0<unsigned int, BSTArray_1404948c0<NiPointer_1404948c0<TESObjectREFR_1404948c0>, BSTArrayHeapAllocator>*> FixedPersistentRefMap;
    BSTArray_1404948c0<NiPointer_1404948c0<TESObjectREFR_1404948c0>, BSTArrayHeapAllocator> MobilePersistentRefs;
    BSTHashMap_1404948c0<unsigned int, BSSimpleList_1404948c0<TESObjectREFR_1404948c0*>*> OverlappedMultiboundMap;
};

void TESWorldSpace_1404948c0::TESWorldSpace_ClearMultiBoundRefs() {
    ScopedMemoryContext_1404948c0 memoryContext(0x68);
    ClearRefList_1404948c0 clearRefList;
    if (OverlappedMultiboundMap.pTable) {
        BSTHashMap_1404948c0<unsigned int, BSSimpleList_1404948c0<TESObjectREFR_1404948c0*>*>::Entry_1404948c0* pEntry = OverlappedMultiboundMap.pTable;
        uint32_t uiCount = OverlappedMultiboundMap.uiCapacity;
        while (uiCount) {
            --uiCount;
            if (pEntry->pNext) {
                clearRefList(pEntry->key, pEntry->value);
                pEntry->pNext = nullptr;
            }
            ++pEntry;
        }
        MemoryManager_1404948c0::Free(OverlappedMultiboundMap.pTable);
        OverlappedMultiboundMap.pTable = nullptr;
        OverlappedMultiboundMap.uiCapacity = 0;
    } else {
        OverlappedMultiboundMap.uiCapacity = 0;
    }
    OverlappedMultiboundMap.uiFree = 0;
    OverlappedMultiboundMap.uiLastFree = 0;
}
}   // namespace f4m_1404948c0
#pragma pop_macro("MemoryManager_1404948c0")

// @f4 0x1404949b0
// TESWorldSpace::GetPortalGraph   tesworldspace.cpp:350
namespace f4m_1404949c0 {
struct Obj {
    char m_pad_0x0[0x160];
    void* m_value;
};

void* TESWorldSpace_GetPortalGraph(Obj* self) { return self->m_value; }
}   // namespace f4m_1404949c0

// @f4 0x1404949c0
// TESWorldSpace::CreatePortalGraph   tesworldspace.cpp:356
namespace f4m_1404949d0 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
inline void *allocate(size_t size, unsigned alignment = 0) {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
  return MemoryManager_Allocate(&DAT_1438cc980, size, alignment, alignment != 0);
}

struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long references;
};
template <class T> struct NiPointer {
  T *value;
  void reset(T *p) {
    T *old = value;
    if (old != p) {
      if (p)
        _InterlockedIncrement(&p->references);
      value = p;
      if (old && !AtomicDecrement(&old->references))
        old->DeleteThis();
    }
  }
};
struct NiNode : NiRefObject {};
struct BSPortalGraph : NiRefObject {
  char graphData[0x60];
  NiPointer<NiNode> sharedNode;
  char portalData[0x48];
  unsigned worldID;
};
extern BSPortalGraph *BSPortalGraph_ctor(void *);
extern NiNode *NiNode_ctor(void *, unsigned);
struct FixedString {
  const char *text;
};
extern FixedString *BSFixedString_ctor(FixedString *, const char *);
extern void BSFixedString_dtor(FixedString *);
extern void NiObjectNET_SetName(NiNode *, const FixedString *);
struct ShaderScene;
struct ShaderSceneMethods {
  void *slots[65];
  void (*setNode)(ShaderScene *, unsigned, NiNode *);
};
struct ShaderScene {
  const ShaderSceneMethods *methods;
};
extern ShaderScene *BSShaderManager_St;
extern const unsigned DAT_1436e9e20, DAT_1436e9e24;
struct BoundMap {
  char policies[12];
  unsigned capacity, freeCount, lastFree;
  const unsigned *sentinel;
  void *allocator;
  void *entries;
  explicit BoundMap(const unsigned *end)
      : capacity(0), freeCount(0), lastFree(0), sentinel(end), entries(0) {}
};
struct TESWorldSpace {
  char formHeader[0x14];
  unsigned formID;
  char worldData[0x148];
  NiPointer<BSPortalGraph> portalGraph;
  BoundMap *multiboundRefMap, *refMultiboundMap;
  NiPointer<NiNode> multiboundNode, portalSharedNode;
};
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned category) : previous(etMemContextS) {
    etMemContextS = category;
  }
  void restore() const { etMemContextS = previous; }
};
BSPortalGraph *TESWorldSpace_CreatePortalGraph(TESWorldSpace *world) {
  MemoryContext category(24);
  if (!world->portalGraph.value) {
    void *block = allocate(0xc8);
    world->portalGraph.reset(block ? BSPortalGraph_ctor(block) : 0);
    world->portalGraph.value->worldID = world->formID;
    if (!world->multiboundRefMap)
      world->multiboundRefMap =
          new (allocate(sizeof(BoundMap))) BoundMap(&DAT_1436e9e20);
    if (!world->refMultiboundMap)
      world->refMultiboundMap =
          new (allocate(sizeof(BoundMap))) BoundMap(&DAT_1436e9e24);
    block = allocate(0x140, 16);
    world->multiboundNode.reset(block ? NiNode_ctor(block, 0) : 0);
    NiNode *multi = world->multiboundNode.value;
    FixedString multiName;
    NiObjectNET_SetName(multi, BSFixedString_ctor(&multiName, "MultiBoundNode Node"));
    BSFixedString_dtor(&multiName);
    BSShaderManager_St->methods->setNode(BSShaderManager_St, 8,
                                    world->multiboundNode.value);
    block = allocate(0x140, 16);
    world->portalSharedNode.reset(block ? NiNode_ctor(block, 0) : 0);
    NiNode *shared = world->portalSharedNode.value;
    FixedString sharedName;
    NiObjectNET_SetName(shared, BSFixedString_ctor(&sharedName, "Portal-shared Node"));
    BSFixedString_dtor(&sharedName);
    BSShaderManager_St->methods->setNode(BSShaderManager_St, 9,
                                    world->portalSharedNode.value);
    world->portalGraph.value->sharedNode.reset(world->portalSharedNode.value);
  }
  BSPortalGraph *graph = world->portalGraph.value;
  category.restore();
  return graph;
}
}   // namespace f4m_1404949d0

// @f4 0x140494f80
// TESWorldSpace::AttachPortalGraph   tesworldspace.cpp:433
namespace f4m_140494f90 {
// Release the two optional references held by the object through the global
// manager's dispatch table. The manager pointer and the table slot are fixed
// by the engine's layout.
struct DispatchTable;

struct Manager {
    DispatchTable* table;
};

struct DispatchTable {
    char pad[0x208];
    void (*dispatch)(Manager* manager, int code, void* item);
};

extern "C" Manager* BSShaderManager_St;

struct Target {
    char pad[0x178];
    void* itemA;
    void* itemB;
};

void TESWorldSpace_AttachPortalGraph(Target* self)
{
    void* a = self->itemA;
    if (a) {
        Manager* manager = BSShaderManager_St;
        manager->table->dispatch(manager, 8, a);
    }
    void* b = self->itemB;
    if (b) {
        Manager* manager = BSShaderManager_St;
        manager->table->dispatch(manager, 9, b);
    }
}
}   // namespace f4m_140494f90

// @f4 0x140494fe0
// TESWorldSpace::DetachPortalGraph   tesworldspace.cpp:442
namespace f4m_140494ff0 {
extern "C" void* BSShaderManager_St;

struct Cls_140494ff0 {
    uint8_t unk00[0x178];
    void* ptr178;
    void* ptr180;
};

extern "C" void TESWorldSpace_DetachPortalGraph(Cls_140494ff0* self)
{
    if (self->ptr178 != nullptr) {
        void* obj = BSShaderManager_St;
        void** vtable = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, void*)>(vtable[0x1e8 / 8])(obj, self->ptr178);
    }
    if (self->ptr180 != nullptr) {
        void* obj = BSShaderManager_St;
        void** vtable = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, void*)>(vtable[0x1e8 / 8])(obj, self->ptr180);
    }
}
}   // namespace f4m_140494ff0

// @f4 0x140495150
// TESWorldSpace::IsFixedRef   tesworldspace.cpp:3222
namespace f4m_140495160 {
struct BaseForm
{
    void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t runtimeFlags;
    uint8_t formType;
};

struct ObjectReference
{
    uint64_t referenceState[28];
    const BaseForm* baseForm;
};

bool TESWorldSpace_IsFixedRef(const ObjectReference* reference)
{
    bool accepted = false;
    if (reference && reference->baseForm)
    {
        switch (reference->baseForm->formType)
        {
        case 0x12:
        case 0x1b:
        case 0x1f:
        case 0x20:
        case 0x24:
        case 0x25:
        case 0x28:
        case 0x29:
        case 0x2a:
        case 0x2e:
        case 0x37:
            accepted = true;
            break;
        }
    }
    return accepted;
}
}   // namespace f4m_140495160

// @f4 0x1404957e0
// TESWorldSpace::FindClosestLandingZone   tesworldspace.cpp:3455
namespace f4m_1404957f0 {
struct Point3 {
    float x, y, z;
};

struct Reference;
struct ReferenceSearch;

struct SearchResults {
    Point3 origin;
    float closestDistance;
    Reference* closest;
    float alternateDistance;
    Reference* alternate;
};

void TESWorldSpace_ForEachDragonLandZone(ReferenceSearch*, SearchResults*);

Reference* TESWorldSpace_FindClosestLandingZone(ReferenceSearch* search, const Point3& position,
                        bool checkClosest, bool checkAlternate)
{
    const float initialDistance = 3.402823466e+38f;
    SearchResults results = {
        { position.x, position.y, position.z }, initialDistance, nullptr, initialDistance, nullptr
    };
    TESWorldSpace_ForEachDragonLandZone(search, &results);

    if (checkClosest && checkAlternate) {
        return results.alternateDistance > results.closestDistance ? results.closest : results.alternate;
    }
    if (!checkClosest && checkAlternate) {
        return results.alternate;
    }
    return results.closest;
}
}   // namespace f4m_1404957f0

// @f4 0x140495890
// TESWorldSpace::FindClosestLandingZones   tesworldspace.cpp:3477
namespace f4m_1404958a0 {
struct Arg1;
struct Localm38;
struct Arg2;
struct Arg3;

struct Arg1
{
	float f0;
	float f4;
	float f8;
};

struct Localm38
{
	float f0;
	float f4;
	float f8;
	unsigned int uc;
	unsigned __int64 u10;
	unsigned int u18;
	char pad1c[0x4];
	unsigned __int64 u20;
	char pad28[0x8];
};

struct Arg2
{
	unsigned __int64 u0;
};

struct Arg3
{
	unsigned __int64 u0;
};

void TESWorldSpace_ForEachDragonLandZone(float, void*);

void TESWorldSpace_FindClosestLandingZones(void*, Arg1* apArg1, Arg2* apArg2, Arg3* apArg3)
{
	Localm38 kLocalm38;
	float v0 = apArg1->f0;
	float v1 = apArg1->f4;
	kLocalm38.uc = 0x7f7fffff;
	kLocalm38.u10 = 0;
	kLocalm38.u18 = 0x7f7fffff;
	kLocalm38.u20 = 0;
	kLocalm38.f0 = v0;
	float v2 = apArg1->f8;
	kLocalm38.f4 = v1;
	kLocalm38.f8 = v2;
	TESWorldSpace_ForEachDragonLandZone(v2, &kLocalm38);
	apArg2->u0 = kLocalm38.u10;
	unsigned __int64 v3 = kLocalm38.u20;
	apArg3->u0 = v3;
}
}   // namespace f4m_1404958a0

// @f4 0x140495910
// TESWorldSpace::FindClosestPerch   tesworldspace.cpp:3560
namespace f4m_140495920 {
extern const float DAT_142c48d68;
struct __declspec(align(16)) QueryPoint4 {
  float x;
  float y;
  float z;
  float scale;
};
struct PositionQuery {
  QueryPoint4 point;
  void *result;
};
extern void TESWorldSpace_ForEachPerch(void *owner, PositionQuery *query);
// src: reasoned — resolves a result from a position and the shared query scale.
void *QueryResultAtPosition(void *owner, const float *position) {
  PositionQuery query = {{position[0], position[1], position[2], DAT_142c48d68},
                         0};
  TESWorldSpace_ForEachPerch(owner, &query);
  return query.result;
}
}   // namespace f4m_140495920

// @f4 0x140495970
// TESWorldSpace::AddPersistentRef   tesworldspace.cpp:3573
namespace f4m_140495980 {
extern void *TESWorldSpace_CreatePersistentCell(void *context);
extern void *ExtraDataList_GetPersistentCell(void *extraData);
extern void TESObjectCELL_AddReference(void *owner, void *reference, bool keepCurrent);
inline bool IsReferenceOwnerLocked(uint32_t flags) { return (flags >> 14) & 1; }
// src: reasoned — updates reference ownership unless its ownership flag is
// locked.
void UpdateUnlockedReferenceOwner(void *context, void *reference) {
  if (reference) {
    uint8_t *data = static_cast<uint8_t *>(reference);
    if (!IsReferenceOwnerLocked(
            *reinterpret_cast<const uint32_t *>(data + 0x10))) {
      void *owner = TESWorldSpace_CreatePersistentCell(context);
      void *current = ExtraDataList_GetPersistentCell(*reinterpret_cast<void **>(data + 0x100));
      if (current != owner)
        TESObjectCELL_AddReference(owner, reference, false);
    }
  }
}
}   // namespace f4m_140495980

// @f4 0x1404959d0
// TESWorldSpace::RemovePersistentRef   tesworldspace.cpp:3594
namespace f4m_1404959e0 {
struct FUN_1404959e0_Target;
void TESObjectCELL_RemoveReference(FUN_1404959e0_Target* target, void* value);

// Reasoned: hands the value to the target at 0x70 when both exist.
struct FUN_1404959e0_Owner
{
    void TESWorldSpace_RemovePersistentRef(void* value);

    uint8_t               unk00[0x70];
    FUN_1404959e0_Target* target; // 0x70
};

void FUN_1404959e0_Owner::TESWorldSpace_RemovePersistentRef(void* value)
{
    if (value && target)
        TESObjectCELL_RemoveReference(target, value);
}
}   // namespace f4m_1404959e0

// @f4 0x1404959f0
// TESWorldSpace::GetPersistentCell   tesworldspace.cpp:3620
namespace f4m_140495a00 {
struct UnkObject {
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
    void* unk70;
};

void* TESWorldSpace_GetPersistentCell(UnkObject* self) {
    return self->unk70;
}
}   // namespace f4m_140495a00

// @f4 0x140495a00
// TESWorldSpace::CreatePersistentCell   tesworldspace.cpp:3628
namespace f4m_140495a10 {
// Returns the object at +0x70, creating it first when missing (a 0xF0-byte object, initialized, set up and attached
// through TESWorldSpace_AddCell), with the TLS allocation context set to 103 for the duration.

extern __declspec(thread) int32_t etMemContextS;

struct AllocContext
{
	AllocContext(int32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = saved; }

	int32_t saved;
};

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	void* MemoryManager_Allocate(uint64_t a_size, uint32_t a_alignment, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

struct Created140495a10
{
	Created140495a10* TESObjectCELL_ctor();
	void TESObjectCELL_SetPersistentCell(bool a_flag);
	void TESObjectCELL_CreateCellData();
};

struct Owner140495a10
{
	Created140495a10* TESWorldSpace_CreatePersistentCell();
	void TESWorldSpace_AddCell(Created140495a10* a_object);

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	uint64_t unk58;  // 58
	uint64_t unk60;  // 60
	uint64_t unk68;  // 68
	Created140495a10* created;  // 70
};

Created140495a10* Owner140495a10::TESWorldSpace_CreatePersistentCell()
{
	AllocContext context(103);
	if (!created) {
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
		void* memory = DAT_1438cc980.MemoryManager_Allocate(0xF0, 0, false);
		Created140495a10* object = memory ? static_cast<Created140495a10*>(memory)->TESObjectCELL_ctor() : 0;
		object->TESObjectCELL_SetPersistentCell(true);
		object->TESObjectCELL_CreateCellData();
		TESWorldSpace_AddCell(object);
	}
	Created140495a10* result = created;
	context.Restore();
	return result;
}
}   // namespace f4m_140495a10

// @f4 0x140495f40
// TESWorldSpace::BuildTeleportDoorList   tesworldspace.cpp:3767
namespace f4m_140495f50 {
class TESObjectREFR;
struct BSTObjectArenaScrapAlloc {
  void *allocator;
};
extern void *BSTObjectArenaScrapAlloc_Allocate(const BSTObjectArenaScrapAlloc *self,
                           unsigned auiSize);

template <class T, class Allocator, unsigned PageSize>
class BSTObjectArena : public Allocator {
public:
  struct Page {
    T items[PageSize];
    Page *next;
  };
  Page *pHead;
  Page **ppTail;
  Page *pCurr, *pAvail;
  T *pCurrAddPos, *pCurrHeadPos;
  unsigned Size;

  Page *NewPage() {
    Page *page = pAvail;
    if (page)
      pAvail = page->next;
    else
      page = static_cast<Page *>(BSTObjectArenaScrapAlloc_Allocate(this, sizeof(Page)));
    if (page) {
      page->next = 0;
      *ppTail = page;
      ppTail = &page->next;
    } else
      return 0;
    return page;
  }

  T *AddSlot() {
    if (!pCurr || pCurrAddPos == pCurr->items + PageSize) {
      pCurr = NewPage();
      pCurrAddPos = reinterpret_cast<T *>(pCurr);
      if (!pCurrHeadPos)
        pCurrHeadPos = pCurrAddPos;
    }
    T *slot = pCurrAddPos++;
    ++Size;
    return slot;
  }
};

template <class T> struct DoorArray : BSTArrayHeapAllocator, BSTArrayBase {
  struct iterator {
    T *ptr;
    iterator(T *p) : ptr(p) {}

    T operator*() const { return *ptr; }
    iterator &operator++() {
      ++ptr;
      return *this;
    }
    bool operator!=(const iterator &rhs) const { return ptr != rhs.ptr; }
  };
  bool empty() const { return size == 0; }
  iterator begin() const {
    return iterator(empty() ? 0 : static_cast<T *>(data));
  }
  iterator end() const {
    return iterator(empty() ? 0 : static_cast<T *>(data) + size);
  }
};

class TESWorldSpace {
  char worldState[0x148];
  DoorArray<TESObjectREFR *> TeleportDoorCache;

public:
  void BuildTeleportDoorList(
      BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32> &arOutArray)
      const;
};

// src: PC_PDB_2019 0x140495f50
void TESWorldSpace::BuildTeleportDoorList(
    BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32> &arOutArray)
    const {
  for (auto door : TeleportDoorCache) {
    TESObjectREFR **slot = arOutArray.AddSlot();
    if (slot)
      new (slot) TESObjectREFR *(door);
  }
}
}   // namespace f4m_140495f50

// @f4 0x140496050
// TESWorldSpace::FindTeleportDoorsForLocation   tesworldspace.cpp:3788
namespace f4m_140496060 {
struct Object_140496060
{
    char pad00[0x10];
    uint32_t flags;             // 0x10
};

struct Results_140496060
{
    char pad00[0x38];
    uint32_t count;             // 0x38
};

float TESObjectREFR_GetDistanceSqFromPoint(Object_140496060* object, const void* position);
Object_140496060** BSTObjectArena_Reserve(Results_140496060* results);

struct Owner_140496060
{
    char pad00[0x148];
    Object_140496060** data;    // 0x148
    uint32_t capacity;          // 0x150
    uint32_t pad154;
    uint32_t size;              // 0x158

    Object_140496060** begin() { return size == 0 ? 0 : data; }
    Object_140496060** end() { return size == 0 ? 0 : data + size; }

    int TESWorldSpace_FindTeleportDoorsForLocation(const void* position, float radius, Results_140496060* results);
};

int Owner_140496060::TESWorldSpace_FindTeleportDoorsForLocation(const void* position, float radius, Results_140496060* results)
{
    float radiusSquared = radius * radius;
    Object_140496060** it = begin();
    Object_140496060** last = end();
    for (; it != last; ++it)
    {
        Object_140496060* object = *it;
        if ((uint8_t)(object->flags >> 11) & 1)
            continue;
        if (TESObjectREFR_GetDistanceSqFromPoint(object, position) > radiusSquared)
            continue;
        Object_140496060** slot = BSTObjectArena_Reserve(results);
        if (slot)
            *slot = object;
    }
    return results->count;
}
}   // namespace f4m_140496060

// @f4 0x140496110
// TESWorldSpace::BuildMapMarkerList   tesworldspace.cpp:3861
namespace f4m_140496120 {
class TESObjectREFR;
template<int, int> class BSUntypedPointerHandle;
template<class, class> class BSPointerHandle;
template<class, class> class BSTArray;
typedef BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> >, BSTArrayHeapAllocator> MarkerArray;
class TESObjectCELL { public: void AddMapMarkersToList(MarkerArray&); };
class TESWorldSpace {
    char worldHeader[0x70];
    TESObjectCELL* cell;
    char cellData[0x12];
    unsigned char parentFlags;
    char worldData[0xfd];
    TESWorldSpace* parent;
    TESWorldSpace* mapParent() const {
        if (parent && !(parentFlags & 4)) return 0;
        return parent;
    }
public:
    void BuildMapMarkerList(MarkerArray&, bool);
};
struct WorldIterator {
    TESWorldSpace** current;
    explicit WorldIterator(TESWorldSpace** ptr) : current(ptr) {}
    TESWorldSpace* operator*() const { return *current; }
    void operator++() { ++current; }
    bool operator!=(WorldIterator other) const { return current != other.current; }
};
struct WorldArray {
    TESWorldSpace** data;
    unsigned capacity, flags, size;
    WorldIterator begin() const { if (!size) return WorldIterator(0); return WorldIterator(data); }
    WorldIterator end() const { return WorldIterator(!size ? 0 : data + size); }
};
struct DataHandler { char otherForms[0x758]; WorldArray worlds; };
extern DataHandler* DAT_1458cf080;
// src: PC_PDB_2019 0x140496120
void TESWorldSpace::BuildMapMarkerList(MarkerArray& output, bool localOnly) {
    if (mapParent() && !localOnly) {
        mapParent()->BuildMapMarkerList(output, false);
        return;
    }
    if (cell) cell->AddMapMarkersToList(output);
    if (!localOnly) {
        const WorldArray& worlds = DAT_1458cf080->worlds;
        for (WorldIterator it = worlds.begin(), end = worlds.end(); it != end; ++it) {
            TESWorldSpace* world = *it;
            if (world && world->mapParent() == this && world->cell)
                world->cell->AddMapMarkersToList(output);
        }
    }
}
}   // namespace f4m_140496120

// @f4 0x140496210
// TESWorldSpace::BuildMapMarkerList   tesworldspace.cpp:3884
namespace f4m_140496220 {
class TESObjectREFR;
template<int, int> class BSUntypedPointerHandle;
template<class, class> class BSPointerHandle;
template<class> class BSScrapArray;
typedef BSScrapArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > > MarkerArray;
class TESObjectCELL { public: void AddMapMarkersToList(MarkerArray&); };
class TESWorldSpace {
    char worldHeader[0x70];
    TESObjectCELL* cell;
    char cellData[0x12];
    unsigned char parentFlags;
    char worldData[0xfd];
    TESWorldSpace* parent;
    TESWorldSpace* mapParent() const {
        if (parent && !(parentFlags & 4)) return 0;
        return parent;
    }
public:
    void BuildMapMarkerList(MarkerArray&, bool);
};
struct WorldIterator {
    TESWorldSpace** current;
    explicit WorldIterator(TESWorldSpace** ptr) : current(ptr) {}
    TESWorldSpace* operator*() const { return *current; }
    void operator++() { ++current; }
    bool operator!=(WorldIterator other) const { return current != other.current; }
};
struct WorldArray {
    TESWorldSpace** data;
    unsigned capacity, flags, size;
    WorldIterator begin() const { if (!size) return WorldIterator(0); return WorldIterator(data); }
    WorldIterator end() const { return WorldIterator(!size ? 0 : data + size); }
};
struct DataHandler { char otherForms[0x758]; WorldArray worlds; };
extern DataHandler* DAT_1458cf080;
// src: PC_PDB_2019 0x140496220
void TESWorldSpace::BuildMapMarkerList(MarkerArray& output, bool localOnly) {
    if (mapParent() && !localOnly) {
        mapParent()->BuildMapMarkerList(output, false);
        return;
    }
    if (cell) cell->AddMapMarkersToList(output);
    if (!localOnly) {
        const WorldArray& worlds = DAT_1458cf080->worlds;
        for (WorldIterator it = worlds.begin(), end = worlds.end(); it != end; ++it) {
            TESWorldSpace* world = *it;
            if (world && world->mapParent() == this && world->cell)
                world->cell->AddMapMarkersToList(output);
        }
    }
}
}   // namespace f4m_140496220

// @f4 0x140496350
// TESWorldSpace::GetLocationForWorldCoord   tesworldspace.cpp:4292
namespace f4m_140496360 {
// Looks up the entry for a world position's 4096-unit cell in a hash map keyed by packed cell coordinates,
// falling back to TESWorldSpace_GetLocation when the cell has no entry.

extern const float DAT_142c48d60;  // 1.0f

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct CellMapEntry
{
	uint32_t key;          // 00
	void* value;           // 08
	CellMapEntry* next;    // 10
};

struct CellMapOwner
{
	void* TESWorldSpace_GetLocation();
	void* TESWorldSpace_GetLocationForWorldCoord(const float* a_pos);

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint32_t unk118;         // 118
	uint32_t unk11C;         // 11C
	uint32_t unk120;         // 120
	uint32_t capacity;       // 124
	uint32_t freeCount;      // 128
	uint32_t freeOffset;     // 12C
	CellMapEntry* eolPtr;    // 130
	uint64_t unk138;         // 138
	CellMapEntry* entries;   // 140
};

static inline int FloorToInt(float a_value)
{
	float truncated = (float)(int)a_value;
	if (!(a_value - truncated >= 0.0f))
		truncated -= DAT_142c48d60;
	return (int)truncated;
}

void* CellMapOwner::TESWorldSpace_GetLocationForWorldCoord(const float* a_pos)
{
	int cellX = FloorToInt(a_pos[0]) >> 12;
	int cellY = FloorToInt(a_pos[1]) >> 12;
	uint32_t key = (uint32_t)(cellX << 16) | (uint16_t)cellY;

	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, key, 0);

	CellMapEntry* result = 0;
	if (entries) {
		CellMapEntry* entry = &entries[hash & (capacity - 1)];
		if (entry && entry->next) {
			do {
				if (entry->key == key) {
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != eolPtr);
		}
	}

	void* value;
	bool found = result != 0;
	if (found)
		value = result->value;
	if (found && value)
		return value;
	return TESWorldSpace_GetLocation();
}
}   // namespace f4m_140496360

// @f4 0x140496440
// TESWorldSpace::SetLocationForCellKey   tesworldspace.cpp:4311
namespace f4m_140496450 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint32_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == this->m_sentinel) {
                            if (prev)
                                prev->next = this->m_sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != this->m_sentinel);
            }
        }
    }
};

extern __declspec(thread) uint32_t etMemContextS;  // memory context (form type) of this thread

// Saves the thread's form type and sets a new one.  src: reasoned name
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

class BGSLocation;

typedef BSTScatterTableTraits<uint32_t, BGSLocation*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<uint32_t>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, BGSLocation*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    LocationMapTraits;

// src: PC_PDB_2019 (BSTHashMap<uint32_t, BGSLocation*, BSTDefaultScatterTable>; layout from the code)
struct LocationHashMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<LocationMapTraits> m_table;     // 08
};

// src: PC_PDB_2019
class TESWorldSpace
{
public:
    void SetLocationForCellKey(uint32_t auiKey, BGSLocation* apLoc);

    uint8_t pad000[0x118];
    LocationHashMap LocationMap;                    // 118
};

// src: PC_PDB_2019 0x140496450
void TESWorldSpace::SetLocationForCellKey(uint32_t auiKey, BGSLocation* apLoc)
{
    FormTypeScope scope(0x68);
    if (apLoc)
        LocationMap.m_table.SetAt(auiKey, apLoc);
    else
        LocationMap.m_table.Remove(auiKey);
    scope.Restore();
}
}   // namespace f4m_140496450

// @f4 0x1404965e0
// TESWorldSpace::AddToSky   tesworldspace.cpp:478
namespace f4m_1404965f0 {
class BGSLocation;
class TESForm;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;

class ExtraDataList {
public:
    TESForm* GetStartingWorldOrCell() throw();
    void SetStartingWorldOrCellForRef(TESObjectREFR* apRef) throw();
};

class TESObjectCELL {
public:
    char form[64];
    unsigned short cCellFlags;
    char pad42[2];
    unsigned char cCellState;
    char pad45[131];
    TESWorldSpace* pWorldSpace;
    bool IsInterior() const { return (cCellFlags & 1) != 0; }
    TESWorldSpace* GetWorldSpace() const { return IsInterior() ? 0 : pWorldSpace; }
    void RemoveReference(TESObjectREFR* apRef) throw();
    void AddReference(TESObjectREFR* apRef, bool abOnTop) throw();
};

struct BSHandleRefObject {
    virtual ~BSHandleRefObject() throw();
    virtual void DeleteThis() throw();
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount() {
        if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0) DeleteThis();
    }
    long uiRefCount;
};

struct ReferenceMethods {
    void* formOperations[13];
    bool (*AddChange)(TESObjectREFR*, unsigned);
    void* refOperations[176];
    TESObjectCELL* (*GetSaveParentCell)(TESObjectREFR*);
};

class TESObjectREFR {
public:
    ReferenceMethods* methods;
    char pad08[18];
    unsigned char formType;
    char pad1b[5];
    BSHandleRefObject handleRef;
    char pad30[136];
    TESObjectCELL* parentCell;
    char data[48];
    void* loadedData;
    void* inventoryList;
    ExtraDataList* extraList;

    void IncRefCount() { handleRef.IncRefCount(); }
    void DecRefCount() { handleRef.DecRefCount(); }
    BGSLocation* GetCurrentLocation() const throw();
    void EnsureStartingPosition() throw();
    TESWorldSpace* GetWorldspace() throw();
    void RegisterWithPrecomputedVisibility() const throw();
};

extern bool TESObjectREFR_GetRefPersists(const TESObjectREFR* self) throw();

class BGSLargeRefData {
public:
    static bool IsLargeRef(TESObjectREFR* apRef) throw();
};

template <class T> class NiPointer {
public:
    NiPointer(T* apObject) : m_pObject(apObject) {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer() {
        if (m_pObject) m_pObject->DecRefCount();
    }
    T* m_pObject;
};

namespace TESObjectREFR_Events {
void SendActorLocationChange(const NiPointer<TESObjectREFR>& ahRef, BGSLocation* apOldLoc, BGSLocation* apNewLoc) throw();
}

class TESWorldSpace {
public:
    char form[112];
    TESObjectCELL* pPersistentCell;
    TESObjectCELL* GetSkyCell() throw();
    void AddPersistentRef(TESObjectREFR* apRef) throw();
    void AddToSky(TESObjectREFR* apRef);
};

// src: PC_PDB_2019 0x1404965f0
void TESWorldSpace::AddToSky(TESObjectREFR* apRef) {
    if (!apRef) return;
    TESObjectCELL* pSkyCell = GetSkyCell();
    if (!pSkyCell) return;

    TESObjectREFR* pActor = apRef->formType == 0x41 ? apRef : 0;
    BGSLocation* pOldLoc = pActor ? pActor->GetCurrentLocation() : 0;

    apRef->EnsureStartingPosition();
    if (!apRef->extraList->GetStartingWorldOrCell())
        apRef->extraList->SetStartingWorldOrCellForRef(apRef);

    bool bPersistent = TESObjectREFR_GetRefPersists(apRef);
    TESWorldSpace* pOldWorld = 0;
    if (bPersistent) {
        TESObjectCELL* pCell = apRef->methods->GetSaveParentCell(apRef);
        if (pCell) pOldWorld = pCell->GetWorldSpace();
    }
    if (!pOldWorld) pOldWorld = apRef->GetWorldspace();

    if (bPersistent && pOldWorld && pOldWorld != this && pOldWorld->pPersistentCell)
        pOldWorld->pPersistentCell->RemoveReference(apRef);

    TESObjectCELL* pParentCell = apRef->parentCell;
    pSkyCell->AddReference(apRef, false);
    if (!pParentCell || pParentCell->cCellState != 8)
        apRef->RegisterWithPrecomputedVisibility();

    if (!BGSLargeRefData::IsLargeRef(apRef))
        apRef->methods->AddChange(apRef, 8);

    if (bPersistent && pOldWorld != this && pOldWorld)
        AddPersistentRef(apRef);

    if (pActor) {
        BGSLocation* pNewLoc = pActor->GetCurrentLocation();
        if (pNewLoc != pOldLoc) {
            NiPointer<TESObjectREFR> spref(apRef);
            TESObjectREFR_Events::SendActorLocationChange(spref, pOldLoc, pNewLoc);
        }
    }
}
}   // namespace f4m_1404965f0

// @f4 0x1404967b0
// TESWorldSpace::RemoveFromSky   tesworldspace.cpp:550
namespace f4m_1404967c0 {
class Counted_1404967c0
{
public:
    virtual void v00();
    virtual void Destroy() throw();
    volatile long refCount;     // 0x08 (0x28 in the form)
};

struct Form_1404967c0
{
    char pad00[0x1a];
    uint8_t type;               // 0x1a
    char pad1b[5];
    Counted_1404967c0 counted;  // 0x20 (refCount lands at 0x28)
};

struct Obj_1404967c0;
struct Self_1404967c0;

Obj_1404967c0* TESWorldSpace_GetSkyCell(Self_1404967c0* self) throw();
void TESObjectCELL_RemoveReference(Obj_1404967c0* obj, Form_1404967c0* form) throw();
void TESObjectREFR_MoveRefToNewSpace(Form_1404967c0* form, int flags, Self_1404967c0* self) throw();
void* TESObjectREFR_GetCurrentLocation(Form_1404967c0* form) throw();
void Actor_RemoveFarSkinObject(Form_1404967c0* form) throw();

struct FormPtr_1404967c0
{
    explicit FormPtr_1404967c0(Form_1404967c0* f) throw() : form(f)
    {
        if (form)
            _InterlockedIncrement(&form->counted.refCount);
    }
    ~FormPtr_1404967c0() throw()
    {
        Form_1404967c0* f = form;
        if (f)
        {
            Counted_1404967c0* c = &f->counted;
            if (((_InterlockedExchangeAdd(&c->refCount, -1) - 1) & 0x3ff) == 0)
                c->Destroy();
        }
    }

    Form_1404967c0* form;
};

void TESObjectREFR_Events_SendActorLocationChange(FormPtr_1404967c0* ptr, void* from, void* to) throw();

void TESWorldSpace_RemoveFromSky(Self_1404967c0* self, Form_1404967c0* form)
{
    if (!form)
        return;
    Obj_1404967c0* obj = TESWorldSpace_GetSkyCell(self);
    if (!obj)
        return;
    Form_1404967c0* typed = 0;
    if (form->type == 0x41)
        typed = form;
    void* before = 0;
    if (typed)
        before = TESObjectREFR_GetCurrentLocation(typed);
    TESObjectCELL_RemoveReference(obj, form);
    TESObjectREFR_MoveRefToNewSpace(form, 0, self);
    if (typed)
    {
        Actor_RemoveFarSkinObject(typed);
        void* after = TESObjectREFR_GetCurrentLocation(typed);
        if (after != before)
        {
            FormPtr_1404967c0 ptr(form);
            TESObjectREFR_Events_SendActorLocationChange(&ptr, before, after);
        }
    }
}
}   // namespace f4m_1404967c0

// @f4 0x1404969a0
// TESWorldSpace::PutAllFullLODRefsInSky   tesworldspace.cpp:644
namespace f4m_1404969b0 {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// A cell.  src: RTTI
class TESObjectCELL {
public:
    // TESObjectCELL::AssignPersistentRefsToCell  // src: modding community (Buffout 4 PDB)
    void TESObjectCELL_AssignPersistentRefsToCell(TESObjectCELL* cell);
};

// A worldspace.  src: RTTI
class TESWorldSpace {
public:
    // TESWorldSpace::GetSkyCell  // src: modding community (Buffout 4 PDB)
    TESObjectCELL* TESWorldSpace_GetSkyCell();
    // TESWorldSpace::PutAllFullLODRefsInSky  // src: modding community (Buffout 4 PDB)
    static void PutAllFullLODRefsInSky();

    uint8_t pad000[0x1a];
    uint8_t formType;  // src: modding community (TESForm, +0x1a)
    uint8_t pad01b[0x55];
    TESObjectCELL* persistentCell;  // src: reasoned (+0x70)
};

// Holds every form the game loaded.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct TESDataHandler {
    uint8_t pad000[0x758];  // src: reasoned (the worldspaces start at +0x758)
    PointerArray<TESWorldSpace> worldSpaces;
};

// The data handler.  src: reasoned
extern TESDataHandler* DAT_1458cf080;

// Moves the persistent references of every worldspace into its sky cell.
void TESWorldSpace::PutAllFullLODRefsInSky()
{
    for (TESWorldSpace* worldSpace : DAT_1458cf080->worldSpaces) {
        if (worldSpace && worldSpace->formType == 0x4a) {
            TESObjectCELL* cell = worldSpace->persistentCell;
            if (cell) {
                cell->TESObjectCELL_AssignPersistentRefsToCell(worldSpace->TESWorldSpace_GetSkyCell());
            }
        }
    }
}
}   // namespace f4m_1404969b0

// @f4 0x140496de0
// TESWorldSpace::CalcCurrentVisitableDims   tesworldspace.cpp:4340
namespace f4m_140496df0 {
struct TESWorldSpace;
struct TESRegion {
  char formHeader[0x10];
  unsigned flags;
  char regionState[0x30 - 0x14];
  TESWorldSpace *worldSpace;
  bool flag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
  float TESRegion_GetRegionMinX() const;
  float TESRegion_GetRegionMinY() const;
  float TESRegion_GetRegionMaxX() const;
  float TESRegion_GetRegionMaxY() const;
};
struct RegionLink {
  TESRegion *region;
  RegionLink *next;
};
struct TESRegionList : RegionLink {
  virtual ~TESRegionList();
};
struct TESDataHandler {
  char loadedForms[0xf50];
  TESRegionList *regions;
};
extern TESDataHandler *DAT_1458cf080;
static int cellCoordinate(float world) {
  float whole = float(int(world));
  if (!(world - whole >= 0))
    whole -= 1.0f;
  return int(whole) >> 12;
}
struct NiPoint2 {
  float x, y;
};
struct TESWorldSpace {
  char worldData[0x1d8];
  NiPoint2 minimumCoords, maximumCoords;
  void TESWorldSpace_CalcCurrentVisitableDims(short &, short &, short &, short &, bool, int) const;
};
void TESWorldSpace::TESWorldSpace_CalcCurrentVisitableDims(short &minX, short &minY, short &maxX,
                                  short &maxY, bool useRegions,
                                  int requested) const {
  minX = short(cellCoordinate(minimumCoords.x));
  minY = short(cellCoordinate(minimumCoords.y));
  maxX = short(cellCoordinate(maximumCoords.x));
  maxY = short(cellCoordinate(maximumCoords.y));
  if (useRegions) {
    int margin = 10;
    if (requested != INT_MAX)
      margin = requested;
    bool first = true;
    TESRegionList *entry = DAT_1458cf080->regions;
    while (entry) {
      TESRegion *region = entry->region;
      RegionLink *const &link = entry->next;
      if (!region)
        break;
      TESRegionList *next;
      if (link)
        next = static_cast<TESRegionList *>(link);
      else
        next = 0;
      entry = next;
      if (region->flag(6) && !region->flag(5) && region->worldSpace == this) {
        if (first) {
          minX = short(cellCoordinate(region->TESRegion_GetRegionMinX()) - margin);
          minY = short(cellCoordinate(region->TESRegion_GetRegionMinY()) - margin);
          maxX = short(cellCoordinate(region->TESRegion_GetRegionMaxX()) + margin);
          maxY = short(cellCoordinate(region->TESRegion_GetRegionMaxY()) + margin);
          first = false;
        } else {
          int x0 = cellCoordinate(region->TESRegion_GetRegionMinX()) - margin;
          minX = short(minX < x0 ? minX : x0);
          int y0 = cellCoordinate(region->TESRegion_GetRegionMinY()) - margin;
          minY = short(minY < y0 ? minY : y0);
          int x1 = cellCoordinate(region->TESRegion_GetRegionMaxX()) + margin;
          maxX = short(maxX > x1 ? maxX : x1);
          int y1 = cellCoordinate(region->TESRegion_GetRegionMaxY()) + margin;
          maxY = short(maxY > y1 ? maxY : y1);
        }
      }
    }
  }
}
}   // namespace f4m_140496df0

// @f4 0x140497290
// TESWorldSpace::ReleaseLowResMaxHeightData   tesworldspace.cpp:4681
namespace f4m_1404972a0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_1404972a0 {
    uint8_t unk00[0x2c8];
    void* ptr2c8;
};

extern "C" void TESWorldSpace_ReleaseLowResMaxHeightData(Cls_1404972a0* self)
{
    void* p = self->ptr2c8;
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, p, false);
    self->ptr2c8 = nullptr;
}
}   // namespace f4m_1404972a0

// @f4 0x1404972f0
// TESWorldSpace::QHasMaxHeightData   tesworldspace.cpp:4723
namespace f4m_140497300 {
struct Obj {
    char m_pad_0x0[0x2c8];
    void* m_value;
};

bool TESWorldSpace_QHasMaxHeightData(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_140497300

// @f4 0x140497a60
// TESWorldSpace::RemoveDuplicateReferences   tesworldspace.cpp:3964
namespace f4m_140497a70 {
struct ReferenceCollection;
uint32_t TESObjectCELL_RemoveDuplicateReferences(const ReferenceCollection* collection);

struct RegistryEntry
{
    uint64_t key;
    ReferenceCollection* collection;
    RegistryEntry* next;
};

struct RegistryIterator
{
    RegistryEntry* current;
    RegistryEntry* end;

    void SkipEmpty()
    {
        bool found = false;
        while (!found && current < end)
        {
            if (current->next)
                found = true;
            else
                ++current;
        }
    }

    void Advance()
    {
        do
        {
            ++current;
        } while (current < end && !current->next);
    }
};

struct RegistryTable
{
    uint32_t hashSeed;
    uint32_t capacity;
    uint32_t freeSlots;
    uint32_t freeHint;
    RegistryEntry* chainEnd;
    void* allocator;
    RegistryEntry* entries;

    RegistryIterator Begin() const
    {
        RegistryIterator iterator = {0, 0};
        if (entries)
        {
            iterator.current = entries;
            iterator.end = entries + capacity;
            iterator.SkipEmpty();
        }
        return iterator;
    }

    RegistryEntry* End() const
    {
        return entries ? entries + capacity : 0;
    }
};

struct ReferenceRegistry
{
    unsigned char registryPrefix[0x48];
    RegistryTable table;

    uint32_t TESWorldSpace_RemoveDuplicateReferences() const;
};

uint32_t ReferenceRegistry::TESWorldSpace_RemoveDuplicateReferences() const
{
    uint32_t total = 0;
    RegistryIterator iterator = table.Begin();
    RegistryEntry* end = table.End();
    for (; iterator.current != end; iterator.Advance())
    {
        if (iterator.current && iterator.current->collection)
            total += TESObjectCELL_RemoveDuplicateReferences(iterator.current->collection);
    }
    return total;
}
}   // namespace f4m_140497a70

// @f4 0x140497f80
// TESWorldSpace::IsParentForm   tesworldspace.cpp:4118
namespace f4m_140497f90 {
class TESWorldSpace;

bool TESWorldSpace_IsParentForm(const TESWorldSpace*)
{
    return true;
}
}   // namespace f4m_140497f90

// @f4 0x140497f90
// TESWorldSpace::IsFormTypeChild   tesworldspace.cpp:4127
namespace f4m_140497fa0 {
bool TESObjectCELL_IsFormTypeCellChild(unsigned char character);

// Characters that need no translation are accepted directly; anything else goes to the mapping table.
bool TESWorldSpace_IsFormTypeChild(void* unused, unsigned char character)
{
    (void)unused;
    if (character == '?')
        return true;
    if (character == 'M')
        return true;
    return TESObjectCELL_IsFormTypeCellChild(character);
}
}   // namespace f4m_140497fa0

// @f4 0x140497fb0
// TESWorldSpace::IsFormTypeWorldChild   tesworldspace.cpp:4136
namespace f4m_140497fc0 {
bool IsCellChildFormType(unsigned char a_formType);

// True for form types 0x3F and 0x4D, else whatever IsCellChildFormType says.
bool TESWorldSpace_IsFormTypeWorldChild(unsigned char a_formType)
{
	if (a_formType == 0x3F)
		return true;
	if (a_formType == 0x4D)
		return true;
	return IsCellChildFormType(a_formType);
}
}   // namespace f4m_140497fc0

// @f4 0x140497fd0
// TESWorldSpace::IsPointInBorderRegion   tesworldspace.cpp:4218
namespace f4m_140497fe0 {
class TESRegionPoint
{
public:
    TESRegionPoint(float afX, float afY);

    float fX;
    float fY;
};

class TESRegionPointList
{
public:
    bool IsInsideRegion(const TESRegionPoint* apPoint) const;
};

class TESWorldSpace;

class TESRegion
{
public:
    bool IsBorderRegion() const { return ((iFormFlags >> 6) & 1) != 0; }
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }

    char pad00[0x10];
    uint32_t iFormFlags;
    char pad14[0x14];
    BSSimpleList<TESRegionPointList*>* pPointLists;
    TESWorldSpace* pWorldSpace;
};

class TESRegionList : public BSSimpleList<TESRegion*>
{
public:
    virtual ~TESRegionList();
};

class TESDataHandler
{
public:
    char pad000[0xf50];
    TESRegionList* pRegionList;
};

// TESDataHandler::pinstanceS
extern TESDataHandler* DAT_1458cf080;

class TESWorldSpace
{
public:
    bool IsPointInBorderRegion(const NiPoint3& arPoint);

    char pad000[0x88];
    uint8_t cFlags;
};

// src: PC_PDB_2019 0x140497fe0
bool TESWorldSpace::IsPointInBorderRegion(const NiPoint3& arPoint)
{
    if ((cFlags & 4) == 0)
        return true;

    TESRegionPoint regionPoint(arPoint.x, arPoint.y);
    bool bInside = false;
    for (TESRegionList* pIter = DAT_1458cf080->pRegionList; pIter;
         pIter = static_cast<TESRegionList*>(pIter->m_pkNext))
    {
        TESRegion* pRegion = pIter->m_item;
        if (!pRegion)
            break;
        if (pRegion->IsBorderRegion() && !pRegion->IsDeleted() && pRegion->pWorldSpace == this)
        {
            for (BSSimpleList<TESRegionPointList*>* pNode = pRegion->pPointLists; pNode; pNode = pNode->m_pkNext)
            {
                TESRegionPointList* pList = pNode->m_item;
                if (!pList)
                    break;
                if (pList->IsInsideRegion(&regionPoint))
                    bInside = true;
            }
        }
    }
    return bInside;
}
}   // namespace f4m_140497fe0

// @f4 0x1404980c0
// TESWorldSpace::GetDefaultLevelForCell   tesworldspace.cpp:5072
namespace f4m_1404980d0 {
// src: PC_PDB_2019 0x1404980d0

struct Actor {
    unsigned short GetLevel() const;
};

struct ZoneData {
    Setting* pMinimumLevel;
    Setting* pMaximumLevel;
};

struct TESWorldSpace {
    char pad00[0x2BC];
    char LvlDataCellStartX;
    char LvlDataCellStartY;
    unsigned char LvlDataCellWidthX;
    unsigned char LvlDataCellWidthY;
    unsigned char* pLvlDataCellA;

    unsigned int GetDefaultLevelForCell(int aX, int aY) const;
};


extern "C" Actor* pPlayer;
extern "C" ZoneData DAT_1436eb150[8];
extern "C" Setting* DAT_1436eb1d0;
extern "C" float DAT_1436d2e28;

unsigned int TESWorldSpace::GetDefaultLevelForCell(int aX, int aY) const
{
    const unsigned int unlimitedLevel = 0xFFFFFFFFu;
    unsigned int result;
    if (pLvlDataCellA)
    {
        const int x = aX - LvlDataCellStartX;
        const int y = LvlDataCellStartY - aY;
        if (x < (int)LvlDataCellWidthX && y < (int)LvlDataCellWidthY)
        {
            const unsigned int zone = pLvlDataCellA[y * LvlDataCellWidthX + x];
            if (zone)
            {
                Actor* const pActor = pPlayer;
                unsigned int playerLevel;
                if (zone < 9)
                {
                    const ZoneData& data = DAT_1436eb150[zone - 1];
                    playerLevel = pActor->GetLevel();
                    const unsigned int maximumLevel = data.pMaximumLevel->uValue.u;
                    result = data.pMinimumLevel->uValue.u;
                    if (playerLevel > maximumLevel)
                        return maximumLevel;
                }
                else
                {
                    playerLevel = pActor->GetLevel();
                    result = DAT_1436eb1d0->uValue.u;
                    if (playerLevel > unlimitedLevel)
                        return unlimitedLevel;
                }
                if (playerLevel >= result)
                    return playerLevel;
                goto done;
            }
        }
    }
    {
        const float scale = DAT_1436d2e28;
        const unsigned short level = pPlayer->GetLevel();
        const float scaled = (float)level * scale;
        const unsigned int scaledLevel = (unsigned int)(__int64)scaled;
        result = scaledLevel > 1u ? scaledLevel : 1u;
    }
done:
    return result;
}
}   // namespace f4m_1404980d0

// @f4 0x1404981e0
// TESWorldSpace::GetOffsetData   tesworldspace.cpp:4154
namespace f4m_1404981f0 {
// src: PC_PDB_2019 0x1404981f0
// Looks up OFFSET_DATA for the root TESFile in this world's offset-data map.

class TESFile {
public:
	TESFile* GetThreadSafeParent();
};

// Q5: private types the shared headers lack; NiTMap shape from the inlined lookup.
template <typename T_Key, typename T_Data>
class NiTMap {
public:
	struct Item {
		Item* m_pkNext;
		T_Key m_key;
		T_Data m_data;
	};

	virtual ~NiTMap() {}
	virtual unsigned int KeyToHashIndex(T_Key key) const { return 0; }
	virtual bool IsKeysEqual(T_Key k0, T_Key k1) const { return k0 == k1; }

	bool GetAt(T_Key key, T_Data& data) {
		Item* item = m_ppkHashTable[KeyToHashIndex(key)];
		while (item) {
			if (IsKeysEqual(key, item->m_key)) {
				data = item->m_data;
				return true;
			}
			item = item->m_pkNext;
		}
		return false;
	}

private:
	unsigned int m_uiHashSize;
	Item** m_ppkHashTable;
};

class TESWorldSpace {
public:
	struct OFFSET_DATA {
		uint8_t _opaque[1];
	};

protected:
	OFFSET_DATA* GetOffsetData(TESFile* apFile);

private:
	uint8_t _pad0[0x1e8];
	NiTMap<TESFile*, OFFSET_DATA*> OffsetDataMap;
};

TESWorldSpace::OFFSET_DATA* TESWorldSpace::GetOffsetData(TESFile* apFile)
{
	TESFile* current = apFile;
	while (current && current->GetThreadSafeParent()) {
		current = current->GetThreadSafeParent();
	}
	OFFSET_DATA* result = nullptr;
	if (!OffsetDataMap.GetAt(current, result)) {
		result = nullptr;
	}
	return result;
}
}   // namespace f4m_1404981f0

// @f4 0x1404985c0
// <lambda_939066261466d10c0b59c3bdcae96d94>::operator()   tesworldspace.cpp:3205
namespace f4m_1404985d0 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void BSSimpleList_dtor(uint64_t);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

uint64_t lambda_93906626_op_call(uint64_t argument1,uint64_t argument2,uint64_t *argument3)

{
  int64_t value1;
  int64_t value2;
  
  if (argument3 != (uint64_t *)0x0) {
    value1 = argument3[1];
    while (value1 != 0) {
      value1 = *(int64_t *)(argument3[1] + 8);
      *(uint64_t *)(argument3[1] + 8) = 0;
      value2 = argument3[1];
      if (value2 != 0) {
        BSSimpleList_dtor((uint64_t)(value2));
        if (DAT_1438cce00 != 2) {
          MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
        }
        MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value2),(uint64_t)(0));
      }
      argument3[1] = value1;
    }
    *argument3 = 0;
    BSSimpleList_dtor((uint64_t)(argument3));
    if (DAT_1438cce00 != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(argument3),(uint64_t)(0));
  }
  return 1;
}
}   // namespace f4m_1404985d0

// @f4 0x1404986e0
// <lambda_7eed95d9c2ba69c741b6c82f3ed31c36>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1404986f0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_7eed95d9_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404986f0

// @f4 0x140498760
// <lambda_c6f21d18db66a0b39de70facef04430a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140498770 {
extern void* DAT_1458d08a8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_c6f21d18_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1458d08a8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140498770

// @f4 0x1404987e0
// <lambda_fc5120084761cd539acabf114f6e06f5>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1404987f0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_4(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_fc512008_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_4(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404987f0

// @f4 0x140498870
// <lambda_cd7a3f66666f8de580b0bf3248fa57d8>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140498880 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_cd7a3f66_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140498880

// @f4 0x140498890
// <lambda_cd7a3f66666f8de580b0bf3248fa57d8>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1404988a0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_cd7a3f66(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1404988a0

// @f4 0x140498920
// <lambda_5f31e5a4c4c5b623bc5586a7903176bd>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140498930 {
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

bool lambda_5f31e5a4_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458d08a8;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140498930

// @f4 0x140498970
// <lambda_5f31e5a4c4c5b623bc5586a7903176bd>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140498980 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a8;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5f31e5a4(ManagedObject* const& object)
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
}   // namespace f4m_140498980

// @f4 0x140498a10
// <lambda_d15f8b49268ab62316010651b1be9b8a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140498a20 {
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

bool lambda_d15f8b49_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_3(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140498a20

// @f4 0x140498a60
// <lambda_d15f8b49268ab62316010651b1be9b8a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140498a70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_3(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d15f8b49(ManagedObject* const& object)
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
}   // namespace f4m_140498a70

// @f4 0x140498b90
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTSc   bstscattertable.h:606
namespace f4m_140498ba0 {
struct ScatterTableEntry140498ba0
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry140498ba0* next;
};

struct ScatterTable140498ba0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140498ba0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_140498ba0(ScatterTable140498ba0* table, ScatterTableEntry140498ba0* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140498ba0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140498ba0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry140498ba0* next = entry->next;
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
}   // namespace f4m_140498ba0

// @f4 0x140498c60
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSLocation *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:606
namespace f4m_140498c70 {
struct ScatterTableEntry140498c70
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry140498c70* next;
};

struct ScatterTable140498c70
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140498c70* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_140498c70(ScatterTable140498c70* table, ScatterTableEntry140498c70* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140498c70* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140498c70* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry140498c70* next = entry->next;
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
}   // namespace f4m_140498c70

// @f4 0x140498d30
// BSTHashMapBase<BSTHashMapTraits<int,TESObjectCELL *,BSTDefaultScatterTable<int,TESObjectCELL *> > >::ConditionalRemoveAt<<lambda_9b1c6111fdf3f5b8d6812b50772c62ea> >   bsthashmap.h:244
namespace f4m_140498d40 {
struct Table_140498d40
{
    char pad00[0x20];
    void* entries;              // 0x20
};

struct Owner_140498d40
{
    char pad00[8];
    Table_140498d40 table;      // 0x08

    void BSTHashMapBase_ConditionalRemoveAt(const uint32_t* key, void** out);
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(Table_140498d40* table, void* entries, uint32_t hash, const uint32_t* key, void** out);

void Owner_140498d40::BSTHashMapBase_ConditionalRemoveAt(const uint32_t* key, void** out)
{
    Table_140498d40* t = &table;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(t, t->entries, hash, key, out);
}
}   // namespace f4m_140498d40

// @f4 0x140498d90
// BSTScatterTableKernel<BSTScatterTableTraits<int,TESObjectCELL *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<int,TESObjectCEL   bstscattertable.h:606
namespace f4m_140498da0 {
struct RmEntry_140498da0 {
    uint32_t key;
    uint32_t pad04;
    uint64_t val;
    RmEntry_140498da0* next;
};

struct MatchFunctor_140498da0 {
    uint64_t target;
};

struct RmTable_140498da0 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    RmEntry_140498da0* sentinel;

    // Conditionally removes a 32-bit keyed entry from the scatter table if its value matches the functor target.
    // src: PC_PDB_2019 0x140498da0
    bool ConditionalRemoveAt(RmEntry_140498da0* entries, uint32_t hash, const uint32_t& key, MatchFunctor_140498da0& matchFn);
};

bool RmTable_140498da0::ConditionalRemoveAt(RmEntry_140498da0* entries, uint32_t hash, const uint32_t& key, MatchFunctor_140498da0& matchFn) {
    bool removed = false;
    if (entries) {
        RmEntry_140498da0* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            uint32_t k = key;
            RmEntry_140498da0* prev = 0;
            do {
                if (cur->key == k) {
                    removed = (cur->val == matchFn.target);
                    if (removed) {
                        RmEntry_140498da0* next = cur->next;
                        if (next == sentinel) {
                            if (prev) {
                                prev->next = sentinel;
                            }
                            cur->next = 0;
                        } else {
                            cur->next = 0;
                            memcpy_s(cur, sizeof(RmEntry_140498da0), next, sizeof(RmEntry_140498da0));
                            next->next = 0;
                        }
                        ++freeCount;
                    } else {
                        cur = sentinel;
                    }
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140498da0

// @f4 0x140498e70
// BSTScatterTableBase<BSTScatterTableTraits<int,TESObjectCELL *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<int,TESObjectCELL    bstscattertable.h:1167
namespace f4m_140498e80 {
struct LocatorEntry;
struct LocatorValue;
struct LocatorTable
{
    uint32_t capacity;
    uint32_t size;
    LocatorEntry* firstFree;
    LocatorEntry* end;
    void* allocator;
    LocatorEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(LocatorTable* table, LocatorEntry* entries, uint32_t hash,
                   const uint32_t* key, LocatorValue* value);

bool BSTScatterTableBase_ConditionalRemoveAtImpl(LocatorTable* table, const uint32_t* key, LocatorValue* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt(table, table->entries, hash, key, value);
}
}   // namespace f4m_140498e80

// @f4 0x140498ef0
// Find<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator,TESObjectREFR *>   bstarrayalg.h:220
namespace f4m_140498f00 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_f(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140498f00

// @f4 0x140498f60
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::FlightAvoidAreaCheckFunctor>   bstarray.h:700
namespace f4m_140498f70 {
class Visitor
{
public:
    uint32_t FlightAvoidAreaCheckFunctor_op_call(uint32_t* element);
};

class ValueArray
{
public:
    uint32_t BSTArray_ForEach(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::BSTArray_ForEach(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        result = visitor->FlightAvoidAreaCheckFunctor_op_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140498f70

// @f4 0x140498fd0
// TESWorldSpace::ForEachCell<ForEachReferenceFunc<LargeRefDataUpdateFunc> >   tesworldspace.h:382
namespace f4m_140498fe0 {
template <class K, class V>
struct BSTScatterTableDefaultKVStorage
{
    K Key;
    V Value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Value value_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::entry_type entry_type;
    entry_type* pTable;

    // Name inferred from the iterator's empty-slot test.
    static bool IsEmptySlot(const entry_type* current, const entry_type* last)
    {
        return current < last && !current->pNext;
    }

    struct ConstIterator
    {
        // Iterator field and accessor names are inferred.
        const entry_type* pCurrent;
        const entry_type* pEnd;

        typename Traits::value_type GetValue() const
        {
            typename Traits::value_type value = typename Traits::value_type();
            if (pCurrent)
                value = pCurrent->Value;
            return value;
        }

        void operator++()
        {
            do {
                ++pCurrent;
            } while (IsEmptySlot(pCurrent, pEnd));
        }

        bool operator!=(const ConstIterator& other) const { return pCurrent != other.pCurrent; }
    };
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
public:
    typedef typename Traits::table_type::entry_type entry_type;
    typedef typename Traits::table_type::ConstIterator ConstIterator;

    ConstIterator begin() const
    {
        const entry_type* current = 0;
        const entry_type* last = 0;
        if (this->pTable) {
            last = this->pTable + this->uiSize;
            current = this->pTable;
            while (this->IsEmptySlot(current, last))
                ++current;
        }
        ConstIterator it = {current, last};
        return it;
    }

    ConstIterator end() const
    {
        const entry_type* last = this->pTable ? this->pTable + this->uiSize : 0;
        ConstIterator it = {last, last};
        return it;
    }
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

struct TESFileContainer { class TESFileArray* pFiles; };
class TESForm : public BaseFormComponent
{
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class BGSLocalizedString { BSFixedString cString; };
class TESFullName : public BaseFormComponent { BGSLocalizedString cFullName; };
class TESTexture : public BaseFormComponent { BSFixedString strTextureName; };

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TESObjectCELL
{
public:
    template <class F> BSContainer::ForEachResult ForEachReference(const F&);
};

class LargeRefDataUpdateFunc;
template <class F> struct ForEachReferenceFunc
{
    const F& rFunc;

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (pCell)
            result = pCell->ForEachReference(rFunc);
        return result;
    }
};

class TESWorldSpace : public TESForm, public TESFullName, public TESTexture
{
    BSTHashMap<int, TESObjectCELL*> CellMap;
    TESObjectCELL* pPersistentCell;
public:
    template <class F> BSContainer::ForEachResult ForEachCell(F& aFunc, TESObjectCELL* apStartCell);
};

// src: PC_PDB_2019 0x140498fe0
template <class F>
BSContainer::ForEachResult TESWorldSpace::ForEachCell(F& aFunc, TESObjectCELL* apStartCell)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (pPersistentCell)
        result = aFunc(pPersistentCell);
    const auto last = CellMap.end();
    auto it = CellMap.begin();
    if (apStartCell) {
        while (it != last && result == BSContainer::kContinue) {
            TESObjectCELL* pCell = it.GetValue();
            ++it;
            if (apStartCell == pCell) {
                result = aFunc(pCell);
                break;
            }
        }
    }
    while (it != last && result == BSContainer::kContinue) {
        TESObjectCELL* pCell = it.GetValue();
        ++it;
        result = aFunc(pCell);
    }
    return result;
}

template BSContainer::ForEachResult TESWorldSpace::ForEachCell(ForEachReferenceFunc<LargeRefDataUpdateFunc>&, TESObjectCELL*);
}   // namespace f4m_140498fe0

// @f4 0x140499120
// TESWorldSpace::ForEachDragonLandZone<FindClosestLandingZoneFunctor>   tesworldspace.cpp:3371
namespace f4m_140499130 {
extern "C" {
    struct SpinLock_140499130 {
        uint32_t owner;
        long lockCount;
    };
    extern SpinLock_140499130 TESWorldSpace_PersistentDataLock;
    void __fastcall BSSpinLock_Lock(SpinLock_140499130* lock, const char* name);
    int32_t __fastcall CallFunctorForEachDragonMarkerInRefPtrArray_op_call(void** visPtr, uint32_t key, void* val);
}

struct AutoSpinLock_140499130 {
    SpinLock_140499130* lock;
    __forceinline AutoSpinLock_140499130(SpinLock_140499130* l) : lock(l) {
        BSSpinLock_Lock(l, 0);
    }
    __forceinline ~AutoSpinLock_140499130() {
        long c = lock->lockCount;
        if (c - 1 == 0) {
            lock->owner = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&lock->lockCount, 0, c);
        } else {
            _InterlockedDecrement(&lock->lockCount);
        }
    }
};

struct PerchEntry_140499130 {
    uint32_t key;
    uint32_t pad04;
    void* val;
    PerchEntry_140499130* next;
};

struct PerchIter_140499130 {
    PerchEntry_140499130* cur;
    PerchEntry_140499130* end;

    __forceinline PerchIter_140499130(PerchEntry_140499130* e, uint32_t cap) : cur(0), end(0) {
        if (e) {
            cur = e;
            end = e + cap;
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

    __forceinline void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct PerchMap_140499130 {
    uint8_t pad00[0xa4];
    uint32_t capacity;
    uint8_t padA8[0x18];
    PerchEntry_140499130* entries;

    // Locks the perch table spinlock and iterates occupied perch entries with the perch visitor functor.
    // src: PC_PDB_2019 0x140499130
    void ForEachPerch(void* functor);
};

void PerchMap_140499130::ForEachPerch(void* functor) {
    AutoSpinLock_140499130 guard(&TESWorldSpace_PersistentDataLock);
    void* cb = functor;
    PerchIter_140499130 it(entries, capacity);
    PerchEntry_140499130* endPtr = entries ? entries + capacity : 0;
    int32_t cont = 1;
    while (it.cur != endPtr && cont == 1) {
        cont = CallFunctorForEachDragonMarkerInRefPtrArray_op_call(&cb, it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace f4m_140499130

// @f4 0x140499230
// TESDataHandler::ForEachFormOfType<`anonymous namespace'::AddMapMarkersFunctor>   tesdatahandler.h:384
namespace f4m_140499240 {
void TESObjectCELL_AddMapMarkersToList(void* a, void* b);

struct Ctx {
    void* key;
    void* arg;
};

struct RealForm {
    uint8_t pad0[0x70];
    void* unk70;
    uint8_t pad78[0x12];
    uint8_t flags;
    uint8_t pad8b[0xfd];
    void* unk188;
};

static inline void* GetOwner(RealForm* form)
{
    void* v = form->unk188;
    if (v) {
        if (!(form->flags & 4)) {
            return 0;
        }
    }
    return v;
}

class BSTFormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
};

class TESDataHandler {
public:
    void Process(int32_t formType, Ctx* ctx);

    uint64_t unk00;
    uint64_t unk08;
    BSTFormArray unk10;
    BSTFormArray unk28;
    BSTFormArray unk40;
    uint64_t unk58;
    uint64_t unk60;
    BSTFormArray formArrays[159];
};

void TESDataHandler::Process(int32_t formType, Ctx* ctx)
{
    RealForm** it;
    BSTFormArray& forms = formArrays[formType];
    auto t1 = 0 == forms.size ? 0 : (RealForm**)forms.data;
    it = t1;
    RealForm** e;
    e = (forms.size == 0 ? 0 : (RealForm**)forms.data + forms.size);
    for (; it != e; ++it) {
        RealForm* form = *it;
        if (form) {
            if (GetOwner(form) == ctx->key) {
                void* p = form->unk70;
                if (p) {
                    TESObjectCELL_AddMapMarkersToList(p, ctx->arg);
                }
            }
        }
    }
}
}   // namespace f4m_140499240

// @f4 0x1404992d0
// TESDataHandler::ForEachFormOfType<`anonymous namespace'::AddMapMarkersScrapFunctor>   tesdatahandler.h:384
namespace f4m_1404992e0 {
void TESObjectCELL_AddMapMarkersToList_2(void* a, void* b);

struct Ctx {
    void* key;
    void* arg;
};

struct RealForm {
    uint8_t pad0[0x70];
    void* unk70;
    uint8_t pad78[0x12];
    uint8_t flags;
    uint8_t pad8b[0xfd];
    void* unk188;
};

static inline void* GetOwner(RealForm* form)
{
    void* v = form->unk188;
    if (v) {
        if (!(form->flags & 4)) {
            return 0;
        }
    }
    return v;
}

class BSTFormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
};

class TESDataHandler {
public:
    void TESDataHandler_ForEachFormOfType(int32_t formType, Ctx* ctx);

    uint64_t unk00;
    uint64_t unk08;
    BSTFormArray unk10;
    BSTFormArray unk28;
    BSTFormArray unk40;
    uint64_t unk58;
    uint64_t unk60;
    BSTFormArray formArrays[159];
};

void TESDataHandler::TESDataHandler_ForEachFormOfType(int32_t formType, Ctx* ctx)
{
    RealForm** it;
    BSTFormArray& forms = formArrays[formType];
    auto t1 = 0 == forms.size ? 0 : (RealForm**)forms.data;
    it = t1;
    RealForm** e;
    e = (forms.size == 0 ? 0 : (RealForm**)forms.data + forms.size);
    for (; it != e; ++it) {
        RealForm* form = *it;
        if (form) {
            if (GetOwner(form) == ctx->key) {
                void* p = form->unk70;
                if (p) {
                    TESObjectCELL_AddMapMarkersToList_2(p, ctx->arg);
                }
            }
        }
    }
}
}   // namespace f4m_1404992e0

// @f4 0x140499370
// TESDataHandler::ForEachFormOfType<`anonymous namespace'::AddSkyCellDataToArrayFunctor>   tesdatahandler.h:384
namespace f4m_140499380 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int AddSkyCellDataToArrayFunctor_op_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType_2(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && AddSkyCellDataToArrayFunctor_op_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140499380

// @f4 0x1404993e0
// TESDataHandler::ForEachFormOfType<`anonymous namespace'::PutWorldFullLODRefsInSkyFunc>   tesdatahandler.h:384
namespace f4m_1404993f0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI; layout src: modding community (TESForm, form type at +0x1a)
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t formType;
    uint8_t pad1B[0x5];
};

// Form types.  src: modding community (CommonLibF4 ENUM_FORM_ID values)
enum ENUM_FORM_ID {
    kRACE = 0x11,
    kWRLD = 0x4a,
    kLCTN = 0x6b
};

// A cell.  src: RTTI
class TESObjectCELL {
public:
    // TESObjectCELL::AssignPersistentRefsToCell  // src: modding community (Buffout 4 PDB)
    void TESObjectCELL_AssignPersistentRefsToCell(TESObjectCELL* cell);
};

// A worldspace.  src: RTTI; layout src: modding community (CommonLibF4 TESWorldSpace, persistent cell at +0x70)
class TESWorldSpace : public TESForm {
public:
    // TESWorldSpace::GetSkyCell  // src: modding community (Buffout 4 PDB)
    TESObjectCELL* TESWorldSpace_GetSkyCell();

    uint8_t pad20[0x50];
    TESObjectCELL* persistentCell;
};

namespace {
// Moves the persistent references of each worldspace to its sky cell.  src: modding community (Buffout 4 PDB, name)
struct PutWorldFullLODRefsInSkyFunc {
    BSContainer::ForEachResult operator()(TESForm* form)
    {
        if (form->formType == kWRLD) {
            TESWorldSpace* world = static_cast<TESWorldSpace*>(form);
            TESObjectCELL* persistent = world->persistentCell;
            if (persistent) {
                persistent->TESObjectCELL_AssignPersistentRefsToCell(world->TESWorldSpace_GetSkyCell());
            }
        }
        return BSContainer::kContinue;
    }
};
}

// The game's form tables.  src: RTTI; layout src: reasoned (one array of forms per form type at +0x68)
class TESDataHandler {
public:
    // TESDataHandler::ForEachFormOfType<`anonymous_namespace'::PutWorldFullLODRefsInSkyFunc>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void TESDataHandler_ForEachFormOfType_3(ENUM_FORM_ID type, F& functor);

    uint8_t pad00[0x68];
    BSTArray<TESForm*, BSTArrayHeapAllocator> formArrays[0x9f];
};

// Calls the functor on each form of one type until it says to stop.
template <>
void TESDataHandler::TESDataHandler_ForEachFormOfType_3<PutWorldFullLODRefsInSkyFunc>(ENUM_FORM_ID type, PutWorldFullLODRefsInSkyFunc& functor)
{
    for (TESForm*& form : formArrays[type]) {
        if (form && functor(form) == BSContainer::kStop) {
            break;
        }
    }
}
}   // namespace f4m_1404993f0

// @f4 0x140499460
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScat   bstscattertable.h:1520
namespace f4m_140499470 {
struct Entry {
    int key;
    void* value;
    void* link;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->link; }

struct EntryIterator {
    Entry* current;
    Entry* limit;

    void SkipEmpty()
    {
        while (IsEmpty(current, limit))
            ++current;
    }

    void Advance()
    {
        do {
            ++current;
        } while (current < limit && !current->link);
    }
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

struct Visitor {
    uint64_t field_00;
};

int CallFunctorForEachDragonMarkerInRefPtrArray_op_call(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int BSTScatterTableBase_ForEachImpl(EntryTable* table, Visitor* visitor)
{
    Entry* last = 0;
    EntryIterator it = { 0, 0 };
    if (table->entries) {
        it.current = table->entries;
        it.limit = table->entries + table->count;
        it.SkipEmpty();
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (it.current != last && result == 1) {
        result = CallFunctorForEachDragonMarkerInRefPtrArray_op_call(visitor, it.current->key, it.current->value);
        it.Advance();
    }
    return result;
}
}   // namespace f4m_140499470

// @f4 0x140499500
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScat   bstscattertable.h:1520
namespace f4m_140499510 {
struct Entry {
    int key;
    void* value;
    void* link;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->link; }

struct EntryIterator {
    Entry* current;
    Entry* limit;

    void SkipEmpty()
    {
        while (IsEmpty(current, limit))
            ++current;
    }

    void Advance()
    {
        do {
            ++current;
        } while (current < limit && !current->link);
    }
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

struct Visitor {
    uint64_t field_00;
};

int CallFunctorForEachPerchInRefPtrArray_op_call(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int BSTScatterTableBase_ForEachImpl_2(EntryTable* table, Visitor* visitor)
{
    Entry* last = 0;
    EntryIterator it = { 0, 0 };
    if (table->entries) {
        it.current = table->entries;
        it.limit = table->entries + table->count;
        it.SkipEmpty();
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (it.current != last && result == 1) {
        result = CallFunctorForEachPerchInRefPtrArray_op_call(visitor, it.current->key, it.current->value);
        it.Advance();
    }
    return result;
}
}   // namespace f4m_140499510

// @f4 0x1404995a0
// TESWorldSpace::ForEachPerch<FindClosestPerchFunctor>   tesworldspace.cpp:3521
namespace f4m_1404995b0 {
extern "C" {
    struct SpinLock_1404995b0 {
        uint32_t owner;
        long lockCount;
    };
    extern SpinLock_1404995b0 TESWorldSpace_PersistentDataLock;
    void __fastcall BSSpinLock_Lock(SpinLock_1404995b0* lock, const char* name);
    int32_t __fastcall CallFunctorForEachPerchInRefPtrArray_op_call(void** visPtr, uint32_t key, void* val);
}

struct AutoSpinLock_1404995b0 {
    SpinLock_1404995b0* lock;
    __forceinline AutoSpinLock_1404995b0(SpinLock_1404995b0* l) : lock(l) {
        BSSpinLock_Lock(l, 0);
    }
    __forceinline ~AutoSpinLock_1404995b0() {
        long c = lock->lockCount;
        if (c - 1 == 0) {
            lock->owner = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&lock->lockCount, 0, c);
        } else {
            _InterlockedDecrement(&lock->lockCount);
        }
    }
};

struct PerchEntry_1404995b0 {
    uint32_t key;
    uint32_t pad04;
    void* val;
    PerchEntry_1404995b0* next;
};

struct PerchIter_1404995b0 {
    PerchEntry_1404995b0* cur;
    PerchEntry_1404995b0* end;

    __forceinline PerchIter_1404995b0(PerchEntry_1404995b0* e, uint32_t cap) : cur(0), end(0) {
        if (e) {
            cur = e;
            end = e + cap;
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

    __forceinline void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct PerchMap_1404995b0 {
    uint8_t pad00[0xa4];
    uint32_t capacity;
    uint8_t padA8[0x18];
    PerchEntry_1404995b0* entries;

    // Locks the perch table spinlock and iterates occupied perch entries with the closest-perch functor.
    // src: PC_PDB_2019 0x1404995b0
    void ForEachPerch(void* functor);
};

void PerchMap_1404995b0::ForEachPerch(void* functor) {
    AutoSpinLock_1404995b0 guard(&TESWorldSpace_PersistentDataLock);
    void* cb = functor;
    PerchIter_1404995b0 it(entries, capacity);
    PerchEntry_1404995b0* endPtr = entries ? entries + capacity : 0;
    int32_t cont = 1;
    while (it.cur != endPtr && cont == 1) {
        cont = CallFunctorForEachPerchInRefPtrArray_op_call(&cb, it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace f4m_1404995b0

// @f4 0x140499690
// TESObjectCELL::ForEachReference<LargeRefDataUpdateFunc>   tesobjectcell.h:780
namespace f4m_1404996a0 {
class TESObjectREFR;

// Payload of the functor a cell's reference walk passes to every reference.
struct LargeRefDataUpdateFunc
{
    void* pData;
};

// The reference list of a cell, newest entry last.  src: PDB 1.10.155
class ReferenceList : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    TESObjectREFR* Item(__int64 index) { return reinterpret_cast<TESObjectREFR**>(data)[index]; }
};

extern "C" void BSSpinLock_Lock(BSSpinLock* apLock, const char* apName);   // BSSpinLock::Lock  // src: PDB 1.10.155
extern "C" void BGSLargeRefData_AddOverlapDataForRef(void* apData, TESObjectREFR* apRef);       // BGSLargeRefData::AddOverlapDataForRef  // src: PDB 1.10.155

// Holds a spin lock for the duration of its scope.
struct CellLock
{
    CellLock(BSSpinLock* apLock) : pLock(apLock) { BSSpinLock_Lock(pLock, nullptr); }
    ~CellLock()
    {
        if (pLock != nullptr)
        {
            unsigned int uiLockCount = pLock->lockCount;
            unsigned int uiDecremented = uiLockCount - 1;
            if (uiDecremented == 0)
            {
                pLock->owningThread = uiDecremented;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&pLock->lockCount, uiDecremented, uiLockCount);
            }
            else
            {
                _InterlockedDecrement((long*)&pLock->lockCount);
            }
        }
    }

    BSSpinLock* pLock;
};

struct TESObjectCELL // src: PDB 1.10.155
{
    char pad00[0x70];
    ReferenceList ReferencesA; // 0x70
    char pad88[0xC0 - 0x88];
    BSSpinLock kSpinLock; // 0xC0
};

// TESObjectCELL::ForEachReference<LargeRefDataUpdateFunc>  // src: PDB 1.10.155
// Walks the cell's references under its lock, newest first.
int TESObjectCELL_ForEachReference(TESObjectCELL* apCell, const LargeRefDataUpdateFunc* apFunc)
{
    CellLock lock(&apCell->kSpinLock);

    for (__int64 i = (int)apCell->ReferencesA.size - 1; i >= 0; --i)
    {
        TESObjectREFR* pRef = apCell->ReferencesA.Item(i);
        if (pRef != nullptr)
            BGSLargeRefData_AddOverlapDataForRef(apFunc->pData, pRef);
    }

    return 1;
}
}   // namespace f4m_1404996a0

// @f4 0x140499730
// TESWorldSpace::ForEachReference<LargeRefDataUpdateFunc>   tesworldspace.h:425
namespace f4m_140499740 {
extern "C" {
    void TESWorldSpace_ForEachCell(void* param_rcx, void* param_rdx, uint32_t param_r8);
}

void TESWorldSpace_ForEachReference(void* param_rcx, void* param_rdx)
{
    void* param_rdx_ptr = param_rdx;
    uint32_t param_r8_zero = 0;

    TESWorldSpace_ForEachCell(param_rcx, &param_rdx_ptr, param_r8_zero);
}
}   // namespace f4m_140499740

// @f4 0x140499750
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSimpleList<TESObjectREFR *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BST   bstscattertable.h:342
namespace f4m_140499760 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140499760

// @f4 0x1404997c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTSc   bstscattertable.h:342
namespace f4m_1404997d0 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_2(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_1404997d0

// @f4 0x140499830
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSLocation *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:342
namespace f4m_140499840 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_3(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140499840

// @f4 0x1404998b0
// BSTScatterTableBase<BSTScatterTableTraits<int,TESObjectCELL *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<int,TESObjectCELL    bstscattertable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1404998c0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_1404998c0
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140499970
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSSimpleList<TESObjectREFR *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140499980 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable_2(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_140499980
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140499a30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScat   bstscattertable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140499a40 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable_3(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_140499a40
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140499af0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSLocation *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140499b00 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable_4(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_140499b00
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140499bb0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSSimpleList<TESObjectREFR *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:962
namespace f4m_140499bc0 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

struct TrackedSlot {
    uint32_t id;
    uint32_t unk04;
    void* data;
    void* owner;
};

class SlotListener;
void lambda_93906626_op_call(SlotListener* listener, uint32_t id, void* data);

struct SlotArray {
    uint32_t unk00;
    uint32_t count;
    uint32_t first;
    uint32_t second;
    uint8_t unk10[0x10];
    TrackedSlot* slots;

    void BSTScatterTableBase_KillTable_5(SlotListener* listener, bool release);
};

// Notifies the listener of every filled slot and empties it, optionally freeing the storage.
void SlotArray::BSTScatterTableBase_KillTable_5(SlotListener* listener, bool release) {
    TrackedSlot* slot = slots;
    if (slot) {
        uint32_t remaining = count;
        if (remaining) {
            do {
                --remaining;
                if (slot->owner) {
                    lambda_93906626_op_call(listener, slot->id, slot->data);
                    slot->owner = 0;
                }
                ++slot;
            } while (remaining);
        }
        if (release) {
            void* memory = slots;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(memory, false);
            count = 0;
            slots = 0;
        }
    } else {
        count = 0;
    }
    first = count;
    second = count;
}
}   // namespace f4m_140499bc0

// @f4 0x140499c70
// BSTScatterTableBase<BSTScatterTableTraits<int,TESObjectCELL *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<int,TESObjectCELL    bstscattertable.h:962
namespace f4m_140499c80 {
// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// src: PC_PDB_2019
class TESObjectCELL {
public:
    virtual ~TESObjectCELL();
};

// src: PC_PDB_2019
struct BSTScatterTableDefaultKVStorage {
};

// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator {
    void Deallocate(Entry* block) { MemoryManager::Instance().Deallocate(block, false); }

    uint64_t unk00;
};

namespace BSContainer {
// Deletes the value of every entry.  src: PC_PDB_2019
template <class Key, class Value>
class HashMapDeleter {
public:
    void operator()(const Key&, const Value& value) const { delete value; }
};
}

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t ChunkSize>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
};

// src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

private:
    template <class Functor>
    void KillTable(Functor& functor, bool freeEntries);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    entry_type* sentinel;
    typename Traits::allocator_type allocator;
    entry_type* entries;
};

// Hands every used entry to the functor, destroys it and optionally frees the entry block.
// src: PC_PDB_2019 0x140499c80
template <class Traits>
template <class Functor>
void BSTScatterTableBase<Traits>::KillTable(Functor& functor, bool freeEntries)
{
    if (entries) {
        entry_type* entry = entries;
        uint32_t count = capacity;
        while (count) {
            --count;
            if (entry->next) {
                functor(entry->key, entry->value);
                entry->next = 0;
                entry->~entry_type();
            }
            ++entry;
        }
        if (freeEntries) {
            allocator.Deallocate(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    lastFree = capacity;
}

typedef BSTScatterTableEntry<int, TESObjectCELL*, BSTScatterTableDefaultKVStorage> TableEntry;
typedef BSTScatterTableTraits<int, TESObjectCELL*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<int>, BSTScatterTableHeapAllocator<TableEntry>, 8> TableTraits;

template void BSTScatterTableBase<TableTraits>::KillTable(
    BSContainer::HashMapDeleter<int, TESObjectCELL*>& functor, bool freeEntries);
}   // namespace f4m_140499c80

// @f4 0x140499d40
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScat   bstscattertable.h:962
namespace f4m_140499d50 {
struct Entry {
    void* field_00;
    void* data;
    void* flag;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

extern void BSTArray_dtor(void* object);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases the data of every entry in a container and optionally the entry storage.
void BSTScatterTableBase_KillTable_6(Container* container, int unused, bool freeStorage)
{
    Entry* entries = container->entries;
    if (entries) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                --remaining;
                if (entry->flag) {
                    void* data = entry->data;
                    if (data) {
                        BSTArray_dtor(data);
                        if (DAT_1438cce00 != 2)
                            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                        MemoryManager_Deallocate(&DAT_1438cc980, data, false);
                    }
                    entry->flag = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* storage = container->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
            container->count = 0;
            container->entries = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_140499d50

// @f4 0x140499e40
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSimpleList<TESObjectREFR *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BST   bstscattertable.h:438
namespace f4m_140499e50 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140499e50

// @f4 0x140499fb0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTSc   bstscattertable.h:438
namespace f4m_140499fc0 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140499fc0

// @f4 0x14049a120
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSLocation *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:438
namespace f4m_14049a130 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_3(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_3(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_3(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_14049a130

// @f4 0x14049a410
// BSTScatterTableBase<BSTScatterTableTraits<int,TESObjectCELL *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<int,TESObjectCELL    bstscattertable.h:1098
namespace f4m_14049a420 {
// The object the lookup runs on.  src: reasoned name
struct LookupOwner {
    uint8_t m_pad00[0x20];
    void* m_field20;  // +0x20
};

// Computes a value from a key.  src: reasoned name
extern "C" void BSCRC32_GenerateCRC(uint32_t* value, int32_t key, int32_t flag);
// Attempts the lookup with the computed value.  src: reasoned name
extern "C" int32_t BSTScatterTableKernel_SetAtIfNotPresent(void* self, void* field20, uint32_t value,
                                 int32_t* key, void* a3, void* a4);
// Advances the owner's state between attempts.  src: reasoned name
extern "C" void BSTScatterTableBase_Rehash(void* self);

// Retries the lookup until it succeeds and reports whether it matched exactly.
// src: reasoned name
bool LookupWithRetry(LookupOwner* self, int32_t* key, void* a3, void* a4)
{
    uint32_t computed;
    BSCRC32_GenerateCRC(&computed, *key, 0);
    uint32_t value = computed;

    int32_t result = BSTScatterTableKernel_SetAtIfNotPresent(self, self->m_field20, value, key, a3, a4);
    while (result == 0) {
        BSTScatterTableBase_Rehash(self);
        result = BSTScatterTableKernel_SetAtIfNotPresent(self, self->m_field20, value, key, a3, a4);
    }

    return result == 1;
}
}   // namespace f4m_14049a420

// @f4 0x14049a4b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSSimpleList<TESObjectREFR *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:1058
namespace f4m_14049a4c0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_2(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_2(object);
}
}   // namespace f4m_14049a4c0

// @f4 0x14049a540
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScat   bstscattertable.h:1058
namespace f4m_14049a550 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_2(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_3(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_2(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_2(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_3(object);
}
}   // namespace f4m_14049a550

// @f4 0x14049a5d0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSLocation *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1058
namespace f4m_14049a5e0 {
struct ScriptEntry;
struct ScriptValue;
struct InsertOptions;

struct ScriptTable
{
    uint32_t capacityMask;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScriptEntry* chainEnd;
    void* allocator;
    ScriptEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(ScriptTable* table, ScriptEntry* entries, uint32_t hash,
                   const uint32_t* key, const InsertOptions* options, ScriptValue* const* value);
void BSTScatterTableBase_Rehash_4(ScriptTable* table);

inline uint32_t HashKey(uint32_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_3(ScriptTable* table, const uint32_t* key,
                   const InsertOptions* options, ScriptValue* const* value)
{
    const uint32_t hash = HashKey(*key);
    while (!BSTScatterTableKernel_SetAt_3(table, table->entries, hash, key, options, value))
    {
        BSTScatterTableBase_Rehash_4(table);
    }
}
}   // namespace f4m_14049a5e0

// @f4 0x14049a660
// BSScrapArray<`anonymous namespace'::WorldSkyCellSaveData>::BSScrapArray<`anonymous namespace'::WorldSkyCellSaveData>   bsscraparray.inl:48
namespace f4m_14049a670 {
struct Obj {
    void* f0;
    void* f8;
    uint32_t f10;
    uint8_t unknown14[4];
    BSTArrayBase base;
};
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArray_InitialSetup(Obj* self, int a2, int a3);
// Zero-initializes the object, constructs its array base, and configures it.
Obj* BSScrapArray_ctor(Obj* self, int a2, int a3)
{
    self->f0 = 0;
    self->f8 = 0;
    self->f10 = 0;
    BSTArrayBase_ctor(&self->base);
    BSTArray_InitialSetup(self, a2, a3);
    return self;
}
}   // namespace f4m_14049a670

// @f4 0x14049a6b0
// BSScrapArray<`anonymous namespace'::WorldSkyCellSaveData>::BSScrapArray<`anonymous namespace'::WorldSkyCellSaveData>   bsscraparray.inl:23
namespace f4m_14049a6c0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14049a6c0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14049a6c0* BSScrapArray_ctor_2();
};

extern void BSTArrayBase_ctor(void*);

Cls14049a6c0* Cls14049a6c0::BSScrapArray_ctor_2()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_14049a6c0

// @f4 0x14049a6e0
// BSScrapArray<NiPoint3>::BSScrapArray<NiPoint3>   bsscraparray.inl:23
namespace f4m_14049a6f0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14049a6f0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14049a6f0* BSScrapArray_ctor_3();
};

extern void BSTArrayBase_ctor(void*);

Cls14049a6f0* Cls14049a6f0::BSScrapArray_ctor_3()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_14049a6f0

// @f4 0x14049a710
// BSTArray<`anonymous namespace'::WorldSkyCellSaveData,BSScrapArrayAllocator>::BSTArray<`anonymous namespace'::WorldSkyCellSaveData,BSScrapArrayAllocator>   bstarray.inl:72
namespace f4m_14049a720 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void BSTArrayBase_ctor(void* field);
void BSTArray_InitialSetup(Object* object, uint32_t count, uint32_t flags);

Object* BSTArray_ctor(Object* object, uint32_t count, uint32_t flags)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    BSTArrayBase_ctor(field);
    BSTArray_InitialSetup(object, count, flags);
    return object;
}
}   // namespace f4m_14049a720

// @f4 0x14049a760
// BSTArray<`anonymous namespace'::WorldSkyCellSaveData,BSScrapArrayAllocator>::BSTArray<`anonymous namespace'::WorldSkyCellSaveData,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_14049a770 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14049a770 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14049a770* BSTArray_ctor_2();
};

extern void BSTArrayBase_ctor(void*);

Cls14049a770* Cls14049a770::BSTArray_ctor_2()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_14049a770

// @f4 0x14049a790
// BSTArray<NiPoint3,BSScrapArrayAllocator>::BSTArray<NiPoint3,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_14049a7a0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14049a7a0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14049a7a0* BSTArray_ctor_3();
};

extern void BSTArrayBase_ctor(void*);

Cls14049a7a0* Cls14049a7a0::BSTArray_ctor_3()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_14049a7a0

// @f4 0x14049a7c0
// BSTDefaultScatterTable<int,TESObjectCELL *>::BSTDefaultScatterTable<int,TESObjectCELL *>   bstscattertable.h:1679
namespace f4m_14049a7d0 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTDefaultScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14049a7d0

// @f4 0x14049a840
// BSTHashMap<int,TESObjectCELL *,BSTDefaultScatterTable>::BSTHashMap<int,TESObjectCELL *,BSTDefaultScatterTable>   bsthashmap.h:455
namespace f4m_14049a850 {
void BSTScatterTableBase_ctor(void*);

void* BSTHashMap_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_14049a850

// @f4 0x14049a8c0
// BSTHashMapBase<BSTHashMapTraits<int,TESObjectCELL *,BSTDefaultScatterTable<int,TESObjectCELL *> > >::BSTHashMapBase<BSTHashMapTraits<int,TESObjectCELL *,BSTDefaultScatterTable<int,TESObjectCELL *> > >   bsthashmap.h:153
namespace f4m_14049a8d0 {
void BSTScatterTableBase_ctor(void*);

void* BSTHashMapBase_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_14049a8d0

// @f4 0x14049a940
// BSTScatterTable<int,TESObjectCELL *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator,8>::BSTScatterTable<int,TESObjectCELL *,BSTScatterTableDefaultKVStorag   bstscattertable.h:1593
namespace f4m_14049a950 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14049a950

// @f4 0x14049a9c0
// BSTScatterTableBase<BSTScatterTableTraits<int,TESObjectCELL *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<int,TESObjectCELL    bstscattertable.h:1012
namespace f4m_14049a9d0 {
extern char DAT_1436eb460;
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
    table->field_10 = &DAT_1436eb460;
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
}   // namespace f4m_14049a9d0

// @f4 0x14049ace0
// ConcreteFormFactory<TESWorldSpace,74>::ConcreteFormFactory<TESWorldSpace,74>   tesform.h:206
namespace f4m_14049acf0 {
class TESForm;
class TESWorldSpace;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESWorldSpace, 74>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(74, this);
}
}   // namespace f4m_14049acf0

// @f4 0x14049ad20
// NiTMap<TESFile *,TESWorldSpace::OFFSET_DATA *>::NiTMap<TESFile *,TESWorldSpace::OFFSET_DATA *>   nitmap.h:66
namespace f4m_14049ad30 {
class TESFile;
class TESWorldSpace
{
public:
    struct OFFSET_DATA;
};
template <class K, class V> class NiTMapItem;
template <class T> class DFALL;
template <class T> class NiTPointerAllocator;

void* NiMalloc(unsigned int size);
void* memset_f(void* destination, int value, unsigned __int64 size);

template <class Allocator, class K, class V>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();

    NiTMapBase(unsigned int hashSize) : hashSize(hashSize)
    {
        count = 0;
        hashTable = static_cast<NiTMapItem<K, V>**>(NiMalloc(hashSize * 8));
        memset_f(hashTable, 0, sizeof(NiTMapItem<K, V>*) * this->hashSize);
    }

    unsigned int hashSize;
    NiTMapItem<K, V>** hashTable;
    unsigned int count;
};

template <class K, class V>
class NiTMap : public NiTMapBase<DFALL<NiTMapItem<K, V> >, K, V>
{
public:
    NiTMap(unsigned int hashSize);
};

// src: RTTI (vtable ??_7?$NiTMap@PEAVTESFile@@PEAUOFFSET_DATA@TESWorldSpace@@@@6B@)
template <>
NiTMap<TESFile*, TESWorldSpace::OFFSET_DATA*>::NiTMap(unsigned int hashSize) : NiTMapBase<DFALL<NiTMapItem<TESFile*, TESWorldSpace::OFFSET_DATA*> >, TESFile*, TESWorldSpace::OFFSET_DATA*>(hashSize)
{
}
}   // namespace f4m_14049ad30

// @f4 0x14049ad80
// NiTMapBase<DFALL<NiTMapItem<TESFile *,TESWorldSpace::OFFSET_DATA *> >,TESFile *,TESWorldSpace::OFFSET_DATA *>::NiTMapBase<DFALL<NiTMapItem<TESFile *,TESWorldSpace::OFFSET_DATA *> >,TESFile *,TESWorldS   nitmapbase.inl:21
namespace f4m_14049ad90 {
extern "C" void *NiMalloc(unsigned int bytes);
extern "C" char DAT_142c8a8d8;

struct MapStub
{
    void *vtable;
    unsigned int bucketCount;
    unsigned int pad0c;
    void *buckets;
    unsigned int size;

    // src: RTTI vtable ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@ - stores the table vtable,
    // allocates the bucket array and clears it.
    MapStub *NiTMapBase_ctor(unsigned int buckets_);
};

MapStub *MapStub::NiTMapBase_ctor(unsigned int buckets_)
{
    this->bucketCount = buckets_;
    this->vtable = &DAT_142c8a8d8;
    this->size = 0;

    void *table = NiMalloc(buckets_ * 8);
    this->buckets = table;
    memset(table, 0, (size_t)this->bucketCount * 8);

    return this;
}
}   // namespace f4m_14049ad90

// @f4 0x14049af00
// BSScrapArray<`anonymous namespace'::WorldSkyCellSaveData>::~BSScrapArray<`anonymous namespace'::WorldSkyCellSaveData>
namespace f4m_14049af10 {
struct Anonymous_namespace_WorldSkyCellSaveData;  // `anonymous_namespace'::WorldSkyCellSaveData
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<`anonymous_namespace'::WorldSkyCellSaveData, BSScrapArrayAllocator>
struct Anonymous_namespace_WorldSkyCellSaveDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void Anonymous_namespace_WorldSkyCellSaveDataArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_14049af10

// @f4 0x14049af30
// BSScrapArray<NiPoint3>::~BSScrapArray<NiPoint3>
namespace f4m_14049af40 {
struct NiPoint3;  // NiPoint3
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<NiPoint3, BSScrapArrayAllocator>
struct NiPoint3ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_2();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void NiPoint3ArrayScrap::BSScrapArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_14049af40

// @f4 0x14049af60
// BSTArray<`anonymous namespace'::WorldSkyCellSaveData,BSScrapArrayAllocator>::~BSTArray<`anonymous namespace'::WorldSkyCellSaveData,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_14049af70 {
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
}   // namespace f4m_14049af70

// @f4 0x14049af90
// BSTArray<NiPoint3,BSScrapArrayAllocator>::~BSTArray<NiPoint3,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_14049afa0 {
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
}   // namespace f4m_14049afa0

// @f4 0x14049b0c0
// BSTScatterTableBase<BSTScatterTableTraits<int,TESObjectCELL *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<int,TESObjectCELL    bstscattertable.h:1024
namespace f4m_14049b0d0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_3(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_14049b0d0

// @f4 0x14049b180
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSSimpleList<TESObjectREFR *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:1024
namespace f4m_14049b190 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_2(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_4(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_14049b190

// @f4 0x14049b240
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScat   bstscattertable.h:1024
namespace f4m_14049b250 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_3(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_5(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_3(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_14049b250

// @f4 0x14049b300
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSLocation *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1024
namespace f4m_14049b310 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_4(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_6(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_4(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_14049b310

// @f4 0x14049b490
// ConcreteFormFactory<TESWorldSpace,74>::~ConcreteFormFactory<TESWorldSpace,74>   tesform.h:207
namespace f4m_14049b4a0 {
class TESForm;
class TESWorldSpace;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESWorldSpace, 74>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(74);
    IFormFactory_dtor(this);
}
}   // namespace f4m_14049b4a0

// @f4 0x14049b4c0
// NiTMap<TESFile *,TESWorldSpace::OFFSET_DATA *>::~NiTMap<TESFile *,TESWorldSpace::OFFSET_DATA *>   nitmap.inl:17
namespace f4m_14049b4d0 {
// NiTMap<TESFile*, TESWorldSpace::OFFSET_DATA*> (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTMap_TESFile_TESWorldSpaceOFFSET_DATA {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTMap and of its NiTMapBase (src: RTTI)
extern const void* const DAT_142c8a918[];
extern const void* const DAT_142c8a8d8[];
// RemoveAll of this map type
void NiTMapBase_RemoveAll(NiTMap_TESFile_TESWorldSpaceOFFSET_DATA* map);
// NiFree
void NiFree_f(void* memory);

// src: RTTI: destructor of NiTMap<TESFile*, TESWorldSpace::OFFSET_DATA*> (NiTMapBase destructor inlined)
void DestroyNiTMap_TESFile_TESWorldSpaceOFFSET_DATA(NiTMap_TESFile_TESWorldSpaceOFFSET_DATA* map)
{
    map->vtable = DAT_142c8a918;
    NiTMapBase_RemoveAll(map);
    map->vtable = DAT_142c8a8d8;
    NiTMapBase_RemoveAll(map);
    NiFree_f(map->m_ppkHashTable);
}
}   // namespace f4m_14049b4d0

// @f4 0x14049b500
// NiTMapBase<DFALL<NiTMapItem<TESFile *,TESWorldSpace::OFFSET_DATA *> >,TESFile *,TESWorldSpace::OFFSET_DATA *>::~NiTMapBase<DFALL<NiTMapItem<TESFile *,TESWorldSpace::OFFSET_DATA *> >,TESFile *,TESWorld   nitmapbase.inl:34
namespace f4m_14049b510 {
uint64_t NiTMapBase_RemoveAll();
uint64_t NiFree_f(uint64_t);

extern unsigned char DAT_142c8a8d8[];

uint64_t NiTMapBase_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c8a8d8);
    NiTMapBase_RemoveAll();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    return NiFree_f(value3);
}
}   // namespace f4m_14049b510

// @f4 0x14049b560
// TESWorldSpace::OFFSET_DATA::~OFFSET_DATA   tesworldspace.h:728
namespace f4m_14049b570 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14049b570 {
    void* unk00;
    void* unk08;
};

extern "C" void TESWorldSpace_OFFSET_DATA_dtor(Cls_14049b570* self)
{
    void* rdi = self->unk00;
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, rdi, false);
    void* rbx = self->unk08;
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, rbx, false);
}
}   // namespace f4m_14049b570

// @f4 0x14049b7d0
// CallFunctorForEachPerchInRefPtrArray<FindClosestPerchFunctor>::operator()   tesworldspace.cpp:3492
namespace f4m_14049b7e0 {
// src: PC_PDB_2019 0x14049b7e0

typedef struct {
    void** vtable;
    volatile long refCount;
} NiRefObject;

class TESObjectREFR {
public:
    char pad0[0x10];
    unsigned int flags;
    char pad1[0xc];
    NiRefObject m_ref;

    bool IsPerch() const throw();
};

class FindClosestPerchFunctor {
public:
    bool operator()(TESObjectREFR* refr) throw();
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer(T* p) throw() : m_pObject(p) { _InterlockedIncrement(&p->m_ref.refCount); }
    ~NiPointer() throw() {
        NiRefObject& ref = m_pObject->m_ref;
        long now = _InterlockedDecrement(&ref.refCount);
        if ((now & 0x3ff) == 0)
            ((void (*)(NiRefObject*))ref.vtable[1])(&ref);
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

namespace BSContainer {
    enum ForEachResult { kForEachResult_Stop = 0, kForEachResult_Continue = 1 };
}

template <class T>
class CallFunctorForEachPerchInRefPtrArray {
public:
    T& Functor;
    BSContainer::ForEachResult operator()(unsigned int, BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> const* array) throw();
};

template <class T>
BSContainer::ForEachResult CallFunctorForEachPerchInRefPtrArray<T>::operator()(unsigned int, BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> const* array) throw()
{
    BSContainer::ForEachResult result = BSContainer::kForEachResult_Continue;
    if (array) {
        unsigned int n = array->size;
        for (unsigned int i = 0; i < n; ++i) {
            TESObjectREFR* p = ((NiPointer<TESObjectREFR> const*)array->data)[i].m_pObject;
            if (p) {
                NiPointer<TESObjectREFR> sp(p);
                unsigned int f = p->flags;
                unsigned char a = (unsigned char)(f >> 11);
                unsigned char b = (unsigned char)(f >> 5);
                if ((a & 1) == 0 && (b & 1) == 0 && p->IsPerch()) {
                    if (!Functor(p)) { result = BSContainer::kForEachResult_Stop; break; }
                }
            }
        }
    }
    return result;
}

template class CallFunctorForEachPerchInRefPtrArray<FindClosestPerchFunctor>;
}   // namespace f4m_14049b7e0

// @f4 0x14049b8f0
// BSContainer::HashMapDeleter<int,TESObjectCELL *>::operator()   bsthashmaputils.h:36
namespace f4m_14049b900 {
class FUN_14049b900_Object
{
public:
    virtual ~FUN_14049b900_Object();
};

// Reasoned: functor; deletes the object if any, continues.
int32_t BSContainer_HashMapDeleter_op_call(void* unused1, void* unused2, FUN_14049b900_Object* object)
{
    if (object)
        delete object;
    return 1;
}
}   // namespace f4m_14049b900

// @f4 0x14049b920
// BSContainer::HashMapDeleter<unsigned int,BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator> *>::operator()   bsthashmaputils.h:36
namespace f4m_14049b930 {
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSTArray_dtor(void* entry);

// Releases the entry back to the cache after tearing it down.
int BSContainer_HashMapDeleter_op_call_2(void* a, void* b, void* entry)
{
    if (entry) {
        BSTArray_dtor(entry);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, entry, 0);
    }
    return 1;
}
}   // namespace f4m_14049b930

// @f4 0x14049b970
// `anonymous namespace'::AddMapMarkersFunctor::operator()   tesworldspace.cpp:3813
namespace f4m_14049b980 {
// Visitor: for each reference whose linked owner (valid only while flag 4 at +8A is set) is the wanted one, passes
// the argument to the reference's 3D data.  Always continues.

struct Ref3D
{
	void TESObjectCELL_AddMapMarkersToList(void* a_argument);
};

struct LinkedRef
{
	void* LinkedOwner() const
	{
		void* owner = linkedOwner;
		if (owner) {
			if (!(flags8A & 4))
				return 0;
		}
		return owner;
	}

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	Ref3D* loaded3D;       // 070
	uint64_t unk078;       // 078
	uint64_t unk080;       // 080
	uint16_t unk088;       // 088
	uint8_t flags8A;       // 08A
	uint8_t unk08B;        // 08B
	uint32_t unk08C;       // 08C
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	void* linkedOwner;     // 188
};

struct LinkedRefVisitor
{
	uint32_t AddMapMarkersFunctor_op_call(LinkedRef* a_ref);  // 1: continue

	void* owner;      // 00
	void* argument;   // 08
};

uint32_t LinkedRefVisitor::AddMapMarkersFunctor_op_call(LinkedRef* a_ref)
{
	if (a_ref && a_ref->LinkedOwner() == owner && a_ref->loaded3D)
		a_ref->loaded3D->TESObjectCELL_AddMapMarkersToList(argument);
	return 1;
}
}   // namespace f4m_14049b980

// @f4 0x14049b9c0
// `anonymous namespace'::AddMapMarkersScrapFunctor::operator()   tesworldspace.cpp:3837
namespace f4m_14049b9d0 {
// Visitor: for each reference whose linked owner (valid only while flag 4 at +8A is set) is the wanted one, passes
// the argument to the reference's 3D data.  Always continues.

struct Ref3D
{
	void TESObjectCELL_AddMapMarkersToList_2(void* a_argument);
};

struct LinkedRef
{
	void* LinkedOwner() const
	{
		void* owner = linkedOwner;
		if (owner) {
			if (!(flags8A & 4))
				return 0;
		}
		return owner;
	}

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	Ref3D* loaded3D;       // 070
	uint64_t unk078;       // 078
	uint64_t unk080;       // 080
	uint16_t unk088;       // 088
	uint8_t flags8A;       // 08A
	uint8_t unk08B;        // 08B
	uint32_t unk08C;       // 08C
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	void* linkedOwner;     // 188
};

struct LinkedRefVisitor
{
	uint32_t AddMapMarkersScrapFunctor_op_call(LinkedRef* a_ref);  // 1: continue

	void* owner;      // 00
	void* argument;   // 08
};

uint32_t LinkedRefVisitor::AddMapMarkersScrapFunctor_op_call(LinkedRef* a_ref)
{
	if (a_ref && a_ref->LinkedOwner() == owner && a_ref->loaded3D)
		a_ref->loaded3D->TESObjectCELL_AddMapMarkersToList_2(argument);
	return 1;
}
}   // namespace f4m_14049b9d0

// @f4 0x14049ba10
// `anonymous namespace'::AddSkyCellDataToArrayFunctor::operator()   tesworldspace.cpp:657
namespace f4m_14049ba20 {
namespace BSContainer {
    enum ForEachResult {
        FER_STOP = 0,
        FER_CONTINUE = 1,
    };
}

class TESForm {
public:
    void* __vftable;
    void* SourceFiles;          // 0x08
    unsigned int iFormFlags;    // 0x10
    unsigned int iFormID;       // 0x14
};

class TESObjectCELL : public TESForm {
};

class TESWorldSpace : public TESForm {
public:
    TESObjectCELL* GetSkyCell();

    char pad18[0x72];
    unsigned char cFlags;       // 0x8a
};

// The scrap-heap allocator of a BSTArray (not in the shared headers yet).
class BSScrapArrayAllocator {
public:
    void* pScrapHeap;
    void* data;                 // 0x08
    uint32_t capacity;          // 0x10
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }

    void Add(const T& arItem) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        const uint32_t uiIndex = this->AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != uint32_t(-1)) {
            T* pItem = GetData() + uiIndex;
            if (pItem)
                new (pItem) T(arItem);
        }
    }
};

namespace {
    struct SkyCellData {
        TESWorldSpace* pWorldSpace;
        unsigned int uiSkyCellID;
    };

    class AddSkyCellDataToArrayFunctor {
    public:
        BSContainer::ForEachResult operator()(TESForm* apForm);

        BSScrapArray<SkyCellData>& rArray;
    };
}

// src: PC_PDB_2019 0x14049ba20
BSContainer::ForEachResult AddSkyCellDataToArrayFunctor::operator()(TESForm* apForm)
{
    TESWorldSpace* pWorldSpace = static_cast<TESWorldSpace*>(apForm);
    TESObjectCELL* pSkyCell = pWorldSpace->GetSkyCell();
    if (pSkyCell && !(pWorldSpace->cFlags & 0x40)) {
        SkyCellData data;
        data.pWorldSpace = pWorldSpace;
        data.uiSkyCellID = pSkyCell->iFormID;
        rArray.Add(data);
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace f4m_14049ba20

// @f4 0x14049bac0
// FindClosestLandingZoneFunctor::operator()   tesworldspace.cpp:3388
namespace f4m_14049bad0 {
class TESObjectREFR
{
public:
    char pad00[0x18];
    unsigned short formFlagsByte;    // 0x18
    char pad19[0xd0 - 0x1a];
    __m128 location;                // 0xd0
    bool IsDragonCrashMarker();
    bool TestBit4() const { return (formFlagsByte >> 4) & 1; }
    bool TestBit4b() const { return ((formFlagsByte >> 4) & 1) == 1; }
};

bool TESObjectREFR_IsDragonCrashMarker(TESObjectREFR* apRef);

class FindClosestLandingZoneFunctor
{
public:
    bool operator()(TESObjectREFR* apLandingMarker);
    bool IsLandingAreaClear(TESObjectREFR* apLandingMarker);

    NiPoint3 StartLocation;
    float fClosestLandMarkerDistanceSquared;
    TESObjectREFR* pClosestLandMarker;
    float fClosestCrashMarkerDistanceSquared;
    TESObjectREFR* pClosestCrashMarker;
};

// src: PC_PDB_2019 0x14049bad0
bool FindClosestLandingZoneFunctor::operator()(TESObjectREFR* apLandingMarker)
{
    __m128 start;
    start.m128_f32[0] = StartLocation.x;
    start.m128_f32[1] = StartLocation.y;
    start.m128_f32[2] = StartLocation.z;
    __m128 d = _mm_sub_ps(apLandingMarker->location, start);
    float dx = d.m128_f32[0];
    float dy = d.m128_f32[1];
    float dz = d.m128_f32[2];
    float distSqr = dx * dx + dy * dy + dz * dz;
    bool isCrash = TESObjectREFR_IsDragonCrashMarker(apLandingMarker);
    float limit = isCrash ? fClosestCrashMarkerDistanceSquared : fClosestLandMarkerDistanceSquared;
    if (!(distSqr >= limit) && IsLandingAreaClear(apLandingMarker))
    {
        if (!isCrash)
        {
            fClosestLandMarkerDistanceSquared = distSqr;
            pClosestLandMarker = apLandingMarker;
        }
        else if (!apLandingMarker->TestBit4())
        {
            fClosestCrashMarkerDistanceSquared = distSqr;
            pClosestCrashMarker = apLandingMarker;
        }
    }
    return true;
}
}   // namespace f4m_14049bad0

// @f4 0x14049bd40
// LargeRefDataUpdateFunc::operator()   tesworldspace.cpp:735
namespace f4m_14049bd50 {
extern "C" {
    void BGSLargeRefData_AddOverlapDataForRef(void* param_rcx);
}

int32_t LargeRefDataUpdateFunc_op_call(void* param_rcx, void* param_rdx)
{
    if (param_rdx != nullptr)
    {
        void* val = *(void**)param_rcx;
        BGSLargeRefData_AddOverlapDataForRef(val);
    }

    return 1;
}
}   // namespace f4m_14049bd50

// @f4 0x14049bd60
// `anonymous namespace'::PutWorldFullLODRefsInSkyFunc::operator()   tesworldspace.cpp:628
namespace f4m_14049bd70 {
struct CheckTarget {
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    uint16_t reserved18;
    uint8_t  kindCode;
    uint8_t  reserved1b;
    uint64_t reserved20;
    uint64_t reserved28;
    uint64_t reserved30;
    uint64_t reserved38;
    uint64_t reserved40;
    uint64_t reserved48;
    uint64_t reserved50;
    uint64_t reserved58;
    uint64_t reserved60;
    uint64_t reserved68;
    void*    boundObject;
};

void* TESWorldSpace_GetSkyCell(CheckTarget* target);
void  TESObjectCELL_AssignPersistentRefsToCell(void* object, void* context);

int PutWorldFullLODRefsInSkyFunc_op_call(void*, CheckTarget* target)
{
    if (!target || target->kindCode != 0x4a) return 1;
    void* object = target->boundObject;
    if (!object) return 1;
    void* context = TESWorldSpace_GetSkyCell(target);
    TESObjectCELL_AssignPersistentRefsToCell(object, context);
    return 1;
}
}   // namespace f4m_14049bd70

// @f4 0x14049bdd0
// BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_14049bde0 {
struct EntryArray;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSTArray_dtor(EntryArray* array);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

EntryArray* BSTArray_scalar_deleting_destructor(EntryArray* array, uint32_t flags)
{
    BSTArray_dtor(array);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, array, false);
    }
    return array;
}
}   // namespace f4m_14049bde0

// @f4 0x14049be30
// BSTHashMap<int,TESObjectCELL *,BSTDefaultScatterTable>::`scalar deleting destructor'
namespace f4m_14049be40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor_3(void*, int);

void* BSTHashMap_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_3((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_14049be40

// @f4 0x14049be90
// BSTHashMap<BSMultiBoundNode *,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTDefaultScatterTable>::`scalar deleting destructor'
namespace f4m_14049bea0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor_2(void*, int);

void* BSTHashMap_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_2((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_14049bea0

// @f4 0x14049bef0
// BSTHashMap<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<BSMultiBoundNode>,BSTDefaultScatterTable>::`scalar deleting destructor'
namespace f4m_14049bf00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor(void*, int);

void* BSTHashMap_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_14049bf00

// @f4 0x14049bf50
// BSTScatterTableEntry<int,TESObjectCELL *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14049bf60 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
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

// BSTScatterTableEntry<int, TESObjectCELL*>: one slot of the hash table.
struct IntTESObjectCELLEntry {
    uint32_t key;
    void* value;
    IntTESObjectCELLEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    IntTESObjectCELLEntry* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
IntTESObjectCELLEntry* IntTESObjectCELLEntry::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_14049bf60

// @f4 0x14049bfa0
// BSTScatterTableEntry<unsigned int,BSSimpleList<TESObjectREFR *> *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14049bfb0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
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

// BSTScatterTableEntry<uint, BSSimpleList<TESObjectREFR*>*>: one slot of the hash table.
struct UintBSSimpleListTESObjectREFREntry {
    uint32_t key;
    void* value;
    UintBSSimpleListTESObjectREFREntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBSSimpleListTESObjectREFREntry* BSTScatterTableEntry_scalar_deleting_destructor_2(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBSSimpleListTESObjectREFREntry* UintBSSimpleListTESObjectREFREntry::BSTScatterTableEntry_scalar_deleting_destructor_2(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_14049bfb0

// @f4 0x14049bff0
// BSTScatterTableEntry<unsigned int,BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14049c000 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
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

// BSTScatterTableEntry<uint, BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry {
    uint32_t key;
    void* value;
    UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry* BSTScatterTableEntry_scalar_deleting_destructor_3(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry* UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry::BSTScatterTableEntry_scalar_deleting_destructor_3(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_14049c000

// @f4 0x14049c040
// BSTScatterTableEntry<unsigned int,BGSLocation *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14049c050 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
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

// BSTScatterTableEntry<uint, BGSLocation*>: one slot of the hash table.
struct UintBGSLocationEntry {
    uint32_t key;
    void* value;
    UintBGSLocationEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBGSLocationEntry* BSTScatterTableEntry_scalar_deleting_destructor_4(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBGSLocationEntry* UintBGSLocationEntry::BSTScatterTableEntry_scalar_deleting_destructor_4(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_14049c050

// @f4 0x14049c090
// ConcreteFormFactory<TESWorldSpace,74>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14049c0a0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESWorldSpace;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESWorldSpace, 74>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESWorldSpace, 74>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESWorldSpace, 74>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14049c0a0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14049c100
// NiTMap<TESFile *,TESWorldSpace::OFFSET_DATA *>::`scalar deleting destructor'
namespace f4m_14049c110 {
void NiTMapBase_RemoveAll(void* map);
void NiFree_f(void* storage);
extern const void* const DAT_142c8a918[];
extern const void* const DAT_142c8a8d8[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapTESFileTESWorldSpaceOFFSET_DATA; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapTESFileTESWorldSpaceOFFSET_DATA(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c8a918;
    NiTMapBase_RemoveAll(object);
    *static_cast<const void* const**>(object) = DAT_142c8a8d8;
    NiTMapBase_RemoveAll(object);
    NiFree_f(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14049c110

// @f4 0x14049c180
// NiTMapBase<DFALL<NiTMapItem<TESFile *,TESWorldSpace::OFFSET_DATA *> >,TESFile *,TESWorldSpace::OFFSET_DATA *>::`scalar deleting destructor'
namespace f4m_14049c190 {
void NiTMapBase_RemoveAll(void* map);
void NiFree_f(void* storage);
extern const void* const DAT_142c8a8d8[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapBaseDFALLNiTMapItemTESFileTESWorldSpaceOFFSET_DATATESFileTESWorldSpaceOFFSET_DATA; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapBaseDFALLNiTMapItemTESFileTESWorldSpaceOFFSET_DATATESFileTESWorldSpaceOFFSET_DATA(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c8a8d8;
    NiTMapBase_RemoveAll(object);
    NiFree_f(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14049c190

// @f4 0x14049c1f0
// BGSTerrainManager::`scalar deleting destructor'
namespace f4m_14049c200 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSTerrainManager_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSTerrainManager_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSTerrainManager_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14049c200

// @f4 0x14049c250
// TESWorldSpace::OFFSET_DATA::`scalar deleting destructor'
namespace f4m_14049c260 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESWorldSpace_OFFSET_DATA_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESWorldSpace_OFFSET_DATA_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESWorldSpace_OFFSET_DATA_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14049c260

// @f4 0x14049c2b0
// TESWorldSpace::`scalar deleting destructor'
namespace f4m_14049c2c0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESWorldSpace_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESWorldSpace_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESWorldSpace_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14049c2c0

// @f4 0x14049c310
// BSTArray<`anonymous namespace'::WorldSkyCellSaveData,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_14049c320 {
// The allocator a scrap array hands to BSTArrayBase.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    uint32_t m_uiUnused00;  // +0x00
    uint32_t m_uiUnused04;  // +0x04
};

// One stored pair of pointers.  src: reasoned name
struct ScrapPair
{
    void* first;   // +0x00
    void* second;  // +0x08
};

// A record array allocated from the scrap heap.  src: reasoned name
class ScrapPairArray : public BSScrapArrayAllocator
{
public:
    ScrapPair* m_pItems;    // +0x08
    uint32_t m_uiCapacity;  // +0x10
    uint32_t m_uiUnused14;  // +0x14
    BSTArrayBase m_base;    // +0x18
};

// Appends a copy of one pair and returns its index, or -1 when the array cannot grow.
// src: reasoned name
uint32_t ScrapPairArray_Add(ScrapPairArray* self, const ScrapPair* aValue)
{
    uint32_t capacity = self->m_uiCapacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(self);
    uint32_t slot = self->m_base.AddUninitialized(allocator, capacity, sizeof(ScrapPair));
    if (slot != 0xFFFFFFFF)
    {
        ScrapPair* element = &self->m_pItems[slot];
        if (element)
            *element = *aValue;
    }
    return slot;
}
}   // namespace f4m_14049c320

// @f4 0x14049c380
// BSTArray<`anonymous namespace'::WorldSkyCellSaveData,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14049c390 {
struct Anonymous_namespace_WorldSkyCellSaveData;  // `anonymous_namespace'::WorldSkyCellSaveData
class ScrapHeap;

// BSTArray<`anonymous_namespace'::WorldSkyCellSaveData, BSScrapArrayAllocator>
struct Anonymous_namespace_WorldSkyCellSaveDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_WorldSkyCellSaveDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(`anonymous_namespace'::WorldSkyCellSaveData) */);
}
}   // namespace f4m_14049c390

// @f4 0x14049c3c0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<int,TESObjectCELL *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14049c3d0 {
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

// BSTScatterTableEntry<int, TESObjectCELL*>: one slot of the hash table.
struct IntTESObjectCELLEntry {
    uint32_t key;
    void* value;
    IntTESObjectCELLEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<int, TESObjectCELL*>>
struct IntTESObjectCELLEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* IntTESObjectCELLEntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(IntTESObjectCELLEntry), 0, false);
}
}   // namespace f4m_14049c3d0

// @f4 0x14049c410
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSSimpleList<TESObjectREFR *> *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14049c420 {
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

// BSTScatterTableEntry<uint, BSSimpleList<TESObjectREFR*>*>: one slot of the hash table.
struct UintBSSimpleListTESObjectREFREntry {
    uint32_t key;
    void* value;
    UintBSSimpleListTESObjectREFREntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BSSimpleList<TESObjectREFR*>*>>
struct UintBSSimpleListTESObjectREFREntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_2(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBSSimpleListTESObjectREFREntryAllocator::BSTScatterTableHeapAllocator_Allocate_2(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(UintBSSimpleListTESObjectREFREntry), 0, false);
}
}   // namespace f4m_14049c420

// @f4 0x14049c460
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14049c470 {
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

// BSTScatterTableEntry<uint, BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry {
    uint32_t key;
    void* value;
    UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>*>>
struct UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_3(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntryAllocator::BSTScatterTableHeapAllocator_Allocate_3(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry), 0, false);
}
}   // namespace f4m_14049c470

// @f4 0x14049c4b0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSLocation *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14049c4c0 {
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

// BSTScatterTableEntry<uint, BGSLocation*>: one slot of the hash table.
struct UintBGSLocationEntry {
    uint32_t key;
    void* value;
    UintBGSLocationEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BGSLocation*>>
struct UintBGSLocationEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_4(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBGSLocationEntryAllocator::BSTScatterTableHeapAllocator_Allocate_4(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(UintBGSLocationEntry), 0, false);
}
}   // namespace f4m_14049c4c0

// @f4 0x14049c500
// DFALL<NiTMapItem<TESFile *,TESWorldSpace::OFFSET_DATA *> >::Allocate   nitdefaultallocator.h:30
namespace f4m_14049c510 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* DFALL_Allocate()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, 24, 0, false);
}
}   // namespace f4m_14049c510

// @f4 0x14049c680
// BSTArray<`anonymous namespace'::WorldSkyCellSaveData,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14049c690 {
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
}   // namespace f4m_14049c690

// @f4 0x14049c6b0
// BSTArray<NiPoint3,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14049c6c0 {
// Array whose storage lives behind an allocator header.
struct ScrapArray
{
    void* allocator;    // 0x00
    void* data;         // 0x08
    uint32_t capacity;  // 0x10
    uint32_t pad14;
    uint32_t size;      // 0x18

    void BSTArray_Clear_2(bool freeMemory);
};

void BSScrapArrayAllocator_Deallocate(ScrapArray* array);

// Empties the array, releasing its block first when asked to.
void ScrapArray::BSTArray_Clear_2(bool freeMemory)
{
    if (data)
    {
        if (freeMemory)
            BSScrapArrayAllocator_Deallocate(this);
        size = 0;
    }
}
}   // namespace f4m_14049c6c0

// @f4 0x14049c710
// NiTMapBase<DFALL<NiTMapItem<TESFile *,TESWorldSpace::OFFSET_DATA *> >,TESFile *,TESWorldSpace::OFFSET_DATA *>::ClearValue   nitmapbase.inl:197
namespace f4m_14049c720 {
class WorldSpaceOffsetMap
{
public:
    void NiTMapBase_ClearValue();
};

void WorldSpaceOffsetMap::NiTMapBase_ClearValue()
{
}
}   // namespace f4m_14049c720

// @f4 0x14049c720
// BSTArray<`anonymous namespace'::WorldSkyCellSaveData,BSScrapArrayAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_14049c730 {
struct Arr { void* p0; void* data; };
struct Rec { void* f0; uint32_t f8; uint8_t unknownc[4]; };
// Zeroes count 16-byte records starting at data[index].
void BSTArray_ConstructDefaultItems(Arr* arr, uint32_t index, uint32_t count)
{
    Rec* p = (Rec*)((char*)arr->data + (size_t)index * 16);
    for (uint32_t i = 0; i < count; ++i) {
        if (p) {
            p->f0 = 0;
            p->f8 = 0;
        }
        p = (Rec*)((char*)p + 0x10);
    }
}
}   // namespace f4m_14049c730

// @f4 0x14049c750
// BSTScatterTableKernel<BSTScatterTableTraits<int,TESObjectCELL *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<int,TESObjectCEL   bstscattertable.h:209
namespace f4m_14049c760 {
void BSTScatterTableKernel_ConstructEntry(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        int value = *(int*)apArg3;
        *(int*)apArg1 = value;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}
}   // namespace f4m_14049c760

// @f4 0x14049c770
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSimpleList<TESObjectREFR *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BST   bstscattertable.h:209
namespace f4m_14049c780 {
void BSTScatterTableKernel_ConstructEntry_2(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        int value = *(int*)apArg3;
        *(int*)apArg1 = value;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}
}   // namespace f4m_14049c780

// @f4 0x14049c790
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTSc   bstscattertable.h:209
namespace f4m_14049c7a0 {
void BSTScatterTableKernel_ConstructEntry_3(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        int value = *(int*)apArg3;
        *(int*)apArg1 = value;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}
}   // namespace f4m_14049c7a0

// @f4 0x14049c7b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSLocation *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:209
namespace f4m_14049c7c0 {
void BSTScatterTableKernel_ConstructEntry_4(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        int value = *(int*)apArg3;
        *(int*)apArg1 = value;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}
}   // namespace f4m_14049c7c0

// @f4 0x14049c7d0
// ConcreteFormFactory<TESWorldSpace,74>::Create   tesform.h:210
namespace f4m_14049c7e0 {
class MemoryManager;
class TESWorldSpace;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESWorldSpace* TESWorldSpace_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESWorldSpace, static_cast<ENUM_FORM_ID>(74)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESWorldSpace* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESWorldSpace* ConcreteFormFactory<TESWorldSpace, static_cast<ENUM_FORM_ID>(74)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x2d0;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return TESWorldSpace_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_14049c7e0

// @f4 0x14049c820
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<int,TESObjectCELL *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14049c830 {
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
}   // namespace f4m_14049c830

// @f4 0x14049c860
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSSimpleList<TESObjectREFR *> *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14049c870 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14049c870

// @f4 0x14049c8a0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14049c8b0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14049c8b0

// @f4 0x14049c8e0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSLocation *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14049c8f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_4(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14049c8f0

// @f4 0x14049c920
// DFALL<NiTMapItem<TESFile *,TESWorldSpace::OFFSET_DATA *> >::Deallocate   nitdefaultallocator.h:34
namespace f4m_14049c930 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void DFALL_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14049c930

// @f4 0x14049c960
// NiTMap<TESFile *,TESWorldSpace::OFFSET_DATA *>::DeleteItem   nitmap.inl:33
namespace f4m_14049c970 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_14049c970_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void NiTMap_DeleteItem(void* self, FUN_14049c970_Struct* ptr)
{
    ptr->unk10 = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
}
}   // namespace f4m_14049c970

// @f4 0x14049cb50
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSimpleList<TESObjectREFR *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BST   bstscattertable.h:301
namespace f4m_14049cb60 {
// One entry of the hash map: key, value, chain link.
struct Entry14049cb60 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry14049cb60* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable14049cb60 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry14049cb60* sentinel;   // 10 (end of chain)

    Entry14049cb60* BSTScatterTableKernel_GetAt_4(Entry14049cb60* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry14049cb60* ScatterTable14049cb60::BSTScatterTableKernel_GetAt_4(Entry14049cb60* entries, uint32_t hash, const uint32_t& key)
{
    Entry14049cb60* result = NULL;
    if (entries != NULL)
    {
        Entry14049cb60* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_14049cb60

// @f4 0x14049cbb0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTSc   bstscattertable.h:301
namespace f4m_14049cbc0 {
struct Form;

struct FormEntry
{
    uint32_t formId;
    Form* form;
    FormEntry* next;
};

struct FormTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    FormEntry* chainEnd;
};

FormEntry* BSTScatterTableKernel_GetAt_5(const FormTable* table, FormEntry* entries, uint32_t hash, const uint32_t& formId)
{
    FormEntry* result = 0;
    if (entries)
    {
        const size_t index = static_cast<size_t>(table->capacity - 1) & hash;
        FormEntry* entry = entries + index;
        if (entry && entry->next)
        {
            const uint32_t requested = formId;
            do
            {
                if (entry->formId == requested)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    return result;
}
}   // namespace f4m_14049cbc0

// @f4 0x14049cc10
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSLocation *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:301
namespace f4m_14049cc20 {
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

    TableEntry* BSTScatterTableKernel_GetAt_6(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_6(TableEntry* table, uint32_t hash, const uint32_t& key) const {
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
}   // namespace f4m_14049cc20

// @f4 0x14049cc70
// NiTMapBase<DFALL<NiTMapItem<TESFile *,TESWorldSpace::OFFSET_DATA *> >,TESFile *,TESWorldSpace::OFFSET_DATA *>::GetAt   nitmapbase.inl:148
namespace f4m_14049cc80 {
struct HashNode
{
    HashNode* next;
    void* key;
    void* value;
};

class HashMap
{
public:
    virtual ~HashMap();
    virtual uint32_t Hash(void* key);
    virtual bool KeysEqual(void* key, void* nodeKey);

    uint64_t unk08;
    HashNode** buckets;

    bool NiTMapBase_GetAt(void* key, void** outValue);
};

bool HashMap::NiTMapBase_GetAt(void* key, void** outValue)
{
    uint32_t index = Hash(key);
    for (HashNode* node = buckets[index]; node; node = node->next) {
        if (KeysEqual(key, node->key)) {
            *outValue = node->value;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14049cc80

// @f4 0x14049ccf0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSSimpleList<TESObjectREFR *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:1133
namespace f4m_14049cd00 {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace f4m_14049cd00

// @f4 0x14049cd80
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScat   bstscattertable.h:1133
namespace f4m_14049cd90 {
void BSCRC32_GenerateCRC(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_14049cd90
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_14049cd90* next;
};

struct HashMap_14049cd90
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_14049cd90* sentinel;
    uint64_t unk18;
    HashMapEntry_14049cd90* entries;
};

bool BSTScatterTableBase_GetAtImpl_2(const HashMap_14049cd90* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, a_key, 0);

    const HashMapEntry_14049cd90* found = 0;
    if (a_map->entries) {
        const HashMapEntry_14049cd90* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_14049cd90

// @f4 0x14049ce10
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSLocation *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1133
namespace f4m_14049ce20 {
void BSCRC32_GenerateCRC(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_14049ce20
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_14049ce20* next;
};

struct HashMap_14049ce20
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_14049ce20* sentinel;
    uint64_t unk18;
    HashMapEntry_14049ce20* entries;
};

bool BSTScatterTableBase_GetAtImpl_3(const HashMap_14049ce20* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, a_key, 0);

    const HashMapEntry_14049ce20* found = 0;
    if (a_map->entries) {
        const HashMapEntry_14049ce20* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_14049ce20

// @f4 0x14049cef0
// ConcreteFormFactory<TESWorldSpace,74>::GetFormID   tesform.h:219
namespace f4m_14049cf00 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESWorldSpace factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESWorldSpaceFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x4a);
}
}   // namespace f4m_14049cf00

// @f4 0x14049cf00
// ConcreteFormFactory<TESWorldSpace,74>::GetFormName   tesform.h:215
namespace f4m_14049cf10 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14049cf10

// @f4 0x14049cf10
// TESWorldSpace::GetMaxHeightCellDims   tesworldspace.h:800
namespace f4m_14049cf20 {
struct Obj {
    char m_pad_0x0[0x2c8];
    void* m_value;
};

void* TESWorldSpace_GetMaxHeightCellDims(Obj* self) { return self->m_value; }
}   // namespace f4m_14049cf20

// @f4 0x14049cf20
// TESWorldSpace::GetMaxHeightData   tesworldspace.h:801
namespace f4m_14049cf30 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's member at +0x8.  src: reasoned name
struct Part {
    char unknown000[0x8];
    Member member;
};

// An object with an optional part at +0x2c8.  src: reasoned name
struct Owner {
    char unknown000[0x2c8];
    Part* part;

    Member* TESWorldSpace_GetMaxHeightData() const;
};

// The part's member, or the default when there is no part.
Member* Owner::TESWorldSpace_GetMaxHeightData() const
{
    return part ? &part->member : 0;
}
}   // namespace f4m_14049cf30

// @f4 0x14049cf40
// BSTScatterTableKernel<BSTScatterTableTraits<int,TESObjectCELL *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<int,TESObjectCEL   bstscattertable.h:236
namespace f4m_14049cf50 {
// BSTScatterTableEntry<int, TESObjectCELL*>: one slot of the hash table.
struct IntTESObjectCELLEntry {
    uint32_t key;
    void* value;
    IntTESObjectCELLEntry* next;
};

// BSTScatterTableKernel for keys int and values TESObjectCELL*: the counts of a hash table.
struct IntTESObjectCELLEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    IntTESObjectCELLEntry* BSTScatterTableKernel_GetNewEntry_4(IntTESObjectCELLEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
IntTESObjectCELLEntry* IntTESObjectCELLEntryKernel::BSTScatterTableKernel_GetNewEntry_4(IntTESObjectCELLEntry* entries)
{
    IntTESObjectCELLEntry* entry = nullptr;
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
}   // namespace f4m_14049cf50

// @f4 0x14049cfa0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSimpleList<TESObjectREFR *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BST   bstscattertable.h:236
namespace f4m_14049cfb0 {
// BSTScatterTableEntry<uint, BSSimpleList<TESObjectREFR*>*>: one slot of the hash table.
struct UintBSSimpleListTESObjectREFREntry {
    uint32_t key;
    void* value;
    UintBSSimpleListTESObjectREFREntry* next;
};

// BSTScatterTableKernel for keys uint and values BSSimpleList<TESObjectREFR*>*: the counts of a hash table.
struct UintBSSimpleListTESObjectREFREntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSSimpleListTESObjectREFREntry* BSTScatterTableKernel_GetNewEntry(UintBSSimpleListTESObjectREFREntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSSimpleListTESObjectREFREntry* UintBSSimpleListTESObjectREFREntryKernel::BSTScatterTableKernel_GetNewEntry(UintBSSimpleListTESObjectREFREntry* entries)
{
    UintBSSimpleListTESObjectREFREntry* entry = nullptr;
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
}   // namespace f4m_14049cfb0

// @f4 0x14049d000
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTSc   bstscattertable.h:236
namespace f4m_14049d010 {
// BSTScatterTableEntry<uint, BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry {
    uint32_t key;
    void* value;
    UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>*: the counts of a hash table.
struct UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry* BSTScatterTableKernel_GetNewEntry_2(UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry* UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntryKernel::BSTScatterTableKernel_GetNewEntry_2(UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry* entries)
{
    UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry* entry = nullptr;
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
}   // namespace f4m_14049d010

// @f4 0x14049d060
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSLocation *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:236
namespace f4m_14049d070 {
// BSTScatterTableEntry<uint, BGSLocation*>: one slot of the hash table.
struct UintBGSLocationEntry {
    uint32_t key;
    void* value;
    UintBGSLocationEntry* next;
};

// BSTScatterTableKernel for keys uint and values BGSLocation*: the counts of a hash table.
struct UintBGSLocationEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBGSLocationEntry* BSTScatterTableKernel_GetNewEntry_3(UintBGSLocationEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBGSLocationEntry* UintBGSLocationEntryKernel::BSTScatterTableKernel_GetNewEntry_3(UintBGSLocationEntry* entries)
{
    UintBGSLocationEntry* entry = nullptr;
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
}   // namespace f4m_14049d070

// @f4 0x14049d0c0
// NiTMapBase<DFALL<NiTMapItem<TESFile *,TESWorldSpace::OFFSET_DATA *> >,TESFile *,TESWorldSpace::OFFSET_DATA *>::GetNext   nitmapbase.inl:214
namespace f4m_14049d0d0 {
// A hash map with chained buckets.  src: modding community (NiTMapBase shape; key and value are 8 bytes here)
class NiTMapBase {
public:
    // One key and value in a bucket's chain.
    struct Item {
        Item* next;
        void* key;
        void* value;
    };

    virtual void Unknown0();
    virtual uint32_t KeyToHashIndex(void* key) const;

    void NiTMapBase_GetNext(Item*& position, void*& key, void*& value) const;

    uint32_t hashSize;
    Item** hashTable;
};

// Returns the key and value at the position and moves the position on to the next item: the next in the same
// bucket, else the first of the next bucket that has any, else null.
void NiTMapBase::NiTMapBase_GetNext(Item*& position, void*& key, void*& value) const
{
    Item* item = position;
    key = item->key;
    value = item->value;
    if (item->next) {
        position = item->next;
        return;
    }

    uint32_t index = KeyToHashIndex(item->key);
    for (++index; index < hashSize; ++index) {
        item = hashTable[index];
        if (item) {
            position = item;
            return;
        }
    }
    position = 0;
}
}   // namespace f4m_14049d0d0

// @f4 0x14049d330
// BSTArray<`anonymous namespace'::WorldSkyCellSaveData,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14049d340 {
struct DispatchView14049d340 { const void* dispatch; void* receiver; };
extern const char DAT_142c49db8[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView14049d340* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve(void* self, uint32_t index)
{
    DispatchView14049d340 view = { DAT_142c49db8, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, index, 0x10);
}
}   // namespace f4m_14049d340

// @f4 0x14049d370
// BSTArray<`anonymous namespace'::WorldSkyCellSaveData,BSScrapArrayAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_14049d380 {
extern unsigned char DAT_142c49db8[];
bool BSTArrayBase_InitialReserve(void*, void*, int, int);

class BSScrapArrayAllocator {
public:
    void* unk0;
    void* data;
    uint32_t capacity;
};

struct WorldSkyCellSaveData {
    void* m0;
    int m8;
};

class BSTArray {
public:
    BSScrapArrayAllocator allocator;
    uint32_t size;
};

struct Functor {
    void* vtbl;
    void* allocator;
};

bool BSTArray_InitialSetup(BSTArray* self, unsigned int aiReserveSize, unsigned int aiInitialSize)
{
    unsigned int maxSize = aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize;
    self->size = 0;
    Functor functor;
    functor.vtbl = &DAT_142c49db8;
    functor.allocator = self;
    bool result = BSTArrayBase_InitialReserve(&self->size, &functor, maxSize, 16);
    if (result && aiInitialSize != 0)
    {
        WorldSkyCellSaveData* p = (WorldSkyCellSaveData*)self->allocator.data;
        uint64_t count = aiInitialSize;
        do
        {
            if (p != nullptr)
            {
                p->m0 = nullptr;
                p->m8 = 0;
            }
            p = (WorldSkyCellSaveData*)((uint8_t*)p + 16);
        } while (--count != 0);
        self->size = aiInitialSize;
    }
    return result;
}
}   // namespace f4m_14049d380

// @f4 0x14049d480
// NiTMapBase<DFALL<NiTMapItem<TESFile *,TESWorldSpace::OFFSET_DATA *> >,TESFile *,TESWorldSpace::OFFSET_DATA *>::IsKeysEqual   nitmapbase.inl:181
namespace f4m_14049d490 {
bool NiTMapBase_IsKeysEqual(const void* context, const void* left, const void* right)
{
    return left == right;
}
}   // namespace f4m_14049d490

// @f4 0x14049d5d0
// NiTMapBase<DFALL<NiTMapItem<TESFile *,TESWorldSpace::OFFSET_DATA *> >,TESFile *,TESWorldSpace::OFFSET_DATA *>::KeyToHashIndex   nitmapbase.inl:171
namespace f4m_14049d5e0 {
unsigned int NiTMapBase_KeyToHashIndex(char* apThis, unsigned __int64 auiKey)
{
	return static_cast<unsigned int>(auiKey % *reinterpret_cast<unsigned int*>(apThis + 8));
}
}   // namespace f4m_14049d5e0

// @f4 0x14049d5e0
// NiTMap<TESFile *,TESWorldSpace::OFFSET_DATA *>::NewItem   nitmap.inl:26
namespace f4m_14049d5f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* NiTMap_NewItem()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, 24, 0, false);
}
}   // namespace f4m_14049d5f0

// @f4 0x14049d620
// BSTScatterTableKernel<BSTScatterTableTraits<int,TESObjectCELL *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<int,TESObjectCEL   bstscattertable.h:148
namespace f4m_14049d630 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_14049d630

// @f4 0x14049d630
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSimpleList<TESObjectREFR *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BST   bstscattertable.h:148
namespace f4m_14049d640 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_14049d640

// @f4 0x14049d640
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTSc   bstscattertable.h:148
namespace f4m_14049d650 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_14049d650

// @f4 0x14049d650
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSLocation *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:148
namespace f4m_14049d660 {
void BSTScatterTableKernel_NoOpFunctor_4()
{
}
}   // namespace f4m_14049d660

// @f4 0x14049d660
// FindClosestLandingZoneFunctor::QClosestCrashMarker   tesworldspace.cpp:3437
namespace f4m_14049d670 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* FindClosestLandingZoneFunctor_QClosestCrashMarker(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_14049d670

// @f4 0x14049d670
// FindClosestLandingZoneFunctor::QClosestCrashMarkerDistanceSquared   tesworldspace.cpp:3440
namespace f4m_14049d680 {
// src: reasoned name - the owner of the float this accessor returns.
class FieldHolder
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    float unk18;
};

float FindClosestLandingZoneFunctor_QClosestCrashMarkerDistanceSquared(FieldHolder* object)
{
    return object->unk18;
}
}   // namespace f4m_14049d680

// @f4 0x14049d680
// FindClosestLandingZoneFunctor::QClosestLandMarker   tesworldspace.cpp:3436
namespace f4m_14049d690 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FindClosestLandingZoneFunctor_QClosestLandMarker(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_14049d690

// @f4 0x14049d690
// FindClosestLandingZoneFunctor::QClosestLandMarkerDistanceSquared   tesworldspace.cpp:3439
namespace f4m_14049d6a0 {
// src: reasoned name - the owner of the float this accessor returns.
class TimedValueHolder
{
public:
    uint64_t unk00;
    float unk08;
    float unk0C;
};

float FindClosestLandingZoneFunctor_QClosestLandMarkerDistanceSquared(TimedValueHolder* object)
{
    return object->unk0C;
}
}   // namespace f4m_14049d6a0

// @f4 0x14049d6a0
// FindClosestPerchFunctor::QClosestPerch   tesworldspace.cpp:3548
namespace f4m_14049d6b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FindClosestPerchFunctor_QClosestPerch(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_14049d6b0

// @f4 0x14049d6b0
// TESObjectREFR::QDragonCrashMarkerUsed   tesobjectrefr.h:2104
namespace f4m_14049d6c0 {
struct Flags
{
	char pad00[0x18];
	unsigned char ucLow : 4;
	unsigned char ucField : 1;
};

bool TESObjectREFR_QDragonCrashMarkerUsed(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_14049d6c0

// @f4 0x14049d6c0
// BSTScatterTableDefaultKVStorage<unsigned int,BSSimpleList<TESObjectREFR *> *>::QKey   bstscattertable.h:1615
namespace f4m_14049d6d0 {
// Returns the pointer it is given, unchanged.
void* BSTScatterTableDefaultKVStorage_QKey(void* object)
{
    return object;
}
}   // namespace f4m_14049d6d0

// @f4 0x14049d6d0
// BSTScatterTableDefaultKVStorage<unsigned int,BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator> *>::QKey   bstscattertable.h:1615
namespace f4m_14049d6e0 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_2(void* self) { return self; }
}   // namespace f4m_14049d6e0

// @f4 0x14049d6e0
// BSTScatterTableDefaultKVStorage<unsigned int,BGSLocation *>::QKey   bstscattertable.h:1615
namespace f4m_14049d6f0 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_3(void* self) { return self; }
}   // namespace f4m_14049d6f0

// @f4 0x14049d6f0
// BSTScatterTableEntry<unsigned int,BSSimpleList<TESObjectREFR *> *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_14049d700 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey(void* self) { return self; }
}   // namespace f4m_14049d700

// @f4 0x14049d700
// BSTScatterTableEntry<unsigned int,BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_14049d710 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_2(void* self) { return self; }
}   // namespace f4m_14049d710

// @f4 0x14049d710
// BSTScatterTableEntry<unsigned int,BGSLocation *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_14049d720 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_3(void* self) { return self; }
}   // namespace f4m_14049d720

// @f4 0x14049d720
// BSTHashMapBase<BSTHashMapTraits<int,TESObjectCELL *,BSTDefaultScatterTable<int,TESObjectCELL *> > >::QSize   bsthashmap.h:309
namespace f4m_14049d730 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_14049d730

// @f4 0x14049d730
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSSimpleList<TESObjectREFR *> *,BSTDefaultScatterTable<unsigned int,BSSimpleList<TESObjectREFR *> *> > >::QSize   bsthashmap.h:309
namespace f4m_14049d740 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_2(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_14049d740

// @f4 0x14049d740
// BSTScatterTableBase<BSTScatterTableTraits<int,TESObjectCELL *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<int,TESObjectCELL    bstscattertable.h:1243
namespace f4m_14049d750 {
struct Record_14049d750
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl(const Record_14049d750* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_14049d750

// @f4 0x14049d750
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSSimpleList<TESObjectREFR *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:1243
namespace f4m_14049d760 {
struct Record_14049d760
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_2(const Record_14049d760* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_14049d760

// @f4 0x14049d760
// BSTScatterTableKernel<BSTScatterTableTraits<int,TESObjectCELL *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<int,TESObjectCEL   bstscattertable.h:163
namespace f4m_14049d770 {
// src: reasoned name

extern unsigned char DAT_1436eb460[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_1436eb460;
}
}   // namespace f4m_14049d770

// @f4 0x14049d770
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSimpleList<TESObjectREFR *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BST   bstscattertable.h:163
namespace f4m_14049d780 {
// src: reasoned name

extern unsigned char DAT_1436eb468[];

void* BSTScatterTableKernel_QTerminatorAddr_2()
{
    return DAT_1436eb468;
}
}   // namespace f4m_14049d780

// @f4 0x14049d780
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTSc   bstscattertable.h:163
namespace f4m_14049d790 {
// src: reasoned name

extern unsigned char DAT_1436eb464[];

void* BSTScatterTableKernel_QTerminatorAddr_3()
{
    return DAT_1436eb464;
}
}   // namespace f4m_14049d790

// @f4 0x14049d790
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSLocation *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:163
namespace f4m_14049d7a0 {
// src: reasoned name

extern unsigned char DAT_1436eb46c[];

void* BSTScatterTableKernel_QTerminatorAddr_4()
{
    return DAT_1436eb46c;
}
}   // namespace f4m_14049d7a0

// @f4 0x14049d7a0
// BSTScatterTableDefaultKVStorage<unsigned int,BSSimpleList<TESObjectREFR *> *>::QValue   bstscattertable.h:1616
namespace f4m_14049d7b0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14049d7b0

// @f4 0x14049d7b0
// BSTScatterTableDefaultKVStorage<unsigned int,BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator> *>::QValue   bstscattertable.h:1616
namespace f4m_14049d7c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14049d7c0

// @f4 0x14049d7c0
// BSTScatterTableDefaultKVStorage<unsigned int,BGSLocation *>::QValue   bstscattertable.h:1616
namespace f4m_14049d7d0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14049d7d0

// @f4 0x14049d7d0
// BSTScatterTableEntry<unsigned int,BSSimpleList<TESObjectREFR *> *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_14049d7e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14049d7e0

// @f4 0x14049d7e0
// BSTScatterTableEntry<unsigned int,BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_14049d7f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14049d7f0

// @f4 0x14049d7f0
// BSTScatterTableEntry<unsigned int,BGSLocation *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_14049d800 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14049d800

// @f4 0x14049d800
// BSTScatterTableBase<BSTScatterTableTraits<int,TESObjectCELL *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<int,TESObjectCELL    bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14049d810 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_4(unsigned char* table, void* entries, uint32_t hash, const void* item);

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
                BSTScatterTableKernel_SetAt_4(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14049d810
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14049d910
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSSimpleList<TESObjectREFR *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14049d920 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_5(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void BSTScatterTableBase_Rehash_2(unsigned char* table)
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
                BSTScatterTableKernel_SetAt_5(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14049d920
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14049da20
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScat   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14049da30 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_6(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void BSTScatterTableBase_Rehash_3(unsigned char* table)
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
                BSTScatterTableKernel_SetAt_6(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14049da30
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14049db30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSLocation *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14049db40 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_7(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void BSTScatterTableBase_Rehash_4(unsigned char* table)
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
                BSTScatterTableKernel_SetAt_7(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14049db40
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14049dc40
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator> *,BSTDefaultScatterTable<unsigned int,BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator> *>    bsthashmap.h:238
namespace f4m_14049dc50 {
struct UnkMap_14049dc50
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_14049dc50
{
    uint64_t unk00;
    UnkMap_14049dc50 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_2(UnkMap_14049dc50* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove(UnkOwner_14049dc50* a_this, const uint32_t* a_key)
{
    UnkMap_14049dc50* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_2(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_14049dc50

// @f4 0x14049dc90
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BGSLocation *,BSTDefaultScatterTable<unsigned int,BGSLocation *> > >::Remove   bsthashmap.h:238
namespace f4m_14049dca0 {
struct UnkMap_14049dca0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_14049dca0
{
    uint64_t unk00;
    UnkMap_14049dca0 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_3(UnkMap_14049dca0* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_2(UnkOwner_14049dca0* a_this, const uint32_t* a_key)
{
    UnkMap_14049dca0* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_3(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_14049dca0

// @f4 0x14049dce0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTSc   bstscattertable.h:691
namespace f4m_14049dcf0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_2(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_2(self, a, b, c, scratch);
}
}   // namespace f4m_14049dcf0

// @f4 0x14049dd00
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSLocation *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:691
namespace f4m_14049dd10 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_3(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_2(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_3(self, a, b, c, scratch);
}
}   // namespace f4m_14049dd10

// @f4 0x14049dd20
// NiTMapBase<DFALL<NiTMapItem<TESFile *,TESWorldSpace::OFFSET_DATA *> >,TESFile *,TESWorldSpace::OFFSET_DATA *>::RemoveAll   nitmapbase.inl:130
namespace f4m_14049dd30 {
struct MapItem_14049dd30
{
    MapItem_14049dd30* next; // 0x00
};

// src: modding community (NiTMapBase)
struct NiTMapBase_14049dd30
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void ClearValue(MapItem_14049dd30* item); // slot 4
    virtual void unk05();
    virtual void FreeItem(MapItem_14049dd30* item);   // slot 6

    void NiTMapBase_RemoveAll();

    uint32_t            hashSize; // 0x08
    MapItem_14049dd30** buckets;  // 0x10
    uint32_t            count;    // 0x18
};

// Removes and frees every item.
void NiTMapBase_14049dd30::NiTMapBase_RemoveAll()
{
    for (uint32_t i = 0; i < hashSize; ++i)
    {
        while (buckets[i])
        {
            MapItem_14049dd30* item = buckets[i];
            buckets[i] = item->next;
            ClearValue(item);
            FreeItem(item);
        }
    }
    count = 0;
}
}   // namespace f4m_14049dd30

// @f4 0x14049ddd0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScat   bstscattertable.h:1159
namespace f4m_14049dde0 {
struct UnkMap_14049dde0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_2(UnkMap_14049dde0* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl(UnkMap_14049dde0* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_2(map, map->entries, hash, key, &found);
}
}   // namespace f4m_14049dde0

// @f4 0x14049de20
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSLocation *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1159
namespace f4m_14049de30 {
struct UnkMap_14049de30
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_3(UnkMap_14049de30* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_2(UnkMap_14049de30* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_3(map, map->entries, hash, key, &found);
}
}   // namespace f4m_14049de30

// @f4 0x14049ded0
// BSTScatterTableKernel<BSTScatterTableTraits<int,TESObjectCELL *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<int,TESObjectCEL   bstscattertable.h:370
namespace f4m_14049dee0 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_4(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_4(table, entries);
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
}   // namespace f4m_14049dee0

// @f4 0x14049e020
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSimpleList<TESObjectREFR *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BST   bstscattertable.h:370
namespace f4m_14049e030 {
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
bool BSTScatterTableKernel_SetAt_5(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
}   // namespace f4m_14049e030

// @f4 0x14049e170
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTSc   bstscattertable.h:370
namespace f4m_14049e180 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_6(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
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
}   // namespace f4m_14049e180

// @f4 0x14049e2c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSLocation *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:370
namespace f4m_14049e2d0 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_3(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_7(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_3(table, entries);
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
}   // namespace f4m_14049e2d0

// @f4 0x14049e410
// NiTMapBase<DFALL<NiTMapItem<TESFile *,TESWorldSpace::OFFSET_DATA *> >,TESFile *,TESWorldSpace::OFFSET_DATA *>::SetAt   nitmapbase.inl:53
namespace f4m_14049e420 {
struct Entry{Entry* next;void* key;void* value;};
struct Map{virtual void slot0();virtual unsigned Hash(void*);virtual bool Equal(void*,void*);virtual void Set(Entry*,void*,void*);virtual void slot4();virtual Entry* Allocate();unsigned capacity;Entry** buckets;unsigned count;void NiTMapBase_SetAt(void*,void*);};
void Map::NiTMapBase_SetAt(void* key,void* value){unsigned index=Hash(key);Entry* item=buckets[index];while(item){if(Equal(key,item->key)){item->value=value;return;}item=item->next;}item=Allocate();Set(item,key,value);item->next=buckets[index];buckets[index]=item;++count;}
}   // namespace f4m_14049e420

// @f4 0x14049e4f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSSimpleList<TESObjectREFR *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:1077
namespace f4m_14049e500 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14049e500
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14049e500* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_2(HashMap_14049e500* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_4(HashMap_14049e500* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_2(map);
    }
}
}   // namespace f4m_14049e500

// @f4 0x14049e580
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScat   bstscattertable.h:1077
namespace f4m_14049e590 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14049e590
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_14049e590* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_3(HashMap_14049e590* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_5(HashMap_14049e590* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_3(map);
    }
}
}   // namespace f4m_14049e590

// @f4 0x14049e610
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSLocation *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1077
namespace f4m_14049e620 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14049e620
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_14049e620* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_4(HashMap_14049e620* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_6(HashMap_14049e620* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_4(map);
    }
}
}   // namespace f4m_14049e620

// @f4 0x14049e6c0
// BSTArray<`anonymous namespace'::WorldSkyCellSaveData,BSScrapArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_14049e6d0 {
struct Element_14049e6d0
{
	Element_14049e6d0() : ptr(0), value(0) {}

	void* ptr;              // 0x00
	uint32_t value;         // 0x08
	uint32_t pad0c;
};

class ElementArray_14049e6d0
{
public:
	bool BSTArray_SetSize(uint32_t newSize);

	void ConstructItems(uint32_t index, uint32_t count)
	{
		Element_14049e6d0* item = data + index;
		if (count)
		{
			uint64_t i = count;
			do
			{
				new (item) Element_14049e6d0();
				++item;
			} while (--i);
		}
	}

	void* pad00;
	Element_14049e6d0* data;    // 0x08
	uint32_t capacity;          // 0x10
	uint32_t pad14;
	uint32_t size;              // 0x18
};

bool BSScrapArrayAllocator_Allocate(void* allocator, uint32_t count, uint32_t itemSize) throw();
bool BSScrapArrayAllocator_Reallocate(void* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize) throw();

bool ElementArray_14049e6d0::BSTArray_SetSize(uint32_t newSize)
{
	bool ok = true;
	if (newSize == 0)
	{
		if (data)
			size = newSize;
	}
	else
	{
		uint32_t cur = size;
		if (newSize == cur)
		{
			ok = true;
		}
		else if (newSize > capacity)
		{
			if (capacity == 0)
				ok = BSScrapArrayAllocator_Allocate(this, newSize, sizeof(Element_14049e6d0));
			else
				ok = BSScrapArrayAllocator_Reallocate(this, newSize, cur, 0, 0, sizeof(Element_14049e6d0));
			if (ok)
				ConstructItems(size, newSize - size);
		}
		else if (newSize >= cur)
		{
			ConstructItems(cur, newSize - cur);
		}
	}
	if (ok)
		size = newSize;
	return ok;
}
}   // namespace f4m_14049e6d0

// @f4 0x14049e870
// NiTMapBase<DFALL<NiTMapItem<TESFile *,TESWorldSpace::OFFSET_DATA *> >,TESFile *,TESWorldSpace::OFFSET_DATA *>::SetValue   nitmapbase.inl:189
namespace f4m_14049e880 {
class TESFile;
class TESWorldSpace
{
public:
    struct OFFSET_DATA;
};

struct WorldOffsetMapItem
{
    WorldOffsetMapItem* next;
    TESFile* key;
    TESWorldSpace::OFFSET_DATA* value;
};

class WorldOffsetMap
{
public:
    void NiTMapBase_SetValue(WorldOffsetMapItem* item, TESFile* file, TESWorldSpace::OFFSET_DATA* offsets);
};

void WorldOffsetMap::NiTMapBase_SetValue(WorldOffsetMapItem* item, TESFile* file, TESWorldSpace::OFFSET_DATA* offsets)
{
    item->key = file;
    item->value = offsets;
}
}   // namespace f4m_14049e880

// @f4 0x14049e880
// BSTHashMapBase<BSTHashMapTraits<int,TESObjectCELL *,BSTDefaultScatterTable<int,TESObjectCELL *> > >::begin   bsthashmap.h:349
namespace f4m_14049e890 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    struct ConstIterator
    {
        ConstIterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        ConstIterator(entry_type* apEntry, entry_type* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        // The end position.
        explicit ConstIterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        __forceinline bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        ConstIterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const ConstIterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    __forceinline ConstIterator begin() const
    {
        ConstIterator kIter(pEntries, uiCapacity);
        return ConstIterator(kIter.pEntry, kIter.pEnd);
    }
    ConstIterator end() const { return ConstIterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        ConstIterator it = begin();
        ConstIterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
                                                       BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef Table table_type;
};

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Traits>
class BSTHashMapBase : public BSTScatterTableDefaultHashPolicy<typename Traits::key_type>, public BSTScatterTableDefaultKVStorage,
                       public Traits::table_type
{
public:
    typedef typename Traits::table_type table_type;
    typename table_type::ConstIterator begin() const;
};

class TESObjectCELL;

typedef BSTHashMapBase<BSTHashMapTraits<int, TESObjectCELL*, BSTDefaultScatterTable<int, TESObjectCELL*> > > CellMap;

// src: PC_PDB_2019 0x14049e890
template <>
CellMap::table_type::ConstIterator CellMap::begin() const
{
    return table_type::begin();
}
}   // namespace f4m_14049e890

// @f4 0x14049e8c0
// BSTHashMapBase<BSTHashMapTraits<int,TESObjectCELL *,BSTDefaultScatterTable<int,TESObjectCELL *> > >::begin   bsthashmap.h:354
namespace f4m_14049e8d0 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    struct ConstIterator
    {
        ConstIterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        ConstIterator(entry_type* apEntry, entry_type* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        // The end position.
        explicit ConstIterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        __forceinline bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        ConstIterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const ConstIterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    __forceinline ConstIterator begin() const
    {
        ConstIterator kIter(pEntries, uiCapacity);
        return ConstIterator(kIter.pEntry, kIter.pEnd);
    }
    ConstIterator end() const { return ConstIterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        ConstIterator it = begin();
        ConstIterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
                                                       BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef Table table_type;
};

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Traits>
class BSTHashMapBase : public BSTScatterTableDefaultHashPolicy<typename Traits::key_type>, public BSTScatterTableDefaultKVStorage,
                       public Traits::table_type
{
public:
    typedef typename Traits::table_type table_type;
    typename table_type::ConstIterator BSTHashMapBase_begin() const;
};

class TESObjectCELL;

typedef BSTHashMapBase<BSTHashMapTraits<int, TESObjectCELL*, BSTDefaultScatterTable<int, TESObjectCELL*> > > CellMap;

// src: PC_PDB_2019 0x14049e8d0 (signature; the named copy is bound separately)
template <>
CellMap::table_type::ConstIterator CellMap::BSTHashMapBase_begin() const
{
    return table_type::begin();
}
}   // namespace f4m_14049e8d0

// @f4 0x14049e900
// BSTHashMapBase<BSTHashMapTraits<int,TESObjectCELL *,BSTDefaultScatterTable<int,TESObjectCELL *> > >::end   bsthashmap.h:362
namespace f4m_14049e910 {
void** BSTHashMapBase_end(char* apThis, void** apOut)
{
	char* pBase = *reinterpret_cast<char**>(apThis + 0x28);
	if (pBase)
	{
		char* pEnd = pBase + *reinterpret_cast<unsigned int*>(apThis + 0xc) * 24ull;
		apOut[0] = pEnd;
		apOut[1] = pEnd;
		return apOut;
	}
	apOut[0] = 0;
	apOut[1] = 0;
	return apOut;
}
}   // namespace f4m_14049e910

// @f4 0x14049e930
// BSTHashMapBase<BSTHashMapTraits<int,TESObjectCELL *,BSTDefaultScatterTable<int,TESObjectCELL *> > >::end   bsthashmap.h:370
namespace f4m_14049e940 {
void** BSTHashMapBase_end_2(char* apThis, void** apOut)
{
	char* pBase = *reinterpret_cast<char**>(apThis + 0x28);
	if (pBase)
	{
		char* pEnd = pBase + *reinterpret_cast<unsigned int*>(apThis + 0xc) * 24ull;
		apOut[0] = pEnd;
		apOut[1] = pEnd;
		return apOut;
	}
	apOut[0] = 0;
	apOut[1] = 0;
	return apOut;
}
}   // namespace f4m_14049e940

// @f4 0x1429ceac0
// `dynamic initializer for 'TESWorldSpace::PersistentDataLock''   tesworldspace.cpp:115
namespace f4m_1429cead0 {
extern int DAT_1459d97e4;

void init_PersistentDataLock()
{
    DAT_1459d97e4 = 0;
}
}   // namespace f4m_1429cead0

// @f4 0x1429cead0
// `anonymous namespace'::`dynamic initializer for 'CellMapLock''   tesworldspace.cpp:101
namespace f4m_1429ceae0 {
extern int DAT_1459d97dc;

void init_CellMapLock()
{
    DAT_1459d97dc = 0;
}
}   // namespace f4m_1429ceae0

// @f4 0x1429ceae0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429ceaf0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429ceaf0

// @f4 0x1429ceb00
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429ceb10 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429ceb10

// @f4 0x1429ceb20
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429ceb30 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429ceb30

// @f4 0x1429ceb30
// `dynamic initializer for 'WorldSpaceDLC03_DO''   tesworldspace.cpp:96
namespace f4m_1429ceb40 {
extern unsigned char WorldSpaceDLC03_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WorldSpaceDLC03_DO();

void init_WorldSpaceDLC03_DO()
{
    BGSDefaultObject_ctor(WorldSpaceDLC03_DO_f, "WorldSpaceDLC03_DO", 0x4a, "World space for Far Harbor");
    atexit_f(destroy_WorldSpaceDLC03_DO);
}
}   // namespace f4m_1429ceb40

// @f4 0x1429ceb70
// `dynamic initializer for 'bCheckCellOffsetsOnInit''   tesworldspace.cpp:116
namespace f4m_1429ceb80 {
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
extern Setting bCheckCellOffsetsOnInit_f;   // INISetting "bCheckCellOffsetsOnInit:General"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bCheckCellOffsetsOnInit();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bCheckCellOffsetsOnInit:General": registers it with the INISettingCollection.
// src: STRING "bCheckCellOffsetsOnInit:General" (the key of the setting at bCheckCellOffsetsOnInit_f)
void InitINISetting_bCheckCellOffsetsOnInit_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&bCheckCellOffsetsOnInit_f);
    etMemContextS = uiSaved;
    atexit_f(destroy_bCheckCellOffsetsOnInit);
}
}   // namespace f4m_1429ceb80

// @f4 0x1429cebd0
// `anonymous namespace'::`dynamic initializer for 'bDisableLargeRefs''   tesworldspace.cpp:106
namespace f4m_1429cebe0 {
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
extern Setting DAT_1436eb250;   // INISetting "bDisableLargeRefs:General"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bDisableLargeRefs();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDisableLargeRefs:General": registers it with the INISettingCollection.
// src: STRING "bDisableLargeRefs:General" (the key of the setting at DAT_1436eb250)
void InitINISetting_bDisableLargeRefs_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_1436eb250);
    etMemContextS = uiSaved;
    atexit_f(destroy_bDisableLargeRefs);
}
}   // namespace f4m_1429cebe0

// @f4 0x1429cec30
// `dynamic initializer for 'bExternalLODDataFiles''   tesworldspace.cpp:111
namespace f4m_1429cec40 {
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
extern Setting bExternalLODDataFiles_f;   // INISetting "bExternalLODDataFiles:General"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bExternalLODDataFiles();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bExternalLODDataFiles:General": registers it with the INISettingCollection.
// src: STRING "bExternalLODDataFiles:General" (the key of the setting at bExternalLODDataFiles_f)
void InitINISetting_bExternalLODDataFiles_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&bExternalLODDataFiles_f);
    etMemContextS = uiSaved;
    atexit_f(destroy_bExternalLODDataFiles);
}
}   // namespace f4m_1429cec40

// @f4 0x1429cec90
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429ceca0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429ceca0

// @f4 0x1429ced20
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429ced30 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429ced30

// @f4 0x1429ced40
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429ced50 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429ced50

// @f4 0x1429ced60
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429ced70 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429ced70

// @f4 0x1429cede0
// `anonymous namespace'::`dynamic initializer for 'pLowDrawName''   tesworldspace.cpp:4328
namespace f4m_1429cedf0 {
class BSFixedString;

extern BSFixedString pLowDrawName_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_pLowDrawName();
extern int atexit_f(void (*cleanup)());

void init_pLowDrawName()
{
    BSFixedString_ctor(&pLowDrawName_f, "LowMaxHeightNode");
    atexit_f(destroy_pLowDrawName);
}
}   // namespace f4m_1429cedf0

// @f4 0x1429cee10
// `anonymous namespace'::`dynamic initializer for 'pLowMaxHeightPath''   tesworldspace.cpp:4327
namespace f4m_1429cee20 {
extern unsigned char pLowMaxHeightPath_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void destroy_pLowMaxHeightPath();

void init_pLowMaxHeightPath()
{
    BSFixedString_ctor(pLowMaxHeightPath_f, "Data\\MaxHeights");
    atexit_f(destroy_pLowMaxHeightPath);
}
}   // namespace f4m_1429cee20

// @f4 0x1429cee40
// `anonymous namespace'::`dynamic initializer for 'sWorldSpaceFactory''   tesworldspace.cpp:100
namespace f4m_1429cee50 {
extern unsigned char sWorldSpaceFactory_f[];
void IFormFactory_RegisterFormFactory(unsigned char, void*);
void atexit_f(void (*)());
void destroy_sWorldSpaceFactory();

void init_sWorldSpaceFactory()
{
    IFormFactory_RegisterFormFactory(0x4a, sWorldSpaceFactory_f);
    atexit_f(destroy_sWorldSpaceFactory);
}
}   // namespace f4m_1429cee50

// @f4 0x1429cee70
// `anonymous namespace'::`dynamic initializer for 'uDefaultLevelZone01max''   tesworldspace.cpp:5027
namespace f4m_1429cee80 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection_2;
extern unsigned char DAT_1436eb2c8[];
void SettingT_InitCollection_2();
void destroy_uDefaultLevelZone01max();
int atexit_f(void (*callback)());

// src: string uDefaultLevelZone01max; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone01max() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(DAT_1436eb2c8);
    etMemContextS = previousCategory;
    return atexit_f(destroy_uDefaultLevelZone01max);
}
}   // namespace f4m_1429cee80

// @f4 0x1429ceed0
// `anonymous namespace'::`dynamic initializer for 'uDefaultLevelZone01min''   tesworldspace.cpp:5026
namespace f4m_1429ceee0 {
extern __declspec(thread) uint32_t etMemContextS;

class StaticRegistry {
public:
    virtual void Unknown0();
    virtual void Register(void* entry);
};

extern StaticRegistry* SettingT_pCollection_2;
extern char DAT_1436eb2b0[];
void SettingT_InitCollection_2();
void destroy_uDefaultLevelZone01min();
int atexit_f(void (*func)());

// src: reasoned name (static initializer: registers an entry under a scoped thread context, then queues its cleanup)
int RegisterStaticEntry_1436eb2b0()
{
    uint32_t savedContext = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(DAT_1436eb2b0);
    etMemContextS = savedContext;
    return atexit_f(destroy_uDefaultLevelZone01min);
}
}   // namespace f4m_1429ceee0

// @f4 0x1429cef30
// `anonymous namespace'::`dynamic initializer for 'uDefaultLevelZone02max''   tesworldspace.cpp:5029
namespace f4m_1429cef40 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection_2;
extern unsigned char DAT_1436eb2f8[];
void SettingT_InitCollection_2();
void destroy_uDefaultLevelZone02max();
int atexit_f(void (*callback)());

// src: string uDefaultLevelZone02max; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone02max() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(DAT_1436eb2f8);
    etMemContextS = previousCategory;
    return atexit_f(destroy_uDefaultLevelZone02max);
}
}   // namespace f4m_1429cef40

// @f4 0x1429cef90
// `anonymous namespace'::`dynamic initializer for 'uDefaultLevelZone02min''   tesworldspace.cpp:5028
namespace f4m_1429cefa0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection_2;
extern unsigned char DAT_1436eb2e0[];
void SettingT_InitCollection_2();
void destroy_uDefaultLevelZone02min();
int atexit_f(void (*callback)());

// src: string uDefaultLevelZone02min; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone02min() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(DAT_1436eb2e0);
    etMemContextS = previousCategory;
    return atexit_f(destroy_uDefaultLevelZone02min);
}
}   // namespace f4m_1429cefa0

// @f4 0x1429ceff0
// `anonymous namespace'::`dynamic initializer for 'uDefaultLevelZone03max''   tesworldspace.cpp:5031
namespace f4m_1429cf000 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection_2;
extern unsigned char DAT_1436eb328[];
void SettingT_InitCollection_2();
void destroy_uDefaultLevelZone03max();
int atexit_f(void (*callback)());

// src: string uDefaultLevelZone03max; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone03max() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(DAT_1436eb328);
    etMemContextS = previousCategory;
    return atexit_f(destroy_uDefaultLevelZone03max);
}
}   // namespace f4m_1429cf000

// @f4 0x1429cf050
// `anonymous namespace'::`dynamic initializer for 'uDefaultLevelZone03min''   tesworldspace.cpp:5030
namespace f4m_1429cf060 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection_2;
extern unsigned char DAT_1436eb310[];
void SettingT_InitCollection_2();
void destroy_uDefaultLevelZone03min();
int atexit_f(void (*callback)());

// src: string uDefaultLevelZone03min; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone03min() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(DAT_1436eb310);
    etMemContextS = previousCategory;
    return atexit_f(destroy_uDefaultLevelZone03min);
}
}   // namespace f4m_1429cf060

// @f4 0x1429cf0b0
// `anonymous namespace'::`dynamic initializer for 'uDefaultLevelZone04max''   tesworldspace.cpp:5033
namespace f4m_1429cf0c0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection_2;
extern unsigned char DAT_1436eb358[];
void SettingT_InitCollection_2();
void destroy_uDefaultLevelZone04max();
int atexit_f(void (*callback)());

// src: string uDefaultLevelZone04max; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone04max() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(DAT_1436eb358);
    etMemContextS = previousCategory;
    return atexit_f(destroy_uDefaultLevelZone04max);
}
}   // namespace f4m_1429cf0c0

// @f4 0x1429cf110
// `anonymous namespace'::`dynamic initializer for 'uDefaultLevelZone04min''   tesworldspace.cpp:5032
namespace f4m_1429cf120 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection_2;
extern unsigned char DAT_1436eb340[];
void SettingT_InitCollection_2();
void destroy_uDefaultLevelZone04min();
int atexit_f(void (*callback)());

// src: string uDefaultLevelZone04min; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone04min() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(DAT_1436eb340);
    etMemContextS = previousCategory;
    return atexit_f(destroy_uDefaultLevelZone04min);
}
}   // namespace f4m_1429cf120

// @f4 0x1429cf170
// `anonymous namespace'::`dynamic initializer for 'uDefaultLevelZone05max''   tesworldspace.cpp:5035
namespace f4m_1429cf180 {
struct Registration;

struct RegistrationSink
{
    virtual void Remove(Registration* registration);
    virtual void Add(Registration* registration);
};

extern __declspec(thread) int32_t etMemContextS;
extern RegistrationSink* SettingT_pCollection_2;
extern Registration DAT_1436eb388;

void SettingT_InitCollection_2();
void destroy_uDefaultLevelZone05max();
void atexit_f(void (*cleanup)());

struct AllocationContextScope
{
    int32_t* contextSlot;
    int32_t previousContext;

    void Enter(int32_t context)
    {
        contextSlot = &etMemContextS;
        previousContext = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        *contextSlot = previousContext;
    }
};

void init_uDefaultLevelZone05max()
{
    AllocationContextScope scope;
    scope.Enter(0x63);
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Add(&DAT_1436eb388);
    scope.Leave();
    return atexit_f(destroy_uDefaultLevelZone05max);
}
}   // namespace f4m_1429cf180

// @f4 0x1429cf1d0
// `anonymous namespace'::`dynamic initializer for 'uDefaultLevelZone05min''   tesworldspace.cpp:5034
namespace f4m_1429cf1e0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection_2;
extern unsigned char DAT_1436eb370[];
void SettingT_InitCollection_2();
void destroy_uDefaultLevelZone05min();
int atexit_f(void (*callback)());

// src: string uDefaultLevelZone05min; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone05min() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(DAT_1436eb370);
    etMemContextS = previousCategory;
    return atexit_f(destroy_uDefaultLevelZone05min);
}
}   // namespace f4m_1429cf1e0

// @f4 0x1429cf230
// `anonymous namespace'::`dynamic initializer for 'uDefaultLevelZone06max''   tesworldspace.cpp:5037
namespace f4m_1429cf240 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection_2;
extern unsigned char DAT_1436eb3b8[];
void SettingT_InitCollection_2();
void destroy_uDefaultLevelZone06max();
int atexit_f(void (*callback)());

// src: string uDefaultLevelZone06max; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone06max() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(DAT_1436eb3b8);
    etMemContextS = previousCategory;
    return atexit_f(destroy_uDefaultLevelZone06max);
}
}   // namespace f4m_1429cf240

// @f4 0x1429cf290
// `anonymous namespace'::`dynamic initializer for 'uDefaultLevelZone06min''   tesworldspace.cpp:5036
namespace f4m_1429cf2a0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection_2;
extern unsigned char DAT_1436eb3a0[];
void SettingT_InitCollection_2();
void destroy_uDefaultLevelZone06min();
int atexit_f(void (*callback)());

// src: string uDefaultLevelZone06min; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone06min() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(DAT_1436eb3a0);
    etMemContextS = previousCategory;
    return atexit_f(destroy_uDefaultLevelZone06min);
}
}   // namespace f4m_1429cf2a0

// @f4 0x1429cf2f0
// `anonymous namespace'::`dynamic initializer for 'uDefaultLevelZone07max''   tesworldspace.cpp:5039
namespace f4m_1429cf300 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection_2;
extern unsigned char DAT_1436eb3e8[];
void SettingT_InitCollection_2();
void destroy_uDefaultLevelZone07max();
int atexit_f(void (*callback)());

// src: string uDefaultLevelZone07max; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone07max() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(DAT_1436eb3e8);
    etMemContextS = previousCategory;
    return atexit_f(destroy_uDefaultLevelZone07max);
}
}   // namespace f4m_1429cf300

// @f4 0x1429cf350
// `anonymous namespace'::`dynamic initializer for 'uDefaultLevelZone07min''   tesworldspace.cpp:5038
namespace f4m_1429cf360 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection_2;
extern unsigned char DAT_1436eb3d0[];
void SettingT_InitCollection_2();
void destroy_uDefaultLevelZone07min();
int atexit_f(void (*callback)());

// src: string uDefaultLevelZone07min; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone07min() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(DAT_1436eb3d0);
    etMemContextS = previousCategory;
    return atexit_f(destroy_uDefaultLevelZone07min);
}
}   // namespace f4m_1429cf360

// @f4 0x1429cf3b0
// `anonymous namespace'::`dynamic initializer for 'uDefaultLevelZone08max''   tesworldspace.cpp:5041
namespace f4m_1429cf3c0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection_2;
extern unsigned char DAT_1436eb418[];
void SettingT_InitCollection_2();
void destroy_uDefaultLevelZone08max();
int atexit_f(void (*callback)());

// src: string uDefaultLevelZone08max; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone08max() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(DAT_1436eb418);
    etMemContextS = previousCategory;
    return atexit_f(destroy_uDefaultLevelZone08max);
}
}   // namespace f4m_1429cf3c0

// @f4 0x1429cf410
// `anonymous namespace'::`dynamic initializer for 'uDefaultLevelZone08min''   tesworldspace.cpp:5040
namespace f4m_1429cf420 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection_2;
extern unsigned char DAT_1436eb400[];
void SettingT_InitCollection_2();
void destroy_uDefaultLevelZone08min();
int atexit_f(void (*callback)());

// src: string uDefaultLevelZone08min; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone08min() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(DAT_1436eb400);
    etMemContextS = previousCategory;
    return atexit_f(destroy_uDefaultLevelZone08min);
}
}   // namespace f4m_1429cf420

// @f4 0x1429cf470
// `anonymous namespace'::`dynamic initializer for 'uDefaultLevelZone09max''   tesworldspace.cpp:5043
namespace f4m_1429cf480 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection_2;
extern unsigned char DAT_1436eb448[];
void SettingT_InitCollection_2();
void destroy_uDefaultLevelZone09max();
int atexit_f(void (*callback)());

// src: string uDefaultLevelZone09max; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone09max() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(DAT_1436eb448);
    etMemContextS = previousCategory;
    return atexit_f(destroy_uDefaultLevelZone09max);
}
}   // namespace f4m_1429cf480

// @f4 0x1429cf4d0
// `anonymous namespace'::`dynamic initializer for 'uDefaultLevelZone09min''   tesworldspace.cpp:5042
namespace f4m_1429cf4e0 {
class Setting;

// src: RTTI (GameSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern GameSettingCollection* SettingT_pCollection_2;   // the GameSettingCollection singleton
extern Setting DAT_1436eb430;   // GameSetting "uDefaultLevelZone09min"
void SettingT_InitCollection_2();   // creates the GameSettingCollection singleton on first use
void destroy_uDefaultLevelZone09min();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the GameSetting "uDefaultLevelZone09min": registers it with the GameSettingCollection.
// src: STRING "uDefaultLevelZone09min" (the key of the setting at DAT_1436eb430)
void InitGameSetting_uDefaultLevelZone09min()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Add(&DAT_1436eb430);
    etMemContextS = uiSaved;
    atexit_f(destroy_uDefaultLevelZone09min);
}
}   // namespace f4m_1429cf4e0

// @f4 0x1429cf530
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429cf540 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1459d9814;
extern "C" float DAT_1459d9818;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1459d9814 = v;
    DAT_1459d9818 = v;
}
}   // namespace f4m_1429cf540

// @f4 0x1429cf560
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429cf570 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1459d9804;
extern "C" float DAT_1459d9808;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1459d9804 = v;
    DAT_1459d9808 = v;
}
}   // namespace f4m_1429cf570

// @f4 0x142b6ada0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b6adb0 {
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
void DestroyNiPtrArray_142b6adb0() {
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
}   // namespace f4m_142b6adb0

// @f4 0x142b6ae70
// `dynamic atexit destructor for 'WorldSpaceDLC03_DO''
namespace f4m_142b6ae80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorldSpaceDLC03_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WorldSpaceDLC03_DO() { BGSDefaultObject_dtor(&WorldSpaceDLC03_DO_f); }
}   // namespace f4m_142b6ae80

// @f4 0x142b6ae80
// `dynamic atexit destructor for 'bCheckCellOffsetsOnInit''
namespace f4m_142b6ae90 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bCheckCellOffsetsOnInit:General".
extern SettingT<INISettingCollection> bCheckCellOffsetsOnInit_f;

// Exit-time destructor of the INI setting "bCheckCellOffsetsOnInit:General".  src: STRING "bCheckCellOffsetsOnInit:General" (the setting's key)
void DestroyINISetting_bCheckCellOffsetsOnInit_General()
{
    bCheckCellOffsetsOnInit_f.~SettingT();
}
}   // namespace f4m_142b6ae90

// @f4 0x142b6aec0
// `anonymous namespace'::`dynamic atexit destructor for 'bDisableLargeRefs''
namespace f4m_142b6aed0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bDisableLargeRefs:General".
extern SettingT<INISettingCollection> DAT_1436eb250;

// Exit-time destructor of the INI setting "bDisableLargeRefs:General".  src: STRING "bDisableLargeRefs:General" (the setting's key)
void DestroyINISetting_bDisableLargeRefs_General()
{
    DAT_1436eb250.~SettingT();
}
}   // namespace f4m_142b6aed0

// @f4 0x142b6af00
// `dynamic atexit destructor for 'bExternalLODDataFiles''
namespace f4m_142b6af10 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bExternalLODDataFiles:General".
extern SettingT<INISettingCollection> bExternalLODDataFiles_f;

// Exit-time destructor of the INI setting "bExternalLODDataFiles:General".  src: STRING "bExternalLODDataFiles:General" (the setting's key)
void DestroyINISetting_bExternalLODDataFiles_General()
{
    bExternalLODDataFiles_f.~SettingT();
}
}   // namespace f4m_142b6af10

// @f4 0x142b6afc0
// `TESWorldSpace::GetMapNameForLocation'::`2'::`dynamic atexit destructor for 'lastMapName''
namespace f4m_142b6afd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char lastMapName_f;
void BSFixedStringCS_dtor(void *object);

void GetMapNameForLocation_2_destroy_lastMapName() { BSFixedStringCS_dtor(&lastMapName_f); }
}   // namespace f4m_142b6afd0

// @f4 0x142b6afd0
// `anonymous namespace'::`dynamic atexit destructor for 'pLowDrawName''
namespace f4m_142b6afe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char pLowDrawName_f;
void BSFixedString_dtor(void *object);

void destroy_pLowDrawName() { BSFixedString_dtor(&pLowDrawName_f); }
}   // namespace f4m_142b6afe0

// @f4 0x142b6afe0
// `anonymous namespace'::`dynamic atexit destructor for 'pLowMaxHeightPath''
namespace f4m_142b6aff0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char pLowMaxHeightPath_f;
void BSFixedString_dtor(void *object);

void destroy_pLowMaxHeightPath() { BSFixedString_dtor(&pLowMaxHeightPath_f); }
}   // namespace f4m_142b6aff0

// @f4 0x142b6b020
// `anonymous namespace'::`dynamic atexit destructor for 'uDefaultLevelZone01max''
namespace f4m_142b6b030 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "uDefaultLevelZone01max" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436eb2c8;

void SettingDestructor_uDefaultLevelZone01max()
{
    DAT_1436eb2c8 = &DAT_142c4a918;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_1436eb2c8);

    Setting_dtor(&DAT_1436eb2c8);
}
}   // namespace f4m_142b6b030

// @f4 0x142b6b060
// `anonymous namespace'::`dynamic atexit destructor for 'uDefaultLevelZone01min''
namespace f4m_142b6b070 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection_2();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_1436eb2b0;
extern SettingCollection* SettingT_pCollection_2;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void destroy_uDefaultLevelZone01min()
{
    DAT_1436eb2b0.vtable = DAT_142c4a918;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_1436eb2b0);
    Setting_dtor(&DAT_1436eb2b0);
}
}   // namespace f4m_142b6b070

// @f4 0x142b6b0a0
// `anonymous namespace'::`dynamic atexit destructor for 'uDefaultLevelZone02max''
namespace f4m_142b6b0b0 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "uDefaultLevelZone02max" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436eb2f8;

void SettingDestructor_uDefaultLevelZone02max()
{
    DAT_1436eb2f8 = &DAT_142c4a918;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_1436eb2f8);

    Setting_dtor(&DAT_1436eb2f8);
}
}   // namespace f4m_142b6b0b0

// @f4 0x142b6b0e0
// `anonymous namespace'::`dynamic atexit destructor for 'uDefaultLevelZone02min''
namespace f4m_142b6b0f0 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "uDefaultLevelZone02min" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436eb2e0;

void SettingDestructor_uDefaultLevelZone02min()
{
    DAT_1436eb2e0 = &DAT_142c4a918;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_1436eb2e0);

    Setting_dtor(&DAT_1436eb2e0);
}
}   // namespace f4m_142b6b0f0

// @f4 0x142b6b120
// `anonymous namespace'::`dynamic atexit destructor for 'uDefaultLevelZone03max''
namespace f4m_142b6b130 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "uDefaultLevelZone03max" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436eb328;

void SettingDestructor_uDefaultLevelZone03max()
{
    DAT_1436eb328 = &DAT_142c4a918;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_1436eb328);

    Setting_dtor(&DAT_1436eb328);
}
}   // namespace f4m_142b6b130

// @f4 0x142b6b160
// `anonymous namespace'::`dynamic atexit destructor for 'uDefaultLevelZone03min''
namespace f4m_142b6b170 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "uDefaultLevelZone03min" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436eb310;

void SettingDestructor_uDefaultLevelZone03min()
{
    DAT_1436eb310 = &DAT_142c4a918;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_1436eb310);

    Setting_dtor(&DAT_1436eb310);
}
}   // namespace f4m_142b6b170

// @f4 0x142b6b1a0
// `anonymous namespace'::`dynamic atexit destructor for 'uDefaultLevelZone04max''
namespace f4m_142b6b1b0 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "uDefaultLevelZone04max" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436eb358;

void SettingDestructor_uDefaultLevelZone04max()
{
    DAT_1436eb358 = &DAT_142c4a918;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_1436eb358);

    Setting_dtor(&DAT_1436eb358);
}
}   // namespace f4m_142b6b1b0

// @f4 0x142b6b1e0
// `anonymous namespace'::`dynamic atexit destructor for 'uDefaultLevelZone04min''
namespace f4m_142b6b1f0 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "uDefaultLevelZone04min" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436eb340;

void SettingDestructor_uDefaultLevelZone04min()
{
    DAT_1436eb340 = &DAT_142c4a918;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_1436eb340);

    Setting_dtor(&DAT_1436eb340);
}
}   // namespace f4m_142b6b1f0

// @f4 0x142b6b220
// `anonymous namespace'::`dynamic atexit destructor for 'uDefaultLevelZone05max''
namespace f4m_142b6b230 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "uDefaultLevelZone05max" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436eb388;

void SettingDestructor_uDefaultLevelZone05max()
{
    DAT_1436eb388 = &DAT_142c4a918;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_1436eb388);

    Setting_dtor(&DAT_1436eb388);
}
}   // namespace f4m_142b6b230

// @f4 0x142b6b260
// `anonymous namespace'::`dynamic atexit destructor for 'uDefaultLevelZone05min''
namespace f4m_142b6b270 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "uDefaultLevelZone05min" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436eb370;

void SettingDestructor_uDefaultLevelZone05min()
{
    DAT_1436eb370 = &DAT_142c4a918;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_1436eb370);

    Setting_dtor(&DAT_1436eb370);
}
}   // namespace f4m_142b6b270

// @f4 0x142b6b2a0
// `anonymous namespace'::`dynamic atexit destructor for 'uDefaultLevelZone06max''
namespace f4m_142b6b2b0 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "uDefaultLevelZone06max" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436eb3b8;

void SettingDestructor_uDefaultLevelZone06max()
{
    DAT_1436eb3b8 = &DAT_142c4a918;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_1436eb3b8);

    Setting_dtor(&DAT_1436eb3b8);
}
}   // namespace f4m_142b6b2b0

// @f4 0x142b6b2e0
// `anonymous namespace'::`dynamic atexit destructor for 'uDefaultLevelZone06min''
namespace f4m_142b6b2f0 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "uDefaultLevelZone06min" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436eb3a0;

void SettingDestructor_uDefaultLevelZone06min()
{
    DAT_1436eb3a0 = &DAT_142c4a918;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_1436eb3a0);

    Setting_dtor(&DAT_1436eb3a0);
}
}   // namespace f4m_142b6b2f0

// @f4 0x142b6b320
// `anonymous namespace'::`dynamic atexit destructor for 'uDefaultLevelZone07max''
namespace f4m_142b6b330 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "uDefaultLevelZone07max" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436eb3e8;

void SettingDestructor_uDefaultLevelZone07max()
{
    DAT_1436eb3e8 = &DAT_142c4a918;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_1436eb3e8);

    Setting_dtor(&DAT_1436eb3e8);
}
}   // namespace f4m_142b6b330

// @f4 0x142b6b360
// `anonymous namespace'::`dynamic atexit destructor for 'uDefaultLevelZone07min''
namespace f4m_142b6b370 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "uDefaultLevelZone07min" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436eb3d0;

void SettingDestructor_uDefaultLevelZone07min()
{
    DAT_1436eb3d0 = &DAT_142c4a918;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_1436eb3d0);

    Setting_dtor(&DAT_1436eb3d0);
}
}   // namespace f4m_142b6b370

// @f4 0x142b6b3a0
// `anonymous namespace'::`dynamic atexit destructor for 'uDefaultLevelZone08max''
namespace f4m_142b6b3b0 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "uDefaultLevelZone08max" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436eb418;

void SettingDestructor_uDefaultLevelZone08max()
{
    DAT_1436eb418 = &DAT_142c4a918;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_1436eb418);

    Setting_dtor(&DAT_1436eb418);
}
}   // namespace f4m_142b6b3b0

// @f4 0x142b6b3e0
// `anonymous namespace'::`dynamic atexit destructor for 'uDefaultLevelZone08min''
namespace f4m_142b6b3f0 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "uDefaultLevelZone08min" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436eb400;

void SettingDestructor_uDefaultLevelZone08min()
{
    DAT_1436eb400 = &DAT_142c4a918;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_1436eb400);

    Setting_dtor(&DAT_1436eb400);
}
}   // namespace f4m_142b6b3f0

// @f4 0x142b6b420
// `anonymous namespace'::`dynamic atexit destructor for 'uDefaultLevelZone09max''
namespace f4m_142b6b430 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "uDefaultLevelZone09max" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436eb448;

void SettingDestructor_uDefaultLevelZone09max()
{
    DAT_1436eb448 = &DAT_142c4a918;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_1436eb448);

    Setting_dtor(&DAT_1436eb448);
}
}   // namespace f4m_142b6b430

// @f4 0x142b6b460
// `anonymous namespace'::`dynamic atexit destructor for 'uDefaultLevelZone09min''
namespace f4m_142b6b470 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "uDefaultLevelZone09min" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436eb430;

void SettingDestructor_uDefaultLevelZone09min()
{
    DAT_1436eb430 = &DAT_142c4a918;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_1436eb430);

    Setting_dtor(&DAT_1436eb430);
}
}   // namespace f4m_142b6b470
