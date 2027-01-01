#include "f4_common.h"
#include <stdint.h>
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "IKeywordFormBase.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <string.h>
#include "BSScrapArray.h"
#include "Setting.h"
#include "NiExtraData.h"
#include <new>
#include <typeinfo>
#include <intrin.h>

// @f4 0x1402f1540
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1402f1550 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1402f1550

// @f4 0x1402f1560
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1402f1570 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1402f1570

// @f4 0x1402f15a0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1402f15b0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1402f15b0

// @f4 0x1402f15b0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402f15c0 {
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
}   // namespace f4m_1402f15c0

// @f4 0x1402f1600
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402f1610 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402f1610

// @f4 0x1402f1670
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_1402f1680 {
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
}   // namespace f4m_1402f1680

// @f4 0x1402f16d0
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_1402f16e0 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_1402f16e0;

class Checker_1402f16e0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_1402f16e0* a_item);  // 20
};

struct Callback_1402f16e0 {
    bool*              result;   // 00
    Checker_1402f16e0* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_1402f16e0* a_item);
};

uint32_t Callback_1402f16e0::lambda_8070c6ed_op_call(void* a_key, Item_1402f16e0* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_1402f16e0

// @f4 0x1402f1710
// BGSMod::Attachment::GetComponentsOMOD   bgsmod_object.cpp:174
namespace f4m_1402f1720 {
// The list of attach points an item offers for modifications.
class AttachParentArray : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

namespace BGSMod { namespace Attachment {
// The first part of the class: up to the attach points.
class Mod : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90;
    AttachParentArray attachParents;   // 0x98
};
}}

enum COMPONENT_ID
{
    COMPONENT_ID_APPA = 0x41505041   // the attach parent points
};

// src: reasoned name (the callback table holds one such function per form type; its sibling for furniture is GetComponentsFURN).
// Returns the component with the given id of an object modification, or null.
BaseFormComponent* GetComponentsOMOD(TESForm* form, unsigned int componentID)
{
    BGSMod::Attachment::Mod* const item = static_cast<BGSMod::Attachment::Mod*>(form);
    if (componentID == COMPONENT_ID_APPA)
        return &item->attachParents;
    return 0;
}
}   // namespace f4m_1402f1720

// @f4 0x1402f1730
// BGSMod::Attachment::Mod::Data::Load   bgsmod_object.cpp:277
namespace f4m_1402f1740 {
namespace BSStreamer
{
class ScrapAllocator {};

template <class A> class BaseT
{
public:
    char pad00[0x10];
    mutable const uint8_t* pCurrent;    // 0x10
    uint16_t usVersion;                 // 0x18
    char pad1a[6];
};

class ScrapStreamer : public BaseT<ScrapAllocator>
{
public:
    template <class T> const ScrapStreamer& operator>>(T& arValue) const
    {
        uint8_t* pDest = (uint8_t*)&arValue;
        for (uint32_t i = 0; i < sizeof(T); ++i)
            pDest[i] = *pCurrent++;
        return *this;
    }
};
}

enum ENUM_FORM_ID { FORM_ID_NONE = 0 };

struct TESForm
{
    static ENUM_FORM_ID GetFormTypeFromFormString(unsigned int auiFormString);
};

namespace BGSMod
{
namespace Container
{
struct Data
{
    void Load(BSStreamer::ScrapStreamer& arStream);
    char pad00[0x18];
};
}

namespace Attachment
{
namespace Mod
{
struct Data : public Container::Data
{
    void Load(BSStreamer::ScrapStreamer& arStream);

    unsigned char cTargetFormType;           // 0x18
    unsigned char cMaxRank;                  // 0x19
    unsigned char cLvlsPerTierScaledOffset;  // 0x1a
    bool bOptional;                          // 0x1b
    bool bChildrenExclusive;                 // 0x1c
};

// src: PC_PDB_2019 0x1402f1740
void Data::Load(BSStreamer::ScrapStreamer& arStream)
{
    Container::Data::Load(arStream);
    if (arStream.usVersion < 52)
    {
        unsigned int uiUnused;
        arStream >> uiUnused;
    }
    if (arStream.usVersion >= 48)
    {
        arStream >> bOptional;
        arStream >> bChildrenExclusive;
    }
    if (arStream.usVersion >= 63)
    {
        unsigned int uitype = 0;
        arStream >> uitype;
        cTargetFormType = (unsigned char)TESForm::GetFormTypeFromFormString(uitype);
    }
    else if (arStream.usVersion >= 53)
    {
        arStream >> cTargetFormType;
    }
    if (arStream.usVersion >= 90)
        arStream >> cMaxRank;
    if (arStream.usVersion >= 107)
        arStream >> cLvlsPerTierScaledOffset;
}
}
}
}
}   // namespace f4m_1402f1740

// @f4 0x1402f1820
// BGSMod::Attachment::Mod::Data::GetSaveSize   bgsmod_object.cpp:307
namespace f4m_1402f1830 {
extern "C" void* Container_Data_GetSaveSize();
void* Mod_Data_GetSaveSize() { return (char*)Container_Data_GetSaveSize() + 0x8; }
}   // namespace f4m_1402f1830

// @f4 0x1402f1840
// BGSMod::Attachment::Mod::Mod   bgsmod_object.cpp:196
namespace f4m_1402f1850 {
class BGSLocalizedString {
public:
    BGSLocalizedString() throw();
    const char* data;
};

class TESForm {
public:
    TESForm() throw();
    virtual ~TESForm();
    virtual void FormSlot1();
    uint8_t formState[0x12];
    uint8_t formType;
    uint8_t formTail[5];
};

class TESFullName {
public:
    TESFullName() throw() {}
    virtual ~TESFullName();
    BGSLocalizedString name;
};

class TESDescription {
public:
    TESDescription() throw();
    virtual ~TESDescription();
    uint8_t state[0x10];
};

class BGSModelMaterialSwap {
public:
    BGSModelMaterialSwap() throw();
    virtual ~BGSModelMaterialSwap();
    uint8_t state[0x38];
};

class BGSAttachParentArray {
public:
    BGSAttachParentArray() throw();
    uint8_t state[0x18];
};

struct TKV2_1402f1850 {
    TKV2_1402f1850() throw() : value(0xffff) {}
    uint16_t value;
};

struct FilterArray_1402f1850 {
    FilterArray_1402f1850() throw() : data(0), count(0) {}
    void* data;
    uint32_t count;
    uint32_t pad;
};

namespace BGSMod {
class Container {
public:
    Container() throw() : data(0), count(0) {}
    void* data;
    uint32_t count;
    uint32_t pad;
};

namespace Attachment {
class Mod : public TESForm, public TESFullName, public TESDescription, public BGSModelMaterialSwap, public Container {
public:
    Mod() throw();
    virtual ~Mod();
    BGSAttachParentArray AttachParents;
    FilterArray_1402f1850 FilterKeywords;
    TKV2_1402f1850 pAttachPoint;
    uint8_t cTargetFormType;
    uint8_t cMaxRank;
    uint8_t cLvlsPerTierScaledOffset;
    char cPriority;
    uint8_t flags;
};
}
}

// src: PC_PDB_2019 0x1402f1850
BGSMod::Attachment::Mod::Mod() throw()
{
    cTargetFormType = 0;
    cMaxRank = 0;
    flags &= 0xfc;
    cLvlsPerTierScaledOffset = 0;
    cPriority = 0;
    formType = 0x90;
}
}   // namespace f4m_1402f1850

// @f4 0x1402f1910
// BGSMod::Attachment::Mod::Mod   bgsmod_object.cpp:205
namespace f4m_1402f1920 {
struct AttachmentConfig;
struct Form
{
    const void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t formType;
};
struct FullName
{
    const void* vtable;
    const char* name;
};
struct Description
{
    const void* vtable;
    uint64_t textLocation;
    uint32_t descriptionId;
};
struct Model
{
    const void* vtable;
    const char* path;
    void* textureHashes;
    void* materialHashes;
    void* alternateTextures;
    uint32_t alternateTextureCount;
    void* modelData;
    uint32_t modelFlags;
    void* materialSwaps;
    uint32_t materialSwapCount;
};
struct AttachParents
{
    const void* vtable;
    void* entries;
    uint32_t count;
};
struct AttachmentData
{
    void* entries;
    uint32_t count;
    uint32_t includedModFlags;
    uint32_t targetType;
    uint16_t rank;

    void Initialize()
    {
        entries = 0;
        count = 0;
        targetType = 0xffff;
    }
};

struct AttachmentMod
{
    Form form;
    FullName fullName;
    Description description;
    Model model;
    AttachParents attachParents;
    AttachmentData data;
};

extern const void* DAT_142c4c1b8[];
extern const void* DAT_142c71508[];
extern const void* DAT_142c71768[];
extern const void* DAT_142c717b8[];
extern const void* DAT_142c717f8[];

void TESForm_ctor(Form* form);
void BGSLocalizedString_ctor(const char** name);
void TESDescription_ctor(Description* description);
void BGSModelMaterialSwap_ctor(Model* model);
void BGSAttachParentArray_ctor(AttachParents* parents);
void Attachment_Mod_Set(AttachmentMod* mod, const AttachmentConfig* config);

inline void InitializeModel(Model* model)
{
    BGSModelMaterialSwap_ctor(model);
    model->materialSwaps = 0;
    model->materialSwapCount = 0;
}

inline void ApplyConfig(AttachmentMod* mod, const AttachmentConfig* config)
{
    mod->data.rank = 0;
    mod->form.formType = 0x90;
    Attachment_Mod_Set(mod, config);
}

AttachmentMod* Attachment_Mod_ctor(AttachmentMod* mod, const AttachmentConfig* config)
{
    TESForm_ctor(&mod->form);
    mod->fullName.vtable = DAT_142c4c1b8;
    BGSLocalizedString_ctor(&mod->fullName.name);
    TESDescription_ctor(&mod->description);
    InitializeModel(&mod->model);
    mod->form.vtable = DAT_142c71508;
    mod->fullName.vtable = DAT_142c71768;
    mod->description.vtable = DAT_142c717b8;
    mod->model.vtable = DAT_142c717f8;
    BGSAttachParentArray_ctor(&mod->attachParents);
    mod->data.Initialize();
    ApplyConfig(mod, config);
    return mod;
}
}   // namespace f4m_1402f1920

// @f4 0x1402f1a00
// BGSMod::Attachment::Mod::~Mod   bgsmod_object.cpp:214
namespace f4m_1402f1a10 {
extern "C" void Attachment_Mod_ClearData(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void BGSAttachParentArray_dtor(void* self);
extern "C" void BSTDataBuffer_FreeBuffer(void* self);
extern "C" void BGSModelMaterialSwap_dtor(void* self);
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void TESForm_dtor(void* self);

extern "C" uint8_t DAT_142c71508;
extern "C" uint8_t DAT_142c71768;
extern "C" uint8_t DAT_142c717b8;
extern "C" uint8_t DAT_142c717f8;
extern "C" uint8_t DAT_142c4bf38;
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_1402f1a10 {
    void* vtbl00;
    uint8_t unk08[0x18];
    void* vtbl20;
    uint8_t unk28[0x08];
    void* vtbl30;
    uint8_t unk38[0x10];
    void* vtbl48;
    uint8_t unk50[0x38];
    uint8_t unk88[0x10];
    uint8_t unk98[0x18];
    void* unk_b0;
    uint32_t unk_b8;
};

extern "C" void Attachment_Mod_dtor(Cls_1402f1a10* self)
{
    self->vtbl00 = &DAT_142c71508;
    self->vtbl20 = &DAT_142c71768;
    self->vtbl30 = &DAT_142c717b8;
    self->vtbl48 = &DAT_142c717f8;
    Attachment_Mod_ClearData(self);
    void* rsi = self->unk_b0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, rsi, false);
    self->unk_b0 = nullptr;
    self->unk_b8 = 0;
    BGSAttachParentArray_dtor(&self->unk98);
    BSTDataBuffer_FreeBuffer(&self->unk88);
    BGSModelMaterialSwap_dtor(&self->vtbl48);
    void* rdi = &DAT_142c4bf38;
    self->vtbl30 = rdi;
    BSFixedStringCS_dtor(reinterpret_cast<uint8_t*>(self) + 0x28);
    self->vtbl20 = rdi;
    TESForm_dtor(self);
}
}   // namespace f4m_1402f1a10

// @f4 0x1402f1ae0
// BGSMod::Attachment::Mod::Set   bgsmod_object.cpp:223
namespace f4m_1402f1af0 {
struct Arg {
    uint8_t unk00[0x18];
    uint8_t b18;
    uint8_t b19;
    uint8_t b1A;
    uint8_t b1B;
    uint8_t b1C;
};

struct Obj {
    uint8_t unk00[0x88];
    uint8_t sub88[0x3A];
    uint8_t bC2;
    uint8_t bC3;
    uint8_t bC4;
    uint8_t unkC5;
    uint8_t bit0 : 1;
    uint8_t bit1 : 1;
};

extern void BGSMod_Container_Set(void* sub88, Arg* arg);

// src: reasoned from disassembly
void Attachment_Mod_Set(Obj* obj, Arg* arg) {
    BGSMod_Container_Set(obj->sub88, arg);
    obj->bit0 = arg->b1B;
    obj->bit1 = arg->b1C;
    obj->bC2 = arg->b18;
    obj->bC3 = arg->b19;
    obj->bC4 = arg->b1A;
}
}   // namespace f4m_1402f1af0

// @f4 0x1402f1b60
// BGSMod::Attachment::Mod::CanBeUsedOnForm   bgsmod_object.cpp:734
namespace f4m_1402f1b70 {
class BSExtraData;
class BGSKeyword;
class ExtraDataList;
class TBO_InstanceData;
class TESObjectMISC;

class BSIntrusiveRefCounted {
public:
    unsigned int m_uiRefCount;
};

class BSReadWriteLock {
public:
    unsigned int uiWriteThread;
    volatile unsigned int uiLock;
};

class BaseExtraList {
public:
    BSExtraData* pHead;
    BSExtraData** pTail;
    unsigned char aPresence[8];
};

class ExtraDataList : public BSIntrusiveRefCounted {
public:
    BSExtraData* GetExtraData(unsigned char acType) const;
    TBO_InstanceData* GetInstanceData() const;

    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

class BSExtraData {
public:
    virtual ~BSExtraData();
    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cType;
};

class BGSObjectInstanceExtra : public BSExtraData {
public:
    const void* pValues;
    unsigned short usItemIndex;
};

class BGSKeywordForm : public BaseFormComponent {
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);
    const BGSKeywordForm* GetInstanceKeywordData(const TBO_InstanceData* apInstanceData) const;
};

class BGSKeyword : public TESForm {
public:
    enum KeywordType {
        kKeywordType_None = 0,
        kKeywordType_Component = 1,
        kKeywordType_ModAssociation = 2
    };

    static BGSKeyword* GetTypedKeywordByIndex(KeywordType aeType, unsigned short ausIndex);
};

template <int Type>
class BGSTypedKeywordValue {
public:
    unsigned short usKeywordIndex;
};

struct KeywordCallback {
    bool* pUsable;
    const BGSKeywordForm** ppKeywords;
    const ExtraDataList* pExtra;
};

template <int Type>
class BGSTypedKeywordValueArray {
public:
    template <class Func>
    void ForEachKeyword(const Func& arFunc) const;
    bool HasKeyword(BGSKeyword* apKeyword) const;

    BGSTypedKeywordValue<Type>* pArray;
    unsigned int uiSize;
};

class TESFullName : public BaseFormComponent {
public:
    const char* cFullName;
};

class TESDescription : public BaseFormComponent {
public:
    unsigned int uiFileOffset;
    unsigned int uiChunkOffset;
    void* pText;
};

class BGSModelMaterialSwap {
public:
    virtual ~BGSModelMaterialSwap();
    void* aData[7];
};

namespace BGSMod {
    class Container {
    public:
        void* pEntries;
        unsigned int uiCount;
    };

    namespace Attachment {
        class Mod;
    }
}

class BGSAttachParentArray : public BaseFormComponent {
public:
    BGSTypedKeywordValueArray<2> Keywords;
};

// TESForm::GetFormComponent (unbound in f4decomp_symbols.json)
void* TESForm_GetFormComponent(TESForm* apForm, unsigned int auiChunkID);

struct ModIndexInner {
    bool* pUsable;
    const BGSMod::Attachment::Mod* pMod;
};

struct ModIndexOuter {
    bool* pFound;
    ModIndexInner* pInner;
};

struct ModIndexWrapper {
    ModIndexOuter* pOuter;
};

// BGSObjectInstanceExtra::ForEachModIndexData<lambda> (unbound lambda type)
void BGSObjectInstanceExtra_ForEachModIndexData(const BGSObjectInstanceExtra* apExtra, ModIndexWrapper* apCallback);

class BGSMod::Attachment::Mod :
    public TESForm,
    public TESFullName,
    public TESDescription,
    public BGSModelMaterialSwap,
    public BGSMod::Container {
public:
    bool CanBeUsedOnForm(TESForm* apForm, const ExtraDataList& arExtra) const;

private:
    BGSTypedKeywordValueArray<5>* GetModAssociationArray() const;

    BGSAttachParentArray AttachParents;
    BGSTypedKeywordValueArray<4> FilterKeywords;
    BGSTypedKeywordValue<2> pAttachPoint;
    unsigned char cTargetFormType;
    unsigned char cMaxRank;
    unsigned char cLvlsPerTierScaledOffset;
    char cPriority;
    bool bOptional : 1;
    bool bChildrenExclusive : 1;
};

// src: PC_PDB_2019 0x1402f1b70
bool BGSMod::Attachment::Mod::CanBeUsedOnForm(TESForm* apForm, const ExtraDataList& arExtra) const {
    if (cTargetFormType == 0 || (apForm && apForm->cFormType == cTargetFormType)) {
        bool busable = true;
        BGSTypedKeywordValueArray<5>* pAssocs = GetModAssociationArray();
        if (pAssocs) {
            const BGSKeywordForm* pkeywords = BGSKeywordForm::GetFormAsKeywordForm(apForm);
            if (pkeywords) {
                pkeywords = pkeywords->GetInstanceKeywordData(arExtra.GetInstanceData());
                if (pkeywords) {
                    KeywordCallback kCallback;
                    kCallback.pUsable = &busable;
                    kCallback.ppKeywords = &pkeywords;
                    kCallback.pExtra = &arExtra;
                    pAssocs->ForEachKeyword(kCallback);
                }
            }
        }

        if (busable) {
            if (BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::kKeywordType_ModAssociation, pAttachPoint.usKeywordIndex) && apForm) {
                const BGSObjectInstanceExtra* pObjInst =
                    static_cast<const BGSObjectInstanceExtra*>(arExtra.GetExtraData(0x35));
                BGSAttachParentArray* pAttachParents =
                    static_cast<BGSAttachParentArray*>(TESForm_GetFormComponent(apForm, 0x41505041));
                if (pAttachParents &&
                    pAttachParents->Keywords.HasKeyword(
                        BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::kKeywordType_ModAssociation, pAttachPoint.usKeywordIndex))) {
                    return true;
                }
                busable = false;
                if (pObjInst) {
                    ModIndexInner kInner = { &busable, this };
                    bool bFound = false;
                    ModIndexOuter kOuter = { &bFound, &kInner };
                    ModIndexWrapper kWrapper = { &kOuter };
                    BGSObjectInstanceExtra_ForEachModIndexData(pObjInst, &kWrapper);
                    return busable;
                }
            }
        }
    }
    return false;
}
}   // namespace f4m_1402f1b70

// @f4 0x1402f1cd0
// BGSMod::Attachment::Mod::GetFilterChance   bgsmod_object.cpp:798
namespace f4m_1402f1ce0 {
// src: PC_PDB_2019 class and member names
class BGSKeyword : public TESForm {
public:
    enum KeywordType {
        kObjectModAssociation = 4 // src: reasoned from the mod filter's keyword type
    };

    static BGSKeyword* GetTypedKeywordByIndex(KeywordType type, unsigned short index);
};

struct INSTANCE_FILTER {
    unsigned int GetKeywordChance(BGSKeyword* keyword) const;
};

// src: PC_PDB_2019 component types
class TESFullName : public BaseFormComponent {
    BSFixedString fullName;
};

class TESDescription : public BaseFormComponent {
    unsigned int fileOffset;
    unsigned int chunkOffset;
    BSFixedString descriptionText;
};

namespace BSResource {
    struct ID;
}

class BGSMaterialSwap;

// src: reasoned from the model child resource and material swap members
class TESModel : public BaseFormComponent {
    BSFixedString modelName;
    BSResource::ID* textures;
    BSResource::ID* materials;
    unsigned int* addons;
    unsigned char textureCount;
    unsigned char materialCount;
    unsigned char addonCount;
    unsigned char flags;
};

class BGSModelMaterialSwap : public TESModel {
    BGSMaterialSwap* materialSwap;
    float colorRemappingIndex;
    unsigned int materialSwapFlags;
};

// src: PC_PDB_2019 typed keyword containers
template <unsigned int Type>
class BGSTypedKeywordValue {
public:
    unsigned short index;
};

template <unsigned int Type>
class BGSTypedKeywordValueArray {
public:
    BGSTypedKeywordValue<Type>* values;
    unsigned int size;

    // src: PC_PDB_2019 0x1402f4910
    template <class Visitor>
    void ForEachKeyword(const Visitor& visit) const
    {
        for (unsigned int index = 0; index < size; ++index) {
            BGSKeyword* keyword = BGSKeyword::GetTypedKeywordByIndex(
                static_cast<BGSKeyword::KeywordType>(Type), values[index].index);
            if (!visit(keyword)) {
                break;
            }
        }
    }
};

class BGSAttachParentArray : public BaseFormComponent {
    BGSTypedKeywordValueArray<2> parents;
};

namespace BGSMod {
    class Container {
        void* propertyData;
        unsigned int propertyCount;
        unsigned int attachmentCount;
    };

    namespace Attachment {
        // src: PC_PDB_2019 class layout
        class Mod : public TESForm, public TESFullName, public TESDescription,
                    public BGSModelMaterialSwap, public Container {
        public:
            unsigned int GetFilterChance(const INSTANCE_FILTER& arFilter,
                                         const Mod* apParentMod,
                                         bool& arbOutDefault) const;

        private:
            BGSAttachParentArray AttachParents;
            BGSTypedKeywordValueArray<4> FilterKeywords;
            BGSTypedKeywordValue<2> pAttachPoint;
            unsigned char cTargetFormType;
            unsigned char cMaxRank;
            unsigned char cLvlsPerTierScaledOffset;
            char cPriority;
            bool bOptional : 1;
            bool bChildrenExclusive : 1;
        };
    }
}

// src: reasoned from the captures for ForEachKeywordChance
struct FilterChanceVisitor {
    const BGSMod::Attachment::Mod* mod;
    unsigned int* chance;
    bool* done;
    const BGSMod::Attachment::Mod* const* parentMod;

    FilterChanceVisitor(const BGSMod::Attachment::Mod* mod, unsigned int& chance, bool& done,
                        const BGSMod::Attachment::Mod*& parentMod)
        : mod(mod), chance(&chance), done(&done), parentMod(&parentMod)
    {
    }
};

extern "C" void INSTANCE_FILTER_ForEachKeywordChance(const INSTANCE_FILTER& filter, const FilterChanceVisitor& visitor);
extern "C" unsigned int DAT_1436e2178;

// src: PC_PDB_2019 0x1402f1ce0
unsigned int BGSMod::Attachment::Mod::GetFilterChance(const INSTANCE_FILTER& arFilter,
                                                     const Mod* apParentMod,
                                                     bool& arbOutDefault) const
{
    const unsigned int noChance = UINT32_MAX; // src: reasoned from the default case
    unsigned int uichance = noChance;

    FilterKeywords.ForEachKeyword([&arFilter, &uichance](BGSKeyword* keyword) {
        const unsigned int requiredKeywordFlag = 15; // src: reasoned from the rejection check
        if (keyword && (static_cast<unsigned char>(keyword->iFormFlags >> requiredKeywordFlag) & 1) &&
            arFilter.GetKeywordChance(keyword) == 0) {
            uichance = 0;
        }

        return uichance != 0;
    });

    if (uichance != 0) {
        bool bdone = false;
        INSTANCE_FILTER_ForEachKeywordChance(arFilter, FilterChanceVisitor(this, uichance, bdone, apParentMod));
    }

    if (uichance == noChance) {
        uichance = DAT_1436e2178;
        arbOutDefault = true;
    } else {
        arbOutDefault = false;
    }

    return uichance;
}
}   // namespace f4m_1402f1ce0

