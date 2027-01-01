#pragma once
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; class DisplayObject; class DrawingContext; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { struct ConstValue; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display { class Graphics; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display { class Graphics; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class BitmapData; class Graphics; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_geom { class Matrix; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_vec { class Vector_double; class Vector_int; class Vector_object; }}}}}
namespace Scaleform { namespace Render { struct ComplexFill; }}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display { class Graphics; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_display {

extern const Scaleform::GFx::AS3::TypeInfo GraphicsTI;
extern const Scaleform::GFx::AS3::ClassInfo GraphicsCI;

}  // namespace fl_display

namespace Instances {

namespace fl_display {

class Graphics : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    enum MethodID {
        mid_beginBitmapFill,
        mid_beginFill,
        mid_beginGradientFill,
        mid_clear,
        mid_curveTo,
        mid_drawCircle,
        mid_drawEllipse,
        mid_drawGraphicsData,
        mid_drawPath,
        mid_drawRect,
        mid_drawRoundRect,
        mid_drawRoundRectComplex,
        mid_endFill,
        mid_lineGradientStyle,
        mid_lineStyle,
        mid_lineTo,
        mid_moveTo,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_display::Graphics SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_display::Graphics ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_display::Graphics TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_display::Graphics;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_display::GraphicsTI; }
protected:
    Graphics(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    void AcquirePath(bool);
    void CreateGradientHelper(unsigned int, const Scaleform::GFx::AS3::Value * const, Scaleform::Render::ComplexFill *);
public:
    void beginBitmapFill(Scaleform::GFx::AS3::Instances::fl_display::BitmapData *, Scaleform::GFx::AS3::Instances::fl_geom::Matrix *, bool, bool);
    void beginBitmapFill(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_display::BitmapData *, Scaleform::GFx::AS3::Instances::fl_geom::Matrix *, bool, bool);
    void beginFill(unsigned long, double);
    void beginFill(const Scaleform::GFx::AS3::Value &, unsigned long, double);
    void beginGradientFill(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    void clear();
    void clear(const Scaleform::GFx::AS3::Value &);
    void curveTo(double controlX, double controlY, double anchorX, double anchorY) {
        curveTo(Value::GetUndefined(), controlX, controlY, anchorX, anchorY);
    }

    void curveTo(const Scaleform::GFx::AS3::Value &, double, double, double, double);
    void drawCircle(double, double, double);
    void drawCircle(const Scaleform::GFx::AS3::Value &, double, double, double);
    void drawEllipse(double, double, double, double);
    void drawEllipse(const Scaleform::GFx::AS3::Value &, double, double, double, double);
    void drawGraphicsData(Scaleform::GFx::AS3::Instances::fl_vec::Vector_object *);
    void drawGraphicsData(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_vec::Vector_object *);
    void drawPath(Scaleform::GFx::AS3::Instances::fl_vec::Vector_int *, Scaleform::GFx::AS3::Instances::fl_vec::Vector_double *, const Scaleform::GFx::ASString &);
    void drawPath(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_vec::Vector_int *, Scaleform::GFx::AS3::Instances::fl_vec::Vector_double *, const Scaleform::GFx::ASString &);
    void drawRect(double, double, double, double);
    void drawRect(const Scaleform::GFx::AS3::Value &, double, double, double, double);
    void drawRoundRect(double, double, double, double, double, double);
    void drawRoundRect(const Scaleform::GFx::AS3::Value &, double, double, double, double, double, double);
    void drawRoundRectComplex(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    void endFill();
    void endFill(const Scaleform::GFx::AS3::Value &);
    void lineGradientStyle(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    void lineStyle(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    void lineTo(double x, double y) { lineTo(Value::GetUndefined(), x, y); }
    void lineTo(const Scaleform::GFx::AS3::Value &, double, double);
    void moveTo(double x, double y) { moveTo(Value::GetUndefined(), x, y); }
    void moveTo(const Scaleform::GFx::AS3::Value &, double, double);
    Scaleform::Ptr<Scaleform::GFx::DrawingContext> pDrawing;  // 0x40
    Scaleform::GFx::DisplayObject * pDispObj;  // 0x48
};

}  // namespace fl_display

}  // namespace Instances

namespace InstanceTraits {

namespace fl_display {

class Graphics : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_display::Graphics InstanceType;
    Graphics(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_display::Graphics> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_display::Graphics &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Graphics> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_display::Graphics &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[17];
    static const Scaleform::GFx::AS3::TypeInfo * tit[84];
    static const Scaleform::GFx::AS3::Abc::ConstValue dva[19];
};

}  // namespace fl_display

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_display {

class Graphics : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_display::Graphics InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_display::Graphics InstanceType;
    Graphics(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_display

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
