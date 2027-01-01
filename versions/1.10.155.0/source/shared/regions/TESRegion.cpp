#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "BSSimpleList.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14028ad00
// TESRegion::TESRegion   tesregion.cpp:37
namespace f4m_14028ad10 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

class TESForm_FUN_140151e30
{
public:
    TESForm_FUN_140151e30() throw();
    virtual ~TESForm_FUN_140151e30();

    char pad08[0x1A - 0x8];
    uint8_t formType;           // 0x1A
    char pad1B[0x20 - 0x1B];
};

class TESRegionDataList
{
public:
    TESRegionDataList(bool flag) throw();
    char data[0x18];
};

class TESRegionPointList;
class TESWorldSpace;
class TESWeather;

struct NiColor
{
    NiColor() : r(0.0f), g(0.0f), b(0.0f) {}
    float r;
    float g;
    float b;
};

// src: RTTI (class name)
class TESRegion : public TESForm_FUN_140151e30
{
public:
    TESRegion();
    virtual ~TESRegion();

    static BSSimpleList<TESRegionPointList*>* InitList(BSSimpleList<TESRegionPointList*>* node)
    {
        node->m_item = 0;
        node->m_pkNext = 0;
        return node;
    }

    TESRegionDataList* pDataList;                   // 0x20
    BSSimpleList<TESRegionPointList*>* pPointLists; // 0x28
    TESWorldSpace* pWorldSpace;                     // 0x30
    TESWeather* pCurrentWeather;                    // 0x38
    NiColor EmittanceColor;                         // 0x40
    float LODDistanceModifier;                      // 0x4c
    float OcclusionAccuracy;                        // 0x50
};

// src: PC_PDB_2019 0x14028ad10
TESRegion::TESRegion()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* dataList = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x18, 0, false);
    pDataList = dataList ? new (dataList) TESRegionDataList(true) : 0;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    BSSimpleList<TESRegionPointList*>* list = (BSSimpleList<TESRegionPointList*>*)((MemoryManager*)&DAT_1438cc980)->Allocate(0x10, 0, false);
    pPointLists = list ? InitList(list) : 0;
    formType = 0x3d;
    pWorldSpace = 0;
    pCurrentWeather = 0;
    LODDistanceModifier = 0.0f;
    OcclusionAccuracy = 0.0f;
}
}   // namespace f4m_14028ad10

// @f4 0x14028ade0
// TESRegion::~TESRegion   tesregion.cpp:56
namespace f4m_14028adf0 {
// Forward declarations from DECLS.txt
extern const unsigned char DAT_142c69de8[];
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// Forward declarations for callees
void TESForm_dtor(void* pObj);
void BSSimpleList_dtor(void* pObj);
void TESRegionDataList_dtor(void* pObj);
void TESRegionPointList_dtor(void* pObj);
void MemoryManager_Deallocate(void* cbuffer, void* ptr, int isStack);
void MemoryManager_UpdateInitState(void* cbuffer, void* pFence);

// BSSimpleList node (offsets from disassembly)
struct BSSimpleList_Node {
    void* m_item;
    void* m_pkNext;
};

// TESRegion layout (from PDB 1.10.155)
struct TESRegion {
    void* vtable;
    char pad8[0x18];
    void* pDataList;
    BSSimpleList_Node* pPointLists;
};

// TESRegion::~TESRegion  // src: PDB 1.10.155
void TESRegion_dtor(TESRegion* pThis) {
    void* pDataList = pThis->pDataList;
    pThis->vtable = (void*)DAT_142c69de8;

    if (pDataList != nullptr) {
        TESRegionDataList_dtor(pDataList);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, pDataList, 0);
    }

    BSSimpleList_Node* pPointLists = pThis->pPointLists;
    if (pPointLists != nullptr) {
        void* i = pPointLists->m_item;
        if (i != nullptr) {
            do {
                void* m_pkNext = pPointLists->m_pkNext;
                if (m_pkNext != nullptr) {
                    pPointLists->m_pkNext = ((BSSimpleList_Node*)m_pkNext)->m_pkNext;
                    pPointLists->m_item = ((BSSimpleList_Node*)m_pkNext)->m_item;
                    ((BSSimpleList_Node*)m_pkNext)->m_pkNext = nullptr;
                    BSSimpleList_dtor(m_pkNext);
                    if (DAT_1438cce00 != 2) {
                        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                    }
                    MemoryManager_Deallocate(DAT_1438cc980, m_pkNext, 0);
                } else {
                    pPointLists->m_item = nullptr;
                }

                if (i != nullptr) {
                    TESRegionPointList_dtor(i);
                    if (DAT_1438cce00 != 2) {
                        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                    }
                    MemoryManager_Deallocate(DAT_1438cc980, i, 0);
                }

                pPointLists = pThis->pPointLists;
                i = pPointLists->m_item;
            } while (i != nullptr);
        }

        pPointLists = pThis->pPointLists;
        if (pPointLists != nullptr) {
            BSSimpleList_dtor(pPointLists);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, pPointLists, 0);
        }
    }

    TESForm_dtor(pThis);
}
}   // namespace f4m_14028adf0

// @f4 0x14028af70
// TESRegion::Load   tesregion.cpp:123
namespace f4m_14028af80 {
// src: RTTI (TESRegion). Loads a region record from the plugin file: reads
// every chunk, then drops region data entries that are no longer valid.

struct TESFile
{
    uint64_t unk000[86];
    uint16_t version;            // +0x2b0
    uint16_t unk2b2;
    uint32_t unk2b4;
    uint32_t chunkSize;          // +0x2b8
};

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave
{
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct ScrapBuffer
{
    char* data;
};

struct TESRegionData;

struct RegionDataNode
{
    TESRegionData*  item;
    RegionDataNode* next;
};

class RegionDataManager
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08();
    virtual void LoadChunk(TESFile* file, void* region);
};

struct DataHandler
{
    uint8_t unk0000[0x1010];
    uint8_t loading;                    // +0x1010
    uint8_t unk1011[7];
    RegionDataManager* regionManager;   // +0x1018
};

class TESRegion
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void LoadBounds(TESFile* file); virtual void V44();
    virtual void LoadPattern(TESFile* file); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual const char* GetFormEditorID(); virtual bool SetFormEditorID(const char* id);
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64();
    virtual void V65(); virtual void V66(); virtual void V67(); virtual void* GetObjectTemplate();

    bool TESRegion_Load(TESFile* file);

    uint64_t unk08;
    uint32_t flags;              // +0x10
    uint32_t unk14;
    uint64_t unk18[2];
    RegionDataNode* dataList;    // +0x28
    uint64_t worldSpace;         // +0x30
    uint64_t unk38[2];
    uint32_t unk48;
    uint32_t mapColor;           // +0x4c
    uint32_t distance;           // +0x50
};

uint8_t TESFile_GetTESForm(TESFile* file);
void    TESForm_LoadForm(TESRegion* form, TESFile* file);
void    TESForm_SetInitialized(TESRegion* form, uint32_t value);
int32_t TESFile_GetTESChunk(TESFile* file);
bool    TESFile_NextChunk(TESFile* file);
bool    TESFile_GetChunkData(TESFile* file, void* buffer, uint32_t size);
void    TESForm_LoadVMData(TESRegion* form, TESFile* file);
void    MemoryManager_AutoScrapBuffer_ctor(ScrapBuffer* buffer, uint32_t size, uint32_t align);
void    MemoryManager_AutoScrapBuffer_dtor(ScrapBuffer* buffer);
void    Template_Items_Load(void* objectTemplate, TESFile* file);
void    TESForm_LoadSoundTagComponent(TESRegion* form, TESFile* file);
void    TESRegionPointList_LoadPoints(TESRegionData* data, TESFile* file);
TESRegionData* TESRegionPointList_ctor(void* memory, bool flag);
void    TESRegionPointList_SetDistanceInsideAtMax(TESRegionData* data, uint32_t type);
bool    TESRegionPointList_Validate(TESRegionData* data, bool flag);
void    TESRegionPointList_dtor(TESRegionData* data);
void    BSSimpleList_dtor(RegionDataNode* node);
void    TESWorldSpace_SetHasBorderRegion(uint64_t worldSpace, bool flag);
void    MemoryManager_UpdateInitState(void* heap, uint32_t* state);
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern DataHandler* DAT_1458cf080;

