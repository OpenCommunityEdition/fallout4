#pragma once
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class DisplayObject; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_geom { class PerspectiveProjection; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_geom { class PerspectiveProjection; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_geom { class Matrix3D; class PerspectiveProjection; class Point; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_geom { class PerspectiveProjection; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_geom {

extern const Scaleform::GFx::AS3::TypeInfo PerspectiveProjectionTI;
extern const Scaleform::GFx::AS3::ClassInfo PerspectiveProjectionCI;

}  // namespace fl_geom

namespace Instances {

namespace fl_geom {

class PerspectiveProjection : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    enum MethodID {
        mid_projectionCenterGet,
        mid_projectionCenterSet,
        mid_focalLengthGet,
        mid_focalLengthSet,
        mid_fieldOfViewGet,
        mid_fieldOfViewSet,
        mid_toMatrix3D,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_geom::PerspectiveProjection ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_geom::PerspectiveProjection TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_geom::PerspectiveProjection;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_geom::PerspectiveProjectionTI; }
protected:
    PerspectiveProjection(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
public:
    double CalculateFocalLength(float);
    double CalculateFOV(float);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> projectionCenterGet();
    void projectionCenterGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> &);
    void projectionCenterSet(Scaleform::GFx::AS3::Instances::fl_geom::Point *);
    void projectionCenterSet(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_geom::Point *);
    double focalLengthGet();
    void focalLengthGet(double &);
    void focalLengthSet(double);
    void focalLengthSet(const Scaleform::GFx::AS3::Value &, double);
    double fieldOfViewGet();
    void fieldOfViewGet(double &);
    void fieldOfViewSet(double);
    void fieldOfViewSet(const Scaleform::GFx::AS3::Value &, double);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D> toMatrix3D();
    void toMatrix3D(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D> &);
    Scaleform::Render::Point<float> & GetProjectionCenter() { return projectionCenter; }
    double GetFOV() const { return fieldOfView; }
    void SetFOV(double);
    double GetFocalLength() const { return focalLength; }
    void SetFocalLength(double value) { focalLength = value; }
    Scaleform::Render::Point<float> projectionCenter;  // 0x40
    double focalLength;  // 0x48
    double fieldOfView;  // 0x50
    Scaleform::GFx::DisplayObject * pDispObj;  // 0x58
};

}  // namespace fl_geom

}  // namespace Instances

namespace InstanceTraits {

namespace fl_geom {

class PerspectiveProjection : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection InstanceType;
    PerspectiveProjection(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_geom::PerspectiveProjection &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_geom::PerspectiveProjection &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[7];
    static const Scaleform::GFx::AS3::TypeInfo * tit[10];
};

}  // namespace fl_geom

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_geom {

class PerspectiveProjection : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_geom::PerspectiveProjection InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection InstanceType;
    PerspectiveProjection(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_geom

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