// @f4 0x1402f1dc0
// BGSMod::Attachment::Mod::GetLooseMod   bgsmod_object.cpp:969
namespace f4m_1402f1dd0 {
// src: RTTI (class key)
class TESObjectMISC;
namespace BGSMod {
namespace Attachment {
// src: RTTI (class key)
class Mod;
}
}

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the mod to its loose item hash table.  src: reasoned (key, value, next: 24 bytes)
struct LooseModEntry {
    const BGSMod::Attachment::Mod* key;
    TESObjectMISC* value;
    LooseModEntry* next;
};

// A hash table from mod to its loose item.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct LooseModMap {
    LooseModEntry* Find(const BGSMod::Attachment::Mod* const& key) const
    {
        uint32_t hash;
        BSCRC32::BSCRC32_GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        LooseModEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    LooseModEntry* sentinel;
    uint64_t pad20;
    LooseModEntry* entries;
};

// The mod to its loose item table.  src: reasoned (read by the getter below)
extern LooseModMap BGSMod_Attachment_AllLooseModMap;

namespace BGSMod {
namespace Attachment {
// An object mod.  src: RTTI
class Mod {
public:
    TESObjectMISC* GetLooseMod() const;
};
}
}

// The loose (inventory) item of this mod, or none.  src: modding community (Buffout 4 PDB)
TESObjectMISC* BGSMod::Attachment::Mod::GetLooseMod() const
{
    TESObjectMISC* result = 0;
    LooseModEntry* entry = BGSMod_Attachment_AllLooseModMap.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace f4m_1402f1dd0

// @f4 0x1402f1e40
// BGSMod::Attachment::Mod::SetLooseMod   bgsmod_object.cpp:978
namespace f4m_1402f1e50 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

class TESObjectMISC;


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
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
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
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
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
                } while (entry != sentinel);
            }
        }
    }
};

namespace BGSMod
{
    namespace Attachment
    {
        class Mod;
    }
}

typedef BSTScatterTableTraits<const BGSMod::Attachment::Mod*, TESObjectMISC*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const BGSMod::Attachment::Mod*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const BGSMod::Attachment::Mod*, TESObjectMISC*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    LooseModTraits;

extern BSTScatterTable<LooseModTraits> DAT_1436e2148;        // object mod -> loose mod item

namespace BGSMod
{
    namespace Attachment
    {
        // src: PC_PDB_2019
        class Mod
        {
        public:
            void SetLooseMod(TESObjectMISC* apMod);
        };
    }
}

// src: PC_PDB_2019 0x1402f1e50
void BGSMod::Attachment::Mod::SetLooseMod(TESObjectMISC* apMod)
{
    if (!apMod)
        DAT_1436e2148.Remove(this);
    else
        DAT_1436e2148.SetAt(this, apMod);
}
}   // namespace f4m_1402f1e50

// @f4 0x1402f1fa0
// BGSMod::Attachment::Mod::GetHighResOrFirstPersonModelName   bgsmod_object.cpp:661
namespace f4m_1402f1fb0 {
extern uint32_t TESModelDB_ExistsIn(uint64_t);
extern uint32_t Attachment_Mod_GetHighResLODModel(uint64_t, uint64_t, uint32_t);
extern uint32_t Attachment_Mod_GetFirstPersonModel(uint64_t, uint64_t, uint32_t);

char Attachment_Mod_GetHighResOrFirstPersonModelName(uint64_t argument1,char argument2,int64_t argument3,uint32_t argument4)
{
  char value1;

  if (argument3 != 0) {
    if (((argument2 != '\0') && (value1 = Attachment_Mod_GetFirstPersonModel((uint64_t)(argument1), (uint64_t)(argument3), (uint32_t)(argument4)), value1 != '\0')) &&
       (value1 = TESModelDB_ExistsIn((uint64_t)(argument3)), value1 != '\0')) {
      return value1;
    }
    value1 = Attachment_Mod_GetHighResLODModel((uint64_t)(argument1), (uint64_t)(argument3), (uint32_t)(argument4));
    if (value1 != '\0') {
      value1 = TESModelDB_ExistsIn((uint64_t)(argument3));
      return value1;
    }
  }
  return '\0';
}
}   // namespace f4m_1402f1fb0

// @f4 0x1402f2020
// BGSMod::Attachment::Mod::GetHighResLODModel   bgsmod_object.cpp:883
namespace f4m_1402f2030 {
// Layouts and names follow the build's type information for BGSMod_Object.obj (src: PDB 1.10.155).

struct BaseFormComponent
{
    virtual ~BaseFormComponent();                                          // 00
    virtual unsigned int GetFormComponentType() const;                     // 01
    virtual void InitializeDataComponent();                                // 02
    virtual void ClearDataComponent();                                     // 03
    virtual void InitComponent(void* a_form);                              // 04
    virtual void CopyComponent(BaseFormComponent* a_copy, void* a_owner);  // 05
    virtual void CopyComponent(BaseFormComponent* a_copy);                 // 06
};

struct TESForm : BaseFormComponent
{
    char pad08[0x18];
};

struct TESFullName : BaseFormComponent
{
    char pad08[0x08];
};

struct TESDescription : BaseFormComponent
{
    char pad08[0x10];
};

struct TESModel : BaseFormComponent
{
    BSFixedString cModel;             // 08
    void* pTexturesA;                 // 10
    void* pMaterialsA;                // 18
    void* pAddonsA;                   // 20
    unsigned char uiNumTextures;      // 28
    unsigned char uiNumTexturesSRGB;  // 29
    unsigned char uiNumAddons;        // 2A
    unsigned char NumMaterials;       // 2B
    unsigned char cFlags;             // 2C

    virtual const char* GetModel() const;        // 07
    virtual void SetModel(const char* a_model);  // 08
    virtual void* GetAsModelMaterialSwap();      // 09
};

struct BGSModelMaterialSwap : TESModel
{
    void* swapForm;             // 30
    float colorRemappingIndex;  // 38
};

template <unsigned int N>
struct FixedLengthMemoryManagementPol
{
    char pMemberString[N];  // 000
};

template <unsigned int N>
struct __declspec(align(16)) BSStringT : FixedLengthMemoryManagementPol<N>
{
    char* pString;           // 108
    unsigned short sLen;     // 110
    unsigned short sMaxLen;  // 112

    BSStringT() : pString(nullptr), sLen(0), sMaxLen(0) {}
};

template <unsigned int N>
struct BSStaticStringT : BSStringT<N>
{
};

unsigned int BSFixedString_QLength(const BSFixedString* a_string);  // BSFixedString::QLength
const char* BSFixedString_QString(const BSFixedString* a_string);   // BSFixedString::QString
void BSStringT_Set(BSStaticStringT<260>* a_string, const char* a_source, unsigned int a_length);
void FilePathUtilities_SplitExt(const char* a_path, BSStaticStringT<260>* a_pathWithoutExtension, BSStaticStringT<260>* a_extension);
int BSsprintf_f(char* a_buffer, unsigned int a_size, const char* a_format, ...);  // BSsprintf

extern BSFixedString BGSMod_Attachment_HighResLODSuffix;  // BGSMod::Attachment::FirstPersonSuffix
extern const char DAT_142c4bb83[];   // ""
extern const char DAT_142c4e2f8[];   // "%s%s%s"

namespace BGSMod
{
namespace Attachment
{
class Mod : public TESForm, public TESFullName, public TESDescription, public BGSModelMaterialSwap
{
public:
    char Attachment_Mod_GetHighResLODModel(char* asBuffer, unsigned int auiBufferSize);  // src: PDB 1.10.155
};
}
}

// Builds the first-person model name from the model path without its extension, the first-person
// suffix and the extension.
char BGSMod::Attachment::Mod::Attachment_Mod_GetHighResLODModel(char* asBuffer, unsigned int auiBufferSize)
{
    if (BSFixedString_QLength(&this->cModel) != 0)
    {
        BSStaticStringT<260> filenameWithExtension;
        BSStaticStringT<260> pathWithoutExtension;
        BSStaticStringT<260> extension;

        BSStringT_Set(&filenameWithExtension, this->GetModel(), 0);
        FilePathUtilities_SplitExt(this->GetModel(), &pathWithoutExtension, &extension);

        const char* pathPart = DAT_142c4bb83;
        const char* extensionPart = pathPart;
        if (extension.pString != nullptr)
            extensionPart = extension.pString;

        const char* suffix = BSFixedString_QString(&BGSMod_Attachment_HighResLODSuffix);
        if (pathWithoutExtension.pString != nullptr)
            pathPart = pathWithoutExtension.pString;

        BSsprintf_f(asBuffer, auiBufferSize, DAT_142c4e2f8, pathPart, suffix, extensionPart);
        return 1;
    }
    return 0;
}
}   // namespace f4m_1402f2030

// @f4 0x1402f2140
// BGSMod::Attachment::Mod::GetFirstPersonModel   bgsmod_object.cpp:907
namespace f4m_1402f2150 {
// Layouts and names follow the build's type information for BGSMod_Object.obj (src: PDB 1.10.155).

struct BaseFormComponent
{
    virtual ~BaseFormComponent();                                          // 00
    virtual unsigned int GetFormComponentType() const;                     // 01
    virtual void InitializeDataComponent();                                // 02
    virtual void ClearDataComponent();                                     // 03
    virtual void InitComponent(void* a_form);                              // 04
    virtual void CopyComponent(BaseFormComponent* a_copy, void* a_owner);  // 05
    virtual void CopyComponent(BaseFormComponent* a_copy);                 // 06
};

struct TESForm : BaseFormComponent
{
    char pad08[0x18];
};

struct TESFullName : BaseFormComponent
{
    char pad08[0x08];
};

struct TESDescription : BaseFormComponent
{
    char pad08[0x10];
};

struct TESModel : BaseFormComponent
{
    BSFixedString cModel;             // 08
    void* pTexturesA;                 // 10
    void* pMaterialsA;                // 18
    void* pAddonsA;                   // 20
    unsigned char uiNumTextures;      // 28
    unsigned char uiNumTexturesSRGB;  // 29
    unsigned char uiNumAddons;        // 2A
    unsigned char NumMaterials;       // 2B
    unsigned char cFlags;             // 2C

    virtual const char* GetModel() const;        // 07
    virtual void SetModel(const char* a_model);  // 08
    virtual void* GetAsModelMaterialSwap();      // 09
};

struct BGSModelMaterialSwap : TESModel
{
    void* swapForm;             // 30
    float colorRemappingIndex;  // 38
};

template <unsigned int N>
struct FixedLengthMemoryManagementPol
{
    char pMemberString[N];  // 000
};

template <unsigned int N>
struct __declspec(align(16)) BSStringT : FixedLengthMemoryManagementPol<N>
{
    char* pString;           // 108
    unsigned short sLen;     // 110
    unsigned short sMaxLen;  // 112

    BSStringT() : pString(nullptr), sLen(0), sMaxLen(0) {}
};

template <unsigned int N>
struct BSStaticStringT : BSStringT<N>
{
};

unsigned int BSFixedString_QLength(const BSFixedString* a_string);  // BSFixedString::QLength
const char* BSFixedString_QString(const BSFixedString* a_string);   // BSFixedString::QString
void BSStringT_Set(BSStaticStringT<260>* a_string, const char* a_source, unsigned int a_length);
void FilePathUtilities_SplitExt(const char* a_path, BSStaticStringT<260>* a_pathWithoutExtension, BSStaticStringT<260>* a_extension);
int BSsprintf_f(char* a_buffer, unsigned int a_size, const char* a_format, ...);  // BSsprintf

extern BSFixedString BGSMod_Attachment_FirstPersonSuffix;  // BGSMod::Attachment::FirstPersonSuffix
extern const char DAT_142c4bb83[];   // ""
extern const char DAT_142c4e2f8[];   // "%s%s%s"

namespace BGSMod
{
namespace Attachment
{
class Mod : public TESForm, public TESFullName, public TESDescription, public BGSModelMaterialSwap
{
public:
    char GetFirstPersonModel(char* asBuffer, unsigned int auiBufferSize);  // src: PDB 1.10.155
};
}
}

// Builds the first-person model name from the model path without its extension, the first-person
// suffix and the extension.
char BGSMod::Attachment::Mod::GetFirstPersonModel(char* asBuffer, unsigned int auiBufferSize)
{
    if (BSFixedString_QLength(&this->cModel) != 0)
    {
        BSStaticStringT<260> filenameWithExtension;
        BSStaticStringT<260> pathWithoutExtension;
        BSStaticStringT<260> extension;

        BSStringT_Set(&filenameWithExtension, this->GetModel(), 0);
        FilePathUtilities_SplitExt(this->GetModel(), &pathWithoutExtension, &extension);

        const char* pathPart = DAT_142c4bb83;
        const char* extensionPart = pathPart;
        if (extension.pString != nullptr)
            extensionPart = extension.pString;

        const char* suffix = BSFixedString_QString(&BGSMod_Attachment_FirstPersonSuffix);
        if (pathWithoutExtension.pString != nullptr)
            pathPart = pathWithoutExtension.pString;

        BSsprintf_f(asBuffer, auiBufferSize, DAT_142c4e2f8, pathPart, suffix, extensionPart);
        return 1;
    }
    return 0;
}
}   // namespace f4m_1402f2150

// @f4 0x1402f2260
// BGSMod::Attachment::Mod::InitializeData   bgsmod_object.cpp:250
namespace f4m_1402f2270 {
struct Object;

#pragma pack(push, 1)
struct Object
{
	char pad00[0xc2];
	unsigned int uc2;
	unsigned char uc6;
};
#pragma pack(pop)



void Attachment_Mod_InitializeData(Object* apThis)
{
	apThis->uc6 = apThis->uc6 & 0xfc;
	apThis->uc2 = 0;
}
}   // namespace f4m_1402f2270

// @f4 0x1402f2280
// BGSMod::Attachment::Mod::ClearData   bgsmod_object.cpp:258
namespace f4m_1402f2290 {
// src: PC_PDB_2019 0x1402f2290
class MemoryManager
{
public:
    void Deallocate(void* apMemory, bool abAligned);
    static MemoryManager& GetSingleton();
protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);
};
extern MemoryManager DAT_1438cc980; // MemoryManager::GetSingleton()::cbuffer
extern unsigned int DAT_1438cce00;  // MemoryManager::GetSingleton()::uiinitFence
inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

namespace BSCRC32 { void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed); }

class TESForm
{
public:
    virtual ~TESForm();
    virtual void ClearData();
    char pad08[0x18];
};

template <int N> struct BGSTypedKeywordValue { unsigned short usIndex; };
template <int N> struct BGSTypedKeywordValueArray
{
    static void Free_1402f2290(void* apData) { MemoryManager::GetSingleton().Deallocate(apData, false); }
    void Clear()
    {
        Free_1402f2290(pData);
        pData = 0;
        uiSize = 0;
    }
    BGSTypedKeywordValue<N>* pData; // +0x00
    unsigned int uiSize;            // +0x08
};

namespace BGSMod { namespace Attachment {

class Mod;

// the global mod association map (a BSTHashMap<const Mod*, ...>), bound field by field
struct ModMapEntry_1402f2290
{
    const Mod* pKey;
    void* pValue;
    ModMapEntry_1402f2290* pNext;
};
extern unsigned int DAT_1436e214c;              // capacity
extern unsigned int DAT_1436e2150;              // free count
extern ModMapEntry_1402f2290* DAT_1436e2158;    // end-of-chain sentinel
extern ModMapEntry_1402f2290* DAT_1436e2168;    // entries

static __forceinline void RemoveModAssociation_1402f2290(const Mod* apKey)
{
    unsigned int uiCRC;
    BSCRC32::GenerateCRC(uiCRC, (unsigned __int64)apKey, 0);
    if (!DAT_1436e2168)
        return;
    ModMapEntry_1402f2290* pEntry = &DAT_1436e2168[uiCRC & (DAT_1436e214c - 1)];
    if (!pEntry->pNext)
        return;
    ModMapEntry_1402f2290* pPrev = 0;
    do
    {
        if (pEntry->pKey == apKey)
        {
            ModMapEntry_1402f2290* pNext = pEntry->pNext;
            if (pNext == DAT_1436e2158)
            {
                if (pPrev)
                    pPrev->pNext = DAT_1436e2158;
                pEntry->pNext = 0;
            }
            else
            {
                pEntry->pNext = 0;
                memcpy_s(pEntry, sizeof(ModMapEntry_1402f2290), pNext, sizeof(ModMapEntry_1402f2290));
                pNext->pNext = 0;
            }
            ++DAT_1436e2150;
            return;
        }
        pPrev = pEntry;
        pEntry = pEntry->pNext;
    } while (pEntry != DAT_1436e2158);
}

class Mod : public TESForm
{
public:
    virtual void ClearData();
private:
    void FreeModAssociationArray() const;
public:
    char pad20[0x90];
    BGSTypedKeywordValueArray<4> FilterKeywords; // +0xb0
    BGSTypedKeywordValue<2> pAttachPoint;        // +0xc0
    unsigned char cTargetFormType;               // +0xc2
    unsigned char cMaxRank;                      // +0xc3
    unsigned char cLvlsPerTierScaledOffset;      // +0xc4
    char cPriority;                              // +0xc5
    bool bOptional : 1;                          // +0xc6
    bool bChildrenExclusive : 1;
};

void Mod::ClearData()
{
    bOptional = false;
    bChildrenExclusive = false;
    pAttachPoint.usIndex = 0xffff;
    cTargetFormType = 0;
    cMaxRank = 0;
    cLvlsPerTierScaledOffset = 0;
    cPriority = 0;
    FreeModAssociationArray();
    RemoveModAssociation_1402f2290(this);
    FilterKeywords.Clear();
    TESForm::ClearData();
}

} }
}   // namespace f4m_1402f2290

// @f4 0x1402f23a0
// BGSMod::Attachment::Mod::Load   bgsmod_object.cpp:319
namespace f4m_1402f23b0 {
struct PluginFile
{
    int32_t lastError;
    PluginFile* parent;
    unsigned char threadFileMap[0x30];
    void* pageCache;
    void* lockedFile;
    void* file;
    void* formUserDataBits;
    void* formVersionBits;
    void* formIDBits;
    char filename[260];
    char directory[260];
    char* buffer;
    uint32_t bufferCapacity;
    uint32_t firstCellOffset;
    uint32_t currentCellOffset;
    void* currentCell;
    uint32_t currentReferenceOffset;
    uint32_t formType;
    uint32_t formSize;
    uint32_t formFlags;
    uint32_t formID;
    uint32_t versionControl;
    uint16_t formVersion;
    uint16_t versionControlRevision;
    uint32_t chunkType;
    uint32_t chunkSize;
};

struct FormDataBuffer
{
    unsigned char* data;
    uint32_t size;
    unsigned char* cursor;
    uint16_t version;
};

struct FormConfig
{
    void* keywords;
    uint64_t keywordStorage;
    struct Attachments {
        uint32_t storage, count;
        Attachments() : storage(0), count(0) {}
    } attachments;
    uint8_t flags;
    uint8_t category;
    uint8_t subtype;
    uint8_t hasKeywords;
    uint8_t hasAttachments;
};

struct ScratchChunk
{
    void* data;
};

struct FullNameComponent
{
    void** dispatch;
    const char* name;
};

struct DescriptionComponent
{
    void** dispatch;
    uint64_t descriptionOffset;
    uint64_t descriptionLength;
};

struct ModelComponent
{
    void** dispatch;
    const char* modelPath;
    void* textures;
    void* materials;
    void* alternateTextures;
    uint64_t materialSwap;
    uint64_t colorRemapIndex;
    float colorRemapScale;
};

struct ObjectForm
{
    void** dispatch;
    uint32_t recordFlags;
    uint32_t formID;
    uint64_t formSource;
    uint64_t formMetadata;
};

struct KeywordData
{
    void* keywords;
    uint32_t count;
};

struct AttachParentData
{
    void* parents;
    uint32_t count;
    uint32_t capacity;
    void* parentNames;
};

struct TemplateData
{
    void* templates;
    uint32_t count;
    uint32_t capacity;
};

struct ObjectData
{
    uint16_t types;
    uint8_t category;
    uint8_t soundType;
    uint8_t attachmentType;
    uint8_t templateFlags;
    uint8_t stateFlags;
};

struct LoadableObject : ObjectForm, FullNameComponent, DescriptionComponent, ModelComponent
{
    KeywordData keywords;
    AttachParentData attachParents;
    TemplateData templates;
    ObjectData objectData;

    bool Attachment_Mod_Load(PluginFile* file);
};

extern __declspec(thread) int32_t etMemContextS;

void TESForm_LoadForm(LoadableObject*, PluginFile*);
void TESForm_SetInitialized(LoadableObject*, bool);
int32_t TESFile_GetTESChunk(PluginFile*);
bool TESFile_NextChunk(PluginFile*);
bool TESFile_GetChunkData(PluginFile*, void*, uint32_t);
void TESForm_LoadVMData(LoadableObject*, PluginFile*);
void TESDescription_LoadDescriptionData(DescriptionComponent*, PluginFile*);
void BSStreamer_ScrapAllocator_Allocate(FormDataBuffer*);
void BSStreamer_ScrapAllocator_Free(FormDataBuffer*);
void BSTDataBuffer_FreeBuffer(KeywordData*);
void Mod_Data_Load(FormConfig*, FormDataBuffer*);
void Attachment_Mod_Set(LoadableObject*, FormConfig*);
void BGSTypedKeywordValue_Load(ObjectData*, FormDataBuffer*, LoadableObject*);
void BGSAttachParentArray_Load(AttachParentData*, FormDataBuffer*, LoadableObject*);
void BGSMod_Container_LoadMods(KeywordData*, FormDataBuffer*);
void TESModel_LoadModelChunk(ModelComponent*, PluginFile*);
void MemoryManager_AutoScrapBuffer_ctor(ScratchChunk*, uint64_t, uint64_t);
void MemoryManager_AutoScrapBuffer_dtor(ScratchChunk*);
void TESFullName_LoadFullNameChunk(FullNameComponent*, PluginFile*);
void* Attachment_Mod_AddModAssociationArray(LoadableObject*);
void BGSTypedKeywordValueArray_LoadData(void*, PluginFile*, LoadableObject*);
void Attachment_Mod_SetLooseMod(LoadableObject*, uint64_t);
void BGSTypedKeywordValueArray_LoadData_2(TemplateData*, PluginFile*, LoadableObject*);
void BGSTypedKeywordValue_Load_2(ObjectData*, uint32_t, LoadableObject*);
void BGSAttachParentArray_Load_2(AttachParentData*, PluginFile*, LoadableObject*);
void Template_Items_Load(void*, PluginFile*);
void TESForm_LoadSoundTagComponent(LoadableObject*, PluginFile*);

enum SubrecordType
{
    kVMAD = 0x44414d56,
    kDESC = 0x43534544,
    kMODC = 0x43444f4d,
    kDATA = 0x41544144,
    kNAM1 = 0x314d414e,
    kMODD = 0x44444f4d,
    kMODL = 0x4c444f4d,
    kMODT = 0x54444f4d,
    kMOSD = 0x44534f4d,
    kOBND = 0x444e424f,
    kEDID = 0x44494445,
    kFULL = 0x4c4c5546,
    kMNAM = 0x4d414e4d,
    kLNAM = 0x4d414e4c,
    kFNAM = 0x4d414e46,
    kANAM = 0x4d414e41,
    kPNAM = 0x4d414e50,
    kOBTE = 0x4554424f,
    kOBLT = 0x544c424f,
    kOBML = 0x4c4d424f,
    kMODS = 0x53444f4d,
    kSTCP = 0x50435453,
    kPTRN = 0x4e525450
};

struct AllocationContext
{
    int32_t previous;
    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

bool LoadableObject::Attachment_Mod_Load(PluginFile* file)
{
    TESForm_LoadForm(this, file);
    TESForm_SetInitialized(this, false);

    int32_t chunk = TESFile_GetTESChunk(file);


    typedef void (*ReadComponent)(LoadableObject*, PluginFile*);
    typedef void (*SetEditorID)(LoadableObject*, const char*);
    typedef void* (*GetObjectTemplate)(LoadableObject*);
    while (chunk) {
        switch (chunk) {
        case kVMAD:
            TESForm_LoadVMData(this, file);
            break;
        case kDESC:
            TESDescription_LoadDescriptionData(static_cast<DescriptionComponent*>(this), file);
            break;
        case kMODC: {
            float colorRemap = 0.0f;
            TESFile_GetChunkData(file, &colorRemap, sizeof(colorRemap));
            static_cast<ModelComponent*>(this)->colorRemapScale = colorRemap;
            break;
        }
        case kDATA: {
            const uint32_t size = file->chunkSize;
            if (size > 4) {
                FormDataBuffer buffer;
                buffer.size = size;
                BSStreamer_ScrapAllocator_Allocate(&buffer);
                buffer.cursor = buffer.data;
                buffer.version = file->formVersion;
                TESFile_GetChunkData(file, buffer.data, buffer.size);
                if (file->formVersion < 53)
                    buffer.cursor += 4;
                BSTDataBuffer_FreeBuffer(&keywords);
                FormConfig config = {0, 0, FormConfig::Attachments(), 43, 0, 0, 0, 0};
                Mod_Data_Load(&config, &buffer);
                Attachment_Mod_Set(this, &config);
                BGSTypedKeywordValue_Load(&objectData, &buffer, this);
                BGSAttachParentArray_Load(&attachParents, &buffer, this);
                BGSMod_Container_LoadMods(&keywords, &buffer);
                BSStreamer_ScrapAllocator_Free(&buffer);
            }
            break;
        }
        case kNAM1:
            TESFile_GetChunkData(file, &objectData.templateFlags, sizeof(objectData.templateFlags));
            break;
        case kMODD:
        case kMODL:
        case kMODT:
        case kMOSD:
            TESModel_LoadModelChunk(static_cast<ModelComponent*>(this), file);
            break;
        case kOBND:
            reinterpret_cast<ReadComponent>(ObjectForm::dispatch[43])(this, file);
            break;
        case kEDID: {
            AllocationContext context;
            context.Enter(98);
            ScratchChunk text;
            MemoryManager_AutoScrapBuffer_ctor(&text, file->chunkSize, 8);
            char* name = static_cast<char*>(text.data);
            TESFile_GetChunkData(file, name, file->chunkSize);
            reinterpret_cast<SetEditorID>(ObjectForm::dispatch[59])(this, name);
            MemoryManager_AutoScrapBuffer_dtor(&text);
            context.Leave();
            break;
        }
        case kFULL:
            TESFullName_LoadFullNameChunk(static_cast<FullNameComponent*>(this), file);
            break;
        case kMNAM:
            BGSTypedKeywordValueArray_LoadData(Attachment_Mod_AddModAssociationArray(this), file, this);
            break;
        case kLNAM: {
            uint64_t linkedID = 0;
            uint32_t formID = 0;
            if (TESFile_GetChunkData(file, &formID, sizeof(formID)))
                linkedID = formID;
            Attachment_Mod_SetLooseMod(this, linkedID);
            break;
        }
        case kFNAM:
            BGSTypedKeywordValueArray_LoadData_2(&templates, file, this);
            break;
        case kANAM: {
            uint32_t attachmentID = 0;
            TESFile_GetChunkData(file, &attachmentID, sizeof(attachmentID));
            BGSTypedKeywordValue_Load_2(&objectData, attachmentID, this);
            break;
        }
        case kPNAM:
            BGSAttachParentArray_Load_2(&attachParents, file, this);
            break;
        case kOBTE:
        case kOBLT:
        case kOBML: {
            void* objectTemplate = reinterpret_cast<GetObjectTemplate>(ObjectForm::dispatch[68])(this);
            if (objectTemplate)
                Template_Items_Load(objectTemplate, file);
            break;
        }
        case kMODS: {
            uint32_t materialSwapID = 0;
            TESFile_GetChunkData(file, &materialSwapID, sizeof(materialSwapID));
            static_cast<ModelComponent*>(this)->colorRemapIndex = materialSwapID;
            break;
        }
        case kSTCP:
            TESForm_LoadSoundTagComponent(this, file);
            break;
        case kPTRN:
            reinterpret_cast<ReadComponent>(ObjectForm::dispatch[45])(this, file);
            break;
        }
        if (!TESFile_NextChunk(file))
            break;
        chunk = TESFile_GetTESChunk(file);
    }

    return true;
}
}   // namespace f4m_1402f23b0

// @f4 0x1402f2880
// BGSMod::Attachment::Mod::InitItemImpl   bgsmod_object.cpp:106
namespace f4m_1402f2890 {
class TESFile;  // src: RTTI
class TESObjectMISC;

void SetDwordBitAt10Mask8(uint32_t* a_object, bool a_set);

class TESForm  // src: RTTI
{
public:
	virtual ~TESForm();