inline RegionDataNode* InitNode(RegionDataNode* node, TESRegionData* item)
{
    node->item = item;
    node->next = 0;
    return node;
}

bool TESRegion::TESRegion_Load(TESFile* file)
{
    TESRegionData* current = 0;
    if (TESFile_GetTESForm(file) != 0x3d)
        return false;
    TESForm_LoadForm(this, file);
    TESForm_SetInitialized(this, 0);
    int32_t chunk = TESFile_GetTESChunk(file);
    while (chunk) {
        switch (chunk) {
        case 0x44534452: case 0x41534452: case 0x424f4452: case 0x4a4f4452: case 0x4e4c4452: case 0x4e4f4349:
        case 0x504d4452: case 0x4f4d4452: case 0x53474452: case 0x54414452: case 0x544f4452: case 0x54574452:
            DAT_1458cf080->regionManager->LoadChunk(file, this);
            break;
        case 0x44414d56:
            TESForm_LoadVMData(this, file);
            break;
        case 0x44494445:
            {
                ContextSave context(0x62);
                ScrapBuffer buffer;
                MemoryManager_AutoScrapBuffer_ctor(&buffer, file->chunkSize, 8);
                char* text = buffer.data;
                TESFile_GetChunkData(file, text, file->chunkSize);
                SetFormEditorID(text);
                MemoryManager_AutoScrapBuffer_dtor(&buffer);
                context.Restore();
            }
            break;
        case 0x444c5052:
            if (current)
                TESRegionPointList_LoadPoints(current, file);
            break;
        case 0x444e424f:
            LoadBounds(file);
            break;
        case 0x4554424f:
        case 0x4c4d424f:
        case 0x544c424f:
            {
                void* objectTemplate = GetObjectTemplate();
                if (objectTemplate)
                    Template_Items_Load(objectTemplate, file);
            }
            break;
        case 0x4d414e41:
            TESFile_GetChunkData(file, &distance, 4);
            break;
        case 0x494c5052:
            {
                uint32_t type = 0;
                TESFile_GetChunkData(file, &type, 4);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                void* mem = DAT_1438cc980.Allocate(0x38, 0, false);
                current = mem ? TESRegionPointList_ctor(mem, true) : 0;
                TESRegionPointList_SetDistanceInsideAtMax(current, type);
                if (current) {
                    RegionDataNode* node = dataList;
                    while (node->next)
                        node = node->next;
                    if (node->item) {
                        if (DAT_1438cce00 != 2)
                            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                        RegionDataNode* added = (RegionDataNode*)DAT_1438cc980.Allocate(0x10, 0, false);
                        node->next = added ? InitNode(added, current) : 0;
                    } else {
                        node->item = current;
                    }
                }
            }
            break;
        case 0x4d414e57:
            {
                uint32_t id = 0;
                TESFile_GetChunkData(file, &id, 4);
                worldSpace = id;
                if (worldSpace && (bool)((flags >> 6) & 1) && !DAT_1458cf080->loading)
                    TESWorldSpace_SetHasBorderRegion(worldSpace, true);
            }
            break;
        case 0x4d444c52:
            TESFile_GetChunkData(file, &mapColor, 4);
            break;
        case 0x4e525450:
            LoadPattern(file);
            break;
        case 0x50435453:
            TESForm_LoadSoundTagComponent(this, file);
            break;
        }
        if (!TESFile_NextChunk(file))
            break;
        chunk = TESFile_GetTESChunk(file);
    }

    RegionDataNode* node = dataList;
    while (node && node->item) {
        if (!TESRegionPointList_Validate(node->item, true)) {
        TESRegionData* data = node->item;
        RegionDataNode* list = dataList;
        if (data) {
            RegionDataNode* second = list->next;
            if (second || list->item) {
                RegionDataNode* cur = list;
                RegionDataNode* prev = cur;
                for (; cur; prev = cur, cur = cur->next) {
                    if (cur->item == data)
                        break;
                }
                if (cur) {
                    if (cur == list) {
                        if (second) {
                            list->next = second->next;
                            list->item = second->item;
                            second->next = 0;
                            BSSimpleList_dtor(second);
                            if (DAT_1438cce00 != 2)
                                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                            DAT_1438cc980.Deallocate(second, false);
                        } else {
                            list->item = 0;
                        }
                    } else {
                        prev->next = cur->next;
                        cur->next = 0;
                        BSSimpleList_dtor(cur);
                        if (DAT_1438cce00 != 2)
                            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                        DAT_1438cc980.Deallocate(cur, false);
                    }
                }
            }
            TESRegionPointList_dtor(data);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(data, false);
        }
        node = dataList;
        } else {
            node = node->next;
        }
    }
    return true;
}
}   // namespace f4m_14028af80

// @f4 0x14028b510
// TESRegion::ClearData   tesregion.cpp:226
namespace f4m_14028b520 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

inline void MemFree_14028b520(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

class TESRegionPointList
{
public:
    ~TESRegionPointList() throw();
    static void operator delete(void* memory) { MemFree_14028b520(memory); }
    char data[0x20];
};

class TESRegionDataList
{
public:
    void Clear();
};

typedef BSSimpleList<TESRegionPointList*> PointListNode;

void BSSimpleList_dtor(PointListNode* node) throw();     // ~BSSimpleList

class TESRegion
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void ClearData();

    char pad08[0x18];
    TESRegionDataList* pDataList;       // 0x20
    PointListNode* pPointLists;         // 0x28
};

// src: PC_PDB_2019 0x14028b520
void TESRegion::ClearData()
{
    if (pDataList)
        pDataList->Clear();
    if (pPointLists)
    {
        TESRegionPointList* item = pPointLists->m_item;
        while (item)
        {
            PointListNode* list = pPointLists;
            PointListNode* next = list->m_pkNext;
            if (next)
            {
                list->m_pkNext = next->m_pkNext;
                list->m_item = next->m_item;
                next->m_pkNext = 0;
                BSSimpleList_dtor(next);
                MemFree_14028b520(next);
            }
            else
            {
                list->m_item = 0;
            }
            if (item)
                delete item;
            item = pPointLists->m_item;
        }
    }
}
}   // namespace f4m_14028b520

// @f4 0x14028b610
// TESRegion::InitItemImpl   tesregion.cpp:243
namespace f4m_14028b620 {
// Resolves the stored world space form ID at +0x30 into the TESWorldSpace pointer (loading it when this form is
// flagged for it and the game is not shutting down), notifies every listener in the list at +0x20, then marks the
// form. Deleted forms are skipped.

class TESForm  // src: RTTI
{
public:
	virtual void Unk00();

	uint64_t unk08;     // 08
	uint32_t flags;     // 10
	uint32_t formID;    // 14
	uint64_t unk18;     // 18
};

class TESWorldSpace : public TESForm  // src: RTTI
{
public:
	void TESWorldSpace_SetHasBorderRegion(bool a_arg);
};

class FormListener
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void OnFormInit(TESForm* a_form);  // 10
};

struct ListenerNode
{
	FormListener* item;   // 00
	ListenerNode* next;   // 08
};

