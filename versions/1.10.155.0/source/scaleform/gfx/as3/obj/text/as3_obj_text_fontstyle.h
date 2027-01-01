#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class VM; struct ClassInfo; struct MemberInfo; struct TypeInfo; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_text { class FontStyle; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_text { class FontStyle; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_text {

extern const Scaleform::GFx::AS3::TypeInfo FontStyleTI;
extern const Scaleform::GFx::AS3::ClassInfo FontStyleCI;

}  // namespace fl_text

namespace ClassTraits {

namespace fl_text {

class FontStyle : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_text::FontStyle ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Object InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::Object InstanceType;
    FontStyle(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[4];
};

}  // namespace fl_text

}  // namespace ClassTraits

namespace Classes {

namespace fl_text {

class FontStyle : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_text::FontStyle SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_text::FontStyle ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_text::FontStyle;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_text::FontStyleTI; }
    FontStyle(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_text::FontStyle & GetSelf();
public:
    const char * BOLD;  // 0x50
    const char * BOLD_ITALIC;  // 0x58
    const char * ITALIC;  // 0x60
    const char * REGULAR;  // 0x68
};

}  // namespace fl_text

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