	TESFile* GetFile(int32_t a_index);
	static void AddCompileIndex(uint32_t& a_formID, TESFile* a_file);
	static TESForm* GetFormByNumericID(uint32_t a_formID);

	uint64_t unk08;      // 08
	uint32_t formFlags;  // 10
	uint32_t formID;     // 14
};

namespace BGSMod
{
	namespace Attachment
	{
		class Mod;
	}

	class Container  // src: RTTI
	{
		friend class Attachment::Mod;

	protected:
		void Init(TESForm* a_owner);
	};
}

class TESObjectMISC : public TESForm  // src: RTTI
{
public:
	void SetDefaultMod(BGSMod::Attachment::Mod* a_mod);
};

class TESFullName  // src: RTTI
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08(uint32_t a_arg);  // 40

	BSFixedString fullName;  // 08
};

namespace BGSMod
{
	namespace Attachment
	{
		class Mod : public TESForm  // src: RTTI
		{
		public:
			TESObjectMISC* GetLooseMod() const;
			void SetLooseMod(TESObjectMISC* a_misc);
			void Attachment_Mod_InitItemImpl();

			bool IsInitialized() const { return ((formFlags >> 3) & 1) != 0; }
			bool HasNameFlag() const { return ((formFlags >> 7) & 1) != 0; }

			uint8_t     unk18[0x30];
			TESFullName name;       // 48
			uint8_t     unk58[0x30];
			Container   container;  // 88
		};
	}
}

void BGSMod::Attachment::Mod::Attachment_Mod_InitItemImpl()
{
	if (IsInitialized())
		return;
	container.Init(this);
	TESObjectMISC* looseMod = GetLooseMod();
	if (looseMod) {
		uint32_t formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(looseMod));
		if (formID) {
			AddCompileIndex(formID, GetFile(-1));
			looseMod = dynamic_cast<TESObjectMISC*>(GetFormByNumericID(formID));
		}
		if (looseMod) {
			looseMod->formFlags |= 0x80;
			looseMod->SetDefaultMod(this);
		}
		SetLooseMod(looseMod);
	}
	if (HasNameFlag() && name.fullName.QLength())
		name.Unk08(0);
	SetDwordBitAt10Mask8(reinterpret_cast<uint32_t*>(this), true);
}
}   // namespace f4m_1402f2890

// @f4 0x1402f2970
// BGSMod::Attachment::Mod::CalculateRankForPlayerMadeMod   bgsmod_object.cpp:991
namespace f4m_1402f2980 {
class BGSKeyword;
class TBO_InstanceData;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() const { return (size == 0) ? NULL : static_cast<T*>(data); }
    T* end() const { return (size == 0) ? NULL : static_cast<T*>(data) + size; }
};

class TESObject : public TESForm {
};

namespace BGSMod {
    namespace Template {
        class Items : public BaseFormComponent {
        public:
            void* aData[3];
        };
    }

    class Container {
    public:
        void* pEntries;
        unsigned int uiCount;
    };

    namespace Attachment {
        class Mod;
    }
}

class BGSPreviewTransform {
public:
    void* pTransform;
    void* pPad;
};

class BGSSoundTagComponent : public BaseFormComponent {
};

class TESBoundObject : public TESObject {
public:
    struct BOUND_DATA {
        short sBoundMin[3];
        short sBoundMax[3];
    };

    BOUND_DATA BoundData;
    BGSMod::Template::Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase() {}
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);

    BGSKeyword** pKeywordsA;
    unsigned int uiNumKeywords;
};

class BGSKeyword : public TESForm {
};

struct BSString {
    const char* pData;
    unsigned short usLen;
    unsigned short usMaxLen;
};

class TESGlobal : public TESForm {
public:
    BSString FormEditorID;
    float fValue;
};

class BGSListForm : public TESForm {
public:
    TESForm* GetItemAtIndex(unsigned int auiIndex);
    unsigned int QSizeOfArray() const;

    BSTArray<TESForm*, BSTArrayHeapAllocator> ArrayOfForms;
    BSTArray<unsigned int, BSTArrayHeapAllocator>* pScriptAddedTempFormA;
    unsigned int iScriptAddedFormCount;
};

template <int Type>
class BGSTypedKeywordValue {
public:
    unsigned short usKeywordIndex;
};

template <int Type>
class BGSTypedKeywordValueArray {
public:
    bool HasKeyword(BGSKeyword* apKeyword) const;

    BGSTypedKeywordValue<Type>* pArray;
    unsigned int uiSize;
};

class TESFullName : public BaseFormComponent {
public:
    const char* cFullName;
};

class TESDescription : public BaseFormComponent {
public:
    unsigned int uiFileOffset;
    unsigned int uiChunkOffset;
    void* pText;
};

class BGSModelMaterialSwap : public BaseFormComponent {
public:
    void* aData[7];
};

class BGSAttachParentArray : public BaseFormComponent {
public:
    BGSTypedKeywordValueArray<2> Keywords;
};

class BGSMod::Attachment::Mod :
    public TESForm,
    public TESFullName,
    public TESDescription,
    public BGSModelMaterialSwap,
    public BGSMod::Container {
public:
    static unsigned char CalculateRankForPlayerMadeMod(const TESBoundObject& arObject, const BGSMod::Attachment::Mod& arMod);

    BGSAttachParentArray AttachParents;
    BGSTypedKeywordValueArray<4> FilterKeywords;
    BGSTypedKeywordValue<2> pAttachPoint;
    unsigned char cTargetFormType;
    unsigned char cMaxRank;
    unsigned char cLvlsPerTierScaledOffset;
    char cPriority;
    bool bOptional : 1;
    bool bChildrenExclusive : 1;
};

extern BGSListForm* DAT_1458e3018;
extern BGSListForm* DAT_1458e3050;
extern const unsigned int DAT_1436e1fe0;

// src: PC_PDB_2019 0x1402f2980
unsigned char BGSMod::Attachment::Mod::CalculateRankForPlayerMadeMod(const TESBoundObject& arObject, const BGSMod::Attachment::Mod& arMod) {
    unsigned int uiRank = 0;
    BGSListForm* pKeywordList = DAT_1458e3018;
    BGSListForm* pGlobalList = DAT_1458e3050;

    if (pKeywordList && pGlobalList && pKeywordList->QSizeOfArray() == pGlobalList->QSizeOfArray()) {
        BGSKeywordForm* pKeywordForm = BGSKeywordForm::GetFormAsKeywordForm(const_cast<TESBoundObject*>(&arObject));
        unsigned int uiIndex = 0;
        TESForm** pIt = pKeywordList->ArrayOfForms.begin();
        TESForm** pEnd = pKeywordList->ArrayOfForms.end();
        for (; pIt != pEnd; ++pIt, ++uiIndex) {
            TESForm* pForm = *pIt;
            if (pForm && pForm->cFormType == 4) {
                BGSKeyword* pKeyword = static_cast<BGSKeyword*>(pForm);
                TESForm* pGlobalForm = pGlobalList->GetItemAtIndex(uiIndex);
                if (pGlobalForm && pGlobalForm->cFormType == 0xB) {
                    if (pKeywordForm && pKeywordForm->HasKeyword(pKeyword, NULL)) {
                        uiRank += static_cast<int>(static_cast<TESGlobal*>(pGlobalForm)->fValue);
                    } else if (arMod.FilterKeywords.HasKeyword(pKeyword)) {
                        uiRank += static_cast<int>(static_cast<TESGlobal*>(pGlobalForm)->fValue);
                    }
                }
            }
        }
    }

    unsigned int uiMax = (uiRank < DAT_1436e1fe0) ? uiRank : DAT_1436e1fe0;
    return static_cast<unsigned char>((uiMax > 1) ? uiMax : 1);
}
}   // namespace f4m_1402f2980

// @f4 0x1402f2ab0
// BGSMod::Attachment::Mod::FindModsForLooseMod   bgsmod_object.cpp:1031
namespace f4m_1402f2ac0 {
uint64_t TESDataHandler_ForEachFormOfType(uint64_t, uint32_t, uint64_t);

extern uint64_t DAT_1458cf080;

void Attachment_Mod_FindModsForLooseMod(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    if (arg1 == 0) {
        return;
    }
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1a);
    if (value1 != 0x23) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if ((static_cast<uint8_t>((value2 >> 7)) & 1) == 0) {
        return;
    }
    localState1.value1 = arg1;
    const uint64_t value4 = DAT_1458cf080;
    localState1.value2 = arg2;
    TESDataHandler_ForEachFormOfType(value4, 0x90, reinterpret_cast<uintptr_t>(&localState1));
    return;
}
}   // namespace f4m_1402f2ac0

// @f4 0x1402f2b00
// BGSMod::Attachment::Mod::CalculateModRank   bgsmod_object.cpp:1073
namespace f4m_1402f2b10 {
class BGSKeyword;
template <class First, class Second> struct BSTTuple;
class BGSMaterialSwap;

// src: reasoned, object template component lookup by chunk ID.
extern "C" BaseFormComponent* TESForm_GetFormComponent(TESForm* apForm, unsigned int auiSignature);

namespace BSRandom
{
    // src: PC_PDB_2019 0x141b12de0
    int Int(int aiMin, int aiMax);
}

// src: reasoned, default tier spacing, spacing increment, roll widths, and rank limit.
extern "C" unsigned int DAT_1436e1f80;
extern "C" unsigned char DAT_1436e1f98;
extern "C" SETTING_VALUE DAT_1436e1fb0;
extern "C" SETTING_VALUE DAT_1436e1fc8;
extern "C" unsigned char DAT_1436e1fe0;

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{};

// src: PC_PDB_2019, instance filter layout.
struct INSTANCE_FILTER
{
    unsigned int uiLevelOverride;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bEpic;
    BSScrapArray<BSTTuple<BGSKeyword*, unsigned int>> KeywordChanceA;
};

// src: reasoned, form components and sizes from the Mod layout.
class TESFullName : public BaseFormComponent
{
    BSFixedString cFullName;
};

class TESDescription : public BaseFormComponent
{
    TESFile* pDescriptionFile;
    unsigned int uiDescriptionOffset;
    unsigned int uiDescriptionText;
};

class BGSModelMaterialSwap : public BaseFormComponent
{
    BSFixedString cModel;
    const void* pTextureFiles;
    const void* pModelMaterials;
    const void* pModelAddons;
    unsigned int uiModelFlags;
    BGSMaterialSwap* pMaterialSwap;
    float fColorRemappingIndex;
};

class BGSAttachParentArray : public BaseFormComponent
{
    BGSKeyword** pKeywords;
    unsigned int uiKeywordCount;
};

template <int Kind>
class BGSTypedKeywordValue
{
    unsigned short sKeywordIndex;
};

template <int Kind>
class BGSTypedKeywordValueArray
{
    BGSTypedKeywordValue<Kind>* pKeywords;
    unsigned int uiKeywordCount;
};

namespace BGSMod
{
    // src: reasoned, attachment and property data for a mod container.
    class Container
    {
        struct Data;
        Data* pData;
        TESForm* pForm;
    };

    namespace Attachment
    {
        // src: PC_PDB_2019, Mod layout.
        class Mod : public TESForm,
                    public TESFullName,
                    public TESDescription,
                    public BGSModelMaterialSwap,
                    public Container
        {
            BGSAttachParentArray AttachParents;
            BGSTypedKeywordValueArray<4> FilterKeywords;
            BGSTypedKeywordValue<2> pAttachPoint;
            unsigned char cTargetFormType;
            unsigned char cMaxRank;
            unsigned char cLvlsPerTierScaledOffset;
            char cPriority;
            bool bOptional : 1;
            bool bChildrenExclusive : 1;

        public:
            static unsigned char CalculateModRank(
                TESForm* apForm, Mod& arMod, const INSTANCE_FILTER& arFilter, bool abEpic);
        };
    }
}

// src: reasoned, level threshold obtained by summing the tier lengths.
static inline unsigned int GetLevelThreshold(
    unsigned char acRank, int aiLevelsPerTier, unsigned char acScaledOffset)
{
    unsigned int uiThreshold = 0;
    unsigned char cRank = acRank;
    if (acRank > 1)
        uiThreshold = aiLevelsPerTier * (acRank - 1);
    if (acRank > 2)
    {
        do
        {
            uiThreshold += acScaledOffset * (cRank-- - 2);
        } while (cRank > 2);
    }
    return uiThreshold;
}

// src: reasoned, random rank within the tiers below the limit, at least 1.
static inline unsigned char RollRank(unsigned char cRankLimit, unsigned char cTiers)
{
    if (cTiers != 0 && cRankLimit != 0)
    {
        const unsigned char cRoll = static_cast<unsigned char>(BSRandom::Int(cRankLimit - cTiers, cRankLimit) + 1);
        if (cRoll > 1)
            return cRoll;
    }
    return 1;
}

// src: PC_PDB_2019 0x1402f2b10
unsigned char BGSMod::Attachment::Mod::CalculateModRank(
    TESForm* apForm, Mod& arMod, const INSTANCE_FILTER& arFilter, bool abEpic)
{
    unsigned char cResult = 1;
    // src: modding community, form flag for a non-playable object mod.
    if (!(static_cast<unsigned char>(arMod.iFormFlags >> 7) & 1))
    {
        const BaseFormComponent* pComponent = apForm ? TESForm_GetFormComponent(apForm, 'TJBO') : 0;
        unsigned int uiLevel = arFilter.uiLevelOverride;
        if (!pComponent || arFilter.cTierStartLevel == 0 || uiLevel >= arFilter.cTierStartLevel)
        {
            if (pComponent)
                uiLevel -= arFilter.cTierStartLevel;

            unsigned char cAltLevels = arFilter.cAltLevelsPerTier;
            int iPerTier = DAT_1436e1f80;
            if (cAltLevels != 0)
                iPerTier = cAltLevels;

            unsigned char cScaledOffset = DAT_1436e1f98;
            unsigned char cMaxRank = DAT_1436e1fe0;
            if (arMod.cLvlsPerTierScaledOffset != 0)
                cScaledOffset = arMod.cLvlsPerTierScaledOffset;
            if (arMod.cMaxRank != 0)
                cMaxRank = arMod.cMaxRank;

            if (cMaxRank != 0)
            {
                unsigned int uiThreshold = GetLevelThreshold(cMaxRank, iPerTier, cScaledOffset);
                if (uiThreshold > uiLevel)
                {
                    unsigned int uiRankThreshold;
                    do
                    {
                        if (cMaxRank == 0)
                            break;
                        --cMaxRank;
                        uiRankThreshold = GetLevelThreshold(cMaxRank, iPerTier, cScaledOffset);
                    } while (uiRankThreshold > uiLevel);
                }
            }

            unsigned int uiTiersBelow = DAT_1436e1fb0.i;
            unsigned char cRankLimit = cMaxRank <= 1 ? 1 : cMaxRank;
            if (abEpic)
                uiTiersBelow = DAT_1436e1fc8.i;

            unsigned char cTiers = cRankLimit;
            if (static_cast<unsigned char>(uiTiersBelow) < cRankLimit)
                cTiers = static_cast<unsigned char>(uiTiersBelow);
            cResult = RollRank(cRankLimit, cTiers);
        }
    }
    return cResult;
}
}   // namespace f4m_1402f2b10

// @f4 0x1402f2c90
// BGSMod::Attachment::Mod::GetRankSuffix   bgsmod_object.cpp:1124
namespace f4m_1402f2ca0 {
struct Entry_1402f2ca0 {
    void* pad;
    void* value;
};

extern Entry_1402f2ca0* DAT_1436e1f20[11];
extern void* DAT_1436e2100;

void* Attachment_Mod_GetRankSuffix(uint32_t index)
{
    void* result = DAT_1436e2100;
    if (index <= 10)
        result = DAT_1436e1f20[index]->value;
    return result;
}
}   // namespace f4m_1402f2ca0

// @f4 0x1402f2cc0
// BGSMod::Attachment::Mod::Queue   bgsmod_object.cpp:440
namespace f4m_1402f2cd0 {
// BaseFormComponent  // src: PDB 1.10.155
struct BaseFormComponent
{
    void* __vftable;
};

// TESModel  // src: PDB 1.10.155
struct TESModel : BaseFormComponent
{
    BSFixedString cModel;
    void* pTexturesA;
    void* pMaterialsA;
    void* pAddonsA;
    unsigned char uiNumTextures;
    unsigned char uiNumTexturesSRGB;
    unsigned char uiNumAddons;
    unsigned char NumMaterials;
    unsigned char cFlags;
};

// BGSModelMaterialSwap  // src: PDB 1.10.155
struct BGSModelMaterialSwap : TESModel
{
    void* pSwapForm;
    float fColorRemappingIndex;
};

// BGSMod::Attachment::Mod  // src: PDB 1.10.155
struct BGSModAttachmentMod
{
    char pad0[0x48];
    BGSModelMaterialSwap materialSwap;
};

// BSModelDB::DBTraits::ArgsType  // src: PDB 1.10.155
struct ModelArgs
{
    int eLODFadeMult;
    unsigned int uiLoadLevel;
};

// BSFixedString::QLength  // src: PDB 1.10.155
int BSFixedString_QLength(BSFixedString* apString);

// TESModelDB::TESQueuedHandles::AddRequest  // src: PDB 1.10.155
void TESModelDB_TESQueuedHandles_AddRequest(void* apQueue, void* apModel, ModelArgs* apArgs);

// TESModel::QueueAddons  // src: PDB 1.10.155
void TESModel_QueueAddons(void* apModel, void* apQueue, unsigned int auiLoadLevel);

// BGSMod::Attachment::Mod::GetFirstPersonModel  // src: PDB 1.10.155
bool Attachment_Mod_GetFirstPersonModel(BGSModAttachmentMod* apMod, char* apName, unsigned int auiSize);

// BGSMod::Attachment::Mod::GetHighResLODModel  // src: PDB 1.10.155
bool Attachment_Mod_GetHighResLODModel(BGSModAttachmentMod* apMod, char* apName, unsigned int auiSize);

// TESModelDB::ExistsIn  // src: PDB 1.10.155
bool TESModelDB_ExistsIn(const char* apName);

// TESModel::TESModel  // src: PDB 1.10.155
void TESModel_ctor(TESModel* apModel);

// TESModel::SetModel  // src: PDB 1.10.155
void TESModel_SetModel(TESModel* apModel, const char* apName);

// TESModel::~TESModel  // src: PDB 1.10.155
void TESModel_dtor(TESModel* apModel);

// BGSMod::Attachment::Mod::Queue  // src: PDB 1.10.155
int Attachment_Mod_Queue(BGSModAttachmentMod* this_, void* arQueue, ModelArgs* arArgs, bool aForPlayer)
{
    TESModel model;
    char name[0x110];
    int result = 0;
    void* materialSwap = nullptr;

    if (BSFixedString_QLength(&this_->materialSwap.cModel) != 0)
    {
        if (this_ != nullptr)
            materialSwap = &this_->materialSwap;

        TESModelDB_TESQueuedHandles_AddRequest(arQueue, materialSwap, arArgs);
        TESModel_QueueAddons(&this_->materialSwap, arQueue, arArgs->uiLoadLevel);

        if (aForPlayer)
        {
            if ((Attachment_Mod_GetFirstPersonModel(this_, name, 0x104) && TESModelDB_ExistsIn(name)) ||
                (Attachment_Mod_GetHighResLODModel(this_, name, 0x104) && TESModelDB_ExistsIn(name)))
            {
                TESModel_ctor(&model);
                TESModel_SetModel(&model, name);
                TESModelDB_TESQueuedHandles_AddRequest(arQueue, &model, arArgs);
                TESModel_dtor(&model);
            }
        }
        result = 1;
    }
    return result;
}
}   // namespace f4m_1402f2cd0

// @f4 0x1402f2de0
// BGSMod::Attachment::Mod::Queue   bgsmod_object.cpp:475
namespace f4m_1402f2df0 {
class QueuedFile
{
public:
    virtual ~QueuedFile();
    char queueState[0x28];
    long refCount;
    void* pQueueNext;
    void* pQueuePrev;
    QueuedFile* pParent;
};

class TESModel
{
public:
    TESModel() throw();
    virtual ~TESModel() throw();
    virtual const char* GetModel() const;
    virtual void SetModel(const char* apModel) throw();
    void QueueAddons(QueuedFile* apParent, unsigned int auiLoadLevel) const throw();

    BSFixedString cModel;
    void* pTexturesA;
    void* pMaterialsA;
    unsigned int* pAddonsA;
    unsigned char uiNumTextures;
    unsigned char uiNumTexturesSRGB;
    unsigned char uiNumAddons;
    unsigned char NumMaterials;
    unsigned char cFlags;
};

struct BSModelDB
{
    struct DBTraits
    {
        struct ArgsType
        {
            int lod;
            unsigned int loadLevel;
            unsigned char prepareAfterLoad : 1, faceGenModel : 1, useErrorMarker : 1, performProcess : 1, createFadeNode : 1, loadTextures : 1;
            ArgsType(int aLod = 0, unsigned int aLoadLevel = 0, bool aPrepare = true, bool aFaceGen = false, bool aErrorMarker = true,
                bool aProcess = true, bool aFade = false, bool aTextures = true)
                : lod(aLod), loadLevel(aLoadLevel), prepareAfterLoad(aPrepare), faceGenModel(aFaceGen), useErrorMarker(aErrorMarker),
                  performProcess(aProcess), createFadeNode(aFade), loadTextures(aTextures)
            {
            }
        };
    };
};

namespace TESModelDB
{
class TESQueuedHandles : public QueuedFile
{
public:
    void AddRequest(TESModel* apTESModel, const BSModelDB::DBTraits::ArgsType& arArgs) throw();
};
bool ExistsIn(const char* apNameText) throw();
}

struct BSTSmartPointerGamebryoRefCount;
template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* operator->() const { return ptr; }
    T* ptr;
};

template <class T>
class BSAutoQueuedResourceCollection
{
public:
    const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount>& operator->() throw();
    BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spCollection;
    QueuedFile* pParentFile;
    unsigned int ePriority;
};

