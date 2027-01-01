#include "f4_common.h"
#include <math.h>
#include <stdint.h>
#include <atomic>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <wctype.h>
#include <string.h>
#include <new>

// @f4 0x1421e3850
// Scaleform::Ptr<Scaleform::Render::TreeNode>::operator=<Scaleform::Render::TreeContainer>   sf_refcount.h:438
namespace f4m_1421e3860 {
struct TreeNodeStub { void* unk00; long long refCount; };
struct TreeContainerStub { void* unk00; long long refCount; };
struct TreeContainerPtrStub {
    TreeContainerStub* pObject;
};

void ContextImpl_Entry_destroyHelper(TreeNodeStub* self);

struct NodePtrStub {
    TreeNodeStub* pObject;

    // src: PC_PDB_2019 0x1421e3860
    NodePtrStub& Scaleform_Ptr_op_assign(const TreeContainerPtrStub& src);
};

NodePtrStub& NodePtrStub::Scaleform_Ptr_op_assign(const TreeContainerPtrStub& src)
{
    if (src.pObject)
        ++src.pObject->refCount;
    TreeNodeStub* old = pObject;
    if (old && --old->refCount == 0)
        ContextImpl_Entry_destroyHelper(old);
    pObject = (TreeNodeStub*)src.pObject;
    return *this;
}
}   // namespace f4m_1421e3860

// @f4 0x1421e40b0
// Scaleform::NewOverrideBase<322>::operator new   sf_memory.h:238
namespace f4m_1421e40c0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14(void*, void*, void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;

void Scaleform_NewOverrideBase_op_new(void* apArg1, void* apArg2)
{
    int tmp;
    tmp = 0x142;
    Scaleform_Memory_pGlobalHeap->vf14(apArg2, apArg1, &tmp);
}
}   // namespace f4m_1421e40c0

// @f4 0x1421e56e0
// Scaleform::GFx::DisplayObjectBase::GetAcceptAnimMoves   gfx_displayobject.h:370
namespace f4m_1421e56f0 {
// Constant affirmative answer for the interior-cell world location query.
bool GFx_DisplayObjectBase_GetAcceptAnimMoves()
{
    return true;
}
}   // namespace f4m_1421e56f0

// @f4 0x1421e5980
// Scaleform::GFx::DisplayObjectBase::GetContinueAnimationFlag   gfx_displayobject.h:371
namespace f4m_1421e5990 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool GFx_DisplayObjectBase_GetContinueAnimationFlag()
{
    return false;
}
}   // namespace f4m_1421e5990

// @f4 0x1421e60d0
// Scaleform::GFx::DisplayObjectBase::GetMouseX   gfx_displayobject.h:363
namespace f4m_1421e60e0 {
void GFx_NumberUtil_NaN();

void GFx_DisplayObjectBase_GetMouseX(void)
{
    GFx_NumberUtil_NaN();
    return;
}
}   // namespace f4m_1421e60e0

// @f4 0x1421e61d0
// Scaleform::GFx::DisplayObjectBase::GetMouseY   gfx_displayobject.h:365
namespace f4m_1421e61e0 {
void GFx_NumberUtil_NaN();

void GFx_DisplayObjectBase_GetMouseY(void)
{
    GFx_NumberUtil_NaN();
    return;
}
}   // namespace f4m_1421e61e0

