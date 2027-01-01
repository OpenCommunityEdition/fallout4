#include "f4_common.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSTArray.h"
#include "Setting.h"
#include <string.h>
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1405a30d0
// TESClass::TESClass   tesclass.cpp:72
namespace f4m_1405a30e0 {
class TESForm;
class TESTexture;
class BSFixedString;

void TESForm_ctor(TESForm*) throw();
void TESTexture_ctor(TESTexture*) throw();
void BGSLocalizedString_ctor(BSFixedString*) throw();
void TESClass_InitializeData(void*) throw();

class __declspec(novtable) TESForm {
public:
    TESForm() throw() { TESForm_ctor(this); }
    virtual void InitializeForm() = 0;
protected:
    unsigned char formState[0x12];
    uint8_t formType;
    unsigned char formTail[5];
};

class BSFixedString {
public:
    struct EmptyName {};
    BSFixedString(EmptyName) throw() { BGSLocalizedString_ctor(this); }
private:
    const char* data;
};

class TESFullName {
public:
    TESFullName() throw() : name(BSFixedString::EmptyName()) {}
    virtual const char* GetName();
private:
    BSFixedString name;
};

class __declspec(novtable) TESDescription {
public:
    TESDescription() throw();
    virtual void Describe() = 0;
private:
    unsigned char descriptionState[0x10];
};

class __declspec(novtable) TESTexture {
public:
    TESTexture() throw() { TESTexture_ctor(this); }
    virtual void InitializeTexture() = 0;
private:
    void* texture;
};

class __declspec(novtable) BGSPropertySheet {
public:
    BGSPropertySheet() throw() : properties(0) {}
    virtual void InitializeProperties() = 0;
private:
    void* properties;
};

// src: RTTI for the derived and component classes.
class TESClass : public TESForm, public TESFullName, public TESDescription, public TESTexture,
                 public BGSPropertySheet {
public:
    TESClass() throw();
    void InitializeForm();
    void Describe();
    void InitializeTexture();
    void InitializeProperties();
};

TESClass::TESClass() throw()
{
    enum { kClassFormType = 0xd };
    formType = kClassFormType;
    TESClass_InitializeData(this);
}
}   // namespace f4m_1405a30e0

// @f4 0x1405a3170
// TESClass::~TESClass   tesclass.cpp:81
namespace f4m_1405a3180 {
// TESClass (src: RTTI)
struct TESClass {
    const void* const* vtable;
    char unknown08[0x18];
    const void* const* vtableTESFullName;
    char member28[8];
    const void* const* vtableTESDescription;
    char unknown38[0x10];
    const void* const* vtableTESTexture;
    char unknown50[0x08];
    const void* const* vtableBGSPropertySheet;
};

// src: RTTI vtable ??_7BaseFormComponent@@6B@
extern const void* const DAT_142c4bf38[];
// src: RTTI vtable ??_7TESClass@@6B@
extern const void* const DAT_142cb82f8[];
// src: RTTI vtable ??_7TESClass@@6BTESFullName@@@
extern const void* const DAT_142cb8558[];
// src: RTTI vtable ??_7TESClass@@6BTESDescription@@@
extern const void* const DAT_142cb85a8[];
// src: RTTI vtable ??_7TESClass@@6BTESTexture@@@
extern const void* const DAT_142cb85e8[];
// src: RTTI vtable ??_7TESClass@@6BBGSPropertySheet@@@
extern const void* const DAT_142cb8648[];
void BGSPropertySheet_dtor(void* object);
void TESForm_dtor(void* object);
void TESTexture_dtor(void* object);
void BSFixedStringCS_dtor(void* object);

// src: RTTI (destructor of TESClass; the scalar deleting destructor in vtable slot 0 calls it)
void TESClass_Destructor(TESClass* object)
{
    object->vtable = DAT_142cb82f8;
    object->vtableTESFullName = DAT_142cb8558;
    object->vtableTESDescription = DAT_142cb85a8;
    object->vtableTESTexture = DAT_142cb85e8;
    object->vtableBGSPropertySheet = DAT_142cb8648;
    BGSPropertySheet_dtor(&object->vtableBGSPropertySheet);
    TESTexture_dtor(&object->vtableTESTexture);
    object->vtableTESDescription = DAT_142c4bf38;
    BSFixedStringCS_dtor(object->member28);
    object->vtableTESFullName = DAT_142c4bf38;
    TESForm_dtor(object);
}
}   // namespace f4m_1405a3180

