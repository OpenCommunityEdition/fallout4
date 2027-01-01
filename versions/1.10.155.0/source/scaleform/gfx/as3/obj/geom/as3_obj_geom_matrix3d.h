#pragma once
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/render/render_matrix4x4.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; class DisplayObject; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { struct ConstValue; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_geom { class Matrix3D; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_geom { class Matrix3D; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_geom { class Matrix3D; class Vector3D; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_vec { class Vector_double; class Vector_object; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_geom { class Matrix3D; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_geom {

extern const Scaleform::GFx::AS3::TypeInfo Matrix3DTI;
extern const Scaleform::GFx::AS3::ClassInfo Matrix3DCI;

}  // namespace fl_geom

namespace Instances {

namespace fl_geom {

class Matrix3D : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    enum MethodID {
        mid_determinantGet,
        mid_positionGet,
        mid_positionSet,
        mid_rawDataGet,
        mid_rawDataSet,
        mid_append,
        mid_appendRotation,
        mid_appendScale,
        mid_appendTranslation,
        mid_clone,
        mid_decompose,
        mid_deltaTransformVector,
        mid_identity,
        mid_interpolate,
        mid_interpolateTo,
        mid_invert,
        mid_pointAt,
        mid_prepend,
        mid_prependRotation,
        mid_prependScale,
        mid_prependTranslation,
        mid_recompose,
        mid_transformVector,
        mid_transformVectors,
        mid_transpose,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_geom::Matrix3D ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_geom::Matrix3D TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_geom::Matrix3D;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_geom::Matrix3DTI; }
protected:
    Matrix3D(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
public:
    void SetMatrix3D(const Scaleform::Render::Matrix4x4<double> &);
    Scaleform::Render::Matrix4x4<double> & GetMatrix3D() { return mat4; }
    const Scaleform::Render::Matrix4x4<double> & GetMatrix3D() const;
    Scaleform::Render::Matrix4x4<float> GetMatrix3DF() const;
    double determinantGet();
    void determinantGet(double &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D> positionGet();
    void positionGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D> &);
    void positionSet(Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *);
    void positionSet(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double> rawDataGet();
    void rawDataGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double> &);
    void rawDataSet(Scaleform::GFx::AS3::Instances::fl_vec::Vector_double *);
    void rawDataSet(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_vec::Vector_double *);
    void append(Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D *);
    void append(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D *);
    void appendRotation(double, Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *, Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *);
    void appendRotation(const Scaleform::GFx::AS3::Value &, double, Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *, Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *);
    void appendScale(double, double, double);
    void appendScale(const Scaleform::GFx::AS3::Value &, double, double, double);
    void appendTranslation(double, double, double);
    void appendTranslation(const Scaleform::GFx::AS3::Value &, double, double, double);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D> clone();
    void clone(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D> &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object> decompose(const Scaleform::GFx::ASString &);
    void decompose(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object> &, const Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D> deltaTransformVector(Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *);
    void deltaTransformVector(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D> &, Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *);
    void identity();
    void identity(const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D> interpolate(Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D *, Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D *, double);
    void interpolate(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D> &, Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D *, Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D *, double);
    void interpolateTo(Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D *, double);
    void interpolateTo(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D *, double);
    bool invert();
    void invert(bool &);
    void pointAt(Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *, Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *, Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *);
    void pointAt(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *, Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *, Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *);
    void prepend(Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D *);
    void prepend(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D *);
    void prependRotation(double, Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *, Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *);
    void prependRotation(const Scaleform::GFx::AS3::Value &, double, Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *, Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *);
    void prependScale(double, double, double);
    void prependScale(const Scaleform::GFx::AS3::Value &, double, double, double);
    void prependTranslation(double, double, double);
    void prependTranslation(const Scaleform::GFx::AS3::Value &, double, double, double);
    bool recompose(Scaleform::GFx::AS3::Instances::fl_vec::Vector_object *, const Scaleform::GFx::ASString &);
    void recompose(bool &, Scaleform::GFx::AS3::Instances::fl_vec::Vector_object *, const Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D> transformVector(Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *);
    void transformVector(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D> &, Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *);
    void transformVectors(Scaleform::GFx::AS3::Instances::fl_vec::Vector_double *, Scaleform::GFx::AS3::Instances::fl_vec::Vector_double *);
    void transformVectors(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_vec::Vector_double *, Scaleform::GFx::AS3::Instances::fl_vec::Vector_double *);
    void transpose();
    void transpose(const Scaleform::GFx::AS3::Value &);
    Scaleform::Render::Matrix4x4<double> mat4;  // 0x40
    Scaleform::GFx::DisplayObject * pDispObj;  // 0xc0
};

}  // namespace fl_geom

}  // namespace Instances

namespace InstanceTraits {

namespace fl_geom {

class Matrix3D : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D InstanceType;
    Matrix3D(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_geom::Matrix3D &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_geom::Matrix3D &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[25];
    static const Scaleform::GFx::AS3::TypeInfo * tit[62];
    static const Scaleform::GFx::AS3::Abc::ConstValue dva[2];
};

}  // namespace fl_geom

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_geom {

class Matrix3D : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_geom::Matrix3D InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D InstanceType;
    Matrix3D(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_geom

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