struct GameState
{
	uint64_t unk0000;  // 0000
	uint64_t unk0008;  // 0008
	uint64_t unk0010;  // 0010
	uint64_t unk0018;  // 0018
	uint64_t unk0020;  // 0020
	uint64_t unk0028;  // 0028
	uint64_t unk0030;  // 0030
	uint64_t unk0038;  // 0038
	uint64_t unk0040;  // 0040
	uint64_t unk0048;  // 0048
	uint64_t unk0050;  // 0050
	uint64_t unk0058;  // 0058
	uint64_t unk0060;  // 0060
	uint64_t unk0068;  // 0068
	uint64_t unk0070;  // 0070
	uint64_t unk0078;  // 0078
	uint64_t unk0080;  // 0080
	uint64_t unk0088;  // 0088
	uint64_t unk0090;  // 0090
	uint64_t unk0098;  // 0098
	uint64_t unk00A0;  // 00A0
	uint64_t unk00A8;  // 00A8
	uint64_t unk00B0;  // 00B0
	uint64_t unk00B8;  // 00B8
	uint64_t unk00C0;  // 00C0
	uint64_t unk00C8;  // 00C8
	uint64_t unk00D0;  // 00D0
	uint64_t unk00D8;  // 00D8
	uint64_t unk00E0;  // 00E0
	uint64_t unk00E8;  // 00E8
	uint64_t unk00F0;  // 00F0
	uint64_t unk00F8;  // 00F8
	uint64_t unk0100;  // 0100
	uint64_t unk0108;  // 0108
	uint64_t unk0110;  // 0110
	uint64_t unk0118;  // 0118
	uint64_t unk0120;  // 0120
	uint64_t unk0128;  // 0128
	uint64_t unk0130;  // 0130
	uint64_t unk0138;  // 0138
	uint64_t unk0140;  // 0140
	uint64_t unk0148;  // 0148
	uint64_t unk0150;  // 0150
	uint64_t unk0158;  // 0158
	uint64_t unk0160;  // 0160
	uint64_t unk0168;  // 0168
	uint64_t unk0170;  // 0170
	uint64_t unk0178;  // 0178
	uint64_t unk0180;  // 0180
	uint64_t unk0188;  // 0188
	uint64_t unk0190;  // 0190
	uint64_t unk0198;  // 0198
	uint64_t unk01A0;  // 01A0
	uint64_t unk01A8;  // 01A8
	uint64_t unk01B0;  // 01B0
	uint64_t unk01B8;  // 01B8
	uint64_t unk01C0;  // 01C0
	uint64_t unk01C8;  // 01C8
	uint64_t unk01D0;  // 01D0
	uint64_t unk01D8;  // 01D8
	uint64_t unk01E0;  // 01E0
	uint64_t unk01E8;  // 01E8
	uint64_t unk01F0;  // 01F0
	uint64_t unk01F8;  // 01F8
	uint64_t unk0200;  // 0200
	uint64_t unk0208;  // 0208
	uint64_t unk0210;  // 0210
	uint64_t unk0218;  // 0218
	uint64_t unk0220;  // 0220
	uint64_t unk0228;  // 0228
	uint64_t unk0230;  // 0230
	uint64_t unk0238;  // 0238
	uint64_t unk0240;  // 0240
	uint64_t unk0248;  // 0248
	uint64_t unk0250;  // 0250
	uint64_t unk0258;  // 0258
	uint64_t unk0260;  // 0260
	uint64_t unk0268;  // 0268
	uint64_t unk0270;  // 0270
	uint64_t unk0278;  // 0278
	uint64_t unk0280;  // 0280
	uint64_t unk0288;  // 0288
	uint64_t unk0290;  // 0290
	uint64_t unk0298;  // 0298
	uint64_t unk02A0;  // 02A0
	uint64_t unk02A8;  // 02A8
	uint64_t unk02B0;  // 02B0
	uint64_t unk02B8;  // 02B8
	uint64_t unk02C0;  // 02C0
	uint64_t unk02C8;  // 02C8
	uint64_t unk02D0;  // 02D0
	uint64_t unk02D8;  // 02D8
	uint64_t unk02E0;  // 02E0
	uint64_t unk02E8;  // 02E8
	uint64_t unk02F0;  // 02F0
	uint64_t unk02F8;  // 02F8
	uint64_t unk0300;  // 0300
	uint64_t unk0308;  // 0308
	uint64_t unk0310;  // 0310
	uint64_t unk0318;  // 0318
	uint64_t unk0320;  // 0320
	uint64_t unk0328;  // 0328
	uint64_t unk0330;  // 0330
	uint64_t unk0338;  // 0338
	uint64_t unk0340;  // 0340
	uint64_t unk0348;  // 0348
	uint64_t unk0350;  // 0350
	uint64_t unk0358;  // 0358
	uint64_t unk0360;  // 0360
	uint64_t unk0368;  // 0368
	uint64_t unk0370;  // 0370
	uint64_t unk0378;  // 0378
	uint64_t unk0380;  // 0380
	uint64_t unk0388;  // 0388
	uint64_t unk0390;  // 0390
	uint64_t unk0398;  // 0398
	uint64_t unk03A0;  // 03A0
	uint64_t unk03A8;  // 03A8
	uint64_t unk03B0;  // 03B0
	uint64_t unk03B8;  // 03B8
	uint64_t unk03C0;  // 03C0
	uint64_t unk03C8;  // 03C8
	uint64_t unk03D0;  // 03D0
	uint64_t unk03D8;  // 03D8
	uint64_t unk03E0;  // 03E0
	uint64_t unk03E8;  // 03E8
	uint64_t unk03F0;  // 03F0
	uint64_t unk03F8;  // 03F8
	uint64_t unk0400;  // 0400
	uint64_t unk0408;  // 0408
	uint64_t unk0410;  // 0410
	uint64_t unk0418;  // 0418
	uint64_t unk0420;  // 0420
	uint64_t unk0428;  // 0428
	uint64_t unk0430;  // 0430
	uint64_t unk0438;  // 0438
	uint64_t unk0440;  // 0440
	uint64_t unk0448;  // 0448
	uint64_t unk0450;  // 0450
	uint64_t unk0458;  // 0458
	uint64_t unk0460;  // 0460
	uint64_t unk0468;  // 0468
	uint64_t unk0470;  // 0470
	uint64_t unk0478;  // 0478
	uint64_t unk0480;  // 0480
	uint64_t unk0488;  // 0488
	uint64_t unk0490;  // 0490
	uint64_t unk0498;  // 0498
	uint64_t unk04A0;  // 04A0
	uint64_t unk04A8;  // 04A8
	uint64_t unk04B0;  // 04B0
	uint64_t unk04B8;  // 04B8
	uint64_t unk04C0;  // 04C0
	uint64_t unk04C8;  // 04C8
	uint64_t unk04D0;  // 04D0
	uint64_t unk04D8;  // 04D8
	uint64_t unk04E0;  // 04E0
	uint64_t unk04E8;  // 04E8
	uint64_t unk04F0;  // 04F0
	uint64_t unk04F8;  // 04F8
	uint64_t unk0500;  // 0500
	uint64_t unk0508;  // 0508
	uint64_t unk0510;  // 0510
	uint64_t unk0518;  // 0518
	uint64_t unk0520;  // 0520
	uint64_t unk0528;  // 0528
	uint64_t unk0530;  // 0530
	uint64_t unk0538;  // 0538
	uint64_t unk0540;  // 0540
	uint64_t unk0548;  // 0548
	uint64_t unk0550;  // 0550
	uint64_t unk0558;  // 0558
	uint64_t unk0560;  // 0560
	uint64_t unk0568;  // 0568
	uint64_t unk0570;  // 0570
	uint64_t unk0578;  // 0578
	uint64_t unk0580;  // 0580
	uint64_t unk0588;  // 0588
	uint64_t unk0590;  // 0590
	uint64_t unk0598;  // 0598
	uint64_t unk05A0;  // 05A0
	uint64_t unk05A8;  // 05A8
	uint64_t unk05B0;  // 05B0
	uint64_t unk05B8;  // 05B8
	uint64_t unk05C0;  // 05C0
	uint64_t unk05C8;  // 05C8
	uint64_t unk05D0;  // 05D0
	uint64_t unk05D8;  // 05D8
	uint64_t unk05E0;  // 05E0
	uint64_t unk05E8;  // 05E8
	uint64_t unk05F0;  // 05F0
	uint64_t unk05F8;  // 05F8
	uint64_t unk0600;  // 0600
	uint64_t unk0608;  // 0608
	uint64_t unk0610;  // 0610
	uint64_t unk0618;  // 0618
	uint64_t unk0620;  // 0620
	uint64_t unk0628;  // 0628
	uint64_t unk0630;  // 0630
	uint64_t unk0638;  // 0638
	uint64_t unk0640;  // 0640
	uint64_t unk0648;  // 0648
	uint64_t unk0650;  // 0650
	uint64_t unk0658;  // 0658
	uint64_t unk0660;  // 0660
	uint64_t unk0668;  // 0668
	uint64_t unk0670;  // 0670
	uint64_t unk0678;  // 0678
	uint64_t unk0680;  // 0680
	uint64_t unk0688;  // 0688
	uint64_t unk0690;  // 0690
	uint64_t unk0698;  // 0698
	uint64_t unk06A0;  // 06A0
	uint64_t unk06A8;  // 06A8
	uint64_t unk06B0;  // 06B0
	uint64_t unk06B8;  // 06B8
	uint64_t unk06C0;  // 06C0
	uint64_t unk06C8;  // 06C8
	uint64_t unk06D0;  // 06D0
	uint64_t unk06D8;  // 06D8
	uint64_t unk06E0;  // 06E0
	uint64_t unk06E8;  // 06E8
	uint64_t unk06F0;  // 06F0
	uint64_t unk06F8;  // 06F8
	uint64_t unk0700;  // 0700
	uint64_t unk0708;  // 0708
	uint64_t unk0710;  // 0710
	uint64_t unk0718;  // 0718
	uint64_t unk0720;  // 0720
	uint64_t unk0728;  // 0728
	uint64_t unk0730;  // 0730
	uint64_t unk0738;  // 0738
	uint64_t unk0740;  // 0740
	uint64_t unk0748;  // 0748
	uint64_t unk0750;  // 0750
	uint64_t unk0758;  // 0758
	uint64_t unk0760;  // 0760
	uint64_t unk0768;  // 0768
	uint64_t unk0770;  // 0770
	uint64_t unk0778;  // 0778
	uint64_t unk0780;  // 0780
	uint64_t unk0788;  // 0788
	uint64_t unk0790;  // 0790
	uint64_t unk0798;  // 0798
	uint64_t unk07A0;  // 07A0
	uint64_t unk07A8;  // 07A8
	uint64_t unk07B0;  // 07B0
	uint64_t unk07B8;  // 07B8
	uint64_t unk07C0;  // 07C0
	uint64_t unk07C8;  // 07C8
	uint64_t unk07D0;  // 07D0
	uint64_t unk07D8;  // 07D8
	uint64_t unk07E0;  // 07E0
	uint64_t unk07E8;  // 07E8
	uint64_t unk07F0;  // 07F0
	uint64_t unk07F8;  // 07F8
	uint64_t unk0800;  // 0800
	uint64_t unk0808;  // 0808
	uint64_t unk0810;  // 0810
	uint64_t unk0818;  // 0818
	uint64_t unk0820;  // 0820
	uint64_t unk0828;  // 0828
	uint64_t unk0830;  // 0830
	uint64_t unk0838;  // 0838
	uint64_t unk0840;  // 0840
	uint64_t unk0848;  // 0848
	uint64_t unk0850;  // 0850
	uint64_t unk0858;  // 0858
	uint64_t unk0860;  // 0860
	uint64_t unk0868;  // 0868
	uint64_t unk0870;  // 0870
	uint64_t unk0878;  // 0878
	uint64_t unk0880;  // 0880
	uint64_t unk0888;  // 0888
	uint64_t unk0890;  // 0890
	uint64_t unk0898;  // 0898
	uint64_t unk08A0;  // 08A0
	uint64_t unk08A8;  // 08A8
	uint64_t unk08B0;  // 08B0
	uint64_t unk08B8;  // 08B8
	uint64_t unk08C0;  // 08C0
	uint64_t unk08C8;  // 08C8
	uint64_t unk08D0;  // 08D0
	uint64_t unk08D8;  // 08D8
	uint64_t unk08E0;  // 08E0
	uint64_t unk08E8;  // 08E8
	uint64_t unk08F0;  // 08F0
	uint64_t unk08F8;  // 08F8
	uint64_t unk0900;  // 0900
	uint64_t unk0908;  // 0908
	uint64_t unk0910;  // 0910
	uint64_t unk0918;  // 0918
	uint64_t unk0920;  // 0920
	uint64_t unk0928;  // 0928
	uint64_t unk0930;  // 0930
	uint64_t unk0938;  // 0938
	uint64_t unk0940;  // 0940
	uint64_t unk0948;  // 0948
	uint64_t unk0950;  // 0950
	uint64_t unk0958;  // 0958
	uint64_t unk0960;  // 0960
	uint64_t unk0968;  // 0968
	uint64_t unk0970;  // 0970
	uint64_t unk0978;  // 0978
	uint64_t unk0980;  // 0980
	uint64_t unk0988;  // 0988
	uint64_t unk0990;  // 0990
	uint64_t unk0998;  // 0998
	uint64_t unk09A0;  // 09A0
	uint64_t unk09A8;  // 09A8
	uint64_t unk09B0;  // 09B0
	uint64_t unk09B8;  // 09B8
	uint64_t unk09C0;  // 09C0
	uint64_t unk09C8;  // 09C8
	uint64_t unk09D0;  // 09D0
	uint64_t unk09D8;  // 09D8
	uint64_t unk09E0;  // 09E0
	uint64_t unk09E8;  // 09E8
	uint64_t unk09F0;  // 09F0
	uint64_t unk09F8;  // 09F8
	uint64_t unk0A00;  // 0A00
	uint64_t unk0A08;  // 0A08
	uint64_t unk0A10;  // 0A10
	uint64_t unk0A18;  // 0A18
	uint64_t unk0A20;  // 0A20
	uint64_t unk0A28;  // 0A28
	uint64_t unk0A30;  // 0A30
	uint64_t unk0A38;  // 0A38
	uint64_t unk0A40;  // 0A40
	uint64_t unk0A48;  // 0A48
	uint64_t unk0A50;  // 0A50
	uint64_t unk0A58;  // 0A58
	uint64_t unk0A60;  // 0A60
	uint64_t unk0A68;  // 0A68
	uint64_t unk0A70;  // 0A70
	uint64_t unk0A78;  // 0A78
	uint64_t unk0A80;  // 0A80
	uint64_t unk0A88;  // 0A88
	uint64_t unk0A90;  // 0A90
	uint64_t unk0A98;  // 0A98
	uint64_t unk0AA0;  // 0AA0
	uint64_t unk0AA8;  // 0AA8
	uint64_t unk0AB0;  // 0AB0
	uint64_t unk0AB8;  // 0AB8
	uint64_t unk0AC0;  // 0AC0
	uint64_t unk0AC8;  // 0AC8
	uint64_t unk0AD0;  // 0AD0
	uint64_t unk0AD8;  // 0AD8
	uint64_t unk0AE0;  // 0AE0
	uint64_t unk0AE8;  // 0AE8
	uint64_t unk0AF0;  // 0AF0
	uint64_t unk0AF8;  // 0AF8
	uint64_t unk0B00;  // 0B00
	uint64_t unk0B08;  // 0B08
	uint64_t unk0B10;  // 0B10
	uint64_t unk0B18;  // 0B18
	uint64_t unk0B20;  // 0B20
	uint64_t unk0B28;  // 0B28
	uint64_t unk0B30;  // 0B30
	uint64_t unk0B38;  // 0B38
	uint64_t unk0B40;  // 0B40
	uint64_t unk0B48;  // 0B48
	uint64_t unk0B50;  // 0B50
	uint64_t unk0B58;  // 0B58
	uint64_t unk0B60;  // 0B60
	uint64_t unk0B68;  // 0B68
	uint64_t unk0B70;  // 0B70
	uint64_t unk0B78;  // 0B78
	uint64_t unk0B80;  // 0B80
	uint64_t unk0B88;  // 0B88
	uint64_t unk0B90;  // 0B90
	uint64_t unk0B98;  // 0B98
	uint64_t unk0BA0;  // 0BA0
	uint64_t unk0BA8;  // 0BA8
	uint64_t unk0BB0;  // 0BB0
	uint64_t unk0BB8;  // 0BB8
	uint64_t unk0BC0;  // 0BC0
	uint64_t unk0BC8;  // 0BC8
	uint64_t unk0BD0;  // 0BD0
	uint64_t unk0BD8;  // 0BD8
	uint64_t unk0BE0;  // 0BE0
	uint64_t unk0BE8;  // 0BE8
	uint64_t unk0BF0;  // 0BF0
	uint64_t unk0BF8;  // 0BF8
	uint64_t unk0C00;  // 0C00
	uint64_t unk0C08;  // 0C08
	uint64_t unk0C10;  // 0C10
	uint64_t unk0C18;  // 0C18
	uint64_t unk0C20;  // 0C20
	uint64_t unk0C28;  // 0C28
	uint64_t unk0C30;  // 0C30
	uint64_t unk0C38;  // 0C38
	uint64_t unk0C40;  // 0C40
	uint64_t unk0C48;  // 0C48
	uint64_t unk0C50;  // 0C50
	uint64_t unk0C58;  // 0C58
	uint64_t unk0C60;  // 0C60
	uint64_t unk0C68;  // 0C68
	uint64_t unk0C70;  // 0C70
	uint64_t unk0C78;  // 0C78
	uint64_t unk0C80;  // 0C80
	uint64_t unk0C88;  // 0C88
	uint64_t unk0C90;  // 0C90
	uint64_t unk0C98;  // 0C98
	uint64_t unk0CA0;  // 0CA0
	uint64_t unk0CA8;  // 0CA8
	uint64_t unk0CB0;  // 0CB0
	uint64_t unk0CB8;  // 0CB8
	uint64_t unk0CC0;  // 0CC0
	uint64_t unk0CC8;  // 0CC8
	uint64_t unk0CD0;  // 0CD0
	uint64_t unk0CD8;  // 0CD8
	uint64_t unk0CE0;  // 0CE0
	uint64_t unk0CE8;  // 0CE8
	uint64_t unk0CF0;  // 0CF0
	uint64_t unk0CF8;  // 0CF8
	uint64_t unk0D00;  // 0D00
	uint64_t unk0D08;  // 0D08
	uint64_t unk0D10;  // 0D10
	uint64_t unk0D18;  // 0D18
	uint64_t unk0D20;  // 0D20
	uint64_t unk0D28;  // 0D28
	uint64_t unk0D30;  // 0D30
	uint64_t unk0D38;  // 0D38
	uint64_t unk0D40;  // 0D40
	uint64_t unk0D48;  // 0D48
	uint64_t unk0D50;  // 0D50
	uint64_t unk0D58;  // 0D58
	uint64_t unk0D60;  // 0D60
	uint64_t unk0D68;  // 0D68
	uint64_t unk0D70;  // 0D70
	uint64_t unk0D78;  // 0D78
	uint64_t unk0D80;  // 0D80
	uint64_t unk0D88;  // 0D88
	uint64_t unk0D90;  // 0D90
	uint64_t unk0D98;  // 0D98
	uint64_t unk0DA0;  // 0DA0
	uint64_t unk0DA8;  // 0DA8
	uint64_t unk0DB0;  // 0DB0
	uint64_t unk0DB8;  // 0DB8
	uint64_t unk0DC0;  // 0DC0
	uint64_t unk0DC8;  // 0DC8
	uint64_t unk0DD0;  // 0DD0
	uint64_t unk0DD8;  // 0DD8
	uint64_t unk0DE0;  // 0DE0
	uint64_t unk0DE8;  // 0DE8
	uint64_t unk0DF0;  // 0DF0
	uint64_t unk0DF8;  // 0DF8
	uint64_t unk0E00;  // 0E00
	uint64_t unk0E08;  // 0E08
	uint64_t unk0E10;  // 0E10
	uint64_t unk0E18;  // 0E18
	uint64_t unk0E20;  // 0E20
	uint64_t unk0E28;  // 0E28
	uint64_t unk0E30;  // 0E30
	uint64_t unk0E38;  // 0E38
	uint64_t unk0E40;  // 0E40
	uint64_t unk0E48;  // 0E48
	uint64_t unk0E50;  // 0E50
	uint64_t unk0E58;  // 0E58
	uint64_t unk0E60;  // 0E60
	uint64_t unk0E68;  // 0E68
	uint64_t unk0E70;  // 0E70
	uint64_t unk0E78;  // 0E78
	uint64_t unk0E80;  // 0E80
	uint64_t unk0E88;  // 0E88
	uint64_t unk0E90;  // 0E90
	uint64_t unk0E98;  // 0E98
	uint64_t unk0EA0;  // 0EA0
	uint64_t unk0EA8;  // 0EA8
	uint64_t unk0EB0;  // 0EB0
	uint64_t unk0EB8;  // 0EB8
	uint64_t unk0EC0;  // 0EC0
	uint64_t unk0EC8;  // 0EC8
	uint64_t unk0ED0;  // 0ED0
	uint64_t unk0ED8;  // 0ED8
	uint64_t unk0EE0;  // 0EE0
	uint64_t unk0EE8;  // 0EE8
	uint64_t unk0EF0;  // 0EF0
	uint64_t unk0EF8;  // 0EF8
	uint64_t unk0F00;  // 0F00
	uint64_t unk0F08;  // 0F08
	uint64_t unk0F10;  // 0F10
	uint64_t unk0F18;  // 0F18
	uint64_t unk0F20;  // 0F20
	uint64_t unk0F28;  // 0F28
	uint64_t unk0F30;  // 0F30
	uint64_t unk0F38;  // 0F38
	uint64_t unk0F40;  // 0F40
	uint64_t unk0F48;  // 0F48
	uint64_t unk0F50;  // 0F50
	uint64_t unk0F58;  // 0F58
	uint64_t unk0F60;  // 0F60
	uint64_t unk0F68;  // 0F68
	uint64_t unk0F70;  // 0F70
	uint64_t unk0F78;  // 0F78
	uint64_t unk0F80;  // 0F80
	uint64_t unk0F88;  // 0F88
	uint64_t unk0F90;  // 0F90
	uint64_t unk0F98;  // 0F98
	uint64_t unk0FA0;  // 0FA0
	uint64_t unk0FA8;  // 0FA8
	uint64_t unk0FB0;  // 0FB0
	uint64_t unk0FB8;  // 0FB8
	uint64_t unk0FC0;  // 0FC0
	uint64_t unk0FC8;  // 0FC8
	uint64_t unk0FD0;  // 0FD0
	uint64_t unk0FD8;  // 0FD8
	uint64_t unk0FE0;  // 0FE0
	uint64_t unk0FE8;  // 0FE8
	uint64_t unk0FF0;  // 0FF0
	uint64_t unk0FF8;  // 0FF8
	uint64_t unk1000;  // 1000
	uint64_t unk1008;  // 1008
	bool shuttingDown;  // 1010
};

