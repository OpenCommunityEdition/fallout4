#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class VM; struct ClassInfo; struct MemberInfo; struct TypeInfo; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_filters { class DisplacementMapFilterMode; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; }}}}}

// windows.h
#undef IGNORE

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_filters { class DisplacementMapFilterMode; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_filters {

extern const Scaleform::GFx::AS3::TypeInfo DisplacementMapFilterModeTI;
extern const Scaleform::GFx::AS3::ClassInfo DisplacementMapFilterModeCI;

}  // namespace fl_filters

namespace ClassTraits {

namespace fl_filters {

class DisplacementMapFilterMode : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_filters::DisplacementMapFilterMode ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Object InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::Object InstanceType;
    DisplacementMapFilterMode(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[4];
};

}  // namespace fl_filters

}  // namespace ClassTraits

namespace Classes {

namespace fl_filters {

class DisplacementMapFilterMode : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_filters::DisplacementMapFilterMode SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_filters::DisplacementMapFilterMode ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_filters::DisplacementMapFilterMode;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_filters::DisplacementMapFilterModeTI; }
    DisplacementMapFilterMode(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_filters::DisplacementMapFilterMode & GetSelf();
public:
    const char * CLAMP;  // 0x50
    const char * COLOR;  // 0x58
    const char * IGNORE;  // 0x60
    const char * WRAP;  // 0x68
};

}  // namespace fl_filters

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
