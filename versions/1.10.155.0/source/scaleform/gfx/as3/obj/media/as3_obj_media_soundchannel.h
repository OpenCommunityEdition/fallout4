#pragma once
#include "scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_media { class SoundChannel; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_media { class SoundChannel; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_media { class SoundChannel; class SoundTransform; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_media { class SoundChannel; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_media {

extern const Scaleform::GFx::AS3::TypeInfo SoundChannelTI;
extern const Scaleform::GFx::AS3::ClassInfo SoundChannelCI;

}  // namespace fl_media

namespace Instances {

namespace fl_media {

class SoundChannel : public Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher {
public:
    enum MethodID {
        mid_leftPeakGet,
        mid_positionGet,
        mid_rightPeakGet,
        mid_soundTransformGet,
        mid_soundTransformSet,
        mid_stop,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_media::SoundChannel SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_media::SoundChannel ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_media::SoundChannel TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_media::SoundChannel;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_media::SoundChannelTI; }
protected:
    SoundChannel(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    double leftPeakGet();
    void leftPeakGet(double &);
    double positionGet();
    void positionGet(double &);
    double rightPeakGet();
    void rightPeakGet(double &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform> soundTransformGet();
    void soundTransformGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform> &);
    void soundTransformSet(Scaleform::GFx::AS3::Instances::fl_media::SoundTransform *);
    void soundTransformSet(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_media::SoundTransform *);
    void stop();
    void stop(const Scaleform::GFx::AS3::Value &);
};

}  // namespace fl_media

}  // namespace Instances

namespace InstanceTraits {

namespace fl_media {

class SoundChannel : public Scaleform::GFx::AS3::InstanceTraits::fl_events::EventDispatcher {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_media::SoundChannel InstanceType;
    SoundChannel(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_media::SoundChannel> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_media::SoundChannel &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::SoundChannel> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_media::SoundChannel &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[6];
    static const Scaleform::GFx::AS3::TypeInfo * tit[7];
};

}  // namespace fl_media

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_media {

class SoundChannel : public Scaleform::GFx::AS3::ClassTraits::fl_events::EventDispatcher {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_media::SoundChannel InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_media::SoundChannel InstanceType;
    SoundChannel(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_media

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
