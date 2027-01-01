#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_errorevent.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class VM; class Value; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events { class AsyncErrorEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events { class AsyncErrorEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Error; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events { class AsyncErrorEvent; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events { class AsyncErrorEvent; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_events {

extern const Scaleform::GFx::AS3::TypeInfo AsyncErrorEventTI;
extern const Scaleform::GFx::AS3::ClassInfo AsyncErrorEventCI;

}  // namespace fl_events

namespace Instances {

namespace fl_events {

class AsyncErrorEvent : public Scaleform::GFx::AS3::Instances::fl_events::ErrorEvent {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_events::AsyncErrorEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::AsyncErrorEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::AsyncErrorEvent TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_events::AsyncErrorEvent;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::AsyncErrorEventTI; }
private:
    AsyncErrorEvent(const Scaleform::GFx::AS3::Instances::fl_events::AsyncErrorEvent &);
protected:
    AsyncErrorEvent(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    virtual ~AsyncErrorEvent();
private:
    Scaleform::GFx::AS3::Instances::fl_events::AsyncErrorEvent & operator=(const Scaleform::GFx::AS3::Instances::fl_events::AsyncErrorEvent &);
public:
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Error> error;  // 0x70
};

}  // namespace fl_events

}  // namespace Instances

namespace InstanceTraits {

namespace fl_events {

class AsyncErrorEvent : public Scaleform::GFx::AS3::InstanceTraits::fl_events::ErrorEvent {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_events::AsyncErrorEvent InstanceType;
    AsyncErrorEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::AsyncErrorEvent> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_events::AsyncErrorEvent &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::AsyncErrorEvent> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_events::AsyncErrorEvent &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::MemberInfo mi[1];
    static const Scaleform::GFx::AS3::ThunkInfo ti[2];
    static const Scaleform::GFx::AS3::TypeInfo * tit[2];
};

}  // namespace fl_events

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_events {

class AsyncErrorEvent : public Scaleform::GFx::AS3::ClassTraits::fl_events::ErrorEvent {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::AsyncErrorEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::AsyncErrorEvent InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_events::AsyncErrorEvent InstanceType;
    AsyncErrorEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[1];
};

}  // namespace fl_events

}  // namespace ClassTraits

namespace Classes {

namespace fl_events {

class AsyncErrorEvent : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::AsyncErrorEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::AsyncErrorEvent ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_events::AsyncErrorEvent;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::AsyncErrorEventTI; }
    AsyncErrorEvent(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_events::AsyncErrorEvent & GetSelf();
public:
    const char * ASYNC_ERROR;  // 0x50
};

}  // namespace fl_events

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
