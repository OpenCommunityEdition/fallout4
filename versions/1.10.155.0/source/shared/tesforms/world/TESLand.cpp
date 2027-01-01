#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include <float.h>
#include "BSTArray.h"
#include <new>
#include <emmintrin.h>
#include "NiPoint3.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <cstdint>
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"

// @f4 0x14039c3a0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14039c3b0 {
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
}   // namespace f4m_14039c3b0

// @f4 0x14039c3f0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14039c400 {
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
}   // namespace f4m_14039c400

// @f4 0x14039c440
// TESObjectLAND::TESObjectLAND   tesland.cpp:566
namespace f4m_14039c450 {
// src: PC_PDB_2019 0x14039c450
// Shared/Forms/TESObjectLAND.cpp

class TESFile;
class TESObjectCELL;
class QueuedFile;

template <class T>
class NiPointer_14039c450
{
public:
    NiPointer_14039c450() : m_pObject(0) {}

    T* m_pObject;
};

// TESForm, only what this constructor touches.  src: modding community (layout)
class TESForm
{
public:
    TESForm() throw();
    virtual ~TESForm();

    TESFile** pSourceFiles;
    unsigned int uiFormFlags;
    unsigned int uiFormID;
    unsigned short usInGameFormFlags;
    unsigned char cFormType;
};

class TESChildCell
{
public:
    virtual ~TESChildCell();
};

// The land record's flags (4 bytes, cleared here).
struct OBJ_LAND
{
    unsigned int uiFlags;
};

extern bool TESObjectLAND_bStaticsDefined;          // the LoadedLandData pool is initialised
extern unsigned int TESObjectLAND_iLANDsinuse;  // the number of TESObjectLAND objects built

class TESObjectLAND : public TESForm, public TESChildCell
{
public:
    struct LoadedLandData
    {
        static void InitSDM() throw();
    };

    TESObjectLAND() throw();
    virtual ~TESObjectLAND();

    OBJ_LAND Data;
    TESObjectCELL* pParentCell;
    NiPointer_14039c450<QueuedFile> spQueuedTextures;
    LoadedLandData* pLoadedData;
};

TESObjectLAND::TESObjectLAND() throw()
{
    if (!TESObjectLAND_bStaticsDefined)
    {
        LoadedLandData::InitSDM();
        TESObjectLAND_bStaticsDefined = true;
    }
    Data = OBJ_LAND();
    pParentCell = 0;
    pLoadedData = 0;
    unsigned char& type = cFormType;
    type = 0x4b;  // FORM_TYPE LAND
    ++TESObjectLAND_iLANDsinuse;
}
}   // namespace f4m_14039c450

// @f4 0x14039c4b0
// TESObjectLAND::~TESObjectLAND   tesland.cpp:589
namespace f4m_14039c4c0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    uint8_t pad28[0x10];
    Object2* m38; // +0x38
};

struct Object2
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};


extern __declspec(thread) int etMemContextS;
extern int TESObjectLAND_iLANDsinuse;
extern unsigned char DAT_142c85ec0[];
extern unsigned char DAT_142c85ed8[];
extern unsigned char DAT_142c86130[];
void TESForm_dtor(void*);
void TESForm_ClearData(void*);
void TESObjectLAND_UnLoadVertices(void*);

void TESObjectLAND_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c85ed8;
    apArg1->m20 = DAT_142c86130;
    int value = etMemContextS;
    etMemContextS = 0x69;
    TESObjectLAND_UnLoadVertices(apArg1);
    --TESObjectLAND_iLANDsinuse;
    TESForm_ClearData(apArg1);
    TESObjectLAND_UnLoadVertices(apArg1);
    etMemContextS = value;
    if (apArg1->m38 != 0)
    {
        Object2* value5 = apArg1->m38;
        long count0 = _InterlockedDecrement((long*)&apArg1->m38->m30);
        if (count0 == 0)
        {
            value5->vf0(1);
        }
    }
    apArg1->m20 = DAT_142c85ec0;
    TESForm_dtor(apArg1);
}
}   // namespace f4m_14039c4c0

// @f4 0x14039c560
// TESObjectLAND::CreateDuplicateForm   tesland.cpp:880
namespace f4m_14039c570 {
// Duplicates the land as any form does (never with an editor ID) and returns the copy as land.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

template <class Key, class Value> class BSTHashMap;

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    TESForm* TESForm_CreateDuplicateForm(bool createEditorID, BSTHashMap<TESForm*, TESForm*>* copyMap);   // TESForm's CreateDuplicateForm (src: CommonLibF4 TESForms.h, slot 0C)
};

// src: RTTI (TESObjectLAND)
class TESObjectLAND : public TESForm
{
public:
    TESForm* TESObjectLAND_CreateDuplicateForm(bool createEditorID, BSTHashMap<TESForm*, TESForm*>* copyMap);   // CreateDuplicateForm
};

TESForm* TESObjectLAND::TESObjectLAND_CreateDuplicateForm(bool createEditorID, BSTHashMap<TESForm*, TESForm*>* copyMap)
{
    return dynamic_cast<TESObjectLAND*>(TESForm::TESForm_CreateDuplicateForm(false, copyMap));
}
}   // namespace f4m_14039c570

// @f4 0x14039cef0
// TESObjectLAND::SetFormID   tesland.cpp:2810
namespace f4m_14039cf00 {
// src: PC_PDB_2019 0x14039cf00

class NiAVObject;
class NiNode;
class TESObjectCELL;

// The visibility callback the pre-culled object map keeps for a form.
void UpdateGrassVisibility_f(void* data, bool visible);

// A fixed-capacity object array of the scene graph: 16-bit capacity and count.
struct NiObjectArray {
public:
    NiAVObject** data;      // 0x00
    uint16_t capacity;      // 0x08
    uint16_t size;          // 0x0A

    NiAVObject* GetAt(uint16_t index) const
    {
        if (index >= size)
            return nullptr;
        return data[index];
    }
};

// The scene-graph node a cell's 3D is built on.
class NiNode {
public:
    uint8_t unk00[0x128];
    NiObjectArray children;  // 0x128
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

namespace BSPreCulledObjects {
    void UpdateIDto3DMap(uint32_t aiID, NiAVObject* apObject);
    void AddVisibilityCallBackForID(uint32_t aiID, const BSTTuple<void (*)(void*, bool), void*>& callback);
}

// The land record's own data block.
struct OBJ_LAND {
    uint32_t flags;    // 0x00
    uint32_t unk04;    // 0x04
};

class TESForm {
public:
    virtual void SetFormID(uint32_t aiID, bool abUpdateFile);
    bool IsCreated() const;

    uint32_t unk08;    // 0x08
    uint32_t unk0c;    // 0x0C
    uint32_t unk10;    // 0x10
    uint32_t formID;   // 0x14
    uint32_t unk18;    // 0x18
    uint32_t unk1c;    // 0x1C
};

class TESChildCell {
public:
    virtual ~TESChildCell();
};

class TESObjectCELL {
public:
    NiNode* Get3D() const;

    uint8_t unk00[0x30];
};

class TESObjectLAND : public TESForm, public TESChildCell {
public:
    virtual void SetFormID(uint32_t aiID, bool abUpdateFile);

    OBJ_LAND Data;               // 0x28
    TESObjectCELL* pParentCell;  // 0x30
    void* spQueuedTextures;      // 0x38
    void* pLoadedData;           // 0x40
};

void TESObjectLAND::SetFormID(uint32_t aiID, bool abUpdateFile)
{
    const bool loading = (Data.flags & 0x400) != 0;
    if (pLoadedData && !loading && !IsCreated()) {
        BSPreCulledObjects::UpdateIDto3DMap(formID, nullptr);

        NiNode* pNode = pParentCell->Get3D();
        NiAVObject* pObject = pNode ? pNode->children.GetAt(2) : nullptr;
        BSPreCulledObjects::UpdateIDto3DMap(aiID, pObject);

        if (pParentCell) {
            BSTTuple<void (*)(void*, bool), void*> callback;
            callback.first = &UpdateGrassVisibility_f;
            callback.second = pParentCell;
            BSPreCulledObjects::AddVisibilityCallBackForID(formID, callback);
        }
    }
    TESForm::SetFormID(aiID, abUpdateFile);
}
}   // namespace f4m_14039cf00

// @f4 0x14039cfb0
// TESObjectLAND::ClearData   tesland.cpp:890
namespace f4m_14039cfc0 {
void TESForm_ClearData(void*);
void TESObjectLAND_UnLoadVertices(void*);

void TESObjectLAND_ClearData(void* apArg1)
{
    TESForm_ClearData(apArg1);
    TESObjectLAND_UnLoadVertices(apArg1);
}
}   // namespace f4m_14039cfc0

// @f4 0x14039cfe0
// TESObjectLAND::SetAltered   tesland.cpp:3203
namespace f4m_14039cff0 {
// Marks the land altered or not as any form does; when altered, its parent cell is marked altered too.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESFile;
class TESForm;
class TESObjectREFR;
class TESBoundObject;
class TESWaterForm;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
class BGSPreviewTransform;
class BGSSoundTagComponent;
class BGSSoundDescriptorForm;
class BGSVoiceType;
class BSFixedString;
class TBO_InstanceData;
class NiAVObject;
class Actor;
struct FORM;
struct FORM_GROUP;
template <class Key, class Value> class BSTHashMap;
template <class T> class NiPointer;
template <class CharT> class BSStringT;

namespace BGSMod
{
    namespace Template
    {
        class Items;
    }
}

// src: CommonLibF4 FormComponents.h
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();                                                  // 00
    virtual uint32_t GetFormComponentType() const;                                 // 01
    virtual void InitializeDataComponent();                                        // 02
    virtual void ClearDataComponent();                                             // 03
    virtual void InitComponent();                                                  // 04
    virtual void CopyComponent(BaseFormComponent* copy);                           // 06
    virtual void CopyComponent(BaseFormComponent* copy, TESForm* owner);           // 05
};

// src: RTTI (TESForm); slots and members after CommonLibF4 TESForms.h.
class TESForm : public BaseFormComponent
{
public:
    void TESForm_SetAltered(bool altered);   // TESForm's SetAltered (slot 29)

    virtual void InitializeData();                                                         // 07
    virtual void ClearData();                                                              // 08
    virtual bool Load(TESFile* file);                                                      // 09
    virtual bool LoadPartial(TESFile* file);                                               // 0A
    virtual bool LoadEdit(TESFile* file);                                                  // 0B
    virtual TESForm* CreateDuplicateForm(bool createEditorID, BSTHashMap<TESForm*, TESForm*>* copyMap);   // 0C
    virtual bool AddChange(uint32_t changeFlags);                                          // 0D
    virtual void RemoveChange(uint32_t changeFlags);                                       // 0E
    virtual bool FindInFileFast(TESFile* file);                                            // 0F
    virtual bool CheckSaveGame(BGSSaveFormBuffer* buffer) const;                           // 10
    virtual void SaveGame(BGSSaveFormBuffer* buffer);                                      // 11
    virtual void LoadGame(BGSLoadFormBuffer* buffer);                                      // 12
    virtual void InitLoadGame(BGSLoadFormBuffer* buffer);                                  // 13
    virtual void FinishLoadGame(BGSLoadFormBuffer* buffer);                                // 14
    virtual void Revert(BGSLoadFormBuffer* buffer);                                        // 15
    virtual void InitItemImpl();                                                           // 16
    virtual TESFile* GetRevertFile() const;                                                // 17
    virtual TESFile* GetDescriptionOwnerFile() const;                                      // 18
    virtual uint8_t GetSavedFormType() const;                                              // 19 (ENUM_FORM_ID)
    virtual void GetFormDetailedString(char* buffer, uint32_t size) const;                 // 1A
    virtual bool GetKnown() const;                                                         // 1B
    virtual bool GetRandomAnim() const;                                                    // 1C
    virtual bool GetPlayable(const TBO_InstanceData* data) const;                          // 1D
    virtual bool IsHeadingMarker() const;                                                  // 1E
    virtual bool IsHeadtrackMarker() const;                                                // 1F
    virtual bool GetDangerous() const;                                                     // 20
    virtual bool QHasCurrents() const;                                                     // 21
    virtual bool GetObstacle() const;                                                      // 22
    virtual bool QIsLODLandObject() const;                                                 // 23
    virtual bool GetOnLocalMap() const;                                                    // 24
    virtual bool GetMustUpdate() const;                                                    // 25
    virtual void SetOnLocalMap(bool value);                                                // 26
    virtual bool GetIgnoredBySandbox() const;                                              // 27
    virtual void SetDelete(bool deleted);                                                  // 28
    virtual void SetAltered(bool altered);                                                 // 29
    virtual void SaveObjectBound();                                                        // 2A
    virtual void LoadObjectBound(TESFile* file);                                           // 2B
    virtual void SavePreviewTransform(uint32_t chunkID);                                   // 2C (CHUNK_ID)
    virtual void LoadPreviewTransform(TESFile* file);                                      // 2D
    virtual bool IsBoundObject() const;                                                    // 2E
    virtual bool IsObject() const;                                                         // 2F
    virtual bool IsMagicItem() const;                                                      // 30
    virtual bool IsWater() const;                                                          // 31
    virtual TESObjectREFR* IsReference();                                                  // 33
    virtual const TESObjectREFR* IsReference() const;                                      // 32
    virtual uint32_t GetRefCount() const;                                                  // 34
    virtual const char* GetTextForParsedSubTag(const BSFixedString& subTag) const;         // 35
    virtual void Copy(TESForm* copy);                                                      // 36
    virtual bool BelongsInGroup(FORM* groupFORM, bool allowParentGroups, bool currentOnly);   // 37
    virtual void CreateGroupData(FORM* outGroupFORM, FORM_GROUP* parentGroup);             // 38
    virtual uint32_t GetFormEditorIDLength() const;                                        // 39
    virtual const char* GetFormEditorID() const;                                           // 3A
    virtual bool SetFormEditorID(const char* editorID);                                    // 3B
    virtual bool IsParentForm();                                                           // 3C
    virtual bool IsParentFormTree();                                                       // 3D
    virtual bool IsFormTypeChild(uint8_t type);                                            // 3E
    virtual bool LoopingActivate(TESObjectREFR* itemActivated, TESObjectREFR* actionRef);  // 3F
    virtual bool Activate(TESObjectREFR* itemActivated, TESObjectREFR* actionRef, TESBoundObject* objectToGet,
                          int32_t count);                                                  // 40
    virtual void SetFormID(uint32_t id, bool updateFile);                                  // 41
    virtual const char* GetObjectTypeName() const;                                         // 42
    virtual bool QAvailableInGame() const;                                                 // 43
    virtual BGSMod::Template::Items* GetObjectTemplate();                                  // 44
    virtual BGSPreviewTransform* GetPreviewTransform();                                    // 45
    virtual BGSSoundTagComponent* GetSoundTagComponent();                                  // 46
    virtual uint32_t GetFilledSlots() const;                                               // 47
    virtual uint32_t GetFilledSlotsImpl() const;                                           // 48
    virtual float GetDesirability(TBO_InstanceData* instanceData, const TESForm* user) const;   // 49

    void* sourceFiles;          // 08 (TESFileContainer)
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1A (ENUM_FORM_ID)
    unsigned char unknown01B[0x5];
};

// src: RTTI (TESObjectCELL)
class TESObjectCELL : public TESForm
{
};

// src: RTTI (TESChildCell)
class TESChildCell
{
public:
    virtual ~TESChildCell();
};

// src: RTTI (TESObjectLAND; TESChildCell at +0x20); parentCell after CommonLibF4 TESForms.h
class TESObjectLAND : public TESForm, public TESChildCell
{
public:
    void TESObjectLAND_SetAltered(bool altered);   // TESObjectLAND's SetAltered (slot 29)

    unsigned char unknown028[0x8];   // data
    TESObjectCELL* parentCell;       // 030
};

void TESObjectLAND::TESObjectLAND_SetAltered(bool altered)
{
    TESForm::TESForm_SetAltered(altered);
    if (altered && parentCell)
        parentCell->SetAltered(true);
}
}   // namespace f4m_14039cff0

// @f4 0x14039d020
// TESObjectLAND::BelongsInGroup   tesland.cpp:3221
namespace f4m_14039d030 {
extern uint32_t DAT_1436d6810;

struct Value {
    uint32_t tag;
    uint32_t field04;
    uint32_t id;
    uint32_t kind;
};

struct Handler {
    void** vtable;
};

struct Holder {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    Handler* handler;
};

bool TESForm_FormIDMatchesWithoutIndex(Handler* handler, uint32_t id);

bool TESObjectLAND_BelongsInGroup(Holder* self, Value* value, bool flag)
{
    if (value && value->tag == DAT_1436d6810) {
        uint32_t kind = value->kind;
        Handler* handler = self->handler;
        switch (kind) {
        case 6:
            if (!flag)
                return false;
        case 8:
        case 9:
            if (TESForm_FormIDMatchesWithoutIndex(handler, value->id))
                return (bool)(value->kind != 8);
            return false;
        default:
            if (!flag)
                return false;
            return ((bool (*)(Handler*, Value*, bool))handler->vtable[0x1b8 / 8])(handler, value, flag);
        }
    }
    return false;
}
}   // namespace f4m_14039d030

// @f4 0x14039d090
// TESObjectLAND::CreateGroupData   tesland.cpp:3283
namespace f4m_14039d0a0 {
struct FORM {
    unsigned form, length, flags, iFormID, iVersionControl;
    unsigned short sFormVersion, sVCVersion;
};
struct FORM_GROUP {
    FORM GroupData;
    unsigned __int64 iGroupOffset;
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
    virtual ~TESChildCell();
};
class TESObjectCELL : public TESForm {
public:
    unsigned GetGroupSubBlockKey();
};
class TESObjectLAND : public TESForm, public TESChildCell {
public:
    virtual void CreateGroupData(FORM* apOutGroupFORM, FORM_GROUP* apParentGroup);
    unsigned Data;
    TESObjectCELL* pParentCell;
};

extern const unsigned DAT_1436d6810;
enum GroupType { InteriorSubBlock = 3, ExteriorSubBlock = 5, CellChildren = 6, TemporaryChildren = 9 };

// src: PC_PDB_2019 0x14039d0a0
void TESObjectLAND::CreateGroupData(FORM* apOutGroupFORM, FORM_GROUP* apParentGroup)
{
    if (!apOutGroupFORM)
        return;
    apOutGroupFORM->form = 0;
    if (!apParentGroup)
        return;

    // Q14: The separate cell and ID reads and the group field store order affect code generation.
    TESObjectCELL* cell = pParentCell;
    const unsigned cellID = pParentCell->iFormID;
    switch (apParentGroup->GroupData.iFormID) {
    case InteriorSubBlock:
    case ExteriorSubBlock:
        if (apParentGroup->GroupData.flags == cell->GetGroupSubBlockKey()) {
            apOutGroupFORM->form = DAT_1436d6810;
            apOutGroupFORM->iFormID = CellChildren;
            apOutGroupFORM->iVersionControl = 0;
            apOutGroupFORM->flags = cellID;
            apOutGroupFORM->length = 0;
        }
        break;
    case CellChildren:
        if (apParentGroup->GroupData.flags == cellID) {
            apOutGroupFORM->form = DAT_1436d6810;
            apOutGroupFORM->iFormID = TemporaryChildren;
            apOutGroupFORM->flags = pParentCell->iFormID;
            apOutGroupFORM->iVersionControl = 0;
            apOutGroupFORM->length = 0;
        }
        break;
    }
}
}   // namespace f4m_14039d0a0

// @f4 0x14039d140
// TESObjectLAND::FillLands8   tesland.cpp:4845
namespace f4m_14039d150 {
class TESDataHandler;
class TESWorldSpace;
class TESObjectLAND;

struct LandLoadedData {
    unsigned char pad[0x6560];
    int cellX;
    int cellY;
};

class TESObjectCELL {
public:
    unsigned char pad0[0x40];
    unsigned char cellFlags;
    unsigned char pad1[0x87];
    TESWorldSpace *pWorld;
    void GetDataXandY(int &arX, int &arY) const;
    TESObjectLAND *GetLand();
};

class TESObjectLAND {
public:
    unsigned char pad0[0x30];
    TESObjectCELL *pParentCell;
    unsigned char pad1[0x8];
    LandLoadedData *pLoadedData;

