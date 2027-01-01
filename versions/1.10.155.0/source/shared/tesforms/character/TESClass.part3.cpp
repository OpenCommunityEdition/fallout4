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
