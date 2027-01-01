#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_event.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class VM; class Value; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events { class AccelerometerEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events { class AccelerometerEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events { class AccelerometerEvent; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events { class AccelerometerEvent; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_events {

extern const Scaleform::GFx::AS3::TypeInfo AccelerometerEventTI;
extern const Scaleform::GFx::AS3::ClassInfo AccelerometerEventCI;

}  // namespace fl_events

namespace Instances {

namespace fl_events {

class AccelerometerEvent : public Scaleform::GFx::AS3::Instances::fl_events::Event {
public:
    enum MethodID {
        mid_accelerationXGet,
        mid_accelerationXSet,
        mid_accelerationYGet,
        mid_accelerationYSet,
        mid_accelerationZGet,
        mid_accelerationZSet,
        mid_timestampGet,
        mid_timestampSet,
        mid_clone,
        mid_toString,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::AccelerometerEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::AccelerometerEvent TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_events::AccelerometerEvent;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::AccelerometerEventTI; }
protected:
    AccelerometerEvent(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    double accelerationXGet();
    void accelerationXGet(double &);
    void accelerationXSet(double);
    void accelerationXSet(const Scaleform::GFx::AS3::Value &, double);
    double accelerationYGet();
    void accelerationYGet(double &);
    void accelerationYSet(double);
    void accelerationYSet(const Scaleform::GFx::AS3::Value &, double);
    double accelerationZGet();
    void accelerationZGet(double &);
    void accelerationZSet(double);
    void accelerationZSet(const Scaleform::GFx::AS3::Value &, double);
    double timestampGet();
    void timestampGet(double &);
    void timestampSet(double);
    void timestampSet(const Scaleform::GFx::AS3::Value &, double);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> clone();
    void clone(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> &);
    Scaleform::GFx::ASString toString();
    void toString(Scaleform::GFx::ASString &);
    double accelerationX;  // 0x60
    double accelerationY;  // 0x68
    double accelerationZ;  // 0x70
    double timestamp;  // 0x78
};

}  // namespace fl_events

}  // namespace Instances

namespace InstanceTraits {

namespace fl_events {

class AccelerometerEvent : public Scaleform::GFx::AS3::InstanceTraits::fl_events::Event {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent InstanceType;
    AccelerometerEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_events::AccelerometerEvent &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_events::AccelerometerEvent &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[10];
    static const Scaleform::GFx::AS3::TypeInfo * tit[14];
};

}  // namespace fl_events

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_events {

class AccelerometerEvent : public Scaleform::GFx::AS3::ClassTraits::fl_events::Event {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::AccelerometerEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::AccelerometerEvent InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent InstanceType;
    AccelerometerEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[1];
};

}  // namespace fl_events

}  // namespace ClassTraits

namespace Classes {

namespace fl_events {

class AccelerometerEvent : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::AccelerometerEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::AccelerometerEvent ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_events::AccelerometerEvent;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::AccelerometerEventTI; }
    AccelerometerEvent(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_events::AccelerometerEvent & GetSelf();
public:
    const char * UPDATE;  // 0x50
};

}  // namespace fl_events

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
