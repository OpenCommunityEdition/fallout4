#include "f4_common.h"
#include "BSTArray.h"
#include <functional>
#include <stdarg.h>
#include <string.h>
#include "BaseFormComponent.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "Setting.h"

// @f4 0x14069b0f0
// ActorValue::~ActorValue   actorvalue.cpp:412
namespace f4m_14069b100 {
// src: reasoned - destructor: drops the two dynamic arrays and the shared state.


void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);

extern "C" int ActorValue_iFullCacheIndexCounter;
extern "C" int ActorValue_iPermanentCacheIndexCounter;
extern "C" char bActorValuesRegistered;

struct Array
{
    BSTArrayHeapAllocator m_alloc;
    BSTArrayBase m_base;

    void Release()
    {
        if (m_alloc.data)
        {
            m_alloc.Deallocate();
            m_base.size = 0;
        }
    }

    ~Array()
    {
        Release();
        BSTArrayBase_dtor(&m_base);
        BSTArrayHeapAllocator_dtor(&m_alloc);
    }
};

struct Obj
{
    char m_pad[0x420];
    Array m_first;
    Array m_second;

    ~Obj();
};

Obj::~Obj()
{
    m_first.Release();

    ActorValue_iFullCacheIndexCounter = 0;
    ActorValue_iPermanentCacheIndexCounter = 0;
    bActorValuesRegistered = 0;
}
}   // namespace f4m_14069b100

// @f4 0x14069f040
// ActorValue::RegisterActorValue   actorvalue.cpp:442
namespace f4m_14069f050 {
class ActorValueOwner;
struct ActorValueInfo;

// Callback that derives one actor value from another.  src: PDB 1.10.155
typedef std::function<float(const ActorValueOwner*, const ActorValueInfo&)> DerivationFunction;

// One registered actor value.  src: PDB 1.10.155
struct ActorValueInfo
{
    char pad00[0x78];                                      // vtable, status flags, caches
    const ActorValueInfo* pDependentActorValues[15];       // +0x78
    DerivationFunction pDerivationFunction;                // +0xf0
    char pad110[0x64];
    uint32_t uiNumDependentActorValues;                    // +0x174
    uint32_t pad178;
    uint32_t iFullCacheIndex;                              // +0x17c
    uint32_t iPermanentCacheIndex;                         // +0x180
    char pad184[4];
    uint32_t uiSortIndex;                                  // +0x188
};

// The array of hard-coded actor values held by the actor value table.
struct ActorValueArray
{
    BSTArrayHeapAllocator allocator;                       // +0x00: data, capacity
    BSTArrayBase base;                                     // +0x10: size
};

// The actor value table singleton.  src: PDB 1.10.155
struct ActorValue
{
    char pad00[0x420];
    ActorValueArray kHardcodedActorValuesA;                // +0x420
    char pad438[0x18];
    int32_t uiAVTypeCounts[1];                             // +0x450

    ActorValueInfo* RegisterActorValue(int aiOldActorValue, const char* apEditorID, int aeAVType, uint32_t auiSortIndex,
                                       uint32_t auFlags, DerivationFunction aDerivationFunction,
                                       uint32_t auiNumDependentActorValues, ...);   // src: PDB 1.10.155
};

extern uint32_t DAT_1438cce00;                             // MemoryManager init state
extern uint8_t DAT_1438cc980[];                            // MemoryManager buffer
extern uint32_t ActorValue_iFullCacheIndexCounter;                             // full cache index counter
extern uint32_t ActorValue_iPermanentCacheIndexCounter;                             // permanent cache index counter
extern const uint8_t DAT_142c4a948[];                      // allocator functor vtable

extern void MemoryManager_UpdateInitState(void* buffer, void* initState);
extern void* MemoryManager_Allocate(void* buffer, uint32_t size, uint32_t alignment, bool zeroed);
extern ActorValueInfo* ActorValueInfo_ctor(void* memory, int aiOldActorValue, const char* apEditorID, int aeAVType, uint32_t auFlags);
extern void std_function_op_assign(void* destination, const void* source);

// ActorValue::RegisterActorValue  src: PDB 1.10.155
ActorValueInfo* ActorValue::RegisterActorValue(int aiOldActorValue, const char* apEditorID, int aeAVType,
                                               uint32_t auiSortIndex, uint32_t auFlags, DerivationFunction aDerivationFunction,
                                               uint32_t auiNumDependentActorValues, ...)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    ActorValueInfo* pMemory = reinterpret_cast<ActorValueInfo*>(MemoryManager_Allocate(DAT_1438cc980, 0x190, 0, false));
    ActorValueInfo* info;
    if (pMemory != nullptr)
        info = ActorValueInfo_ctor(pMemory, aiOldActorValue, apEditorID, aeAVType, auFlags);
    else
        info = nullptr;

