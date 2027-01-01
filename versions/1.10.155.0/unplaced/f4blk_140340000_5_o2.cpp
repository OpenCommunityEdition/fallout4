#include "f4_common.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSFixedString.h"


// 1.10.163: 0x140345924
namespace f4m_140345924 {
struct TESObjectMISCPrimaryBase_140345924 {
    virtual ~TESObjectMISCPrimaryBase_140345924();
    char pad[0x60];
};

struct TESObjectMISCSecondaryBase_140345924 {
    virtual ~TESObjectMISCSecondaryBase_140345924();
};

class TESObjectMISC : public TESObjectMISCPrimaryBase_140345924, public TESObjectMISCSecondaryBase_140345924 {
public:
    // src: RTTI 0x140345924
    virtual ~TESObjectMISC();
};


template <class T>
void InstantiateVtable_140345924() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140345924<TESObjectMISC>();
}   // namespace f4m_140345924

// 1.10.163: 0x140345930
namespace f4m_140345930 {
// src: modding community, bound object components and their layout
namespace BGSMod {
namespace Template {
    class Item;
    class Items : public BaseFormComponent
    {
    public:
        Item* items;
        unsigned int size;
        unsigned int defaultIndex;
    };
}
}

class BGSPreviewTransform : public BaseFormComponent
{
public:
    TESForm* transform;
};

class BGSSoundTagSet;
class BGSSoundTagComponent : public BaseFormComponent
{
public:
    BGSSoundTagSet* tagSet;
};

class TESBoundObject : public TESForm
{
public:
    struct Bound
    {
        int16_t x, y, z;
    };

    Bound minimum;
    Bound maximum;
    BGSMod::Template::Items objectTemplate;
    BGSPreviewTransform previewTransform;
    BGSSoundTagComponent soundTag;
};

// src: RTTI, base classes preceding and including the model component
class TESFullName : public BaseFormComponent
{
public:
    BSFixedString fullName;
};

class BGSModelMaterialSwap : public BaseFormComponent
{};

// src: reasoned layout of the portion preceding the model base.
// Only the model component needs a secondary vtable here.
struct MiscObjectPrefix : TESBoundObject
{
    TESFullName name;
};

// src: RTTI TESObjectMISC
class TESObjectMISC : public MiscObjectPrefix, public BGSModelMaterialSwap
{
public:
    virtual ~TESObjectMISC();
};

// src: PC_PDB_2019 0x1403444d0
// The virtual destructor provides the model base's deleting destructor thunk.
TESObjectMISC::~TESObjectMISC()
{}
}   // namespace f4m_140345930