// @f4 0x1405a3200
// TESClass::InitializeData   tesclass.cpp:88
namespace f4m_1405a3210 {
extern SettingT<GameSettingCollection> fBleedoutDefault;

class ActorValueInfo : public TESForm {
public:
    uint64_t avFields[41];
    uint32_t avUnk360;
    uint32_t flags;
    uint32_t eAVType;

    bool QBit1() const { return (flags >> 1) & 1; }
};

class BGSPropertySheet {
public:
    virtual ~BGSPropertySheet();
    void SetPropertyValue(const ActorValueInfo& arValue, float afVal);
    uint64_t propData;
};

struct CLASS_DATA {
    uint32_t iUnk0;
    float fBleedoutDefault;
};

// src: PC_PDB_2019 (TESFullName 0x20, TESDescription 0x30, TESTexture 0x48: stand-ins for their sizes)
class TESFullName { public: virtual ~TESFullName(); void* pName; };
class TESDescription { public: virtual ~TESDescription(); uint64_t uiData[2]; };
class TESTexture { public: virtual ~TESTexture(); void* pTexture; };

class TESClass : public TESForm, public TESFullName, public TESDescription, public TESTexture, public BGSPropertySheet {
public:
    virtual void InitializeData();

    CLASS_DATA data;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        const T& operator*() const { return *pItem; }
        const T* pItem;
    };

    const_iterator begin() const { const T* p = 0; if (size) p = static_cast<const T*>(data); return const_iterator(p); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    __forceinline void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (*it && !arFunctor(*it))
                break;
        }
    }
};

class TESDataHandler {
public:
    uint64_t handlerHead[10];
    BSTArray<TESForm*> pFormArrays[160];

    template <class F>
    __forceinline void ForEachFormOfType(int aeType, F& arFunctor) { pFormArrays[aeType].ForEach(arFunctor); }
};

extern "C" TESDataHandler* DAT_1458cf080;

// The lambda in TESClass::InitializeData: clears the class's property for each skill actor value.
struct ClearSkillProperty
{
    ClearSkillProperty(TESClass* apClass) : pClass(apClass) {}
    __forceinline bool operator()(TESForm* apForm) const
    {
        ActorValueInfo* pAV = static_cast<ActorValueInfo*>(apForm);
        if (pAV->eAVType == 1 && !pAV->QBit1())
            static_cast<BGSPropertySheet*>(pClass)->SetPropertyValue(*pAV, 0.0f);
        return true;
    }
    TESClass* pClass;
};

// src: PC_PDB_2019 0x1405a3210
void TESClass::InitializeData()
{
    memset(&data, 0, sizeof(data));
    data.fBleedoutDefault = fBleedoutDefault.uValue.f;
    ClearSkillProperty kFunctor(this);
    DAT_1458cf080->ForEachFormOfType(99, kFunctor);
}
}   // namespace f4m_1405a3210

// @f4 0x1405a32a0
// TESClass::Load   tesclass.cpp:135
namespace f4m_1405a32b0 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_DNAM = 0x4D414E44,
    CHUNK_FULL = 0x4C4C5546,
    CHUNK_DESC = 0x43534544,
    CHUNK_PRPS = 0x53505250,
};

class TESFile
{
public:
    uint32_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    bool TESFile_GetChunkData(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void Template_Items_Load(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void MemoryManager_AutoScrapBuffer_ctor(uint32_t size, uint32_t alignment);       // constructor: allocates the buffer
    void MemoryManager_AutoScrapBuffer_dtor();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t etMemContextS;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void vf008();
    virtual void vf009();
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void TESForm_LoadForm(TESFile* file);                            // loads the record header
    void TESForm_SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
    void TESForm_LoadVMData(TESFile* file);                            // loads VMAD
    void TESForm_LoadSoundTagComponent(TESFile* file);                            // loads STCP
    void TESForm_LoadData(TESFile* file, void* data, uint32_t size); // copies the chunk into data

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x20 - 0x18];
};

class TESModel
{
public:
    virtual ~TESModel();
    void TESModel_LoadModelChunk(TESFile* file);                            // loads MODL/MODT