    bool LoadVertices(bool abLoad3D, bool abCreateHavokData);
    void FillLands8(TESObjectLAND **pL8, bool abForceLoad, bool *apLoaded);
};

class TESDataHandler {
public:
    TESObjectCELL *GetCellFromCellCoord(int aiX, int aiY, TESWorldSpace *apWorldSpace, bool abCreateCell);
};

extern TESDataHandler *DAT_1458cf080;

// src: PC_PDB_2019 0x14039d150
void TESObjectLAND::FillLands8(TESObjectLAND **pL8, bool abForceLoad, bool *apLoaded)
{
    if (!pL8)
        return;

    int iy, ix;
    (void)iy;
    if (pLoadedData) {
        ix = pLoadedData->cellX;
        iy = pLoadedData->cellY;
    } else if (pParentCell) {
        pParentCell->GetDataXandY(ix, iy);
    } else {
        ix = 0;
        iy = 0;
    }

    TESObjectCELL *pCell;
    {
        TESDataHandler *pDH = DAT_1458cf080;
        TESWorldSpace *pW = (pParentCell && !(pParentCell->cellFlags & 1)) ? pParentCell->pWorld : 0;
        pCell = pDH->GetCellFromCellCoord((short)(ix - 1), (short)(iy + 1), pW, false);
        if (pCell && pCell->GetLand()->pLoadedData) {
            pL8[0] = pCell->GetLand();
        } else if (pCell && !pCell->GetLand()->pLoadedData && abForceLoad && apLoaded) {
            pL8[0] = pCell->GetLand();
            pL8[0]->LoadVertices(false, true);
            apLoaded[0] = true;
        } else {
            pL8[0] = 0;
        }
    }
    {
        TESDataHandler *pDH = DAT_1458cf080;
        TESWorldSpace *pW = (pParentCell && !(pParentCell->cellFlags & 1)) ? pParentCell->pWorld : 0;
        pCell = pDH->GetCellFromCellCoord((short)(ix), (short)(iy + 1), pW, false);
        if (pCell && pCell->GetLand()->pLoadedData) {
            pL8[1] = pCell->GetLand();
        } else if (pCell && !pCell->GetLand()->pLoadedData && abForceLoad && apLoaded) {
            pL8[1] = pCell->GetLand();
            pL8[1]->LoadVertices(false, true);
            apLoaded[1] = true;
        } else {
            pL8[1] = 0;
        }
    }
    {
        TESDataHandler *pDH = DAT_1458cf080;
        TESWorldSpace *pW = (pParentCell && !(pParentCell->cellFlags & 1)) ? pParentCell->pWorld : 0;
        pCell = pDH->GetCellFromCellCoord((short)(ix + 1), (short)(iy + 1), pW, false);
        if (pCell && pCell->GetLand()->pLoadedData) {
            pL8[2] = pCell->GetLand();
        } else if (pCell && !pCell->GetLand()->pLoadedData && abForceLoad && apLoaded) {
            pL8[2] = pCell->GetLand();
            pL8[2]->LoadVertices(false, true);
            apLoaded[2] = true;
        } else {
            pL8[2] = 0;
        }
    }
    {
        TESDataHandler *pDH = DAT_1458cf080;
        TESWorldSpace *pW = (pParentCell && !(pParentCell->cellFlags & 1)) ? pParentCell->pWorld : 0;
        pCell = pDH->GetCellFromCellCoord((short)(ix - 1), (short)(iy), pW, false);
        if (pCell && pCell->GetLand()->pLoadedData) {
            pL8[3] = pCell->GetLand();
        } else if (pCell && !pCell->GetLand()->pLoadedData && abForceLoad && apLoaded) {
            pL8[3] = pCell->GetLand();
            pL8[3]->LoadVertices(false, true);
            apLoaded[3] = true;
        } else {
            pL8[3] = 0;
        }
    }
    {
        TESDataHandler *pDH = DAT_1458cf080;
        TESWorldSpace *pW = (pParentCell && !(pParentCell->cellFlags & 1)) ? pParentCell->pWorld : 0;
        pCell = pDH->GetCellFromCellCoord((short)(ix + 1), (short)(iy), pW, false);
        if (pCell && pCell->GetLand()->pLoadedData) {
            pL8[4] = pCell->GetLand();
        } else if (pCell && !pCell->GetLand()->pLoadedData && abForceLoad && apLoaded) {
            pL8[4] = pCell->GetLand();
            pL8[4]->LoadVertices(false, true);
            apLoaded[4] = true;
        } else {
            pL8[4] = 0;
        }
    }
    {
        TESDataHandler *pDH = DAT_1458cf080;
        TESWorldSpace *pW = (pParentCell && !(pParentCell->cellFlags & 1)) ? pParentCell->pWorld : 0;
        pCell = pDH->GetCellFromCellCoord((short)(ix - 1), (short)(iy - 1), pW, false);
        if (pCell && pCell->GetLand()->pLoadedData) {
            pL8[5] = pCell->GetLand();
        } else if (pCell && !pCell->GetLand()->pLoadedData && abForceLoad && apLoaded) {
            pL8[5] = pCell->GetLand();
            pL8[5]->LoadVertices(false, true);
            apLoaded[5] = true;
        } else {
            pL8[5] = 0;
        }
    }
    {
        TESDataHandler *pDH = DAT_1458cf080;
        TESWorldSpace *pW = (pParentCell && !(pParentCell->cellFlags & 1)) ? pParentCell->pWorld : 0;
        pCell = pDH->GetCellFromCellCoord((short)(ix), (short)(iy - 1), pW, false);
        if (pCell && pCell->GetLand()->pLoadedData) {
            pL8[6] = pCell->GetLand();
        } else if (pCell && !pCell->GetLand()->pLoadedData && abForceLoad && apLoaded) {
            pL8[6] = pCell->GetLand();
            pL8[6]->LoadVertices(false, true);
            apLoaded[6] = true;
        } else {
            pL8[6] = 0;
        }
    }
    {
        TESDataHandler *pDH = DAT_1458cf080;
        TESWorldSpace *pW = (pParentCell && !(pParentCell->cellFlags & 1)) ? pParentCell->pWorld : 0;
        pCell = pDH->GetCellFromCellCoord((short)(ix + 1), (short)(iy - 1), pW, false);
        if (pCell && pCell->GetLand()->pLoadedData) {
            pL8[7] = pCell->GetLand();
        } else if (pCell && !pCell->GetLand()->pLoadedData && abForceLoad && apLoaded) {
            pL8[7] = pCell->GetLand();
            pL8[7]->LoadVertices(false, true);
            apLoaded[7] = true;
        } else {
            pL8[7] = 0;
        }
    }
}
}   // namespace f4m_14039d150

// @f4 0x14039d6b0
// TESObjectLAND::AssignTexture   tesland.cpp:3454
namespace f4m_14039d6c0 {
// Reads the record into the local buffer.  src: reasoned name
extern "C" bool TESObjectLAND_GetCoordData(void* aSelf, void* aOut, void* a2, int aSize);

// The object being updated.  src: reasoned name
struct Self
{
    char pad000[0x28];
    unsigned int m_uFlags28;  // 0x28
};

// The record buffer.  src: reasoned name
struct Record
{
    char m_auData[0x50];
};

// Reads the record and marks the object as updated.
// src: reasoned name
void TESObjectLAND_AssignTexture(Self* self, void* a2)
{
    Record record;
    if (TESObjectLAND_GetCoordData(self, &record, a2, 8))
        self->m_uFlags28 |= 4;
}
}   // namespace f4m_14039d6c0

// @f4 0x14039d750
// TESObjectLAND::GetMainTexture   tesland.cpp:3511
namespace f4m_14039d760 {
extern "C" bool TESObjectLAND_GetCoordData(void* self, void* out, void* arg, int count);
extern "C" int TESObjectLAND_GetMainTexture(void* self, unsigned char b, unsigned short w);

struct Local14039d760 {
    void* a; void* b; void* c;
    char d;
    int e; int f; int g; int h; int i; int j; int k; int l;
    unsigned short n;
    long long tail1; long long tail2;
};

struct Self14039d760 { void* unused; };

int TESObjectLAND_GetMainTexture_2(Self14039d760* self, void* arg)
{
    Local14039d760 local;
    if (TESObjectLAND_GetCoordData(self, &local, arg, 6))
        return TESObjectLAND_GetMainTexture(self, (unsigned char)local.d, (unsigned short)local.n);
    return 0;
}
}   // namespace f4m_14039d760

// @f4 0x14039d7a0
// TESObjectLAND::GetMainTexture   tesland.cpp:3525
namespace f4m_14039d7b0 {
// Per-slot data: weights for 4 groups x 289 entries x 12 choices, then the chosen objects.
struct WeightData_14039d7b0
{
    char pad0[0x1230];
    uint8_t weights[4][0x121][12];   // 0x1230
    char pad4860[0x63c0 - 0x4860];
    void* fallback[4];               // 0x63c0
    void* choices[4][12];            // 0x63e0
};

class WeightTable_14039d7b0
{
public:
    float Weight(uint8_t group, uint16_t entry, uint16_t choice) const
    {
        float weight = 0.0f;
        if (choice < 12 && data)
            weight = data->weights[group][entry][choice] * (1.0f / 255.0f);
        return weight;
    }

    void* Choice(uint8_t group, uint16_t choice) const
    {
        void* result = 0;
        if (choice < 12 && data)
            result = data->choices[group][choice];
        return result;
    }

    void* Fallback(uint8_t group) const
    {
        void* result = 0;
        if (data)
            result = data->fallback[group];
        return result;
    }

    void* TESObjectLAND_GetMainTexture(uint8_t group, uint16_t entry);

    char pad0[0x40];
    WeightData_14039d7b0* data;   // 0x40
};

// Picks the heaviest of the 12 choices for an entry; when it does not outweigh the rest, the group's fallback.
void* WeightTable_14039d7b0::TESObjectLAND_GetMainTexture(uint8_t group, uint16_t entry)
{
    void* result = 0;
    if (group < 4 && entry < 0x121)
    {
        float best = -FLT_MAX;
        uint16_t bestChoice = 0;
        float total = 0.0f;
        for (uint16_t i = 0; i < 12; ++i)
        {
            float weight = Weight(group, entry, i);
            if (weight > best)
            {
                best = weight;
                bestChoice = i;
            }
            total += weight;
        }
        if (best > 1.0f - total)
            result = Choice(group, bestChoice);
        else
            result = Fallback(group);
    }
    return result;
}
}   // namespace f4m_14039d7b0

// @f4 0x14039d900
// TESObjectLAND::GetTextureIndex   tesland.cpp:3594
namespace f4m_14039d910 {
uint32_t TESObjectLAND_GetTextureIndex(int64_t argument1,uint8_t argument2,int64_t argument3)



{

  uint32_t value1;

  int64_t *destination2;

  

  if (((argument3 != 0) && (argument2 < 4)) && (*(int64_t *)(argument1 + 0x40) != 0)) {

    value1 = 0;

    destination2 = (int64_t *)(*(int64_t *)(argument1 + 0x40) + 0x63e0 + (uint64_t)argument2 * 0x60);

    do {

      if (*destination2 == argument3) {

        return value1;

      }

      value1 = value1 + 1;

      destination2 = destination2 + 1;

    } while (value1 < 0xc);

  }

  return 0xffffffff;

}
}   // namespace f4m_14039d910

// @f4 0x14039d950
// TESObjectLAND::GetFirstFreeIndex   tesland.cpp:3618
namespace f4m_14039d960 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown14039d960Allocator {
    void BSScrapArrayAllocator_Deallocate();

    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14039d960Functor {
    const void* const* vtable;
    Unknown14039d960Allocator* allocator;
};

void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// A BSScrapArray of pointers.
struct Unknown14039d960Array {
    Unknown14039d960Array()
    {
        allocator.heap = nullptr;
        allocator.data = nullptr;
        allocator.capacity = 0;
        BSTArrayBase_ctor(&base);
    }
    void Clear()
    {
        if (allocator.data) {
            allocator.BSScrapArrayAllocator_Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    void** Data() const { return static_cast<void**>(allocator.data); }

    uint32_t Add(void* value)
    {
        Unknown14039d960Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = DAT_142c496c8;
        new (Data() + index) void*(value);
        return index;
    }

    void Push(void* value)
    {
        Unknown14039d960Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (Data() + index) void*(value);
        }
    }

    uint32_t GetItemIndex(void* value) const
    {
        uint32_t result = 0xffffffff;
        for (uint32_t i = 0; i < base.size && result == 0xffffffff; ++i) {
            if (Data()[i] == value) {
                result = i;
            }
        }
        return result;
    }

    Unknown14039d960Allocator allocator;
    BSTArrayBase base;
};

// An entry whose identity is the pointer at +0x20.
struct Unknown14039d960Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern Unknown14039d960Entry* DAT_1459d6b78;

struct Unknown14039d960Block100 {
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
};

struct Unknown14039d960Block1000 {
    Unknown14039d960Block100 unk000;
    Unknown14039d960Block100 unk100;
    Unknown14039d960Block100 unk200;
    Unknown14039d960Block100 unk300;
    Unknown14039d960Block100 unk400;
    Unknown14039d960Block100 unk500;
    Unknown14039d960Block100 unk600;
    Unknown14039d960Block100 unk700;
    Unknown14039d960Block100 unk800;
    Unknown14039d960Block100 unk900;
    Unknown14039d960Block100 unka00;
    Unknown14039d960Block100 unkb00;
    Unknown14039d960Block100 unkc00;
    Unknown14039d960Block100 unkd00;
    Unknown14039d960Block100 unke00;
    Unknown14039d960Block100 unkf00;
};

// The object holding four main entries and four rows of twelve entries.
struct Unknown14039d960Owner {
    Unknown14039d960Block1000 unk00000;
    Unknown14039d960Block1000 unk01000;
    Unknown14039d960Block1000 unk02000;
    Unknown14039d960Block1000 unk03000;
    Unknown14039d960Block1000 unk04000;
    Unknown14039d960Block1000 unk05000;
    Unknown14039d960Block100 unk06000;
    Unknown14039d960Block100 unk06100;
    Unknown14039d960Block100 unk06200;
    uint64_t unk06300;
    uint64_t unk06308;
    uint64_t unk06310;
    uint64_t unk06318;
    uint64_t unk06320;
    uint64_t unk06328;
    uint64_t unk06330;
    uint64_t unk06338;
    uint64_t unk06340;
    uint64_t unk06348;
    uint64_t unk06350;
    uint64_t unk06358;
    uint64_t unk06360;
    uint64_t unk06368;
    uint64_t unk06370;
    uint64_t unk06378;
    uint64_t unk06380;
    uint64_t unk06388;
    uint64_t unk06390;
    uint64_t unk06398;
    uint64_t unk063a0;
    uint64_t unk063a8;
    uint64_t unk063b0;
    uint64_t unk063b8;
    Unknown14039d960Entry* unk063c0[4];
    Unknown14039d960Entry* unk063e0[4][12];
};

class Unknown14039d960 {
public:
    int32_t TESObjectLAND_GetFirstFreeIndex(uint8_t row, Unknown14039d960Entry* entry);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Unknown14039d960Owner* unk40;
};

// Collects the distinct entries of a row (its main entry first) and returns the first empty column of the row; -1
// when the row is full, out of range, or when more than three distinct entries are found and entry is not among them.
int32_t Unknown14039d960::TESObjectLAND_GetFirstFreeIndex(uint8_t row, Unknown14039d960Entry* entry)
{
    int32_t result = -1;
    if (row < 4 && unk40) {
        Unknown14039d960Array entries;
        Unknown14039d960Entry* main = unk40->unk063c0[row];
        if (!main) {
            main = DAT_1459d6b78;
        }
        entries.Add(main->unk20);
        for (uint32_t i = 0; i < 12; ++i) {
            Unknown14039d960Entry* column = unk40->unk063e0[row][i];
            if (!column) {
                if (result == -1) {
                    result = i;
                }
            } else {
                void* value = column->unk20;
                if (entries.GetItemIndex(value) == 0xffffffff) {
                    entries.Push(value);
                }
            }
        }
        if (result != -1 && entries.base.size > 3) {
            void* value = entry->unk20;
            if (entries.GetItemIndex(value) == 0xffffffff) {
                result = -1;
            }
        }
        entries.Clear();
    }
    return result;
}
}   // namespace f4m_14039d960

// @f4 0x14039dbc0
// TESObjectLAND::GetDefaultTexturePercent   tesland.cpp:3681
namespace f4m_14039dbd0 {
struct TerrainWeights
{
    char terrainData[0x1230];
    uint8_t weights[4 * 289 * 12];
};

struct Terrain
{
    char terrainState[0x40];
    TerrainWeights* layerWeights;

    float TESObjectLAND_GetDefaultTexturePercent(int32_t quadrant, int32_t vertex) const;
};

float Terrain::TESObjectLAND_GetDefaultTexturePercent(int32_t quadrant, int32_t vertex) const
{
    float total = 0.0f;
    if (quadrant < 4 && vertex < 289 && layerWeights)
    {
        const uint8_t* rows = layerWeights->weights + 2;
        const ptrdiff_t index = static_cast<ptrdiff_t>(quadrant) * 289 + vertex;
        // Each vertex stores twelve layer weights in two groups of six.
        const uint8_t* group = rows + index * 12;
        for (size_t remaining = 2; remaining; --remaining, group += 6)
        {
            total += group[-2] * (1.0f / 255.0f);
            total += group[-1] * (1.0f / 255.0f);
            total += group[0] * (1.0f / 255.0f);
            total += group[1] * (1.0f / 255.0f);
            total += group[2] * (1.0f / 255.0f);
            total += group[3] * (1.0f / 255.0f);
        }
        return 1.0f - total;
    }
    return total;
}
}   // namespace f4m_14039dbd0

// @f4 0x14039dcc0
// TESObjectLAND::GetTexturePercent   tesland.cpp:3703
namespace f4m_14039dcd0 {
// addr: 0x14039dcd0
// src: reasoned

struct LandAlphaData_14039dcd0 {
    uint8_t unk00[0x1230];
    uint8_t alpha[4][0x121][12];
};

struct LandTexture_14039dcd0 {
    float TESObjectLAND_GetTexturePercent(uint8_t quadrant, uint16_t vertex, uint16_t layer);

    uint8_t unk00[0x40];
    LandAlphaData_14039dcd0* data;
};

float LandTexture_14039dcd0::TESObjectLAND_GetTexturePercent(uint8_t quadrant, uint16_t vertex, uint16_t layer) {
    float result = 0.0f;
    if (quadrant < 4 && vertex < 0x121 && layer < 12 && data) {
        result = static_cast<float>(data->alpha[quadrant][vertex][layer]) * (1.0f / 255.0f);
    }
    return result;
}
}   // namespace f4m_14039dcd0

// @f4 0x14039dd30
// TESObjectLAND::SetTexturePercent   tesland.cpp:3720
namespace f4m_14039dd40 {
// addr: 0x14039dd40
// src: reasoned

struct WeightTable_14039dd40 {
    uint8_t unk0000[0x1230];
    uint8_t weights[4][0x121][12];
};

struct WeightOwner_14039dd40 {
    void TESObjectLAND_SetTexturePercent(uint8_t group, uint16_t index, uint16_t slot, float weight);

    uint8_t unk00[0x40];
    WeightTable_14039dd40* table;
};

// Stores a scaled weight byte into the weight table when indices and pointer are valid.
void WeightOwner_14039dd40::TESObjectLAND_SetTexturePercent(uint8_t group, uint16_t index, uint16_t slot, float weight) {
    if (group < 4 && index < 0x121 && slot < 0xc && table) {
        if (weight > 0.0f) {
            table->weights[group][index][slot] = static_cast<uint8_t>(weight * 255.0f);
        } else {
            table->weights[group][index][slot] = 0;
        }
    }
}
}   // namespace f4m_14039dd40

// @f4 0x14039e3b0
// TESObjectLAND::AddTexturePercent   tesland.cpp:3898
namespace f4m_14039e3c0 {
class TESLandTexture;

class TESObjectLAND
{
public:
    struct LoadedLandData {
        uint8_t pad0[0x63c0];
        TESLandTexture *defQuadTextures[4];
        TESLandTexture *quadTextures[4][12];
    };

    int GetTextureIndex(uint8_t quad, TESLandTexture *texture);
    int GetFirstFreeIndex(uint8_t quad, const TESLandTexture &texture);
    float GetDefaultTexturePercent(int quad, int pos) const;
    float GetTexturePercent(uint8_t quad, uint16_t pos, uint16_t layer);
    void SetTexturePercent(uint8_t quad, uint16_t pos, uint16_t layer, float percent);
    bool FreeLowUseTextures(uint8_t quad, float threshold);
    bool LoadVertices(bool a, bool b);
    void AddTexturePercent(uint8_t quad, uint16_t pos, TESLandTexture *texture, float percent);

    uint8_t pad0[0x28];
    uint8_t formFlags;
    uint8_t pad29[0x40 - 0x29];
    LoadedLandData *loadedData;
};

inline float ClampPercent(float value)
{
    if (value > 1.0f) {
        return 1.0f;
    }
    if (!(0.001f <= value)) {
        return 0.0f;
    }
    return value;
}

void TESObjectLAND::AddTexturePercent(uint8_t quad, uint16_t pos, TESLandTexture *texture, float percent)
{
    if ((formFlags & 8) == 0) {
        LoadVertices(false, true);
    }
    if (0.0f < percent && quad < 4 && pos < 0x121 && texture != 0 && loadedData != 0) {
        if (1.0f < percent) {
            percent = 1.0f;
        }
        int layer = -1;
        float current;
        if (texture != loadedData->defQuadTextures[quad]) {
            layer = GetTextureIndex(quad, texture);
            if (layer == -1) {
                layer = GetFirstFreeIndex(quad, *texture);
                if (layer == -1) {
                    if (!FreeLowUseTextures(quad, 1.0f)) {
                        return;
                    }
                    layer = GetFirstFreeIndex(quad, *texture);
                    if (layer == -1) {
                        return;
                    }
                }
                loadedData->quadTextures[quad][layer] = texture;
            }
            current = GetTexturePercent(quad, pos, (uint16_t)layer);
        }
        else {
            current = GetDefaultTexturePercent(quad, pos);
        }
        float scale = ((1.0f - current) - percent) / (1.0f - current);
        if (!(0.0f <= scale)) {
            scale = 0.0f;
        }
        uint16_t i = 0;
        do {
            float value = GetTexturePercent(quad, pos, i);
            if (i == layer) {
                value = value + percent;
            }
            else {
                value = value * scale;
            }
            SetTexturePercent(quad, pos, i, ClampPercent(value));
            i = i + 1;
        } while (i < 0xc);
    }
}
}   // namespace f4m_14039e3c0

// @f4 0x14039e5f0
// TESObjectLAND::AddTexturePercentAll   tesland.cpp:3982
namespace f4m_14039e600 {
class TESLandTexture;
class TESObjectLAND;
class TESWorldSpace;

struct LandLoadedData {
    unsigned char pad[0x6560];
    int cellX;
    int cellY;
};

class TESObjectCELL {
public:
    unsigned char pad0[0x40];
    unsigned char cellFlags;
    unsigned char pad1[0x87];
    TESWorldSpace *pWorld;
    int GetDataX() const;
    int GetDataY() const;
    TESObjectLAND *GetLand();
};

class TESWorldSpace {
public:
    TESObjectCELL *GetCellFromKey(unsigned int auiKey) const;
};

class TESObjectLAND {
public:
    unsigned char pad0[0x30];
    TESObjectCELL *pParentCell;
    unsigned char pad1[0x8];
    LandLoadedData *pLoadedData;

