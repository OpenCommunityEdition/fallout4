#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_activityevent.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class VM; struct ClassInfo; struct MemberInfo; struct TypeInfo; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events { class FullScreenEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events { class Event; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events { class Event; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events { class FullScreenEvent; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_events {

extern const Scaleform::GFx::AS3::TypeInfo FullScreenEventTI;
extern const Scaleform::GFx::AS3::ClassInfo FullScreenEventCI;

}  // namespace fl_events

namespace ClassTraits {

namespace fl_events {

class FullScreenEvent : public Scaleform::GFx::AS3::ClassTraits::fl_events::ActivityEvent {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::FullScreenEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::Event InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_events::Event InstanceType;
    FullScreenEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[1];
};

}  // namespace fl_events

}  // namespace ClassTraits

namespace Classes {

namespace fl_events {

class FullScreenEvent : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::FullScreenEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::FullScreenEvent ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_events::FullScreenEvent;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::FullScreenEventTI; }
    FullScreenEvent(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_events::FullScreenEvent & GetSelf();
public:
    const char * FULL_SCREEN;  // 0x50
};

}  // namespace fl_events

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
