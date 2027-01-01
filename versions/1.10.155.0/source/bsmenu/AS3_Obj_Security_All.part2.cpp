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
