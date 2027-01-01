#include "f4_common.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>


// 1.10.163: 0x1403425bc
namespace f4m_1403425bc {
struct TESObjectDOORPrimaryBase_1403425bc {
    virtual ~TESObjectDOORPrimaryBase_1403425bc();
    char pad[0x60];
};

struct TESObjectDOORSecondaryBase_1403425bc {
    virtual ~TESObjectDOORSecondaryBase_1403425bc();
};

class TESObjectDOOR : public TESObjectDOORPrimaryBase_1403425bc, public TESObjectDOORSecondaryBase_1403425bc {
public:
    // src: RTTI 0x1403425bc
    virtual ~TESObjectDOOR();
};


template <class T>
void InstantiateVtable_1403425bc() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1403425bc<TESObjectDOOR>();
}   // namespace f4m_1403425bc

// 1.10.163: 0x1403425c8
namespace f4m_1403425c8 {
// src: modding community, bound object components
class BGSPreviewTransform : public BaseFormComponent
{
public:
    TESForm* transform;
};

class BGSSoundTagComponent : public BaseFormComponent
{
public:
    TESForm* soundTag;
};

namespace BGSMod { namespace Template { class Item; }}

class TESBoundObject : public TESForm
{
public:
    virtual ~TESBoundObject();

    struct Bound
    {
        short x, y, z;
    };

    Bound boundMin;
    Bound boundMax;
    BSTArray<BGSMod::Template::Item*, BSTArrayHeapAllocator> objectTemplates;
    BGSPreviewTransform previewTransform;
    BGSSoundTagComponent soundTagComponent;
};

class TESFullName : public BaseFormComponent
{
public:
    virtual ~TESFullName();
    BSFixedString fullName;
};

class TESModelTextureSwap : public BaseFormComponent
{
public:
    virtual ~TESModelTextureSwap();
};

// src: reasoned, the components preceding the model in TESObjectDOOR
class DoorForm : public TESBoundObject
{
public:
    TESFullName name;
};

static_assert(sizeof(DoorForm) == 0x78, "Door model offset");

// src: RTTI, TESObjectDOOR model component destructor
class TESObjectDOOR : public DoorForm, public TESModelTextureSwap
{
public:
    virtual ~TESObjectDOOR();
};

TESObjectDOOR::~TESObjectDOOR()
{
}
}   // namespace f4m_1403425c8
