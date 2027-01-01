#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_textevent.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class VM; class Value; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events { class ErrorEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events { class ErrorEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events { class ErrorEvent; class Event; }}}}}

// windows.h
#undef ERROR

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events { class ErrorEvent; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_events {

extern const Scaleform::GFx::AS3::TypeInfo ErrorEventTI;
extern const Scaleform::GFx::AS3::ClassInfo ErrorEventCI;

}  // namespace fl_events

namespace Instances {

namespace fl_events {

class ErrorEvent : public Scaleform::GFx::AS3::Instances::fl_events::TextEvent {
public:
    enum MethodID {
        mid_errorIDGet,
        mid_clone,
        mid_toString,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_events::ErrorEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::ErrorEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::ErrorEvent TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_events::ErrorEvent;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::ErrorEventTI; }
protected:
    ErrorEvent(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
    virtual Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> Clone() const;
public:
    long errorIDGet();
    void errorIDGet(long &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> clone();
    void clone(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> &);
    Scaleform::GFx::ASString toString();
    void toString(Scaleform::GFx::ASString &);
    int errorID;  // 0x68
};

}  // namespace fl_events

}  // namespace Instances

namespace InstanceTraits {

namespace fl_events {

class ErrorEvent : public Scaleform::GFx::AS3::InstanceTraits::fl_events::TextEvent {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_events::ErrorEvent InstanceType;
    ErrorEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::ErrorEvent> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_events::ErrorEvent &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::ErrorEvent> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_events::ErrorEvent &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[3];
    static const Scaleform::GFx::AS3::TypeInfo * tit[3];
};

}  // namespace fl_events

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_events {

class ErrorEvent : public Scaleform::GFx::AS3::ClassTraits::fl_events::TextEvent {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::ErrorEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::ErrorEvent InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_events::ErrorEvent InstanceType;
    ErrorEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[1];
};

}  // namespace fl_events

}  // namespace ClassTraits

namespace Classes {

namespace fl_events {

class ErrorEvent : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::ErrorEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::ErrorEvent ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_events::ErrorEvent;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::ErrorEventTI; }
    ErrorEvent(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_events::ErrorEvent & GetSelf();
public:
    const char * ERROR;  // 0x50
};

}  // namespace fl_events

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
