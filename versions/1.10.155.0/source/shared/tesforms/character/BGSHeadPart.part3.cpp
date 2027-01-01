#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BaseFormComponent.h"
#include <string.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x140565ff0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140566000 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140566000

// @f4 0x140566040
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140566050 {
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
}   // namespace f4m_140566050

// @f4 0x140566180
// BGSHeadPart::~BGSHeadPart   bgsheadpart.cpp:49
namespace f4m_140566190 {
// The BGSHeadPart vtables and the BaseFormComponent vtable.  src: RTTI
extern "C" uint8_t DAT_142cb4858[];
extern "C" uint8_t DAT_142cb4ab8[];
extern "C" uint8_t DAT_142cb4b08[];
extern "C" uint8_t DAT_142c4bf38[];

extern "C" void BGSHeadPart_ClearData(void* self);
extern "C" void BSFixedString_dtor(void* string);
extern "C" void TESCondition_dtor(void* object);
extern "C" void TESModel_dtor(void* model);
extern "C" void BSTArrayBase_dtor(void* size);
extern "C" void BSTArrayHeapAllocator_dtor(void* allocator);
extern "C" void BGSModelMaterialSwap_dtor(void* swap);
extern "C" void BSFixedStringCS_dtor(void* fullName);
extern "C" void TESForm_dtor(void* self);

// One TESModel subobject.  src: reasoned name
struct TESModel
{
    uint8_t m_auBytes[0x30];
};

// A BGSHeadPart object.  src: RTTI (??_7BGSHeadPart@@6B@)
struct BGSHeadPart
{
    void* m_pVtable;                       // 0x000
    uint8_t m_auGap008[0x18];              // 0x008
    void* m_pFullNameVtable;               // 0x020
    uint8_t m_auGap028[8];                 // 0x028
    void* m_pSwapVtable;                   // 0x030
    uint8_t m_auGap038[0x40];              // 0x038
    BSTArrayHeapAllocator m_kAllocator;    // 0x078
    uint32_t m_uSize;                      // 0x088
    uint8_t m_auGap08c[4];                 // 0x08c
    uint64_t m_uField90;                   // 0x090
    TESModel m_kModel;                     // 0x098
    TESModel m_akModels[3];                // 0x0c8
    uint8_t m_auGap158[0x10];              // 0x158
    void* m_pField168;                     // 0x168
    uint8_t m_kName[8];                    // 0x170
};

// src: reasoned name — destroys a head part and its model subobjects.
void BGSHeadPart_dtor(BGSHeadPart* self)
{
    self->m_pVtable = DAT_142cb4858;
    self->m_pFullNameVtable = DAT_142cb4ab8;
    self->m_pSwapVtable = DAT_142cb4b08;

    BGSHeadPart_ClearData(self);
    BSFixedString_dtor(&self->m_kName);
    TESCondition_dtor(&self->m_pField168);

    TESModel* model = &self->m_akModels[3];
    for (int i = 2; i >= 0; --i)
    {
        --model;
        TESModel_dtor(model);
    }
    TESModel_dtor(&self->m_kModel);

    uint32_t* count = &self->m_uSize;
    if (self->m_kAllocator.data)
    {
        self->m_kAllocator.Deallocate();
        *count = 0;
    }
    BSTArrayBase_dtor(count);
    BSTArrayHeapAllocator_dtor(&self->m_kAllocator);

    BGSModelMaterialSwap_dtor(&self->m_pSwapVtable);
    BSFixedStringCS_dtor((uint8_t*)self + 0x28);

    self->m_pFullNameVtable = DAT_142c4bf38;
    return TESForm_dtor(self);
}
}   // namespace f4m_140566190

