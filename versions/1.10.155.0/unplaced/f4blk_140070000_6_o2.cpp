#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include "TESForm.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <stdint.h>


// 1.10.163: 0x140076a54
namespace f4m_140076a54 {
struct IngredientItemPrimaryBase_140076a54 {
    virtual ~IngredientItemPrimaryBase_140076a54();
    char pad[0x128];
};

struct IngredientItemSecondaryBase_140076a54 {
    virtual ~IngredientItemSecondaryBase_140076a54();
};

class IngredientItem : public IngredientItemPrimaryBase_140076a54, public IngredientItemSecondaryBase_140076a54 {
public:
    // src: RTTI 0x140076a54
    virtual ~IngredientItem();
};


template <class T>
void InstantiateVtable_140076a54() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140076a54<IngredientItem>();
}   // namespace f4m_140076a54

// 1.10.163: 0x140076a60
namespace f4m_140076a60 {
struct IngredientItemPrimaryBase_140076a60 {
    virtual ~IngredientItemPrimaryBase_140076a60();
    char pad[0x138];
};

struct IngredientItemSecondaryBase_140076a60 {
    virtual ~IngredientItemSecondaryBase_140076a60();
};

class IngredientItem : public IngredientItemPrimaryBase_140076a60, public IngredientItemSecondaryBase_140076a60 {
public:
    // src: RTTI 0x140076a60
    virtual ~IngredientItem();
};


template <class T>
void InstantiateVtable_140076a60() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140076a60<IngredientItem>();
}   // namespace f4m_140076a60

// 1.10.163: 0x140076a6c
namespace f4m_140076a6c {
// src: RTTI and reasoned layout of the form components preceding the sound component.
// Only the primary and sound interfaces participate in this destructor adjustment.
class IngredientFormLayout : public TESForm
{
public:
    IngredientFormLayout();
    virtual ~IngredientFormLayout();

    struct Bounds
    {
        short min[3];
        short max[3];
    } bounds;

    struct ObjectTemplate
    {
        BSTArrayHeapAllocator items;
        BSTArrayBase count;
        void* defaultInstance;
    } objectTemplate;

    struct Component
    {
        const void* vtable;
        void* data;
    } previewTransform;

    const void* soundTagVtable;
    const void* fullNameVtable;
    BSFixedString fullName;
    const void* keywordFormVtable;
    const void* keywordInterface;
    class BGSKeyword** keywords;
    unsigned int keywordCount;

    struct EffectList : BSTArrayHeapAllocator, BSTArrayBase
    {
    } effects;
    unsigned int hostileCount;
    class EffectItem* actorValueEffect;
    void* preloadedResources;
    BSSpinLock preloadLock;

    struct Model
    {
        const void* vtable;
        BSFixedString path;
        void* textures;
        void* materials;
        void* addons;
        unsigned int textureCount;
        unsigned int materialCount;
        class BGSMaterialSwap* materialSwap;
        float colorRemappingIndex;
    } model;

    const void* iconVtable;
    BSFixedString icon;
    const void* weightVtable;
    float weight;
    Component equipType;
    Component destructibleObject;
};

static_assert(sizeof(IngredientFormLayout) == 0x150, "Ingredient sound component offset");

// src: RTTI
class BGSPickupPutdownSounds : public BaseFormComponent
{
public:
    BGSPickupPutdownSounds();
    virtual ~BGSPickupPutdownSounds();
    class BGSSoundDescriptorForm* pickupSound;
    class BGSSoundDescriptorForm* putdownSound;
};

// src: RTTI IngredientItem, slot 0
class IngredientItem : public IngredientFormLayout, public BGSPickupPutdownSounds
{
public:
    IngredientItem();
    virtual ~IngredientItem();
};

IngredientItem::IngredientItem()
{
}
}   // namespace f4m_140076a6c

// 1.10.163: 0x140076a78
namespace f4m_140076a78 {
struct IngredientItemPrimaryBase_140076a78 {
    virtual ~IngredientItemPrimaryBase_140076a78();
    char pad[0x160];
};

struct IngredientItemSecondaryBase_140076a78 {
    virtual ~IngredientItemSecondaryBase_140076a78();
};

class IngredientItem : public IngredientItemPrimaryBase_140076a78, public IngredientItemSecondaryBase_140076a78 {
public:
    // src: RTTI 0x140076a78
    virtual ~IngredientItem();
};


template <class T>
void InstantiateVtable_140076a78() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140076a78<IngredientItem>();
}   // namespace f4m_140076a78

// 1.10.163: 0x140076a84
namespace f4m_140076a84 {
struct IngredientItemPrimaryBase_140076a84 {
    virtual ~IngredientItemPrimaryBase_140076a84();
    char pad[0x60];
};

struct IngredientItemSecondaryBase_140076a84 {
    virtual ~IngredientItemSecondaryBase_140076a84();
};

class IngredientItem : public IngredientItemPrimaryBase_140076a84, public IngredientItemSecondaryBase_140076a84 {
public:
    // src: RTTI 0x140076a84
    virtual ~IngredientItem();
};


template <class T>
void InstantiateVtable_140076a84() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140076a84<IngredientItem>();
}   // namespace f4m_140076a84

// 1.10.163: 0x140076a90
namespace f4m_140076a90 {
struct IngredientItemPrimaryBase_140076a90 {
    virtual ~IngredientItemPrimaryBase_140076a90();
    char pad[0x70];
};

struct IngredientItemSecondaryBase_140076a90 {
    virtual ~IngredientItemSecondaryBase_140076a90();
};

class IngredientItem : public IngredientItemPrimaryBase_140076a90, public IngredientItemSecondaryBase_140076a90 {
public:
    // src: RTTI 0x140076a90
    virtual ~IngredientItem();
};


template <class T>
void InstantiateVtable_140076a90() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140076a90<IngredientItem>();
}   // namespace f4m_140076a90

// 1.10.163: 0x140076a9c
namespace f4m_140076a9c {
struct IngredientItemPrimaryBase_140076a9c {
    virtual ~IngredientItemPrimaryBase_140076a9c();
    char pad[0x78];
};

struct IngredientItemSecondaryBase_140076a9c {
    virtual ~IngredientItemSecondaryBase_140076a9c();
};

class IngredientItem : public IngredientItemPrimaryBase_140076a9c, public IngredientItemSecondaryBase_140076a9c {
public:
    // src: RTTI 0x140076a9c
    virtual ~IngredientItem();
};


template <class T>
void InstantiateVtable_140076a9c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140076a9c<IngredientItem>();
}   // namespace f4m_140076a9c

// 1.10.163: 0x140076aa8
namespace f4m_140076aa8 {
struct IngredientItemPrimaryBase_140076aa8 {
    virtual ~IngredientItemPrimaryBase_140076aa8();
    char pad[0xc8];
};

struct IngredientItemSecondaryBase_140076aa8 {
    virtual ~IngredientItemSecondaryBase_140076aa8();
};

class IngredientItem : public IngredientItemPrimaryBase_140076aa8, public IngredientItemSecondaryBase_140076aa8 {
public:
    // src: RTTI 0x140076aa8
    virtual ~IngredientItem();
};


template <class T>
void InstantiateVtable_140076aa8() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140076aa8<IngredientItem>();
}   // namespace f4m_140076aa8
