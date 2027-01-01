#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class VM; class Value; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_geom { class Vector3D; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_geom { class Vector3D; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_geom { class Vector3D; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_geom { class Vector3D; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_geom {

extern const Scaleform::GFx::AS3::TypeInfo Vector3DTI;
extern const Scaleform::GFx::AS3::ClassInfo Vector3DCI;

}  // namespace fl_geom

namespace Instances {

namespace fl_geom {

class Vector3D : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    enum MethodID {
        mid_lengthGet,
        mid_lengthSquaredGet,
        mid_xSet,
        mid_xGet,
        mid_ySet,
        mid_yGet,
        mid_zSet,
        mid_zGet,
        mid_wSet,
        mid_wGet,
        mid_add,
        mid_clone,
        mid_crossProduct,
        mid_decrementBy,
        mid_dotProduct,
        mid_equals,
        mid_incrementBy,
        mid_nearEquals,
        mid_negate,
        mid_normalize,
        mid_project,
        mid_scaleBy,
        mid_subtract,
        mid_toString,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_geom::Vector3D SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_geom::Vector3D ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_geom::Vector3D TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_geom::Vector3D;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_geom::Vector3DTI; }
protected:
    Vector3D(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
public:
    double lengthGet();
    void lengthGet(double &);
    double lengthSquaredGet();
    void lengthSquaredGet(double &);
    void xSet(double);
    void xSet(const Scaleform::GFx::AS3::Value &, double);
    double xGet();
    void xGet(double &);
    void ySet(double);
    void ySet(const Scaleform::GFx::AS3::Value &, double);
    double yGet();
    void yGet(double &);
    void zSet(double);
    void zSet(const Scaleform::GFx::AS3::Value &, double);
    double zGet();
    void zGet(double &);
    void wSet(double);
    void wSet(const Scaleform::GFx::AS3::Value &, double);
    double wGet();
    void wGet(double &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D> add(Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *);
    void add(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D> &, Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D> clone();
    void clone(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D> &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D> crossProduct(Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *);
    void crossProduct(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D> &, Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *);
    void decrementBy(Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *);
    void decrementBy(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *);
    double dotProduct(Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *);
    void dotProduct(double &, Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *);
    bool equals(Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *, bool);
    void equals(bool &, Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *, bool);
    void incrementBy(Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *);
    void incrementBy(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *);
    bool nearEquals(Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *, double, bool);
    void nearEquals(bool &, Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *, double, bool);
    void negate();
    void negate(const Scaleform::GFx::AS3::Value &);
    double normalize();
    void normalize(double &);
    void project();
    void project(const Scaleform::GFx::AS3::Value &);
    void scaleBy(double);
    void scaleBy(const Scaleform::GFx::AS3::Value &, double);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D> subtract(Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *);
    void subtract(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D> &, Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *);
    Scaleform::GFx::ASString toString();
    void toString(Scaleform::GFx::ASString &);
    double GetX() { return x; }
    double GetY() { return y; }
    double GetZ() { return z; }
    double GetW();
    double x;  // 0x40
    double y;  // 0x48
    double z;  // 0x50
    double w;  // 0x58
};

}  // namespace fl_geom

}  // namespace Instances

namespace InstanceTraits {

namespace fl_geom {

class Vector3D : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_geom::Vector3D InstanceType;
    Vector3D(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_geom::Vector3D &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_geom::Vector3D &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[24];
    static const Scaleform::GFx::AS3::TypeInfo * tit[40];
};

}  // namespace fl_geom

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_geom {

class Vector3D : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_geom::Vector3D ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_geom::Vector3D InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_geom::Vector3D InstanceType;
    Vector3D(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[3];
    static const Scaleform::GFx::AS3::ThunkInfo ti[2];
    static const Scaleform::GFx::AS3::TypeInfo * tit[6];
};

}  // namespace fl_geom

}  // namespace ClassTraits

namespace Classes {

namespace fl_geom {

class Vector3D : public Scaleform::GFx::AS3::Class {
public:
    enum MethodID {
        mid_angleBetween,
        mid_distance,
    };
    typedef Scaleform::GFx::AS3::Classes::fl_geom::Vector3D SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_geom::Vector3D ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_geom::Vector3D;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_geom::Vector3DTI; }
    Vector3D(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_geom::Vector3D & GetSelf();
public:
    double angleBetween(Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *, Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *);
    void angleBetween(double &, Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *, Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *);
    double distance(Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *, Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *);
    void distance(double &, Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *, Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D> X_AXIS;  // 0x50
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D> Y_AXIS;  // 0x58
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D> Z_AXIS;  // 0x60
};

}  // namespace fl_geom

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
