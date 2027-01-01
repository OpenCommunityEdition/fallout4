#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_errorevent.h"
#include "scaleform/gfx/gfx_asstring.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class Object; class VM; class Value; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events { class IOErrorEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events { class IOErrorEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events { class Event; class IOErrorEvent; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events { class IOErrorEvent; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_events {

extern const Scaleform::GFx::AS3::TypeInfo IOErrorEventTI;
extern const Scaleform::GFx::AS3::ClassInfo IOErrorEventCI;

}  // namespace fl_events

namespace Instances {

namespace fl_events {

class IOErrorEvent : public Scaleform::GFx::AS3::Instances::fl_events::ErrorEvent {
public:
    enum MethodID {
        mid_textGet,
        mid_textSet,
        mid_clone,
        mid_toString,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_events::IOErrorEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::IOErrorEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::IOErrorEvent TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_events::IOErrorEvent;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::IOErrorEventTI; }
protected:
    IOErrorEvent(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual Scaleform::GFx::AS3::Object * GetEventClass() const;
    virtual Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> Clone() const;
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
public:
    Scaleform::GFx::ASString textGet();
    void textGet(Scaleform::GFx::ASString &);
    void textSet(const Scaleform::GFx::ASString &);
    void textSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> clone();
    void clone(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> &);
    Scaleform::GFx::ASString toString();
    void toString(Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString Text;  // 0x70
};

}  // namespace fl_events

}  // namespace Instances

namespace InstanceTraits {

namespace fl_events {

class IOErrorEvent : public Scaleform::GFx::AS3::InstanceTraits::fl_events::ErrorEvent {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_events::IOErrorEvent InstanceType;
    IOErrorEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::IOErrorEvent> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_events::IOErrorEvent &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::IOErrorEvent> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_events::IOErrorEvent &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[4];
    static const Scaleform::GFx::AS3::TypeInfo * tit[5];
};

}  // namespace fl_events

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_events {

class IOErrorEvent : public Scaleform::GFx::AS3::ClassTraits::fl_events::ErrorEvent {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::IOErrorEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::IOErrorEvent InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_events::IOErrorEvent InstanceType;
    IOErrorEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[1];
};

}  // namespace fl_events

}  // namespace ClassTraits

namespace Classes {

namespace fl_events {

class IOErrorEvent : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::IOErrorEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::IOErrorEvent ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_events::IOErrorEvent;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::IOErrorEventTI; }
    IOErrorEvent(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_events::IOErrorEvent & GetSelf();
public:
    const char * IO_ERROR;  // 0x50
};

}  // namespace fl_events

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
