#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_gestureevent.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Object; class VM; class Value; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events { class TransformGestureEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events { class TransformGestureEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events { class Event; class TransformGestureEvent; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events { class TransformGestureEvent; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_events {

extern const Scaleform::GFx::AS3::TypeInfo TransformGestureEventTI;
extern const Scaleform::GFx::AS3::ClassInfo TransformGestureEventCI;

}  // namespace fl_events

namespace Instances {

namespace fl_events {

class TransformGestureEvent : public Scaleform::GFx::AS3::Instances::fl_events::GestureEvent {
public:
    enum MethodID {
        mid_offsetXGet,
        mid_offsetXSet,
        mid_offsetYGet,
        mid_offsetYSet,
        mid_rotationGet,
        mid_rotationSet,
        mid_scaleXGet,
        mid_scaleXSet,
        mid_scaleYGet,
        mid_scaleYSet,
        mid_clone,
        mid_toString,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::TransformGestureEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::TransformGestureEvent TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_events::TransformGestureEvent;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::TransformGestureEventTI; }
protected:
    TransformGestureEvent(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
    virtual Scaleform::GFx::AS3::Object * GetEventClass() const;
    virtual Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> Clone() const;
    void InitLocalCoords();
public:
    double offsetXGet();
    void offsetXGet(double &);
    void offsetXSet(double);
    void offsetXSet(const Scaleform::GFx::AS3::Value &, double);
    double offsetYGet();
    void offsetYGet(double &);
    void offsetYSet(double);
    void offsetYSet(const Scaleform::GFx::AS3::Value &, double);
    double rotationGet();
    void rotationGet(double &);
    void rotationSet(double);
    void rotationSet(const Scaleform::GFx::AS3::Value &, double);
    double scaleXGet();
    void scaleXGet(double &);
    void scaleXSet(double);
    void scaleXSet(const Scaleform::GFx::AS3::Value &, double);
    double scaleYGet();
    void scaleYGet(double &);
    void scaleYSet(double);
    void scaleYSet(const Scaleform::GFx::AS3::Value &, double);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> clone();
    void clone(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> &);
    Scaleform::GFx::ASString toString();
    void toString(Scaleform::GFx::ASString &);
    double OffsetX;  // 0x90
    double OffsetY;  // 0x98
    double LocalOffsetX;  // 0xa0
    double LocalOffsetY;  // 0xa8
    double ScaleX;  // 0xb0
    double ScaleY;  // 0xb8
    double Rotation;  // 0xc0
    bool LocalInitialized;  // 0xc8
};

}  // namespace fl_events

}  // namespace Instances

namespace InstanceTraits {

namespace fl_events {

class TransformGestureEvent : public Scaleform::GFx::AS3::InstanceTraits::fl_events::GestureEvent {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent InstanceType;
    TransformGestureEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_events::TransformGestureEvent &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_events::TransformGestureEvent &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[12];
    static const Scaleform::GFx::AS3::TypeInfo * tit[17];
};

}  // namespace fl_events

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_events {

class TransformGestureEvent : public Scaleform::GFx::AS3::ClassTraits::fl_events::GestureEvent {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::TransformGestureEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::TransformGestureEvent InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent InstanceType;
    TransformGestureEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[4];
};

}  // namespace fl_events

}  // namespace ClassTraits

namespace Classes {

namespace fl_events {

class TransformGestureEvent : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::TransformGestureEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::TransformGestureEvent ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_events::TransformGestureEvent;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::TransformGestureEventTI; }
    TransformGestureEvent(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_events::TransformGestureEvent & GetSelf();
public:
    const char * GESTURE_PAN;  // 0x50
    const char * GESTURE_ROTATE;  // 0x58
    const char * GESTURE_SWIPE;  // 0x60
    const char * GESTURE_ZOOM;  // 0x68
};

}  // namespace fl_events

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