// @f4 0x140566270
// BGSHeadPart::InitializeData   bgsheadpart.cpp:56
namespace f4m_140566280 {
struct Cls_140566280 {
    uint8_t unk00[0x70];
    uint8_t unk70;
    uint32_t unk74;
    uint8_t unk78[0x18];
    void* unk90;
    uint8_t unk98[0xc0];
    void* unk158;
    void* unk160;
};

extern "C" void BGSHeadPart_InitializeData(Cls_140566280* self)
{
    self->unk70 = 0;
    self->unk74 = 0;
    self->unk90 = nullptr;
    self->unk158 = nullptr;
    self->unk160 = nullptr;
    void** vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(self) + 0x98);
    reinterpret_cast<void(*)(void*)>(vtbl[2])(reinterpret_cast<uint8_t*>(self) + 0x98);
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0xc8;
    uint8_t* rdi = rbx;
    uint64_t count = 3;
    do {
        void** v = *reinterpret_cast<void***>(rbx);
        reinterpret_cast<void(*)(void*)>(v[2])(rdi);
        rdi += 0x30;
        rbx += 0x30;
    } while (--count);
}
}   // namespace f4m_140566280

// @f4 0x1405662f0
// BGSHeadPart::ClearData   bgsheadpart.cpp:70
namespace f4m_140566300 {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual unsigned int GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
};
class TESForm : public BaseFormComponent {
public:
    unsigned char formState[24];
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent*,TESForm*);
    virtual void CopyComponent(BaseFormComponent*);
    virtual void InitializeData();
    virtual void ClearData();
};
namespace BSResource { struct ID; }
class TESModel : public BaseFormComponent {
public:
    BSFixedString cModel;
    BSResource::ID* pTexturesA;
    BSResource::ID* pMaterialsA;
    unsigned int* pAddonsA;
    unsigned char uiNumTextures,uiNumTexturesSRGB,uiNumAddons,NumMaterials,cFlags;
    virtual void ClearDataComponent();
};
class TESModelTri : public TESModel {};
class TESCondition { public: void* head; void ClearAllConditionItems(); };
template<class T,class A=BSTArrayHeapAllocator> class BSTArray : public A,public BSTArrayBase {
public:
    void Clear() { if(this->data) { this->Deallocate(); this->size=0; } }
};
class BGSHeadPart : public TESForm {
public:
    unsigned char fullNameAndBaseModel[80];
    char cFlags;
    int eType;
    BSTArray<BGSHeadPart*> ExtraParts;
    class BGSTextureSet* pTextureSet;
    TESModel ChargenModel;
    TESModelTri MorphsA[3];
    class BGSColorForm* pColorForm;
    class BGSListForm* pValidRaces;
    TESCondition ChargenConditions;
    BSFixedString cFormEditorID;
    virtual void ClearData();
};
// src: PC_PDB_2019 0x140566300
void BGSHeadPart::ClearData() {
    ExtraParts.Clear();
    ChargenModel.ClearDataComponent();
    for(unsigned int index=0;index<3;++index) MorphsA[index].ClearDataComponent();
    pTextureSet=0;
    ChargenConditions.ClearAllConditionItems();
}
}   // namespace f4m_140566300

// @f4 0x1405668b0
// BGSHeadPart::InitItemImpl   bgsheadpart.cpp:179
namespace f4m_1405668c0 {
class TESFile;

// TESForm (flag-only header): the members used here, names from the shared map and the PDB layout
class TESForm : public BaseFormComponent
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t auiFormID);             // 0x140152c90
    TESFile* GetFile(int32_t aiIndex);                                   // 0x140153690
    static void AddCompileIndex(uint32_t& auiFormID, TESFile* apFile);   // 0x1401549f0
    void SetInitialized(bool abInitialized);                             // 0x140153d70

    // src: reasoned name (form flag 0x8)
    bool IsInitialized() const { return (iFormFlags >> 3) & 1; }

    void* pSourceFiles;         // 0x08 (TESFileContainer)
    uint32_t iFormFlags;        // 0x10
    uint32_t iFormID;           // 0x14
    uint8_t pad18[0x20 - 0x18];
};

class TESFullName : public BaseFormComponent
{
public:
    BSFixedString strFullName;   // 0x08
};

