#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_sensors { class Geolocation; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_sensors { class Geolocation; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_sensors { class Geolocation; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_sensors { class Geolocation; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace Instances {

namespace fl_sensors {

class Geolocation : public Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher {
public:
    enum MethodID {
        mid_mutedGet,
        mid_setRequestedUpdateInterval,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_sensors::Geolocation SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_sensors::Geolocation ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_sensors::Geolocation TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_sensors::Geolocation;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo();
protected:
    Geolocation(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual ~Geolocation();
    void addEventListener(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Value &, bool, long, bool);
public:
    bool mutedGet();
    void mutedGet(bool &);
    void setRequestedUpdateInterval(double);
    void setRequestedUpdateInterval(const Scaleform::GFx::AS3::Value &, double);
    static int GeolocationIdCount;
    int GeolocationId;  // 0x58
};

}  // namespace fl_sensors

}  // namespace Instances

namespace InstanceTraits {

namespace fl_sensors {

class Geolocation : public Scaleform::GFx::AS3::InstanceTraits::fl_events::EventDispatcher {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_sensors::Geolocation InstanceType;
    Geolocation(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_sensors::Geolocation> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_sensors::Geolocation &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_sensors::Geolocation> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_sensors::Geolocation &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[2];
    static const Scaleform::GFx::AS3::TypeInfo * tit[3];
};

}  // namespace fl_sensors

}  // namespace InstanceTraits

namespace Classes {

namespace fl_sensors {

class Geolocation : public Scaleform::GFx::AS3::Class {
public:
    enum MethodID {
        mid_isSupportedGet,
    };
    typedef Scaleform::GFx::AS3::Classes::fl_sensors::Geolocation SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_sensors::Geolocation ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_sensors::Geolocation;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo();
    Geolocation(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_sensors::Geolocation & GetSelf();
public:
    bool isSupportedGet();
    void isSupportedGet(bool &);
};

}  // namespace fl_sensors

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