    uint8_t pad08[0x30 - 0x08];
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void TESTexture_LoadTextureChunk(TESFile* file);                            // loads a texture path

    uint8_t pad08[0x10 - 0x08];
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void fn01();
    virtual void fn02();
    virtual void fn03();
    virtual void fn04();
    virtual void fn05();
    virtual void fn06();
    virtual void fn07();
    virtual const char* GetFullName();                           // slot 8
    void TESFullName_LoadFullNameChunk(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};

class TESDescription
{
public:
    virtual ~TESDescription();
    void TESDescription_LoadDescriptionData(TESFile* file);                           // loads DESC

    uint8_t pad08[0x18 - 0x08];
};

class BGSPropertySheet
{
public:
    virtual ~BGSPropertySheet();
    void BGSPropertySheet_Load(TESFile* file);                           // loads PRPS

    uint8_t pad08[0x10 - 0x08];
};

// DATA of a class.  src: modding community (TESClass::Data)
struct TESClassData
{
    uint32_t m_unk00;           // 00
    float m_bleedoutDefault;    // 04
};

// The 0x24-byte DATA of older plugins.  src: reasoned name
struct TESClassOldData
{
    uint32_t m_unk00;           // 00
    uint8_t pad04[0x18 - 0x04];
    float m_bleedoutDefault;    // 18
    uint8_t pad1c[0x24 - 0x1c];
};

class TESClass : public TESForm, public TESFullName, public TESDescription, public TESTexture, public BGSPropertySheet
{
public:
    bool Load(TESFile* file);

    TESClassData m_data;        // 68
};

// src: RTTI (TESClass vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool TESClass::Load(TESFile* file)
{
    if (file->TESFile_GetTESForm() != 0xd)
        return false;
    TESForm_LoadForm(file);
    ChunkID chunk = file->TESFile_GetTESChunk();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->TESFile_GetChunkData(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            TESForm_LoadVMData(file);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->Template_Items_Load(file);
            break;
        }
        case CHUNK_FULL:
            static_cast<TESFullName*>(this)->TESFullName_LoadFullNameChunk(file);
            break;
        case CHUNK_DESC:
            static_cast<TESDescription*>(this)->TESDescription_LoadDescriptionData(file);
            break;
        case CHUNK_PRPS:
            static_cast<BGSPropertySheet*>(this)->BGSPropertySheet_Load(file);
            break;
        case CHUNK_DATA:
            if (file->m_chunkSize == sizeof(TESClassOldData)) {
                TESClassOldData oldData;
                file->TESFile_GetChunkData(&oldData, sizeof(oldData));
                m_data.m_unk00 = oldData.m_unk00;
                m_data.m_bleedoutDefault = oldData.m_bleedoutDefault;
            } else {
                file->TESFile_GetChunkData(&m_data, sizeof(m_data));
            }
            break;
        case CHUNK_STCP:
            TESForm_LoadSoundTagComponent(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!file->NextChunk())
            break;
        chunk = file->TESFile_GetTESChunk();
    }
    return true;
}
}   // namespace f4m_1405a32b0

// @f4 0x1405a3570
// TESClass::SaveGame   tesclass.cpp:202
namespace f4m_1405a3580 {
void TESForm_SaveGame();

void TESClass_SaveGame(void)
{
    TESForm_SaveGame();
    return;
}
}   // namespace f4m_1405a3580

// @f4 0x1405a3580
// TESClass::LoadGame   tesclass.cpp:209
namespace f4m_1405a3590 {
void TESForm_LoadGame();

void TESClass_LoadGame(void)
{
    TESForm_LoadGame();
    return;
}
}   // namespace f4m_1405a3590

// @f4 0x1405a3590
// TESClass::Revert   tesclass.cpp:216
namespace f4m_1405a35a0 {
void TESForm_Revert();

void TESClass_Revert(void)
{
    TESForm_Revert();
    return;
}
}   // namespace f4m_1405a35a0

