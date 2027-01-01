#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class VM; struct ClassInfo; struct MemberInfo; struct TypeInfo; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_system { class SecurityPanel; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_system { class SecurityPanel; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_system {

extern const Scaleform::GFx::AS3::TypeInfo SecurityPanelTI;
extern const Scaleform::GFx::AS3::ClassInfo SecurityPanelCI;

}  // namespace fl_system

namespace ClassTraits {

namespace fl_system {

class SecurityPanel : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_system::SecurityPanel ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Object InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::Object InstanceType;
    SecurityPanel(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[7];
};

}  // namespace fl_system

}  // namespace ClassTraits

namespace Classes {

namespace fl_system {

class SecurityPanel : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_system::SecurityPanel SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_system::SecurityPanel ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_system::SecurityPanel;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_system::SecurityPanelTI; }
    SecurityPanel(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_system::SecurityPanel & GetSelf();
public:
    const char * CAMERA;  // 0x50
    const char * DEFAULT;  // 0x58
    const char * DISPLAY;  // 0x60
    const char * LOCAL_STORAGE;  // 0x68
    const char * MICROPHONE;  // 0x70
    const char * PRIVACY;  // 0x78
    const char * SETTINGS_MANAGER;  // 0x80
};

}  // namespace fl_system

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
