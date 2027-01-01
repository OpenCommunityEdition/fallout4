#include "f4_common.h"
#include <d3d11.h>
#include <string.h>
#include <new>

// @f4 0x142145d90
// Scaleform::Ptr<ID3D11RenderTargetView>::Ptr<ID3D11RenderTargetView>   sf_refcount.h:397
namespace f4m_142145da0 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
};

struct ObjectSlot
{
    Object* object;
};

ObjectSlot* Scaleform_Ptr_ctor(ObjectSlot* slot, Object* object)
{
    if (object)
        object->unknown008();
    slot->object = object;
    return slot;
}
}   // namespace f4m_142145da0

// @f4 0x142145df0
// Scaleform::Ptr<Scaleform::Render::BlendPrimitive>::Ptr<Scaleform::Render::BlendPrimitive>   sf_refcount.h:402
namespace f4m_142145e00 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor_2(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_142145e00

// @f4 0x142145e30
// Scaleform::Ptr<Scaleform::Render::BlendPrimitive>::Ptr<Scaleform::Render::BlendPrimitive>   sf_refcount.h:397
namespace f4m_142145e40 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor_3(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_142145e40

// @f4 0x142145e80
// Scaleform::Ptr<Scaleform::Render::D3D1x::FenceWrapper>::Ptr<Scaleform::Render::D3D1x::FenceWrapper>   sf_refcount.h:397
namespace f4m_142145e90 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor_4(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_142145e90

// @f4 0x142145ed0
// Scaleform::Ptr<Scaleform::Render::RenderTarget>::Ptr<Scaleform::Render::RenderTarget>   sf_refcount.h:402
namespace f4m_142145ee0 {
struct RefObject_142145ee0 {
    virtual void unk00();
    virtual void unk08();
};

struct Source_142145ee0 {
    RefObject_142145ee0* ref;
};

struct Holder_142145ee0 {
    RefObject_142145ee0* ref;
};

Holder_142145ee0* Scaleform_Ptr_ctor_5(Holder_142145ee0* holder, Source_142145ee0* source)
{
    RefObject_142145ee0* previous = source->ref;
    if (previous != 0)
        previous->unk08();
    holder->ref = source->ref;
    return holder;
}
}   // namespace f4m_142145ee0

// @f4 0x142145f10
// Scaleform::Ptr<Scaleform::Render::RenderTarget>::Ptr<Scaleform::Render::RenderTarget>   sf_refcount.h:397
namespace f4m_142145f20 {
namespace Scaleform {
namespace Render {
class RenderTarget {
public:
    virtual ~RenderTarget();
    virtual void AddRef();
    virtual void Release();
};
}
template <class C>
class Ptr {
public:
    Ptr(C* pobj);
    C* pObject;
};
}

// src: PC_PDB_2019 0x142145f20
template <>
Scaleform::Ptr<Scaleform::Render::RenderTarget>::Ptr(Scaleform::Render::RenderTarget* pobj) {
    if (pobj)
        pobj->AddRef();
    pObject = pobj;
}
}   // namespace f4m_142145f20

// @f4 0x142145f60
// Scaleform::Ptr<Scaleform::Render::StereoImplBase>::Ptr<Scaleform::Render::StereoImplBase>   sf_refcount.h:402
namespace f4m_142145f70 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor_6(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_142145f70
