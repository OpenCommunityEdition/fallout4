#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_textevent.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class VM; class Value; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events { class IMEEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events { class IMEEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events { class Event; class IMEEvent; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events { class IMEEvent; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_events {

extern const Scaleform::GFx::AS3::TypeInfo IMEEventTI;
extern const Scaleform::GFx::AS3::ClassInfo IMEEventCI;

}  // namespace fl_events

namespace Instances {

namespace fl_events {

class IMEEvent : public Scaleform::GFx::AS3::Instances::fl_events::TextEvent {
public:
    enum MethodID {
        mid_clone,
        mid_toString,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_events::IMEEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::IMEEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::IMEEvent TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_events::IMEEvent;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::IMEEventTI; }
protected:
    IMEEvent(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> clone();
    void clone(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> &);
    Scaleform::GFx::ASString toString();
    void toString(Scaleform::GFx::ASString &);
};

}  // namespace fl_events

}  // namespace Instances

namespace InstanceTraits {

namespace fl_events {

class IMEEvent : public Scaleform::GFx::AS3::InstanceTraits::fl_events::TextEvent {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_events::IMEEvent InstanceType;
    IMEEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::IMEEvent> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_events::IMEEvent &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::IMEEvent> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_events::IMEEvent &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[2];
    static const Scaleform::GFx::AS3::TypeInfo * tit[2];
};

}  // namespace fl_events

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_events {

class IMEEvent : public Scaleform::GFx::AS3::ClassTraits::fl_events::TextEvent {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::IMEEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::IMEEvent InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_events::IMEEvent InstanceType;
    IMEEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[1];
};

}  // namespace fl_events

}  // namespace ClassTraits

namespace Classes {

namespace fl_events {

class IMEEvent : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::IMEEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::IMEEvent ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_events::IMEEvent;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::IMEEventTI; }
    IMEEvent(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_events::IMEEvent & GetSelf();
public:
    const char * IME_COMPOSITION;  // 0x50
};

}  // namespace fl_events

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
