#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_event.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Object; class VM; class Value; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; template <int T> class RefCountBaseGC; template <int T> class RefCountCollector; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events { class MouseEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events { class MouseEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class InteractiveObject; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events { class MouseEvent; }}}}}
namespace Scaleform { namespace Render { template <class T> class Point; }}

// windows.h
#undef CONTEXT_MENU
#undef DOUBLE_CLICK

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events { class MouseEvent; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_events {

extern const Scaleform::GFx::AS3::TypeInfo MouseEventTI;
extern const Scaleform::GFx::AS3::ClassInfo MouseEventCI;

}  // namespace fl_events

namespace Instances {

namespace fl_events {

class MouseEvent : public Scaleform::GFx::AS3::Instances::fl_events::Event {
public:
    enum MethodID {
        mid_altKeyGet,
        mid_altKeySet,
        mid_buttonDownGet,
        mid_buttonDownSet,
        mid_clickCountGet,
        mid_commandKeyGet,
        mid_commandKeySet,
        mid_controlKeyGet,
        mid_controlKeySet,
        mid_ctrlKeyGet,
        mid_ctrlKeySet,
        mid_deltaGet,
        mid_deltaSet,
        mid_localXGet,
        mid_localXSet,
        mid_localYGet,
        mid_localYSet,
        mid_relatedObjectGet,
        mid_relatedObjectSet,
        mid_shiftKeyGet,
        mid_shiftKeySet,
        mid_stageXGet,
        mid_stageYGet,
        mid_clone,
        mid_toString,
        mid_updateAfterEvent,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_events::MouseEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::MouseEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::MouseEvent TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_events::MouseEvent;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::MouseEventTI; }
protected:
    MouseEvent(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
    virtual Scaleform::GFx::AS3::Object * GetEventClass() const;
    virtual Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> Clone() const;
public:
    void SetStageCoords(const Scaleform::Render::Point<float> &);
    bool altKeyGet();
    void altKeyGet(bool &);
    void altKeySet(bool);
    void altKeySet(const Scaleform::GFx::AS3::Value &, bool);
    bool buttonDownGet();
    void buttonDownGet(bool &);
    void buttonDownSet(bool);
    void buttonDownSet(const Scaleform::GFx::AS3::Value &, bool);
    long clickCountGet();
    void clickCountGet(long &);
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
    long deltaGet();
    void deltaGet(long &);
    void deltaSet(long);
    void deltaSet(const Scaleform::GFx::AS3::Value &, long);
    double localXGet();
    void localXGet(double &);
    void localXSet(double);
    void localXSet(const Scaleform::GFx::AS3::Value &, double);
    double localYGet();
    void localYGet(double &);
    void localYSet(double);
    void localYSet(const Scaleform::GFx::AS3::Value &, double);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject> relatedObjectGet();
    void relatedObjectGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject> &);
    void relatedObjectSet(Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *);
    void relatedObjectSet(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *);
    bool shiftKeyGet();
    void shiftKeyGet(bool &);
    void shiftKeySet(bool);
    void shiftKeySet(const Scaleform::GFx::AS3::Value &, bool);
    double stageXGet();
    void stageXGet(double &);
    double stageYGet();
    void stageYGet(double &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> clone();
    void clone(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> &);
    Scaleform::GFx::ASString toString();
    void toString(Scaleform::GFx::ASString &);
    void updateAfterEvent();
    void updateAfterEvent(const Scaleform::GFx::AS3::Value &);
    int Delta;  // 0x60
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject> RelatedObj;  // 0x68
    double LocalX;  // 0x70
    double LocalY;  // 0x78
    unsigned int ButtonsMask;  // 0x80
    bool AltKey;  // 0x84
    bool CtrlKey;  // 0x85
    bool ShiftKey;  // 0x86
};

}  // namespace fl_events

}  // namespace Instances

namespace InstanceTraits {

namespace fl_events {

class MouseEvent : public Scaleform::GFx::AS3::InstanceTraits::fl_events::Event {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_events::MouseEvent InstanceType;
    MouseEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::MouseEvent> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_events::MouseEvent &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::MouseEvent> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_events::MouseEvent &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[26];
    static const Scaleform::GFx::AS3::TypeInfo * tit[36];
};

}  // namespace fl_events

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_events {

class MouseEvent : public Scaleform::GFx::AS3::ClassTraits::fl_events::Event {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::MouseEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::MouseEvent InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_events::MouseEvent InstanceType;
    MouseEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[17];
};

}  // namespace fl_events

}  // namespace ClassTraits

namespace Classes {

namespace fl_events {

class MouseEvent : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::MouseEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::MouseEvent ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_events::MouseEvent;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::MouseEventTI; }
    MouseEvent(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_events::MouseEvent & GetSelf();
public:
    const char * CLICK;  // 0x50
    const char * CONTEXT_MENU;  // 0x58
    const char * DOUBLE_CLICK;  // 0x60
    const char * MIDDLE_CLICK;  // 0x68
    const char * MIDDLE_MOUSE_DOWN;  // 0x70
    const char * MIDDLE_MOUSE_UP;  // 0x78
    const char * MOUSE_DOWN;  // 0x80
    const char * MOUSE_MOVE;  // 0x88
    const char * MOUSE_OUT;  // 0x90
    const char * MOUSE_OVER;  // 0x98
    const char * MOUSE_UP;  // 0xa0
    const char * MOUSE_WHEEL;  // 0xa8
    const char * RIGHT_CLICK;  // 0xb0
    const char * RIGHT_MOUSE_DOWN;  // 0xb8
    const char * RIGHT_MOUSE_UP;  // 0xc0
    const char * ROLL_OUT;  // 0xc8
    const char * ROLL_OVER;  // 0xd0
};

}  // namespace fl_events

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