    void AddTexturePercent(unsigned char acBlock, unsigned short asVertIndex, TESLandTexture *apTexture, float afPercent);
    void AddTexturePercentAll(unsigned char acBlock, unsigned short asVertIndex, TESLandTexture *apTexture, float afPercent);
};

// src: PC_PDB_2019 0x14039e600
void TESObjectLAND::AddTexturePercentAll(unsigned char acBlock, unsigned short asVertIndex, TESLandTexture *apTexture, float afPercent)
{
    AddTexturePercent(acBlock, asVertIndex, apTexture, afPercent);
    unsigned short vi = asVertIndex;

    bool bLeft = false;
    bool bRight = false, bTop = false, bBottom = false;
    bool bWest = false, bEast = false, bNorthBlock = false, bSouthBlock = false;
    TESObjectCELL *pN = 0, *pS = 0;
    TESObjectCELL *pW = 0, *pE = 0, *pNW = 0, *pNE = 0, *pSW = 0, *pSE = 0;

    int cellX, cellY;
    if (pLoadedData) {
        cellX = pLoadedData->cellX;
    } else if (pParentCell) {
        cellX = pParentCell->GetDataX();
    } else {
        cellX = 0;
    }
    if (pLoadedData) {
        cellY = pLoadedData->cellY;
    } else if (pParentCell) {
        cellY = pParentCell->GetDataY();
    } else {
        cellY = 0;
    }

    TESWorldSpace *pWorld = (pParentCell->cellFlags & 1) ? 0 : pParentCell->pWorld;

    int y = vi / 17;
    int x = vi % 17;

    if (x == 0) {
        bLeft = true;
        if (acBlock % 2 == 0) {
            bWest = true;
            pW = pWorld->GetCellFromKey(((short)(cellX - 1) << 16) | (unsigned short)cellY);
        }
    } else if ((vi + 1) % 17 == 0) {
        bRight = true;
        if ((acBlock + 1) % 2 == 0) {
            bEast = true;
            pE = pWorld->GetCellFromKey(((short)(cellX + 1) << 16) | (unsigned short)cellY);
        }
    }

    if (y == 0) {
        bBottom = true;
        if ((acBlock & 0xfe) == 0) {
            bSouthBlock = true;
            unsigned short sy = cellY - 1;
            pS = pWorld->GetCellFromKey(((short)cellX << 16) | sy);
            if (bWest) {
                pSW = pWorld->GetCellFromKey(((short)(cellX - 1) << 16) | sy);
            } else if (bEast) {
                pSE = pWorld->GetCellFromKey(((short)(cellX + 1) << 16) | sy);
            }
        }
    } else if (y == 16) {
        bTop = true;
        if ((acBlock & 0xfe) == 2) {
            bNorthBlock = true;
            unsigned short ny = cellY + 1;
            pN = pWorld->GetCellFromKey(((short)cellX << 16) | ny);
            if (bWest) {
                pNW = pWorld->GetCellFromKey(((short)(cellX - 1) << 16) | ny);
            } else if (bEast) {
                pNE = pWorld->GetCellFromKey(((short)(cellX + 1) << 16) | ny);
            }
        }
    }

    if (bLeft) {
        unsigned short i = vi + 16;
        if (bWest) {
            if (pW)
                pW->GetLand()->AddTexturePercent(acBlock + 1, i, apTexture, afPercent);
        } else {
            AddTexturePercent(acBlock - 1, i, apTexture, afPercent);
        }
    } else if (bRight) {
        unsigned short i = vi - 16;
        if (bEast) {
            if (pE)
                pE->GetLand()->AddTexturePercent(acBlock - 1, i, apTexture, afPercent);
        } else {
            AddTexturePercent(acBlock + 1, i, apTexture, afPercent);
        }
    }

    if (bTop) {
        if (bNorthBlock) {
            if (pN)
                pN->GetLand()->AddTexturePercent(acBlock % 2, x, apTexture, afPercent);
            if (bLeft) {
                if (bWest) {
                    if (pNW) pNW->GetLand()->AddTexturePercent(1, 16, apTexture, afPercent);
                } else {
                    if (pN) pN->GetLand()->AddTexturePercent(acBlock % 2 - 1, 16, apTexture, afPercent);
                }
            } else if (bRight) {
                if (bEast) {
                    if (pNE) pNE->GetLand()->AddTexturePercent(0, 0, apTexture, afPercent);
                } else {
                    if (pN) pN->GetLand()->AddTexturePercent(acBlock % 2 + 1, 0, apTexture, afPercent);
                }
            }
        } else {
            AddTexturePercent(acBlock + 2, x, apTexture, afPercent);
            if (bLeft) {
                if (bWest) {
                    if (pW) pW->GetLand()->AddTexturePercent(acBlock + 3, 16, apTexture, afPercent);
                } else {
                    AddTexturePercent(acBlock + 1, 16, apTexture, afPercent);
                }
            } else if (bRight) {
                if (bEast) {
                    if (pE) pE->GetLand()->AddTexturePercent(acBlock + 1, 0, apTexture, afPercent);
                } else {
                    AddTexturePercent(acBlock + 3, 0, apTexture, afPercent);
                }
            }
        }
    } else if (bBottom) {
        vi += 272;
        if (bSouthBlock) {
            if (pS)
                pS->GetLand()->AddTexturePercent(acBlock + 2, vi, apTexture, afPercent);
            if (bLeft) {
                if (bWest) {
                    if (pSW) pSW->GetLand()->AddTexturePercent(3, 288, apTexture, afPercent);
                } else {
                    if (pS) pS->GetLand()->AddTexturePercent(acBlock + 1, 288, apTexture, afPercent);
                }
            } else if (bRight) {
                if (bEast) {
                    if (pSE) pSE->GetLand()->AddTexturePercent(2, 272, apTexture, afPercent);
                } else {
                    if (pS) pS->GetLand()->AddTexturePercent(acBlock + 3, 272, apTexture, afPercent);
                }
            }
        } else {
            AddTexturePercent(acBlock - 2, vi, apTexture, afPercent);
            if (bLeft) {
                if (bWest) {
                    if (pW) pW->GetLand()->AddTexturePercent(acBlock - 1, 288, apTexture, afPercent);
                } else {
                    AddTexturePercent(acBlock - 3, 288, apTexture, afPercent);
                }
            } else if (bRight) {
                if (bEast) {
                    if (pE) pE->GetLand()->AddTexturePercent(acBlock - 3, 272, apTexture, afPercent);
                } else {
                    AddTexturePercent(acBlock - 1, 272, apTexture, afPercent);
                }
            }
        }
    }
}
}   // namespace f4m_14039e600

// @f4 0x14039ed70
// TESObjectLAND::FreeLowUseTextures   tesland.cpp:4261
namespace f4m_14039ed80 {
// src: PC_PDB_2019 0x14039ed80
// Reciprocal of 255, used to normalise an 8-bit usage sample.
extern float DAT_142c5b73c;

class TESObjectLAND {
public:
    struct LoadedLandData {
        uint8_t usage[0x63e0];
        void* textures[48];
    };

    static void RemoveTextureFromArrays(unsigned char, uint16_t, LoadedLandData*, bool);

    bool FreeLowUseTextures(unsigned char acBlock, float afMinUsage);

private:
    char reserved[64];
    LoadedLandData* pLoadedData;
};

bool TESObjectLAND::FreeLowUseTextures(unsigned char acBlock, float afMinUsage)
{
    bool removed = false;
    if (acBlock < 4) {
        const float inv255 = DAT_142c5b73c;
        uint16_t sampleCount = 289;
        for (uint16_t texture = 0; texture < 12; ++texture) {
            float totalUsage = 0.0f;
            if (texture < 12 && pLoadedData && pLoadedData->textures[acBlock * 12 + texture]) {
                for (uint16_t sample = 0; sample < sampleCount; ++sample) {
                    float sampleUsage = 0.0f;
                    if (sample < sampleCount)
                        sampleUsage = float(pLoadedData->usage[(acBlock * 289 + 388 + sample) * 12 + texture]) * inv255;
                    totalUsage += sampleUsage;
                }
            }
            if (!(totalUsage >= afMinUsage)) {
                RemoveTextureFromArrays(acBlock, texture, pLoadedData, true);
                removed = true;
            }
        }
    }
    return removed;
}
}   // namespace f4m_14039ed80

// @f4 0x1403a06a0
// TESObjectLAND::GetWorldCellXY   tesland.cpp:694
namespace f4m_1403a06b0 {
extern "C" void TESObjectCELL_GetDataXandY(void* a, void* b, void* c);

struct Cls_1403a06b0 {
    uint8_t unk00[0x30];
    void* unk30;
    uint8_t unk38[8];
    void* unk40;
};

extern "C" void TESObjectLAND_GetWorldCellXY(Cls_1403a06b0* self, float* outX, float* outY)
{
    void* r9 = self->unk40;
    int eax;
    int ecx;
    int local30;
    int local38;
    if (r9 != nullptr) {
        eax = *reinterpret_cast<int*>(static_cast<uint8_t*>(r9) + 0x6560);
        local30 = eax;
        ecx = *reinterpret_cast<int*>(static_cast<uint8_t*>(r9) + 0x6564);
    } else {
        void* rcx = self->unk30;
        if (rcx != nullptr) {
            TESObjectCELL_GetDataXandY(rcx, &local30, &local38);
            ecx = local38;
            eax = local30;
        } else {
            eax = 0;
            ecx = eax;
        }
    }
    *outX = static_cast<float>(eax << 12);
    *outY = static_cast<float>(ecx << 12);
}
}   // namespace f4m_1403a06b0

// @f4 0x1403a0720
// TESObjectLAND::GetWorldCellX   tesland.cpp:703
namespace f4m_1403a0730 {
extern "C" uint32_t TESObjectCELL_GetDataX(void* self);

struct Cls_1403a0730 {
    uint8_t unk00[0x30];
    void* ptr30;
    uint8_t unk38[0x8];
    void* ptr40;
};

extern "C" float TESObjectLAND_GetWorldCellX(Cls_1403a0730* self)
{
    uint32_t value;
    if (self->ptr40 != nullptr) {
        value = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self->ptr40) + 0x6560);
    } else if (self->ptr30 != nullptr) {
        value = TESObjectCELL_GetDataX(self->ptr30);
    } else {
        value = 0;
    }
    value <<= 12;
    __m128i iv = _mm_cvtsi32_si128(static_cast<int>(value));
    __m128 fv = _mm_cvtepi32_ps(iv);
    return _mm_cvtss_f32(fv);
}
}   // namespace f4m_1403a0730

// @f4 0x1403a0780
// TESObjectLAND::GetWorldCellY   tesland.cpp:712
namespace f4m_1403a0790 {
extern "C" int TESObjectCELL_GetDataY(void* self);

struct Cls_1403a0790 {
    uint8_t unk00[0x30];
    void* field30;
    uint8_t unk38[8];
    void* field40;
};

extern "C" float TESObjectLAND_GetWorldCellY(Cls_1403a0790* self)
{
    void* p = self->field40;
    if (p != nullptr) {
        int v = *reinterpret_cast<int*>(static_cast<uint8_t*>(p) + 0x6564);
        v <<= 12;
        __m128i iv = _mm_cvtsi32_si128(v);
        return _mm_cvtepi32_ps(iv).m128_f32[0];
    }
    void* q = self->field30;
    int v;
    if (q != nullptr) {
        v = TESObjectCELL_GetDataY(q);
    } else {
        v = 0;
    }
    v <<= 12;
    __m128i iv = _mm_cvtsi32_si128(v);
    return _mm_cvtepi32_ps(iv).m128_f32[0];
}
}   // namespace f4m_1403a0790

// @f4 0x1403a0800
// TESObjectLAND::SetCell   tesland.cpp:728
namespace f4m_1403a0810 {
extern void TESObjectCELL_GetDataXandY(uint64_t, uint64_t, uint64_t);
extern uint64_t TESWorldSpace_GetParentWorld(uint64_t, uint64_t);

void TESObjectLAND_SetCell(int64_t argument1,int64_t argument2)
{
  int64_t value1;

  *(int64_t *)(argument1 + 0x30) = argument2;
  if (argument2 == 0) {
    return;
  }
  if ((((*(uint8_t *)(argument2 + 0x40) & 1) == 0) && (*(int64_t *)(argument2 + 200) != 0)) &&
     (value1 = TESWorldSpace_GetParentWorld((uint64_t)(*(int64_t *)(argument2 + 200)), (uint64_t)(0)), value1 != 0)) {
    *(uint32_t *)(argument1 + 0x28) = *(uint32_t *)(argument1 + 0x28) | 0x400;
  }
  else {
    *(uint32_t *)(argument1 + 0x28) = *(uint32_t *)(argument1 + 0x28) & 0xfffffbff;
  }
  value1 = *(int64_t *)(argument1 + 0x40);
  if (value1 == 0) {
    return;
  }
  TESObjectCELL_GetDataXandY((uint64_t)(*(uint64_t *)(argument1 + 0x30)), (uint64_t)(value1 + 0x6560), (uint64_t)(value1 + 0x6564));
  return;
}
}   // namespace f4m_1403a0810

// @f4 0x1403a1870
// TESObjectLAND::UnLoadVertices   tesland.cpp:1790
namespace f4m_1403a1880 {
struct Object;

struct Object
{
	char pad00[0x28];
	unsigned int u28;
	char pad2c[0x14];
	unsigned __int64 u40;
};

extern __declspec(thread) unsigned int etMemContextS;
void TESObjectLAND_Detach3D(Object*);
void TESObjectLAND_LoadedLandData_Release(unsigned __int64);

unsigned char TESObjectLAND_UnLoadVertices(Object* apThis)
{
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x69;
	apThis->u28 = apThis->u28 & 0xfffffff7;
	TESObjectLAND_Detach3D(apThis);
	TESObjectLAND_LoadedLandData_Release(apThis->u40);
	apThis->u40 = 0;
	etMemContextS = v0;
	return 1;
}
}   // namespace f4m_1403a1880

// @f4 0x1403a2220
// TESObjectLAND::ShouldQuadBeCulled   tesland.cpp:3108
namespace f4m_1403a2230 {
// Bit 2 of this global setting asks for land quads to be culled.
extern const uint32_t TESObjectCELL_iNodeCullFlags;

class TESObjectCELL
{
public:
    enum QUAD_HIDE_STATE
    {
        QUAD_HIDE_NONE = 0,
        QUAD_HIDE_HIDDEN = 1,
        QUAD_HIDE_ALL_POSITIONS = 2
    };

    QUAD_HIDE_STATE GetHideLand(uint32_t auiQuad) const;

    char Reserved00[0x44];
    uint8_t ucCellState;     // 0x44
    char Reserved45[0x3b];
    uint32_t uiCellFlags;    // 0x80
};

// The land object's own data, OBJ_LAND.
struct OBJ_LAND
{
    uint32_t uiLowFlags : 10;   // bits 0 to 9
    uint32_t bBlocked : 1;      // bit 10
    uint32_t uiRest : 21;
    uint32_t uiFormType;        // 0x04
};

class TESObjectLAND
{
public:
    char Reserved00[0x28];        // TESForm and TESChildCell
    OBJ_LAND Data;                // 0x28
    TESObjectCELL* pParentCell;   // 0x30

    bool ShouldQuadBeCulled(uint32_t auiQuad, bool abAllowAttaching) const;
};

bool TESObjectLAND::ShouldQuadBeCulled(uint32_t auiQuad, bool abAllowAttaching) const   // src: PC_PDB_2019 0x1403a2230
{
    bool bCulled = (TESObjectCELL_iNodeCullFlags >> 2) & 1;

    if (pParentCell)
    {
        uint8_t ucState = pParentCell->ucCellState;

        bCulled |= !(ucState == 8 || (abAllowAttaching && ucState == 7)) ||
                   pParentCell->GetHideLand(auiQuad) >= TESObjectCELL::QUAD_HIDE_HIDDEN;

        bool bBlocked = Data.bBlocked;
        bCulled |= bBlocked && pParentCell->uiCellFlags == 0;
    }

    return bCulled;
}
}   // namespace f4m_1403a2230

// @f4 0x1403a22b0
// TESObjectLAND::UpdateCullState   tesland.cpp:3126
namespace f4m_1403a22c0 {
extern uint32_t TESObjectCELL_iNodeCullFlags;      // land/terrain settings flags

class TESObjectCELL {
public:
    enum QUAD_HIDE_STATE { kNone = 0 };
    QUAD_HIDE_STATE GetHideLand(unsigned int auiQuad) const;

    char pad00[0x44];
    unsigned char cCellState;           // 0x44
    char pad45[0x80 - 0x45];
    int iHideLandCount;                 // 0x80
};

class LandNode_1403a22c0 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void SetCulled(bool abCull);
};

class TESObjectLAND {
public:
    struct LoadedLandData {
        LandNode_1403a22c0* pNodes[4];
    };

    void UpdateCullState();
    bool IsNoHide() const { return (Data >> 10) & 1; }

    char pad00[0x28];
    uint32_t Data;                      // 0x28
    char pad2c[0x30 - 0x2c];
    TESObjectCELL* pParentCell;         // 0x30
    char pad38[0x40 - 0x38];
    LoadedLandData* pLoadedData;        // 0x40
};

// src: PC_PDB_2019 0x1403a22c0
void TESObjectLAND::UpdateCullState()
{
    if (pLoadedData) {
        for (unsigned int i = 0; i < 4; ++i) {
            LandNode_1403a22c0* node = pLoadedData->pNodes[i];
            if (node) {
                bool bCull = (TESObjectCELL_iNodeCullFlags >> 2) & 1;
                TESObjectCELL* cell = pParentCell;
                if (cell) {
                    bCull |= (cell->cCellState != 8 || cell->GetHideLand(i) >= 1);
                    bCull |= (IsNoHide() && pParentCell->iHideLandCount == 0);
                }
                node->SetCulled(bCull);
            }
        }
    }
}
}   // namespace f4m_1403a22c0

// @f4 0x1403a28d0
// TESObjectLAND::GetCoordData   tesland.cpp:4480
namespace f4m_1403a28e0 {
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float x, y, z;
};

struct COORD_DATA {
    float cellX, cellY;
    float quadrantX, quadrantY;
    int quadrantColumn, quadrantRow;
    int quadrant;
    float squareX, squareY;
    int squareColumn, squareRow;
    int vertexQuadrant;
    NiPoint3 vertexLocation;
    int vertexIndex;
};

class TESObjectCELL {
public:
    void GetDataXandY(int& x, int& y) const;
};

struct LAND_LOADED_DATA {
    char geometryData[0x6560];
    int cellX, cellY;
};

class TESObjectLAND {
    char formData[0x30];
    TESObjectCELL* parentCell;
    void* landData;
    LAND_LOADED_DATA* loadedData;

    void GetCellCoordinates(int& x, int& y) const {
        if (loadedData) {
            x = loadedData->cellX;
            y = loadedData->cellY;
        } else if (parentCell) {
            parentCell->GetDataXandY(x, y);
        } else {
            y = 0;
            x = 0;
        }
    }

public:
    void GetVertexLocation(unsigned int quadrant, unsigned int vertex, int* cellX, int* cellY,
                           NiPoint3& location) const;
    bool GetCoordData(COORD_DATA* coords, int quadrant, int vertex, int* cellX, int* cellY) const;
};

// src: PC_PDB_2019 0x1403a28e0
bool TESObjectLAND::GetCoordData(COORD_DATA* coords, int quadrant, int vertex, int* cellX, int* cellY) const {
    const float cellSize = 4096.0f;
    const int quadrantSize = 2048;

    NiPoint3 location;
    GetVertexLocation(quadrant, vertex, cellX, cellY, location);

    int x, y;
    GetCellCoordinates(x, y);

    const float originX = static_cast<float>(cellX ? *cellX : x) * cellSize;
    const float originY = static_cast<float>(cellY ? *cellY : y) * cellSize;

    coords->quadrant = quadrant;
    coords->vertexIndex = vertex;
    coords->vertexQuadrant = quadrant;
    coords->vertexLocation = location;

    const float landX = location.x - originX;
    const float landY = location.y - originY;
    coords->cellX = landX;
    coords->cellY = landY;

    coords->quadrantColumn = static_cast<int>(landX / static_cast<float>(quadrantSize));
    const int localX = static_cast<int>(landX);
    if (localX % quadrantSize == 0 && localX != 0) {
        --coords->quadrantColumn;
    }

    coords->quadrantRow = static_cast<int>(landY / static_cast<float>(quadrantSize));
    const int localY = static_cast<int>(landY);
    if (localY % quadrantSize == 0 && localY != 0) {
        --coords->quadrantRow;
    }

    const int row = coords->quadrantRow;
    const int column = coords->quadrantColumn;
    const float quadrantOriginX = static_cast<float>(column * quadrantSize) + originX;
    const float quadrantOriginY = static_cast<float>(row * quadrantSize) + originY;
    coords->quadrant = column + 2 * row;
    coords->quadrantX = location.x - quadrantOriginX;
    coords->quadrantY = location.y - quadrantOriginY;
    return true;
}
}   // namespace f4m_1403a28e0

