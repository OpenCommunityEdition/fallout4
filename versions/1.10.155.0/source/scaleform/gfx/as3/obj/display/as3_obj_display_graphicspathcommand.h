#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class VM; struct ClassInfo; struct MemberInfo; struct TypeInfo; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display { class GraphicsPathCommand; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display { class GraphicsPathCommand; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_display {

extern const Scaleform::GFx::AS3::TypeInfo GraphicsPathCommandTI;
extern const Scaleform::GFx::AS3::ClassInfo GraphicsPathCommandCI;

}  // namespace fl_display

namespace ClassTraits {

namespace fl_display {

class GraphicsPathCommand : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_display::GraphicsPathCommand ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Object InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::Object InstanceType;
    GraphicsPathCommand(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[7];
};

}  // namespace fl_display

}  // namespace ClassTraits

namespace Classes {

namespace fl_display {

class GraphicsPathCommand : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_display::GraphicsPathCommand SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_display::GraphicsPathCommand ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_display::GraphicsPathCommand;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_display::GraphicsPathCommandTI; }
    GraphicsPathCommand(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_display::GraphicsPathCommand & GetSelf();
public:
    const long CUBIC_CURVE_TO;  // 0x50
    const long CURVE_TO;  // 0x54
    const long LINE_TO;  // 0x58
    const long MOVE_TO;  // 0x5c
    const long NO_OP;  // 0x60
    const long WIDE_LINE_TO;  // 0x64
    const long WIDE_MOVE_TO;  // 0x68
};

}  // namespace fl_display

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