class TESFullName
{
public:
    virtual ~TESFullName();
    BSFixedString cFullName;
};

class TESDescription
{
public:
    virtual ~TESDescription();
    void* pDescriptionData;
    unsigned int uiDescriptionLength;
    unsigned int uiDescriptionFlags;
};

class BGSModelMaterialSwap : public TESModel
{
public:
    void* pMaterialSwap;
    void* pMaterialSwapExtra;
    void* pMaterialSwapFlags;
    void* pMaterialSwapRoot;
};

namespace BGSMod
{
namespace Attachment
{
class Mod : public TESForm, public TESFullName, public TESDescription, public BGSModelMaterialSwap
{
public:
    unsigned int Queue(BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles>& arQueue, BSModelDB::DBTraits::ArgsType& arArgs, bool abForPlayer);
    char GetFirstPersonModel(char* asBuffer, unsigned int auiBufferSize) throw();
    bool GetHighResLODModel(char* asBuffer, unsigned int auiBufferSize) const throw();
};

// src: PC_PDB_2019 0x1402f2df0
unsigned int Mod::Queue(BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles>& arQueue, BSModelDB::DBTraits::ArgsType& arArgs, bool abForPlayer)
{
    unsigned int uiResult = 0;
    if (cModel.QLength()) {
        arQueue->AddRequest(this, BSModelDB::DBTraits::ArgsType());
        QueueAddons(arQueue->pParent, arArgs.loadLevel);
        if (abForPlayer) {
            char highResLODBuffer[260];
            if ((GetFirstPersonModel(highResLODBuffer, 260) && TESModelDB::ExistsIn(highResLODBuffer))
                || (GetHighResLODModel(highResLODBuffer, 260) && TESModelDB::ExistsIn(highResLODBuffer))) {
                TESModel firstModel;
                firstModel.SetModel(highResLODBuffer);
                arQueue->AddRequest(&firstModel, BSModelDB::DBTraits::ArgsType());
                firstModel.QueueAddons(arQueue->pParent, arArgs.loadLevel);
            }
        }
        uiResult = 1;
    }
    return uiResult;
}
}
}
}   // namespace f4m_1402f2df0

// @f4 0x1402f3280
// BGSMod::Attachment::Mod::Attach3D   bgsmod_object.cpp:555
namespace f4m_1402f3290 {
class NiNode;
class NiAVObject;

class ModelObject
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual NiNode* GetAsNode();
};

class BGSModelMaterialSwap
{
public:
    void SwapMaterials(NiAVObject* apObject) const;
};

namespace BGSMod { namespace Attachment {

class LoadData
{
public:
    char pad000[8];
    ModelObject* stack[100];        // 0x008
    char pad328[0x338 - 0x328];
    NiNode* pRoot;                  // 0x338
    char pad340[4];
    uint32_t uiStackIndex;          // 0x344
};

class Mod
{
public:
    uint32_t Attach3D(LoadData& arData, const char* apSuffix) const;

private:
    uint32_t Attach3D(NiNode* apParent, NiNode* apChild, const char* apSuffix) const;

    char pad00[0x48];
    BGSModelMaterialSwap materialSwap;  // 0x48
    BSFixedString attachName;           // 0x50
};

struct Attach3DFunctor
{
    NiNode** pChild;
    uint32_t* pAttached;
    const Mod* pMod;
    const char** pSuffix;
};

void Attachment_LoadDataT_ForEachStackEntry(LoadData* arData, Attach3DFunctor* functor);

// src: PC_PDB_2019 0x1402f3290
uint32_t Mod::Attach3D(LoadData& arData, const char* apSuffix) const
{
    uint32_t uiattached = 0;
    if (attachName.QLength() != 0)
    {
        uint32_t index = arData.uiStackIndex;
        arData.uiStackIndex = index + 1;
        ModelObject* pchild = arData.stack[index];
        if (pchild)
        {
            NiNode* a = pchild->GetAsNode();
            if (a)
            {
                materialSwap.SwapMaterials((NiAVObject*)a);
                uiattached = Attach3D(arData.pRoot, a, apSuffix);
                if (!uiattached)
                {
                    Attach3DFunctor functor = { &a, &uiattached, this, &apSuffix };
                    Attachment_LoadDataT_ForEachStackEntry(&arData, &functor);
                }
            }
        }
    }
    return uiattached;
}

}}
}   // namespace f4m_1402f3290

// @f4 0x1402f3560
// BGSMod::Attachment::Mod::Attach3D   bgsmod_object.cpp:513
namespace f4m_1402f3570 {
extern "C" int BSFixedString_QLength(void* self);
extern "C" char TESObjectREFR_HasAddonFlags(void* self);
extern "C" char BSConnectPoint_Connect(void* self);
extern "C" void TESObjectREFR_AddAddonNodes(void* self);

struct Cls_1402f3570 {
    uint8_t unk00[0x14];
    uint32_t unk14;
    uint8_t unk18[0x38];
};

struct Stack_1402f3570 {
    void* unk00;
    void* unk08;
    void* unk10;
    uint32_t unk18;
    uint8_t unk1c;
};

extern "C" int Attachment_Mod_Attach3D(Cls_1402f3570* self, void* a, void* b, void* c)
{
    int result;
    if (BSFixedString_QLength(&self->unk18[0x38]) != 0) {
        Stack_1402f3570 stack;
        stack.unk00 = a;
        stack.unk08 = b;
        stack.unk10 = c;
        stack.unk1c = 1;
        stack.unk18 = self->unk14;
        char r = TESObjectREFR_HasAddonFlags(b);
        if (BSConnectPoint_Connect(&stack) != 0) {
            if (r != 0) {
                TESObjectREFR_AddAddonNodes(b);
            }
            result = 1;
        } else {
            result = 0;
        }
    } else {
        result = 0;
    }
    return result;
}
}   // namespace f4m_1402f3570

// @f4 0x1402f3600
// BGSMod::Attachment::Mod::AddModAssociationArray   bgsmod_object.cpp:928
namespace f4m_1402f3610 {
// addr: 0x1402f3610
// src: PC_PDB_2019 0x1402f3610
// src: Fallout 4 PC_PDB_2019 0x1402f3610

extern "C" {
void* Attachment_Mod_GetModAssociationArray(const void*);
void MemoryManager_UpdateInitState(char*, unsigned int*);
void* MemoryManager_Allocate(char*, unsigned __int64, unsigned int, bool);
void BSCRC32_GenerateCRC(unsigned int&, unsigned __int64, unsigned int);
bool BSTScatterTableKernel_SetAt(void*, void*, unsigned int, const void* const&, void* const&, void*&);
void BSTScatterTableBase_Rehash(void*);
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void* DAT_1436e2138;
extern char DAT_1436e2118[];
}

void* Attachment_Mod_AddModAssociationArray(const void* apThis)
{
    void* existing = Attachment_Mod_GetModAssociationArray(apThis);
    if (existing)
        return existing;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    void* p = MemoryManager_Allocate(DAT_1438cc980, 0x10, 0, false);
    void* pref;
    if (p)
    {
        char* q = (char*)p;
        q[0] = q[1] = q[2] = q[3] = q[4] = q[5] = q[6] = q[7] = 0;
        q[8] = q[9] = q[10] = q[11] = 0;
        pref = p;
    }
    else
    {
        p = 0;
        pref = 0;
    }
    const void* thisCopy = apThis;
    unsigned int crc;
    BSCRC32_GenerateCRC(crc, (unsigned __int64)apThis, 0);
    unsigned int hash = crc;
    char functor;
    while (!BSTScatterTableKernel_SetAt(DAT_1436e2118, DAT_1436e2138, hash, thisCopy, pref, (void*&)functor))
        BSTScatterTableBase_Rehash(DAT_1436e2118);
    return p;
}
}   // namespace f4m_1402f3610

// @f4 0x1402f3720
// BGSMod::Attachment::Mod::GetModAssociationArray   bgsmod_object.cpp:942
namespace f4m_1402f3730 {
namespace BGSMod {
namespace Attachment {
// src: RTTI (class key)
class Mod;
}
}

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the mod to its association array hash table.  src: reasoned (key, value, next: 24 bytes)
struct ModAssociationEntry {
    const BGSMod::Attachment::Mod* key;
    void* value;
    ModAssociationEntry* next;
};

// A hash table from mod to its association array.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct ModAssociationMap {
    ModAssociationEntry* Find(const BGSMod::Attachment::Mod* const& key) const
    {
        uint32_t hash;
        BSCRC32::BSCRC32_GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        ModAssociationEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    ModAssociationEntry* sentinel;
    uint64_t pad20;
    ModAssociationEntry* entries;
};

// The mod to its association array table.  src: reasoned (read by the getter below)
extern ModAssociationMap BGSMod_Attachment_AllModAssociationsMap;

namespace BGSMod {
namespace Attachment {
// An object mod.  src: RTTI
class Mod {
public:
    void* GetModAssociationArray() const;
};
}
}

// The association array of this mod (its type is not known yet), or none.  src: modding community (Buffout 4 PDB)
void* BGSMod::Attachment::Mod::GetModAssociationArray() const
{
    void* result = 0;
    ModAssociationEntry* entry = BGSMod_Attachment_AllModAssociationsMap.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace f4m_1402f3730

// @f4 0x1402f37a0
// BGSMod::Attachment::Mod::FreeModAssociationArray   bgsmod_object.cpp:952
namespace f4m_1402f37b0 {
namespace BGSMod {
namespace Attachment {
class Mod {
public:
  void FreeModAssociationArray() const;
};
}
}
template <int N> class BGSTypedKeywordValueArray;
class TESObjectMISC;
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
extern void BSCRC32_GenerateCRC(unsigned &, unsigned __int64, unsigned);
extern void *BGSTypedKeywordValueArray_scalar_deleting_destructor(BGSTypedKeywordValueArray<5> *self, unsigned int arg0);
extern void BSTScatterTableKernel_NoOpFunctor(const BGSMod::Attachment::Mod *const &, BGSTypedKeywordValueArray<5> *const &);

struct Entry {
  const BGSMod::Attachment::Mod *key;
  BGSTypedKeywordValueArray<5> *value;
  Entry *next;
};
struct ModTable {
  unsigned allocator, capacity;
  struct Availability {
    unsigned freeCount, freeIndex;
  } availability;
  Entry *sentinel;
  void *context;
  Entry *entries;
  static unsigned Hash(const BGSMod::Attachment::Mod *const &key) {
    unsigned hash;
    BSCRC32_GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
    return hash;
  }
  bool Get(const BGSMod::Attachment::Mod *const &key, BGSTypedKeywordValueArray<5> *&value) const {
    unsigned hash = Hash(key);
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + (hash & (capacity - 1));
      if (e && e->next) {
        do {
          if (e->key == key) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
  void resetFreeSlots() {
    availability.freeCount = 0;
    availability.freeIndex = 0;
  }
};
extern ModTable DAT_1436e2118;

// src: PC_PDB_2019 0x1402f37b0
void BGSMod::Attachment::Mod::FreeModAssociationArray() const {
  ModTable &table = DAT_1436e2118;
  BGSTypedKeywordValueArray<5> *pArray = 0;
  if (table.Get(this, pArray) && pArray) {
    BGSTypedKeywordValueArray_scalar_deleting_destructor(pArray, 1);
    unsigned hash = ModTable::Hash(this);
    if (table.entries) {
      Entry *cursor = table.entries + (hash & (table.capacity - 1));
      if (cursor->next) {
        Entry *previous = 0;
        do {
          if (cursor->key == this) {
            Entry *next = cursor->next;
            if (next == table.sentinel) {
              if (previous)
                previous->next = table.sentinel;
              cursor->next = 0;
            } else {
              cursor->next = 0;
              memcpy_s(cursor, sizeof(*cursor), next, sizeof(*next));
              next->next = 0;
            }
            ++table.availability.freeCount;
            break;
          }
          previous = cursor;
          cursor = cursor->next;
        } while (cursor != table.sentinel);
      }
    }
    if (table.capacity == table.availability.freeCount) {
      if (table.entries) {
        Entry *e = table.entries;
        unsigned left = table.capacity;
        while (left--) {
          if (e->next) {
            BSTScatterTableKernel_NoOpFunctor(e->key, e->value);
            e->next = 0;
          }
          ++e;
        }
        Entry *buffer = table.entries;
        if (DAT_1438cce00 != 2)
          MemoryManager_UpdateInitState(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, buffer, false);
        table.entries = 0;
        table.capacity = 0;
      } else {
        table.capacity = 0;
      }
      table.resetFreeSlots();
    }
  }
}
}   // namespace f4m_1402f37b0

// @f4 0x1402f3980
// BGSMod::DetachParentsAddedByNode   bgsmod_object.cpp:1151
namespace f4m_1402f3990 {
uint64_t BSVisit_TraverseScenegraphAVObjects(uint64_t, uint64_t);

uint64_t BGSMod_DetachParentsAddedByNode(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    outputValue1 = arg2;
    const uint64_t callResult1 = BSVisit_TraverseScenegraphAVObjects(value1, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}
}   // namespace f4m_1402f3990

// @f4 0x1402f3a00
// <lambda_1f42233bb47c3274b21e0a3e344b7c0e>::operator()   bgsmod_object.cpp:575
namespace f4m_1402f3a10 {
typedef uint64_t (*StoredCallback1)(uint64_t);
uint64_t Attachment_Mod_Attach3D(uint64_t, uint64_t, uint64_t, uint64_t);

bool lambda_1f42233b_op_call(uint64_t *argument1,int64_t *argument2)

{
  uint32_t value1;
  int64_t value2;
  
  if (argument2 != (int64_t *)0x0) {
    value2 = (*reinterpret_cast<const StoredCallback1*>((*argument2 + 0x20)))((uint64_t)(argument2));
    if ((value2 != 0) && (value2 != *(int64_t *)*argument1)) {
      value1 = (uint32_t)(Attachment_Mod_Attach3D((uint64_t)(argument1[2]),(uint64_t)(value2),(uint64_t)(*(int64_t *)*argument1),(uint64_t)(*(uint64_t *)argument1[3])));
      *(uint32_t *)argument1[1] = value1;
    }
  }
  return *(int *)argument1[1] == 0;
}
}   // namespace f4m_1402f3a10

// @f4 0x1402f3a80
// <lambda_65fe0648fdaff61adedea768b22b7798>::operator()   bgsmod_object.cpp:753
namespace f4m_1402f3a90 {
struct TestedItem;
struct TestContext;
struct TestArgument;

TestArgument* ExtraDataList_GetInstanceData(TestContext* context);

// Interface whose second virtual decides whether an item passes.
struct ItemFilter
{
    virtual void Release();
    virtual bool Accepts(TestedItem* item, TestArgument* argument);
};

// Object that carries the filter interface after its own vtable.
struct FilterOwner
{
    void* vtable;
    ItemFilter filter;
};

// Visitor that records whether every visited item passes the owner's filter.
struct FilterVisitor
{
    bool* result;
    FilterOwner** owner;
    TestContext* context;

    uint32_t lambda_65fe0648_op_call(TestedItem* item);
};

// A missing item counts as passing; returns 1 to keep visiting while it holds.
uint32_t FilterVisitor::lambda_65fe0648_op_call(TestedItem* item)
{
    *result = !item || (*owner)->filter.Accepts(item, ExtraDataList_GetInstanceData(context));
    return *result != false;
}
}   // namespace f4m_1402f3a90

// @f4 0x1402f3b20
// <lambda_abce33126c5e0df7948b423dcf7e805f>::operator()   bgsmod_object.cpp:775
namespace f4m_1402f3b30 {
// src: reasoned name. Per-form callback: looks up the form's 'APPA' data and records whether its keyword list holds
// the keyword picked by the owner's index (+0xc0, form-list type 2); keeps iterating until one is found.

struct TESForm;
struct KeywordList;
struct BGSKeyword;

struct AppaData
{
    void* unk00;
    KeywordList* keywords;        // 08: start of the keyword list
};

AppaData* TESForm_GetFormComponent(TESForm* form, uint32_t signature);
BGSKeyword* BGSKeyword_GetTypedKeywordByIndex(uint32_t type, uint32_t index);
bool BGSTypedKeywordValueArray_HasKeyword(KeywordList** list, BGSKeyword* keyword);

struct KeywordIndexOwner
{
    char unk00[0xc0];
    uint16_t keywordIndex;   // c0
};

enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

struct FindAppaKeywordFunctor
{
    bool* found;
    KeywordIndexOwner* owner;

    ForEachResult operator()(TESForm* form);
};

ForEachResult FindAppaKeywordFunctor::operator()(TESForm* form)
{
    AppaData* data = TESForm_GetFormComponent(form, 0x41505041);
    *found = data && BGSTypedKeywordValueArray_HasKeyword(&data->keywords, BGSKeyword_GetTypedKeywordByIndex(2, owner->keywordIndex));
    return *found ? kStop : kContinue;
}
}   // namespace f4m_1402f3b30

// @f4 0x1402f3bc0
// <lambda_5b313343e8eba81702202afa589b6b7d>::operator()   bgsmod_object.cpp:803
namespace f4m_1402f3bd0 {
struct TESForm {
    bool IsDeleted() const { return (flags >> 15) & 1; }

    uint8_t unk00[0x10];
    uint32_t flags;
};

struct Owner;
int32_t INSTANCE_FILTER_GetKeywordChance(Owner* owner, TESForm* form);

struct CountVisitor {
    uint32_t lambda_5b313343_op_call(TESForm* form);

    Owner* owner;
    uint32_t* count;
};

// Clears the count for a flagged form the owner rejects.
uint32_t CountVisitor::lambda_5b313343_op_call(TESForm* form) {
    uint32_t result = 0;
    if (form && form->IsDeleted() && INSTANCE_FILTER_GetKeywordChance(owner, form) == 0) {
        *count = result;
    }
    result = *count > result;
    return result;
}
}   // namespace f4m_1402f3bd0

// @f4 0x1402f3c30
// <lambda_92c7de055cc07f4f0f8e88c0b4283342>::operator()   bgsmod_object.cpp:819
namespace f4m_1402f3c40 {
class BGSKeyword;

template <int Type>
class BGSTypedKeywordValueArray
{
public:
    bool HasKeyword(BGSKeyword* apKey) const;
};

struct ModObjectEntry
{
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
    uint64_t unkA0;
    uint64_t unkA8;
    BGSTypedKeywordValueArray<4> keywords;
};

struct ModChanceEvaluator
{
    ModObjectEntry* primaryObject;
    uint32_t* bestChance;
    bool* stopSearch;
    ModObjectEntry** fallbackObject;

    uint32_t lambda_92c7de05_op_call(BGSKeyword* apKey, uint32_t auiChance);
};

uint32_t ModChanceEvaluator::lambda_92c7de05_op_call(BGSKeyword* apKey, uint32_t auiChance)
{
    if (apKey != nullptr)
    {
        if (auiChance == 0)
        {
            if (primaryObject->keywords.HasKeyword(apKey))
            {
                *bestChance = 0;
                *stopSearch = true;
            }
        }
        else if (auiChance >= 100)
        {
            if (primaryObject->keywords.HasKeyword(apKey))
            {
                *bestChance = 100;
            }
            else if (*fallbackObject != nullptr && (*fallbackObject)->keywords.HasKeyword(apKey))
            {
                *bestChance = 0;
                *stopSearch = true;
            }
        }
        else
        {
            if (primaryObject->keywords.HasKeyword(apKey))
            {
                if (*bestChance == 0xFFFFFFFFu)
                {
                    *bestChance = auiChance;
                }
                else
                {
                    *bestChance = (*bestChance > auiChance) ? *bestChance : auiChance;
                }
            }
            else if (*fallbackObject != nullptr && (*fallbackObject)->keywords.HasKeyword(apKey))
            {
                uint32_t remaining = 100u - auiChance;
                if (*bestChance == 0xFFFFFFFFu)
                {
                    *bestChance = remaining;
                }
                else
                {
                    *bestChance = (*bestChance > remaining) ? *bestChance : remaining;
                }
            }
        }
    }

    return *stopSearch ? 0u : 1u;
}
}   // namespace f4m_1402f3c40

// @f4 0x1402f3d60
// <lambda_85304ea49746a018983376871e6d44ab>::operator()   bgsmod_object.cpp:1002
namespace f4m_1402f3d70 {
// src: reasoned name. SumKeywordValuesFunctor::operator(): per-form callback that, for each keyword form (type 4), looks up the form at the running index in
// the source file; when that form is type 0xb and the keyword passes the filter (or is in the owner's keyword list),
// its float value at +0x30 is added to the total. The index advances on every call.

struct TESForm
{
    char unk00[0x1a];
    uint8_t formType;
};

struct ValueForm
{
    char unk00[0x1a];
    uint8_t formType;
    char unk1b[0x30 - 0x1b];
    float value;
};

struct FormSource;
ValueForm* BGSListForm_GetItemAtIndex(FormSource* source, uint32_t index);

struct KeywordFilter
{
    virtual void Unk00();
    virtual bool Matches(TESForm* form, void* extra);
};

struct FilterOwner
{
    virtual ~FilterOwner();
    KeywordFilter filter;
};

struct KeywordList;
bool BGSTypedKeywordValueArray_HasKeyword_2(KeywordList* list, TESForm* form);

struct KeywordHolder
{
    char unk00[0xb0];
    KeywordList* keywords;
};

struct SumKeywordValuesFunctor
{
    FormSource** source;
    uint32_t* index;
    FilterOwner** filter;
    int* total;
    KeywordHolder* holder;

    int operator()(TESForm* form);
};

int SumKeywordValuesFunctor::operator()(TESForm* form)
{
    if (form && form->formType == 4) {
        ValueForm* value = BGSListForm_GetItemAtIndex(*source, *index);
        if (value && value->formType == 0xb) {
            if (*filter && (*filter)->filter.Matches(form, 0))
                *total += (int)value->value;
            else if (BGSTypedKeywordValueArray_HasKeyword_2((KeywordList*)&holder->keywords, form))
                *total += (int)value->value;
        }
    }
    ++*index;
    return 1;
}
}   // namespace f4m_1402f3d70

// @f4 0x1402f3e30
// <lambda_6a926313615d0fe438e6db2df709678e>::operator()   bgsmod_object.cpp:1035
namespace f4m_1402f3e40 {
// addr: 0x1402f3e40
// src: reasoned from disassembly and shared BSTArray RTTI

class BSScrapArrayAllocator;

struct Mod_1402f3e40;
extern "C" void* Attachment_Mod_GetLooseMod(Mod_1402f3e40* mod);

struct Array_1402f3e40 {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t pad014;
    BSTArrayBase base;
};

struct Holder_1402f3e40 {
    void* current;
    Array_1402f3e40* arr;
};

int lambda_6a926313_op_call(Holder_1402f3e40* self, Mod_1402f3e40* mod)
{
    if (Attachment_Mod_GetLooseMod(mod) == self->current) {
        Array_1402f3e40* arr = self->arr;
        uint32_t cap = arr->capacity;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(
            reinterpret_cast<BSScrapArrayAllocator*>(arr));
        uint32_t index = arr->base.AddUninitialized(functor, cap, 8);
        if (index != 0xffffffff) {
            Mod_1402f3e40** slot = &static_cast<Mod_1402f3e40**>(arr->data)[index];
            if (slot != NULL) {
                *slot = mod;
            }
        }
    }
    return true;
}
}   // namespace f4m_1402f3e40

// @f4 0x1402f3f10
// <lambda_436208c697967a24eaa443fb0a238395>::operator()   bgsmod_object.cpp:1153
namespace f4m_1402f3f20 {
extern BSFixedString BSConnectPoint_Parents_TagS;

class NiObjectNET
{
public:
    NiExtraData* GetExtraData(const BSFixedString& arName) const;
};
class NiAVObject : public NiObjectNET {};

namespace BSConnectPoint { struct Parent; }
typedef BSConnectPoint::Parent* Entry;

template <class T> struct Arr
{
    struct iterator { iterator(T* ap) : p(ap) {} bool operator!=(const iterator& r) const { return p != r.p; }
        iterator& operator++() { ++p; return *this; } T& operator*() const { return *p; } T* p; };
    iterator begin() { return iterator(uiSize == 0 ? 0 : pData); }
    iterator end() { return iterator(uiSize == 0 ? 0 : pData + uiSize); }
    T* pData;
    uint32_t uiCapacity;
    uint32_t uiPad;
    uint32_t uiSize;
};
class ParentsExtra : public NiExtraData
{
public:
    Arr<Entry> kParents;
};

namespace BSVisit { enum BSVisitControl { kContinue = 0, kStop = 1 }; }

struct InnerLambda
{

    Entry& rEntry;
    bool& rbFound;
};
BSVisit::BSVisitControl BSVisit_TraverseScenegraphNodes(NiAVObject* apRoot, InnerLambda& arVisitor);

struct OuterLambda
{
    NiAVObject* pRoot;
    BSVisit::BSVisitControl lambda_436208c6_op_call(NiAVObject* apPartObj) const;
};

// src: PC_PDB_2019 0x1402f3f20
// For each connect-point parent on this part, walk the root's nodes looking for it.
BSVisit::BSVisitControl OuterLambda::lambda_436208c6_op_call(NiAVObject* apPartObj) const
{
    NiAVObject* pVisitRoot = pRoot;
    if (apPartObj)
    {
        ParentsExtra* pExtra = (ParentsExtra*)apPartObj->GetExtraData(BSConnectPoint_Parents_TagS);
        if (pExtra)
        {
            for (Entry& rEntry : pExtra->kParents)
            {
                bool bFound = false;
                InnerLambda kVisitor = { rEntry, bFound };
                if (rEntry)
                    BSVisit_TraverseScenegraphNodes(pVisitRoot, kVisitor);
                else
                    BSVisit_TraverseScenegraphNodes(pVisitRoot, kVisitor);
            }
        }
    }
    return BSVisit::kContinue;
}
}   // namespace f4m_1402f3f20

// @f4 0x1402f3fc0
// <lambda_8f9b1b20bba778a8746a0412042ad378>::operator()   bgsmod_object.cpp:1155
namespace f4m_1402f3fd0 {
struct Holder
{
    uint8_t* value;
};

void BSVisit_TraverseScenegraphNodes(uint8_t* object, void** context);

int lambda_8f9b1b20_op_call(Holder* holder, void* argument)
{
    uint8_t result;
    void* context[2];
    context[0] = argument;
    context[1] = &result;
    result = 0;
    BSVisit_TraverseScenegraphNodes(holder->value, context);
    return 1;
}
}   // namespace f4m_1402f3fd0

// @f4 0x1402f4020
// <lambda_81b9bb6342bd67f51dbb196da506825f>::operator()   bgsmod_object.cpp:1158
namespace f4m_1402f4030 {
// Visitor step: when the visited object shares its +0x10 field with the target, marks the search as found and
// passes the object to two handlers. Returns whether the search has found it.
// src: reasoned name unknown; kept as the placeholder.

struct VisitedObject1402f4030 {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern void* TaskQueueInterface_pInstance;

void TESObjectREFR_RemoveAddonNodes(VisitedObject1402f4030* object);
void TaskQueueInterface_QueueNodeDetach(void* manager, VisitedObject1402f4030* object);

struct FindVisitor1402f4030 {
    VisitedObject1402f4030** target;
    uint8_t* found;

    bool lambda_81b9bb63_op_call(VisitedObject1402f4030* object);
};

bool FindVisitor1402f4030::lambda_81b9bb63_op_call(VisitedObject1402f4030* object)
{
    if (object->unk10 == (*target)->unk10) {
        *found = 1;
        TESObjectREFR_RemoveAddonNodes(object);
        TaskQueueInterface_QueueNodeDetach(TaskQueueInterface_pInstance, object);
    }
    return *found != 0;
}
}   // namespace f4m_1402f4030

// @f4 0x1402f4090
// <lambda_a14de4f9c9af00032b712756716a052b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402f40a0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_a14de4f9_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402f40a0

// @f4 0x1402f4110
// <lambda_9210a1173b9d044d7dcbd87d6d173c30>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402f4120 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_9210a117_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402f4120

// @f4 0x1402f41a0
// <lambda_adab327a4907cb135ae089722c65fed0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402f41b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_adab327a_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1402f41b0

// @f4 0x1402f41f0
// <lambda_adab327a4907cb135ae089722c65fed0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1402f4200 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_adab327a(ManagedObject* const& object)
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
}   // namespace f4m_1402f4200

// @f4 0x1402f4270
// <lambda_0e8f5a20eeac5490e00305907542ebf1>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402f4280 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_0e8f5a20_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402f4280

// @f4 0x1402f4290
// <lambda_0e8f5a20eeac5490e00305907542ebf1>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1402f42a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_0e8f5a20(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1402f42a0

// @f4 0x1402f4330
// <lambda_4f9556149d844c5faa3d0b8f42df04be>::operator()   bsconnectpoint.h:411
namespace f4m_1402f4340 {
struct Holder
{
    uint8_t* value;
};

void BSVisit_TraverseScenegraphNodes(uint8_t* object, void** context);

int lambda_4f955614_op_call(Holder* holder, void* argument)
{
    uint8_t result;
    void* context[2];
    context[0] = argument;
    context[1] = &result;
    result = 0;
    BSVisit_TraverseScenegraphNodes(holder->value, context);
    return 1;
}
}   // namespace f4m_1402f4340

// @f4 0x1402f4380
// <lambda_93c84ac3fa6adf52c8ed771d08f75ee2>::operator()   bgsobjectinstanceextra.h:164
namespace f4m_1402f4390 {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm_1403546d0
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm_1403546d0* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct Entry_1403546d0
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target_1403546d0;

int32_t lambda_abce3312_op_call(Target_1403546d0* target, LookupForm_1403546d0* form, bool option);

struct VisitContext_1403546d0
{
    bool* filtered;
    Target_1403546d0* target;

    int32_t Visit(LookupForm_1403546d0* form, const Entry_1403546d0* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = lambda_abce3312_op_call(target, form, entry->unk04);
        return result;
    }
};

struct EntryVisitor_1403546d0
{
    VisitContext_1403546d0* context;

    int32_t lambda_93c84ac3_op_call(const Entry_1403546d0* entry);
};

int32_t EntryVisitor_1403546d0::lambda_93c84ac3_op_call(const Entry_1403546d0* entry)
{
    int32_t result = 1;
    LookupForm_1403546d0* form = BGSObjectInstanceExtra_GetModFromID(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_1402f4390

// @f4 0x1402f43f0
// BSCRC32::CRC<BGSMod::Attachment::Mod const *>   bscrc32.h:107
namespace f4m_1402f4400 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1402f4400

// @f4 0x1402f4410
// BSCRC32::CRC<BGSMod::Attachment::Mod const *>   bscrc32.h:96
namespace f4m_1402f4420 {
void BSCRC32_GenerateCRC(uint32_t*,const void*,uint32_t);

// Scales the value the source points at and returns the result.
uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, (const void*)(*source), scale);
    return value;
}
}   // namespace f4m_1402f4420

// @f4 0x1402f4430
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod cons   bstscattertable.h:606
namespace f4m_1402f4440 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_1402f4440(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1402f4440

// @f4 0x1402f4500
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,TESObjectMISC *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScatter   bstscattertable.h:606
namespace f4m_1402f4510 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_1402f4510(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1402f4510

// @f4 0x1402f4600
// BSTArray<BSTSmartPointer<BSConnectPoint::Parent,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_4f9556149d844c5faa3d0b8f42df04be> >   bstarray.h:712
namespace f4m_1402f4610 {
struct ItemArray_1402f4610
{
    void** data;                // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

struct VisitArgs_1402f4610
{
    void** item;
    bool* stop;
};

void BSVisit_TraverseScenegraphNodes(void* context, VisitArgs_1402f4610* args);

// Passes every entry of the array to BSVisit_TraverseScenegraphNodes; always returns 1.
int BSTArray_ForEach(ItemArray_1402f4610* list, void** context)
{
    void** it = list->begin();
    void** last = list->end();
    for (; it != last; ++it)
    {
        bool stop = false;
        VisitArgs_1402f4610 args = { it, &stop };
        BSVisit_TraverseScenegraphNodes(*context, &args);
    }
    return 1;
}
}   // namespace f4m_1402f4610

// @f4 0x1402f4680
// BGSObjectInstanceExtra::ForEachAttachmentAndIndex<<lambda_abce33126c5e0df7948b423dcf7e805f> >   bgsobjectinstanceextra.h:175
namespace f4m_1402f4690 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData(object, &holderPtr);
}
}   // namespace f4m_1402f4690

// @f4 0x1402f46c0
// TESDataHandler::ForEachFormOfType<<lambda_6a926313615d0fe438e6db2df709678e> >   tesdatahandler.h:413
namespace f4m_1402f46d0 {
// The engine's CRC-32.  src: f4decomp_symbols.json (BSCRC32::GenerateCRC)
namespace BSCRC32 {
void GenerateCRC(uint32_t& arCRC, uint64_t aValue, uint32_t aSeed);
}

class TESForm;
class TESObjectList;

// What the map holds for a form; the class is not identified yet.
class Unknown1402f46d0Value;

// One slot of the map: the form, its value and the next slot of the chain.
struct Unknown1402f46d0Entry {
    TESForm* key;
    Unknown1402f46d0Value* value;
    Unknown1402f46d0Entry* next;
};

// A position in the map, or nowhere.
struct Unknown1402f46d0Iterator {
    explicit Unknown1402f46d0Iterator(Unknown1402f46d0Entry* entry) : entry(entry) {}

    Unknown1402f46d0Entry* entry;
};

// A BSTHashMap<TESForm*, Unknown1402f46d0Value*>.  src: modding community (BSTScatterTable layout)
struct Unknown1402f46d0Map {
    Unknown1402f46d0Entry* GetBucket(uint32_t hash) { return &entries[hash & (capacity - 1)]; }

    bool GetAt(TESForm* key, Unknown1402f46d0Value*& value)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        Unknown1402f46d0Entry* found = nullptr;
        if (entries) {
            Unknown1402f46d0Entry* entry = GetBucket(hash);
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
        Unknown1402f46d0Iterator it(found);
        bool result = it.entry != nullptr;
        if (result) {
            value = it.entry->value;
        }
        return result;
    }

    void* unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    Unknown1402f46d0Entry* sentinel;
    void* unk20;
    Unknown1402f46d0Entry* entries;
};

extern Unknown1402f46d0Map BGSMod_Attachment_AllLooseModMap;

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1402f46d0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSScrapArray<TESForm*>.
class Unknown1402f46d0FormArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(TESForm* form)
    {
        Unknown1402f46d0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(TESForm*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<TESForm**>(data) + index) TESForm*(form);
        }
    }
};

// The lambda: collects the forms the map ties to one value.
struct Unknown1402f46d0Func {
    Unknown1402f46d0Value* value;
    Unknown1402f46d0FormArray* forms;
};

// A position in the array.
class Unknown1402f46d0Position {
public:
    explicit Unknown1402f46d0Position(TESForm** item) : item(item) {}
    TESForm*& operator*() const { return *item; }
    Unknown1402f46d0Position& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown1402f46d0Position& other) const { return item != other.item; }

    TESForm** item;
};

// A BSTArray<TESForm*> on the heap allocator.
class Unknown1402f46d0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown1402f46d0Position begin()
    {
        TESForm** first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<TESForm**>(data);
        }
        return Unknown1402f46d0Position(first);
    }
    Unknown1402f46d0Position end()
    {
        TESForm** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<TESForm**>(data) + size;
        }
        return Unknown1402f46d0Position(last);
    }
};

enum ENUM_FORM_ID {
};

// The game's form tables.  src: PC_PDB_2019 (TESDataHandler layout)
class TESDataHandler {
public:
    void TESDataHandler_ForEachFormOfType(ENUM_FORM_ID aeType, const Unknown1402f46d0Func& arFunc);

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
    TESObjectList* pObjectList;
    Unknown1402f46d0Array pFormArrayA[159];
};

// Calls the function on every form of the type.  src: PC_PDB_2019 0x1402f46d0
void TESDataHandler::TESDataHandler_ForEachFormOfType(ENUM_FORM_ID aeType, const Unknown1402f46d0Func& arFunc)
{
    for (auto form : pFormArrayA[aeType]) {
        if (form) {
            Unknown1402f46d0Value* formValue = nullptr;
            BGSMod_Attachment_AllLooseModMap.GetAt(form, formValue);
            if (formValue == arFunc.value) {
                arFunc.forms->Add(form);
            }
        }
    }
}
}   // namespace f4m_1402f46d0

// @f4 0x1402f4810
// BGSListForm::ForEachInList<<lambda_85304ea49746a018983376871e6d44ab> >   bgslistform.h:75
namespace f4m_1402f4820 {
struct ArrayElement_1402f4820;
struct Visitor_1402f4820;

int lambda_85304ea4_op_call(Visitor_1402f4820* a_visitor, ArrayElement_1402f4820* a_element);

// An array of pointers: the heap block (data, capacity) and the count. begin() and end() are null when it is empty.
struct PointerArray_1402f4820
{
	BSTArrayHeapAllocator m_block;   // 00
	uint32_t m_size;                 // 10

	ArrayElement_1402f4820** begin() { if (!m_size) return 0; return static_cast<ArrayElement_1402f4820**>(m_block.data); }
	ArrayElement_1402f4820** end() { if (!m_size) return 0; return static_cast<ArrayElement_1402f4820**>(m_block.data) + m_size; }
};

struct ArrayOwner_1402f4820
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	PointerArray_1402f4820 m_elements;   // 20

	void BGSListForm_ForEachInList(Visitor_1402f4820* a_visitor);
};

// Offers every element to the visitor (lambda_85304ea4_op_call) in order, stopping at the first one it declines.
void ArrayOwner_1402f4820::BGSListForm_ForEachInList(Visitor_1402f4820* a_visitor)
{
	ArrayElement_1402f4820** it = m_elements.begin();
	ArrayElement_1402f4820** last = m_elements.end();
	for (; it != last; ++it)
	{
		if (!lambda_85304ea4_op_call(a_visitor, *it))
			break;
	}
}
}   // namespace f4m_1402f4820

// @f4 0x1402f4870
// BGSTypedKeywordValueArray<4>::ForEachKeyword<<lambda_5b313343e8eba81702202afa589b6b7d> >   bgskeyword.h:463
namespace f4m_1402f4880 {
struct Form_1402f4880
{
    char pad00[0x10];
    uint32_t flags;                     // 0x10
    bool IsBit15() const { return (flags >> 15) & 1; }
};

struct Ctx_1402f4880
{
    void* actor;                        // 0x00
    uint32_t* result;                   // 0x08
};

Form_1402f4880* BGSKeyword_GetTypedKeywordByIndex(uint32_t type, uint32_t id);
int INSTANCE_FILTER_GetKeywordChance(void* actor, Form_1402f4880* form);

struct Array_1402f4880
{
    uint16_t* data;
    uint32_t size;
    void BGSTypedKeywordValueArray_ForEachKeyword(Ctx_1402f4880* ctx);
};

void Array_1402f4880::BGSTypedKeywordValueArray_ForEachKeyword(Ctx_1402f4880* ctx)
{
    for (uint32_t i = 0; i < size; ++i)
    {
        Form_1402f4880* form = BGSKeyword_GetTypedKeywordByIndex(4, data[i]);
        if (form && form->IsBit15())
        {
            if (INSTANCE_FILTER_GetKeywordChance(ctx->actor, form) == 0)
                *ctx->result = 0;
        }
        if (!(*ctx->result > 0))
            break;
    }
}
}   // namespace f4m_1402f4880

// @f4 0x1402f4900
// BGSTypedKeywordValueArray<5>::ForEachKeyword<<lambda_65fe0648fdaff61adedea768b22b7798> >   bgskeyword.h:463
namespace f4m_1402f4910 {
class TBO_InstanceData;

class BGSKeyword {
public:
    enum KeywordType { KeywordType_Five = 5 };
    static BGSKeyword* GetTypedKeywordByIndex(KeywordType type, uint16_t index);
};

class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
};

class KeywordVisitor {
public:
    virtual void Reserved();
    virtual bool Visit(BGSKeyword* keyword, TBO_InstanceData* data);
};

struct KeywordOwner {
    void* tag;
    KeywordVisitor visitor;
};

template <int N>
struct BGSTypedKeywordValue {
    uint16_t keywordIndex;
};

template <int N>
class BGSTypedKeywordValueArray {
public:
    template <class F>
    void ForEachKeyword(const F& aFunc) const;

