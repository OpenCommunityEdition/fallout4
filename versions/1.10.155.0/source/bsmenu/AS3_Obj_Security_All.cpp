#include "f4_common.h"
#include <type_traits>

// @f4 0x1424173e0
// Scaleform::GFx::AS3::ClassTraits::fl_security::XMLSignatureValidator::MakeClassTraits   as3_obj_security_xmlsignaturevalidator.cpp:91
namespace f4m_1424173f0 {
struct MovieHeap;
struct MovieLoadContext;
struct ObjectDefinition;
struct MovieRoot
{
    const void* dispatch;
};
struct MovieChild
{
    const void* dispatch;
};
struct MovieWrapper;

struct HeapDispatch
{
    void (*heapOperations[10])();
    void* (*allocate)(MovieHeap*, size_t, const void*);
};

struct MovieHeap
{
    const HeapDispatch* dispatch;

    void* Allocate(size_t bytes)
    {
        return dispatch->allocate(this, bytes, nullptr);
    }
};

struct MovieLoadContext
{
    void* loadStates[6];
    MovieHeap* heap;
};

extern const void* const DAT_142f19010[];
extern const ObjectDefinition AS3_fl_security_XMLSignatureValidatorCI;

void fl_events_EventDispatcher_ctor(MovieRoot*, MovieLoadContext*, const ObjectDefinition*);
MovieChild* fl_events_EventDispatcher_ctor_2(MovieChild*, MovieLoadContext*, const ObjectDefinition*);
void ClassTraits_Traits_SetInstanceTraits(MovieRoot*, MovieChild*);
void AS3_Class_ctor(MovieWrapper*, MovieRoot*);

struct MovieInstance
{
    MovieRoot* root;

    MovieInstance* fl_security_XMLSignatureValidator_MakeClassTraits(MovieLoadContext* context);
};

MovieInstance* MovieInstance::fl_security_XMLSignatureValidator_MakeClassTraits(MovieLoadContext* context)
{
    MovieHeap* heap = context->heap;
    MovieRoot* newRoot = static_cast<MovieRoot*>(heap->Allocate(0xd0));
    if (newRoot)
    {
        fl_events_EventDispatcher_ctor(newRoot, context, &AS3_fl_security_XMLSignatureValidatorCI);
        newRoot->dispatch = DAT_142f19010;
    }
    else
        newRoot = nullptr;
    const HeapDispatch* dispatch = heap->dispatch;
    root = newRoot;
    MovieChild* child = static_cast<MovieChild*>(dispatch->allocate(heap, 0xf0, nullptr));
    if (child)
    {
        child = fl_events_EventDispatcher_ctor_2(child, context, &AS3_fl_security_XMLSignatureValidatorCI);
    }
    else
        child = nullptr;
    ClassTraits_Traits_SetInstanceTraits(root, child);

    MovieWrapper* wrapper = static_cast<MovieWrapper*>(heap->Allocate(0x50));
    if (wrapper)
        AS3_Class_ctor(wrapper, root);
    return this;
}
}   // namespace f4m_1424173f0

// @f4 0x1424174c0
// Scaleform::GFx::AS3::ClassTraits::fl_security::IURIDereferencer::MakeClassTraits   as3_obj_security_iuridereferencer.cpp:62
namespace f4m_1424174d0 {
struct MovieHeap;
struct MovieLoadContext;
struct ObjectDefinition;
struct MovieRoot
{
    const void* dispatch;
};
struct MovieChild
{
    const void* dispatch;
};
struct MovieWrapper;

struct HeapDispatch
{
    void (*heapOperations[10])();
    void* (*allocate)(MovieHeap*, size_t, const void*);
};

struct MovieHeap
{
    const HeapDispatch* dispatch;

    void* Allocate(size_t bytes)
    {
        return dispatch->allocate(this, bytes, nullptr);
    }
};

struct MovieLoadContext
{
    void* loadStates[6];
    MovieHeap* heap;
};

extern const void* const DAT_142f18fb0[];
extern const ObjectDefinition AS3_fl_security_IURIDereferencerCI;

void fl_Object_ctor(MovieRoot*, MovieLoadContext*, const ObjectDefinition*);
MovieChild* InstanceTraits_Interface_ctor(MovieChild*, MovieLoadContext*, const ObjectDefinition*);
void ClassTraits_Traits_SetInstanceTraits(MovieRoot*, MovieChild*);
void AS3_Class_ctor(MovieWrapper*, MovieRoot*);

struct MovieInstance
{
    MovieRoot* root;

