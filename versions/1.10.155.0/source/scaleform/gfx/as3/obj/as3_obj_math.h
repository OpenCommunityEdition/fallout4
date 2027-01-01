#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class VM; class Value; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { struct ConstValue; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl { class Math; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl { class Math; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl {

extern const Scaleform::GFx::AS3::TypeInfo MathTI;
extern const Scaleform::GFx::AS3::ClassInfo MathCI;

}  // namespace fl

namespace ClassTraits {

namespace fl {

class Math : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl::Math ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Object InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::Object InstanceType;
    Math(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[8];
    static const Scaleform::GFx::AS3::ThunkInfo ti[18];
    static const Scaleform::GFx::AS3::TypeInfo * tit[39];
    static const Scaleform::GFx::AS3::Abc::ConstValue dva[6];
};

}  // namespace fl

}  // namespace ClassTraits

namespace Classes {

namespace fl {

class Math : public Scaleform::GFx::AS3::Class {
public:
    enum MethodID {
        mid_abs,
        mid_acos,
        mid_asin,
        mid_atan,
        mid_atan2,
        mid_ceil,
        mid_cos,
        mid_exp,
        mid_floor,
        mid_log,
        mid_round,
        mid_sin,
        mid_sqrt,
        mid_tan,
        mid_pow,
        mid_max,
        mid_min,
        mid_random,
    };
    typedef Scaleform::GFx::AS3::Classes::fl::Math SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl::Math ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl::Math;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl::MathTI; }
    Math(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl::Math & GetSelf();
    virtual void Call(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    virtual void Construct(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *, bool);
public:
    double abs(double);
    void abs(double &, double);
    double acos(double);
    void acos(double &, double);
    double asin(double);
    void asin(double &, double);
    double atan(double);
    void atan(double &, double);
    double atan2(double, double);
    void atan2(double &, double, double);
    double ceil(double);
    void ceil(double &, double);
    double cos(double);
    void cos(double &, double);
    double exp(double);
    void exp(double &, double);
    double floor(double);
    void floor(double &, double);
    double log(double);
    void log(double &, double);
    double round(double);
    void round(double &, double);
    double sin(double);
    void sin(double &, double);
    double sqrt(double);
    void sqrt(double &, double);
    double tan(double);
    void tan(double &, double);
    double pow(double, double);
    void pow(double &, double, double);
    void max(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    void min(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    double random();
    void random(double &);
    const double LN10;  // 0x50
    const double E;  // 0x58
    const double LN2;  // 0x60
    const double LOG10E;  // 0x68
    const double LOG2E;  // 0x70
    const double PI;  // 0x78
    const double SQRT1_2;  // 0x80
    const double SQRT2;  // 0x88
};

}  // namespace fl

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
