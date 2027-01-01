#pragma once
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class DisplayObject; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_geom { class Transform; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_geom { class Transform; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class DisplayObject; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_geom { class ColorTransform; class Matrix3D; class Matrix; class PerspectiveProjection; class Rectangle; class Transform; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_geom { class Transform; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_geom {

extern const Scaleform::GFx::AS3::TypeInfo TransformTI;
extern const Scaleform::GFx::AS3::ClassInfo TransformCI;

}  // namespace fl_geom

namespace Instances {

namespace fl_geom {

class Transform : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    enum MethodID {
        mid_colorTransformGet,
        mid_colorTransformSet,
        mid_concatenatedColorTransformGet,
        mid_concatenatedMatrixGet,
        mid_matrixGet,
        mid_matrixSet,
        mid_matrix3DGet,
        mid_matrix3DSet,
        mid_perspectiveProjectionGet,
        mid_perspectiveProjectionSet,
        mid_pixelBoundsGet,
        mid_getRelativeMatrix3D,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_geom::Transform SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_geom::Transform ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_geom::Transform TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_geom::Transform;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_geom::TransformTI; }
protected:
    Transform(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
public:
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform> colorTransformGet();
    void colorTransformGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform> &);
    void colorTransformSet(Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform *);
    void colorTransformSet(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform> concatenatedColorTransformGet();
    void concatenatedColorTransformGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform> &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix> concatenatedMatrixGet();
    void concatenatedMatrixGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix> &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix> matrixGet();
    void matrixGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix> &);
    void matrixSet(Scaleform::GFx::AS3::Instances::fl_geom::Matrix *);
    void matrixSet(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_geom::Matrix *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D> matrix3DGet();
    void matrix3DGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D> &);
    void matrix3DSet(Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D *);
    void matrix3DSet(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection> perspectiveProjectionGet();
    void perspectiveProjectionGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection> &);
    void perspectiveProjectionSet(Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection *);
    void perspectiveProjectionSet(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> pixelBoundsGet();
    void pixelBoundsGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D> getRelativeMatrix3D(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
    void getRelativeMatrix3D(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D> &, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
    Scaleform::GFx::DisplayObject * pDispObj;  // 0x40
};

}  // namespace fl_geom

}  // namespace Instances

namespace InstanceTraits {

namespace fl_geom {

class Transform : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_geom::Transform InstanceType;
    Transform(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_geom::Transform> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_geom::Transform &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Transform> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_geom::Transform &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[12];
    static const Scaleform::GFx::AS3::TypeInfo * tit[17];
};

}  // namespace fl_geom

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_geom {

class Transform : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_geom::Transform InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_geom::Transform InstanceType;
    Transform(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_geom

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
