#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class VM; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx { class GamePad; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_gfx { class GamePad; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_gfx {

extern const Scaleform::GFx::AS3::TypeInfo GamePadTI;
extern const Scaleform::GFx::AS3::ClassInfo GamePadCI;

}  // namespace fl_gfx

namespace ClassTraits {

namespace fl_gfx {

class GamePad : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::GamePad ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Object InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::Object InstanceType;
    GamePad(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[29];
    static const Scaleform::GFx::AS3::ThunkInfo ti[1];
    static const Scaleform::GFx::AS3::TypeInfo * tit[1];
};

}  // namespace fl_gfx

}  // namespace ClassTraits

namespace Classes {

namespace fl_gfx {

class GamePad : public Scaleform::GFx::AS3::Class {
public:
    enum MethodID {
        mid_supportsAnalogEvents,
    };
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::GamePad SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::GamePad ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_gfx::GamePad;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_gfx::GamePadTI; }
    GamePad(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_gfx::GamePad & GetSelf();
public:
    bool supportsAnalogEvents();
    void supportsAnalogEvents(bool &);
    Scaleform::GFx::AS3::Value PAD_NONE;  // 0x50
    Scaleform::GFx::AS3::Value PAD_BACK;  // 0x70
    Scaleform::GFx::AS3::Value PAD_START;  // 0x90
    Scaleform::GFx::AS3::Value PAD_A;  // 0xb0
    Scaleform::GFx::AS3::Value PAD_B;  // 0xd0
    Scaleform::GFx::AS3::Value PAD_X;  // 0xf0
    Scaleform::GFx::AS3::Value PAD_Y;  // 0x110
    Scaleform::GFx::AS3::Value PAD_R1;  // 0x130
    Scaleform::GFx::AS3::Value PAD_L1;  // 0x150
    Scaleform::GFx::AS3::Value PAD_R2;  // 0x170
    Scaleform::GFx::AS3::Value PAD_L2;  // 0x190
    Scaleform::GFx::AS3::Value PAD_UP;  // 0x1b0
    Scaleform::GFx::AS3::Value PAD_DOWN;  // 0x1d0
    Scaleform::GFx::AS3::Value PAD_RIGHT;  // 0x1f0
    Scaleform::GFx::AS3::Value PAD_LEFT;  // 0x210
    Scaleform::GFx::AS3::Value PAD_PLUS;  // 0x230
    Scaleform::GFx::AS3::Value PAD_MINUS;  // 0x250
    Scaleform::GFx::AS3::Value PAD_1;  // 0x270
    Scaleform::GFx::AS3::Value PAD_2;  // 0x290
    Scaleform::GFx::AS3::Value PAD_H;  // 0x2b0
    Scaleform::GFx::AS3::Value PAD_C;  // 0x2d0
    Scaleform::GFx::AS3::Value PAD_Z;  // 0x2f0
    Scaleform::GFx::AS3::Value PAD_O;  // 0x310
    Scaleform::GFx::AS3::Value PAD_T;  // 0x330
    Scaleform::GFx::AS3::Value PAD_S;  // 0x350
    Scaleform::GFx::AS3::Value PAD_SELECT;  // 0x370
    Scaleform::GFx::AS3::Value PAD_HOME;  // 0x390
    Scaleform::GFx::AS3::Value PAD_RT;  // 0x3b0
    Scaleform::GFx::AS3::Value PAD_LT;  // 0x3d0
};

}  // namespace fl_gfx

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