// @f4 0x1403a2ab0
// TESObjectLAND::GetVertexLocation   tesland.cpp:4304
namespace f4m_1403a2ac0 {
// src: PC_PDB_2019 0x1403a2ac0

class TESObjectCELL {
public:
    int GetDataX() const;
    int GetDataY() const;
};

struct LoadedLandData {
    uint64_t f00[0x6560 / 8];
    int iX; // +0x6560
    int iY; // +0x6564
};

class TESObjectLAND {
public:
    uint64_t f00[0x30 / 8];
    TESObjectCELL* pParentCell; // +0x30
    uint64_t f38;
    LoadedLandData* pLoadedData; // +0x40

    void GetVertexLocation(
        int iQuadrant,
        unsigned int uiVertex,
        const int* apiX,
        const int* apiY,
        NiPoint3* apOut) const;
};

// src: PC_PDB_2019 0x1403a2ac0
void TESObjectLAND::GetVertexLocation(
    int iQuadrant,
    unsigned int uiVertex,
    const int* apiX,
    const int* apiY,
    NiPoint3* apOut) const
{
    int iX = apiX ? *apiX : (pLoadedData ? pLoadedData->iX : (pParentCell ? pParentCell->GetDataX() : 0));
    apOut->x = static_cast<float>(iX << 12);

    int iY = apiY ? *apiY : (pLoadedData ? pLoadedData->iY : (pParentCell ? pParentCell->GetDataY() : 0));

    apOut->z = 0.0f;
    unsigned int uiRow = uiVertex / 17;
    unsigned int uiCol = uiVertex % 17;
    apOut->x = static_cast<float>(uiCol << 7) +
        (static_cast<float>((iQuadrant & 1) << 11) + apOut->x);
    apOut->y = static_cast<float>((iQuadrant & 2) << 10) +
        static_cast<float>(iY << 12) +
        static_cast<float>(uiRow << 7);
}
}   // namespace f4m_1403a2ac0

// @f4 0x1403a2f60
// TESObjectLAND::GetGrassParameters   tesland.cpp:4589
#pragma push_macro("FORM_SLOTS")
namespace f4m_1403a2f70 {
extern SettingT<INISettingCollection> fTexturePctThreshold;
extern SettingT<INISettingCollection> iMaxGrassTypesPerTexture;
extern float DAT_1436e35e8;  // TESGrass::fWaveOffsetRange.uValue.f

class TESModel {
public:
    virtual void Initialize();
    virtual void Clear();
    virtual void Copy();
    virtual void InitializeComponent();
    virtual void Reserved04();
    virtual void Reserved05();
    virtual void Reserved06();
    virtual const char* GetModel() const;
};

class TESGrass {
public:
#define FORM_SLOTS(prefix) virtual void FormSlot##prefix##0(); virtual void FormSlot##prefix##1(); virtual void FormSlot##prefix##2(); virtual void FormSlot##prefix##3(); virtual void FormSlot##prefix##4(); virtual void FormSlot##prefix##5(); virtual void FormSlot##prefix##6(); virtual void FormSlot##prefix##7();
    FORM_SLOTS(0) FORM_SLOTS(1) FORM_SLOTS(2) FORM_SLOTS(3)
    FORM_SLOTS(4) FORM_SLOTS(5) FORM_SLOTS(6) FORM_SLOTS(7)
    FORM_SLOTS(8) FORM_SLOTS(9) FORM_SLOTS(A) FORM_SLOTS(B)
#undef FORM_SLOTS
    virtual void FormSlotC0();
    virtual void FormSlotC1();
    virtual void FormSlotC2();
    virtual void FormSlotC3();
    virtual void FormSlotC4();
    virtual void FormSlotC5();
    virtual void FormSlotC6();
    virtual unsigned char GetDensity() const;
    virtual void SetDensity(unsigned char);
    virtual void GrassSlot105();
    virtual void GrassSlot106();
    virtual void GrassSlot107();
    virtual void GrassSlot108();
    virtual void GrassSlot109();
    virtual void GrassSlot110();
    virtual void GrassSlot111();
    virtual void GrassSlot112();
    virtual void GrassSlot113();
    virtual void GrassSlot114();
    virtual float GetPositionRange() const;
    virtual void SetPositionRange(float);
    virtual float GetHeightRange() const;
    virtual void SetHeightRange(float);
    virtual float GetColorRange() const;
    virtual void SetColorRange(float);
    virtual float GetWavePeriod() const;
    virtual void SetWavePeriod(float);
    virtual bool UsesVertexLighting() const;
    virtual void SetVertexLighting(bool);
    virtual bool UsesUniformScaling() const;
    virtual void SetUniformScaling(bool);
    virtual bool FitsToSlope() const;

    unsigned char formState[0xc];
    unsigned int formID;
    unsigned char boundObjectState[0x50];
    TESModel model;
};

class TESGrassAreaParam {
public:
    const char* modelPath;
    unsigned int formID;
    float positionRange;
    float heightRange;
    float colorRange;
    float waveOffsetRange;
    float wavePeriod;
    bool vertexLighting;
    bool uniformScaling;
    bool fitToSlope;
    unsigned int reserved;
    float density[9];

    static float AverageDensity(const TESGrassAreaParam* parameters, unsigned int index)
    {
        float total = 0.0f;
        for (unsigned int sample = 0; sample < SampleCount; ++sample) {
            const float sampleDensity = parameters[index].density[sample];
            total = sample == 0 ? sampleDensity : total + sampleDensity;
        }
        return total * (1.0f / 9.0f);
    }

    void ClearDensity()
    {
        for (int sample = 0; sample < SampleCount; ++sample) {
            density[sample] = 0.0f;
        }
    }

    enum { SampleCount = 9 };
};
static_assert(sizeof(TESGrassAreaParam) == 0x50, "Grass parameter stride");

class TESLandTexture {
public:
    BSSimpleList<TESGrass*>* GetGrassList();
};

class TESObjectLAND {
public:
    int GetGrassParameters(int quadrant, int vertex, TESGrassAreaParam* parameters, unsigned int capacity) const;
    float GetDefaultTexturePercent(int quadrant, int vertex) const;

private:
    enum { VerticesPerSide = 17, VerticesPerQuadrant = 289, TextureLayerCount = 12 };
    struct LoadedLand {
        unsigned char vertexData[0x1230];
        unsigned char textureAlpha[4][VerticesPerQuadrant][TextureLayerCount];
        unsigned char geometryData[0x1b60];
        TESLandTexture* defaultTexture[4];
        TESLandTexture* textures[4][TextureLayerCount];
    };
    static_assert(offsetof(LoadedLand, defaultTexture) == 0x63c0, "Land texture offset");

    static unsigned char BlendAlpha(const LoadedLand* land, int64_t quadrant, int64_t vertex,
                                    unsigned int layer)
    {
        // One byte per layer, with one row for each vertex.
        static_assert(offsetof(LoadedLand, textureAlpha) % TextureLayerCount == 0,
                      "Land alpha rows start on a row boundary");
        const int64_t row = vertex + offsetof(LoadedLand, textureAlpha) / TextureLayerCount
            + quadrant * VerticesPerQuadrant;
        return (reinterpret_cast<const unsigned char*>(land) + row * TextureLayerCount)[layer];
    }

    unsigned char formState[0x40];
    LoadedLand* loadedLand;
};

// src: PC_PDB_2019 0x1403a2f70
int TESObjectLAND::GetGrassParameters(int quadrant, int vertex, TESGrassAreaParam* parameters,
                                     unsigned int capacity) const
{
    float threshold = fTexturePctThreshold.uValue.f;
    if (!(threshold >= 0.0f)) {
        threshold = 0.0f;
    } else if (threshold > 1.0f) {
        threshold = 0.9f;
    }
    const int maxGrassTypes = iMaxGrassTypesPerTexture.uValue.i;
    unsigned int count = 0;

    // A quadrant's base texture gets the coverage left over by the blend textures.
    if (loadedLand->defaultTexture[quadrant]) {
        BSSimpleList<TESGrass*>* node = loadedLand->defaultTexture[quadrant]->GetGrassList();
        int grassTypes = 0;
        for (; node; node = node->m_pkNext) {
            if (count >= capacity || grassTypes > maxGrassTypes) {
                break;
            }
            TESGrass* grass = node->m_item;
            if (grass) {
                ++grassTypes;
                TESGrassAreaParam& area = parameters[count];
                memset(&area, 0, sizeof(area));
                area.modelPath = grass->model.GetModel();
                area.formID = grass->formID;
                area.waveOffsetRange = DAT_1436e35e8;
                area.wavePeriod = grass->GetWavePeriod();
                area.colorRange = grass->GetColorRange();
                area.positionRange = grass->GetPositionRange();
                area.heightRange = grass->GetHeightRange();
                area.vertexLighting = grass->UsesVertexLighting();
                area.fitToSlope = grass->FitsToSlope();
                area.uniformScaling = grass->UsesUniformScaling();
                const float density = grass->GetDensity() * 0.01f;
                area.density[0] = GetDefaultTexturePercent(quadrant, vertex - VerticesPerSide - 1) > threshold ? density : 0.0f;
                area.density[1] = GetDefaultTexturePercent(quadrant, vertex - VerticesPerSide) > threshold ? density : 0.0f;
                area.density[2] = GetDefaultTexturePercent(quadrant, vertex - VerticesPerSide + 1) > threshold ? density : 0.0f;
                area.density[3] = GetDefaultTexturePercent(quadrant, vertex - 1) > threshold ? density : 0.0f;
                area.density[4] = GetDefaultTexturePercent(quadrant, vertex) > threshold ? density : 0.0f;
                area.density[5] = GetDefaultTexturePercent(quadrant, vertex + 1) > threshold ? density : 0.0f;
                area.density[6] = GetDefaultTexturePercent(quadrant, vertex + VerticesPerSide - 1) > threshold ? density : 0.0f;
                area.density[7] = GetDefaultTexturePercent(quadrant, vertex + VerticesPerSide) > threshold ? density : 0.0f;
                area.density[8] = GetDefaultTexturePercent(quadrant, vertex + VerticesPerSide + 1) > threshold ? density : 0.0f;
                if (!(TESGrassAreaParam::AverageDensity(parameters, count) >= threshold)) {
                    area.ClearDensity();
                }
                ++count;
            }
        }
    }

    // A blend texture must cover at least one vertex of the 3-by-3 neighborhood.
    ptrdiff_t textureSlot = 0;
    for (unsigned short layer = 0; layer < TextureLayerCount; ++layer, ++textureSlot) {
        const unsigned int layerIndex = layer;
        if (loadedLand->textures[quadrant][textureSlot] &&
            (BlendAlpha(loadedLand, quadrant, static_cast<int64_t>(vertex) - VerticesPerSide - 1, layerIndex) > 25 ||
             BlendAlpha(loadedLand, quadrant, static_cast<int64_t>(vertex) - VerticesPerSide, layerIndex) > 25 ||
             BlendAlpha(loadedLand, quadrant, static_cast<int64_t>(vertex) - VerticesPerSide + 1, layerIndex) > 25 ||
             BlendAlpha(loadedLand, quadrant, static_cast<int64_t>(vertex) - 1, layerIndex) > 25 ||
             BlendAlpha(loadedLand, quadrant, vertex, layerIndex) > 25 ||
             BlendAlpha(loadedLand, quadrant, static_cast<int64_t>(vertex) + 1, layerIndex) > 25 ||
             BlendAlpha(loadedLand, quadrant, static_cast<int64_t>(vertex) + VerticesPerSide - 1, layerIndex) > 25 ||
             BlendAlpha(loadedLand, quadrant, static_cast<int64_t>(vertex) + VerticesPerSide, layerIndex) > 25 ||
             BlendAlpha(loadedLand, quadrant, static_cast<int64_t>(vertex) + VerticesPerSide + 1, layerIndex) > 25)) {
            int grassTypes = 0;
            BSSimpleList<TESGrass*>* node = loadedLand->textures[quadrant][textureSlot]->GetGrassList();
            for (; node; node = node->m_pkNext) {
                if (count >= capacity || grassTypes > maxGrassTypes) {
                    break;
                }
                TESGrass* grass = node->m_item;
                if (grass) {
                    ++grassTypes;
                    TESGrassAreaParam& area = parameters[count];
                    memset(&area, 0, sizeof(area));
                    area.modelPath = grass->model.GetModel();
                    area.formID = grass->formID;
                    area.waveOffsetRange = DAT_1436e35e8;
                    area.wavePeriod = grass->GetWavePeriod();
                    area.colorRange = grass->GetColorRange();
                    area.positionRange = grass->GetPositionRange();
                    area.heightRange = grass->GetHeightRange();
                    area.vertexLighting = grass->UsesVertexLighting();
                    area.fitToSlope = grass->FitsToSlope();
                    area.uniformScaling = grass->UsesUniformScaling();
                    const float density = grass->GetDensity() * 0.01f;
                    const unsigned int alphaThreshold = static_cast<unsigned int>(threshold * 255.0f);
                    area.density[2] =
                        BlendAlpha(loadedLand, quadrant, static_cast<int64_t>(vertex) - VerticesPerSide + 1, layerIndex)
                            > alphaThreshold ? density : 0.0f;
                    area.density[1] =
                        BlendAlpha(loadedLand, quadrant, static_cast<int64_t>(vertex) - VerticesPerSide, layerIndex)
                            > alphaThreshold ? density : 0.0f;
                    area.density[0] =
                        BlendAlpha(loadedLand, quadrant, static_cast<int64_t>(vertex) - VerticesPerSide - 1, layerIndex)
                            > alphaThreshold ? density : 0.0f;
                    area.density[5] =
                        BlendAlpha(loadedLand, quadrant, static_cast<int64_t>(vertex) + 1, layerIndex)
                            > alphaThreshold ? density : 0.0f;
                    area.density[4] =
                        BlendAlpha(loadedLand, quadrant, vertex, layerIndex) > alphaThreshold ? density : 0.0f;
                    area.density[3] =
                        BlendAlpha(loadedLand, quadrant, static_cast<int64_t>(vertex) - 1, layerIndex)
                            > alphaThreshold ? density : 0.0f;
                    area.density[8] =
                        BlendAlpha(loadedLand, quadrant, static_cast<int64_t>(vertex) + VerticesPerSide + 1, layerIndex)
                            > alphaThreshold ? density : 0.0f;
                    area.density[7] =
                        BlendAlpha(loadedLand, quadrant, static_cast<int64_t>(vertex) + VerticesPerSide, layerIndex)
                            > alphaThreshold ? density : 0.0f;
                    area.density[6] =
                        BlendAlpha(loadedLand, quadrant, static_cast<int64_t>(vertex) + VerticesPerSide - 1, layerIndex)
                            > alphaThreshold ? density : 0.0f;
                    if (!(TESGrassAreaParam::AverageDensity(parameters, count) >= threshold)) {
                        area.ClearDensity();
                    }
                    ++count;
                }
            }
        }
    }
    return count;
}
}   // namespace f4m_1403a2f70
#pragma pop_macro("FORM_SLOTS")

// @f4 0x1403a37d0
// TESObjectLAND::GetLandHeight   tesland.cpp:5159
namespace f4m_1403a37e0 {
class NiNode;
class QueuedFile;
class TESObjectCELL;

struct COORD_DATA
{
    float cellX, cellY;
    unsigned char cellCoordinates[0x8];
    int quadrantX, quadrantY, quadrant;
    float x, y;
    unsigned char gridCoordinates[0x1c];
    int corner, edgeStart, edgeEnd;
    bool oppositeDiagonal, secondTriangle;
};

class TESObjectLAND
{
public:
    bool GetLandHeight(const COORD_DATA& coords, float& height);

private:
    struct LoadedLandData
    {
        NiNode* blocks[4];
        float heights[4 * 17 * 17];
        unsigned char surfaceData[0x5330];
        int cellX, cellY;
        float baseHeight;
    };

    unsigned char formState[0x28];
    unsigned int flags;
    TESObjectCELL* pParentCell;
    QueuedFile* pQueuedTextures;
    LoadedLandData* pLoadedData;
};

extern "C" const float fTILESIZEREC;
extern "C" const float DAT_142c4cfe4;

// src: PC_PDB_2019 0x1403a37e0
bool TESObjectLAND::GetLandHeight(const COORD_DATA& coords, float& height)
{
    const ptrdiff_t tile = static_cast<ptrdiff_t>(coords.quadrant) * (17 * 17);
    const float base = pLoadedData->baseHeight;
    const float corner = base + pLoadedData->heights[tile + coords.corner];
    const float edgeStart = base + pLoadedData->heights[tile + coords.edgeStart];
    const float edgeEnd = base + pLoadedData->heights[tile + coords.edgeEnd];

    if (!coords.oppositeDiagonal) {
        const float adjacentSlope = (corner - edgeStart) * fTILESIZEREC;
        const float oppositeSlope = (edgeEnd - corner) * fTILESIZEREC;
        if (!coords.secondTriangle)
            height = adjacentSlope * coords.x + edgeStart + oppositeSlope * coords.y;
        else
            height = adjacentSlope * coords.y + edgeStart + oppositeSlope * coords.x;
    } else if (coords.secondTriangle) {
        const float x = DAT_142c4cfe4 - coords.x;
        const float y = DAT_142c4cfe4 - coords.y;
        const float xSlope = (corner - edgeEnd) * fTILESIZEREC;
        const float ySlope = (corner - edgeStart) * fTILESIZEREC;
        height = corner - (x * xSlope + y * ySlope);
    } else {
        const float xSlope = (edgeStart - corner) * fTILESIZEREC;
        const float ySlope = (edgeEnd - corner) * fTILESIZEREC;
        height = xSlope * coords.x + corner + ySlope * coords.y;
    }
    return true;
}
}   // namespace f4m_1403a37e0

// @f4 0x1403a3920
// TESObjectLAND::GetLandHeight   tesland.cpp:5142
namespace f4m_1403a3930 {
extern float DAT_142c56184;

struct PathState {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
};

struct TargetDetail {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    uint32_t flags;
    uint32_t field44;
    void* field48;
    void* field50;
    void* field58;
    void* field60;
    void* field68;
    void* field70;
    void* field78;
    void* field80;
    void* field88;
    void* field90;
    void* field98;
    void* fieldA0;
    void* fieldA8;
    void* fieldB0;
    void* fieldB8;
    void* fieldC0;
    void* detail;
};

struct PathQuery {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    TargetDetail* target;
};

bool TESObjectLAND_GetCoordData(PathQuery* self, PathState* state, void* arg, int32_t mode);
bool TESObjectLAND_GetLandHeight(PathQuery* self, PathState* state, float* out);
float TESWorldSpace_GetDefaultLandHeight(void* detail);

// TESObjectLAND_GetLandHeight_2: evaluates the query and, when it fails, writes the default value for the target.
bool TESObjectLAND_GetLandHeight_2(PathQuery* self, void* arg, float* out)
{
    PathState state;
    if (!TESObjectLAND_GetCoordData(self, &state, arg, 0)) {
        float value = DAT_142c56184;
        TargetDetail* target = self->target;
        if (target && !(target->flags & 1)) {
            void* detail = target->detail;
            if (detail)
                value = TESWorldSpace_GetDefaultLandHeight(detail);
        }
        *out = value;
        return false;
    }
    return TESObjectLAND_GetLandHeight(self, &state, out);
}
}   // namespace f4m_1403a3930

// @f4 0x1403a39b0
// TESObjectLAND::GetLandHeight   tesland.cpp:5200
namespace f4m_1403a39c0 {
struct FUN_1403a39c0_Result
{
    uint64_t unk00;
    float    value; // 0x08
    uint32_t unk0c;
};

void TESObjectLAND_GetVertex(void* a, void* b, void* c, FUN_1403a39c0_Result* result);

// Reasoned: condition-style getter: the value of the computed result.
bool TESObjectLAND_GetLandHeight_3(void* a, void* b, void* c, float* value)
{
    FUN_1403a39c0_Result result;
    TESObjectLAND_GetVertex(a, b, c, &result);
    *value = result.value;
    return true;
}
}   // namespace f4m_1403a39c0

// @f4 0x1403a39e0
// TESObjectLAND::GetMinBlockHeight   tesland.cpp:5215
namespace f4m_1403a39f0 {
extern "C" float DAT_142c48d68;
extern "C" float DAT_142c56184;
extern "C" float TESWorldSpace_GetDefaultLandHeight(void* worldSpace);

struct Cell
{
    char gap[0x40];
    unsigned char flags;
    char gap2[0x87];
    void* worldSpace;
};

struct LoadedLandData
{
    char gap[0x20];
    float heights[1];
    char gap2[0x6544];
    float offset;
};

struct TESObjectLAND
{
    char gap[0x30];
    Cell* parentCell;
    char gap2[8];
    LoadedLandData* loadedData;
    float GetMinBlockHeight(int iblock);
};

// src: PC_PDB_2019 0x1403a39f0
float TESObjectLAND::GetMinBlockHeight(int iblock)
{
    __int64 block = iblock;
    if ((int)block > 15)
        return DAT_142c48d68;
    float minimum = DAT_142c48d68;
    for (int i = 0; i < 0x121; ++i)
    {
        float height;
        LoadedLandData* data = loadedData;
        if (!data)
        {
            height = DAT_142c56184;
            Cell* cell = parentCell;
            if (cell && !(cell->flags & 1) && cell->worldSpace)
                height = TESWorldSpace_GetDefaultLandHeight(cell->worldSpace);
        }
        else
        {
            height = data->heights[block * 0x121 + i] + data->offset;
        }
        if (!(height >= minimum))
            minimum = height;
    }
    return minimum;
}
}   // namespace f4m_1403a39f0