// @f4 0x1405a35a0
// GetComponentsTESClass   tesclass.cpp:48
namespace f4m_1405a35b0 {
extern "C" void* GetComponentsTESClass_f(void* self, uint32_t type)
{
    if (type == 0x4E4C4643) {
        if (self == nullptr) {
            return nullptr;
        }
        return reinterpret_cast<uint8_t*>(self) + 0x20;
    }
    if (type == 0x43534443) {
        if (self == nullptr) {
            return nullptr;
        }
        return reinterpret_cast<uint8_t*>(self) + 0x30;
    }
    if (type == 0x53525043) {
        if (self == nullptr) {
            return nullptr;
        }
        return reinterpret_cast<uint8_t*>(self) + 0x58;
    }
    return nullptr;
}
}   // namespace f4m_1405a35b0

// @f4 0x1405a35e0
// <lambda_3a4ecca32320eeba6412246a19ac5d84>::<lambda_3a4ecca32320eeba6412246a19ac5d84>   tesclass.cpp:98
namespace f4m_1405a35f0 {
void* lambda_3a4ecca3_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1405a35f0

// @f4 0x1405a35f0
// <lambda_3a4ecca32320eeba6412246a19ac5d84>::operator()   tesclass.cpp:95
namespace f4m_1405a3600 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void BGSPropertySheet_SetPropertyValue(unsigned __int64, unsigned __int64, float);

unsigned int lambda_3a4ecca3_op_call(Object* apThis, unsigned __int64 auiArg1)
{
	BGSPropertySheet_SetPropertyValue(apThis->u0 + 0x58, auiArg1, 0.0f);
	return 1;
}
}   // namespace f4m_1405a3600

// @f4 0x1405a3630
// <lambda_11c109eae4cace2c9aa3e4c733b69644>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1405a3640 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_11c109ea_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1405a3640

// @f4 0x1405a36c0
// <lambda_2395e9a5696570c0f13f12105fb39de6>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1405a36d0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_2395e9a5_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1405a36d0

// @f4 0x1405a36e0
// <lambda_2395e9a5696570c0f13f12105fb39de6>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1405a36f0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_2395e9a5(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1405a36f0

