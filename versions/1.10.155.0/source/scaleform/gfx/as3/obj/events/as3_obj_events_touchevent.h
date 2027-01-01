#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_event.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Object; class VM; class Value; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; template <int T> class RefCountBaseGC; template <int T> class RefCountCollector; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events { class TouchEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events { class TouchEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class InteractiveObject; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events { class TouchEvent; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events { class TouchEvent; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_events {

extern const Scaleform::GFx::AS3::TypeInfo TouchEventTI;
extern const Scaleform::GFx::AS3::ClassInfo TouchEventCI;

}  // namespace fl_events

namespace Instances {

namespace fl_events {

class TouchEvent : public Scaleform::GFx::AS3::Instances::fl_events::Event {
public:
    enum MethodID {
        mid_altKeyGet,
        mid_altKeySet,
        mid_commandKeyGet,
        mid_commandKeySet,
        mid_controlKeyGet,
        mid_controlKeySet,
        mid_ctrlKeyGet,
        mid_ctrlKeySet,
        mid_isPrimaryTouchPointGet,
        mid_isPrimaryTouchPointSet,
        mid_isRelatedObjectInaccessibleGet,
        mid_isRelatedObjectInaccessibleSet,
        mid_localXGet,
        mid_localXSet,
        mid_localYGet,
        mid_localYSet,
        mid_pressureGet,
        mid_pressureSet,
        mid_relatedObjectGet,
        mid_relatedObjectSet,
        mid_shiftKeyGet,
        mid_shiftKeySet,
        mid_sizeXGet,
        mid_sizeXSet,
        mid_sizeYGet,
        mid_sizeYSet,
        mid_stageXGet,
        mid_stageYGet,
        mid_touchPointIDGet,
        mid_touchPointIDSet,
        mid_clone,
        mid_toString,
        mid_updateAfterEvent,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_events::TouchEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::TouchEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::TouchEvent TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_events::TouchEvent;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::TouchEventTI; }
protected:
    TouchEvent(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
    virtual Scaleform::GFx::AS3::Object * GetEventClass() const;
    virtual Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> Clone() const;
    void InitLocalCoords();
public:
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
    bool isPrimaryTouchPointGet();
    void isPrimaryTouchPointGet(bool &);
    void isPrimaryTouchPointSet(bool);
    void isPrimaryTouchPointSet(const Scaleform::GFx::AS3::Value &, bool);
    bool isRelatedObjectInaccessibleGet();
    void isRelatedObjectInaccessibleGet(bool &);
    void isRelatedObjectInaccessibleSet(bool);
    void isRelatedObjectInaccessibleSet(const Scaleform::GFx::AS3::Value &, bool);
    double localXGet();
    void localXGet(double &);
    void localXSet(double);
    void localXSet(const Scaleform::GFx::AS3::Value &, double);
    double localYGet();
    void localYGet(double &);
    void localYSet(double);
    void localYSet(const Scaleform::GFx::AS3::Value &, double);
    double pressureGet();
    void pressureGet(double &);
    void pressureSet(double);
    void pressureSet(const Scaleform::GFx::AS3::Value &, double);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject> relatedObjectGet();
    void relatedObjectGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject> &);
    void relatedObjectSet(Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *);
    void relatedObjectSet(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *);
    bool shiftKeyGet();
    void shiftKeyGet(bool &);
    void shiftKeySet(bool);
    void shiftKeySet(const Scaleform::GFx::AS3::Value &, bool);
    double sizeXGet();
    void sizeXGet(double &);
    void sizeXSet(double);
    void sizeXSet(const Scaleform::GFx::AS3::Value &, double);
    double sizeYGet();
    void sizeYGet(double &);
    void sizeYSet(double);
    void sizeYSet(const Scaleform::GFx::AS3::Value &, double);
    double stageXGet();
    void stageXGet(double &);
    double stageYGet();
    void stageYGet(double &);
    long touchPointIDGet();
    void touchPointIDGet(long &);
    void touchPointIDSet(long);
    void touchPointIDSet(const Scaleform::GFx::AS3::Value &, long);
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
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject> RelatedObj;  // 0x68
    double LocalX;  // 0x70
    double LocalY;  // 0x78
    double SizeX;  // 0x80
    double SizeY;  // 0x88
    double StageX;  // 0x90
    double StageY;  // 0x98
    double Pressure;  // 0xa0
    long TouchPointID;  // 0xa8
    bool PrimaryPoint;  // 0xac
    bool LocalInitialized;  // 0xad
};

}  // namespace fl_events

}  // namespace Instances

namespace InstanceTraits {

namespace fl_events {

class TouchEvent : public Scaleform::GFx::AS3::InstanceTraits::fl_events::Event {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_events::TouchEvent InstanceType;
    TouchEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::TouchEvent> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_events::TouchEvent &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::TouchEvent> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_events::TouchEvent &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[33];
    static const Scaleform::GFx::AS3::TypeInfo * tit[47];
};

}  // namespace fl_events

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_events {

class TouchEvent : public Scaleform::GFx::AS3::ClassTraits::fl_events::Event {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::TouchEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::TouchEvent InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_events::TouchEvent InstanceType;
    TouchEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[8];
};

}  // namespace fl_events

}  // namespace ClassTraits

namespace Classes {

namespace fl_events {

class TouchEvent : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::TouchEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::TouchEvent ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_events::TouchEvent;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::TouchEventTI; }
    TouchEvent(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_events::TouchEvent & GetSelf();
public:
    const char * TOUCH_BEGIN;  // 0x50
    const char * TOUCH_END;  // 0x58
    const char * TOUCH_MOVE;  // 0x60
    const char * TOUCH_OUT;  // 0x68
    const char * TOUCH_OVER;  // 0x70
    const char * TOUCH_ROLL_OUT;  // 0x78
    const char * TOUCH_ROLL_OVER;  // 0x80
    const char * TOUCH_TAP;  // 0x88
};

}  // namespace fl_events

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