    BGSTypedKeywordValue<N>* pArray;
    unsigned int uiSize;
};

struct KeywordCallback {
    bool* keepGoing;
    KeywordOwner** owner;
    ExtraDataList* extra;
};

// src: PC_PDB_2019 0x1402f4910
template <int N>
template <class F>
void BGSTypedKeywordValueArray<N>::ForEachKeyword(const F& aFunc) const {
    for (unsigned int i = 0; i < uiSize; ++i) {
        BGSKeyword* keyword = BGSKeyword::GetTypedKeywordByIndex(static_cast<BGSKeyword::KeywordType>(N), pArray[i].keywordIndex);
        *aFunc.keepGoing = keyword == nullptr || (&(*aFunc.owner)->visitor)->Visit(keyword, aFunc.extra->GetInstanceData());
        if (!*aFunc.keepGoing) {
            break;
        }
    }
}

template void BGSTypedKeywordValueArray<5>::ForEachKeyword<KeywordCallback>(const KeywordCallback& aFunc) const;
}   // namespace f4m_1402f4910

// @f4 0x1402f49b0
// INSTANCE_FILTER::ForEachKeywordChance<<lambda_92c7de055cc07f4f0f8e88c0b4283342> >   tesleveledlist.h:70
namespace f4m_1402f49c0 {
class BGSKeyword;

template <int N>
class BGSTypedKeywordValueArray {
public:
    bool HasKeyword(BGSKeyword* apKeyword) const;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// BSScrapArray<T> stand-in: scrap allocator {heap, data, capacity} + BSTArrayBase size.
struct BSScrapArrayAllocator {
    void* pHeap;
    void* pData;
    uint32_t uiCapacity;
};

template <class T>
struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t i) const { return ((T*)pData)[i]; }
};

struct KeywordOwner_1402f49c0 {
    char unmodelled[0xb0];  // owner fields before its keyword array (type unknown)
    BGSTypedKeywordValueArray<4> Keywords;
};

// Closure of the BGSMod_Object.cpp lambda (captures by reference).
struct KeywordChanceLambda_1402f49c0 {
    KeywordOwner_1402f49c0& rObject;
    uint32_t& rChance;
    bool& rDone;
    KeywordOwner_1402f49c0*& rpOther;

    void operator()(BGSKeyword* apKeyword, uint32_t auiChance) const {
        if (auiChance == 0) {
            if (rObject.Keywords.HasKeyword(apKeyword)) {
                    rChance = 0;
                    rDone = true;
            }
        } else if (auiChance >= 100) {
            if (rObject.Keywords.HasKeyword(apKeyword)) {
                rChance = 100;
            } else if (rpOther && rpOther->Keywords.HasKeyword(apKeyword)) {
                    rChance = 0;
                    rDone = true;
            }
        } else if (rObject.Keywords.HasKeyword(apKeyword)) {
                if (rChance == (uint32_t)-1)
                    rChance = auiChance;
                else
                    rChance = rChance > auiChance ? rChance : auiChance;
        } else if (rpOther && rpOther->Keywords.HasKeyword(apKeyword)) {
                uint32_t uiInverse = 100 - auiChance;
                if (rChance == (uint32_t)-1)
                    rChance = uiInverse;
                else
                    rChance = rChance > uiInverse ? rChance : uiInverse;
        }
    }
};

struct INSTANCE_FILTER {
    uint32_t uiLevelOverride;
    uint8_t cTierStartLevel;
    uint8_t cAltLevelsPerTier;
    bool bEpic;
    BSScrapArray<BSTTuple<BGSKeyword*, uint32_t> > KeywordChanceA;
};

// src: PC_PDB_2019 0x1402f49c0 (INSTANCE_FILTER::ForEachKeywordChance<lambda>; lambda type not nameable)
void INSTANCE_FILTER_ForEachKeywordChance(const INSTANCE_FILTER* self, const KeywordChanceLambda_1402f49c0& arFunc)
{
    for (uint32_t i = 0; i < self->KeywordChanceA.GetSize(); ++i) {
        BGSKeyword* pKeyword = self->KeywordChanceA[i].first;
        uint32_t uiChance = self->KeywordChanceA[i].second;
        if (pKeyword)
            arFunc(pKeyword, uiChance);
        if (arFunc.rDone)
            i = self->KeywordChanceA.GetSize();
    }
}
}   // namespace f4m_1402f49c0

// @f4 0x1402f4ae0
// BGSObjectInstanceExtra::ForEachMod<<lambda_36f28eb4c4360e7f581c6fbe7b11ac03> >   bgsobjectinstanceextra.h:162
namespace f4m_1402f4af0 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData(owner, &saved);
}
}   // namespace f4m_1402f4af0

// @f4 0x1402f4b00
// BGSObjectInstanceExtra::ForEachModIndexData<<lambda_93c84ac3fa6adf52c8ed771d08f75ee2> >   bgsobjectinstanceextra.h:144
namespace f4m_1402f4b10 {
struct Header {
    uint32_t size : 24;
    uint32_t tag : 8;
};

struct Item {
    uint32_t id;
    uint8_t arg;
    uint8_t field_05;
    uint8_t skip;
    uint8_t field_07;
};

struct Source {
    uint8_t* data;
    uint32_t offset;
};

struct Context {
    char* flags;
    void* target;
};

struct Object {
    uint8_t pad[0x10];
    uint32_t flags;
};

struct Owner {
    uint8_t pad[0x18];
    Source* source;
};

extern Object* BGSObjectInstanceExtra_GetModFromID(uint32_t id);
extern int lambda_abce3312_op_call(void* target, Object* object, uint8_t arg);

// Visits each item of a packed table until a visitor stops it.
void BGSObjectInstanceExtra_ForEachModIndexData(Owner* self, Context** context)
{
    Source* source = self->source;
    if (!source)
        return;
    uint8_t* data = source->data;
    Item* items;
    uint32_t count;
    bool found = false;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + source->offset);
        if (header) {
            uint32_t sum = 0;
            for (uint32_t i = 0; i < 1; i++) {
                if (header->tag == 0) {
                    items = reinterpret_cast<Item*>(data + sum);
                    count = header->size >> 3;
                    found = true;
                    break;
                }
                if (header->tag == 0xff)
                    break;
                sum += header->size;
                header++;
            }
        }
    }
    if (!found) {
        items = 0;
        count = 0;
    }
    for (uint32_t index = 0; index < count; index++) {
        Item* item = &items[index];
        Object* object = BGSObjectInstanceExtra_GetModFromID(item->id);
        if (object) {
            Context* current = *context;
            if (!item->skip && (!*current->flags || !(static_cast<bool>(object->flags >> 7 & 1)))) {
                if (!lambda_abce3312_op_call(current->target, object, item->arg))
                    return;
            }
        }
    }
}
}   // namespace f4m_1402f4b10

// @f4 0x1402f4c90
// BGSMod::Attachment::LoadDataT<100>::ForEachStackEntry<<lambda_1f42233bb47c3274b21e0a3e344b7c0e> >   bgsmod_object.h:158
namespace f4m_1402f4ca0 {
struct Element_1402f4ca0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void* unk20();
};

struct Source_1402f4ca0
{
    uint64_t unk00;
    Element_1402f4ca0* elements[103];
    uint32_t count;
};

struct Context_1402f4ca0
{
    void** current;
    int* status;
    void* unk10;
    void** unk18;
};

uint32_t Attachment_Mod_Attach3D(void* arg1, void* arg2, void* arg3, void* arg4);

void Attachment_LoadDataT_ForEachStackEntry(Source_1402f4ca0* source, Context_1402f4ca0* ctx)
{
    if (source->count == 0)
        return;

    int ok = 1;

    uint32_t index = source->count - 1;
    while (index != 0)
    {
        --index;
        if (ok != 1)
            return;

        Element_1402f4ca0* element = source->elements[index];
        if (element != 0)
        {
            void* candidate = element->unk20();
            if (candidate != 0)
            {
                void* current = *ctx->current;
                if (candidate != current)
                    *ctx->status = Attachment_Mod_Attach3D(ctx->unk10, candidate, current, *ctx->unk18);
            }
        }
        ok = (*ctx->status == 0);
    }

    if (ok != 1)
        return;

    for (index = 0; index < source->count; ++index)
    {
        if (ok != 1)
            return;

        Element_1402f4ca0* element = source->elements[index];
        if (element != 0)
        {
            void* candidate = element->unk20();
            if (candidate != 0)
            {
                void* current = *ctx->current;
                if (candidate != current)
                    *ctx->status = Attachment_Mod_Attach3D(ctx->unk10, candidate, current, *ctx->unk18);
            }
        }
        ok = (*ctx->status == 0);
    }
}
}   // namespace f4m_1402f4ca0