// @f4 0x1405a3730
// <lambda_9f8e891ca4196f95e93dd2e5931279b4>::operator()   actorvalue.h:345
namespace f4m_1405a3740 {
// The list update.  src: traced callee
extern "C" void BGSPropertySheet_SetPropertyValue(void* a1, void* a2, float a3);

// The owner.  src: reasoned name
struct Owner {
    void* m_pField0;   // +0x00
    void* m_pField8;   // +0x08
};

// The target.  src: reasoned name
struct Target {
    uint8_t m_pad000[0x16c];
    volatile uint32_t m_uField16c;   // +0x16c
    uint32_t m_uField170;            // +0x170
};

// Updates the list when the target matches the owner's kind.  src: reasoned name
int lambda_9f8e891c_op_call(Owner* self, Target* target)
{
    if (target)
    {
        int kind = *(int*)self->m_pField0;
        if (kind == 0xa || target->m_uField170 == kind)
        {
            uint32_t v = target->m_uField16c;
            uint8_t bit = (uint8_t)(v >> 1) & 1;
            if (!bit)
            {
                void* p = *(void**)self->m_pField8;
                BGSPropertySheet_SetPropertyValue((char*)p + 0x58, target, 0.0f);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1405a3740

// @f4 0x1405a3780
// ActorValue::ForEachActorValue<<lambda_3a4ecca32320eeba6412246a19ac5d84> >   actorvalue.h:330
namespace f4m_1405a3790 {
struct AVItem
{
    unsigned char pad000[0x16c]; // 0x000
    unsigned int flags;          // 0x16c
    unsigned int type;           // 0x170

    bool IsDisabled() const
    {
        return ((flags >> 1) & 1) != 0;
    }
};

struct AVItemArray
{
    AVItem** data;               // 0x00
    unsigned char pad08[8];      // 0x08
    unsigned int size;           // 0x10

    bool empty() const
    {
        return size == 0;
    }

    AVItem** begin() const
    {
        return empty() ? 0 : data;
    }

    AVItem** end() const
    {
        return empty() ? 0 : data + size;
    }
};

struct AVList
{
    unsigned char pad000[0x438]; // 0x000
    AVItemArray values;          // 0x438
};

struct DataHandler
{
    unsigned char pad000[0x998]; // 0x000
    AVItemArray values;          // 0x998
};

struct Functor
{
    void* sheetOwner;            // 0x00
};

struct SheetOwner
{
    unsigned char pad000[0x58];  // 0x00
    void* sheet;                 // 0x58
};

extern DataHandler* DAT_1458cf080;

AVList* BSTSingletonImplicit_QInstance();
void BGSPropertySheet_SetPropertyValue(void* sheet, AVItem* item, double value);

void ActorValue_ForEachActorValue(const Functor& functor, int mode)
{
    if (mode == 5)
    {
        AVList* list = BSTSingletonImplicit_QInstance();
        AVItem** first = list->values.begin();
        AVItem** last = list->values.end();
        for (; first != last; ++first)
        {
            AVItem* item = *first;
            if (item)
                BGSPropertySheet_SetPropertyValue(&((SheetOwner*)functor.sheetOwner)->sheet, item, 0.0);
        }
    }
    else
    {
        DataHandler* handler = DAT_1458cf080;
        AVItem** first = handler->values.begin();
        AVItem** last = handler->values.end();
        for (; first != last; ++first)
        {
            AVItem* item = *first;
            if (!item)
                continue;
            if (mode != 10 && item->type != (unsigned int)mode)
                continue;
            if (item->IsDisabled())
                continue;
            BGSPropertySheet_SetPropertyValue(&((SheetOwner*)functor.sheetOwner)->sheet, item, 0.0);
        }
    }
}
}   // namespace f4m_1405a3790

// @f4 0x1405a3870
// TESDataHandler::ForEachFormOfType<<lambda_9f8e891ca4196f95e93dd2e5931279b4> >   tesdatahandler.h:413
namespace f4m_1405a3880 {
struct TESForm {
    uint8_t pad0[0x16c];
    uint32_t m16c;
    int32_t m170;
};

struct Object6 {
    uint8_t pad0[0x58];
    uint8_t m58;
};

struct Lambda {
    int32_t* m0;
    Object6** m8;
};

class FormArray {
public:
    bool empty() const { return count == 0; }
    TESForm** begin() const { return empty() ? 0 : entries; }
    TESForm** end() const { return empty() ? 0 : entries + count; }

    TESForm** entries;
    void* pad08;
    uint32_t count;
    uint32_t pad14;
};

class TESDataHandler {
public:
    void TESDataHandler_ForEachFormOfType(int aeType, Lambda& arFunc);

    uint8_t pad[0x68];
    FormArray pFormArrayA[159];
};

void BGSPropertySheet_SetPropertyValue(void*, void*, float);

void TESDataHandler::TESDataHandler_ForEachFormOfType(int aeType, Lambda& arFunc)
{
    for (TESForm* form : pFormArrayA[aeType])
    {
        if (form != 0)
        {
            int type = *arFunc.m0;
            if (type == 0xa || form->m170 == type)
            {
                if ((((uint8_t)(form->m16c >> 1) & 1)) == 0)
                {
                    BGSPropertySheet_SetPropertyValue(&(*arFunc.m8)->m58, form, 0.0f);
                }
            }
        }
    }
}
}   // namespace f4m_1405a3880

// @f4 0x1405a3910
// ConcreteFormFactory<TESClass,13>::ConcreteFormFactory<TESClass,13>   tesform.h:206
namespace f4m_1405a3920 {
class TESForm;
class TESClass;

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
ConcreteFormFactory<TESClass, 13>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(13, this);
}
}   // namespace f4m_1405a3920

// @f4 0x1405a3980
// ConcreteFormFactory<TESClass,13>::~ConcreteFormFactory<TESClass,13>   tesform.h:207
namespace f4m_1405a3990 {
class TESForm;
class TESClass;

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
ConcreteFormFactory<TESClass, 13>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(13);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1405a3990

// @f4 0x1405a3a10
// ConcreteFormFactory<TESClass,13>::`scalar deleting destructor'
namespace f4m_1405a3a20 {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const DAT_142cb8688[];
void IFormFactory_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteFormFactoryOfTESClass; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteFormFactoryOfTESClass(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cb8688;
    IFormFactory_UnregisterFormFactory(13);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1405a3a20

// @f4 0x1405a3a80
// ConcreteObjectFormFactory<TESClass,13,49,5>::`scalar deleting destructor'
namespace f4m_1405a3a90 {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const DAT_142cb8688[];
void IFormFactory_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfTESClass; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfTESClass(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cb8688;
    IFormFactory_UnregisterFormFactory(13);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1405a3a90

// @f4 0x1405a3af0
// TESClass::`scalar deleting destructor'
namespace f4m_1405a3b00 {
struct MemoryManager;
struct GameObject;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void TESClass_dtor(GameObject* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeObject(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

GameObject* TESClass_scalar_deleting_destructor(GameObject* object, uint32_t flags)
{
    TESClass_dtor(object);
    if (flags & 1)
        FreeObject(object);
    return object;
}
}   // namespace f4m_1405a3b00

// @f4 0x1405a3b50
// ConcreteFormFactory<TESClass,13>::Create   tesform.h:210
namespace f4m_1405a3b60 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void TESClass_ctor(void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void ConcreteFormFactory_Create()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_Allocate(DAT_1438cc980, 112, 0, 0);
    if (result != 0) {
        TESClass_ctor(result);
    }
}
}   // namespace f4m_1405a3b60

// @f4 0x1405a3ba0
// ConcreteFormFactory<TESClass,13>::GetFormID   tesform.h:219
namespace f4m_1405a3bb0 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class TESClass;

const ENUM_FORM_ID kCLAS = static_cast<ENUM_FORM_ID>(0x0D);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<TESClass, kCLAS>*)
{
    return kCLAS;
}
}   // namespace f4m_1405a3bb0

// @f4 0x1405a3bb0
// ConcreteFormFactory<TESClass,13>::GetFormName   tesform.h:215
namespace f4m_1405a3bc0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1405a3bc0

// @f4 0x1405a3bc0
// ConcreteObjectFormFactory<TESClass,13,49,5>::GetObjectCategory   tesform.h:235
namespace f4m_1405a3bd0 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESClass;

const OBJECT_CATEGORY_TYPE kTESClassObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(5);
typedef ConcreteObjectFormFactory<
    TESClass, static_cast<ENUM_FORM_ID>(0x0D),
    static_cast<OBJECT_TYPE>(49), kTESClassObjectCategory> TESClassObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const TESClassObjectFactory*)
{
    return kTESClassObjectCategory;
}
}   // namespace f4m_1405a3bd0

// @f4 0x1405a3bd0
// ConcreteObjectFormFactory<TESClass,13,49,5>::GetObjectName   tesform.h:233
namespace f4m_1405a3be0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1405a3be0

// @f4 0x1405a3be0
// ConcreteObjectFormFactory<TESClass,13,49,5>::GetObjectType   tesform.h:234
namespace f4m_1405a3bf0 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESClass;

const OBJECT_TYPE kTESClassObjectType = static_cast<OBJECT_TYPE>(49);
typedef ConcreteObjectFormFactory<
    TESClass, static_cast<ENUM_FORM_ID>(0x0D),
    kTESClassObjectType, static_cast<OBJECT_CATEGORY_TYPE>(5)> TESClassObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const TESClassObjectFactory*)
{
    return kTESClassObjectType;
}
}   // namespace f4m_1405a3bf0

// @f4 0x1429d5920
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429d5930 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429d5930

// @f4 0x1429d5930
// `anonymous namespace'::`dynamic initializer for 'TESClassregister''   tesclass.cpp:66
namespace f4m_1429d5940 {
extern unsigned char DAT_1459dac40[];
void RegisterComponentAccessFunction_ctor(void*, unsigned char, void (*)());
void GetComponentsTESClass_f();

void init_TESClassregister()
{
    RegisterComponentAccessFunction_ctor(DAT_1459dac40, 0xd, GetComponentsTESClass_f);
}
}   // namespace f4m_1429d5940

// @f4 0x1429d5950
// `anonymous namespace'::`dynamic initializer for 'sClassFactory''   tesclass.cpp:64
namespace f4m_1429d5960 {
extern void* sClassFactory_f;
extern void* DAT_142cb86d8[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sClassFactory();
int atexit_f(void (*apFunc)());

void init_sClassFactory()
{
	IFormFactory_RegisterFormFactory(0xd, &sClassFactory_f);
	sClassFactory_f = DAT_142cb86d8;
	atexit_f(destroy_sClassFactory);
}
}   // namespace f4m_1429d5960

// @f4 0x142b6e200
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b6e210 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142b6e210
