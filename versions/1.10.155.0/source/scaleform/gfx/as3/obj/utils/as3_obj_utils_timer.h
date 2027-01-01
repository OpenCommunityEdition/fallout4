#pragma once
#include "scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class IntervalTimer; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_utils { class Timer; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_utils { class Timer; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events { class TimerEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils { class Timer; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_utils { class Timer; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_utils {

extern const Scaleform::GFx::AS3::TypeInfo TimerTI;
extern const Scaleform::GFx::AS3::ClassInfo TimerCI;

}  // namespace fl_utils

namespace Instances {

namespace fl_utils {

class Timer : public Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher {
public:
    enum MethodID {
        mid_currentCountGet,
        mid_delayGet,
        mid_delaySet,
        mid_repeatCountGet,
        mid_repeatCountSet,
        mid_runningGet,
        mid_reset,
        mid_start,
        mid_stop,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_utils::Timer SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_utils::Timer ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_utils::Timer TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_utils::Timer;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_utils::TimerTI; }
protected:
    Timer(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::TimerEvent> CreateTimerEventObject(const Scaleform::GFx::ASString &);
public:
    void ExecuteEvent();
    long currentCountGet();
    void currentCountGet(long &);
    double delayGet();
    void delayGet(double &);
    void delaySet(double);
    void delaySet(const Scaleform::GFx::AS3::Value &, double);
    long repeatCountGet();
    void repeatCountGet(long &);
    void repeatCountSet(long);
    void repeatCountSet(const Scaleform::GFx::AS3::Value &, long);
    bool runningGet();
    void runningGet(bool &);
    void reset();
    void reset(const Scaleform::GFx::AS3::Value &);
    void start();
    void start(const Scaleform::GFx::AS3::Value &);
    void stop();
    void stop(const Scaleform::GFx::AS3::Value &);
    long RepeatCount;  // 0x58
    long CurrentCount;  // 0x5c
    double Delay;  // 0x60
    Scaleform::Ptr<Scaleform::GFx::AS3::IntervalTimer> pCoreTimer;  // 0x68
};

}  // namespace fl_utils

}  // namespace Instances

namespace InstanceTraits {

namespace fl_utils {

class Timer : public Scaleform::GFx::AS3::InstanceTraits::fl_events::EventDispatcher {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_utils::Timer InstanceType;
    Timer(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_utils::Timer> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_utils::Timer &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_utils::Timer> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_utils::Timer &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[9];
    static const Scaleform::GFx::AS3::TypeInfo * tit[11];
};

}  // namespace fl_utils

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_utils {

class Timer : public Scaleform::GFx::AS3::ClassTraits::fl_events::EventDispatcher {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_utils::Timer InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_utils::Timer InstanceType;
    Timer(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_utils

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