// @f4 0x1403a3cd0
// TESObjectLAND::GetLandColor   tesland.cpp:5351
namespace f4m_1403a3ce0 {
struct Target;
struct Arg;

// src: reasoned name
struct Source {
    char unknown000[0x18];
    uint32_t first;
    char unknown01c[0x20];
    uint32_t second;
};

void TESObjectLAND_GetColorA(Target* target, uint32_t first, uint32_t second, Arg* arg);

// Passes the source's two values on; always succeeds.
bool TESObjectLAND_GetLandColor(Target* target, const Source* source, Arg* arg)
{
    TESObjectLAND_GetColorA(target, source->first, source->second, arg);
    return true;
}
}   // namespace f4m_1403a3ce0

// @f4 0x1403a3cf0
// TESObjectLAND::GetLandColor   tesland.cpp:5297
namespace f4m_1403a3d00 {
extern "C" float fmodf(float dividend, float divisor);

class NiColorA {
public:
    NiColorA() : r(0.0f), g(0.0f), b(0.0f), a(0.0f) {}

    NiColorA& operator*=(float scale)
    {
        r *= scale;
        g *= scale;
        b *= scale;
        a *= scale;
        return *this;
    }

    NiColorA& operator+=(const NiColorA& color)
    {
        r += color.r;
        g += color.g;
        b += color.b;
        a += color.a;
        return *this;
    }

    NiColorA operator*(float scale) const
    {
        return NiColorA(*this) *= scale;
    }

    NiColorA operator+(const NiColorA& color) const
    {
        return NiColorA(*this) += color;
    }

    float r, g, b, a;
};

struct COORD_DATA {
    float cellX, cellY;
    float quadrantOffsetX, quadrantOffsetY;
    int quadrantX, quadrantY, quadrant;
    float x, y;
    int quadX, quadY, vertexQuadrant;
    NiPoint3 nearestVertexPosition;
    int nearestVertex;
    int corner, edgeStart, edgeEnd;
    bool oppositeDiagonal, secondTriangle;
};

class TESObjectLAND {
public:
    bool GetLandColor(const NiPoint3& point, NiColorA& color);
    bool GetCoordData(COORD_DATA* coords, const NiPoint3& point, unsigned int flags) const;
    void GetColorA(int quadrant, int vertex, NiColorA& color) const;
};

// src: PC_PDB_2019 0x1403a3d00
bool TESObjectLAND::GetLandColor(const NiPoint3& point, NiColorA& color)
{
    COORD_DATA coords;
    if (!GetCoordData(&coords, point, 5))
        return false;

    NiColorA corner, edgeStart, edgeEnd;
    const float x = fmodf(point.x, 128.0f) * (1.0f / 128.0f);
    const float y = fmodf(point.y, 128.0f) * (1.0f / 128.0f);
    const int quadrant = coords.quadrant;
    GetColorA(quadrant, coords.corner, corner);
    GetColorA(quadrant, coords.edgeStart, edgeStart);
    GetColorA(quadrant, coords.edgeEnd, edgeEnd);

    if (!coords.oppositeDiagonal && !coords.secondTriangle)
        color = (edgeStart * (1.0f - x) + corner * x) * (1.0f - y) + edgeEnd * y;
    if (!coords.oppositeDiagonal && coords.secondTriangle)
        color = (corner * (1.0f - x) + edgeEnd * x) * y + edgeStart * (1.0f - y);
    if (coords.oppositeDiagonal && !coords.secondTriangle)
        color = (corner * (1.0f - x) + edgeStart * x) * (1.0f - y) + edgeEnd * y;
    if (coords.oppositeDiagonal && coords.secondTriangle)
        color = (edgeEnd * (1.0f - x) + corner * x) * y + edgeStart * (1.0f - y);
    return true;
}
}   // namespace f4m_1403a3d00

// @f4 0x1403a4550
// TESObjectLAND::GetColorA   tesland.cpp:855
namespace f4m_1403a4560 {
struct Color4 {
    float r, g, b, a;
};

extern Color4 NiColorA_WHITE;

struct RGB {
    uint8_t r, g, b;
};

struct GridData {
    uint8_t pad00[0x4860];
    RGB colors[289][289];
};

struct TerrainObj {
    uint8_t pad00[0x40];
    GridData* grid;
};

void TESObjectLAND_GetColorA(TerrainObj* self, int32_t y, int32_t x, Color4* out) {
    if (!self->grid) {
        *out = NiColorA_WHITE;
        return;
    }
    const float inv255 = 1.0f / 255.0f;
    out->r = static_cast<float>(self->grid->colors[y][x].r) * inv255;
    out->g = static_cast<float>(self->grid->colors[y][x].g) * inv255;
    out->b = static_cast<float>(self->grid->colors[y][x].b) * inv255;
    out->a = 1.0f;
}
}   // namespace f4m_1403a4560

// @f4 0x1403a4610
// TESObjectLAND::SetColorA   tesland.cpp:869
namespace f4m_1403a4620 {
// src: PC_PDB_2019 (NiColorA)
class NiColorA
{
public:
    float r;    // 00
    float g;    // 04
    float b;    // 08
    float a;    // 0c
};

// src: PC_PDB_2019 (TESObjectLAND, reduced)
class TESObjectLAND
{
public:
    enum
    {
        QUAD_COUNT = 4,
        QUAD_VERTEX_COUNT = 289     // 17 x 17 vertices per quadrant
    };

    struct LoadedLandData
    {
        char cUnknown0000[0x4860];
        unsigned char ucVertexColors[QUAD_COUNT][QUAD_VERTEX_COUNT][3];    // 4860 rgb per vertex
    };

    void SetColorA(int aiBlock, int index, const NiColorA& arColor);

private:
    char cUnknown00[0x40];
    LoadedLandData* pLoadedData;    // 40
};

// src: PC_PDB_2019 0x1403a4620
// Stores a vertex colour of one quadrant as bytes (alpha is not kept).
void TESObjectLAND::SetColorA(int aiBlock, int index, const NiColorA& arColor)
{
    pLoadedData->ucVertexColors[aiBlock][index][0] = (unsigned char)(arColor.r * 255.0f);
    pLoadedData->ucVertexColors[aiBlock][index][1] = (unsigned char)(arColor.g * 255.0f);
    pLoadedData->ucVertexColors[aiBlock][index][2] = (unsigned char)(arColor.b * 255.0f);
}
}   // namespace f4m_1403a4620

// @f4 0x1403a46a0
// TESObjectLAND::GetGeometry   tesland.cpp:4984
namespace f4m_1403a46b0 {
extern "C" bool TESObjectLAND_GetCoordData(void* self, void* out, void* a3, uint32_t a4);

struct Cls_1403a46b0 {
    uint8_t unk00[0x40];
    void** table;
};

struct Cls_1403a46b0_sub {
    uint8_t unk00[0x128];
    void** ptr128;
    uint8_t unk130[2];
    uint16_t count132;
};

extern "C" void* TESObjectLAND_GetGeometry(Cls_1403a46b0* self, void* a2)
{
    uint8_t buf[0x50];
    if (TESObjectLAND_GetCoordData(self, buf, a2, 8)) {
        void** table = self->table;
        if (table != nullptr) {
            uint32_t idx = *reinterpret_cast<uint32_t*>(buf + 0x18);
            Cls_1403a46b0_sub* sub = static_cast<Cls_1403a46b0_sub*>(table[idx]);
            if (sub != nullptr) {
                if (sub->count132 > 0) {
                    return *sub->ptr128;
                }
            }
        }
    }
    return nullptr;
}
}   // namespace f4m_1403a46b0

// @f4 0x1403a4700
// TESObjectLAND::GetGeometry   tesland.cpp:4996
namespace f4m_1403a4710 {
uint64_t TESObjectLAND_GetGeometry_2(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
    if (!(value1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 8));
        if (!(value2 == 0)) {
            const uint16_t value3 = *reinterpret_cast<const uint16_t*>(value2 + 0x132);
            if (!(value3 <= 0)) {
                const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2 + 0x128);
                const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4);
                return value5;
            }
            return static_cast<uint64_t>(0);
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_1403a4710

// @f4 0x1403a5340
// TESObjectLAND::GetLandNormal   tesland.cpp:4831
namespace f4m_1403a5350 {
// Reads a record of kind 5 from the source into a stack record (TESObjectLAND_GetCoordData) and, when that works, applies it with
// the two extra arguments (TESObjectLAND_GetLandNormal). Real names unknown.

struct Record1403a5350
{
    char data[0x50];
};

struct Reader1403a5350
{
    bool TESObjectLAND_GetCoordData(Record1403a5350* record, void* source, uint32_t kind);
    bool TESObjectLAND_GetLandNormal(Record1403a5350* record, void* a, void* b);
    bool TESObjectLAND_GetLandNormal_2(void* source, void* a, void* b);
};

bool Reader1403a5350::TESObjectLAND_GetLandNormal_2(void* source, void* a, void* b)
{
    Record1403a5350 record;
    if (!TESObjectLAND_GetCoordData(&record, source, 5))
        return false;
    return TESObjectLAND_GetLandNormal(&record, a, b);
}
}   // namespace f4m_1403a5350

// @f4 0x1403a5e00
// TESObjectLAND::VertexInRect   tesland.cpp:4952
namespace f4m_1403a5e10 {
// addr: 0x1403a5e10
// src: reasoned, PC_PDB_2019 0x1403a5e10
// TESObjectLAND VertexInRect, tests a cell relative vertex against a world rectangle


struct tagRECT_1403a5e10 {
    long left;
    long top;
    long right;
    long bottom;
};

class NiPoint3_1403a5e10 {
public:
    float x, y, z;
};

class TESObjectCELL_1403a5e10 {
public:
    int TESObjectCELL_GetDataX() const;   // GetDataX
    int TESObjectCELL_GetDataY() const;   // GetDataY
};

class LoadedLandData_1403a5e10 {
public:
    char pad[0x6560];
    int iX;
    int iY;
};

class TESObjectLAND_1403a5e10 {
public:
    bool TESObjectLAND_VertexInRect(tagRECT_1403a5e10* apRect, const NiPoint3_1403a5e10& aPoint);
    char pad0[0x30];
    TESObjectCELL_1403a5e10* pParentCell;
    void* spQueuedTextures;
    LoadedLandData_1403a5e10* pLoadedData;
};

bool TESObjectLAND_1403a5e10::TESObjectLAND_VertexInRect(tagRECT_1403a5e10* apRect, const NiPoint3_1403a5e10& aPoint)
{
    if (apRect) {
        int cellX, cellY;
        if (pLoadedData) cellY = pLoadedData->iY;
        else if (pParentCell) cellY = pParentCell->TESObjectCELL_GetDataY();
        else cellY = 0;
        cellX = 0;
        if (pLoadedData) cellX = pLoadedData->iX;
        else if (pParentCell) cellX = pParentCell->TESObjectCELL_GetDataX();
        float fX = (float)(cellX << 12) + 2048.0f + aPoint.x;
        float fY = (float)(cellY << 12) + 2048.0f + aPoint.y;
        if (fX > (float)apRect->right || fY > (float)apRect->top || !(fX >= (float)apRect->left) || !(fY >= (float)apRect->bottom)) return false;
    }
    return true;
}
}   // namespace f4m_1403a5e10

// @f4 0x1403a5f10
// TESObjectLAND::IsLandAltered   tesland.cpp:3354
namespace f4m_1403a5f20 {
// src: REASONED tests whether any selected bits of the field are set.
bool ByteAt28HasMaskBitsWith27(const uint8_t* fields) {
    return (fields[40] & 0x27) != 0;
}
}   // namespace f4m_1403a5f20

// @f4 0x1403a5f20
// TESObjectLAND::IsLoaded   tesland.cpp:3362
namespace f4m_1403a5f30 {
struct Flags
{
	char pad00[0x28];
	unsigned char ucLow : 3;
	unsigned char ucField : 1;
};

bool TESObjectLAND_IsLoaded(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_1403a5f30

// @f4 0x1403a5f30
// TESObjectLAND::MarkLoaded   tesland.cpp:3373
namespace f4m_1403a5f40 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt28Mask8(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[10] |= 0x8;
    } else {
        fields[10] &= ~0x8;
    }
}
}   // namespace f4m_1403a5f40

// @f4 0x1403a5f50
// TESObjectLAND::GetDefaultTexture   tesland.cpp:605
namespace f4m_1403a5f60 {
extern void* DAT_1459d6b78;

void* TESObjectLAND_GetDefaultTexture()
{
    return DAT_1459d6b78;
}
}   // namespace f4m_1403a5f60

// @f4 0x1403a5f60
// TESObjectLAND::GetDefTriListBLOCK   tesland.cpp:611
namespace f4m_1403a5f70 {
extern void* DAT_1459d6b10;

void* TESObjectLAND_GetDefTriListBLOCK()
{
    return DAT_1459d6b10;
}
}   // namespace f4m_1403a5f70

// @f4 0x1403a5f70
// TESObjectLAND::RunGeometryEnum   tesland.cpp:5546
namespace f4m_1403a5f80 {
struct Object;
struct Arg1;
struct Localm18;

struct Object
{
	char pad00[0x28];
	unsigned char u28;
};

struct Arg1
{
	float f0;
	float f4;
	float f8;
};

struct Localm18
{
	float f0;
	float f4;
	float f8;
	float fc;
};

void TESObjectLAND_RunGeometryEnum(float, void*, unsigned __int64, unsigned __int64);

void TESObjectLAND_RunGeometryEnum_2(Object* apThis, Arg1* apArg1, float afArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	Localm18 kLocalm18;
	if ((apThis->u28 & 8))
	{
	float v0 = apArg1->f4;
	kLocalm18.f0 = apArg1->f0;
	float v1 = apArg1->f8;
	kLocalm18.f4 = v0;
	kLocalm18.f8 = v1;
	kLocalm18.fc = afArg2;
	TESObjectLAND_RunGeometryEnum(v1, &kLocalm18, auiArg3, auiArg4);
	}
}
}   // namespace f4m_1403a5f80

// @f4 0x1403a5fc0
// TESObjectLAND::RunGeometryEnum   tesland.cpp:5561
namespace f4m_1403a5fd0 {
extern float NiPoint3_ZERO;

struct NiBound
{
    NiPoint3 center;
    union
    {
        volatile float radius;
        volatile uint32_t radiusBits;
    };
};

struct GeometryBound
{
    float x;
    float y;
    float z;
    union
    {
        float radius;
        volatile uint32_t radiusBits;
    };
};

struct LoadedLandData
{
    void* blockGeometry[4];
};

class BSGeometry;

typedef void (__cdecl *GeometryEnumFunc)(BSGeometry*, void*);

bool NiBound_TestIntersect(float, const NiBound&, const NiPoint3&, const NiBound&, const NiPoint3&);
void TESObjectLAND_RunGeometryEnumBlock(void*, int, const NiBound&, GeometryEnumFunc, void*);

class TESObjectLAND
{
public:
    void RunGeometryEnum(const NiBound& affectbound, GeometryEnumFunc EnumFunc, void* param);
};

void TESObjectLAND::RunGeometryEnum(const NiBound& affectbound, GeometryEnumFunc EnumFunc, void* param)
{
    if ((*(uint8_t*)((uint8_t*)this + 0x28) & 8) != 0)
    {
        int blockIndex = 0;
        do
        {
            LoadedLandData* pLoadedData = *(LoadedLandData**)((uint8_t*)this + 0x40);
            void* geometry = pLoadedData->blockGeometry[blockIndex];
            GeometryBound* geometryBound = (GeometryBound*)((uint8_t*)geometry + 0xb0);

            NiBound blockbound;
            blockbound.center.x = geometryBound->x;
            blockbound.center.y = geometryBound->y;
            blockbound.center.z = geometryBound->z;
            blockbound.radius = geometryBound->radius;
            blockbound.radiusBits = geometryBound->radiusBits;

            const NiPoint3& offset = *(const NiPoint3*)&NiPoint3_ZERO;
            if (NiBound_TestIntersect(0.0f, affectbound, offset, blockbound, offset))
            {
                TESObjectLAND_RunGeometryEnumBlock(this, blockIndex, affectbound, EnumFunc, param);
            }

            ++blockIndex;
        } while (blockIndex < 4);
    }
}
}   // namespace f4m_1403a5fd0

// @f4 0x1403a60d0
// TESObjectLAND::GetWorldOffsetForBlock   tesland.cpp:1307
namespace f4m_1403a60e0 {
extern "C" int TESObjectCELL_GetDataX(void* self);
extern "C" int TESObjectCELL_GetDataY(void* self);
extern "C" float DAT_142c4cfe8;

struct Cls_1403a60e0 {
    uint8_t unk00[0x30];
    void* unk30;
    uint8_t unk38[8];
    void* unk40;
};

extern "C" float* TESObjectLAND_GetWorldOffsetForBlock(Cls_1403a60e0* self, float* out)
{
    int x;
    void* p = self->unk40;
    if (p != nullptr) {
        x = *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(p) + 0x6560);
    } else {
        void* q = self->unk30;
        if (q != nullptr) {
            x = TESObjectCELL_GetDataX(q);
        } else {
            x = 0;
        }
    }
    out[0] = static_cast<float>(x << 12) + DAT_142c4cfe8;

    void* p2 = self->unk40;
    int y;
    if (p2 != nullptr) {
        y = *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(p2) + 0x6564);
    } else {
        void* q2 = self->unk30;
        if (q2 != nullptr) {
            y = TESObjectCELL_GetDataY(q2);
        } else {
            y = 0;
        }
    }
    out[1] = static_cast<float>(y << 12) + DAT_142c4cfe8;

    void* p3 = self->unk40;
    float z;
    if (p3 != nullptr) {
        z = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(p3) + 0x6568);
    } else {
        z = 0.0f;
    }
    out[2] = z;
    return out;
}
}   // namespace f4m_1403a60e0

// @f4 0x1403a6190
// TESObjectLAND::InitializeStatics   tesland.cpp:623
namespace f4m_1403a61a0 {
extern unsigned char TESObjectLAND_bStaticsDefined;
void TESObjectLAND_LoadedLandData_InitSDM();

void TESObjectLAND_InitializeStatics()
{
    TESObjectLAND_LoadedLandData_InitSDM();
    TESObjectLAND_bStaticsDefined = 1;
}
}   // namespace f4m_1403a61a0

// @f4 0x1403a61b0
// TESObjectLAND::KillStatics   tesland.cpp:634
namespace f4m_1403a61c0 {
extern unsigned char TESObjectLAND_bStaticsDefined;
void TESObjectLAND_LoadedLandData_KillSDM();

void TESObjectLAND_KillStatics()
{
    if (TESObjectLAND_bStaticsDefined != 0)
    {
        TESObjectLAND_LoadedLandData_KillSDM();
    }
    TESObjectLAND_bStaticsDefined = 0;
}
}   // namespace f4m_1403a61c0

// @f4 0x1403a6790
// TESObjectLAND::MergeMatchingTextures   tesland.cpp:1856
namespace f4m_1403a67a0 {
struct TextureSet;

struct LandTexture {
  void *formData[4];
  TextureSet *textureSet;
  TextureSet *getSet() const { return textureSet; }
};

enum { layerCount = 12, verticesPerLayer = 17 * 17 };
typedef unsigned char LandWeights[verticesPerLayer];

// src: reasoned from merging terrain textures by set and assigning the base weight
void MergeLandTextureLayers(const LandTexture *base, LandTexture **layers, LandWeights *weights) {
  TextureSet *baseSet = base ? base->getSet() : 0;
  for (short layer = 0; layer < layerCount; ++layer) {
    TextureSet *set = layers[layer] ? layers[layer]->getSet() : 0;
    if (!set)
      continue;
    for (short other = layer + 1; other < layerCount; ++other) {
      TextureSet *otherSet = layers[other] ? layers[other]->getSet() : 0;
      if (otherSet && set == otherSet) {
        for (int vertex = 0; vertex < verticesPerLayer; ++vertex) {
          weights[layer][vertex] += weights[other][vertex];
          for (unsigned src = other + 1; src < layerCount; ++src)
            weights[src - 1][vertex] = weights[src][vertex];
          weights[layerCount - 1][vertex] = 0;
        }
        for (unsigned src = other + 1; src < layerCount; ++src)
          layers[src - 1] = layers[src];
        layers[layerCount - 1] = 0;
        --other;
      }
    }
    if (baseSet && set == baseSet) {
      for (int vertex = 0; vertex < verticesPerLayer; ++vertex) {
        for (unsigned src = layer + 1; src < layerCount; ++src)
          weights[src - 1][vertex] = weights[src][vertex];
        weights[layerCount - 1][vertex] = 0;
      }
      for (unsigned src = layer + 1; src < layerCount; ++src)
        layers[src - 1] = layers[src];
      layers[layerCount - 1] = 0;
      --layer;
    }
  }

  for (int vertex = 0; vertex < verticesPerLayer; ++vertex) {
    int sum = 0;
    for (unsigned layer = layerCount; layer > 0; --layer) {
      sum += weights[layer - 1][vertex];
      weights[layer][vertex] = weights[layer - 1][vertex];
    }
    int remainder = 255 - sum;
    remainder = remainder < 0 ? 0 : remainder;
    weights[0][vertex] = static_cast<unsigned char>(remainder > 255 ? 255 : remainder);
  }
}
}   // namespace f4m_1403a67a0