class TESModel : public BaseFormComponent
{
public:
    virtual const char* GetModel();                 // slot 7 (+0x38), src: reasoned name (unnamed in the map)
    virtual void SetModel(const char* apModel);     // slot 8 (+0x40)

    BSFixedString cModel;   // 0x08
    uint8_t pad10[0x30 - 0x10];
};

class BGSModelMaterialSwap : public TESModel
{
public:
    uint8_t pad30[0x40 - 0x30];
};

class TESModelTri : public TESModel
{
};

class BGSTextureSet : public TESForm
{
};

class BGSColorForm : public TESForm
{
};

class BGSListForm : public TESForm
{
};

class TESCondition
{
public:
    void InitItem(TESForm* apForm);   // 0x14072aae0

    void* pHead;
};

class TESNPC
{
public:
    static void GetChargenModelName(char* apBuffer, uint32_t auiSize, const char* apModel, bool abFemale);   // 0x1405b31a0
};

// src: symbol map (BSTArrayIterator<T>, the iterator BSTArray<T>::RemoveAt takes and returns)
template <class T>
class BSTArrayIterator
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

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    // the map's Clear(bool) and its private DestructItems (no-ops for a pointer array)
    void Clear(bool abFreeMemory = true)
    {
        if (data) {
            DestructItems(0, size);
            if (abFreeMemory)
                Deallocate();
            size = 0;
        }
    }
    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(data));
        if (size == 1)
            Clear(false);
        else {
            MoveItems(data, uiIndex, uiIndex + 1, size - uiIndex - 1, sizeof(T));
            --size;
        }
        return iterator(*this, uiIndex);
    }

private:
    void DestructItems(uint32_t auiStart, uint32_t auiCount)
    {
        T* pItems = static_cast<T*>(data) + auiStart;
        for (uint32_t i = 0; i < auiCount; ++i)
            pItems[i].~T();
    }
};

class BGSHeadPart : public TESForm, public TESFullName, public BGSModelMaterialSwap
{
public:
    enum HeadPartType
    {
    };

    virtual void InitItemImpl();

    // src: reasoned name (flag 0x2 marks a male-only part, 0x4 a female-only one)
    bool CanBeFemale() const { return !(cFlags & 2); }
    // src: reasoned name
    bool CanBeMale() const { return !(cFlags & 4); }
    bool IsExtraPart() const { return (cFlags & 8) != 0; }
    // src: reasoned name (an extra part must suit the sexes this part allows)
    bool IsValidExtraPart(const BGSHeadPart* part) const
    {
        if (!CanBeMale()) {
            if (part->CanBeFemale())
                return true;
        } else if (CanBeFemale() || part->CanBeMale()) {
            return true;
        }
        return false;
    }

    char cFlags;                            // 70
    HeadPartType eType;                     // 74
    BSTArray<BGSHeadPart*> ExtraParts;      // 78
    BGSTextureSet* pTextureSet;             // 90
    TESModel ChargenModel;                  // 98
    TESModelTri MorphsA[3];                 // c8
    BGSColorForm* pColorForm;               // 158
    BGSListForm* pValidRaces;               // 160
    TESCondition ChargenConditions;         // 168
    BSFixedString cFormEditorID;            // 170
};

