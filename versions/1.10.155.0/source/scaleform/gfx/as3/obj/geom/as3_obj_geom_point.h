#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class VM; class Value; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_geom { class Point; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_geom { class Point; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_geom { class Point; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_geom { class Point; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_geom {

extern const Scaleform::GFx::AS3::TypeInfo PointTI;
extern const Scaleform::GFx::AS3::ClassInfo PointCI;

}  // namespace fl_geom

namespace Instances {

namespace fl_geom {

class Point : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    enum MethodID {
        mid_lengthGet,
        mid_add,
        mid_clone,
        mid_equals,
        mid_normalize,
        mid_offset,
        mid_subtract,
        mid_toString,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_geom::Point SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_geom::Point ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_geom::Point TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_geom::Point;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_geom::PointTI; }
protected:
    Point(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
public:
    double lengthGet();
    void lengthGet(double &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> add(Scaleform::GFx::AS3::Instances::fl_geom::Point *);
    void add(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> &, Scaleform::GFx::AS3::Instances::fl_geom::Point *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> clone();
    void clone(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> &);
    bool equals(Scaleform::GFx::AS3::Instances::fl_geom::Point *);
    void equals(bool &, Scaleform::GFx::AS3::Instances::fl_geom::Point *);
    void normalize(double);
    void normalize(const Scaleform::GFx::AS3::Value &, double);
    void offset(double, double);
    void offset(const Scaleform::GFx::AS3::Value &, double, double);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> subtract(Scaleform::GFx::AS3::Instances::fl_geom::Point *);
    void subtract(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> &, Scaleform::GFx::AS3::Instances::fl_geom::Point *);
    Scaleform::GFx::ASString toString();
    void toString(Scaleform::GFx::ASString &);
    double GetX() const { return x; }
    double GetY() const { return y; }
    void SetX(double value) { x = value; }
    void SetY(double value) { y = value; }
    double x;  // 0x40
    double y;  // 0x48
};

}  // namespace fl_geom

}  // namespace Instances

namespace InstanceTraits {

namespace fl_geom {

class Point : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_geom::Point InstanceType;
    Point(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_geom::Point> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_geom::Point &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_geom::Point &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::MemberInfo mi[2];
    static const Scaleform::GFx::AS3::ThunkInfo ti[8];
    static const Scaleform::GFx::AS3::TypeInfo * tit[14];
};

}  // namespace fl_geom

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_geom {

class Point : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_geom::Point ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_geom::Point InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_geom::Point InstanceType;
    Point(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[3];
    static const Scaleform::GFx::AS3::TypeInfo * tit[10];
};

}  // namespace fl_geom

}  // namespace ClassTraits

namespace Classes {

namespace fl_geom {

class Point : public Scaleform::GFx::AS3::Class {
public:
    enum MethodID {
        mid_distance,
        mid_interpolate,
        mid_polar,
    };
    typedef Scaleform::GFx::AS3::Classes::fl_geom::Point SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_geom::Point ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_geom::Point;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_geom::PointTI; }
    Point(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_geom::Point & GetSelf();
public:
    double distance(Scaleform::GFx::AS3::Instances::fl_geom::Point *, Scaleform::GFx::AS3::Instances::fl_geom::Point *);
    void distance(double &, Scaleform::GFx::AS3::Instances::fl_geom::Point *, Scaleform::GFx::AS3::Instances::fl_geom::Point *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> interpolate(Scaleform::GFx::AS3::Instances::fl_geom::Point *, Scaleform::GFx::AS3::Instances::fl_geom::Point *, double);
    void interpolate(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> &, Scaleform::GFx::AS3::Instances::fl_geom::Point *, Scaleform::GFx::AS3::Instances::fl_geom::Point *, double);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> polar(double, double);
    void polar(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> &, double, double);
};

}  // namespace fl_geom

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