// @f4 0x1403a6a50
// TESObjectLAND::CreateCellHfCollision   tesland.cpp:3002
namespace f4m_1403a6a60 {
class BSGeometry;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class NiRTTI;
class NiAVObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual const NiNode* IsNode() const;
    virtual NiNode* IsNode();
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};
class NiNode {
public:
    char sceneObject[0x128];
    NiAVObject** m_ppkData;
    unsigned short m_usMaxSize, m_usSize;
};
struct NiPoint2 { float x, y; };
struct CFilter { unsigned uiFilter; };
struct hknpBSMaterialProperties;
class CellHfCollision {
public:
    struct CreateData {
        NiPoint3 Scale, Translation;
        NiPoint2 Width;
        const float* pfHeightData;
        const unsigned short* pShapeTagData;
        BSGeometry** ppGeometry;
        unsigned iGeometryCount;
        float fOffset;
        int iBlockSize;
        float fFriction;
        CFilter CollisionFilter;
    };
    void Kill();
    bool Create(const CreateData&, hknpBSMaterialProperties*);
};
class ExtraDataList { public: CellHfCollision* GetCellHfCollision() const; };
class TESObjectCELL {
public:
    char cellComponents[0x48];
    ExtraDataList* spExtraList;
    void GetDataXandY(int&, int&) const;
};
struct ShapeArray : BSTArrayHeapAllocator, BSTArrayBase {};
extern void CellHfCollision_AddCollisionObjForShape(CellHfCollision*, ShapeArray&, const CellHfCollision::CreateData&);
extern void BSTArray_Clear(ShapeArray*, bool);
extern int TESObjectCELL_GetHideLand(const TESObjectCELL*, unsigned);
namespace HeightField { unsigned QHighResEdgeSize(); }
extern float DAT_1436e98a0;
extern const float DAT_142c4cfe8, DAT_142c48d60;
extern NiPoint2 width_f;
extern unsigned DAT_1459d6bc8;
struct TESChildCell { virtual ~TESChildCell(); };
class TESObjectLAND : public TESForm, public TESChildCell {
public:
    struct LoadedLandData {
        NiNode* ppMesh[4];
        float pfHeights[1156];
        unsigned char pPercentArrays[13872];
        unsigned char pColors[3468];
        unsigned char pNormals[3468];
        ShapeArray SaveLoadHfDataA;
        char texturesAndBounds[0x6568 - 0x6390];
        float fBaseHeight;
    };
    struct { unsigned iFlags; } Data;
    TESObjectCELL* pParentCell;
    void* spQueuedTextures;
    LoadedLandData* pLoadedData;
    void CreateCellHfCollision(float*, unsigned short*, hknpBSMaterialProperties*, unsigned, bool);
};
// src: PC_PDB_2019 0x1403a6a60
void TESObjectLAND::CreateCellHfCollision(float* apHeights, unsigned short* apShapeTags, hknpBSMaterialProperties* apMaterialProperties, unsigned auiSize, bool abForce)
{
    if (!pParentCell) return;
    CellHfCollision* collision = pParentCell->spExtraList->GetCellHfCollision();
    if (!collision || !pLoadedData) return;
    if (!apHeights) apHeights = pLoadedData->pfHeights;
    collision->Kill();
    BSGeometry* pquadstrips[4];
    for (unsigned char quad = 0; quad < 4; ++quad) {
        pquadstrips[quad] = 0;
        NiNode* node = pLoadedData->ppMesh[quad];
        if (node && (TESObjectCELL_GetHideLand(pParentCell, quad) != 2 || abForce)) {
            pquadstrips[quad] = node->m_usSize > 0 && node->m_ppkData[0] ? node->m_ppkData[0]->IsGeometry() : 0;
        }
    }
    CellHfCollision::CreateData cdata;
    cdata.pfHeightData = apHeights;
    cdata.pShapeTagData = apShapeTags;
    cdata.ppGeometry = pquadstrips;
    cdata.iGeometryCount = 4;
    cdata.fFriction = DAT_1436e98a0;
    cdata.CollisionFilter.uiFilter = 0x10011;
    cdata.fOffset = pLoadedData->fBaseHeight;
    unsigned edge = (Data.iFlags & 0x20) ? HeightField::QHighResEdgeSize() : 17;
    float scale = DAT_142c4cfe8 / float(edge - 1);
    cdata.Scale.x = scale;
    cdata.Scale.y = DAT_142c48d60;
    cdata.Scale.z = scale;
    cdata.iBlockSize = edge;
    int ix, iy;
    pParentCell->GetDataXandY(ix, iy);
    if (!(DAT_1459d6bc8 & 1)) {
        DAT_1459d6bc8 |= 1;
        width_f.x = DAT_142c4cfe8;
        width_f.y = DAT_142c4cfe8;
    }
    const NiPoint2& halfCell = width_f;
    const NiPoint2 center = {float(ix * 4096) + halfCell.x, float(iy * 4096) + halfCell.y};
    cdata.Translation.x = center.x;
    cdata.Translation.y = center.y;
    cdata.Translation.z = 0.0f;
    cdata.Width = halfCell;
    if (!pLoadedData->SaveLoadHfDataA.size)
        collision->Create(cdata, apMaterialProperties);
    else
        CellHfCollision_AddCollisionObjForShape(collision, pLoadedData->SaveLoadHfDataA, cdata);
    BSTArray_Clear(&pLoadedData->SaveLoadHfDataA, true);
}
}   // namespace f4m_1403a6a60

// @f4 0x1403a6d20
// TESObjectLAND::IsLandMarkedHiRes   tesland.cpp:3102
namespace f4m_1403a6d30 {
struct Object_1403a6d30
{
    uint32_t TESObjectLAND_IsLandMarkedHiRes() const;

    uint8_t unk00[0x28];
    uint32_t unkBits : 5; // 0x28
    uint32_t flag : 1;    // bit 5
};

// Returns flag bit 5.
uint32_t Object_1403a6d30::TESObjectLAND_IsLandMarkedHiRes() const
{
    return flag;
}
}   // namespace f4m_1403a6d30

// @f4 0x1403a6e30
// TESObjectLAND::GetVertex   tesland.cpp:798
namespace f4m_1403a6e40 {
extern float DAT_142c56184;
extern float DAT_140000000[];

extern "C" float TESWorldSpace_GetDefaultLandHeight(void* p);

struct TESForm_1403a6e40
{
    char pad00[0x40];
    uint8_t flags40;
    char pad41[0xc8 - 0x41];
    void* world;
};

struct LoadedLandData_1403a6e40
{
    char pad00[0x20];
    float heights[1];
};

class TESObjectLAND
{
public:
    char pad00[0x30];
    TESForm_1403a6e40* parentCell;
    char pad38[8];
    LoadedLandData_1403a6e40* loadedData;

    // src: PC_PDB_2019 0x1403a6e40
    void GetVertex(int aiblock, int index, NiPoint3& vert) const;
};

void TESObjectLAND::GetVertex(int aiblock, int index, NiPoint3& vert) const
{
    if (!loadedData)
    {
        TESForm_1403a6e40* cell = parentCell;
        float height = DAT_142c56184;
        if (cell && !(cell->flags40 & 1) && cell->world)
            height = TESWorldSpace_GetDefaultLandHeight(cell->world);
        vert.z = height;
        vert.x = 0.0f;
        vert.y = 0.0f;
        return;
    }
    int row = index / 17;
    int col = index - row * 17;
    vert.x = (float)(col * 128) + DAT_140000000[aiblock + 0x59d6b38 / 4];
    vert.y = (float)(row * 128) + DAT_140000000[aiblock + 0x59d6b48 / 4];
    float z = loadedData->heights[aiblock * 0x121 + index];
    vert.z = z;
    vert.z = vert.z + *(float*)((char*)loadedData + 0x6568);
}
}   // namespace f4m_1403a6e40

// @f4 0x1403a6f10
// TESObjectLAND::GetNormal   tesland.cpp:821
namespace f4m_1403a6f20 {
class NiPoint3 {
public:
    float x, y, z;
    void Unitize();
};

struct NormalTriplet {
    int8_t x, y, z;
};

struct LandData {
    uint8_t pad00[0x55EC];
    NormalTriplet normals[289][289];
};

struct TESObjectLAND {
    uint8_t pad00[0x40];
    LandData* data;
};

void TESObjectLAND_GetNormal(const TESObjectLAND* land, int32_t row, int32_t col, NiPoint3* out) {
    if (!land->data) {
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 1.0f;
        return;
    }
    out->x = static_cast<float>(land->data->normals[row][col].x) * (1.0f / 127.0f);
    out->y = static_cast<float>(land->data->normals[row][col].y) * (1.0f / 127.0f);
    out->z = static_cast<float>(land->data->normals[row][col].z) * (1.0f / 127.0f);
    out->Unitize();
}
}   // namespace f4m_1403a6f20

// @f4 0x1403a6fb0
// TESObjectLAND::SetVertex   tesland.cpp:813
namespace f4m_1403a6fc0 {
extern "C" void TESObjectLAND_SetVertex(void* self, int32_t x, int32_t y, void* r9)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    uint8_t* field = *reinterpret_cast<uint8_t**>(base + 0x40);
    if (field != nullptr) {
        float value = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(r9) + 8);
        value -= *reinterpret_cast<float*>(field + 0x6568);
        int64_t ix = static_cast<int64_t>(x);
        int64_t iy = static_cast<int64_t>(y);
        int64_t index = ix * 0x121 + iy;
        *reinterpret_cast<float*>(field + index * 4 + 0x20) = value;
    }
}
}   // namespace f4m_1403a6fc0

// @f4 0x1403a6ff0
// TESObjectLAND::SetNormal   tesland.cpp:835
namespace f4m_1403a7000 {
void TESObjectLAND_SetNormal(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
    if (!(value1 == 0)) {
        const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg4);
        *reinterpret_cast<uint8_t*>((static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg3)))) + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))) * 0x121)) + value1 + ((static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg3)))) + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))) * 0x121)) * 2) + 0x55ec) = static_cast<uint8_t>(static_cast<uint32_t>(value2));
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
        const uint8_t value5 = *reinterpret_cast<const uint8_t*>(arg4 + 0x1);
        *reinterpret_cast<uint8_t*>((static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg3)))) + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))) * 0x121)) + ((static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg3)))) + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))) * 0x121)) * 2) + value4 + 0x55ed) = static_cast<uint8_t>(static_cast<uint32_t>(value5));
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
        const uint8_t value8 = *reinterpret_cast<const uint8_t*>(arg4 + 0x2);
        *reinterpret_cast<uint8_t*>((static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg3)))) + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))) * 0x121)) + ((static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg3)))) + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))) * 0x121)) * 2) + value7 + 0x55ee) = static_cast<uint8_t>(static_cast<uint32_t>(value8));
    }
}
}   // namespace f4m_1403a7000

// @f4 0x1403a7050
// TESObjectLAND::SetNormal   tesland.cpp:845
namespace f4m_1403a7060 {
// addr: 0x1403a7060
// src: reasoned

struct NiColor_1403a7060 {
    float r;
    float g;
    float b;
};

struct LandData_1403a7060 {
    uint8_t unk00[0x55ec];
    int8_t normals[0x121][0x121][3];
};

struct LandNormals_1403a7060 {
    void TESObjectLAND_SetNormal_2(int32_t row, int32_t column, const NiColor_1403a7060& normal);

    uint8_t unk00[0x40];
    LandData_1403a7060* data;
};

// Stores a terrain vertex normal as signed bytes scaled by 127.
void LandNormals_1403a7060::TESObjectLAND_SetNormal_2(int32_t row, int32_t column, const NiColor_1403a7060& normal) {
    if (data) {
        data->normals[row][column][0] = static_cast<int8_t>(static_cast<int32_t>(normal.r * 127.0f));
        data->normals[row][column][1] = static_cast<int8_t>(static_cast<int32_t>(normal.g * 127.0f));
        data->normals[row][column][2] = static_cast<int8_t>(static_cast<int32_t>(normal.b * 127.0f));
    }
}
}   // namespace f4m_1403a7060

// @f4 0x1403a70d0
// TESObjectLAND::RunGeometryEnumBlock   tesland.cpp:5581
namespace f4m_1403a70e0 {
class NiBound {
public:
    NiBound(const NiBound& bound) : m_kCenter(bound.m_kCenter), m_fRadius(bound.m_fRadius) {}

    void CopyRadius(const NiBound& bound) { memcpy(&m_fRadius, &bound.m_fRadius, sizeof(m_fRadius)); }

    static bool TestIntersect(float time, const NiBound& first, const NiPoint3& firstVelocity,
                              const NiBound& second, const NiPoint3& secondVelocity);

private:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiAVObject {
public:
    const NiBound& GetWorldBound() const { return m_kWorldBound; }

private:
    unsigned char m_objectAndTransformState[0xb0];
    NiBound m_kWorldBound;
    unsigned char m_previousTransformAndCollisionState[0x60];
};

class BSGeometry : public NiAVObject {};

class NiNode : public NiAVObject {
public:
    BSGeometry* GetLandGeometry() const { return static_cast<BSGeometry*>(m_kChildren.data[0]); }

private:
    struct ChildArray {
        void* dispatch;
        NiAVObject** data;
        unsigned short capacity, size, count, growBy;
    } m_kChildren;
};

class TESObjectLAND {
protected:
    void RunGeometryEnumBlock(int block, const NiBound& bound, void (*visit)(BSGeometry*, void*), void* context);

private:
    enum { kGeometryLoaded = 8 };
    unsigned char m_formState[0x28];
    unsigned int m_landFlags;
    unsigned char m_textureAndCellState[0x14];
    NiNode** m_landBlocks;
};

extern const NiPoint3 NiPoint3_ZERO;

// src: PC_PDB_2019 0x1403a70e0
void TESObjectLAND::RunGeometryEnumBlock(int block, const NiBound& bound,
                                        void (*visit)(BSGeometry*, void*), void* context) {
    if (m_landFlags & kGeometryLoaded) {
        BSGeometry* geometry = m_landBlocks[block]->GetLandGeometry();
        const NiBound& worldBound = geometry->GetWorldBound();
        NiBound geometryBound(worldBound);
        geometryBound.CopyRadius(worldBound);
        if (NiBound::TestIntersect(0.0f, bound, NiPoint3_ZERO, geometryBound, NiPoint3_ZERO))
            visit(geometry, context);
    }
}
}   // namespace f4m_1403a70e0

// @f4 0x1403a7840
// TESObjectLAND::LoadedLandData::KillSDM   tesland.cpp:5949
namespace f4m_1403a7850 {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryManager {
  void MemoryManager_UpdateInitState(unsigned *state);
  void MemoryManager_Deallocate(void *memory, bool aligned);
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
static inline void freeMemory(void *memory) {
  if (DAT_1438cce00 != 2)
    DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
  DAT_1438cc980.MemoryManager_Deallocate(memory, false);
}
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned category) : previous(etMemContextS) {
    etMemContextS = category;
  }
  void restore() const { etMemContextS = previous; }
};
struct GrassPage {
  char pageData[0x6570];
  GrassPage *next;
  void TESObjectLAND_LoadedLandData_dtor();
  ~GrassPage() { TESObjectLAND_LoadedLandData_dtor(); }
  static void operator delete(void *p) { freeMemory(p); }
};
struct GrassResource {
  virtual ~GrassResource();
};
extern GrassPage *DAT_1459d6af8;
extern unsigned DAT_1459d6af4, DAT_1459d6af0;
extern GrassResource *DAT_1459d6b78, *DAT_1459d6b80;
extern void *DAT_1459d6b10, *DAT_1459d6b58, *DAT_1459d6b60, *DAT_1459d6b68,
    *DAT_1459d6b70;
extern void *DAT_1459d6b18[4];

void TESObjectLAND_LoadedLandData_KillSDM() {
  MemoryContext context(105);
  GrassPage *page = DAT_1459d6af8;
  while (page) {
    GrassPage *old = page;
    page = page->next;
    delete old;
  }
  DAT_1459d6af4 = 0;
  DAT_1459d6af0 = 0;
  DAT_1459d6af8 = 0;
  delete DAT_1459d6b78;
  DAT_1459d6b78 = 0;
  delete DAT_1459d6b80;
  DAT_1459d6b80 = 0;
  freeMemory(DAT_1459d6b10);
  freeMemory(DAT_1459d6b58);
  freeMemory(DAT_1459d6b60);
  freeMemory(DAT_1459d6b68);
  freeMemory(DAT_1459d6b70);
  DAT_1459d6b10 = 0;
  DAT_1459d6b58 = 0;
  DAT_1459d6b60 = 0;
  DAT_1459d6b68 = 0;
  DAT_1459d6b70 = 0;
  for (int i = 0; i < 4; ++i) {
    freeMemory(DAT_1459d6b18[i]);
    DAT_1459d6b18[i] = 0;
  }
  context.restore();
}
}   // namespace f4m_1403a7850

// @f4 0x1403a7bd0
// TESObjectLAND::LoadedLandData::Release   tesland.cpp:6030
namespace f4m_1403a7be0 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence) throw();
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem, bool abAlignmentRequired) throw();
extern __declspec(thread) unsigned etMemContextS;
struct AutoMemContext {
  unsigned previous;
  AutoMemContext(unsigned context) throw() : previous(etMemContextS) {
    etMemContextS = context;
  }
  ~AutoMemContext() throw() { etMemContextS = previous; }
};
static inline MemoryManager *GetMemoryManager() throw() {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
  return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}

class NiNode;
class TESLandTexture;
class hknpShape;
class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long uiRefCount;
};
class BSTriShape : public NiRefObject {};
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer &operator=(T *p) throw() {
    if (m_pObject != p) {
      T *old = m_pObject;
      m_pObject = p;
      if (p)
        _InterlockedIncrement(&p->uiRefCount);
      if (old && _InterlockedDecrement(&old->uiRefCount) == 0)
        old->DeleteThis();
    }
    return *this;
  }
};
struct NiPoint2 {
  float x, y;
  NiPoint2() {}
  NiPoint2(float a, float b) : x(a), y(b) {}
};
struct CHAR_NORM {
  char x, y, z;
};
struct SaveLoadArray {
  void *data;
  unsigned capacity;
  unsigned pad;
  unsigned size;
  unsigned pad2;
};

extern TESLandTexture *DAT_1459d6b78;
extern BSSpinLock DAT_1459d6b98;
extern unsigned DAT_1459d6af0;
extern unsigned DAT_1459d6af4;

class TESObjectLAND {
public:
  struct LoadedLandData {
    NiNode *ppMesh[4];
    float pfHeights[1156];
    unsigned char pPercentArrays[4][289][12];
    unsigned char pColors[4][289][3];
    CHAR_NORM pNormals[4][289];
    SaveLoadArray SaveLoadHfDataA;
    NiPointer<BSTriShape> spGeom[4];
    NiPointer<BSTriShape> spBorder;
    NiPoint2 HeightExtents;
    TESLandTexture *pDefQuadTexture[4];
    TESLandTexture *pQuadTextureArray[4][12];
    int iCellX;
    int iCellY;
    float fBaseHeight;
    LoadedLandData *pNext;

    static void Release(LoadedLandData *apLoadedLandData) throw();
    static void operator delete(void *p) throw() {
      MemoryManager_Deallocate(GetMemoryManager(), p, false);
    }

  private:
    ~LoadedLandData() throw();
  };
};
extern TESObjectLAND::LoadedLandData *DAT_1459d6af8;

// src: PC_PDB_2019 0x1403a7be0
void TESObjectLAND::LoadedLandData::Release(LoadedLandData *apLoadedLandData) throw() {
  AutoMemContext context(0x69);
  if (apLoadedLandData) {
    DAT_1459d6b98.Lock();
    if (DAT_1459d6af0 + DAT_1459d6af4 < 37) {
      ++DAT_1459d6af0;
      for (int i = 0; i < 4; ++i)
        apLoadedLandData->pDefQuadTexture[i] = DAT_1459d6b78;
      apLoadedLandData->HeightExtents = NiPoint2(FLT_MAX, -FLT_MAX);
      apLoadedLandData->spBorder = 0;
      apLoadedLandData->fBaseHeight = 0.0f;
      apLoadedLandData->pNext = DAT_1459d6af8;
      DAT_1459d6af8 = apLoadedLandData;
    } else {
      delete apLoadedLandData;
    }
    --DAT_1459d6af4;
    DAT_1459d6b98.Unlock();
  }
}
}   // namespace f4m_1403a7be0

// @f4 0x1403a7d60
// TESObjectLAND::LoadedLandData::LoadedLandData   tesland.cpp:6066
namespace f4m_1403a7d70 {
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern uint64_t DAT_1459d6b78;

struct RefObject1403a7d70
{
    virtual ~RefObject1403a7d70();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Ptr1403a7d70
{
    RefObject1403a7d70* ptr;

    Ptr1403a7d70() : ptr(0) {}

    void Reset()
    {
        RefObject1403a7d70* old = ptr;
        if (old) {
            ptr = 0;
            long count0 = _InterlockedDecrement(&old->refCount);
            if (count0 == 0)
                old->DeleteThis();
        }
    }
};

struct Member6378_1403a7d70
{
    void* unk0;
    void* unk8;
    Member6378_1403a7d70() { BSTArrayHeapAllocator_ctor(this); }
};

struct Member6388_1403a7d70
{
    void* unk0;
    Member6388_1403a7d70() { BSTArrayBase_ctor(this); }
};

struct Range1403a7d70
{
    void* unk0;
    float unk8;
    float unkc;
    Range1403a7d70()
    {
        unk8 = 3.402823466e+38f;
        unkc = -3.402823466e+38f;
        unk0 = 0;
    }
};

class TESObjectLAND
{
public:
    struct LoadedLandData
    {
        void* unk0[4];
        uint8_t unk20[0x6378 - 0x20];
        Member6378_1403a7d70 unk6378;
        Member6388_1403a7d70 unk6388;
        Ptr1403a7d70 unk6390[4];
        Range1403a7d70 unk63b0;
        uint64_t unk63c0[4];
        uint8_t unk63e0[0x6560 - 0x63e0];
        void* unk6560;
        uint32_t unk6568;

