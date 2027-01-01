#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_errorevent.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class VM; struct ClassInfo; struct MemberInfo; struct TypeInfo; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events { class SecurityErrorEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events { class ErrorEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events { class ErrorEvent; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events { class SecurityErrorEvent; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_events {

extern const Scaleform::GFx::AS3::TypeInfo SecurityErrorEventTI;
extern const Scaleform::GFx::AS3::ClassInfo SecurityErrorEventCI;

}  // namespace fl_events

namespace ClassTraits {

namespace fl_events {

class SecurityErrorEvent : public Scaleform::GFx::AS3::ClassTraits::fl_events::ErrorEvent {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::SecurityErrorEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::ErrorEvent InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_events::ErrorEvent InstanceType;
    SecurityErrorEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[1];
};

}  // namespace fl_events

}  // namespace ClassTraits

namespace Classes {

namespace fl_events {

class SecurityErrorEvent : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::SecurityErrorEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::SecurityErrorEvent ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_events::SecurityErrorEvent;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::SecurityErrorEventTI; }
    SecurityErrorEvent(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_events::SecurityErrorEvent & GetSelf();
public:
    const char * SECURITY_ERROR;  // 0x50
};

}  // namespace fl_events

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
