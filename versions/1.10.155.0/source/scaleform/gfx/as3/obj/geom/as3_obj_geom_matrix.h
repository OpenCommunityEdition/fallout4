#pragma once
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { struct ConstValue; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_geom { class Matrix; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_geom { class Matrix; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_geom { class Matrix; class Point; }}}}}
namespace Scaleform { namespace Render { template <class T> class Matrix2x4; }}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_geom { class Matrix; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_geom {

extern const Scaleform::GFx::AS3::TypeInfo MatrixTI;
extern const Scaleform::GFx::AS3::ClassInfo MatrixCI;

}  // namespace fl_geom

namespace Instances {

namespace fl_geom {

class Matrix : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    enum MethodID {
        mid_clone,
        mid_concat,
        mid_createBox,
        mid_createGradientBox,
        mid_deltaTransformPoint,
        mid_identity,
        mid_invert,
        mid_rotate,
        mid_scale,
        mid_toString,
        mid_transformPoint,
        mid_translate,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_geom::Matrix SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_geom::Matrix ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_geom::Matrix TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_geom::Matrix;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_geom::MatrixTI; }
protected:
    Matrix(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
public:
    void SetMatrix(const Scaleform::Render::Matrix2x4<double> &);
    Scaleform::Render::Matrix2x4<double> GetMatrix() const;
    Scaleform::Render::Matrix2x4<float> GetMatrixF() const;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix> clone();
    void clone(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix> &);
    void concat(Scaleform::GFx::AS3::Instances::fl_geom::Matrix *);
    void concat(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_geom::Matrix *);
    void createBox(double, double, double, double, double);
    void createBox(const Scaleform::GFx::AS3::Value &, double, double, double, double, double);
    void createGradientBox(double, double, double, double, double);
    void createGradientBox(const Scaleform::GFx::AS3::Value &, double, double, double, double, double);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> deltaTransformPoint(Scaleform::GFx::AS3::Instances::fl_geom::Point *);
    void deltaTransformPoint(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> &, Scaleform::GFx::AS3::Instances::fl_geom::Point *);
    void identity();
    void identity(const Scaleform::GFx::AS3::Value &);
    void invert();
    void invert(const Scaleform::GFx::AS3::Value &);
    void rotate(double);
    void rotate(const Scaleform::GFx::AS3::Value &, double);
    void scale(double, double);
    void scale(const Scaleform::GFx::AS3::Value &, double, double);
    Scaleform::GFx::ASString toString();
    void toString(Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> transformPoint(Scaleform::GFx::AS3::Instances::fl_geom::Point *);
    void transformPoint(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> &, Scaleform::GFx::AS3::Instances::fl_geom::Point *);
    void translate(double, double);
    void translate(const Scaleform::GFx::AS3::Value &, double, double);
    static const float GradientBoxMagicNumber;
    double a;  // 0x40
    double b;  // 0x48
    double c;  // 0x50
    double d;  // 0x58
    double tx;  // 0x60
    double ty;  // 0x68
};

}  // namespace fl_geom

}  // namespace Instances

namespace InstanceTraits {

namespace fl_geom {

class Matrix : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_geom::Matrix InstanceType;
    Matrix(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_geom::Matrix> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_geom::Matrix &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_geom::Matrix &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::MemberInfo mi[6];
    static const Scaleform::GFx::AS3::ThunkInfo ti[12];
    static const Scaleform::GFx::AS3::TypeInfo * tit[30];
    static const Scaleform::GFx::AS3::Abc::ConstValue dva[6];
};

}  // namespace fl_geom

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_geom {

class Matrix : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_geom::Matrix InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_geom::Matrix InstanceType;
    Matrix(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_geom

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