// @f4 0x1402f4d90
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod cons   bstscattertable.h:342
namespace f4m_1402f4da0 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool BSTScatterTableKernel_GetAt(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_1402f4da0

// @f4 0x1402f4e00
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,TESObjectMISC *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScatter   bstscattertable.h:342
namespace f4m_1402f4e10 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool BSTScatterTableKernel_GetAt_2(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_1402f4e10

// @f4 0x1402f4e70
// BSTScatterTableBase<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const    bstscattertable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1402f4e80 {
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
}   // namespace f4m_1402f4e80
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402f4f30
// BSTScatterTableBase<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,TESObjectMISC *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScatterTa   bstscattertable.h:962
namespace f4m_1402f4f40 {
// Forward declarations for callees // src: PDB 1.10.155
struct MemoryManagerBuffer; // src: PDB 1.10.155
void __fastcall MemoryManager_UpdateInitState(char *buffer, unsigned int *uiinitFence); // MemoryManager::UpdateInitState // src: PDB 1.10.155
void __fastcall MemoryManager_Deallocate(MemoryManagerBuffer *buffer, void *ptr, bool param3); // MemoryManager::Deallocate // src: PDB 1.10.155

// Globals // src: PDB 1.10.155
extern unsigned int DAT_1438cce00; // MemoryManager::Instance::`2'::uiinitFence
extern char DAT_1438cc980; // MemoryManager::Instance::`2'::cbuffer (start)

// Scatter table entry type // src: PDB 1.10.155
struct BSTScatterTableEntry_Mod_MISC // src: PDB 1.10.155
{
    const void *Key;       // +0: BGSMod::Attachment::Mod const *
    void *Value;           // +8: TESObjectMISC *
    BSTScatterTableEntry_Mod_MISC *pNext; // +0x10
};

// The scatter table base // src: PDB 1.10.155
struct BSTScatterTableBase_Mod_MISC // src: PDB 1.10.155
{
    char pad_0;            // +0 (gap0 from PDB)
    unsigned int uiSize;    // +4
    unsigned int uiFree;    // +8
    unsigned int uiLastFree; // +0xC
    char pad_10[0x10];
    BSTScatterTableEntry_Mod_MISC *pTable; // +0x20
};

typedef void (__fastcall *FunctorType)(const void **key, void **value);

void __fastcall BSTScatterTableBase_KillTable_2(
    BSTScatterTableBase_Mod_MISC *table,
    FunctorType functor,
    bool abFreeMemory)
{
    BSTScatterTableEntry_Mod_MISC *pTable = table->pTable;
    if (pTable != nullptr)
    {
        unsigned int i = table->uiSize;
        for (; i != 0; ++pTable)
        {
            --i;
            if (pTable->pNext != nullptr)
            {
                functor(&pTable->Key, &pTable->Value);
                pTable->pNext = nullptr;
            }
        }
        if (abFreeMemory)
        {
            pTable = table->pTable;
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(
                    (char *)&DAT_1438cc980,
                    &DAT_1438cce00);
            }
            MemoryManager_Deallocate((MemoryManagerBuffer *)&DAT_1438cc980, pTable, false);
            table->uiSize = 0;
            table->pTable = nullptr;
        }
    }
    else
    {
        table->uiSize = 0;
    }
    unsigned int uiSize = table->uiSize;
    table->uiFree = uiSize;
    table->uiLastFree = uiSize;
}
}   // namespace f4m_1402f4f40

// @f4 0x1402f4ff0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod cons   bstscattertable.h:438
namespace f4m_1402f5000 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402f5000

