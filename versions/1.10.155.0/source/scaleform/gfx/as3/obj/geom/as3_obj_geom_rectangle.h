#pragma once
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_geom { class Rectangle; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_geom { class Rectangle; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_geom { class Point; class Rectangle; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_geom { class Rectangle; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_geom {

extern const Scaleform::GFx::AS3::TypeInfo RectangleTI;
extern const Scaleform::GFx::AS3::ClassInfo RectangleCI;

}  // namespace fl_geom

namespace Instances {

namespace fl_geom {

class Rectangle : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    enum MethodID {
        mid_bottomGet,
        mid_bottomSet,
        mid_bottomRightGet,
        mid_bottomRightSet,
        mid_leftGet,
        mid_leftSet,
        mid_rightGet,
        mid_rightSet,
        mid_sizeGet,
        mid_sizeSet,
        mid_topGet,
        mid_topSet,
        mid_topLeftGet,
        mid_topLeftSet,
        mid_clone,
        mid_contains,
        mid_containsPoint,
        mid_containsRect,
        mid_equals,
        mid_inflate,
        mid_inflatePoint,
        mid_intersection,
        mid_intersects,
        mid_isEmpty,
        mid_offset,
        mid_offsetPoint,
        mid_setEmpty,
        mid_toString,
        mid_union_,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_geom::Rectangle SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_geom::Rectangle ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_geom::Rectangle TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_geom::Rectangle;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_geom::RectangleTI; }
protected:
    Rectangle(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
public:
    double GetX() const { return x; }
    double GetY() const { return y; }
    double GetWidth() const { return width; }
    double GetHeight() const { return height; }
    double bottomGet();
    void bottomGet(double &);
    void bottomSet(double);
    void bottomSet(const Scaleform::GFx::AS3::Value &, double);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> bottomRightGet();
    void bottomRightGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> &);
    void bottomRightSet(Scaleform::GFx::AS3::Instances::fl_geom::Point *);
    void bottomRightSet(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_geom::Point *);
    double leftGet();
    void leftGet(double &);
    void leftSet(double);
    void leftSet(const Scaleform::GFx::AS3::Value &, double);
    double rightGet();
    void rightGet(double &);
    void rightSet(double);
    void rightSet(const Scaleform::GFx::AS3::Value &, double);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> sizeGet();
    void sizeGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> &);
    void sizeSet(Scaleform::GFx::AS3::Instances::fl_geom::Point *);
    void sizeSet(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_geom::Point *);
    double topGet();
    void topGet(double &);
    void topSet(double);
    void topSet(const Scaleform::GFx::AS3::Value &, double);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> topLeftGet();
    void topLeftGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> &);
    void topLeftSet(Scaleform::GFx::AS3::Instances::fl_geom::Point *);
    void topLeftSet(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_geom::Point *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> clone();
    void clone(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> &);
    bool contains(double, double);
    void contains(bool &, double, double);
    bool containsPoint(Scaleform::GFx::AS3::Instances::fl_geom::Point *);
    void containsPoint(bool &, Scaleform::GFx::AS3::Instances::fl_geom::Point *);
    bool containsRect(Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *);
    void containsRect(bool &, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *);
    bool equals(Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *);
    void equals(bool &, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *);
    void inflate(double, double);
    void inflate(const Scaleform::GFx::AS3::Value &, double, double);
    void inflatePoint(Scaleform::GFx::AS3::Instances::fl_geom::Point *);
    void inflatePoint(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_geom::Point *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> intersection(Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *);
    void intersection(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> &, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *);
    bool intersects(Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *);
    void intersects(bool &, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *);
    bool isEmpty();
    void isEmpty(bool &);
    void offset(double, double);
    void offset(const Scaleform::GFx::AS3::Value &, double, double);
    void offsetPoint(Scaleform::GFx::AS3::Instances::fl_geom::Point *);
    void offsetPoint(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_geom::Point *);
    void setEmpty();
    void setEmpty(const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::ASString toString();
    void toString(Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> union_(Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *);
    void union_(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> &, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *);
    double height;  // 0x40
    double width;  // 0x48
    double x;  // 0x50
    double y;  // 0x58
};

}  // namespace fl_geom

}  // namespace Instances

namespace InstanceTraits {

namespace fl_geom {

class Rectangle : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_geom::Rectangle InstanceType;
    Rectangle(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_geom::Rectangle &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_geom::Rectangle &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::MemberInfo mi[4];
    static const Scaleform::GFx::AS3::ThunkInfo ti[29];
    static const Scaleform::GFx::AS3::TypeInfo * tit[50];
};

}  // namespace fl_geom

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_geom {

class Rectangle : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_geom::Rectangle InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_geom::Rectangle InstanceType;
    Rectangle(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_geom

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
