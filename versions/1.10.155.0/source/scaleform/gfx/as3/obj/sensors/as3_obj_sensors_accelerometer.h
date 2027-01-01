#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_sensors { class Accelerometer; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_sensors { class Accelerometer; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_sensors { class Accelerometer; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_sensors { class Accelerometer; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_sensors {

extern const Scaleform::GFx::AS3::TypeInfo AccelerometerTI;
extern const Scaleform::GFx::AS3::ClassInfo AccelerometerCI;

}  // namespace fl_sensors

namespace Instances {

namespace fl_sensors {

class Accelerometer : public Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher {
public:
    enum MethodID {
        mid_mutedGet,
        mid_setRequestedUpdateInterval,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_sensors::Accelerometer SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_sensors::Accelerometer ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_sensors::Accelerometer TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_sensors::Accelerometer;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_sensors::AccelerometerTI; }
protected:
    Accelerometer(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual ~Accelerometer();
    void addEventListener(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Value &, bool, long, bool);
public:
    bool mutedGet();
    void mutedGet(bool &);
    void setRequestedUpdateInterval(double);
    void setRequestedUpdateInterval(const Scaleform::GFx::AS3::Value &, double);
    static int AccelerometerIdCount;
    int AccelerometerId;  // 0x58
};

}  // namespace fl_sensors

}  // namespace Instances

namespace InstanceTraits {

namespace fl_sensors {

class Accelerometer : public Scaleform::GFx::AS3::InstanceTraits::fl_events::EventDispatcher {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_sensors::Accelerometer InstanceType;
    Accelerometer(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_sensors::Accelerometer> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_sensors::Accelerometer &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_sensors::Accelerometer> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_sensors::Accelerometer &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[2];
    static const Scaleform::GFx::AS3::TypeInfo * tit[3];
};

}  // namespace fl_sensors

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_sensors {

class Accelerometer : public Scaleform::GFx::AS3::ClassTraits::fl_events::EventDispatcher {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_sensors::Accelerometer ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_sensors::Accelerometer InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_sensors::Accelerometer InstanceType;
    Accelerometer(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[1];
    static const Scaleform::GFx::AS3::TypeInfo * tit[1];
};

}  // namespace fl_sensors

}  // namespace ClassTraits

namespace Classes {

namespace fl_sensors {

class Accelerometer : public Scaleform::GFx::AS3::Class {
public:
    enum MethodID {
        mid_isSupportedGet,
    };
    typedef Scaleform::GFx::AS3::Classes::fl_sensors::Accelerometer SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_sensors::Accelerometer ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_sensors::Accelerometer;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_sensors::AccelerometerTI; }
    Accelerometer(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_sensors::Accelerometer & GetSelf();
public:
    bool isSupportedGet();
    void isSupportedGet(bool &);
};

}  // namespace fl_sensors

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