extern GameState* DAT_1458cf080;

void* TESForm_AddCompileIndex(uint32_t* a_formID, void* a_file);
TESForm* TESForm_GetFormByNumericID(uint32_t a_formID);

class Form14028b620 : public TESForm
{
public:
	void TESRegion_InitItemImpl();
	void* TESForm_GetFile(int32_t a_index);
	void TESForm_SetInitialized(bool a_arg);

	bool IsDeleted() const { return ((flags >> 3) & 1) != 0; }
	bool IsFlag6() const { return ((flags >> 6) & 1) != 0; }

	ListenerNode* listeners;  // 20
	uint64_t unk28;           // 28
	union {
		uint32_t worldSpaceID;
		TESWorldSpace* worldSpace;
	};                        // 30
};

void Form14028b620::TESRegion_InitItemImpl()
{
	if (IsDeleted())
		return;
	uint32_t formID = worldSpaceID;
	TESForm_AddCompileIndex(&formID, TESForm_GetFile(-1));
	TESWorldSpace* resolved = dynamic_cast<TESWorldSpace*>(TESForm_GetFormByNumericID(formID));
	if (resolved) {
		worldSpace = resolved;
		if (IsFlag6() && !DAT_1458cf080->shuttingDown)
			resolved->TESWorldSpace_SetHasBorderRegion(true);
	}
	for (ListenerNode* node = listeners; node && node->item; node = node->next)
		node->item->OnFormInit(this);
	TESForm_SetInitialized(true);
}
}   // namespace f4m_14028b620