        LoadedLandData();
    };
};

// src: PC_PDB_2019 0x1403a7d70
TESObjectLAND::LoadedLandData::LoadedLandData() : unk6560(0), unk6568(0)
{
    for (uint32_t i = 0; i < 4; ++i) {
        unk0[i] = 0;
        unk6390[i].Reset();
        unk63c0[i] = DAT_1459d6b78;
    }
}
}   // namespace f4m_1403a7d70

// @f4 0x1403a7fe0
// TESObjectLAND::RemoveFromLandShaderBuffers   tesland.cpp:2158
namespace f4m_1403a7ff0 {
// Does nothing (an empty override or callback).
void TESObjectLAND_RemoveFromLandShaderBuffers()
{
}
}   // namespace f4m_1403a7ff0

// @f4 0x1403a7ff0
// TESObjectLAND::UpdateGPUShaderBuffers   tesland.cpp:2232
namespace f4m_1403a8000 {
// Does nothing (an empty override or callback).
void TESObjectLAND_UpdateGPUShaderBuffers()
{
}
}   // namespace f4m_1403a8000

// @f4 0x1403a8000
// TESObjectLAND::ClearLandShaderBuffers   tesland.cpp:2250
namespace f4m_1403a8010 {
// Does nothing (an empty override or callback).
void TESObjectLAND_ClearLandShaderBuffers()
{
}
}   // namespace f4m_1403a8010

// @f4 0x1403a8010
// TESObjectLAND::CullLandShaderBuffers   tesland.cpp:2270
namespace f4m_1403a8020 {
// Does nothing (an empty override or callback).
void TESObjectLAND_CullLandShaderBuffers()
{
}
}   // namespace f4m_1403a8020

// @f4 0x1403a8020
// TESObjectLAND::DebugOutputLandShaderData   tesland.cpp:2313
namespace f4m_1403a8030 {
// Does nothing (an empty override or callback).
void TESObjectLAND_DebugOutputLandShaderData()
{
}
}   // namespace f4m_1403a8030

// @f4 0x1403a9100
// TESObjectLAND::RemoveTextureFromArrays   tesland.cpp:3831
namespace f4m_1403a9110 {
class NiNode;
class BSTriShape;
class TESLandTexture;
class TESObjectCELL;

struct CHAR_NORM
{
	int8_t x;
	int8_t y;
	int8_t z;
};

struct NiPoint2
{
	float x;
	float y;
};

struct LandShapeArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;
};

class TESObjectLAND
{
public:
	struct LoadedLandData
	{
		NiNode* ppMesh[4];
		float pfHeights[4][289];
		unsigned char pPercentArrays[4][289][12];
		unsigned char pColors[4][289][3];
		CHAR_NORM pNormals[4][289];
		LandShapeArray SaveLoadHfDataA;
		BSTriShape* spGeom[4];
		BSTriShape* spBorder;
		NiPoint2 HeightExtents;
		TESLandTexture* pDefQuadTexture[4];
		TESLandTexture* pQuadTextureArray[4][12];
		int iCellX;
		int iCellY;
		float fBaseHeight;
		LoadedLandData* pNext;
	};

	static void RemoveTextureFromArrays(unsigned char acBlock, unsigned short asRemoveIndex, LoadedLandData* apLoadedData, bool abUpdatePercents);
};

// src: PC_PDB_2019 0x1403a9110
void TESObjectLAND::RemoveTextureFromArrays(unsigned char acBlock, unsigned short asRemoveIndex, LoadedLandData* apLoadedData, bool abUpdatePercents)
{
	if (acBlock < 4 && asRemoveIndex < 12 && apLoadedData)
	{
		for (int i = asRemoveIndex; i < 11; ++i)
			apLoadedData->pQuadTextureArray[acBlock][i] = apLoadedData->pQuadTextureArray[acBlock][i + 1];
		apLoadedData->pQuadTextureArray[acBlock][11] = 0;
		if (abUpdatePercents)
		{
			for (int v = 0; v < 289; ++v)
			{
				for (unsigned int j = asRemoveIndex; j < 11; ++j)
					apLoadedData->pPercentArrays[acBlock][v][j] = apLoadedData->pPercentArrays[acBlock][v][j + 1];
				apLoadedData->pPercentArrays[acBlock][v][11] = 0;
			}
		}
	}
}
}   // namespace f4m_1403a9110

// @f4 0x1403a91f0
// `anonymous namespace'::UpdateGrassVisibility   tesland.cpp:144
namespace f4m_1403a9200 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void TESObjectCELL_ShowGrass(void* apThis);

void UpdateGrassVisibility_f(void* apThis)
{
	if (apThis)
		TESObjectCELL_ShowGrass(apThis);
}
}   // namespace f4m_1403a9200

// @f4 0x1403a9390
// <lambda_b263f41a68e6cbde357721d9bf9f9d52>::operator()   tesland.cpp:5431
namespace f4m_1403a93a0 {
// src: reasoned name for the four color channels selected for each line
struct LineColor
{
    float red;
    float green;
    float blue;
    float alpha;
};

// src: PC_PDB_2019 0x1403a93a0
struct lambda_b263f41a68e6cbde357721d9bf9f9d52
{
    // src: reasoned names from the captured line geometry and colors
    NiPoint3*& linePositions;
    const __m128& position;
    const __m128& origin;
    const unsigned int& raisedLineStart;
    const bool& alternateColors;
    const float& alternateHeight;
    const float& defaultHeight;
    LineColor*& lineColors;
    const LineColor& oddColor;
    const LineColor& evenColor;
    const LineColor& defaultColor;

    void operator()(unsigned int auiLineIdx) const;
};

void lambda_b263f41a68e6cbde357721d9bf9f9d52::operator()(unsigned int auiLineIdx) const
{
    const __m128 point = _mm_load_ps(position.m128_f32);
    const __m128 basePoint = _mm_load_ps(origin.m128_f32);
    const __m128 relativePosition = _mm_sub_ps(point, basePoint);
    NiPoint3& linePosition = linePositions[auiLineIdx];
    const float y = _mm_cvtss_f32(_mm_shuffle_ps(relativePosition, relativePosition, _MM_SHUFFLE(1, 1, 1, 1)));
    linePosition.x = _mm_cvtss_f32(relativePosition);
    const float z = _mm_cvtss_f32(_mm_shuffle_ps(relativePosition, relativePosition, _MM_SHUFFLE(2, 2, 2, 2)));
    linePosition.y = y;
    linePosition.z = z;
    if (auiLineIdx >= raisedLineStart) {
        linePosition.z = (alternateColors ? alternateHeight : defaultHeight) + z;
    }

    if (alternateColors) {
        if (auiLineIdx & 1) {
            lineColors[auiLineIdx] = oddColor;
        } else {
            lineColors[auiLineIdx] = evenColor;
        }
    } else {
        lineColors[auiLineIdx] = defaultColor;
    }
}
}   // namespace f4m_1403a93a0

// @f4 0x1403a9450
// <lambda_a0a545dbabf917c1cb27712a3d710715>::<lambda_a0a545dbabf917c1cb27712a3d710715>   bsqueuedresourcecollection.h:216
namespace f4m_1403a9460 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_a0a545db_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1403a9460

// @f4 0x1403a9460
// <lambda_a0a545dbabf917c1cb27712a3d710715>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1403a9470 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_a0a545db_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403a9470

// @f4 0x1403a94e0
// <lambda_11ed22cde8f2cd43f46797469f5f50b7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1403a94f0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_11ed22cd_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403a94f0

// @f4 0x1403a9570
// <lambda_baca713c8a59f9e42edfa623de3607a9>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1403a9580 {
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

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_baca713c_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1403a9580

// @f4 0x1403a95c0
// <lambda_baca713c8a59f9e42edfa623de3607a9>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1403a95d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_baca713c(ManagedObject* const& object)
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
}   // namespace f4m_1403a95d0

// @f4 0x1403a9640
// <lambda_9c53c1eefd5b4d0cafea36360f10a3fb>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1403a9650 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_9c53c1ee_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1403a9650

// @f4 0x1403a9660
// <lambda_9c53c1eefd5b4d0cafea36360f10a3fb>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1403a9670 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_9c53c1ee(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1403a9670

// @f4 0x1403a9730
// AddUnique<BGSTextureSet *,BSScrapArrayAllocator>   bstarrayalg.h:351
namespace f4m_1403a9740 {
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
}   // namespace f4m_1403a9740

// @f4 0x1403a97e0
// AddUnique<TESGrass *,BSScrapArrayAllocator>   bstarrayalg.h:351
namespace f4m_1403a97f0 {
class ScrapHeap;

struct BSScrapArrayOfPointers_1403a97f0 {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void** Items() { return static_cast<void**>(allocator.data); }

    uint32_t Find(void* const& item)
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i) {
            if (Items()[i] == item) {
                index = i;
            }
        }
        return index;
    }

    uint32_t Push(void* const& item)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
        if (index != 0xFFFFFFFF) {
            new (&Items()[index]) void*(item);
        }
        return index;
    }

    uint32_t AddUnique(void* const& item);
};

// Returns the index of the item, appending it when the array does not hold it yet.
uint32_t BSScrapArrayOfPointers_1403a97f0::AddUnique(void* const& item)
{
    uint32_t index = Find(item);
    if (index == 0xFFFFFFFF) {
        index = Push(item);
    }
    return index;
}
}   // namespace f4m_1403a97f0

// @f4 0x1403a98f0
// Find<BGSTextureSet *,ArrayEqualFunctor<BGSTextureSet *,BGSTextureSet *>,BSScrapArrayAllocator,BGSTextureSet *>   bstarrayalg.h:197
namespace f4m_1403a9900 {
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
}   // namespace f4m_1403a9900

// @f4 0x1403a9940
// Find<BGSTextureSet *,BSScrapArrayAllocator,BGSTextureSet *>   bstarrayalg.h:220
namespace f4m_1403a9950 {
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
}   // namespace f4m_1403a9950

// @f4 0x1403a9990
// Find<TESGrass *,ArrayEqualFunctor<TESGrass *,TESGrass *>,BSScrapArrayAllocator,TESGrass *>   bstarrayalg.h:197
namespace f4m_1403a99a0 {
int32_t Find_3(const void* self, const uint64_t* val, uint32_t startIdx) {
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
}   // namespace f4m_1403a99a0

// @f4 0x1403a99e0
// Find<TESGrass *,BSScrapArrayAllocator,TESGrass *>   bstarrayalg.h:220
namespace f4m_1403a99f0 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_4(PointerArray* array, LookupKey* key)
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
}   // namespace f4m_1403a99f0

// @f4 0x1403a9a30
// hkArrayUtil::destruct<hknpBSMaterial>   hkarrayutil.inl:66
namespace f4m_1403a9a40 {
// The element's virtual table; slot 0 clears it.  src: reasoned name
struct VTable {
    void (*m_pMethod0)(void* self, int a2);   // +0x00
};

// A 0x18-byte element.  src: reasoned name
struct Element {
    VTable* m_pVTable;   // +0x00
    uint8_t m_pad008[0x10];
};

// Clears the elements from the last down to the first.  src: reasoned name
void hkArrayUtil_destruct(Element* self, int count)
{
    for (int i = count - 1; i >= 0; i--)
        self[i].m_pVTable->m_pMethod0(&self[i], 0);
}
}   // namespace f4m_1403a9a40

// @f4 0x1403a9a90
// BSScrapArray<BGSTextureSet *>::BSScrapArray<BGSTextureSet *>   bsscraparray.inl:23
namespace f4m_1403a9aa0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1403a9aa0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1403a9aa0* BSScrapArray_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls1403a9aa0* Cls1403a9aa0::BSScrapArray_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1403a9aa0

// @f4 0x1403a9ac0
// BSScrapArray<TESGrass *>::BSScrapArray<TESGrass *>   bsscraparray.inl:23
namespace f4m_1403a9ad0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1403a9ad0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1403a9ad0* BSScrapArray_ctor_2();
};

extern void BSTArrayBase_ctor(void*);

Cls1403a9ad0* Cls1403a9ad0::BSScrapArray_ctor_2()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1403a9ad0

// @f4 0x1403a9af0
// BSTArray<BGSTextureSet *,BSScrapArrayAllocator>::BSTArray<BGSTextureSet *,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1403a9b00 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1403a9b00 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1403a9b00* BSTArray_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls1403a9b00* Cls1403a9b00::BSTArray_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1403a9b00

// @f4 0x1403a9b20
// BSTArray<TESGrass *,BSScrapArrayAllocator>::BSTArray<TESGrass *,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1403a9b30 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1403a9b30 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1403a9b30* BSTArray_ctor_2();
};

extern void BSTArrayBase_ctor(void*);

Cls1403a9b30* Cls1403a9b30::BSTArray_ctor_2()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1403a9b30

// @f4 0x1403a9b50
// BSTArray<hkRefPtr<hknpShape const >,BSTArrayHeapAllocator>::BSTArray<hkRefPtr<hknpShape const >,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1403a9b60 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1403a9b60

// @f4 0x1403a9b90
// ConcreteFormFactory<TESObjectLAND,75>::ConcreteFormFactory<TESObjectLAND,75>   tesform.h:206
namespace f4m_1403a9ba0 {
class TESForm;
class TESObjectLAND;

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
ConcreteFormFactory<TESObjectLAND, 75>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(75, this);
}
}   // namespace f4m_1403a9ba0

// @f4 0x1403a9cb0
// BSScrapArray<BGSTextureSet *>::~BSScrapArray<BGSTextureSet *>
namespace f4m_1403a9cc0 {
struct BGSTextureSet;  // BGSTextureSet
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BGSTextureSet*, BSScrapArrayAllocator>
struct BGSTextureSetPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BGSTextureSetPtrArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1403a9cc0

// @f4 0x1403a9ce0
// BSScrapArray<TESGrass *>::~BSScrapArray<TESGrass *>
namespace f4m_1403a9cf0 {
struct TESGrass;  // TESGrass
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<TESGrass*, BSScrapArrayAllocator>
struct TESGrassPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_2();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESGrassPtrArrayScrap::BSScrapArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1403a9cf0

// @f4 0x1403a9d10
// BSTArray<BGSTextureSet *,BSScrapArrayAllocator>::~BSTArray<BGSTextureSet *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1403a9d20 {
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

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1403a9d20

// @f4 0x1403a9d40
// BSTArray<TESGrass *,BSScrapArrayAllocator>::~BSTArray<TESGrass *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1403a9d50 {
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
}   // namespace f4m_1403a9d50

// @f4 0x1403a9d70
// BSTArray<hkRefPtr<hknpShape const >,BSTArrayHeapAllocator>::~BSTArray<hkRefPtr<hknpShape const >,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1403a9d80 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_3(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace f4m_1403a9d80

// @f4 0x1403a9da0
// ConcreteFormFactory<TESObjectLAND,75>::~ConcreteFormFactory<TESObjectLAND,75>   tesform.h:207
namespace f4m_1403a9db0 {
class TESForm;
class TESObjectLAND;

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
ConcreteFormFactory<TESObjectLAND, 75>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(75);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1403a9db0

// @f4 0x1403a9e10
// hkArray<hknpBSMaterial,hkContainerHeapAllocator>::~hkArray<hknpBSMaterial,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1403a9e20 {
// A 24-byte polymorphic array element. Only the virtual destructor participates here: it is
// invoked without deleting (flags 0), so the array clears elements before the block is freed.
// The two pointer members are the element's own payload; the clear loop never touches them.
struct Element {
    virtual ~Element();
    void* owner;   // +0x08
    void* next;    // +0x10
};

// A dynamic array of Element: block pointer at +0x0, element count at +0x8, and a capacity
// word at +0xC whose two high bits are flags (0x80000000 marks the array as holding no block).
struct Container {
    Element* elements; // +0x00
    int size;          // +0x08
    int capacity;      // +0x0C
};

// The global memory manager, laid out as the game stores it until the shared headers define
// its class: the first field points to the dispatch table, whose fifth entry releases a block.
struct MemManager;
struct MemManagerVtbl {
    void (*slot0)(MemManager*);
    void (*slot1)(MemManager*);
    void (*slot2)(MemManager*);
    void (*slot3)(MemManager*);
    void (*Free)(MemManager* self, void* block, unsigned int byteSize); // vtable +0x20
};
struct MemManager {
    MemManagerVtbl* vfptr;
};
extern MemManager hkContainerHeapAllocator_s_alloc;

// Runs each element's destructor from the last one down to the first, releases the element
// block when the capacity word says one was allocated, and resets the array to empty.
void hkArray_dtor(Container* a1) {
    Element* elements = a1->elements;
    for (int i = a1->size - 1; i >= 0; i--) {
        elements[i].~Element();
    }
    int capacity = a1->capacity;
    a1->size = 0;
    if (capacity >= 0) {
        hkContainerHeapAllocator_s_alloc.vfptr->Free(&hkContainerHeapAllocator_s_alloc, a1->elements, (capacity & 0x3FFFFFFF) * 24);
    }
    a1->elements = 0;
    a1->capacity = 0x80000000;
}
}   // namespace f4m_1403a9e20

// @f4 0x1403a9f90
// hknpBSMaterialProperties::operator new   hknpbsmaterial.h:35
namespace f4m_1403a9fa0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpBSMaterialProperties_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_1403a9fa0

// @f4 0x1403a9fd0
// hknpBSMaterialProperties::operator delete   hknpbsmaterial.h:35
namespace f4m_1403a9fe0 {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget_1403a9fe0 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls1403a9fe0 {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hknpBSMaterialProperties_op_delete(uint64_t a2);
};

void Cls1403a9fe0::hknpBSMaterialProperties_op_delete(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    DispatchTarget_1403a9fe0* tgt = *(DispatchTarget_1403a9fe0**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace f4m_1403a9fe0

// @f4 0x1403aa0c0
// ConcreteFormFactory<TESObjectLAND,75>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1403aa0d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectLAND;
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

ConcreteFormFactory<TESObjectLAND, 75>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESObjectLAND, 75>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectLAND, 75>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1403aa0d0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403aa130
// hkRefPtr<hknpShape const >::`scalar deleting destructor'
namespace f4m_1403aa140 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_1403aa140 {
    hkRefPtr_1403aa140& Clear();

    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
hkRefPtr_1403aa140& hkRefPtr_1403aa140::Clear()
{
    if (object)
        object->removeReference();
    object = 0;
    return *this;
}
}   // namespace f4m_1403aa140

// @f4 0x1403aa1a0
// TESObjectLAND::LoadedLandData::`scalar deleting destructor'
namespace f4m_1403aa1b0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESObjectLAND_LoadedLandData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESObjectLAND_LoadedLandData_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESObjectLAND_LoadedLandData_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1403aa1b0

// @f4 0x1403aa200
// TESChildCell::`scalar deleting destructor'
namespace f4m_1403aa210 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c85ec0;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TESChildCell_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c85ec0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1403aa210

// @f4 0x1403aa250
// TESObjectLAND::`scalar deleting destructor'
namespace f4m_1403aa260 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESObjectLAND_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESObjectLAND_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESObjectLAND_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1403aa260

// @f4 0x1403aa2b0
// hknpBSMaterialProperties::`scalar deleting destructor'
namespace f4m_1403aa2c0 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

extern void hknpBSMaterialProperties_dtor(hkReferencedObject* self);

void* hknpBSMaterialProperties_scalar_deleting_destructor(hkReferencedObject* self, unsigned int flags)
{
    hknpBSMaterialProperties_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace f4m_1403aa2c0

// @f4 0x1403aa330
// BSTArray<BGSTextureSet *,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_1403aa340 {
class BSScrapArrayAllocator {
public:
    void* unk0;
    uint64_t* data;
    uint32_t capacity;
};
struct ScrapArray : BSScrapArrayAllocator, BSTArrayBase {
};
static inline uint32_t doAdd(ScrapArray* self, uint32_t cap, uint32_t itemSize) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(self);
    return self->AddUninitialized(functor, cap, itemSize);
}
uint32_t ScrapArrayPushBack(ScrapArray* self, uint64_t* value) {
    uint32_t index = doAdd(self, self->capacity, 8);
    uint64_t* dest = self->data + index;
    if (dest) *dest = *value;
    return index;
}
}   // namespace f4m_1403aa340

// @f4 0x1403aa390
// BSTArray<BGSTextureSet *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1403aa3a0 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_Add(ScrapArray* array, void** element)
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
}   // namespace f4m_1403aa3a0

// @f4 0x1403aa3f0
// BSTArray<TESGrass *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1403aa400 {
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
}   // namespace f4m_1403aa400

// @f4 0x1403aa450
// BSTArray<BGSTextureSet *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1403aa460 {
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
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_1403aa460

// @f4 0x1403aa490
// BSTArray<TESGrass *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1403aa4a0 {
struct TESGrass;  // TESGrass
class ScrapHeap;

// BSTArray<TESGrass*, BSScrapArrayAllocator>
struct TESGrassPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESGrassPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESGrass*));
}
}   // namespace f4m_1403aa4a0

// @f4 0x1403aa4d0
// BSTArray<BGSTextureSet *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1403aa4e0 {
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
}   // namespace f4m_1403aa4e0

// @f4 0x1403aa500
// BSTArray<TESGrass *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1403aa510 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_3(bool enable);
};