    MovieInstance* fl_security_IURIDereferencer_MakeClassTraits(MovieLoadContext* context);
};

MovieInstance* MovieInstance::fl_security_IURIDereferencer_MakeClassTraits(MovieLoadContext* context)
{
    MovieHeap* heap = context->heap;
    MovieRoot* newRoot = static_cast<MovieRoot*>(heap->Allocate(0xd0));
    if (newRoot)
    {
        fl_Object_ctor(newRoot, context, &AS3_fl_security_IURIDereferencerCI);
        newRoot->dispatch = DAT_142f18fb0;
    }
    else
        newRoot = nullptr;
    const HeapDispatch* dispatch = heap->dispatch;
    root = newRoot;
    MovieChild* child = static_cast<MovieChild*>(dispatch->allocate(heap, 0xf0, nullptr));
    if (child)
    {
        child = InstanceTraits_Interface_ctor(child, context, &AS3_fl_security_IURIDereferencerCI);
    }
    else
        child = nullptr;
    ClassTraits_Traits_SetInstanceTraits(root, child);

    MovieWrapper* wrapper = static_cast<MovieWrapper*>(heap->Allocate(0x50));
    if (wrapper)
        AS3_Class_ctor(wrapper, root);
    return this;
}
}   // namespace f4m_1424174d0

// @f4 0x1424175a0
// Scaleform::GFx::AS3::ClassTraits::fl_security::IURIDereferencer::IURIDereferencer   as3_obj_security_iuridereferencer.cpp:55
namespace f4m_1424175b0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void fl_Object_ctor(ConstructedObject* object);

extern const char DAT_142f18fb0;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* fl_security_IURIDereferencer_ctor(ConstructedObject* object)
{
    fl_Object_ctor(object);
    object->vtable = &DAT_142f18fb0;
    return object;
}
}   // namespace f4m_1424175b0

// @f4 0x1424175d0
// Scaleform::GFx::AS3::ClassTraits::fl_security::XMLSignatureValidator::XMLSignatureValidator   as3_obj_security_xmlsignaturevalidator.cpp:84
namespace f4m_1424175e0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f19010[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_security_XMLSignatureValidator_ctor();
};
// Base class constructor.
void fl_events_EventDispatcher_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_security_XMLSignatureValidator_ctor()
{
    fl_events_EventDispatcher_ctor(this);
    vftable = DAT_142f19010;
    return this;
}
}   // namespace f4m_1424175e0

// @f4 0x142417600
// Scaleform::GFx::AS3::ClassTraits::fl_security::IURIDereferencer::~IURIDereferencer
namespace f4m_142417610 {
struct Counted_142417610
{
    char pad00[0x20];
    uint32_t refs;              // 0x20
};

class Owner_142417610
{
public:
    void fl_security_IURIDereferencer_dtor();
    void AS3_Traits_dtor();

    char pad00[0xc8];
    uintptr_t tagged;           // 0xc8
};

void AS3_RefCountBaseGC_ReleaseInternal(Counted_142417610* object);

void Owner_142417610::fl_security_IURIDereferencer_dtor()
{
    uintptr_t value = tagged;
    if (value)
    {
        if (value & 1)
        {
            tagged = value - 1;
            AS3_Traits_dtor();
            return;
        }
        Counted_142417610* object = (Counted_142417610*)value;
        uint32_t count = object->refs;
        if (count & 0x3fffff)
        {
            object->refs = count - 1;
            AS3_RefCountBaseGC_ReleaseInternal(object);
        }
    }
    AS3_Traits_dtor();
}
}   // namespace f4m_142417610

// @f4 0x142417660
// Scaleform::GFx::AS3::ClassTraits::fl_security::XMLSignatureValidator::~XMLSignatureValidator
namespace f4m_142417670 {
struct ScriptObject
{
    void* dispatch;
    uintptr_t taggedCollector;
    ScriptObject* next;
    ScriptObject* previous;
    uint32_t referenceState;
};

struct ScriptBinding
{
    std::aligned_storage<0xc8, 8>::type bindingState;
    uintptr_t taggedObject;
};

void AS3_RefCountBaseGC_ReleaseInternal(ScriptObject* object);
void AS3_Traits_dtor(ScriptBinding* binding);

void fl_security_XMLSignatureValidator_dtor(ScriptBinding* binding)
{
    const uintptr_t taggedObject = binding->taggedObject;
    if (taggedObject)
    {
        if (static_cast<uint8_t>(taggedObject) & 1)
        {
            binding->taggedObject = taggedObject - 1;
            return AS3_Traits_dtor(binding);
        }

        ScriptObject* object = reinterpret_cast<ScriptObject*>(taggedObject);
        const uint32_t state = object->referenceState;
        if (state & 0x3fffff)
        {
            object->referenceState = state - 1;
            AS3_RefCountBaseGC_ReleaseInternal(object);
        }
    }

    return AS3_Traits_dtor(binding);
}
}   // namespace f4m_142417670

// @f4 0x1424176c0
// Scaleform::GFx::AS3::ClassTraits::fl_security::IURIDereferencer::`scalar deleting destructor'
namespace f4m_1424176d0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_security_IURIDereferencer_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1424176d0

// @f4 0x142417730
// Scaleform::GFx::AS3::ClassTraits::fl_security::XMLSignatureValidator::`scalar deleting destructor'
namespace f4m_142417740 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_security_XMLSignatureValidator_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142417740

// @f4 0x142b37ca0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:1209
namespace f4m_142b37cb0 {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Render_Matrix3x4_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix142b37cb0()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.rows[0][0] = 1.0f;
    Render_Matrix3x4_Identity.rows[1][1] = 1.0f;
    Render_Matrix3x4_Identity.rows[2][2] = 1.0f;
}
}   // namespace f4m_142b37cb0