// @f4 0x14028b720
// TESRegion::GetWeatherOfType   tesregion.cpp:296
namespace f4m_14028b730 {
extern "C" void* DAT_1436df5d0;
extern "C" void* DAT_1436df5a8;
extern "C" void* TESRegionDataList_Find(void* self, int type);
extern "C" void* RTDynamicCast(void* obj, void* type, void* srcType, void* targetType, int flag);
extern "C" void* TESWeatherList_GetWeatherOfType(void* self, int value);

struct Cls_14028b730 {
    uint8_t unk00[0x20];
    void* ptr20;
};

extern "C" void* TESRegion_GetWeatherOfType(Cls_14028b730* self, int value)
{
    void* p = self->ptr20;
    if (p != nullptr) {
        void* obj = TESRegionDataList_Find(p, 3);
        void* result = RTDynamicCast(obj, nullptr, &DAT_1436df5a8, &DAT_1436df5d0, 0);
        if (result != nullptr) {
            return TESWeatherList_GetWeatherOfType(reinterpret_cast<uint8_t*>(result) + 0x10, value);
        }
    }
    return nullptr;
}
}   // namespace f4m_14028b730

// @f4 0x14028b780
// TESRegion::SetCurrentWeather   tesregion.cpp:310
namespace f4m_14028b790 {
struct ListEntry {
    uint8_t unk00[0x10];
    uint8_t data[8];
};

struct EntryList;
ListEntry* TESRegionDataList_Find(EntryList* list, uint32_t type);
bool TESWeatherList_UsesWeather(void* data, void* candidate);
void* TESWeatherList_GetRandomWeather(void* data);

struct Selector {
    void TESRegion_SetCurrentWeather(void* candidate);