    info->uiSortIndex = auiSortIndex;
    std_function_op_assign(&info->pDerivationFunction, &aDerivationFunction);

    uint32_t uiDependentCount = auiNumDependentActorValues < 15 ? auiNumDependentActorValues : 15;
    info->uiNumDependentActorValues = uiDependentCount;

    if (auiNumDependentActorValues > 0)
    {
        va_list ap;
        va_start(ap, auiNumDependentActorValues);
        for (uint32_t i = 0; i < info->uiNumDependentActorValues; ++i)
            info->pDependentActorValues[i] = va_arg(ap, const ActorValueInfo*);
        va_end(ap);
    }

    if ((auFlags & 0x10) != 0)
    {
        info->iFullCacheIndex = ActorValue_iFullCacheIndexCounter;
        ++ActorValue_iFullCacheIndexCounter;
    }
    if ((auFlags & 0x20) != 0)
    {
        info->iPermanentCacheIndex = ActorValue_iPermanentCacheIndexCounter;
        ++ActorValue_iPermanentCacheIndexCounter;
    }

    ActorValueArray& array = this->kHardcodedActorValuesA;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocatorFunctor(&array.allocator);
    uint32_t uiIndex = array.base.AddUninitialized(allocatorFunctor, array.allocator.capacity, sizeof(ActorValueInfo*));
    if (uiIndex != 0xFFFFFFFF)
    {
        ActorValueInfo** entry = reinterpret_cast<ActorValueInfo**>(array.allocator.data) + uiIndex;
        if (entry != nullptr)
            *entry = info;
    }

    ++this->uiAVTypeCounts[aeAVType];

    return info;
}
}   // namespace f4m_14069f050

// @f4 0x14069f200
// ActorValueInfo::ActorValueInfo   actorvalue.cpp:946
namespace f4m_14069f210 {
class Actor;
class ActorValueOwner;
namespace ActorValue { enum AVType { Attribute }; }
class TESForm {
public:
    TESForm();
    virtual ~TESForm();
    char data[18];
    unsigned char formType;
};
class BGSLocalizedString { public: const char *text; BGSLocalizedString(); };
class TESFullName { public: virtual ~TESFullName(); BGSLocalizedString fullName; };
class TESDescription { public: virtual ~TESDescription(); TESDescription(); char data[16]; };
struct EditorIDString {
    char *text;
    unsigned short length, capacity;
    EditorIDString() : text(0), length(0), capacity(0) {}
};
class ActorValueInfo : public TESForm, public TESFullName, public TESDescription {
    std::function<void(Actor *, const ActorValueInfo &, float, float, Actor *)> pModifiedCallback;
    EditorIDString cFormEditorID;
    const ActorValueInfo *pDependentActorValues[15];
    std::function<float(const ActorValueOwner *, const ActorValueInfo &)> pDerivationFunction;
    const char *sEnumNames[10];
    BGSLocalizedString strAbbreviation;
    int iOldActorValue;
    unsigned uFlags;
    ActorValue::AVType eAVType;
    unsigned uiNumDependentActorValues, uiEnumCount;
    int iFullCacheIndex, iPermanentCacheIndex;
    float fDefaultValue;
    unsigned uiSortIndex;
public:
    virtual ~ActorValueInfo();
    ActorValueInfo(int, const char *, ActorValue::AVType, unsigned);
};
extern void TESForm_SetFormID(TESForm *, unsigned, bool);
extern bool ActorValueInfo_SetFormEditorID(ActorValueInfo *, const char *);

// src: PC_PDB_2019 0x14069f210
ActorValueInfo::ActorValueInfo(int aiOldActorValue, const char *apEditorID, ActorValue::AVType aeAVType, unsigned auFlags)
    : iOldActorValue(aiOldActorValue), uFlags(auFlags | 0x80000000u), eAVType(aeAVType),
      uiNumDependentActorValues(0), uiEnumCount(0), iFullCacheIndex(-1), iPermanentCacheIndex(-1),
      fDefaultValue(0), uiSortIndex(99) {
    formType = 0x62;
    TESForm_SetFormID(this, aiOldActorValue + 700, false);
    if (apEditorID)
        ActorValueInfo_SetFormEditorID(this, apEditorID);
    for (unsigned i = 0; i < 15; ++i)
        pDependentActorValues[i] = 0;
    for (unsigned i = 0; i < 10; ++i)
        sEnumNames[i] = 0;
}
}   // namespace f4m_14069f210

