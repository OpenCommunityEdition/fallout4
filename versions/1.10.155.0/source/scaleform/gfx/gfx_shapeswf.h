#pragma once
#include "scaleform/gfx/gfx_shape.h"
#include "scaleform/gfx/gfx_tags.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_shapedatadefs.h"
#include "scaleform/render/render_shapemeshprovider.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { struct ArrayDefaultPolicy; template <class T, int U, class V> class Array; }
namespace Scaleform { namespace GFx { class ConstShapeWithStyles; class DisplayObjectBase; class ImageCreator; class ImageResource; class LoadProcess; class PathAllocator; class ResourceBinding; class ShapeBaseCharacterDef; class ShapeDataBase; }}
namespace Scaleform { namespace Render { class ShapeDataInterface; class ShapeMeshProvider; struct FillStyleType; struct ShapePosInfo; struct StrokeStyleType; template <class T> class Point; template <class T> class Rect; }}

namespace Scaleform {

namespace GFx {

enum FillType {
    Fill_Solid,
    Fill_LinearGradient = 16,
    Fill_RadialGradient = 18,
    Fill_FocalPointGradient,
    Fill_TiledSmoothImage = 64,
    Fill_ClippedSmoothImage,
    Fill_TiledImage,
    Fill_ClippedImage,
    Fill_Gradient_TestBit = 16,
    Fill_Image_TestBit = 64,
};

class ShapeDataBase : public Scaleform::Render::ShapeDataInterface {
    enum {
        Flags_TexturedFill = 1,
        Flags_Sfactor20,
        Flags_NeedsResolving = 4,
        Flags_NonZeroFill = 8,
        Flags_ValidBounds = 0x10,
        Flags_StylesSupport = 0x40,
        Flags_S9GSupport = 0x80
    };

public:
    enum EmptyShape {
        Empty_Shape,
    };
    virtual Scaleform::Render::Rect<float> GetBoundsLocal() const { return Render::Rect<float>(0); }
    virtual void SetBoundsLocal(const Scaleform::Render::Rect<float> &) { }
    virtual Scaleform::Render::Rect<float> GetRectBoundsLocal() const { return Render::Rect<float>(0); }
    virtual void SetRectBoundsLocal(const Scaleform::Render::Rect<float> &) { }
    virtual bool Read(Scaleform::GFx::LoadProcess *, Scaleform::GFx::TagType, unsigned int, bool) = 0;
    virtual Scaleform::GFx::ShapeDataBase * Clone() const = 0;
    virtual void BindResourcesInStyles(const Scaleform::GFx::ResourceBinding &) { }
    ShapeDataBase(Scaleform::GFx::ShapeDataBase::EmptyShape);
    ShapeDataBase(const Scaleform::GFx::ShapeDataBase &arShapeDataBase) : Paths(arShapeDataBase.Paths), Flags(arShapeDataBase.Flags) {}
    ShapeDataBase() : Paths(0), Flags(0) {}
    void ComputeBound(Scaleform::Render::Rect<float> *) const;
    bool DefPointTestLocal(Scaleform::Render::ShapeMeshProvider *, const Scaleform::Render::Point<float> &, bool, const Scaleform::GFx::DisplayObjectBase *) const;
    unsigned long ComputeGeometryHash() const;
    bool IsEqualGeometry(const Scaleform::GFx::ShapeBaseCharacterDef &) const;
    const unsigned char * GetNativePathData() const;
    virtual unsigned int GetStartingPos() const { return 0; }
    virtual Scaleform::Render::ShapePathType ReadPathInfo(Scaleform::Render::ShapePosInfo *, float *, unsigned int *) const;
    virtual Scaleform::Render::PathEdgeType ReadEdge(Scaleform::Render::ShapePosInfo *, float *) const;
protected:
    void Read(Scaleform::GFx::LoadProcess *, Scaleform::GFx::TagType, unsigned int, bool, Scaleform::Array<Scaleform::Render::FillStyleType, 259, Scaleform::ArrayDefaultPolicy> *, Scaleform::Array<Scaleform::Render::StrokeStyleType, 259, Scaleform::ArrayDefaultPolicy> *, Scaleform::GFx::PathAllocator *);
public:
    void SetValidBoundsFlag(bool abValue) {
        if (abValue)
            Flags |= 0x10;
        else
            Flags &= ~0x10;
    }
    bool HasValidBounds() const;
    unsigned char GetFlags() const { return Flags; }
    void SetNeedsResolving() { Flags |= 4; }
private:
    const unsigned char * Paths;  // 0x10
    unsigned char Flags;  // 0x18
};

class ConstShapeNoStyles : public Scaleform::GFx::ShapeDataBase {
public:
    ConstShapeNoStyles(Scaleform::GFx::ShapeDataBase::EmptyShape e) : ShapeDataBase(e) { }
    ConstShapeNoStyles() { }
    virtual unsigned int GetFillStyleCount() const { return 0; }
    virtual unsigned int GetStrokeStyleCount() const { return 0; }
    virtual void GetFillStyle(unsigned int, Scaleform::Render::FillStyleType *) const { }
    virtual void GetStrokeStyle(unsigned int, Scaleform::Render::StrokeStyleType *) const { }
    virtual bool Read(Scaleform::GFx::LoadProcess *, Scaleform::GFx::TagType, unsigned int, bool);
    virtual Scaleform::GFx::ShapeDataBase * Clone() const;
};

class ConstShapeWithStyles : public Scaleform::GFx::ShapeDataBase {
public:
    ConstShapeWithStyles(const Scaleform::GFx::ConstShapeWithStyles &);
    ConstShapeWithStyles(Scaleform::GFx::ShapeDataBase::EmptyShape e) : ShapeDataBase(e), Styles(NULL), FillStylesNum(0), StrokeStylesNum(0), Bound(0), RectBound(0) {
    }