    uint8_t unk00[0x20];
    EntryList* list;
    uint8_t unk28[0x10];
    void* current;
};

// Selects the candidate when the type-3 entry accepts it, else that entry's default.
void Selector::TESRegion_SetCurrentWeather(void* candidate) {
    if (list) {
        ListEntry* entry = TESRegionDataList_Find(list, 3);
        if (entry && TESWeatherList_UsesWeather(entry->data, candidate)) {
            current = candidate;
            return;
        }
    }
    void* result = 0;
    if (list) {
        ListEntry* entry = TESRegionDataList_Find(list, 3);
        if (entry) {
            result = TESWeatherList_GetRandomWeather(entry->data);
        }
    }
    current = result;
}
}   // namespace f4m_14028b790

// @f4 0x14028b800
// TESRegion::SelectWeather   tesregion.cpp:267
namespace f4m_14028b810 {
struct Inner_14028b810
{
    char pad00[0x10];
    char sub[1];            // 0x10
};

struct Child_14028b810
{
    char pad00[0x20];
    void* child;            // 0x20

    void* TESRegion_SelectWeather();
};

Inner_14028b810* TESRegionDataList_Find(void* child, uint32_t type);
void* TESWeatherList_GetRandomWeather(void* sub);

void* Child_14028b810::TESRegion_SelectWeather()
{
    if (child)
    {
        Inner_14028b810* inner = TESRegionDataList_Find(child, 3);
        if (inner)
            return TESWeatherList_GetRandomWeather(inner->sub);
    }
    return 0;
}
}   // namespace f4m_14028b810

// @f4 0x14028b840
// TESRegion::UsesWeather   tesregion.cpp:281
namespace f4m_14028b850 {
extern "C" void* TESRegionDataList_Find(void* self, uint32_t type);
extern "C" bool TESWeatherList_UsesWeather(void* self, void* arg);

extern "C" bool TESRegion_UsesWeather(void* self, void* arg)
{
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20);
    if (obj != nullptr) {
        void* result = TESRegionDataList_Find(obj, 3);
        if (result != nullptr) {
            return TESWeatherList_UsesWeather(reinterpret_cast<uint8_t*>(result) + 0x10, arg);
        }
    }
    return false;
}
}   // namespace f4m_14028b850

// @f4 0x14028b8e0
// TESRegion::GetRegionMaxX   tesregion.cpp:337
namespace f4m_14028b8f0 {
extern float DAT_142c4b1f4;

float TESRegionPointList_GetMaxX(void* object);

struct Node
{
    void* unknown000;
    Node* unknown008;
};

struct Object
{
    uint8_t unknown000[0x28];
    Node* unknown028;
};

float TESRegion_GetRegionMaxX(Object* object)
{
    float best = DAT_142c4b1f4;
    for (Node* node = object->unknown028; node; node = node->unknown008) {
        void* entry = node->unknown000;
        if (!entry)
            break;
        float value = TESRegionPointList_GetMaxX(entry);
        if (value > best)
            best = value;
    }
    return best;
}
}   // namespace f4m_14028b8f0

// @f4 0x14028b9a0
// TESRegion::GetRegionMaxY   tesregion.cpp:377
namespace f4m_14028b9b0 {
extern "C" float TESRegionPointList_GetMaxY(void* self);
extern "C" float DAT_142c4b1f4;

struct Node_14028b8f0 {
    void* unk00;
    Node_14028b8f0* next;
};

struct Cls_14028b8f0 {
    uint8_t unk00[0x28];
    Node_14028b8f0* head;
};

extern "C" float TESRegion_GetRegionMaxY(Cls_14028b8f0* self)
{
    Node_14028b8f0* node = self->head;
    float best = DAT_142c4b1f4;
    if (node != nullptr) {
        do {
            void* item = node->unk00;
            if (item == nullptr) {
                break;
            }
            float v = TESRegionPointList_GetMaxY(item);
            if (v > best) {
                best = v;
            }
            node = node->next;
        } while (node != nullptr);
    }
    return best;
}
}   // namespace f4m_14028b9b0

// @f4 0x14028ba00
// TESRegion::Validate   tesregion.cpp:430
namespace f4m_14028ba10 {
// Checks a region: false when it has no point lists or no data list, when its data list fails its check, or when a
// point list before the first empty entry fails its check.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESRegionDataList
{
public:
    bool TESRegionDataList_Validate();
};

class TESRegionPointList
{
public:
    bool TESRegionPointList_Validate(bool flag);
};

// Bethesda's singly linked list (layout after CommonLibF4 BSTList.h).
template <class T>
class BSSimpleList
{
public:
    struct node_type
    {
        T value;
        node_type* next;
    };