// @f4 0x14069f370
// ActorValueInfo::ActorValueInfo   actorvalue.cpp:918
namespace f4m_14069f380 {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESForm();
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[5];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad20[0x48];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// The base of the forms' parts.  src: PC_PDB_2019 (class name)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
// A string from the string tables.  src: PC_PDB_2019 (class name)
class BGSLocalizedString {
public:
    // src: PC_PDB_2019 (bound name)
    BGSLocalizedString();
    ~BGSLocalizedString();
    const char* data;
};
// A form's name.  src: PC_PDB_2019 (class name and field name)
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;   // +08
};
// A form's model with material swaps.  src: PC_PDB_2019 (class name)
class BGSModelMaterialSwap : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSModelMaterialSwap();
    virtual ~BGSModelMaterialSwap();
    uint8_t pad08[0x38];
};
// A form that spells can target.  src: PC_PDB_2019 (class name)
class TESMagicTargetForm {
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSDestructibleObjectForm();
    virtual ~BGSDestructibleObjectForm();
    void* data;
};
// A form that opens and closes.  src: PC_PDB_2019 (class name)
class BGSOpenCloseForm {
public:
    virtual ~BGSOpenCloseForm();
};
// The keyword lookups of a form.  src: PC_PDB_2019 (class name)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};
// A form with keywords.  src: PC_PDB_2019 (class name)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    // src: PC_PDB_2019 (bound name)
    BGSKeywordForm();
    virtual ~BGSKeywordForm();
    uint8_t pad10[0x10];
};
// A form's property sheet.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSPropertySheet : public BaseFormComponent {
public:
    BGSPropertySheet() : properties(0) {}
    virtual ~BGSPropertySheet();
    void* properties;   // +08
};
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
class BGSForcedLocRefType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSForcedLocRefType();
    virtual ~BGSForcedLocRefType();
    void* forcedType;
};
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSNativeTerminalForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSNativeTerminalForm();
    virtual ~BGSNativeTerminalForm();
    void* terminal;
};

// A form the navmesh can be cut by.  src: PC_PDB_2019 (class name); layout src: reasoned (one pointer, cleared)
class BGSNavmeshableObject {
public:
    BGSNavmeshableObject() : data(0) {}
    void* data;
};

// A form's description.  src: PC_PDB_2019 (class name); size src: PC_PDB_2019 (field offsets)
class TESDescription : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESDescription();
    virtual ~TESDescription();
    uint8_t pad08[0x10];
};

// The heap policy of a string.  src: PC_PDB_2019 (class name)
class DynamicMemoryManagementPol {
};
// A string with its own buffer.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
template <class CharT, int MaxLength, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLength(0), sMaxLength(0) {}
    ~BSStringT();
    CharT* pString;
    uint16_t sLength;
    uint16_t sMaxLength;
};

class Actor;
class ActorValueOwner;
namespace ActorValue {
    // The kind of an actor value.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum AVType {
        kAVType_8 = 8
    };
}
// An actor value: a statistic of an actor.  src: PC_PDB_2019 (class name, bases and layout)
class ActorValueInfo : public TESForm, public TESFullName, public TESDescription {
public:
    // src: PC_PDB_2019 (bound name)
    ActorValueInfo();
    virtual ~ActorValueInfo();

    std::function<void(Actor*, const ActorValueInfo&, float, float, Actor*)> pModifiedCallback;  // +48
    BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;                           // +68
    const ActorValueInfo* pDependentActorValues[15];                                        // +78
    std::function<float(const ActorValueOwner*, const ActorValueInfo&)> pDerivationFunction;   // +F0
    const char* sEnumNames[10];                                                             // +110
    BGSLocalizedString strAbbreviation;                                                     // +160
    int32_t iOldActorValue;                                                                 // +168
    uint32_t uFlags;                                                                        // +16C
    ActorValue::AVType eAVType;                                                             // +170
    uint32_t uiNumDependentActorValues;                                                     // +174
    uint32_t uiEnumCount;                                                                   // +178
    int32_t iFullCacheIndex;                                                                // +17C
    int32_t iPermanentCacheIndex;                                                           // +180
    float fDefaultValue;                                                                    // +184
    uint32_t uiSortIndex;                                                                   // +188
};

// Builds an empty actor value.
// src: PC_PDB_2019 0x14069f380
ActorValueInfo::ActorValueInfo()
    : iOldActorValue(-1), uFlags(0), eAVType(ActorValue::kAVType_8), uiNumDependentActorValues(0), uiEnumCount(0),
      iFullCacheIndex(-1), iPermanentCacheIndex(-1), fDefaultValue(0.0f), uiSortIndex(0x63)
{
    formType = 0x62;
    for (int i = 0; i < 15; ++i)
        pDependentActorValues[i] = 0;
    for (int i = 0; i < 10; ++i)
        sEnumNames[i] = 0;
}
}   // namespace f4m_14069f380

