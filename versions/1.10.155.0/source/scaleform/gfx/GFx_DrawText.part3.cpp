#include "f4_common.h"


// @f4 0x1422ebff0
// Scaleform::GFx::DrawTextImpl::GetRect   gfx_drawtext.cpp:151
namespace f4m_1422ec000 {
namespace Scaleform {

class MemoryHeap;

template <class T>
struct Ptr
{
    T* pObject;
};

namespace Render {

template <class T>
class RectData
{
public:
    T x1;
    T y1;
    T x2;
    T y2;

    RectData(T left, T top, T right, T bottom)
        : x1(left)
        , y1(top)
        , x2(right)
        , y2(bottom)
    {
    }
};

template <class T>
class Rect : public RectData<T>
{
public:
    Rect(T left, T top, T right, T bottom)
        : RectData<T>(left, top, right, bottom)
    {
    }
};

class TreeText;

}

namespace GFx {

class DrawTextManager;

class DrawText
{
public:
    virtual ~DrawText();
    uint64_t RefCount;
};

class DrawTextImpl : public DrawText
{
public:
    Ptr<DrawTextManager> pDrawTextCtxt;
    Ptr<Render::TreeText> pTextNode;
    MemoryHeap* pHeap;

    virtual Render::Rect<float> GetRect() const;
};

}
}

extern Scaleform::Render::Rect<float>* Render_TreeText_GetBounds(Scaleform::Render::TreeText* textNode, Scaleform::Render::Rect<float>* outRect);

// src: PC_PDB_2019 0x1422ec000
Scaleform::Render::Rect<float> Scaleform::GFx::DrawTextImpl::GetRect() const
{
    float boundsBuf[4];
    Scaleform::Render::Rect<float>* r = Render_TreeText_GetBounds(pTextNode.pObject, reinterpret_cast<Scaleform::Render::Rect<float>*>(boundsBuf));
    return Scaleform::Render::Rect<float>(r->x1 * 0.05f, r->y1 * 0.05f, r->x2 * 0.05f, r->y2 * 0.05f);
}
}   // namespace f4m_1422ec000

// @f4 0x1422ed1c0
// Scaleform::GFx::DrawTextImpl::SetMatrix   gfx_drawtext.cpp:156
namespace f4m_1422ed1d0 {
extern const float DAT_142c5b754;

namespace Scaleform {

namespace Render {

template <class T>
class Matrix2x4
{
public:
    T& Tx() { return M[0][3]; }
    T& Ty() { return M[1][3]; }
    T M[2][4];
};

class TreeNode
{
public:
    void SetMatrix(const Matrix2x4<float>& m);
};

class TreeText : public TreeNode
{
};

}

namespace GFx {

class DrawTextManager;

class DrawText
{
public:
    virtual void SetMatrix(const Render::Matrix2x4<float>& matrix);
    void* pad08;
};

class DrawTextImpl : public DrawText
{
public:
    virtual void SetMatrix(const Render::Matrix2x4<float>& matrix);

    DrawTextManager* pDrawTextCtxt;    // 0x10
    Render::TreeText* pTextNode;       // 0x18
    void* pHeap;                       // 0x20
};

// src: PC_PDB_2019 0x1422ed1d0
void DrawTextImpl::SetMatrix(const Render::Matrix2x4<float>& matrix)
{
    Render::Matrix2x4<float> m;
    m.M[0][0]=matrix.M[0][0]; m.M[0][1]=matrix.M[0][1]; m.M[0][2]=matrix.M[0][2]; m.M[0][3]=matrix.M[0][3];
    m.M[1][0]=matrix.M[1][0]; m.M[1][1]=matrix.M[1][1]; m.M[1][2]=matrix.M[1][2]; m.M[1][3]=matrix.M[1][3];
    m.Tx() *= DAT_142c5b754;
    m.Ty() *= DAT_142c5b754;
    pTextNode->SetMatrix(m);
}
}
}
}   // namespace f4m_1422ed1d0

// @f4 0x1422ed270
// Scaleform::GFx::DrawTextImpl::SetRect   gfx_drawtext.cpp:147
namespace f4m_1422ed280 {
struct Object;
struct Object2;

struct Object
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
    float mc; // +0xc
};

struct Object2
{
    int8_t pad0[24];
    void* m18; // +0x18
    void GFx_DrawTextImpl_SetRect(Object* __restrict apArg2);
};

struct StackObj20
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
    float mc; // +0xc
};

void Render_TreeText_SetBounds(void*, void*, float) throw();
void Object2::GFx_DrawTextImpl_SetRect(Object* __restrict apArg2)
{
    // /GS: the game's function checks a stack cookie at [rsp + 0x30]: a local array sits below it
    StackObj20 tmp;
    void* value2;
    value2 = (&this->m18)[0];
    (&tmp.m0)[0] = ((&apArg2->m0)[0]) * 2e+01f;
    tmp.m4 = (((&apArg2->m4)[0])) * 2e+01f;
    (&tmp.m8)[0] = ((((&apArg2->m8)[0])) * 2e+01f);
    (&tmp.mc)[0] = (((&apArg2->mc)[0])) * 2e+01f;
    Render_TreeText_SetBounds(value2, &tmp, 2e+01f);
}
}   // namespace f4m_1422ed280

