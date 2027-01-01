#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/gfx_asstring.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display { class GraphicsPath; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display { class GraphicsPath; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class GraphicsPath; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_vec { class Vector_double; class Vector_int; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display { class GraphicsPath; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_display {

extern const Scaleform::GFx::AS3::TypeInfo GraphicsPathTI;
extern const Scaleform::GFx::AS3::ClassInfo GraphicsPathCI;

}  // namespace fl_display

namespace Instances {

namespace fl_display {

class GraphicsPath : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    enum MethodID {
        mid_windingGet,
        mid_windingSet,
        mid_cubicCurveTo,
        mid_curveTo,
        mid_lineTo,
        mid_moveTo,
        mid_wideLineTo,
        mid_wideMoveTo,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_display::GraphicsPath ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_display::GraphicsPath TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_display::GraphicsPath;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_display::GraphicsPathTI; }
protected:
    GraphicsPath(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
public:
    Scaleform::GFx::ASString windingGet();
    void windingGet(Scaleform::GFx::ASString &);
    void windingSet(const Scaleform::GFx::ASString &);
    void windingSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    void cubicCurveTo(double, double, double, double, double, double);
    void cubicCurveTo(const Scaleform::GFx::AS3::Value &, double, double, double, double, double, double);
    void curveTo(double, double, double, double);
    void curveTo(const Scaleform::GFx::AS3::Value &, double, double, double, double);
    void lineTo(double, double);
    void lineTo(const Scaleform::GFx::AS3::Value &, double, double);
    void moveTo(double, double);
    void moveTo(const Scaleform::GFx::AS3::Value &, double, double);
    void wideLineTo(double, double);
    void wideLineTo(const Scaleform::GFx::AS3::Value &, double, double);
    void wideMoveTo(double, double);
    void wideMoveTo(const Scaleform::GFx::AS3::Value &, double, double);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int> commands;  // 0x40
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double> data;  // 0x48
    Scaleform::GFx::ASString Winding;  // 0x50
};

}  // namespace fl_display

}  // namespace Instances

namespace InstanceTraits {

namespace fl_display {

class GraphicsPath : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath InstanceType;
    GraphicsPath(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_display::GraphicsPath &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_display::GraphicsPath &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::MemberInfo mi[2];
    static const Scaleform::GFx::AS3::ThunkInfo ti[8];
    static const Scaleform::GFx::AS3::TypeInfo * tit[27];
};

}  // namespace fl_display

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_display {

class GraphicsPath : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_display::GraphicsPath InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath InstanceType;
    GraphicsPath(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_display

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