// @f4 0x14069fc20
// ActorValueInfo::SetFormEditorID   actorvalue.cpp:1114
namespace f4m_14069fc30 {
class Actor;
class ActorValueInfo;
class DynamicMemoryManagementPol;

// src: PC_PDB_2019, localized string member of ActorValueInfo
class BGSLocalizedString
{
    BSFixedString text;  // src: reasoned from the localized string handle
};

// src: RTTI, full-name component
class TESFullName : public BaseFormComponent
{
    BGSLocalizedString fullName;  // src: reasoned from the full-name component
};

// src: RTTI, description component
class TESDescription : public BaseFormComponent
{
    TESFile* descriptionFile;  // src: reasoned from the description's file-backed storage
    uint32_t fileOffset;
    uint32_t chunkSize;
};

// src: PC_PDB_2019, editor ID string specialization
template <class CharT, int MaxLength, class MemoryPolicy>
class BSStringT
{
public:
    bool Set(const CharT* text, uint64_t length = 0);  // src: PC_PDB_2019 0x140044040

    // src: PC_PDB_2019 0x1425b19a0
    bool operator!=(const CharT* other) const
    {
        const CharT* currentText = text ? text : "";
        if (other)
        {
            if (_stricmp(currentText, other) != 0)
                return true;
        }
        else if (text)
        {
            return true;
        }
        return false;
    }

private:
    CharT* text;  // src: reasoned from the string buffer load
};

// src: PC_PDB_2019 0x14069fc30
class ActorValueInfo : public TESForm, public TESFullName, public TESDescription
{
public:
    virtual bool SetFormEditorID(const char* apEditorID);

private:
    std::function<void(Actor*, const ActorValueInfo&, float, float, Actor*)> pModifiedCallback;
    BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;
};

// src: PC_PDB_2019 0x14069fc30
bool ActorValueInfo::SetFormEditorID(const char* apEditorID)
{
    if (apEditorID)
    {
        const int length = static_cast<int>(strlen(apEditorID)) + 1;
        MemoryManager::AutoScrapBuffer kbuf(length, 8);
        char* const editorID = static_cast<char*>(kbuf.pPtr);
        strcpy_s(editorID, length, apEditorID);

        if (cFormEditorID != editorID)
        {
            cFormEditorID.Set(editorID);
        }
        else
        {
            return false;
        }
    }
    else
    {
        cFormEditorID.Set(nullptr);
    }

    return true;
}
}   // namespace f4m_14069fc30

// @f4 0x14069ff10
// <lambda_c07e0742cd943f5aa030a09578697e46>::operator()   actorvalue.cpp:841
namespace f4m_14069ff20 {
class Actor;
class ActorValueInfo;

void Actor_ConditionModifiedCallback(Actor* actor, const ActorValueInfo& info, float a, float b, Actor* other);

struct Sub_14069ff20
{
    char data[8];
};

typedef std::function<void (Actor*, const ActorValueInfo&, float, float, Actor*)> Callback_14069ff20;

void std_function_op_assign_2(Sub_14069ff20* sub, const Callback_14069ff20& cb);

struct Obj_14069ff20
{
    char pad00[0x48];
    Sub_14069ff20 sub;          // 0x48
    char pad50[0x170 - 0x50];
    int type;                   // 0x170
};

int lambda_c07e0742_op_call(void* unused, Obj_14069ff20* obj)
{
    if (obj && obj->type == 5)
        std_function_op_assign_2(&obj->sub, Callback_14069ff20(Actor_ConditionModifiedCallback));
    return 1;
}
}   // namespace f4m_14069ff20

// @f4 0x1406a0f70
// ConcreteObjectFormFactory<ActorValueInfo,98,119,4>::ConcreteObjectFormFactory<ActorValueInfo,98,119,4>   tesform.h:231
namespace f4m_1406a0f80 {
// The constructor of ConcreteObjectFormFactory<ActorValueInfo, 98, 119, 4>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 98 (0x62); then it sets its own vtable.  src: RTTI (the vtables it stores)

class ActorValueInfo;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1406a0f80 {
public:
    IFormFactory_1406a0f80(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1406a0f80();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_1406a0f80* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1406a0f80 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1406a0f80(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<ActorValueInfo, 98, 119, 4>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1406a0f80

// @f4 0x142bb8110
// `anonymous namespace'::`dynamic atexit destructor for 'sActorValueFormFactory''
namespace f4m_142bb8120 {
// Destroys the global ConcreteFormFactory<ActorValueInfo, 98>: clears the factory slot of form type 98 (0x62), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142bb8120 {
public:
    virtual ~FormFactoryBase_142bb8120() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class ActorValueInfo;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142bb8120 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for ActorValueInfo (form type 98).
extern ConcreteFormFactory<ActorValueInfo, 98> sActorValueFormFactory_f;

// Destroys the global factory at shutdown.
void destroy_sActorValueFormFactory()
{
    sActorValueFormFactory_f.ConcreteFormFactory<ActorValueInfo, 98>::~ConcreteFormFactory();
}
}   // namespace f4m_142bb8120