// @f4 0x1421e61f0
// Scaleform::GFx::CharacterHandle::GetName   gfx_displayobject.h:761
namespace f4m_1421e6200 {
// src: PC_PDB_2019 0x1421e6200

namespace Scaleform {

template <int Tag>
class NewOverrideBase {};

namespace GFx {

class DisplayObject;

class ASString {
    const char* Data;
};

class CharacterHandle : public NewOverrideBase<322> {
    int RefCount;
    DisplayObject* pCharacter;
    ASString Name;
    ASString NamePath;
    ASString OriginalName;

public:
    ASString const& GetName() const;
};

ASString const& CharacterHandle::GetName() const {
    return Name;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421e6200

// @f4 0x1421e72f0
// Scaleform::GFx::DisplayObjectBase::IsUsedAsMask   gfx_displayobject.h:643
namespace f4m_1421e7300 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool GFx_DisplayObjectBase_IsUsedAsMask()
{
    return false;
}
}   // namespace f4m_1421e7300

// @f4 0x1421e7350
// Scaleform::GFx::LogBase<Scaleform::GFx::DisplayObjectBase>::IsVerboseActionErrors   gfx_log.h:183
namespace f4m_1421e7360 {
// Constant affirmative answer for the interior-cell world location query.
bool GFx_LogBase_IsVerboseActionErrors()
{
    return true;
}
}   // namespace f4m_1421e7360

// @f4 0x1421e7a00
// Scaleform::GFx::DisplayObjectBase::OnEvent   gfx_displayobject.h:567
namespace f4m_1421e7a10 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool GFx_DisplayObjectBase_OnEvent()
{
    return false;
}
}   // namespace f4m_1421e7a10

// @f4 0x1421e7a40
// Scaleform::GFx::DisplayObjectBase::OnEventLoad   gfx_displayobject.h:569
namespace f4m_1421e7a50 {
struct FlagsObject_1421e7a50
{
    uint8_t unk00[0x6a];
    uint16_t flags;      
};

void GFx_DisplayObjectBase_OnEventLoad(FlagsObject_1421e7a50* object)
{
    object->flags |= 0x2000;
}
}   // namespace f4m_1421e7a50

// @f4 0x1421e7e50
// Scaleform::Render::Matrix2x4<float>::Rotation   render_matrix2x4.h:617
namespace f4m_1421e7e60 {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix2x4
{
public:
    Matrix2x4() {}

    Matrix2x4(const Matrix2x4& m)
    {
        M[0][0] = m.M[0][0];
        M[0][1] = m.M[0][1];
        M[0][2] = m.M[0][2];
        M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0];
        M[1][1] = m.M[1][1];
        M[1][2] = m.M[1][2];
        M[1][3] = m.M[1][3];
    }

    Matrix2x4(T sx, T shx, T tx, T shy, T sy, T ty)
    {
        M[0][0] = sx;
        M[0][1] = shx;
        M[0][2] = 0;
        M[0][3] = tx;
        M[1][0] = shy;
        M[1][1] = sy;
        M[1][2] = 0;
        M[1][3] = ty;
    }

    static Matrix2x4 Scaling(T sx, T sy) { return Matrix2x4(sx, 0, 0, 0, sy, 0); }

    // Multiplies m in before this matrix (this = this * m).
    Matrix2x4& Prepend(const Matrix2x4& m)
    {
        Matrix2x4 t(*this);
        M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
        M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
        M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
        M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
        M[1][2] = 0;
        M[0][2] = 0;
        M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
        M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
        return *this;
    }

    Matrix2x4& PrependScaling(T sx, T sy)
    {
        return Prepend(Scaling(sx, sy));
    }

    void SetIdentity()
    {
        M[0][0] = 1;
        M[0][1] = 0;
        M[0][2] = 0;
        M[0][3] = 0;
        M[1][0] = 0;
        M[1][1] = 1;
        M[1][2] = 0;
        M[1][3] = 0;
    }

    void SetInverse(const Matrix2x4& m);

    void Invert()
    {
        Matrix2x4 m(*this);
        SetInverse(m);
    }

    Matrix2x4 GetInverse() const
    {
        Matrix2x4 m(*this);
        m.Invert();
        return m;
    }

    // The matrix rotating by angle radians.
    // src: PC_PDB_2019 0x1421e7e60
    static Matrix2x4 Rotation(T angle)
    {
        T cosAngle = cosf(angle);
        T sinAngle = sinf(angle);
        return Matrix2x4(cosAngle, -sinAngle, 0, sinAngle, cosAngle, 0);
    }

    T M[2][4];
};

template Matrix2x4<float> Matrix2x4<float>::Rotation(float angle);

}
}
}   // namespace f4m_1421e7e60

// @f4 0x1421e81b0
// Scaleform::GFx::DisplayObjectBase::SetAcceptAnimMoves   gfx_displayobject.h:375
namespace f4m_1421e81c0 {
// Empty stub: returns immediately without touching any state.
void GFx_DisplayObjectBase_SetAcceptAnimMoves() {
}
}   // namespace f4m_1421e81c0