// src: PC_PDB_2019 0x1405668c0
void BGSHeadPart::InitItemImpl()
{
    if (IsInitialized())
        return;
    uint32_t uitempInt = 0;
    BSTArray<BGSHeadPart*>::iterator it = ExtraParts.begin();
    while (it != ExtraParts.end()) {
        uitempInt = (uint32_t)(uintptr_t)*it;
        AddCompileIndex(uitempInt, GetFile(-1));
        BGSHeadPart* part = dynamic_cast<BGSHeadPart*>(GetFormByNumericID(uitempInt));
        if (!part) {
            it = ExtraParts.RemoveAt(it);
        } else if (part->IsExtraPart() && IsValidExtraPart(part)) {
            *it = part;
            ++it;
        } else {
            it = ExtraParts.RemoveAt(it);
        }
    }
    if (cModel.QLength()) {
        char cchargenModelBuf[0x104];
        memset(cchargenModelBuf, 0, sizeof(cchargenModelBuf));
        TESNPC::GetChargenModelName(cchargenModelBuf, sizeof(cchargenModelBuf), GetModel(), false);
        ChargenModel.SetModel(cchargenModelBuf);
    }
    uitempInt = (uint32_t)(uintptr_t)pTextureSet;
    if (uitempInt) {
        AddCompileIndex(uitempInt, GetFile(-1));
        pTextureSet = dynamic_cast<BGSTextureSet*>(GetFormByNumericID(uitempInt));
    }
    uitempInt = (uint32_t)(uintptr_t)pColorForm;
    if (uitempInt) {
        AddCompileIndex(uitempInt, GetFile(-1));
        pColorForm = dynamic_cast<BGSColorForm*>(GetFormByNumericID(uitempInt));
    }
    uitempInt = (uint32_t)(uintptr_t)pValidRaces;
    if (uitempInt) {
        AddCompileIndex(uitempInt, GetFile(-1));
        pValidRaces = dynamic_cast<BGSListForm*>(GetFormByNumericID(uitempInt));
    }
    ChargenConditions.InitItem(this);
    SetInitialized(true);
}
}   // namespace f4m_1405668c0

// @f4 0x140566bb0
// BGSHeadPart::IsPlayable   bgsheadpart.cpp:277
namespace f4m_140566bc0 {
struct Record_140566bc0
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    unsigned char unk24;
    unsigned char unk25;
    unsigned char unk26;
    unsigned char unk27;
    unsigned char unk28;
    unsigned char unk29;
    unsigned char unk2a;
    unsigned char unk2b;
    unsigned char unk2c;
    unsigned char unk2d;
    unsigned char unk2e;
    unsigned char unk2f;
    unsigned char unk30;
    unsigned char unk31;
    unsigned char unk32;
    unsigned char unk33;
    unsigned char unk34;
    unsigned char unk35;
    unsigned char unk36;
    unsigned char unk37;
    unsigned char unk38;
    unsigned char unk39;
    unsigned char unk3a;
    unsigned char unk3b;
    unsigned char unk3c;
    unsigned char unk3d;
    unsigned char unk3e;
    unsigned char unk3f;
    unsigned char unk40;
    unsigned char unk41;
    unsigned char unk42;
    unsigned char unk43;
    unsigned char unk44;
    unsigned char unk45;
    unsigned char unk46;
    unsigned char unk47;
    unsigned char unk48;
    unsigned char unk49;
    unsigned char unk4a;
    unsigned char unk4b;
    unsigned char unk4c;
    unsigned char unk4d;
    unsigned char unk4e;
    unsigned char unk4f;
    unsigned char unk50;
    unsigned char unk51;
    unsigned char unk52;
    unsigned char unk53;
    unsigned char unk54;
    unsigned char unk55;
    unsigned char unk56;
    unsigned char unk57;
    unsigned char unk58;
    unsigned char unk59;
    unsigned char unk5a;
    unsigned char unk5b;
    unsigned char unk5c;
    unsigned char unk5d;
    unsigned char unk5e;
    unsigned char unk5f;
    unsigned char unk60;
    unsigned char unk61;
    unsigned char unk62;
    unsigned char unk63;
    unsigned char unk64;
    unsigned char unk65;
    unsigned char unk66;
    unsigned char unk67;
    unsigned char unk68;
    unsigned char unk69;
    unsigned char unk6a;
    unsigned char unk6b;
    unsigned char unk6c;
    unsigned char unk6d;
    unsigned char unk6e;
    unsigned char unk6f;
    bool flag : 1;
};
bool BGSHeadPart_IsPlayable(const Record_140566bc0* record)
{
    return record->flag;
}
}   // namespace f4m_140566bc0

