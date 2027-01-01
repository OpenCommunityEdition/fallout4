#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class VM; struct ClassInfo; struct MemberInfo; struct TypeInfo; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_text { class TextDisplayMode; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_text { class TextDisplayMode; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_text {

extern const Scaleform::GFx::AS3::TypeInfo TextDisplayModeTI;
extern const Scaleform::GFx::AS3::ClassInfo TextDisplayModeCI;

}  // namespace fl_text

namespace ClassTraits {

namespace fl_text {

class TextDisplayMode : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_text::TextDisplayMode ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Object InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::Object InstanceType;
    TextDisplayMode(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[3];
};

}  // namespace fl_text

}  // namespace ClassTraits

namespace Classes {

namespace fl_text {

class TextDisplayMode : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_text::TextDisplayMode SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_text::TextDisplayMode ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_text::TextDisplayMode;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_text::TextDisplayModeTI; }
    TextDisplayMode(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_text::TextDisplayMode & GetSelf();
public:
    const char * CRT;  // 0x50
    const char * DEFAULT;  // 0x58
    const char * LCD;  // 0x60
};

}  // namespace fl_text

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
