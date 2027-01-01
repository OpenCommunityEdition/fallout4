#pragma once
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_geom { class ColorTransform; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_geom { class ColorTransform; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_geom { class ColorTransform; }}}}}
namespace Scaleform { namespace Render { class Cxform; }}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_geom { class ColorTransform; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_geom {

extern const Scaleform::GFx::AS3::TypeInfo ColorTransformTI;
extern const Scaleform::GFx::AS3::ClassInfo ColorTransformCI;

}  // namespace fl_geom

namespace Instances {

namespace fl_geom {

class ColorTransform : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    enum MethodID {
        mid_colorGet,
        mid_colorSet,
        mid_concat,
        mid_toString,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_geom::ColorTransform ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_geom::ColorTransform TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_geom::ColorTransform;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_geom::ColorTransformTI; }
protected:
    ColorTransform(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
public:
    unsigned long colorGet();
    void colorGet(unsigned long &);
    void colorSet(unsigned long);
    void colorSet(const Scaleform::GFx::AS3::Value &, unsigned long);
    void concat(Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform *);
    void concat(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform *);
    Scaleform::GFx::ASString toString();
    void toString(Scaleform::GFx::ASString &);
    double alphaMultiplier;  // 0x40
    double alphaOffset;  // 0x48
    double blueMultiplier;  // 0x50
    double blueOffset;  // 0x58
    double greenMultiplier;  // 0x60
    double greenOffset;  // 0x68
    double redMultiplier;  // 0x70
    double redOffset;  // 0x78
};

}  // namespace fl_geom

}  // namespace Instances

namespace InstanceTraits {

namespace fl_geom {

class ColorTransform : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform InstanceType;
    ColorTransform(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_geom::ColorTransform &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_geom::ColorTransform &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::MemberInfo mi[8];
    static const Scaleform::GFx::AS3::ThunkInfo ti[4];
    static const Scaleform::GFx::AS3::TypeInfo * tit[6];
};

}  // namespace fl_geom

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_geom {

class ColorTransform : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_geom::ColorTransform InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform InstanceType;
    ColorTransform(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static Scaleform::Render::Cxform GetCxformFromColorTransform(Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform *);
};

}  // namespace fl_geom

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