    node_type _listHead;
};

// src: RTTI (TESRegion); fields after CommonLibF4 TESForms.h.
class TESRegion
{
public:
    bool TESRegion_Validate();

    unsigned char unknown000[0x20];
    TESRegionDataList* dataList;
    BSSimpleList<TESRegionPointList*>* pointLists;
};

bool TESRegion::TESRegion_Validate()
{
    BSSimpleList<TESRegionPointList*>* lists = pointLists;
    if (!lists || !dataList || !dataList->TESRegionDataList_Validate())
        return false;
    BSSimpleList<TESRegionPointList*>::node_type* node = &lists->_listHead;
    do
    {
        if (!node->value)
            break;
        if (!node->value->TESRegionPointList_Validate(true))
            return false;
        node = node->next;
    } while (node);
    return true;
}
}   // namespace f4m_14028ba10

// @f4 0x14028ba70
// <lambda_ac933e09171d842638a242dcd049306a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14028ba80 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_ac933e09_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14028ba80

// @f4 0x14028baf0
// <lambda_6395b9590bb6311f5221cb2d245ddd23>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14028bb00 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_6395b959_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14028bb00

// @f4 0x14028bb80
// <lambda_13ffb26abc7960af264757dd7c0f8a08>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14028bb90 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_13ffb26a_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14028bb90

// @f4 0x14028bba0
// <lambda_13ffb26abc7960af264757dd7c0f8a08>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14028bbb0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_13ffb26a(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14028bbb0

// @f4 0x14028bc30
// <lambda_14e14262c765b3be1880a1c177343527>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14028bc40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_14e14262_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14028bc40

// @f4 0x14028bc80
// <lambda_14e14262c765b3be1880a1c177343527>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14028bc90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_14e14262(ManagedObject* const& object)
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
}   // namespace f4m_14028bc90

// @f4 0x14028bd20
// ConcreteFormFactory<TESRegion,61>::ConcreteFormFactory<TESRegion,61>   tesform.h:206
namespace f4m_14028bd30 {
class TESForm;
class TESRegion;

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
ConcreteFormFactory<TESRegion, 61>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(61, this);
}
}   // namespace f4m_14028bd30

// @f4 0x14028bd50
// BSSimpleList<TESRegionPointList *>::~BSSimpleList<TESRegionPointList *>   bssimplelist.inl:40
namespace f4m_14028bd60 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_dtor(node);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_14028bd60

// @f4 0x14028bdf0
// ConcreteFormFactory<TESRegion,61>::~ConcreteFormFactory<TESRegion,61>   tesform.h:207
namespace f4m_14028be00 {
class TESRegion;

// src: RTTI
class IFormFactory
{
public:
    virtual ~IFormFactory();
};

void IFormFactory_UnregisterFormFactory(uint8_t formType);         // unregisters the factory for the form type
void IFormFactory_dtor(IFormFactory* factory);    // base class destructor

// src: RTTI
template <class Form, uint32_t FormType>
class ConcreteFormFactory : public IFormFactory
{
public:
    ConcreteFormFactory() {}
    virtual ~ConcreteFormFactory();

    void ConcreteFormFactory_dtor();
};

// Destructor: unregisters the factory, then runs the base destructor.
template <>
void ConcreteFormFactory<TESRegion, 0x3D>::ConcreteFormFactory_dtor()
{
    // A destructor first reinstalls its own vtable; the trivial constructor does exactly that.
    this->ConcreteFormFactory::ConcreteFormFactory();
    IFormFactory_UnregisterFormFactory(0x3D);
    IFormFactory_dtor(this);
}
}   // namespace f4m_14028be00

// @f4 0x14028be20
// BSSimpleList<TESRegionPointList *>::`scalar deleting destructor'
namespace f4m_14028be30 {
// BSSimpleList_scalar_deleting_destructor: the deleting
// destructor). Runs the destructor body, then returns the object to its pool when bit 0 of
// a_flags asks for it, setting the pool up first if that has not happened yet.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

class PooledObject
{
public:
    virtual PooledObject* BSSimpleList_scalar_deleting_destructor(unsigned int a_flags);

