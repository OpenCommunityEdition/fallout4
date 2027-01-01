#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_gestureevent.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Object; class VM; class Value; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events { class PressAndTapGestureEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events { class PressAndTapGestureEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events { class Event; class PressAndTapGestureEvent; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events { class PressAndTapGestureEvent; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_events {

extern const Scaleform::GFx::AS3::TypeInfo PressAndTapGestureEventTI;
extern const Scaleform::GFx::AS3::ClassInfo PressAndTapGestureEventCI;

}  // namespace fl_events

namespace Instances {

namespace fl_events {

class PressAndTapGestureEvent : public Scaleform::GFx::AS3::Instances::fl_events::GestureEvent {
public:
    enum MethodID {
        mid_tapLocalXGet,
        mid_tapLocalXSet,
        mid_tapLocalYGet,
        mid_tapLocalYSet,
        mid_tapStageXGet,
        mid_tapStageYGet,
        mid_clone,
        mid_toString,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_events::PressAndTapGestureEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::PressAndTapGestureEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::PressAndTapGestureEvent TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_events::PressAndTapGestureEvent;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::PressAndTapGestureEventTI; }
protected:
    PressAndTapGestureEvent(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
    virtual Scaleform::GFx::AS3::Object * GetEventClass() const;
    virtual Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> Clone() const;
    void InitLocalCoords();
public:
    double tapLocalXGet();
    void tapLocalXGet(double &);
    void tapLocalXSet(double);
    void tapLocalXSet(const Scaleform::GFx::AS3::Value &, double);
    double tapLocalYGet();
    void tapLocalYGet(double &);
    void tapLocalYSet(double);
    void tapLocalYSet(const Scaleform::GFx::AS3::Value &, double);
    double tapStageXGet();
    void tapStageXGet(double &);
    double tapStageYGet();
    void tapStageYGet(double &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> clone();
    void clone(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> &);
    Scaleform::GFx::ASString toString();
    void toString(Scaleform::GFx::ASString &);
    double TapLocalX;  // 0x90
    double TapLocalY;  // 0x98
    double TapStageX;  // 0xa0
    double TapStageY;  // 0xa8
    bool LocalInitialized;  // 0xb0
    bool TapStageSet;  // 0xb1
};

}  // namespace fl_events

}  // namespace Instances

namespace InstanceTraits {

namespace fl_events {

class PressAndTapGestureEvent : public Scaleform::GFx::AS3::InstanceTraits::fl_events::GestureEvent {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_events::PressAndTapGestureEvent InstanceType;
    PressAndTapGestureEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::PressAndTapGestureEvent> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_events::PressAndTapGestureEvent &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::PressAndTapGestureEvent> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_events::PressAndTapGestureEvent &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[8];
    static const Scaleform::GFx::AS3::TypeInfo * tit[10];
};

}  // namespace fl_events

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_events {

class PressAndTapGestureEvent : public Scaleform::GFx::AS3::ClassTraits::fl_events::GestureEvent {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::PressAndTapGestureEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::PressAndTapGestureEvent InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_events::PressAndTapGestureEvent InstanceType;
    PressAndTapGestureEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[1];
};

}  // namespace fl_events

}  // namespace ClassTraits

namespace Classes {

namespace fl_events {

class PressAndTapGestureEvent : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::PressAndTapGestureEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::PressAndTapGestureEvent ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_events::PressAndTapGestureEvent;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::PressAndTapGestureEventTI; }
    PressAndTapGestureEvent(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_events::PressAndTapGestureEvent & GetSelf();
public:
    const char * GESTURE_PRESS_AND_TAP;  // 0x50
};

}  // namespace fl_events

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
