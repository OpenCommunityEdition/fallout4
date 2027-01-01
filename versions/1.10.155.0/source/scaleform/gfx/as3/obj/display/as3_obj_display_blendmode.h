#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/render/render_states.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class VM; struct ClassInfo; struct MemberInfo; struct TypeInfo; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display { class BlendMode; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; }}}}}

// windows.h
#undef DIFFERENCE

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display { class BlendMode; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_display {

extern const Scaleform::GFx::AS3::TypeInfo BlendModeTI;
extern const Scaleform::GFx::AS3::ClassInfo BlendModeCI;

}  // namespace fl_display

namespace ClassTraits {

namespace fl_display {

class BlendMode : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_display::BlendMode ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Object InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::Object InstanceType;
    BlendMode(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[14];
};

}  // namespace fl_display

}  // namespace ClassTraits

namespace Classes {

namespace fl_display {

class BlendMode : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_display::BlendMode SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_display::BlendMode ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_display::BlendMode;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_display::BlendModeTI; }
    BlendMode(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_display::BlendMode & GetSelf();
public:
    static Scaleform::Render::BlendMode GetBlendMode(const Scaleform::GFx::ASString &);
    const char * ADD;  // 0x50
    const char * ALPHA;  // 0x58
    const char * DARKEN;  // 0x60
    const char * DIFFERENCE;  // 0x68
    const char * ERASE;  // 0x70
    const char * HARDLIGHT;  // 0x78
    const char * INVERT;  // 0x80
    const char * LAYER;  // 0x88
    const char * LIGHTEN;  // 0x90
    const char * MULTIPLY;  // 0x98
    const char * NORMAL;  // 0xa0
    const char * OVERLAY;  // 0xa8
    const char * SCREEN;  // 0xb0
    const char * SUBTRACT;  // 0xb8
};

}  // namespace fl_display

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