    void BSSimpleList_dtor();
};

PooledObject* PooledObject::BSSimpleList_scalar_deleting_destructor(unsigned int a_flags)
{
    BSSimpleList_dtor();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_14028be30

// @f4 0x14028be80
// ConcreteFormFactory<TESRegion,61>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14028be90 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESRegion;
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

ConcreteFormFactory<TESRegion, 61>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESRegion, 61>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESRegion, 61>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14028be90
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14028bef0
// TESRegion::`scalar deleting destructor'
namespace f4m_14028bf00 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESRegion_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESRegion_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESRegion_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14028bf00

// @f4 0x14028bf50
// TESRegionDataList::`scalar deleting destructor'
namespace f4m_14028bf60 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESRegionDataList_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESRegionDataList_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESRegionDataList_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14028bf60

// @f4 0x14028bfb0
// TESRegionPointList::`scalar deleting destructor'
namespace f4m_14028bfc0 {
// TESRegionPointList_scalar_deleting_destructor: deleting destructor. Runs the destructor body, then returns the object to its pool when bit 0 of
// a_flags asks for it, setting the pool up first if that has not happened yet.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

class CombatValueNode
{
public:
    virtual CombatValueNode* TESRegionPointList_scalar_deleting_destructor(unsigned int a_flags);

    void TESRegionPointList_dtor();
};

CombatValueNode* CombatValueNode::TESRegionPointList_scalar_deleting_destructor(unsigned int a_flags)
{
    TESRegionPointList_dtor();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_14028bfc0

// @f4 0x14028c010
// BSSimpleList<TESRegionPointList *>::AddTail   bssimplelist.inl:237
namespace f4m_14028c020 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode14028c020 {
    explicit ListNode14028c020(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode14028c020* next;  // 08

    void BSSimpleList_AddTail(void* const& value, ListNode14028c020* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode14028c020::BSSimpleList_AddTail(void* const& value, ListNode14028c020* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode14028c020* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (createNode != NULL)
        {
            node->next = createNode(value, context);
            return;
        }
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = MemoryManager_Allocate(DAT_1438cc980, sizeof(ListNode14028c020), 0, false);
        node->next = memory ? new (memory) ListNode14028c020(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace f4m_14028c020

// @f4 0x14028c0e0
// ConcreteFormFactory<TESRegion,61>::Create   tesform.h:210
namespace f4m_14028c0f0 {
struct Region;
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
Region* TESRegion_ctor(void* memory);

Region* ConcreteFormFactory_Create()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
    return memory ? TESRegion_ctor(memory) : 0;
}
}   // namespace f4m_14028c0f0

// @f4 0x14028c140
// ConcreteFormFactory<TESRegion,61>::GetFormID   tesform.h:219
namespace f4m_14028c150 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESRegion factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESRegionFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x3d);
}
}   // namespace f4m_14028c150

// @f4 0x14028c150
// ConcreteFormFactory<TESRegion,61>::GetFormName   tesform.h:215
namespace f4m_14028c160 {
class TESRegionFactory
{
public:
    virtual ~TESRegionFactory();
    virtual const char* ConcreteFormFactory_GetFormName() const;

private:
    const char* formName;
};

const char* TESRegionFactory::ConcreteFormFactory_GetFormName() const
{
    return formName;
}
}   // namespace f4m_14028c160

// @f4 0x14028c160
// BSSimpleList<TESRegionData *>::GetItem   bssimplelist.inl:80
namespace f4m_14028c170 {
// Returns the object itself.
void* BSSimpleList_GetItem(void* self) { return self; }
}   // namespace f4m_14028c170

// @f4 0x14028c170
// BSSimpleList<TESRegionPointList *>::GetItem   bssimplelist.inl:80
namespace f4m_14028c180 {
// Returns the object itself.
void* BSSimpleList_GetItem_2(void* self) { return self; }
}   // namespace f4m_14028c180

// @f4 0x14028c180
// BSSimpleList<TESRegionData *>::GetNext   bssimplelist.inl:86
namespace f4m_14028c190 {
struct PointerField {
    void* unk00;   // 0x00
    void* value;   // 0x08
};

void* BSSimpleList_GetNext(PointerField* self)
{
    return self->value;
}
}   // namespace f4m_14028c190

// @f4 0x14028c190
// BSSimpleList<TESRegionPointList *>::GetNext   bssimplelist.inl:86
namespace f4m_14028c1a0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSSimpleList_GetNext_2(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14028c1a0

// @f4 0x14028c1a0
// TESRegionDataWeather::GetRandomWeather   tesregiondataweather.h:58
namespace f4m_14028c1b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void TESWeatherList_GetRandomWeather(void*);

void TESRegionDataWeather_GetRandomWeather(Object* apArg1)
{
    TESWeatherList_GetRandomWeather(&apArg1->m10);
}
}   // namespace f4m_14028c1b0

// @f4 0x14028c1b0
// TESRegion::GetRegionDataList   tesregion.h:78
namespace f4m_14028c1c0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* TESRegion_GetRegionDataList(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_14028c1c0

// @f4 0x14028c1c0
// TESDataHandler::GetRegionDataManager   tesdatahandler.h:666
namespace f4m_14028c1d0 {
struct Obj {
    char m_pad_0x0[0x1018];
    void* m_value;
};

void* TESDataHandler_GetRegionDataManager(Obj* self) { return self->m_value; }
}   // namespace f4m_14028c1d0

// @f4 0x14028c1d0
// TESRegion::GetRegionPointLists   tesregion.h:79
namespace f4m_14028c1e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* TESRegion_GetRegionPointLists(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_14028c1e0

// @f4 0x14028c1e0
// TESRegionDataWeather::GetWeatherOfType   tesregiondataweather.h:67
namespace f4m_14028c1f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void TESWeatherList_GetWeatherOfType(void*);

void TESRegionDataWeather_GetWeatherOfType(Object* apArg1)
{
    TESWeatherList_GetWeatherOfType(&apArg1->m10);
}
}   // namespace f4m_14028c1f0

// @f4 0x14028c1f0
// TESRegion::GetWorldSpace   tesregion.h:80
namespace f4m_14028c200 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* TESRegion_GetWorldSpace(UnkObject* self) {
    return self->unk30;
}
}   // namespace f4m_14028c200

// @f4 0x14028c200
// BSSimpleList<TESRegionPointList *>::IsEmpty   bssimplelist.inl:46
namespace f4m_14028c210 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" bool BSSimpleList_IsEmpty(TargetStruct* self)
{
    if (self->unk08 != 0 || self->unk00 != 0)
    {
        return false;
    }
    return true;
}
}   // namespace f4m_14028c210

// @f4 0x14028c220
// BSSimpleList<TESRegionPointList *>::Remove   bssimplelist.inl:125
namespace f4m_14028c230 {
struct ListNode {
    void* item;
    ListNode* next;
};

void BSSimpleList_dtor(ListNode* node);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

typedef void (*NodeCallback)(ListNode* node, void* context);

// Removes the first node holding the given item from a singly linked list whose head node is embedded.
void BSSimpleList_Remove(ListNode* list, void** itemPointer, NodeCallback callback, void* context)
{
    void* item = *itemPointer;
    if (item == 0)
        return;
    ListNode* second = list->next;
    if (second == 0 && list->item == 0)
        return;
    ListNode* previous = list;
    ListNode* node = list;
    do {
        if (node->item == item)
            break;
        previous = node;
        node = node->next;
    } while (node);
    if (node == 0)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (callback) {
                callback(second, context);
                return;
            }
            BSSimpleList_dtor(second);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, second, false);
        } else {
            list->item = 0;
        }    } else {
        previous->next = node->next;
        node->next = 0;
        if (callback) {
            callback(node, context);
            return;
        }
        BSSimpleList_dtor(node);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, node, false);
    }
}
}   // namespace f4m_14028c230

// @f4 0x14028c350
// BSSimpleList<TESRegionPointList *>::RemoveAll   bssimplelist.inl:19
namespace f4m_14028c360 {
struct ListNode
{
    void* item;
    ListNode* next;
};

struct ItemList
{
    void* current;
    ListNode* head;
};

typedef void (*NodeCallback)(ListNode* node, void* context);

void* BSSimpleList_scalar_deleting_destructor(ListNode* node, unsigned int flags);  // the node's deleting destructor

// Unlinks every node, handing each to the callback or deleting it, and leaves the list empty.
void BSSimpleList_RemoveAll(ItemList* list, NodeCallback callback, void* context)
{
    while (list->head != NULL)
    {
        ListNode* next = list->head->next;
        list->head->next = NULL;
        if (callback != NULL)
            callback(list->head, context);
        else if (list->head != NULL)
            BSSimpleList_scalar_deleting_destructor(list->head, 1);
        list->head = next;
    }
    list->current = NULL;
}
}   // namespace f4m_14028c360

// @f4 0x14028c3e0
// BSSimpleList<TESRegionPointList *>::RemoveHead   bssimplelist.inl:190
namespace f4m_14028c3f0 {
extern "C" void BSSimpleList_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Node_14028c3f0 {
    Node_14028c3f0* next;
    Node_14028c3f0* prev;
};

struct List_14028c3f0 {
    Node_14028c3f0* head;
    Node_14028c3f0* tail;
};

extern "C" void BSSimpleList_RemoveHead(List_14028c3f0* self, void (*callback)(void*, void*), void* arg)
{
    Node_14028c3f0* node = self->tail;
    if (node != nullptr) {
        self->tail = node->prev;
        self->head = node->next;
        node->prev = nullptr;
        if (callback != nullptr) {
            callback(node, arg);
            return;
        }
        BSSimpleList_dtor(node);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, node, false);
        return;
    }
    self->head = nullptr;
}
}   // namespace f4m_14028c3f0

// @f4 0x1429bf5e0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429bf5f0 {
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
}   // namespace f4m_1429bf5f0

// @f4 0x1429bf610
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429bf620 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429bf620

// @f4 0x1429bf620
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429bf630 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429bf630

// @f4 0x1429bf630
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429bf640 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429bf640

// @f4 0x1429bf640
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429bf650 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429bf650

// @f4 0x1429bf650
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429bf660 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429bf660

// @f4 0x1429bf660
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429bf670 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429bf670

// @f4 0x1429bf670
// `anonymous namespace'::`dynamic initializer for 'sRegionFactory''   tesregion.cpp:32
namespace f4m_1429bf680 {
extern unsigned char sRegionFactory_f[];
void IFormFactory_RegisterFormFactory(unsigned char, void*);
void atexit_f(void (*)());
void destroy_sRegionFactory();

void init_sRegionFactory()
{
    IFormFactory_RegisterFormFactory(0x3d, sRegionFactory_f);
    atexit_f(destroy_sRegionFactory);
}
}   // namespace f4m_1429bf680

// @f4 0x142b61c30
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b61c40 {
class BSHandleRefObject142b61c40 {
public:
    virtual ~BSHandleRefObject142b61c40();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b61c40 {
    BSHandleRefObject142b61c40* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b61c40 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b61c40()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b61c40* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b61c40* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b61c40

// @f4 0x142b61c90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b61ca0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b61ca0

// @f4 0x142b61ca0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b61cb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b61cb0

// @f4 0x142b61cb0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b61cc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b61cc0

// @f4 0x142b61cc0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b61cd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b61cd0