void NiCamera::BSTArray_Clear_3(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1403aa510

// @f4 0x1403aa530
// BSTArray<hkRefPtr<hknpShape const >,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1403aa540 {
// Base of Havok's reference-counted objects: the low half of the counter word is the reference count, the high half
// the memory size, and objects whose size is zero are not counted.  src: Havok SDK naming
class hkReferencedObject {
public:
    virtual ~hkReferencedObject() throw();
    virtual void unknown1() throw();
    virtual void unknown2() throw();
    virtual void deleteThisReferencedObject() throw();

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void addReference() throw()
    {
        if (getMemorySizeAndFlags() != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (oldValue & 0xFFFF0000) | ((oldValue + 1) & 0xFFFF);
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                                        newValue, oldValue)) != oldValue);
        }
    }

    void removeReference() throw()
    {
        if (getMemorySizeAndFlags() != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (oldValue & 0xFFFF0000) | ((oldValue - 1) & 0xFFFF);
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                                        newValue, oldValue)) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// Counted pointer to a Havok object.  src: Havok SDK naming
template <class T>
class hkRefPtr {
public:
    hkRefPtr() throw() : m_pntr(0) {}

    __forceinline hkRefPtr& operator=(const hkRefPtr& other)
    {
        T* pntr = other.m_pntr;
        if (pntr) {
            pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = pntr;
        return *this;
    }

    T* m_pntr;
};

// An array of counted Havok pointers.
struct HavokPointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_Clear(bool deallocate) throw();
};

// Lets go of every object in the array and empties it, giving the memory back when asked to.
void HavokPointerArray::BSTArray_Clear(bool deallocate) throw()
{
    if (data) {
        hkRefPtr<hkReferencedObject>* items = static_cast<hkRefPtr<hkReferencedObject>*>(data);
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i] = hkRefPtr<hkReferencedObject>();
        }
        if (deallocate) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1403aa540

// @f4 0x1403aa5e0
// ConcreteFormFactory<TESObjectLAND,75>::Create   tesform.h:210
namespace f4m_1403aa5f0 {
struct TESObjectLAND;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
TESObjectLAND* TESObjectLAND_ctor(void* storage);

struct LandFormFactory
{
    TESObjectLAND* ConcreteFormFactory_Create();
};

TESObjectLAND* LandFormFactory::ConcreteFormFactory_Create()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = MemoryManager_Allocate(&DAT_1438cc980, 0x48, 0, false);
    return storage ? TESObjectLAND_ctor(storage) : 0;
}
}   // namespace f4m_1403aa5f0

// @f4 0x1403aa650
// BSTArray<hkRefPtr<hknpShape const >,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1403aa660 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkArray of hkRefPtr<T>: only its data pointer is used here.  src: reasoned
struct hkRefPtrArray_1403aa660 {
    hkReferencedObject** data;
};

// src: reasoned name (drops the references of count pointers from start and clears them)
void ClearReferences_1403aa660(hkRefPtrArray_1403aa660* array, unsigned int start, unsigned int count)
{
    hkReferencedObject** pointers = array->data + start;
    for (unsigned int i = 0; i < count; i++) {
        if (pointers[i])
            pointers[i]->removeReference();
        pointers[i] = 0;
    }
}
}   // namespace f4m_1403aa660

// @f4 0x1403aa750
// ConcreteFormFactory<TESObjectLAND,75>::GetFormID   tesform.h:219
namespace f4m_1403aa760 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectLAND factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectLANDFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x4b);
}
}   // namespace f4m_1403aa760

// @f4 0x1403aa760
// ConcreteFormFactory<TESObjectLAND,75>::GetFormName   tesform.h:215
namespace f4m_1403aa770 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1403aa770

// @f4 0x1403aa770
// BSSimpleList<TESGrass *>::GetItem   bssimplelist.inl:80
namespace f4m_1403aa780 {
// Returns the object itself.
void* BSSimpleList_GetItem(void* self) { return self; }
}   // namespace f4m_1403aa780

// @f4 0x1403aa780
// TESObjectCELL::GetLandNode   tesobjectcell.h:1290
namespace f4m_1403aa790 {
extern "C" void* TESObjectCELL_Get3D(void* self);

struct Mid_1403aa790 {
    uint8_t unk00[0x10];
    void* unk10;
};

struct Top_1403aa790 {
    uint8_t unk00[0x128];
    void* unk128;
    uint8_t unk130[2];
    uint16_t unk132;
};

extern "C" void* TESObjectCELL_GetLandNode(void* self, uint32_t index)
{
    Top_1403aa790* p = static_cast<Top_1403aa790*>(TESObjectCELL_Get3D(self));
    if (p != nullptr && static_cast<uint16_t>(2) < p->unk132) {
        Mid_1403aa790* m = static_cast<Mid_1403aa790*>(p->unk128);
        void* q = m->unk10;
        if (q != nullptr) {
            void** table = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(q) + 0x128);
            return table[index];
        }
    }
    return nullptr;
}
}   // namespace f4m_1403aa790

// @f4 0x1403aa800
// TESObjectLAND::GetSaveParentCell   tesland.h:432
namespace f4m_1403aa810 {
class TESObjectCELL;

// The child-cell interface is a secondary base of the land record.

class LandChildCell
{
public:
    TESObjectCELL* TESObjectLAND_GetSaveParentCell() const;

private:
    const void* childCellVtable;
    uint32_t landFlags;
    TESObjectCELL* parentCell;
};

TESObjectCELL* LandChildCell::TESObjectLAND_GetSaveParentCell() const
{
    return parentCell;
}
}   // namespace f4m_1403aa810

// @f4 0x1403aa810
// TESLandTexture::GetTextureSet   teslandtexture.h:85
namespace f4m_1403aa820 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* TESLandTexture_GetTextureSet(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1403aa820

// @f4 0x1403aa820
// TESGrass::GetWaveOffsetRange   tesgrass.h:171
namespace f4m_1403aa830 {
extern float DAT_1436e35e8;

float TESGrass_GetWaveOffsetRange()
{
    return DAT_1436e35e8;
}
}   // namespace f4m_1403aa830

// @f4 0x1403aa830
// BGSTerrainNode::GetX   bgsterrainnode.h:147
namespace f4m_1403aa840 {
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
    uint16_t unk48;
};

unsigned int BGSTerrainNode_GetX(UnkObject* self) {
    return self->unk48;
}
}   // namespace f4m_1403aa840

// @f4 0x1403aa840
// BGSTerrainNode::GetY   bgsterrainnode.h:148
namespace f4m_1403aa850 {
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
    uint16_t unk48;
    uint16_t unk4A;
};

unsigned int BGSTerrainNode_GetY(UnkObject* self) {
    return self->unk4A;
}
}   // namespace f4m_1403aa850

// @f4 0x1403aa850
// TESObjectCELL::HasReferences   tesobjectcell.h:855
namespace f4m_1403aa860 {
// TESObjectCELL_HasReferences: whether the 32-bit value at +0x80 is not zero.
// src: reasoned (name unknown)
struct Object_1403aa860 {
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
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint32_t value;  // 80

    bool TESObjectCELL_HasReferences();
};

bool Object_1403aa860::TESObjectCELL_HasReferences()
{
    return value != 0;
}
}   // namespace f4m_1403aa860

// @f4 0x1403aa860
// BSSimpleList<TESGrass *>::IsEmpty   bssimplelist.inl:46
namespace f4m_1403aa870 {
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
}   // namespace f4m_1403aa870

// @f4 0x1403aa880
// TESObjectCELL::IsNodeCulled   tesobjectcell.h:1327
namespace f4m_1403aa890 {
extern uint32_t TESObjectCELL_iNodeCullFlags; // a global flag word

// Reasoned: tests one bit of the global flag word.
bool TESObjectCELL_IsNodeCulled(uint32_t bit)
{
    return ((TESObjectCELL_iNodeCullFlags & (1 << bit)) != 0) ? true : false;
}
}   // namespace f4m_1403aa890

// @f4 0x1403aa890
// BSMultiBoundAABB::QCenter   bsmultiboundaabb.h:57
namespace f4m_1403aa8a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* BSMultiBoundAABB_QCenter(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_1403aa8a0

// @f4 0x1403aa8a0
// BSMultiBoundAABB::QHalfExtents   bsmultiboundaabb.h:60
namespace f4m_1403aa8b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* BSMultiBoundAABB_QHalfExtents(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_1403aa8b0

// @f4 0x1403aa8b0
// NiPointer<BGSQueuedGrassModelHandles>::Release   nismartpointer.h:82
namespace f4m_1403aa8c0 {
class SharedReferencedObject {
public:
  virtual ~SharedReferencedObject();
};
// src: reasoned — releases an intrusive reference and deletes the last owner.
void ReleaseSharedObjectReference(void *context,
                                  SharedReferencedObject *object) {
  (void)context;
  if (object && _InterlockedDecrement(reinterpret_cast<long *>(
                    reinterpret_cast<uint8_t *>(object) + 0x30)) == 0) {
    delete object;
  }
}
}   // namespace f4m_1403aa8c0

// @f4 0x1403aa8d0
// NiPointer<NiAlphaProperty>::Release   nismartpointer.h:82
namespace f4m_1403aa8e0 {
// NiPointer_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_1403aa8e0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_1403aa8e0 {
    uint64_t unk00;  // 00

    void NiPointer_Release(Inner_1403aa8e0* a_object);
};

void Object_1403aa8e0::NiPointer_Release(Inner_1403aa8e0* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_1403aa8e0

// @f4 0x1403aa8f0
// NiBound::SetCenterAndRadius   nibound.inl:58
namespace f4m_1403aa900 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	float fc;
};



void NiBound_SetCenterAndRadius(Object* apThis, Arg1* apArg1, float afArg2)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = apArg1->u4;
	unsigned int v0 = apArg1->u8;
	apThis->u8 = v0;
	apThis->fc = afArg2;
}
}   // namespace f4m_1403aa900

// @f4 0x1403aa910
// BSGeometry::SetProperty   bsgeometry.h:135
namespace f4m_1403aa920 {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x138.  src: reasoned name
struct Holder {
    char unknown000[0x138];
    RefObject* object;

    void BSGeometry_SetProperty(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::BSGeometry_SetProperty(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_1403aa920

// @f4 0x1403aa950
// TESLandTexture::SetTextureSet   teslandtexture.h:87
namespace f4m_1403aa960 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void TESLandTexture_SetTextureSet(UnkObject* self, void* value) {
    self->unk20 = value;
}
}   // namespace f4m_1403aa960

// @f4 0x1403aa960
// NiPoint2::SqrLength   nipoint2.inl:143
namespace f4m_1403aa970 {
struct Vector2
{
    float x;
    float y;
};

float NiPoint2_SqrLength(const Vector2* vector)
{
    return vector->x * vector->x + vector->y * vector->y;
}
}   // namespace f4m_1403aa970

// @f4 0x1403aa980
// DirectX::PackedVector::XMConvertFloatToHalf   directxpackedvector.inl:103
namespace f4m_1403aa990 {
// Converts a 32-bit float to a 16-bit half-precision value.
uint16_t DirectX_PackedVector_XMConvertFloatToHalf(float Value)
{
    union {
        float f;
        uint32_t i;
    } u;
    u.f = Value;
    uint32_t IValue = u.i;

    uint32_t Sign = (IValue & 0x80000000U) >> 16U;
    IValue &= 0x7FFFFFFFU;

    uint32_t Result;
    if (IValue > 0x47FFEFFFU) {
        Result = 0x7FFFU;
    } else {
        if (IValue < 0x38800000U) {
            uint32_t Shift = 113U - (IValue >> 23U);
            IValue = (0x800000U | (IValue & 0x7FFFFFU)) >> Shift;
        } else {
            IValue += 0xC8000000U;
        }
        Result = ((IValue + 0x0FFFU + ((IValue >> 13U) & 1U)) >> 13U) & 0x7FFFU;
    }
    return (uint16_t)(Result | Sign);
}
}   // namespace f4m_1403aa990

// @f4 0x1403aaa00
// hkArrayBase<hknpBSMaterial>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1403aaa10 {
class hkMemoryAllocator_1403aaa10
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void bufFree(void* p, int numBytes);     // 0x20
};

class Element_1403aaa10
{
public:
    virtual ~Element_1403aaa10();
    char pad08[0x10];
};

struct Array_1403aaa10
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    Element_1403aaa10* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayBase_clearAndDeallocate(Array_1403aaa10* self, hkMemoryAllocator_1403aaa10* alloc)
{
    Element_1403aaa10* base = self->m_data;
    for (int i = self->m_size - 1; i >= 0; --i)
        base[i].~Element_1403aaa10();
    self->m_size = 0;
    if ((self->m_capacityAndFlags & Array_1403aaa10::DONT_DEALLOCATE_FLAG) == 0)
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & Array_1403aaa10::CAPACITY_MASK) * sizeof(Element_1403aaa10));
    self->m_data = 0;
    self->m_capacityAndFlags = Array_1403aaa10::DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1403aaa10

// @f4 0x1403aaab0
// hkArrayBase<hknpBSMaterial>::clear   hkarray.inl:90
namespace f4m_1403aaac0 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Destroys the elements.
    // src: PC_PDB_2019 0x1403aaac0
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x1403aaac0
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hknpBSMaterial
{
public:
    virtual ~hknpBSMaterial();

    uint64_t unk08;
    uint64_t unk10;
};

template void hkArrayBase<hknpBSMaterial>::clear();
}   // namespace f4m_1403aaac0

// @f4 0x1403aab20
// hkArray<hknpBSMaterial,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1403aab30 {
// hkArray_clearAndDeallocate: empties a Havok array of 24-byte objects with a virtual destructor and frees its buffer (the SDK's
// hkArray::clearAndDeallocate): each element is destroyed from the last to the first, the size becomes 0, the buffer
// goes back to the container heap allocator (hkContainerHeapAllocator_s_alloc) unless the array does not own it, and the array is left
// without storage. Written after the Havok 2014.1.0 SDK headers (hkArray.h/.inl, hkArrayUtil.h/.inl,
// hkMemoryAllocator.h, hkContainerAllocators.h), whose HK_FORCE_INLINE is __forceinline on this compiler; private
// stand-ins of those classes until include/ has them. The element type is a private stand-in.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the container heap allocator (hkContainerHeapAllocator::s_alloc)

// src: Havok 2014.1.0 SDK, Common/Base/Container/hkContainerAllocators.h
struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = (int)0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    __forceinline void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            int numBytes = getCapacity() * sizeof(T);
            alloc.bufFree(m_data, numBytes);
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    // The SDK's clearAndDeallocate.
    void hkArray_clearAndDeallocate() { hkArrayBase<T>::_clearAndDeallocate(AllocatorType().get(this)); }
};

class Element
{
public:
    virtual ~Element();

    uint8_t unknown008[0x10];
};

template void hkArray<Element>::hkArray_clearAndDeallocate();
}   // namespace f4m_1403aab30

// @f4 0x1429cb5a0
// `dynamic initializer for 'TESObjectLAND::sDefaultLandDiffuseTexture''   tesland.cpp:546
namespace f4m_1429cb5b0 {
// dynamic initializer for 'TESObjectLAND::sDefaultLandDiffuseTexture'  // src: PDB 1.10.155

extern unsigned tls_index;                        // _tls_index
extern unsigned __int64 SettingT_pCollection;                // INISettingCollection instance
extern unsigned char TESObjectLAND_sDefaultLandDiffuseTexture[];                 // sDefaultLandDiffuseTexture setting
extern "C" __declspec(thread) int etMemContextS;      // dynamic-initialization guard

void SettingT_InitCollection();                    // initialize the INI settings collection
__int64 atexit_f(__int64);          // register an atexit callback
void destroy_sDefaultLandDiffuseTexture();                    // atexit destructor for the setting

typedef void (*AddSettingFn)(void* collection, void* setting);

__int64 init_sDefaultLandDiffuseTexture()
{
    int savedGuard = etMemContextS;
    etMemContextS = 99;

    SettingT_InitCollection();

    void* collection = (void*)SettingT_pCollection;
    AddSettingFn* vtable = *(AddSettingFn**)collection;
    vtable[1](collection, TESObjectLAND_sDefaultLandDiffuseTexture);

    etMemContextS = savedGuard;

    return atexit_f((__int64)destroy_sDefaultLandDiffuseTexture);
}
}   // namespace f4m_1429cb5b0

// @f4 0x1429cb600
// `dynamic initializer for 'TESObjectLAND::sDefaultLandNormalTexture''   tesland.cpp:547
namespace f4m_1429cb610 {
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
extern Setting TESObjectLAND_sDefaultLandNormalTexture;   // INISetting "sDefaultLandNormalTexture:Landscape"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_sDefaultLandNormalTexture();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sDefaultLandNormalTexture:Landscape": registers it with the INISettingCollection.
// src: STRING "sDefaultLandNormalTexture:Landscape" (the key of the setting at TESObjectLAND_sDefaultLandNormalTexture)
void InitINISetting_sDefaultLandNormalTexture_Landscape()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&TESObjectLAND_sDefaultLandNormalTexture);
    etMemContextS = uiSaved;
    atexit_f(destroy_sDefaultLandNormalTexture);
}
}   // namespace f4m_1429cb610

// @f4 0x1429cb660
// `dynamic initializer for 'TESObjectLAND::sDefaultLandSpecularTexture''   tesland.cpp:548
namespace f4m_1429cb670 {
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
extern Setting TESObjectLAND_sDefaultLandSpecularTexture;   // INISetting "sDefaultLandSpecularTexture:Landscape"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_sDefaultLandSpecularTexture();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sDefaultLandSpecularTexture:Landscape": registers it with the INISettingCollection.
// src: STRING "sDefaultLandSpecularTexture:Landscape" (the key of the setting at TESObjectLAND_sDefaultLandSpecularTexture)
void InitINISetting_sDefaultLandSpecularTexture_Landscape()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&TESObjectLAND_sDefaultLandSpecularTexture);
    etMemContextS = uiSaved;
    atexit_f(destroy_sDefaultLandSpecularTexture);
}
}   // namespace f4m_1429cb670

// @f4 0x1429cb6c0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429cb6d0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429cb6d0

// @f4 0x1429cb6d0
// `anonymous namespace'::`dynamic initializer for 'LoadedLandDataCacheLock''   tesland.cpp:5763
namespace f4m_1429cb6e0 {
extern int DAT_1459d6b9c;

void init_LoadedLandDataCacheLock()
{
    DAT_1459d6b9c = 0;
}
}   // namespace f4m_1429cb6e0

// @f4 0x1429cb800
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429cb810 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429cb810

// @f4 0x1429cbe10
// `anonymous namespace'::`dynamic initializer for 'sLandFactory''   tesland.cpp:123
namespace f4m_1429cbe20 {
extern unsigned char sLandFactory_f[];
void IFormFactory_RegisterFormFactory(unsigned char, void*);
void atexit_f(void (*)());
void destroy_sLandFactory();

void init_sLandFactory()
{
    IFormFactory_RegisterFormFactory(0x4b, sLandFactory_f);
    atexit_f(destroy_sLandFactory);
}
}   // namespace f4m_1429cbe20

// @f4 0x1429cbe40
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429cbe50 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1459d6bb4;
extern "C" float DAT_1459d6bb8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1459d6bb4 = v;
    DAT_1459d6bb8 = v;
}
}   // namespace f4m_1429cbe50

// @f4 0x1429cbe70
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429cbe80 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1459d6ba4;
extern "C" float DAT_1459d6ba8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1459d6ba4 = v;
    DAT_1459d6ba8 = v;
}
}   // namespace f4m_1429cbe80

// @f4 0x142b689d0
// `dynamic atexit destructor for 'TESObjectLAND::sDefaultLandDiffuseTexture''
namespace f4m_142b689e0 {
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

// The INI setting "sDefaultLandDiffuseTexture:Landscape".
extern SettingT<INISettingCollection> TESObjectLAND_sDefaultLandDiffuseTexture;

// Exit-time destructor of the INI setting "sDefaultLandDiffuseTexture:Landscape".  src: STRING "sDefaultLandDiffuseTexture:Landscape" (the setting's key)
void DestroyINISetting_sDefaultLandDiffuseTexture_Landscape()
{
    TESObjectLAND_sDefaultLandDiffuseTexture.~SettingT();
}
}   // namespace f4m_142b689e0

// @f4 0x142b68a10
// `dynamic atexit destructor for 'TESObjectLAND::sDefaultLandNormalTexture''
namespace f4m_142b68a20 {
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

// The INI setting "sDefaultLandNormalTexture:Landscape".
extern SettingT<INISettingCollection> TESObjectLAND_sDefaultLandNormalTexture;

// Exit-time destructor of the INI setting "sDefaultLandNormalTexture:Landscape".  src: STRING "sDefaultLandNormalTexture:Landscape" (the setting's key)
void DestroyINISetting_sDefaultLandNormalTexture_Landscape()
{
    TESObjectLAND_sDefaultLandNormalTexture.~SettingT();
}
}   // namespace f4m_142b68a20

// @f4 0x142b68a50
// `dynamic atexit destructor for 'TESObjectLAND::sDefaultLandSpecularTexture''
namespace f4m_142b68a60 {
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

// The INI setting "sDefaultLandSpecularTexture:Landscape".
extern SettingT<INISettingCollection> TESObjectLAND_sDefaultLandSpecularTexture;

// Exit-time destructor of the INI setting "sDefaultLandSpecularTexture:Landscape".  src: STRING "sDefaultLandSpecularTexture:Landscape" (the setting's key)
void DestroyINISetting_sDefaultLandSpecularTexture_Landscape()
{
    TESObjectLAND_sDefaultLandSpecularTexture.~SettingT();
}
}   // namespace f4m_142b68a60
