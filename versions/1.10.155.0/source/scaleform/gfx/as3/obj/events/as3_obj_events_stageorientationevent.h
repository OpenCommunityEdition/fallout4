#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_event.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Object; class VM; class Value; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; template <int T> class RefCountBaseGC; template <int T> class RefCountCollector; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events { class StageOrientationEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events { class StageOrientationEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events { class StageOrientationEvent; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events { class StageOrientationEvent; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_events {

extern const Scaleform::GFx::AS3::TypeInfo StageOrientationEventTI;
extern const Scaleform::GFx::AS3::ClassInfo StageOrientationEventCI;

}  // namespace fl_events

namespace Instances {

namespace fl_events {

class StageOrientationEvent : public Scaleform::GFx::AS3::Instances::fl_events::Event {
public:
    enum MethodID {
        mid_afterOrientationGet,
        mid_beforeOrientationGet,
        mid_clone,
        mid_toString,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_events::StageOrientationEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::StageOrientationEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::StageOrientationEvent TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_events::StageOrientationEvent;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::StageOrientationEventTI; }
protected:
    StageOrientationEvent(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
    virtual Scaleform::GFx::AS3::Object * GetEventClass() const;
    virtual Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> Clone() const;
public:
    Scaleform::GFx::ASString afterOrientationGet();
    void afterOrientationGet(Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString beforeOrientationGet();
    void beforeOrientationGet(Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> clone();
    void clone(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> &);
    Scaleform::GFx::ASString toString();
    void toString(Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::Value BeforeOrientation;  // 0x60
    Scaleform::GFx::AS3::Value AfterOrientation;  // 0x80
};

}  // namespace fl_events

}  // namespace Instances

namespace InstanceTraits {

namespace fl_events {

class StageOrientationEvent : public Scaleform::GFx::AS3::InstanceTraits::fl_events::Event {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_events::StageOrientationEvent InstanceType;
    StageOrientationEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::StageOrientationEvent> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_events::StageOrientationEvent &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::StageOrientationEvent> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_events::StageOrientationEvent &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[4];
    static const Scaleform::GFx::AS3::TypeInfo * tit[4];
};

}  // namespace fl_events

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_events {

class StageOrientationEvent : public Scaleform::GFx::AS3::ClassTraits::fl_events::Event {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::StageOrientationEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::StageOrientationEvent InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_events::StageOrientationEvent InstanceType;
    StageOrientationEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[2];
};

}  // namespace fl_events

}  // namespace ClassTraits

namespace Classes {

namespace fl_events {

class StageOrientationEvent : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::StageOrientationEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::StageOrientationEvent ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_events::StageOrientationEvent;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::StageOrientationEventTI; }
    StageOrientationEvent(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_events::StageOrientationEvent & GetSelf();
public:
    const char * ORIENTATION_CHANGE;  // 0x50
    const char * ORIENTATION_CHANGING;  // 0x58
};

}  // namespace fl_events

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