// @f4 0x140566bc0
// BGSHeadPart::SetPlayable   bgsheadpart.cpp:284
namespace f4m_140566bd0 {
// Reasoned: sets or clears flag 1 of the byte at 0x70.
struct FUN_140566bd0_Object
{
    void BGSHeadPart_SetPlayable(bool on);

    uint8_t unk00[0x70];
    uint8_t flags; // 0x70
};

void FUN_140566bd0_Object::BGSHeadPart_SetPlayable(bool on)
{
    if (on)
        flags |= 1;
    else
        flags &= ~1;
}
}   // namespace f4m_140566bd0

// @f4 0x140566be0
// BGSHeadPart::GetIsValidForRace   bgsheadpart.cpp:294
namespace f4m_140566bf0 {
struct FUN_140566bf0_Part;
int32_t BGSListForm_GetItemIndex(FUN_140566bf0_Part* part);

// Reasoned: whether the part (0x160) reports a non-negative result; true without one.
struct FUN_140566bf0_Object
{
    bool BGSHeadPart_GetIsValidForRace() const;

    uint8_t             unk00[0x160];
    FUN_140566bf0_Part* part; // 0x160
};

bool FUN_140566bf0_Object::BGSHeadPart_GetIsValidForRace() const
{
    if (part)
        return BGSListForm_GetItemIndex(part) >= 0;
    return true;
}
}   // namespace f4m_140566bf0

