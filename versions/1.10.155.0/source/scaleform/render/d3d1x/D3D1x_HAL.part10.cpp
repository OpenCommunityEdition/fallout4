#include "f4_common.h"
#include <d3d11.h>
#include <string.h>
#include <new>

// @f4 0x142145980
// Scaleform::Ptr<Scaleform::Render::RenderTarget>::Ptr<Scaleform::Render::RenderTarget><Scaleform::Render::RenderTarget>   sf_refcount.h:409
namespace f4m_142145990 {
struct RefObject_142145990 {
    virtual void unk00();
    virtual void unk08();
};

struct Source_142145990 {
    RefObject_142145990* ref;
};

struct Holder_142145990 {
    RefObject_142145990* ref;
};

Holder_142145990* Scaleform_Ptr_ctor(Holder_142145990* holder, Source_142145990* source)
{
    RefObject_142145990* previous = source->ref;
    if (previous != 0)
        previous->unk08();
    holder->ref = source->ref;
    return holder;
}
}   // namespace f4m_142145990

// @f4 0x142145a50
// Scaleform::Alg::Swap<Scaleform::Ptr<Scaleform::Render::RenderTarget> >   sf_alg.h:31
namespace f4m_142145a60 {
struct RefCounted_142145a60 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
};

void Scaleform_Alg_Swap(RefCounted_142145a60** first, RefCounted_142145a60** second)
{
    if (*first)
        (*first)->unk08();

    RefCounted_142145a60* oldFirst = *first;

    if (*second)
        (*second)->unk08();

    if (*first)
        (*first)->unk10();

    *first = *second;

    if (oldFirst)
        oldFirst->unk08();

    if (*second)
        (*second)->unk10();

    *second = oldFirst;

    if (oldFirst)
        oldFirst->unk10();
}
}   // namespace f4m_142145a60

// @f4 0x142145be0
// Scaleform::Render::Matrix2x4<float>::Matrix2x4<float>   render_matrix2x4.h:111
namespace f4m_142145bf0 {
void Render_Matrix2x4_SetToAppend(void*);

void* Render_Matrix2x4_ctor(void* apArg1)
{
    Render_Matrix2x4_SetToAppend(apArg1);
    return apArg1;
}
}   // namespace f4m_142145bf0

// @f4 0x142145c00
// Scaleform::Render::Matrix2x4<float>::Matrix2x4<float>   render_matrix2x4.h:110
namespace f4m_142145c10 {
void Render_Matrix2x4_SetToAppend_2(void*);

void* Render_Matrix2x4_ctor_2(void* apArg1)
{
    Render_Matrix2x4_SetToAppend_2(apArg1);
    return apArg1;
}
}   // namespace f4m_142145c10

// @f4 0x142145c60
// Scaleform::Render::Matrix3x4<float>::Matrix3x4<float>   render_matrix3x4.h:123
namespace f4m_142145c70 {
void Render_Matrix3x4_MultiplyMatrix(void*);

void* Render_Matrix3x4_ctor(void* apArg1)
{
    Render_Matrix3x4_MultiplyMatrix(apArg1);
    return apArg1;
}
}   // namespace f4m_142145c70

// @f4 0x142145cf0
// Scaleform::Render::Matrix4x4<float>::Matrix4x4<float>   render_matrix4x4.h:133
namespace f4m_142145d00 {
void Render_Matrix4x4_MultiplyMatrix(void*);

void* Render_Matrix4x4_ctor(void* apArg1)
{
    Render_Matrix4x4_MultiplyMatrix(apArg1);
    return apArg1;
}
}   // namespace f4m_142145d00

// @f4 0x142145d10
// Scaleform::Ptr<ID3D11DepthStencilView>::Ptr<ID3D11DepthStencilView>   sf_refcount.h:397
namespace f4m_142145d20 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
};

struct ObjectSlot
{
    Object* object;
};

ObjectSlot* Scaleform_Ptr_ctor_2(ObjectSlot* slot, Object* object)
{
    if (object)
        object->unknown008();
    slot->object = object;
    return slot;
}
}   // namespace f4m_142145d20
