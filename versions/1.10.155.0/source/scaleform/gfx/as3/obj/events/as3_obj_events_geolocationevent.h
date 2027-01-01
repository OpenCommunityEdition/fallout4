#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_event.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class VM; class Value; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events { class GeolocationEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events { class GeolocationEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events { class GeolocationEvent; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events { class GeolocationEvent; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_events {

extern const Scaleform::GFx::AS3::TypeInfo GeolocationEventTI;
extern const Scaleform::GFx::AS3::ClassInfo GeolocationEventCI;

}  // namespace fl_events

namespace Instances {

namespace fl_events {

class GeolocationEvent : public Scaleform::GFx::AS3::Instances::fl_events::Event {
public:
    enum MethodID {
        mid_altitudeGet,
        mid_altitudeSet,
        mid_headingGet,
        mid_headingSet,
        mid_horizontalAccuracyGet,
        mid_horizontalAccuracySet,
        mid_latitudeGet,
        mid_latitudeSet,
        mid_longitudeGet,
        mid_longitudeSet,
        mid_speedGet,
        mid_speedSet,
        mid_timestampGet,
        mid_timestampSet,
        mid_verticalAccuracyGet,
        mid_verticalAccuracySet,
        mid_clone,
        mid_toString,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::GeolocationEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::GeolocationEvent TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_events::GeolocationEvent;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::GeolocationEventTI; }
protected:
    GeolocationEvent(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    double altitudeGet();
    void altitudeGet(double &);
    void altitudeSet(double);
    void altitudeSet(const Scaleform::GFx::AS3::Value &, double);
    double headingGet();
    void headingGet(double &);
    void headingSet(double);
    void headingSet(const Scaleform::GFx::AS3::Value &, double);
    double horizontalAccuracyGet();
    void horizontalAccuracyGet(double &);
    void horizontalAccuracySet(double);
    void horizontalAccuracySet(const Scaleform::GFx::AS3::Value &, double);
    double latitudeGet();
    void latitudeGet(double &);
    void latitudeSet(double);
    void latitudeSet(const Scaleform::GFx::AS3::Value &, double);
    double longitudeGet();
    void longitudeGet(double &);
    void longitudeSet(double);
    void longitudeSet(const Scaleform::GFx::AS3::Value &, double);
    double speedGet();
    void speedGet(double &);
    void speedSet(double);
    void speedSet(const Scaleform::GFx::AS3::Value &, double);
    double timestampGet();
    void timestampGet(double &);
    void timestampSet(double);
    void timestampSet(const Scaleform::GFx::AS3::Value &, double);
    double verticalAccuracyGet();
    void verticalAccuracyGet(double &);
    void verticalAccuracySet(double);
    void verticalAccuracySet(const Scaleform::GFx::AS3::Value &, double);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> clone();
    void clone(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> &);
    Scaleform::GFx::ASString toString();
    void toString(Scaleform::GFx::ASString &);
    double latitude;  // 0x60
    double longitude;  // 0x68
    double altitude;  // 0x70
    double hAccuracy;  // 0x78
    double vAccuracy;  // 0x80
    double speed;  // 0x88
    double heading;  // 0x90
    double timestamp;  // 0x98
};

}  // namespace fl_events

}  // namespace Instances

namespace InstanceTraits {

namespace fl_events {

class GeolocationEvent : public Scaleform::GFx::AS3::InstanceTraits::fl_events::Event {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent InstanceType;
    GeolocationEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_events::GeolocationEvent &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_events::GeolocationEvent &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[18];
    static const Scaleform::GFx::AS3::TypeInfo * tit[26];
};

}  // namespace fl_events

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_events {

class GeolocationEvent : public Scaleform::GFx::AS3::ClassTraits::fl_events::Event {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::GeolocationEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::GeolocationEvent InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent InstanceType;
    GeolocationEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[1];
};

}  // namespace fl_events

}  // namespace ClassTraits

namespace Classes {

namespace fl_events {

class GeolocationEvent : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::GeolocationEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::GeolocationEvent ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_events::GeolocationEvent;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::GeolocationEventTI; }
    GeolocationEvent(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_events::GeolocationEvent & GetSelf();
public:
    const char * UPDATE;  // 0x50
};

}  // namespace fl_events

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
