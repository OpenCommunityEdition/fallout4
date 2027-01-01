#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_event.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Object; class VM; class Value; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events { class TimerEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events { class TimerEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events { class TimerEvent; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events { class TimerEvent; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_events {

extern const Scaleform::GFx::AS3::TypeInfo TimerEventTI;
extern const Scaleform::GFx::AS3::ClassInfo TimerEventCI;

}  // namespace fl_events

namespace Instances {

namespace fl_events {

class TimerEvent : public Scaleform::GFx::AS3::Instances::fl_events::Event {
public:
    enum MethodID {
        mid_clone,
        mid_toString,
        mid_updateAfterEvent,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_events::TimerEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::TimerEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::TimerEvent TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_events::TimerEvent;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::TimerEventTI; }
protected:
    TimerEvent(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual const char * GetEventName() const { return "TimerEvent"; }
    virtual Scaleform::GFx::AS3::Object * GetEventClass() const;
public:
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> clone();
    void clone(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> &);
    Scaleform::GFx::ASString toString();
    void toString(Scaleform::GFx::ASString &);
    void updateAfterEvent();
    void updateAfterEvent(const Scaleform::GFx::AS3::Value &);
};

}  // namespace fl_events

}  // namespace Instances

namespace InstanceTraits {

namespace fl_events {

class TimerEvent : public Scaleform::GFx::AS3::InstanceTraits::fl_events::Event {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_events::TimerEvent InstanceType;
    TimerEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::TimerEvent> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_events::TimerEvent &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::TimerEvent> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_events::TimerEvent &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[3];
    static const Scaleform::GFx::AS3::TypeInfo * tit[3];
};

}  // namespace fl_events

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_events {

class TimerEvent : public Scaleform::GFx::AS3::ClassTraits::fl_events::Event {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::TimerEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::TimerEvent InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_events::TimerEvent InstanceType;
    TimerEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[2];
};

}  // namespace fl_events

}  // namespace ClassTraits

namespace Classes {

namespace fl_events {

class TimerEvent : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::TimerEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::TimerEvent ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_events::TimerEvent;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::TimerEventTI; }
    TimerEvent(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_events::TimerEvent & GetSelf();
public:
    const char * TIMER;  // 0x50
    const char * TIMER_COMPLETE;  // 0x58
};

}  // namespace fl_events

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
