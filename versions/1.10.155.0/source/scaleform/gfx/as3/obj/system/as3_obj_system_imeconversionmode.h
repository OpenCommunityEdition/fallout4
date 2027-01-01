#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class VM; struct ClassInfo; struct MemberInfo; struct TypeInfo; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_system { class IMEConversionMode; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_system { class IMEConversionMode; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_system {

extern const Scaleform::GFx::AS3::TypeInfo IMEConversionModeTI;
extern const Scaleform::GFx::AS3::ClassInfo IMEConversionModeCI;

}  // namespace fl_system

namespace ClassTraits {

namespace fl_system {

class IMEConversionMode : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_system::IMEConversionMode ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Object InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::Object InstanceType;
    IMEConversionMode(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[8];
};

}  // namespace fl_system

}  // namespace ClassTraits

namespace Classes {

namespace fl_system {

class IMEConversionMode : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_system::IMEConversionMode SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_system::IMEConversionMode ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_system::IMEConversionMode;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_system::IMEConversionModeTI; }
    IMEConversionMode(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_system::IMEConversionMode & GetSelf();
public:
    const char * ALPHANUMERIC_FULL;  // 0x50
    const char * ALPHANUMERIC_HALF;  // 0x58
    const char * CHINESE;  // 0x60
    const char * JAPANESE_HIRAGANA;  // 0x68
    const char * JAPANESE_KATAKANA_FULL;  // 0x70
    const char * JAPANESE_KATAKANA_HALF;  // 0x78
    const char * KOREAN;  // 0x80
    const char * UNKNOWN;  // 0x88
};

}  // namespace fl_system

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
