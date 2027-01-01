#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_event.h"
#include "scaleform/gfx/gfx_input.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Object; class VM; class Value; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events { class KeyboardEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events { class KeyboardEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events { class KeyboardEvent; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events { class KeyboardEvent; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_events {

extern const Scaleform::GFx::AS3::TypeInfo KeyboardEventTI;
extern const Scaleform::GFx::AS3::ClassInfo KeyboardEventCI;

}  // namespace fl_events

namespace Instances {

namespace fl_events {

class KeyboardEvent : public Scaleform::GFx::AS3::Instances::fl_events::Event {
public:
    enum MethodID {
        mid_altKeyGet,
        mid_altKeySet,
        mid_charCodeGet,
        mid_charCodeSet,
        mid_commandKeyGet,
        mid_commandKeySet,
        mid_controlKeyGet,
        mid_controlKeySet,
        mid_ctrlKeyGet,
        mid_ctrlKeySet,
        mid_keyCodeGet,
        mid_keyCodeSet,
        mid_keyLocationGet,
        mid_keyLocationSet,
        mid_shiftKeyGet,
        mid_shiftKeySet,
        mid_clone,
        mid_toString,
        mid_updateAfterEvent,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::KeyboardEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::KeyboardEvent TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_events::KeyboardEvent;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::KeyboardEventTI; }
protected:
    KeyboardEvent(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual Scaleform::GFx::AS3::Object * GetEventClass() const;
    virtual Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> Clone() const;
public:
    void SetEventId(const Scaleform::GFx::EventId &);
    bool altKeyGet();
    void altKeyGet(bool &);
    void altKeySet(bool);
    void altKeySet(const Scaleform::GFx::AS3::Value &, bool);
    unsigned long charCodeGet();
    void charCodeGet(unsigned long &);
    void charCodeSet(unsigned long);
    void charCodeSet(const Scaleform::GFx::AS3::Value &, unsigned long);
    bool commandKeyGet();
    void commandKeyGet(bool &);
    void commandKeySet(bool);
    void commandKeySet(const Scaleform::GFx::AS3::Value &, bool);
    bool controlKeyGet();
    void controlKeyGet(bool &);
    void controlKeySet(bool);
    void controlKeySet(const Scaleform::GFx::AS3::Value &, bool);
    bool ctrlKeyGet();
    void ctrlKeyGet(bool &);
    void ctrlKeySet(bool);
    void ctrlKeySet(const Scaleform::GFx::AS3::Value &, bool);
    unsigned long keyCodeGet();
    void keyCodeGet(unsigned long &);
    void keyCodeSet(unsigned long);
    void keyCodeSet(const Scaleform::GFx::AS3::Value &, unsigned long);
    unsigned long keyLocationGet();
    void keyLocationGet(unsigned long &);
    void keyLocationSet(unsigned long);
    void keyLocationSet(const Scaleform::GFx::AS3::Value &, unsigned long);
    bool shiftKeyGet();
    void shiftKeyGet(bool &);
    void shiftKeySet(bool);
    void shiftKeySet(const Scaleform::GFx::AS3::Value &, bool);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> clone();
    void clone(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> &);
    Scaleform::GFx::ASString toString();
    void toString(Scaleform::GFx::ASString &);
    void updateAfterEvent();
    void updateAfterEvent(const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::EventId EvtId;  // 0x60
    int KeyLocation;  // 0x74
};

}  // namespace fl_events

}  // namespace Instances

namespace InstanceTraits {

namespace fl_events {

class KeyboardEvent : public Scaleform::GFx::AS3::InstanceTraits::fl_events::Event {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent InstanceType;
    KeyboardEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_events::KeyboardEvent &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_events::KeyboardEvent &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[19];
    static const Scaleform::GFx::AS3::TypeInfo * tit[27];
};

}  // namespace fl_events

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_events {

class KeyboardEvent : public Scaleform::GFx::AS3::ClassTraits::fl_events::Event {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::KeyboardEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::KeyboardEvent InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent InstanceType;
    KeyboardEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[2];
};

}  // namespace fl_events

}  // namespace ClassTraits

namespace Classes {

namespace fl_events {

class KeyboardEvent : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::KeyboardEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::KeyboardEvent ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_events::KeyboardEvent;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::KeyboardEventTI; }
    KeyboardEvent(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_events::KeyboardEvent & GetSelf();
public:
    const char * KEY_DOWN;  // 0x50
    const char * KEY_UP;  // 0x58
};

}  // namespace fl_events

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