    ConstShapeWithStyles() : Styles(NULL), FillStylesNum(0), StrokeStylesNum(0), Bound(0), RectBound(0) { }
    virtual ~ConstShapeWithStyles();
    virtual Scaleform::Render::Rect<float> GetBoundsLocal() const { return Bound; }
    virtual void SetBoundsLocal(const Scaleform::Render::Rect<float> & r) { Bound = r; }
    virtual Scaleform::Render::Rect<float> GetRectBoundsLocal() const { return RectBound; }
    virtual void SetRectBoundsLocal(const Scaleform::Render::Rect<float> & r) { RectBound = r; }
    virtual unsigned int GetFillStyleCount() const { return FillStylesNum; }
    virtual unsigned int GetStrokeStyleCount() const { return StrokeStylesNum; }
    virtual void GetFillStyle(unsigned int, Scaleform::Render::FillStyleType *) const;
    virtual void GetStrokeStyle(unsigned int, Scaleform::Render::StrokeStyleType *) const;
    virtual bool Read(Scaleform::GFx::LoadProcess *, Scaleform::GFx::TagType, unsigned int, bool);
    void SetStyles(unsigned int, const Scaleform::Render::FillStyleType *, unsigned int, const Scaleform::Render::StrokeStyleType *);
    virtual Scaleform::GFx::ShapeDataBase * Clone() const;
    virtual void BindResourcesInStyles(const Scaleform::GFx::ResourceBinding &);
private:
    unsigned char * Styles;  // 0x20
    unsigned int FillStylesNum;  // 0x28
    unsigned int StrokeStylesNum;  // 0x2c
    Scaleform::Render::Rect<float> Bound;  // 0x30
    Scaleform::Render::Rect<float> RectBound;  // 0x40
};

class SwfShapeCharacterDef : public Scaleform::GFx::ShapeBaseCharacterDef {
public:
    virtual void SetRectBoundsLocal(const Scaleform::Render::Rect<float> & r) { pShape->SetRectBoundsLocal(r); }
    SwfShapeCharacterDef(Scaleform::GFx::ShapeDataBase *);
protected:
    SwfShapeCharacterDef();
public:
    virtual Scaleform::Render::Rect<float> GetBoundsLocal(float) const;
    virtual Scaleform::Render::Rect<float> GetRectBoundsLocal(float) const;
    virtual bool DefPointTestLocal(const Scaleform::Render::Point<float> & pt, bool testShape, const Scaleform::GFx::DisplayObjectBase * pinst) const {
        return pShape->DefPointTestLocal(pShapeMeshProvider, pt, testShape, pinst);
    }

    virtual unsigned long ComputeGeometryHash() const { return 0; }
    virtual bool IsEqualGeometry(const Scaleform::GFx::ShapeBaseCharacterDef &) const { return false; }
    virtual Scaleform::Render::ShapeDataInterface * GetShape() { return pShape; }
    virtual Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider> BindResourcesInStyles(const Scaleform::GFx::ResourceBinding &) const;
    virtual bool NeedsResolving() const { return (pShape->GetFlags() & 4) != 0; }
protected:
    Scaleform::Ptr<Scaleform::GFx::ShapeDataBase> pShape;  // 0x28
};

class ImageShapeCharacterDef : public Scaleform::GFx::ShapeBaseCharacterDef {
public:
    ImageShapeCharacterDef(Scaleform::GFx::ImageResource *, Scaleform::GFx::ImageCreator *, bool);
    virtual Scaleform::Render::Rect<float> GetBoundsLocal(float morphRatio) const { return pShapeMeshProvider->GetIdentityBounds(); }
    virtual Scaleform::Render::Rect<float> GetRectBoundsLocal(float morphRatio) const { return GetBoundsLocal(0); }
    virtual bool DefPointTestLocal(const Scaleform::Render::Point<float> &, bool, const Scaleform::GFx::DisplayObjectBase *) const;
    virtual unsigned long ComputeGeometryHash() const { return 0; }
    virtual bool IsEqualGeometry(const Scaleform::GFx::ShapeBaseCharacterDef &) const { return false; }
    virtual Scaleform::Render::ShapeDataInterface * GetShape() { return pShape; }
protected:
    Scaleform::Ptr<Scaleform::Render::ShapeDataInterface> pShape;  // 0x28
};

}  // namespace GFx

}  // namespace Scaleform