// @f4 0x1402f5160
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,TESObjectMISC *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScatter   bstscattertable.h:438
namespace f4m_1402f5170 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_2(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_2(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_2(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402f5170

// @f4 0x1402f52d0
// BSTScatterTableBase<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const    bstscattertable.h:1058
namespace f4m_1402f52e0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_1402f52e0

// @f4 0x1402f5360
// BSTScatterTableBase<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,TESObjectMISC *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScatterTa   bstscattertable.h:1058
namespace f4m_1402f5370 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_2(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_1402f5370

// @f4 0x1402f53f0
// BSVisit::TraverseScenegraphAVObjects<<lambda_436208c697967a24eaa443fb0a238395> >   bsnodevisitation.h:431
namespace f4m_1402f5400 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int lambda_436208c6_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = lambda_436208c6_op_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402f5400

// @f4 0x1402f54c0
// BSVisit::TraverseScenegraphNodes<<lambda_81b9bb6342bd67f51dbb196da506825f> >   bsnodevisitation.h:92
namespace f4m_1402f54d0 {
struct NiNode;
struct NiAVObject {
    virtual void Destroy();
    virtual void DeleteThis();
    virtual const void* GetRTTI() const;
    virtual void* IsNiObject();
    virtual NiNode* IsNode();
    unsigned int m_uiRefCount;
    const char* m_kName;
    void* m_spControllers;
    void* m_pkExtra;
    NiNode* m_pkParent;
    float m_kLocal[16], m_kWorld[16], m_kWorldBound[4], m_kPreviousWorld[16];
    void* m_spCollisionObject;
    uint64_t m_uFlags, uiUserData;
    float fFadeAmount;
    unsigned char lodState[4];
};
struct NiNode : NiAVObject {
    void* childrenArrayVtable;
    NiAVObject** children;
    uint16_t capacity, size;
};
struct NamedAttachment { void* typeInfo; uint64_t identity; const char* name; };
extern "C" void TESObjectREFR_RemoveAddonNodes(NiNode*);
struct TaskQueueInterface;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern "C" void TaskQueueInterface_QueueNodeDetach(TaskQueueInterface*, NiAVObject*);

namespace BSVisit {
    enum BSVisitControl { Continue = 0, Stop = 1, Skip = 2 };

    template <class T>
    BSVisitControl TraverseScenegraphNodes(NiAVObject* ap3D, const T& visitor);
}

struct lambda_81b9bb6342bd67f51dbb196da506825f {
    NamedAttachment*& attachment;
    bool& found;
    BSVisit::BSVisitControl operator()(NiNode* node) const {
        if (node->m_kName == attachment->name) {
            found = true;
            TESObjectREFR_RemoveAddonNodes(node);
            TaskQueueInterface_QueueNodeDetach(TaskQueueInterface_pInstance, node);
        }
        return found ? BSVisit::Stop : BSVisit::Continue;
    }
};

// src: PC_PDB_2019 0x1402f54d0
template <>
BSVisit::BSVisitControl BSVisit::TraverseScenegraphNodes<lambda_81b9bb6342bd67f51dbb196da506825f>(
    NiAVObject* ap3D, const lambda_81b9bb6342bd67f51dbb196da506825f& visitor)
{
    BSVisitControl result = Continue;
    if (ap3D) {
        NiNode* node = ap3D->IsNode();
        if (node) {
            result = visitor(node);
            if (result == Skip) {
                result = Continue;
            } else {
                unsigned int count = node->size;
                for (unsigned int i = 0; i < count; ++i) {
                    if (result == Stop)
                        break;
                    NiAVObject* child = node->children[i];
                    if (child)
                        result = TraverseScenegraphNodes(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402f54d0

// @f4 0x1402f5830
// ConcreteFormFactory<BGSMod::Attachment::Mod,144>::ConcreteFormFactory<BGSMod::Attachment::Mod,144>   tesform.h:206
namespace f4m_1402f5840 {
uint64_t IFormFactory_RegisterFormFactory(uint8_t, uint64_t);

extern unsigned char DAT_142c71ca8[];

uint64_t ConcreteFormFactory_ctor(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c71ca8);
    IFormFactory_RegisterFormFactory(0x90, arg1);
    return arg1;
}
}   // namespace f4m_1402f5840

// @f4 0x1402f5860
// ConcreteObjectFormFactory<BGSMod::Attachment::Mod,144,110,1>::ConcreteObjectFormFactory<BGSMod::Attachment::Mod,144,110,1>   tesform.h:231
namespace f4m_1402f5870 {
uint64_t IFormFactory_RegisterFormFactory(uint8_t, uint64_t);

extern unsigned char DAT_142c71ca8[];
extern unsigned char DAT_142c71cf8[];

uint64_t ConcreteObjectFormFactory_ctor(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c71ca8);
    IFormFactory_RegisterFormFactory(0x90, arg1);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c71cf8);
    return arg1;
}
}   // namespace f4m_1402f5870

// @f4 0x1402f58c0
// BGSTypedKeywordValueArray<4>::~BGSTypedKeywordValueArray<4>   bgskeyword.h:377
namespace f4m_1402f58d0 {
struct MemoryManager;

struct HeapArray
{
    void* storage;
    uint32_t capacity;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeStorage(void* storage)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
}

void BGSTypedKeywordValueArray_dtor(HeapArray* array)
{
    FreeStorage(array->storage);
    array->storage = 0;
    array->capacity = 0;
}
}   // namespace f4m_1402f58d0

// @f4 0x1402f5920
// BGSTypedKeywordValueArray<5>::~BGSTypedKeywordValueArray<5>   bgskeyword.h:377
namespace f4m_1402f5930 {
struct Object
{
    void* link;
    uint32_t unknown008;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void MemoryManager_UpdateInitState(unsigned char* manager, int* counter);
void MemoryManager_Deallocate(unsigned char* manager, void* link, void* context);

void BGSTypedKeywordValueArray_dtor_2(Object* object)
{
    void* link = object->link;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, link, NULL);
    object->link = NULL;
    object->unknown008 = 0;
}
}   // namespace f4m_1402f5930

// @f4 0x1402f5a00
// BSTScatterTableBase<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const    bstscattertable.h:1024
namespace f4m_1402f5a10 {
struct Entry
{
    void* key;
    void* value;
    Entry* next;
};

struct TableSize
{
    uint32_t capacity;
    uint32_t freeCount;
};

struct ScatterTable
{
    uint32_t allocatorFlags;
    TableSize size;
    uint32_t nextFree;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSTScatterTableKernel_NoOpFunctor(void** key, void** value);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeEntries(Entry* entries)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, entries, false);
}

void BSTScatterTableBase_dtor(ScatterTable* table)
{
    Entry* entry = table->entries;
    const uint64_t emptySize = 0;
    if (entry)
    {
        uint32_t remaining = table->size.capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor(&entry->key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        FreeEntries(table->entries);
        memcpy(&table->size, &emptySize, sizeof(table->size));
        table->entries = 0;
        table->nextFree = 0;
    }
    else
    {
        memcpy(&table->size, &emptySize, sizeof(table->size));
        table->nextFree = 0;
    }
}
}   // namespace f4m_1402f5a10

// @f4 0x1402f5ac0
// BSTScatterTableBase<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,TESObjectMISC *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScatterTa   bstscattertable.h:1024
namespace f4m_1402f5ad0 {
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
void BSTScatterTableBase_dtor_2(Collection* object)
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
}   // namespace f4m_1402f5ad0

// @f4 0x1402f5bf0
// ConcreteFormFactory<BGSMod::Attachment::Mod,144>::~ConcreteFormFactory<BGSMod::Attachment::Mod,144>   tesform.h:207
namespace f4m_1402f5c00 {
// Vtable of ConcreteFormFactory<BGSMod::Attachment::Mod, 144>.
extern "C" const unsigned char DAT_142c71ca8[];

// IFormFactory::UnregisterFormFactory  // src: PDB 1.10.155
extern "C" void IFormFactory_UnregisterFormFactory(unsigned char formID);

// IFormFactory::~IFormFactory  // src: PDB 1.10.155
extern "C" void IFormFactory_dtor(void* factory);

// ConcreteFormFactory<BGSMod::Attachment::Mod, 144>::~ConcreteFormFactory
// src: PDB 1.10.155
extern "C" void ConcreteFormFactory_BGSMod_Attachment_Mod_144_dtor(void* factory)
{
	*(const unsigned char**)factory = DAT_142c71ca8;
	IFormFactory_UnregisterFormFactory(0x90);
	IFormFactory_dtor(factory);
}
}   // namespace f4m_1402f5c00

// @f4 0x1402f5c20
// ConcreteObjectFormFactory<BGSMod::Attachment::Mod,144,110,1>::~ConcreteObjectFormFactory<BGSMod::Attachment::Mod,144,110,1>
namespace f4m_1402f5c30 {
uint64_t IFormFactory_UnregisterFormFactory(uint8_t);
uint64_t IFormFactory_dtor(uint64_t);

extern unsigned char DAT_142c71ca8[];

uint64_t ConcreteObjectFormFactory_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c71ca8);
    IFormFactory_UnregisterFormFactory(0x90);
    return IFormFactory_dtor(arg1);
}
}   // namespace f4m_1402f5c30

// @f4 0x1402f5cc0
// BGSTypedKeywordValueArray<5>::`scalar deleting destructor'
namespace f4m_1402f5cd0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

extern void MemoryManager_UpdateInitState(void*, void*);
extern void MemoryManager_Deallocate(void*, void*, void*);

// Stand-in (Q5 flagged until include/ has the class).
class Cls1402f5cd0 {
public:
    void* f00;              // +0x00
    uint32_t f08;           // +0x08

    Cls1402f5cd0* BGSTypedKeywordValueArray_scalar_deleting_destructor(int flags);
};

Cls1402f5cd0* Cls1402f5cd0::BGSTypedKeywordValueArray_scalar_deleting_destructor(int flags)
{
    void* obj = f00;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, obj, 0);
    f00 = 0;
    f08 = 0;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1402f5cd0

// @f4 0x1402f5d60
// BSTScatterTableEntry<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1402f5d70 {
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

// BSTScatterTableEntry<BGSMod::Attachment::Mod*, BGSTypedKeywordValueArray<5>*>: one slot of the hash table.
struct BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry {
    void* key;
    void* value;
    BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_1402f5d70

// @f4 0x1402f5db0
// BSTScatterTableEntry<BGSMod::Attachment::Mod const *,TESObjectMISC *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1402f5dc0 {
struct MemoryManager;
class AttachmentMod;
class TESObjectMISC;

struct AttachmentModEntry
{
    AttachmentMod* key;
    TESObjectMISC* value;
    AttachmentModEntry* next;

    AttachmentModEntry* BSTScatterTableEntry_scalar_deleting_destructor_2(uint32_t deletionFlags);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

AttachmentModEntry* AttachmentModEntry::BSTScatterTableEntry_scalar_deleting_destructor_2(uint32_t deletionFlags)
{
    next = nullptr;
    const uint32_t freeStorage = 1;
    if (deletionFlags & freeStorage)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1402f5dc0

// @f4 0x1402f5e00
// ConcreteFormFactory<BGSMod::Attachment::Mod,144>::`scalar deleting destructor'
namespace f4m_1402f5e10 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for BGSMod::Attachment::Mod (form type 0x90).
struct BGSModAttachmentModFormFactory {
    const void* vtable;
};

extern const void* const DAT_142c71ca8; // ConcreteFormFactory<BGSMod::Attachment::Mod, 144> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(BGSModAttachmentModFormFactory* factory);

// src: RTTI ConcreteFormFactory<BGSMod::Attachment::Mod,144> (scalar deleting destructor)
BGSModAttachmentModFormFactory* BGSModAttachmentModFormFactory_DeletingDestructor(BGSModAttachmentModFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142c71ca8;
    IFormFactory_UnregisterFormFactory(0x90);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_1402f5e10

// @f4 0x1402f5e70
// ConcreteObjectFormFactory<BGSMod::Attachment::Mod,144,110,1>::`scalar deleting destructor'
namespace f4m_1402f5e80 {
// Forward declarations for callees
extern void IFormFactory_UnregisterFormFactory(unsigned char formType);  // IFormFactory::UnregisterFormFactory
extern void IFormFactory_dtor(void *thisPtr);  // IFormFactory::~IFormFactory

extern void MemoryManager_UpdateInitState(void *cbuffer, void *initFence);  // MemoryManager::UpdateInitState
extern void MemoryManager_Deallocate(void *cbuffer, void *ptr, int zero);  // MemoryManager::Deallocate

extern void *DAT_142c71ca8;  // ConcreteFormFactory vtable
extern void *DAT_1438cc980;  // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;  // MemoryManager initFence

// Scalar deleting destructor for ConcreteObjectFormFactory<BGSMod::Attachment::Mod,144,110,1>
// src: PDB 1.10.155
void *ConcreteObjectFormFactory_scalar_deleting_destructor(void *thisPtr, int shouldDeallocate)
{
    *reinterpret_cast<void **>(thisPtr) = &DAT_142c71ca8;

    // Unregister the form factory
    IFormFactory_UnregisterFormFactory(0x90);

    // Call base destructor
    IFormFactory_dtor(thisPtr);

    if (shouldDeallocate & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, thisPtr, 0);
    }

    return thisPtr;
}
}   // namespace f4m_1402f5e80

// @f4 0x1402f5ee0
// BGSMod::Attachment::Mod::`scalar deleting destructor'
namespace f4m_1402f5ef0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void Attachment_Mod_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* Attachment_Mod_scalar_deleting_destructor(void* object, uint32_t flags)
{
    Attachment_Mod_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402f5ef0

// @f4 0x1402f5f40
// BSTArray<BGSMod::Attachment::Mod *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1402f5f50 {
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
}   // namespace f4m_1402f5f50

// @f4 0x1402f6000
// BSTArray<BGSMod::Attachment::Mod *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1402f6010 {
// The allocator a scratch array takes its blocks from: block, count and capacity, then two more words.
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
class ItemArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;  // 0x18
};

// Adds one uninitialised element and returns its index.
uint32_t BSTArray_AddUninitialized(ItemArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->base.AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_1402f6010

// @f4 0x1402f6040
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1402f6050 {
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

// BSTScatterTableEntry<BGSMod::Attachment::Mod*, BGSTypedKeywordValueArray<5>*>: one slot of the hash table.
struct BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry {
    void* key;
    void* value;
    BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMod::Attachment::Mod*, BGSTypedKeywordValueArray<5>*>>
struct BGSMod_Attachment_ModBGSTypedKeywordValueArray5EntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* BGSMod_Attachment_ModBGSTypedKeywordValueArray5EntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry), 0, false);
}
}   // namespace f4m_1402f6050

// @f4 0x1402f6090
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMod::Attachment::Mod const *,TESObjectMISC *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1402f60a0 {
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

// BSTScatterTableEntry<BGSMod::Attachment::Mod*, TESObjectMISC*>: one slot of the hash table.
struct BGSMod_Attachment_ModTESObjectMISCEntry {
    void* key;
    void* value;
    BGSMod_Attachment_ModTESObjectMISCEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMod::Attachment::Mod*, TESObjectMISC*>>
struct BGSMod_Attachment_ModTESObjectMISCEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_2(uint32_t count);
};

// Allocates the entry block for count entries.
void* BGSMod_Attachment_ModTESObjectMISCEntryAllocator::BSTScatterTableHeapAllocator_Allocate_2(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(BGSMod_Attachment_ModTESObjectMISCEntry), 0, false);
}
}   // namespace f4m_1402f60a0

// @f4 0x1402f6120
// BGSTypedKeywordValueArray<4>::Clear   bgskeyword.h:383
namespace f4m_1402f6130 {
struct Object
{
    void* link;
    uint32_t unknown008;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void MemoryManager_UpdateInitState(unsigned char* manager, int* counter);
void MemoryManager_Deallocate(unsigned char* manager, void* link, void* context);

void BGSTypedKeywordValueArray_Clear(Object* object)
{
    void* link = object->link;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, link, NULL);
    object->link = NULL;
    object->unknown008 = 0;
}
}   // namespace f4m_1402f6130

// @f4 0x1402f6180
// BGSTypedKeywordValueArray<5>::Clear   bgskeyword.h:383
namespace f4m_1402f6190 {
struct Object
{
    void* link;
    uint32_t unknown008;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void MemoryManager_UpdateInitState(unsigned char* manager, int* counter);
void MemoryManager_Deallocate(unsigned char* manager, void* link, void* context);

void BGSTypedKeywordValueArray_Clear_2(Object* object)
{
    void* link = object->link;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, link, NULL);
    object->link = NULL;
    object->unknown008 = 0;
}
}   // namespace f4m_1402f6190

// @f4 0x1402f6250
// ConcreteFormFactory<BGSMod::Attachment::Mod,144>::Create   tesform.h:210
namespace f4m_1402f6260 {
class MemoryManager;
namespace BGSMod {
namespace Attachment {
class Mod;
}
}
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSMod::Attachment::Mod* Attachment_Mod_ctor_2(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSMod::Attachment::Mod, static_cast<ENUM_FORM_ID>(144)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSMod::Attachment::Mod* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSMod::Attachment::Mod* ConcreteFormFactory<BGSMod::Attachment::Mod, static_cast<ENUM_FORM_ID>(144)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0xc8;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return Attachment_Mod_ctor_2(storage);
    }
    return nullptr;
}
}   // namespace f4m_1402f6260

// @f4 0x1402f62a0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1402f62b0 {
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
}   // namespace f4m_1402f62b0

// @f4 0x1402f62e0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMod::Attachment::Mod const *,TESObjectMISC *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1402f62f0 {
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
}   // namespace f4m_1402f62f0

// @f4 0x1402f6340
// BGSTypedKeywordValueArray<2>::FindKeyword   bgskeyword.h:397
namespace f4m_1402f6350 {
extern "C" void* BGSKeyword_GetTypedKeywordByIndex(int type, uint16_t id);

struct Cls_1402f6350 {
    uint16_t* data;
    uint32_t size;
};

extern "C" uint32_t BGSTypedKeywordValueArray_FindKeyword(Cls_1402f6350* self, void* target)
{
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = 0;
    if (self->size > i) {
        do {
            uint16_t id = self->data[i];
            if (BGSKeyword_GetTypedKeywordByIndex(2, id) == target) {
                idx = i;
                i = self->size;
            }
            ++i;
        } while (i < self->size);
    }
    return idx;
}
}   // namespace f4m_1402f6350

// @f4 0x1402f63a0
// BGSTypedKeywordValueArray<4>::FindKeyword   bgskeyword.h:397
namespace f4m_1402f63b0 {
extern "C" void* BGSKeyword_GetTypedKeywordByIndex(uint32_t a, uint32_t b);

struct Cls_1402f63b0 {
    uint16_t* data;
    uint32_t unk08;
};

extern "C" uint32_t BGSTypedKeywordValueArray_FindKeyword_2(Cls_1402f63b0* self, void* target)
{
    uint32_t idx = 0xFFFFFFFFU;
    uint32_t i = 0;
    if (self->unk08 > 0) {
        do {
            uint16_t v = self->data[i];
            void* r = BGSKeyword_GetTypedKeywordByIndex(4, v);
            if (r == target) {
                idx = i;
                i = self->unk08;
            }
            ++i;
        } while (i < self->unk08);
    }
    return idx;
}
}   // namespace f4m_1402f63b0

// @f4 0x1402f6420
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod cons   bstscattertable.h:301
namespace f4m_1402f6430 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* BSTScatterTableKernel_GetAt_3(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_1402f6430

// @f4 0x1402f6480
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,TESObjectMISC *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScatter   bstscattertable.h:301
namespace f4m_1402f6490 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* BSTScatterTableKernel_GetAt_4(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_1402f6490

// @f4 0x1402f64e0
// BSTScatterTableBase<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const    bstscattertable.h:1133
namespace f4m_1402f64f0 {
void BSCRC32_GenerateCRC(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_1402f64f0

// @f4 0x1402f6580
// BSTScatterTableBase<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,TESObjectMISC *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScatterTa   bstscattertable.h:1133
namespace f4m_1402f6590 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_1402f6590
{
    uint64_t key;
    uint64_t value;
    HashEntry_1402f6590* next;
};

struct HashMap_1402f6590
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_1402f6590* sentinel;
    uint64_t unk18;
    HashEntry_1402f6590* entries;
};

bool BSTScatterTableBase_GetAtImpl_2(HashMap_1402f6590* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_1402f6590* found = nullptr;
    if (map->entries) {
        HashEntry_1402f6590* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_1402f6590

// @f4 0x1402f6620
// ConcreteFormFactory<BGSMod::Attachment::Mod,144>::GetFormID   tesform.h:219
namespace f4m_1402f6630 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
namespace BGSMod { namespace Attachment { class Mod; } }

const ENUM_FORM_ID kOMOD = static_cast<ENUM_FORM_ID>(0x90);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSMod::Attachment::Mod, kOMOD>*)
{
    return kOMOD;
}
}   // namespace f4m_1402f6630

// @f4 0x1402f6630
// ConcreteFormFactory<BGSMod::Attachment::Mod,144>::GetFormName   tesform.h:215
namespace f4m_1402f6640 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402f6640

// @f4 0x1402f6640
// BGSTypedKeywordValue<4>::GetKeyword   bgskeyword.h:217
namespace f4m_1402f6650 {
struct Object;

struct Object
{
	unsigned short u0;
};

void BGSKeyword_GetTypedKeywordByIndex(unsigned int, unsigned int);

void BGSTypedKeywordValue_GetKeyword(Object* apThis)
{
	BGSKeyword_GetTypedKeywordByIndex(4, apThis->u0);
}
}   // namespace f4m_1402f6650

// @f4 0x1402f6650
// BGSTypedKeywordValue<5>::GetKeyword   bgskeyword.h:217
namespace f4m_1402f6660 {
struct Object;

struct Object
{
	unsigned short u0;
};

void BGSKeyword_GetTypedKeywordByIndex(unsigned int, unsigned int);

void BGSTypedKeywordValue_GetKeyword_2(Object* apThis)
{
	BGSKeyword_GetTypedKeywordByIndex(5, apThis->u0);
}
}   // namespace f4m_1402f6660

// @f4 0x1402f6660
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod cons   bstscattertable.h:236
namespace f4m_1402f6670 {
// BSTScatterTableEntry<BGSMod::Attachment::Mod*, BGSTypedKeywordValueArray<5>*>: one slot of the hash table.
struct BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry {
    void* key;
    void* value;
    BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* next;
};

// BSTScatterTableKernel for keys BGSMod::Attachment::Mod* and values BGSTypedKeywordValueArray<5>*: the counts of a hash table.
struct BGSMod_Attachment_ModBGSTypedKeywordValueArray5EntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* BSTScatterTableKernel_GetNewEntry(BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* BGSMod_Attachment_ModBGSTypedKeywordValueArray5EntryKernel::BSTScatterTableKernel_GetNewEntry(BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* entries)
{
    BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* entry = nullptr;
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
}   // namespace f4m_1402f6670

// @f4 0x1402f66c0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,TESObjectMISC *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScatter   bstscattertable.h:236
namespace f4m_1402f66d0 {
// BSTScatterTableEntry<BGSMod::Attachment::Mod*, TESObjectMISC*>: one slot of the hash table.
struct BGSMod_Attachment_ModTESObjectMISCEntry {
    void* key;
    void* value;
    BGSMod_Attachment_ModTESObjectMISCEntry* next;
};

// BSTScatterTableKernel for keys BGSMod::Attachment::Mod* and values TESObjectMISC*: the counts of a hash table.
struct BGSMod_Attachment_ModTESObjectMISCEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSMod_Attachment_ModTESObjectMISCEntry* BSTScatterTableKernel_GetNewEntry_2(BGSMod_Attachment_ModTESObjectMISCEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSMod_Attachment_ModTESObjectMISCEntry* BGSMod_Attachment_ModTESObjectMISCEntryKernel::BSTScatterTableKernel_GetNewEntry_2(BGSMod_Attachment_ModTESObjectMISCEntry* entries)
{
    BGSMod_Attachment_ModTESObjectMISCEntry* entry = nullptr;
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
}   // namespace f4m_1402f66d0

// @f4 0x1402f6740
// ConcreteObjectFormFactory<BGSMod::Attachment::Mod,144,110,1>::GetObjectCategory   tesform.h:235
namespace f4m_1402f6750 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
namespace BGSMod { namespace Attachment { class Mod; } }

const OBJECT_CATEGORY_TYPE kModObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(1);
typedef ConcreteObjectFormFactory<
    BGSMod::Attachment::Mod, static_cast<ENUM_FORM_ID>(0x90),
    static_cast<OBJECT_TYPE>(110), kModObjectCategory> ModObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const ModObjectFactory*)
{
    return kModObjectCategory;
}
}   // namespace f4m_1402f6750

// @f4 0x1402f6750
// ConcreteObjectFormFactory<BGSMod::Attachment::Mod,144,110,1>::GetObjectName   tesform.h:233
namespace f4m_1402f6760 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402f6760

// @f4 0x1402f6760
// ConcreteObjectFormFactory<BGSMod::Attachment::Mod,144,110,1>::GetObjectType   tesform.h:234
namespace f4m_1402f6770 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
namespace BGSMod { namespace Attachment { class Mod; } }

const OBJECT_TYPE kModObjectType = static_cast<OBJECT_TYPE>(110);
typedef ConcreteObjectFormFactory<
    BGSMod::Attachment::Mod, static_cast<ENUM_FORM_ID>(0x90),
    kModObjectType, static_cast<OBJECT_CATEGORY_TYPE>(1)> ModObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const ModObjectFactory*)
{
    return kModObjectType;
}
}   // namespace f4m_1402f6770

// @f4 0x1402f6770
// BGSMod::Attachment::Mod::HasFilterKeyword   bgsmod_object.h:294
namespace f4m_1402f6780 {
struct Object;

struct Object
{
    uint8_t pad0[0xb0];
    unsigned char mb0; // +0xb0
};

void BGSTypedKeywordValueArray_HasKeyword_2(void*);

void Attachment_Mod_HasFilterKeyword(Object* apArg1)
{
    BGSTypedKeywordValueArray_HasKeyword_2(&apArg1->mb0);
}
}   // namespace f4m_1402f6780

// @f4 0x1402f6780
// BGSTypedKeywordValueArray<2>::HasKeyword   bgskeyword.h:414
namespace f4m_1402f6790 {
extern "C" void* BGSKeyword_GetTypedKeywordByIndex(int mode, uint16_t value);

struct Cls_1402f6790 {
    uint16_t* data;
    uint32_t unk08;
};

extern "C" bool BGSTypedKeywordValueArray_HasKeyword(Cls_1402f6790* self, void* target)
{
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = 0;
    if (self->unk08 > i) {
        do {
            uint16_t value = self->data[i];
            if (BGSKeyword_GetTypedKeywordByIndex(2, value) == target) {
                idx = i;
                i = self->unk08;
            }
            ++i;
        } while (i < self->unk08);
    }
    return idx != 0xFFFFFFFF;
}
}   // namespace f4m_1402f6790

// @f4 0x1402f6800
// BGSTypedKeywordValueArray<4>::HasKeyword   bgskeyword.h:414
namespace f4m_1402f6810 {
struct TESForm;
TESForm* BGSKeyword_GetTypedKeywordByIndex(uint32_t type, uint16_t id);

struct FormIDList {
    bool BGSTypedKeywordValueArray_HasKeyword_2(TESForm* form);

    uint16_t* ids;
    uint32_t count;
};

// Whether the form is one of the listed type-4 forms.
bool FormIDList::BGSTypedKeywordValueArray_HasKeyword_2(TESForm* form) {
    uint32_t index = 0xffffffff;
    for (uint32_t i = 0; i < count; ++i) {
        if (BGSKeyword_GetTypedKeywordByIndex(4, ids[i]) == form) {
            index = i;
            i = count;
        }
    }
    return index != 0xffffffff;
}
}   // namespace f4m_1402f6810

// @f4 0x1402f6880
// BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>::Hash   bstscattertable.h:1634
namespace f4m_1402f6890 {
void BSCRC32_GenerateCRC(uint32_t& hash, void* key, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* object, void* const& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, key, 0);
    return hash;
}
}   // namespace f4m_1402f6890

// @f4 0x1402f69a0
// BGSTypedKeywordValue<2>::Load   bgskeyword.h:251
namespace f4m_1402f69b0 {
extern "C" void* __cdecl __RTDynamicCast(void*, long, void*, void*, int);

class TESFile;

class TESForm {
public:
	virtual ~TESForm();
	TESFile* GetFile(int aiIndex);
	static void AddCompileIndex(unsigned int& arFormID, TESFile* apFile);
	static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class BGSKeyword : public TESForm {
public:
	enum KeywordType {
		KT_NONE = 0,
		KT_COMPONENT_TECH_LEVEL = 1,
		KT_ATTACH_POINT = 2
	};
	static unsigned short GetIndexForTypedKeyword(const BGSKeyword* apKeyword, KeywordType aeType);
};

namespace BSStreamer {
class ScrapStreamer {
public:
	void* unk00;
	void* unk08;
	const char* pCurrent;
	void* unk18;

	template <class T>
	T Read()
	{
		T kValue;
		char* pDest = (char*)&kValue;
		for (unsigned int i = 0; i < sizeof(T); ++i)
			pDest[i] = *pCurrent++;
		return kValue;
	}
};
}

template <int TYPE>
class BGSTypedKeywordValue {
public:
	unsigned short KeywordIndex;

	void BGSTypedKeywordValue_Load(BSStreamer::ScrapStreamer& arStream, TESForm* apOwner);
};

// src: PC_PDB_2019 0x1402f69b0
template <>
void BGSTypedKeywordValue<2>::BGSTypedKeywordValue_Load(BSStreamer::ScrapStreamer& arStream, TESForm* apOwner)
{
	unsigned int uiid = arStream.Read<unsigned int>();
	BGSKeyword* pKeyword;
	if (uiid && apOwner) {
		TESForm::AddCompileIndex(uiid, apOwner->GetFile(-1));
		pKeyword = (BGSKeyword*)__RTDynamicCast(TESForm::GetFormByNumericID(uiid), 0, (void*)&typeid(TESForm), (void*)&typeid(BGSKeyword), 0);
	} else {
		// not resolved here: keep the raw id (null when no id was saved)
		pKeyword = (BGSKeyword*)(uintptr_t)uiid;
	}
	if (pKeyword)
		KeywordIndex = BGSKeyword::GetIndexForTypedKeyword(pKeyword, BGSKeyword::KT_ATTACH_POINT);
}
}   // namespace f4m_1402f69b0

// @f4 0x1402f6a60
// BGSTypedKeywordValue<2>::Load   bgskeyword.h:241
namespace f4m_1402f6a70 {
uint64_t TESFile_GetChunkData(uint64_t, uint64_t, uint32_t);
uint64_t BGSTypedKeywordValue_Load_2(uint64_t, uint32_t, uint64_t);

uint64_t BGSTypedKeywordValue_Load_3(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint32_t outputValue1;
    outputValue1 = 0;
    TESFile_GetChunkData(arg2, reinterpret_cast<uintptr_t>(&outputValue1), 4);
    const uint32_t value3 = outputValue1;
    const uint64_t callResult2 = BGSTypedKeywordValue_Load_2(arg1, value3, arg3);
    return callResult2;
}
}   // namespace f4m_1402f6a70

// @f4 0x1402f6ab0
// BGSTypedKeywordValue<4>::Load   bgskeyword.h:261
namespace f4m_1402f6ac0 {
class TESForm {
public:
    virtual void Unknown();
};

class BGSKeyword : public TESForm {
public:
    virtual void Unknown();
};

// The keyword slot table a form id is resolved through.
struct KeywordSlotArray {
    void** slots;
    uint32_t count;
};

void* TESForm_GetFile(KeywordSlotArray* array, int32_t index);
void TESForm_AddCompileIndex(uint32_t* id, void* entry);
void* TESForm_GetFormByNumericID(uint32_t formID);
uint16_t BGSKeyword_GetIndexForTypedKeyword(void* keyword, uint32_t mode);

// Resolves a form id to its keyword and stores the keyword's index in the slot array.  src: reasoned name
void LoadKeywordSlot(uint16_t* out, uint32_t formID, KeywordSlotArray* array)
{
    TESForm* form = (TESForm*)(uintptr_t)formID;      // the id is carried in the reference until it resolves
    uint32_t id = (uint32_t)(uintptr_t)form;
    if (id && array) {
        TESForm_AddCompileIndex(&id, TESForm_GetFile(array, -1));
        form = dynamic_cast<BGSKeyword*>((TESForm*)TESForm_GetFormByNumericID(id));
    }
    if (form)
        *out = BGSKeyword_GetIndexForTypedKeyword(form, 4);
}
}   // namespace f4m_1402f6ac0

// @f4 0x1402f6b30
// BGSTypedKeywordValue<5>::Load   bgskeyword.h:261
namespace f4m_1402f6b40 {
extern unsigned char DAT_1436cb140[];
extern unsigned char DAT_1436cdf48[];
__int64 TESForm_GetFormByNumericID(int);
__int64 TESForm_GetFile(__int64, int);
void TESForm_AddCompileIndex(__int64, __int64);
__int64 BGSKeyword_GetIndexForTypedKeyword(__int64, int);
__int64 RTDynamicCast(__int64, int, __int64, __int64, int);

__int64 BGSTypedKeywordValue_Load_4(__int64 a0, int a1, __int64 a2)
{
    __int64 v1002;
    __int64 v1003;
    int v_lh1;
    unsigned int v1004;
    __int64 v1005;
    __int64 v1010;
    __int64 v1019;
    __int64 v1020;
    unsigned int v1034;
    __int64 v1039;
    __int64 v1048;
    __int64 v1049;
    unsigned int v1050;
    __int64 v1051;
    unsigned int v1064;
    __int64 v1065;
    v1002 = (unsigned int)((unsigned int)(a1));
    v1003 = (__int64)((__int64)(a0));
    v_lh1 = (int)((unsigned int)(v1002));
    if ((unsigned int)(a1) != (unsigned int)0) {
        if ((__int64)(a2) != (__int64)0) {
            v1004 = (unsigned int)((int)(-1));
            v1005 = (__int64)((__int64)(a2));
            v1010 = (__int64)TESForm_GetFile((__int64)(v1005), (int)((int)(v1004)));
            v1019 = (__int64)((__int64)&v_lh1);
            v1020 = (__int64)(v1010);
            TESForm_AddCompileIndex((__int64)(v1019), (__int64)(v1020));
            v1034 = (unsigned int)(v_lh1);
            v1039 = (__int64)TESForm_GetFormByNumericID((int)((int)(v1034)));
            v1048 = (__int64)((__int64)DAT_1436cdf48);
            v1049 = (__int64)((__int64)DAT_1436cb140);
            v1050 = (unsigned int)((unsigned int)0);
            v1051 = (__int64)(v1039);
            v1002 = (__int64)RTDynamicCast((__int64)(v1051), (int)((int)(v1050)), (__int64)(v1049), (__int64)(v1048), (int)((int)0));
        }
    }
    if (v1002 != (__int64)0) {
        v1064 = (unsigned int)((int)5);
        v1065 = (__int64)(v1002);
        v1002 = (__int64)BGSKeyword_GetIndexForTypedKeyword((__int64)(v1065), (int)((int)(v1064)));
        *(unsigned short*)((char*)(v1003)) = (unsigned short)((unsigned short)(v1002));
    }
    return (__int64)(v1002);
}
}   // namespace f4m_1402f6b40

// @f4 0x1402f6ef0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod cons   bstscattertable.h:148
namespace f4m_1402f6f00 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1402f6f00

// @f4 0x1402f6f00
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,TESObjectMISC *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScatter   bstscattertable.h:148
namespace f4m_1402f6f10 {
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_1402f6f10

// @f4 0x1402f6f10
// BSTScatterTableDefaultKVStorage<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *>::QKey   bstscattertable.h:1615
namespace f4m_1402f6f20 {
void* BSTScatterTableDefaultKVStorage_QKey(void* value)
{
    return value;
}
}   // namespace f4m_1402f6f20

// @f4 0x1402f6f20
// BSTScatterTableDefaultKVStorage<BGSMod::Attachment::Mod const *,TESObjectMISC *>::QKey   bstscattertable.h:1615
namespace f4m_1402f6f30 {
void* BSTScatterTableDefaultKVStorage_QKey_2(void* value)
{
    return value;
}
}   // namespace f4m_1402f6f30

// @f4 0x1402f6f30
// BSTScatterTableEntry<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1402f6f40 {
void* BSTScatterTableEntry_QKey(void* value)
{
    return value;
}
}   // namespace f4m_1402f6f40

// @f4 0x1402f6f40
// BSTScatterTableEntry<BGSMod::Attachment::Mod const *,TESObjectMISC *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1402f6f50 {
void* BSTScatterTableEntry_QKey_2(void* value)
{
    return value;
}
}   // namespace f4m_1402f6f50

// @f4 0x1402f6f50
// BGSMod::Attachment::Mod::QLvlsPerTierScaledOffset   bgsmod_object.h:274
namespace f4m_1402f6f60 {
struct Record_1402f6f60
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned int unkc0;
    unsigned char value;
};

unsigned char Attachment_Mod_QLvlsPerTierScaledOffset(const Record_1402f6f60* record)
{
    return record->value;
}
}   // namespace f4m_1402f6f60

// @f4 0x1402f6f60
// BGSMod::Attachment::Mod::QMaxRank   bgsmod_object.h:272
namespace f4m_1402f6f70 {
// An object with a byte flag at offset 0xC3.
struct Object1402f6f70 {
    uint8_t unk000[0xC3];
    bool unkC3;

    bool Attachment_Mod_QMaxRank();
};

// Returns the byte flag at 0xC3.
bool Object1402f6f70::Attachment_Mod_QMaxRank()
{
    return unkC3;
}
}   // namespace f4m_1402f6f70

// @f4 0x1402f6f70
// BGSMod::Attachment::LoadDataT<100>::QOwner   bgsmod_object.h:128
namespace f4m_1402f6f80 {
struct Obj {
    char m_pad_0x0[0x330];
    void* m_value;
};

void* Attachment_LoadDataT_QOwner(Obj* self) { return self->m_value; }
}   // namespace f4m_1402f6f80

// @f4 0x1402f6f80
// BGSMod::Attachment::LoadDataT<100>::QParent   bgsmod_object.h:126
namespace f4m_1402f6f90 {
struct Obj { char m_pad[1]; };
Obj* Attachment_LoadDataT_QParent(Obj* self) { return (Obj*)((char*)self + 0x338); }
}   // namespace f4m_1402f6f90

// @f4 0x1402f6f90
// BSQueuedResourceCollectionBase::QParent   bsqueuedresourcecollection.h:45
namespace f4m_1402f6fa0 {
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
    void* unk48;
};

void* BSQueuedResourceCollectionBase_QParent(UnkObject* self) {
    return self->unk48;
}
}   // namespace f4m_1402f6fa0

// @f4 0x1402f6fa0
// BSTHashMapBase<BSTHashMapTraits<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTDefaultScatterTable<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *> > >::QSize   bsthashmap.h:309
namespace f4m_1402f6fb0 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_1402f6fb0

// @f4 0x1402f6fb0
// BSTScatterTableBase<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const    bstscattertable.h:1243
namespace f4m_1402f6fc0 {
struct Record_1402f6fc0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl(const Record_1402f6fc0* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1402f6fc0

// @f4 0x1402f6fc0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod cons   bstscattertable.h:163
namespace f4m_1402f6fd0 {
// src: reasoned name

extern unsigned char DAT_1436e2198[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_1436e2198;
}
}   // namespace f4m_1402f6fd0

// @f4 0x1402f6fd0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,TESObjectMISC *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScatter   bstscattertable.h:163
namespace f4m_1402f6fe0 {
// src: reasoned name

extern unsigned char DAT_1436e219c[];

void* BSTScatterTableKernel_QTerminatorAddr_2()
{
    return DAT_1436e219c;
}
}   // namespace f4m_1402f6fe0

// @f4 0x1402f6fe0
// BSTScatterTableDefaultKVStorage<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *>::QValue   bstscattertable.h:1616
namespace f4m_1402f6ff0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402f6ff0

// @f4 0x1402f6ff0
// BSTScatterTableDefaultKVStorage<BGSMod::Attachment::Mod const *,TESObjectMISC *>::QValue   bstscattertable.h:1616
namespace f4m_1402f7000 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402f7000

// @f4 0x1402f7000
// BSTScatterTableEntry<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1402f7010 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402f7010

// @f4 0x1402f7010
// BSTScatterTableEntry<BGSMod::Attachment::Mod const *,TESObjectMISC *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1402f7020 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402f7020

// @f4 0x1402f7020
// BSTScatterTableBase<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const    bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1402f7030 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_3(unsigned char* table, void* entries, uint32_t hash, const void* item);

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
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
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
                BSTScatterTableKernel_SetAt_3(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1402f7030
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402f7130
// BSTScatterTableBase<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,TESObjectMISC *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScatterTa   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1402f7140 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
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

void BSTScatterTableBase_Rehash_2(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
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
}   // namespace f4m_1402f7140
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402f7240
// BSTHashMapBase<BSTHashMapTraits<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTDefaultScatterTable<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *> > >::Remove   bsthashmap.h:238
namespace f4m_1402f7250 {
struct UnkTable_1402f7250
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1402f7250
{
    uint64_t unk00;
    UnkTable_1402f7250 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_1402f7250* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_1402f7250* owner, uint64_t* key)
{
    UnkTable_1402f7250* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1402f7250

// @f4 0x1402f7290
// BSTHashMapBase<BSTHashMapTraits<BGSMod::Attachment::Mod const *,TESObjectMISC *,BSTDefaultScatterTable<BGSMod::Attachment::Mod const *,TESObjectMISC *> > >::Remove   bsthashmap.h:238
namespace f4m_1402f72a0 {
struct UnkTable_1402f72a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1402f72a0
{
    uint64_t unk00;
    UnkTable_1402f72a0 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_2(UnkTable_1402f72a0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_2(UnkOwner_1402f72a0* owner, uint64_t* key)
{
    UnkTable_1402f72a0* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_2(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1402f72a0

// @f4 0x1402f72e0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod cons   bstscattertable.h:691
namespace f4m_1402f72f0 {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool BSTScatterTableKernel_ConditionalRemoveAt(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool BSTScatterTableKernel_Remove(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::BSTScatterTableKernel_Remove(Entry* table, uint32_t hash, const uint32_t& key)
{
    Pair removed;
    return BSTScatterTableKernel_ConditionalRemoveAt(table, hash, key, removed);
}
}   // namespace f4m_1402f72f0

// @f4 0x1402f7300
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,TESObjectMISC *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScatter   bstscattertable.h:691
namespace f4m_1402f7310 {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool BSTScatterTableKernel_ConditionalRemoveAt_2(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool BSTScatterTableKernel_Remove_2(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::BSTScatterTableKernel_Remove_2(Entry* table, uint32_t hash, const uint32_t& key)
{
    Pair removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_2(table, hash, key, removed);
}
}   // namespace f4m_1402f7310

// @f4 0x1402f7320
// BSTScatterTableBase<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const    bstscattertable.h:1159
namespace f4m_1402f7330 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};
struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t available;
    uint32_t lastFreeIndex;
    HashEntry* sentinel;
    void* allocator;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(HashTable* table, HashEntry* entries, uint32_t hash,
                   const uint64_t* key, bool* removed);

bool BSTScatterTableBase_RemoveImpl(HashTable* table, const uint64_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool removed;
    return BSTScatterTableKernel_ConditionalRemoveAt(table, table->entries, hash, key, &removed);
}
}   // namespace f4m_1402f7330

// @f4 0x1402f7370
// BSTScatterTableBase<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,TESObjectMISC *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScatterTa   bstscattertable.h:1159
namespace f4m_1402f7380 {
struct HashedNameTable
{
    void* header[4];
    void* buckets;
};

extern void BSCRC32_GenerateCRC(unsigned* hashOut, const char* name, int flags);
extern void BSTScatterTableKernel_ConditionalRemoveAt_2(HashedNameTable* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName_1402f7380(HashedNameTable* table, const char** name)
{
    unsigned hash;
    BSCRC32_GenerateCRC(&hash, *name, 0);
    bool inserted;
    BSTScatterTableKernel_ConditionalRemoveAt_2(table, table->buckets, hash, name, &inserted);
}
}   // namespace f4m_1402f7380

// @f4 0x1402f73e0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod cons   bstscattertable.h:370
namespace f4m_1402f73f0 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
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
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_3(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1402f73f0

// @f4 0x1402f7530
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,TESObjectMISC *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScatter   bstscattertable.h:370
namespace f4m_1402f7540 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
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
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_4(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1402f7540

// @f4 0x1402f7680
// BSTScatterTableBase<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSTypedKeywordValueArray<5> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const    bstscattertable.h:1077
namespace f4m_1402f7690 {
struct HashMap_1402f7690
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1402f7690* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1402f7690* map);

void BSTScatterTableBase_SetAtImpl_3(HashMap_1402f7690* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1402f7690

// @f4 0x1402f7710
// BSTScatterTableBase<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,TESObjectMISC *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScatterTa   bstscattertable.h:1077
namespace f4m_1402f7720 {
struct HashMap_1402f7720
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_1402f7720* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_1402f7720* map);

void BSTScatterTableBase_SetAtImpl_4(HashMap_1402f7720* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_1402f7720

// @f4 0x1429c18a0
// BGSMod::Attachment::`dynamic initializer for 'AllLooseModMap''   bgsmod_object.cpp:162
namespace f4m_1429c18b0 {
extern uint8_t BGSMod_Attachment_destroy_AllLooseModMap;
void* atexit_f(void*);

void* BGSMod_Attachment_init_AllLooseModMap(void) {
    return atexit_f(&BGSMod_Attachment_destroy_AllLooseModMap);
}
}   // namespace f4m_1429c18b0

// @f4 0x1429c18b0
// BGSMod::Attachment::`dynamic initializer for 'AllModAssociationsMap''   bgsmod_object.cpp:159
namespace f4m_1429c18c0 {
extern uint8_t BGSMod_Attachment_destroy_AllModAssociationsMap;
void* atexit_f(void*);

void* BGSMod_Attachment_init_AllModAssociationsMap(void) {
    return atexit_f(&BGSMod_Attachment_destroy_AllModAssociationsMap);
}
}   // namespace f4m_1429c18c0

// @f4 0x1429c18c0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429c18d0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429c18d0

// @f4 0x1429c18d0
// BGSMod::Attachment::`dynamic initializer for 'FirstPersonSuffix''   bgsmod_object.cpp:166
namespace f4m_1429c18e0 {
class BSFixedString;

extern BSFixedString BGSMod_Attachment_FirstPersonSuffix;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BGSMod_Attachment_destroy_FirstPersonSuffix();
extern int atexit_f(void (*cleanup)());

void BGSMod_Attachment_init_FirstPersonSuffix()
{
    BSFixedString_ctor(&BGSMod_Attachment_FirstPersonSuffix, "_1st");
    atexit_f(BGSMod_Attachment_destroy_FirstPersonSuffix);
}
}   // namespace f4m_1429c18e0

// @f4 0x1429c1900
// BGSMod::Attachment::`dynamic initializer for 'HighResLODSuffix''   bgsmod_object.cpp:167
namespace f4m_1429c1910 {
extern unsigned char BGSMod_Attachment_HighResLODSuffix[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void BGSMod_Attachment_destroy_HighResLODSuffix();

void BGSMod_Attachment_init_HighResLODSuffix()
{
    BSFixedString_ctor(BGSMod_Attachment_HighResLODSuffix, "_1");
    atexit_f(BGSMod_Attachment_destroy_HighResLODSuffix);
}
}   // namespace f4m_1429c1910

// @f4 0x1429c1930
// `dynamic initializer for 'InspectMenu_NullMod''   bgsmod_object.cpp:59
namespace f4m_1429c1940 {
extern char InspectMenu_NullMod_f;
extern char DAT_142c71850;
extern char destroy_InspectMenu_NullMod;

void BGSDefaultObject_ctor(void* owner, const char* name, unsigned char flag, void* handler);
void atexit_f(void* object);

void init_InspectMenu_NullMod(void)
{
    BGSDefaultObject_ctor(&InspectMenu_NullMod_f, "InspectMenu_NullMod_DO", 4, &DAT_142c71850);
    return atexit_f(&destroy_InspectMenu_NullMod);
}
}   // namespace f4m_1429c1940

// @f4 0x1429c1970
// `anonymous namespace'::`dynamic initializer for 'ModCreationSkillGlobalList''   bgsmod_object.cpp:64
namespace f4m_1429c1980 {
extern unsigned char DAT_1458e3030[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_ModCreationSkillGlobalList();

void init_ModCreationSkillGlobalList()
{
    BGSDefaultObject_ctor(DAT_1458e3030, "ModCreationSkillGlobalList_DO", 0x5e, "This form list should contain the same number of items as ModCreationSkillKeywordList_DO. If a mod/object has the keyword in the other list, the matching global in this list is added to the created mod rank.");
    atexit_f(destroy_ModCreationSkillGlobalList);
}
}   // namespace f4m_1429c1980

// @f4 0x1429c19b0
// `anonymous namespace'::`dynamic initializer for 'ModCreationSkillKeywordList''   bgsmod_object.cpp:63
namespace f4m_1429c19c0 {
extern unsigned char DAT_1458e2ff8[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_ModCreationSkillKeywordList();

void init_ModCreationSkillKeywordList()
{
    BGSDefaultObject_ctor(DAT_1458e2ff8, "ModCreationSkillKeywordList_DO", 0x5e, "This form list should contain the same number of items as ModCreationSkillGlobalList_DO. If a mod/object has the keyword in the list, the matching global in the other list is added to the created mod rank.");
    atexit_f(destroy_ModCreationSkillKeywordList);
}
}   // namespace f4m_1429c19c0

// @f4 0x1429c19f0
// BGSMod::Attachment::`anonymous namespace'::`dynamic initializer for 'OMODregister''   bgsmod_object.cpp:189
namespace f4m_1429c1a00 {
extern unsigned char DAT_1458e3078[];
void RegisterComponentAccessFunction_ctor(void*, unsigned char, void (*)());
void BGSMod_Attachment_GetComponentsOMOD();

void BGSMod_Attachment_init_OMODregister()
{
    RegisterComponentAccessFunction_ctor(DAT_1458e3078, 0x90, BGSMod_Attachment_GetComponentsOMOD);
}
}   // namespace f4m_1429c1a00

// @f4 0x1429c1a10
// BGSMod::Attachment::`dynamic initializer for 'iDefaultObjectModKeywordChance''   bgsmod_object.cpp:164
namespace f4m_1429c1a20 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char BGSMod_Attachment_iDefaultObjectModKeywordChance[];
void SettingT_InitCollection();
void BGSMod_Attachment_destroy_iDefaultObjectModKeywordChance();
int atexit_f(void (*callback)());

// src: string iDefaultObjectModKeywordChance; registers the game setting and its exit handler.
int RegisterIDefaultObjectModKeywordChance() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(BGSMod_Attachment_iDefaultObjectModKeywordChance);
    etMemContextS = previousCategory;
    return atexit_f(BGSMod_Attachment_destroy_iDefaultObjectModKeywordChance);
}
}   // namespace f4m_1429c1a20

// @f4 0x1429c1a70
// `anonymous namespace'::`dynamic initializer for 'iLootJoyEpicTiersAllowedBelow''   bgsmod_object.cpp:69
namespace f4m_1429c1a80 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1436e1fc0[];
void SettingT_InitCollection();
void destroy_iLootJoyEpicTiersAllowedBelow();
int atexit_f(void (*callback)());

// src: string iLootJoyEpicTiersAllowedBelow; registers the game setting and its exit handler.
int RegisterILootJoyEpicTiersAllowedBelow() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1436e1fc0);
    etMemContextS = previousCategory;
    return atexit_f(destroy_iLootJoyEpicTiersAllowedBelow);
}
}   // namespace f4m_1429c1a80

// @f4 0x1429c1ad0
// `anonymous namespace'::`dynamic initializer for 'iLootJoyLevelsPerTier''   bgsmod_object.cpp:66
namespace f4m_1429c1ae0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1436e1f78[];
void SettingT_InitCollection();
void destroy_iLootJoyLevelsPerTier();
int atexit_f(void (*callback)());

// src: string iLootJoyLevelsPerTier; registers the game setting and its exit handler.
int RegisterILootJoyLevelsPerTier() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1436e1f78);
    etMemContextS = previousCategory;
    return atexit_f(destroy_iLootJoyLevelsPerTier);
}
}   // namespace f4m_1429c1ae0

// @f4 0x1429c1b30
// `anonymous namespace'::`dynamic initializer for 'iLootJoyLvlsPerTierScaledOffset''   bgsmod_object.cpp:67
namespace f4m_1429c1b40 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1436e1f90[];
void SettingT_InitCollection();
void destroy_iLootJoyLvlsPerTierScaledOffset();
int atexit_f(void (*callback)());

// src: string iLootJoyLvlsPerTierScaledOffset; registers the game setting and its exit handler.
int RegisterILootJoyLvlsPerTierScaledOffset() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1436e1f90);
    etMemContextS = previousCategory;
    return atexit_f(destroy_iLootJoyLvlsPerTierScaledOffset);
}
}   // namespace f4m_1429c1b40

// @f4 0x1429c1b90
// `anonymous namespace'::`dynamic initializer for 'iLootJoyMaxRankDefault''   bgsmod_object.cpp:70
namespace f4m_1429c1ba0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1436e1fd8[];
void SettingT_InitCollection();
void destroy_iLootJoyMaxRankDefault();
int atexit_f(void (*callback)());

// src: string iLootJoyMaxRankDefault; registers the game setting and its exit handler.
int RegisterILootJoyMaxRankDefault() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1436e1fd8);
    etMemContextS = previousCategory;
    return atexit_f(destroy_iLootJoyMaxRankDefault);
}
}   // namespace f4m_1429c1ba0

// @f4 0x1429c1bf0
// `anonymous namespace'::`dynamic initializer for 'iLootJoyStandardTiersAllowedBelow''   bgsmod_object.cpp:68
namespace f4m_1429c1c00 {
struct GameSetting;
struct GameSettingCollection
{
    virtual void Destroy();
    virtual void Add(GameSetting* setting);
};

extern __declspec(thread) int32_t etMemContextS;
extern GameSetting DAT_1436e1fa8;
extern GameSettingCollection* SettingT_pCollection;
void SettingT_InitCollection();
void destroy_iLootJoyStandardTiersAllowedBelow();
int atexit_f(void (*cleanup)());

int init_iLootJoyStandardTiersAllowedBelow()
{
    int32_t* context = &etMemContextS;
    const int32_t previous = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_1436e1fa8);
    *context = previous;
    return atexit_f(destroy_iLootJoyStandardTiersAllowedBelow);
}
}   // namespace f4m_1429c1c00

// @f4 0x1429c1c50
// BGSMod::Attachment::`anonymous namespace'::`dynamic initializer for 'sObjectModFactory''   bgsmod_object.cpp:187
namespace f4m_1429c1c60 {
extern void* sObjectModFactory_f;
extern void* DAT_142c71cf8[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void BGSMod_Attachment_destroy_sObjectModFactory();
int atexit_f(void (*apFunc)());

void BGSMod_Attachment_init_sObjectModFactory()
{
	IFormFactory_RegisterFormFactory(0x90, &sObjectModFactory_f);
	sObjectModFactory_f = DAT_142c71cf8;
	atexit_f(BGSMod_Attachment_destroy_sObjectModFactory);
}
}   // namespace f4m_1429c1c60

// @f4 0x1429c1c80
// `anonymous namespace'::`dynamic initializer for 'sRankSuffix00''   bgsmod_object.cpp:72
namespace f4m_1429c1c90 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1436e1ff0[];
void SettingT_InitCollection();
void destroy_sRankSuffix00();
int atexit_f(void (*callback)());

// src: string sRankSuffix00; registers the game setting and its exit handler.
int RegisterSRankSuffix00() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1436e1ff0);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sRankSuffix00);
}
}   // namespace f4m_1429c1c90

// @f4 0x1429c1ce0
// `anonymous namespace'::`dynamic initializer for 'sRankSuffix01''   bgsmod_object.cpp:73
namespace f4m_1429c1cf0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1436e2008[];
void SettingT_InitCollection();
void destroy_sRankSuffix01();
int atexit_f(void (*callback)());

// src: string sRankSuffix01; registers the game setting and its exit handler.
int RegisterSRankSuffix01() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1436e2008);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sRankSuffix01);
}
}   // namespace f4m_1429c1cf0

// @f4 0x1429c1d40
// `anonymous namespace'::`dynamic initializer for 'sRankSuffix02''   bgsmod_object.cpp:74
namespace f4m_1429c1d50 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1436e2020[];
void SettingT_InitCollection();
void destroy_sRankSuffix02();
int atexit_f(void (*callback)());

// src: string sRankSuffix02; registers the game setting and its exit handler.
int RegisterSRankSuffix02() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1436e2020);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sRankSuffix02);
}
}   // namespace f4m_1429c1d50

