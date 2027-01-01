#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_event.h"
#include "scaleform/gfx/gfx_asstring.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class Object; class VM; class Value; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events { class StatusEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events { class StatusEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events { class StatusEvent; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events { class StatusEvent; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_events {

extern const Scaleform::GFx::AS3::TypeInfo StatusEventTI;
extern const Scaleform::GFx::AS3::ClassInfo StatusEventCI;

}  // namespace fl_events

namespace Instances {

namespace fl_events {

class StatusEvent : public Scaleform::GFx::AS3::Instances::fl_events::Event {
public:
    enum MethodID {
        mid_codeGet,
        mid_codeSet,
        mid_levelGet,
        mid_levelSet,
        mid_clone,
        mid_toString,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_events::StatusEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::StatusEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::StatusEvent TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_events::StatusEvent;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::StatusEventTI; }
protected:
    StatusEvent(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual Scaleform::GFx::AS3::Object * GetEventClass() const;
    virtual Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> Clone() const;
public:
    void SetCode(const wchar_t *);
    void SetCode(wchar_t);
    void SetCode(const Scaleform::GFx::ASString &);
    void SetLevel(const wchar_t *);
    void SetLevel(wchar_t);
    void SetLevel(const Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString codeGet();
    void codeGet(Scaleform::GFx::ASString &);
    void codeSet(const Scaleform::GFx::ASString &);
    void codeSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString levelGet();
    void levelGet(Scaleform::GFx::ASString &);
    void levelSet(const Scaleform::GFx::ASString &);
    void levelSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> clone();
    void clone(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> &);
    Scaleform::GFx::ASString toString();
    void toString(Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString Code;  // 0x60
    Scaleform::GFx::ASString Level;  // 0x68
};

}  // namespace fl_events

}  // namespace Instances

namespace InstanceTraits {

namespace fl_events {

class StatusEvent : public Scaleform::GFx::AS3::InstanceTraits::fl_events::Event {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_events::StatusEvent InstanceType;
    StatusEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::StatusEvent> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_events::StatusEvent &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::StatusEvent> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_events::StatusEvent &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[6];
    static const Scaleform::GFx::AS3::TypeInfo * tit[8];
};

}  // namespace fl_events

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_events {

class StatusEvent : public Scaleform::GFx::AS3::ClassTraits::fl_events::Event {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::StatusEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::StatusEvent InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_events::StatusEvent InstanceType;
    StatusEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[1];
};

}  // namespace fl_events

}  // namespace ClassTraits

namespace Classes {

namespace fl_events {

class StatusEvent : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::StatusEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::StatusEvent ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_events::StatusEvent;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::StatusEventTI; }
    StatusEvent(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_events::StatusEvent & GetSelf();
public:
    const char * STATUS;  // 0x50
};

}  // namespace fl_events

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
