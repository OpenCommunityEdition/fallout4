#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_event.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Object; class VM; class Value; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; template <int T> class RefCountBaseGC; template <int T> class RefCountCollector; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events { class FocusEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events { class FocusEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class InteractiveObject; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events { class FocusEvent; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events { class FocusEvent; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_events {

extern const Scaleform::GFx::AS3::TypeInfo FocusEventTI;
extern const Scaleform::GFx::AS3::ClassInfo FocusEventCI;

}  // namespace fl_events

namespace Instances {

namespace fl_events {

class FocusEvent : public Scaleform::GFx::AS3::Instances::fl_events::Event {
public:
    enum MethodID {
        mid_directionGet,
        mid_directionSet,
        mid_keyCodeGet,
        mid_keyCodeSet,
        mid_relatedObjectGet,
        mid_relatedObjectSet,
        mid_shiftKeyGet,
        mid_shiftKeySet,
        mid_clone,
        mid_toString,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_events::FocusEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::FocusEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::FocusEvent TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_events::FocusEvent;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::FocusEventTI; }
protected:
    FocusEvent(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    virtual Scaleform::GFx::AS3::Object * GetEventClass() const;
    virtual Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> Clone() const;
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
    Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject * GetRelatedObj() const;
    void SetRelatedObj(Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *);
public:
    Scaleform::GFx::ASString directionGet();
    void directionGet(Scaleform::GFx::ASString &);
    void directionSet(const Scaleform::GFx::ASString &);
    void directionSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    unsigned long keyCodeGet();
    void keyCodeGet(unsigned long &);
    void keyCodeSet(unsigned long);
    void keyCodeSet(const Scaleform::GFx::AS3::Value &, unsigned long);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject> relatedObjectGet();
    void relatedObjectGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject> &);
    void relatedObjectSet(Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *);
    void relatedObjectSet(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *);
    bool shiftKeyGet();
    void shiftKeyGet(bool &);
    void shiftKeySet(bool);
    void shiftKeySet(const Scaleform::GFx::AS3::Value &, bool);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> clone();
    void clone(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> &);
    Scaleform::GFx::ASString toString();
    void toString(Scaleform::GFx::ASString &);
    bool ShiftKey;  // 0x60
    unsigned long KeyCode;  // 0x64
protected:
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject> RelatedObj;  // 0x68
};

}  // namespace fl_events

}  // namespace Instances

namespace InstanceTraits {

namespace fl_events {

class FocusEvent : public Scaleform::GFx::AS3::InstanceTraits::fl_events::Event {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_events::FocusEvent InstanceType;
    FocusEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::FocusEvent> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_events::FocusEvent &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::FocusEvent> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_events::FocusEvent &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[10];
    static const Scaleform::GFx::AS3::TypeInfo * tit[14];
};

}  // namespace fl_events

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_events {

class FocusEvent : public Scaleform::GFx::AS3::ClassTraits::fl_events::Event {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::FocusEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::FocusEvent InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_events::FocusEvent InstanceType;
    FocusEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[4];
};

}  // namespace fl_events

}  // namespace ClassTraits

namespace Classes {

namespace fl_events {

class FocusEvent : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::FocusEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::FocusEvent ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_events::FocusEvent;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::FocusEventTI; }
    FocusEvent(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_events::FocusEvent & GetSelf();
public:
    const char * FOCUS_IN;  // 0x50
    const char * FOCUS_OUT;  // 0x58
    const char * KEY_FOCUS_CHANGE;  // 0x60
    const char * MOUSE_FOCUS_CHANGE;  // 0x68
};

}  // namespace fl_events

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