// @f4 0x140566c10
// BGSHeadPart::GetMustHeadPartBeUnique   bgsheadpart.cpp:300
namespace f4m_140566c20 {
// True for the values 1-4, 6, 8 and 9.  src: reasoned name
// What the values stand for is not known yet.
bool IsSelectedValue(int value)
{
    bool result = false;
    if (value > 0) {
        if (value <= 4 || value == 6 || (unsigned int)(value - 8) <= 1) {
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_140566c20

// @f4 0x140566c40
// BGSHeadPart::GetUniqueHeadPartTypeAtIndex   bgsheadpart.cpp:322
namespace f4m_140566c50 {
// BGSHeadPart::GetUniqueHeadPartTypeAtIndex  // src: PDB 1.10.155
// Maps a compact index to the nth head-part type that is its own unique type.
unsigned int BGSHeadPart_GetUniqueHeadPartTypeAtIndex(unsigned int auiIndex)
{
    int uniqueSeen = 0;
    unsigned int result = 10;
    int type = 0;

    do
    {
        if ((unsigned int)type >= 0xA)
            break;
        if (type > 0 && (type <= 4 || type == 6 || (unsigned int)(type - 8) <= 1))
        {
            if (uniqueSeen == (int)auiIndex)
                result = (unsigned int)type;
            else
                ++uniqueSeen;
        }
        ++type;
    } while (result == 10);

    return result;
}
}   // namespace f4m_140566c50

// @f4 0x140566c90
// BGSHeadPart::QHeadPartTypeName   bgsheadpart.cpp:340
namespace f4m_140566ca0 {
extern void* ppHeadPartTypeNamesA[];

void* BGSHeadPart_QHeadPartTypeName(int32_t index)
{
    return ppHeadPartTypeNamesA[index];
}
}   // namespace f4m_140566ca0

// @f4 0x140566cb0
// BGSHeadPart::CopyExtraPartsTo   bgsheadpart.cpp:262
namespace f4m_140566cc0 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void BSTArray_CopyTo(void*);

void BGSHeadPart_CopyExtraPartsTo(Object* apArg1)
{
    BSTArray_CopyTo(&apArg1->m78);
}
}   // namespace f4m_140566cc0

// @f4 0x140566cc0
// <lambda_a6354578174a8406fc538197c822c0b0>::<lambda_a6354578174a8406fc538197c822c0b0>   bsqueuedresourcecollection.h:216
namespace f4m_140566cd0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_a6354578_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140566cd0

// @f4 0x140566cd0
// <lambda_a6354578174a8406fc538197c822c0b0>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140566ce0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_a6354578_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140566ce0

// @f4 0x140566d50
// <lambda_c28c0bbeb39958cc5e4d535b2ba4b948>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140566d60 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_c28c0bbe_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140566d60

// @f4 0x140566de0
// <lambda_db72b0e8c7b7e94a58f515ca5f75c30b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140566df0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_db72b0e8_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140566df0

// @f4 0x140566e00
// <lambda_db72b0e8c7b7e94a58f515ca5f75c30b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140566e10 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_db72b0e8(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140566e10

// @f4 0x140566e50
// <lambda_98e2906a5586c80b57762794435db82f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140566e60 {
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

bool lambda_98e2906a_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140566e60

// @f4 0x140566ea0
// <lambda_98e2906a5586c80b57762794435db82f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140566eb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_98e2906a(ManagedObject* const& object)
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
}   // namespace f4m_140566eb0

// @f4 0x1405671a0
// TESModelTri::TESModelTri
namespace f4m_1405671b0 {
extern char DAT_142cb47f8;

struct VtableObject {
    void* vtable;
};

void TESModel_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* TESModelTri_ctor(VtableObject* object)
{
    TESModel_ctor(object);
    object->vtable = &DAT_142cb47f8;
    return object;
}
}   // namespace f4m_1405671b0

// @f4 0x1405673b0
// BGSHeadPart::`scalar deleting destructor'
namespace f4m_1405673c0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSHeadPart_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSHeadPart_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSHeadPart_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405673c0

// @f4 0x140567410
// TESModelTri::`scalar deleting destructor'
namespace f4m_140567420 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESModel_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESModelTri_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESModel_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140567420

// @f4 0x1405675b0
// BGSHeadPart::GetFormEditorID   bgsheadpart.h:184
namespace f4m_1405675c0 {
extern const char *BSFixedString_QString(const void *string);
extern const char DAT_142c4bb83[];
// src: RTTI for BGSHeadPart, reasoned optional fixed-string name with an empty
// default.
const char *GetHeadPartName(const void *part) {
  const void *name = static_cast<const uint8_t *>(part) + 0x170;
  if (BSFixedString_QString(name))
    return BSFixedString_QString(name);
  return DAT_142c4bb83;
}
}   // namespace f4m_1405675c0

// @f4 0x1405678d0
// BGSHeadPart::SetFormEditorID   bgsheadpart.h:186
namespace f4m_1405678e0 {
// Sets a head part's editor ID: the string takes the text from the string pool.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types; fields after CommonLibF4 BGSHeadPart.h and BSFixedString.h.
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);   // src: the shared symbol map

    const char* _data;
};

// src: RTTI (BGSHeadPart)
class BGSHeadPart
{
public:
    virtual ~BGSHeadPart();
    bool BGSHeadPart_SetFormEditorID(const char* editorID);   // SetFormEditorID (src: CommonLibF4 TESForms.h, slot 0x3B)

    unsigned char unknown008[0x168];
    BSFixedString formEditorID;
};

bool BGSHeadPart::BGSHeadPart_SetFormEditorID(const char* editorID)
{
    formEditorID = editorID;
    return true;
}
}   // namespace f4m_1405678e0

// @f4 0x1429d3b40
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429d3b50 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429d3b50

// @f4 0x1429d3b50
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429d3b60 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429d3b60

// @f4 0x1429d3b70
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429d3b80 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429d3b80

// @f4 0x1429d3b90
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429d3ba0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429d3ba0

// @f4 0x1429d3bb0
// `anonymous namespace'::`dynamic initializer for 'sHeadPartFactory''   bgsheadpart.cpp:32
namespace f4m_1429d3bc0 {
extern void* sHeadPartFactory_f;
extern void* DAT_142cb4bb8[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sHeadPartFactory();
int atexit_f(void (*apFunc)());

void init_sHeadPartFactory()
{
	IFormFactory_RegisterFormFactory(0xf, &sHeadPartFactory_f);
	sHeadPartFactory_f = DAT_142cb4bb8;
	atexit_f(destroy_sHeadPartFactory);
}
}   // namespace f4m_1429d3bc0
