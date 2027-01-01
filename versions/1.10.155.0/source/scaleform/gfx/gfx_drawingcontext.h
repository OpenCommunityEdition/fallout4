#pragma once
#include "scaleform/gfx/gfx_shapeswf.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_shapedatadefs.h"
#include "scaleform/render/render_shapedatapacked.h"
#include "scaleform/render/render_states.h"

namespace Scaleform { class MemoryHeap; struct ArrayDefaultPolicy; }
namespace Scaleform { namespace GFx { class DisplayObjectBase; class DrawingContext; class ImageCreator; class ImageResource; }}
namespace Scaleform { namespace Render { class TreeContainer; struct ComplexFill; template <class T> class Matrix2x4; template <class T> class Point; template <class T> class Rect; }}
namespace Scaleform { namespace Render { namespace ContextImpl { class Context; }}}

namespace Scaleform {

namespace GFx {

class DrawingContext : public Scaleform::RefCountBaseNTS<Scaleform::GFx::DrawingContext, 322>, public Scaleform::ListNode<Scaleform::GFx::DrawingContext> {
    enum {
        State_NewShapeFlag = 1,
        State_FreshLineStyle,
        State_FreshFillStyle = 4,
        State_NeedEndPath = 8,
        State_NeedClosePath = 0x10,
        State_Dirty = 0x80
    };

public:
    class PackedShape : public Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> > {
    public:
        PackedShape(Scaleform::MemoryHeap * pheap) :
            Render::ShapeDataPacked<ArrayDH<unsigned char, 2> >(&Container, 0, 1.0f), Container(pheap) {
        }
    private:
        Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> * getContainerPtr() { return &Container; }
        Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> Container;  // 0x60
    };
    typedef Scaleform::Render::Matrix2x4<float> Matrix;
    typedef Scaleform::Render::BlendMode BlendType;
    typedef Scaleform::Render::FillStyleType FillStyle;
    typedef Scaleform::Render::StrokeStyleType LineStyle;
    typedef Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> ContainerType;
    typedef Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> > BaseShapeType;
protected:
    DrawingContext(Scaleform::Render::ContextImpl::Context &, Scaleform::GFx::ImageCreator *);
public:
    virtual ~DrawingContext();
    bool AcquirePath(bool);
    void SetNonZeroFill(bool);
    void BeginSolidFill(unsigned int);
    bool IsSolidFill(unsigned int) const;
    void BeginFill();
    void BeginBitmapFill(Scaleform::GFx::FillType, Scaleform::GFx::ImageResource *, const Scaleform::Render::Matrix2x4<float> &);
    void Clear();
    void ComputeBound(Scaleform::Render::Rect<float> *) const;
    Scaleform::Render::ComplexFill * CreateNewComplexFill();
    Scaleform::Render::ComplexFill * CreateLineComplexFill();
    void EndFill();
    void MoveTo(float, float);
    void LineTo(float, float);
    void CurveTo(float, float, float, float);
    bool DefPointTestLocal(const Scaleform::Render::Point<float> &, bool, const Scaleform::GFx::DisplayObjectBase *) const;
    void SetNoLine();
    void SetNoFill();
    void ChangeLineStyle(float, unsigned int, bool, unsigned int, unsigned int, unsigned int, float);
    bool NoLine() const;
    bool IsEmpty() const { return !Shapes || Shapes->IsEmpty(); }
    bool IsDirty() const { return (States & State_Dirty) != 0; }
    Scaleform::Render::TreeContainer * GetTreeNode() { return pTreeContainer; }
    Scaleform::Render::ContextImpl::Context & GetRenderContext() const;
    void UpdateRenderNode();
protected:
    unsigned int SetNewFill();
    void NewPath(float, float);
    void FinishPath();
    void SetLineStyle(float, unsigned int, bool, unsigned int, unsigned int, unsigned int, float);
    bool SameLineStyle(float, unsigned int, bool, unsigned int, unsigned int, unsigned int, float) const;
    Scaleform::MemoryHeap * GetHeap() const { return RenContext.GetHeap(); }
private:
    Scaleform::GFx::DrawingContext & operator=(const Scaleform::GFx::DrawingContext &);
protected:
    Scaleform::Ptr<Scaleform::Render::TreeContainer> pTreeContainer;  // 0x20
    Scaleform::Render::ContextImpl::Context & RenContext;  // 0x28
    Scaleform::Ptr<Scaleform::GFx::ImageCreator> ImgCreator;  // 0x30
    Scaleform::Ptr<Scaleform::GFx::DrawingContext::PackedShape> Shapes;  // 0x38
    Scaleform::Render::FillStyleType mFillStyle;  // 0x40
    Scaleform::Render::StrokeStyleType mLineStyle;  // 0x50
    unsigned int StrokeStyle;  // 0x78
    unsigned int FillStyle0;  // 0x7c
    unsigned int FillStyle1;  // 0x80
    Scaleform::Render::ShapePosInfo PosInfo;  // 0x84
    float Ex;  // 0xbc
    float Ey;  // 0xc0
    float StX;  // 0xc4
    float StY;  // 0xc8
    unsigned char States;  // 0xcc
};

}  // namespace GFx

}  // namespace Scaleform
