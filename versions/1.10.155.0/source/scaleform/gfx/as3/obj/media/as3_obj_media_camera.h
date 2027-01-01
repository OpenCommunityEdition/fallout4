#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class VM; struct ClassInfo; struct TypeInfo; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_media { class Camera; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events { class EventDispatcher; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events { class EventDispatcher; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_media { class Camera; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_media {

extern const Scaleform::GFx::AS3::TypeInfo CameraTI;
extern const Scaleform::GFx::AS3::ClassInfo CameraCI;

}  // namespace fl_media

namespace ClassTraits {

namespace fl_media {

class Camera : public Scaleform::GFx::AS3::ClassTraits::fl_events::EventDispatcher {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_media::Camera ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::EventDispatcher InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher InstanceType;
    Camera(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_media

}  // namespace ClassTraits

namespace Classes {

namespace fl_media {

class Camera : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_media::Camera SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_media::Camera ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_media::Camera;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_media::CameraTI; }
    Camera(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_media::Camera & GetSelf();
};

}  // namespace fl_media

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
