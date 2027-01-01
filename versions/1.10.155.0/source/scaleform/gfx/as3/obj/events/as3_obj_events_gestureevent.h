#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_event.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Object; class VM; class Value; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events { class GestureEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events { class GestureEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events { class GestureEvent; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events { class GestureEvent; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_events {

extern const Scaleform::GFx::AS3::TypeInfo GestureEventTI;
extern const Scaleform::GFx::AS3::ClassInfo GestureEventCI;

}  // namespace fl_events

namespace Instances {

namespace fl_events {

class GestureEvent : public Scaleform::GFx::AS3::Instances::fl_events::Event {
public:
    enum PhaseType {
        Phase_Null,
        Phase_All,
        Phase_Begin,
        Phase_End,
        Phase_Update,
        Phase_Count,
    };
    enum MethodID {
        mid_altKeyGet,
        mid_altKeySet,
        mid_commandKeyGet,
        mid_commandKeySet,
        mid_controlKeyGet,
        mid_controlKeySet,
        mid_ctrlKeyGet,
        mid_ctrlKeySet,
        mid_localXGet,
        mid_localXSet,
        mid_localYGet,
        mid_localYSet,
        mid_phaseGet,
        mid_phaseSet,
        mid_shiftKeyGet,
        mid_shiftKeySet,
        mid_stageXGet,
        mid_stageYGet,
        mid_clone,
        mid_toString,
        mid_updateAfterEvent,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_events::GestureEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::GestureEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::GestureEvent TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_events::GestureEvent;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::GestureEventTI; }
protected:
    GestureEvent(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
    virtual Scaleform::GFx::AS3::Object * GetEventClass() const;
    virtual Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> Clone() const;
    void InitLocalCoords();
    bool altKeyGet();
    void altKeyGet(bool &);
    void altKeySet(bool);
    void altKeySet(const Scaleform::GFx::AS3::Value &, bool);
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
    double localXGet();
    void localXGet(double &);
    void localXSet(double);
    void localXSet(const Scaleform::GFx::AS3::Value &, double);
    double localYGet();
    void localYGet(double &);
    void localYSet(double);
    void localYSet(const Scaleform::GFx::AS3::Value &, double);
    Scaleform::GFx::ASString phaseGet();
    void phaseGet(Scaleform::GFx::ASString &);
    void phaseSet(const Scaleform::GFx::ASString &);
    void phaseSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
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
    bool AltKey;  // 0x60
    bool CtrlKey;  // 0x61
    bool ShiftKey;  // 0x62
    bool CommandKey;  // 0x63
    bool ControlKey;  // 0x64
    double LocalX;  // 0x68
    double LocalY;  // 0x70
    double StageX;  // 0x78
    double StageY;  // 0x80
    Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::PhaseType Phase;  // 0x88
    bool LocalInitialized;  // 0x8c
};

}  // namespace fl_events

}  // namespace Instances

namespace InstanceTraits {

namespace fl_events {

class GestureEvent : public Scaleform::GFx::AS3::InstanceTraits::fl_events::Event {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_events::GestureEvent InstanceType;
    GestureEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::GestureEvent> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_events::GestureEvent &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::GestureEvent> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_events::GestureEvent &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[21];
    static const Scaleform::GFx::AS3::TypeInfo * tit[29];
};

}  // namespace fl_events

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_events {

class GestureEvent : public Scaleform::GFx::AS3::ClassTraits::fl_events::Event {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::GestureEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::GestureEvent InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_events::GestureEvent InstanceType;
    GestureEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[1];
};

}  // namespace fl_events

}  // namespace ClassTraits

namespace Classes {

namespace fl_events {

class GestureEvent : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::GestureEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::GestureEvent ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_events::GestureEvent;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::GestureEventTI; }
    GestureEvent(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_events::GestureEvent & GetSelf();
public:
    const char * GESTURE_TWO_FINGER_TAP;  // 0x50
};

}  // namespace fl_events

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
