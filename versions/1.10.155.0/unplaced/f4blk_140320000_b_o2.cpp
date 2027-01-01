#include "f4_common.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "IKeywordFormBase.h"


// 1.10.163: 0x14032ba14
namespace f4m_14032ba14 {
struct TESObjectACTIPrimaryBase_14032ba14 {
    virtual ~TESObjectACTIPrimaryBase_14032ba14();
    char pad[0xf8];
};

struct TESObjectACTISecondaryBase_14032ba14 {
    virtual ~TESObjectACTISecondaryBase_14032ba14();
};

class TESObjectACTI : public TESObjectACTIPrimaryBase_14032ba14, public TESObjectACTISecondaryBase_14032ba14 {
public:
    // src: RTTI 0x14032ba14
    virtual ~TESObjectACTI();
};


template <class T>
void InstantiateVtable_14032ba14() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14032ba14<TESObjectACTI>();
}   // namespace f4m_14032ba14

// 1.10.163: 0x14032ba20
namespace f4m_14032ba20 {
// src: RTTI TESObjectACTI component names, modding community form layouts
namespace BGSMod { namespace Template { class Item; } }
class BGSKeyword;
class BGSLocationRefType;
class BGSMaterialSwap;

struct ActivatorComponents : TESForm
{
    // Bound object
    short boundMin[3];
    short boundMax[3];
    BSTArray<BGSMod::Template::Item*, BSTArrayHeapAllocator> templateItems;
    BaseFormComponent previewTransform;
    TESForm* transform;
    BaseFormComponent soundTag;
    BSFixedString soundTagName;

    // Name and model
    BaseFormComponent fullNameComponent;
    BSFixedString fullName;
    BaseFormComponent modelComponent;
    BSFixedString model;
    void* textures;
    void* materials;
    void* addons;
    unsigned int textureCount;
    unsigned short materialCount;
    unsigned short addonCount;
    BGSMaterialSwap* materialSwap;
    float colorRemappingIndex;

    BaseFormComponent destructible;
    void* destructibleData;
    BaseFormComponent openClose;
    BaseFormComponent keywordForm;
    IKeywordFormBase keywordInterface;
    BGSKeyword** keywords;
    unsigned int keywordCount;
    BaseFormComponent propertySheet;
    void* properties;
    BaseFormComponent forcedLocRefType;
    BGSLocationRefType* locationRefType;
};

class BGSNativeTerminalForm : public BaseFormComponent
{
public:
    TESForm* terminal;
};

// src: RTTI TESObjectACTI, secondary deleting destructor
class TESObjectACTI : public ActivatorComponents, public BGSNativeTerminalForm
{
public:
    TESObjectACTI();
    virtual ~TESObjectACTI();
};

static_assert(sizeof(ActivatorComponents) == 0x110, "Native terminal base offset");

TESObjectACTI::TESObjectACTI()
{}
}   // namespace f4m_14032ba20

// 1.10.163: 0x14032ba44
namespace f4m_14032ba44 {
struct TESObjectACTIPrimaryBase_14032ba44 {
    virtual ~TESObjectACTIPrimaryBase_14032ba44();
    char pad[0xb0];
};

struct TESObjectACTISecondaryBase_14032ba44 {
    virtual ~TESObjectACTISecondaryBase_14032ba44();
};

class TESObjectACTI : public TESObjectACTIPrimaryBase_14032ba44, public TESObjectACTISecondaryBase_14032ba44 {
public:
    // src: RTTI 0x14032ba44
    virtual ~TESObjectACTI();
};


template <class T>
void InstantiateVtable_14032ba44() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14032ba44<TESObjectACTI>();
}   // namespace f4m_14032ba44

// 1.10.163: 0x14032ba50
namespace f4m_14032ba50 {
struct TESObjectACTIPrimaryBase_14032ba50 {
    virtual ~TESObjectACTIPrimaryBase_14032ba50();
    char pad[0xc0];
};

struct TESObjectACTISecondaryBase_14032ba50 {
    virtual ~TESObjectACTISecondaryBase_14032ba50();
};

class TESObjectACTI : public TESObjectACTIPrimaryBase_14032ba50, public TESObjectACTISecondaryBase_14032ba50 {
public:
    // src: RTTI 0x14032ba50
    virtual ~TESObjectACTI();
};


template <class T>
void InstantiateVtable_14032ba50() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14032ba50<TESObjectACTI>();
}   // namespace f4m_14032ba50

// 1.10.163: 0x14032ba5c
namespace f4m_14032ba5c {
struct TESObjectACTIPrimaryBase_14032ba5c {
    virtual ~TESObjectACTIPrimaryBase_14032ba5c();
    char pad[0xc8];
};

struct TESObjectACTISecondaryBase_14032ba5c {
    virtual ~TESObjectACTISecondaryBase_14032ba5c();
};

class TESObjectACTI : public TESObjectACTIPrimaryBase_14032ba5c, public TESObjectACTISecondaryBase_14032ba5c {
public:
    // src: RTTI 0x14032ba5c
    virtual ~TESObjectACTI();
};


template <class T>
void InstantiateVtable_14032ba5c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14032ba5c<TESObjectACTI>();
}   // namespace f4m_14032ba5c

// 1.10.163: 0x14032ba68
namespace f4m_14032ba68 {
struct TESObjectACTIPrimaryBase_14032ba68 {
    virtual ~TESObjectACTIPrimaryBase_14032ba68();
    char pad[0xd0];
};

struct TESObjectACTISecondaryBase_14032ba68 {
    virtual ~TESObjectACTISecondaryBase_14032ba68();
};

class TESObjectACTI : public TESObjectACTIPrimaryBase_14032ba68, public TESObjectACTISecondaryBase_14032ba68 {
public:
    // src: RTTI 0x14032ba68
    virtual ~TESObjectACTI();
};


template <class T>
void InstantiateVtable_14032ba68() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14032ba68<TESObjectACTI>();
}   // namespace f4m_14032ba68

// 1.10.163: 0x14032ba74
namespace f4m_14032ba74 {
struct TESObjectACTIPrimaryBase_14032ba74 {
    virtual ~TESObjectACTIPrimaryBase_14032ba74();
    char pad[0xe8];
};

struct TESObjectACTISecondaryBase_14032ba74 {
    virtual ~TESObjectACTISecondaryBase_14032ba74();
};

class TESObjectACTI : public TESObjectACTIPrimaryBase_14032ba74, public TESObjectACTISecondaryBase_14032ba74 {
public:
    // src: RTTI 0x14032ba74
    virtual ~TESObjectACTI();
};


template <class T>
void InstantiateVtable_14032ba74() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14032ba74<TESObjectACTI>();
}   // namespace f4m_14032ba74
