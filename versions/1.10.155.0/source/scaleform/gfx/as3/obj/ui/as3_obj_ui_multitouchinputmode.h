#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class VM; struct ClassInfo; struct MemberInfo; struct TypeInfo; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_ui { class MultitouchInputMode; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_ui { class MultitouchInputMode; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_ui {

extern const Scaleform::GFx::AS3::TypeInfo MultitouchInputModeTI;
extern const Scaleform::GFx::AS3::ClassInfo MultitouchInputModeCI;

}  // namespace fl_ui

namespace ClassTraits {

namespace fl_ui {

class MultitouchInputMode : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_ui::MultitouchInputMode ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Object InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::Object InstanceType;
    MultitouchInputMode(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[3];
};

}  // namespace fl_ui

}  // namespace ClassTraits

namespace Classes {

namespace fl_ui {

class MultitouchInputMode : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_ui::MultitouchInputMode SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_ui::MultitouchInputMode ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_ui::MultitouchInputMode;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_ui::MultitouchInputModeTI; }
    MultitouchInputMode(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_ui::MultitouchInputMode & GetSelf();
public:
    const char * GESTURE;  // 0x50
    const char * NONE;  // 0x58
    const char * TOUCH_POINT;  // 0x60
};

}  // namespace fl_ui

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