// @f4 0x1429c1da0
// `anonymous namespace'::`dynamic initializer for 'sRankSuffix03''   bgsmod_object.cpp:75
namespace f4m_1429c1db0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1436e2038[];
void SettingT_InitCollection();
void destroy_sRankSuffix03();
int atexit_f(void (*callback)());

// src: string sRankSuffix03; registers the game setting and its exit handler.
int RegisterSRankSuffix03() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1436e2038);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sRankSuffix03);
}
}   // namespace f4m_1429c1db0

// @f4 0x1429c1e00
// `anonymous namespace'::`dynamic initializer for 'sRankSuffix04''   bgsmod_object.cpp:76
namespace f4m_1429c1e10 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1436e2050[];
void SettingT_InitCollection();
void destroy_sRankSuffix04();
int atexit_f(void (*callback)());

// src: string sRankSuffix04; registers the game setting and its exit handler.
int RegisterSRankSuffix04() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1436e2050);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sRankSuffix04);
}
}   // namespace f4m_1429c1e10

// @f4 0x1429c1e60
// `anonymous namespace'::`dynamic initializer for 'sRankSuffix05''   bgsmod_object.cpp:77
namespace f4m_1429c1e70 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1436e2068[];
void SettingT_InitCollection();
void destroy_sRankSuffix05();
int atexit_f(void (*callback)());

// src: string sRankSuffix05; registers the game setting and its exit handler.
int RegisterSRankSuffix05() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1436e2068);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sRankSuffix05);
}
}   // namespace f4m_1429c1e70

// @f4 0x1429c1ec0
// `anonymous namespace'::`dynamic initializer for 'sRankSuffix06''   bgsmod_object.cpp:78
namespace f4m_1429c1ed0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1436e2080[];
void SettingT_InitCollection();
void destroy_sRankSuffix06();
int atexit_f(void (*callback)());

// src: string sRankSuffix06; registers the game setting and its exit handler.
int RegisterSRankSuffix06() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1436e2080);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sRankSuffix06);
}
}   // namespace f4m_1429c1ed0

// @f4 0x1429c1f20
// `anonymous namespace'::`dynamic initializer for 'sRankSuffix07''   bgsmod_object.cpp:79
namespace f4m_1429c1f30 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1436e2098[];
void SettingT_InitCollection();
void destroy_sRankSuffix07();
int atexit_f(void (*callback)());

// src: string sRankSuffix07; registers the game setting and its exit handler.
int RegisterSRankSuffix07() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1436e2098);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sRankSuffix07);
}
}   // namespace f4m_1429c1f30

// @f4 0x1429c1f80
// `anonymous namespace'::`dynamic initializer for 'sRankSuffix08''   bgsmod_object.cpp:80
namespace f4m_1429c1f90 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1436e20b0[];
void SettingT_InitCollection();
void destroy_sRankSuffix08();
int atexit_f(void (*callback)());

// src: string sRankSuffix08; registers the game setting and its exit handler.
int RegisterSRankSuffix08() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1436e20b0);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sRankSuffix08);
}
}   // namespace f4m_1429c1f90

// @f4 0x1429c1fe0
// `anonymous namespace'::`dynamic initializer for 'sRankSuffix09''   bgsmod_object.cpp:81
namespace f4m_1429c1ff0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1436e20c8[];
void SettingT_InitCollection();
void destroy_sRankSuffix09();
int atexit_f(void (*callback)());

// src: string sRankSuffix09; registers the game setting and its exit handler.
int RegisterSRankSuffix09() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1436e20c8);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sRankSuffix09);
}
}   // namespace f4m_1429c1ff0

// @f4 0x1429c2040
// `anonymous namespace'::`dynamic initializer for 'sRankSuffix10''   bgsmod_object.cpp:82
namespace f4m_1429c2050 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1436e20e0[];
void SettingT_InitCollection();
void destroy_sRankSuffix10();
int atexit_f(void (*callback)());

// src: string sRankSuffix10; registers the game setting and its exit handler.
int RegisterSRankSuffix10() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1436e20e0);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sRankSuffix10);
}
}   // namespace f4m_1429c2050

// @f4 0x1429c20a0
// `anonymous namespace'::`dynamic initializer for 'sRankSuffixXX''   bgsmod_object.cpp:83
namespace f4m_1429c20b0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1436e20f8[];
void SettingT_InitCollection();
void destroy_sRankSuffixXX();
int atexit_f(void (*callback)());

// src: string sRankSuffixXX; registers the game setting and its exit handler.
int RegisterSRankSuffixXX() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1436e20f8);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sRankSuffixXX);
}
}   // namespace f4m_1429c20b0

// @f4 0x142b62db0
// BGSMod::Attachment::`dynamic atexit destructor for 'AllLooseModMap''
namespace f4m_142b62dc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436e2148;
void BSTScatterTableBase_dtor_2(void *object);

void BGSMod_Attachment_destroy_AllLooseModMap_2() { BSTScatterTableBase_dtor_2(&DAT_1436e2148); }
}   // namespace f4m_142b62dc0

// @f4 0x142b62dc0
// BGSMod::Attachment::`dynamic atexit destructor for 'AllModAssociationsMap''
namespace f4m_142b62dd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436e2118;
void BSTScatterTableBase_dtor(void *object);

void BGSMod_Attachment_destroy_AllModAssociationsMap_2() { BSTScatterTableBase_dtor(&DAT_1436e2118); }
}   // namespace f4m_142b62dd0

// @f4 0x142b62dd0
// BGSMod::Attachment::`dynamic atexit destructor for 'FirstPersonSuffix''
namespace f4m_142b62de0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSMod_Attachment_FirstPersonSuffix;
void BSFixedString_dtor(void *object);

void BGSMod_Attachment_destroy_FirstPersonSuffix() { BSFixedString_dtor(&BGSMod_Attachment_FirstPersonSuffix); }
}   // namespace f4m_142b62de0

// @f4 0x142b62de0
// BGSMod::Attachment::`dynamic atexit destructor for 'HighResLODSuffix''
namespace f4m_142b62df0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSMod_Attachment_HighResLODSuffix;
void BSFixedString_dtor(void *object);

void BGSMod_Attachment_destroy_HighResLODSuffix() { BSFixedString_dtor(&BGSMod_Attachment_HighResLODSuffix); }
}   // namespace f4m_142b62df0

// @f4 0x142b62df0
// `dynamic atexit destructor for 'InspectMenu_NullMod''
namespace f4m_142b62e00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char InspectMenu_NullMod_f;
void BGSDefaultObject_dtor(void *object);

void destroy_InspectMenu_NullMod_2() { BGSDefaultObject_dtor(&InspectMenu_NullMod_f); }
}   // namespace f4m_142b62e00

// @f4 0x142b62e00
// `anonymous namespace'::`dynamic atexit destructor for 'ModCreationSkillGlobalList''
namespace f4m_142b62e10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e3030;
void BGSDefaultObject_dtor(void *object);

void destroy_ModCreationSkillGlobalList() { BGSDefaultObject_dtor(&DAT_1458e3030); }
}   // namespace f4m_142b62e10

// @f4 0x142b62e10
// `anonymous namespace'::`dynamic atexit destructor for 'ModCreationSkillKeywordList''
namespace f4m_142b62e20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e2ff8;
void BGSDefaultObject_dtor(void *object);

void destroy_ModCreationSkillKeywordList() { BGSDefaultObject_dtor(&DAT_1458e2ff8); }
}   // namespace f4m_142b62e20

// @f4 0x142b62e20
// BGSMod::Attachment::`dynamic atexit destructor for 'iDefaultObjectModKeywordChance''
namespace f4m_142b62e30 {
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

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting BGSMod_Attachment_iDefaultObjectModKeywordChance;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void BGSMod_Attachment_destroy_iDefaultObjectModKeywordChance()
{
    BGSMod_Attachment_iDefaultObjectModKeywordChance.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&BGSMod_Attachment_iDefaultObjectModKeywordChance);
    Setting_dtor(&BGSMod_Attachment_iDefaultObjectModKeywordChance);
}
}   // namespace f4m_142b62e30

// @f4 0x142b62e60
// `anonymous namespace'::`dynamic atexit destructor for 'iLootJoyEpicTiersAllowedBelow''
namespace f4m_142b62e70 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "iLootJoyEpicTiersAllowedBelow" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e1fc0;

void SettingDestructor_iLootJoyEpicTiersAllowedBelow()
{
    DAT_1436e1fc0 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_1436e1fc0);

    Setting_dtor(&DAT_1436e1fc0);
}
}   // namespace f4m_142b62e70

// @f4 0x142b62ea0
// `anonymous namespace'::`dynamic atexit destructor for 'iLootJoyLevelsPerTier''
namespace f4m_142b62eb0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "iLootJoyLevelsPerTier" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e1f78;

void SettingDestructor_iLootJoyLevelsPerTier()
{
    DAT_1436e1f78 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_1436e1f78);

    Setting_dtor(&DAT_1436e1f78);
}
}   // namespace f4m_142b62eb0

// @f4 0x142b62ee0
// `anonymous namespace'::`dynamic atexit destructor for 'iLootJoyLvlsPerTierScaledOffset''
namespace f4m_142b62ef0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "iLootJoyLvlsPerTierScaledOffset" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e1f90;

void SettingDestructor_iLootJoyLvlsPerTierScaledOffset()
{
    DAT_1436e1f90 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_1436e1f90);

    Setting_dtor(&DAT_1436e1f90);
}
}   // namespace f4m_142b62ef0

// @f4 0x142b62f20
// `anonymous namespace'::`dynamic atexit destructor for 'iLootJoyMaxRankDefault''
namespace f4m_142b62f30 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "iLootJoyMaxRankDefault" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e1fd8;

void SettingDestructor_iLootJoyMaxRankDefault()
{
    DAT_1436e1fd8 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_1436e1fd8);

    Setting_dtor(&DAT_1436e1fd8);
}
}   // namespace f4m_142b62f30

// @f4 0x142b62f60
// `anonymous namespace'::`dynamic atexit destructor for 'iLootJoyStandardTiersAllowedBelow''
namespace f4m_142b62f70 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "iLootJoyStandardTiersAllowedBelow" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e1fa8;

void SettingDestructor_iLootJoyStandardTiersAllowedBelow()
{
    DAT_1436e1fa8 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_1436e1fa8);

    Setting_dtor(&DAT_1436e1fa8);
}
}   // namespace f4m_142b62f70

// @f4 0x142b62fa0
// BGSMod::Attachment::`anonymous namespace'::`dynamic atexit destructor for 'sObjectModFactory''
namespace f4m_142b62fb0 {
extern unsigned char DAT_142c71ca8[];
extern void* sObjectModFactory_f;
void IFormFactory_dtor(void*);
void IFormFactory_UnregisterFormFactory(unsigned char);

void BGSMod_Attachment_destroy_sObjectModFactory()
{
    sObjectModFactory_f = DAT_142c71ca8;
    IFormFactory_UnregisterFormFactory(0x90);
    IFormFactory_dtor(&sObjectModFactory_f);
}
}   // namespace f4m_142b62fb0

// @f4 0x142b62fd0
// `anonymous namespace'::`dynamic atexit destructor for 'sRankSuffix00''
namespace f4m_142b62fe0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sRankSuffix00" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e1ff0;

void SettingDestructor_sRankSuffix00()
{
    DAT_1436e1ff0 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_1436e1ff0);

    Setting_dtor(&DAT_1436e1ff0);
}
}   // namespace f4m_142b62fe0

// @f4 0x142b63010
// `anonymous namespace'::`dynamic atexit destructor for 'sRankSuffix01''
namespace f4m_142b63020 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sRankSuffix01" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e2008;

void SettingDestructor_sRankSuffix01()
{
    DAT_1436e2008 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_1436e2008);

    Setting_dtor(&DAT_1436e2008);
}
}   // namespace f4m_142b63020

// @f4 0x142b63050
// `anonymous namespace'::`dynamic atexit destructor for 'sRankSuffix02''
namespace f4m_142b63060 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sRankSuffix02" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e2020;

void SettingDestructor_sRankSuffix02()
{
    DAT_1436e2020 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_1436e2020);

    Setting_dtor(&DAT_1436e2020);
}
}   // namespace f4m_142b63060

// @f4 0x142b63090
// `anonymous namespace'::`dynamic atexit destructor for 'sRankSuffix03''
namespace f4m_142b630a0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sRankSuffix03" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e2038;

void SettingDestructor_sRankSuffix03()
{
    DAT_1436e2038 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_1436e2038);

    Setting_dtor(&DAT_1436e2038);
}
}   // namespace f4m_142b630a0

// @f4 0x142b630d0
// `anonymous namespace'::`dynamic atexit destructor for 'sRankSuffix04''
namespace f4m_142b630e0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sRankSuffix04" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e2050;

void SettingDestructor_sRankSuffix04()
{
    DAT_1436e2050 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_1436e2050);

    Setting_dtor(&DAT_1436e2050);
}
}   // namespace f4m_142b630e0

// @f4 0x142b63110
// `anonymous namespace'::`dynamic atexit destructor for 'sRankSuffix05''
namespace f4m_142b63120 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sRankSuffix05" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e2068;

void SettingDestructor_sRankSuffix05()
{
    DAT_1436e2068 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_1436e2068);

    Setting_dtor(&DAT_1436e2068);
}
}   // namespace f4m_142b63120

// @f4 0x142b63150
// `anonymous namespace'::`dynamic atexit destructor for 'sRankSuffix06''
namespace f4m_142b63160 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sRankSuffix06" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e2080;

void SettingDestructor_sRankSuffix06()
{
    DAT_1436e2080 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_1436e2080);

    Setting_dtor(&DAT_1436e2080);
}
}   // namespace f4m_142b63160

// @f4 0x142b63190
// `anonymous namespace'::`dynamic atexit destructor for 'sRankSuffix07''
namespace f4m_142b631a0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sRankSuffix07" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e2098;

void SettingDestructor_sRankSuffix07()
{
    DAT_1436e2098 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_1436e2098);

    Setting_dtor(&DAT_1436e2098);
}
}   // namespace f4m_142b631a0

// @f4 0x142b631d0
// `anonymous namespace'::`dynamic atexit destructor for 'sRankSuffix08''
namespace f4m_142b631e0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sRankSuffix08" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e20b0;

void SettingDestructor_sRankSuffix08()
{
    DAT_1436e20b0 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_1436e20b0);

    Setting_dtor(&DAT_1436e20b0);
}
}   // namespace f4m_142b631e0

// @f4 0x142b63210
// `anonymous namespace'::`dynamic atexit destructor for 'sRankSuffix09''
namespace f4m_142b63220 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sRankSuffix09" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e20c8;

void SettingDestructor_sRankSuffix09()
{
    DAT_1436e20c8 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_1436e20c8);

    Setting_dtor(&DAT_1436e20c8);
}
}   // namespace f4m_142b63220

// @f4 0x142b63250
// `anonymous namespace'::`dynamic atexit destructor for 'sRankSuffix10''
namespace f4m_142b63260 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sRankSuffix10" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e20e0;

void SettingDestructor_sRankSuffix10()
{
    DAT_1436e20e0 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_1436e20e0);

    Setting_dtor(&DAT_1436e20e0);
}
}   // namespace f4m_142b63260

// @f4 0x142b63290
// `anonymous namespace'::`dynamic atexit destructor for 'sRankSuffixXX''
namespace f4m_142b632a0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sRankSuffixXX" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e20f8;

void SettingDestructor_sRankSuffixXX()
{
    DAT_1436e20f8 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_1436e20f8);

    Setting_dtor(&DAT_1436e20f8);
}
}   // namespace f4m_142b632a0
