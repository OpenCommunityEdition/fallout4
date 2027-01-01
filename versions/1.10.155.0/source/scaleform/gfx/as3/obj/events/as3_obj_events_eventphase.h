#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class VM; struct ClassInfo; struct MemberInfo; struct TypeInfo; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events { class EventPhase; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events { class EventPhase; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_events {

extern const Scaleform::GFx::AS3::TypeInfo EventPhaseTI;
extern const Scaleform::GFx::AS3::ClassInfo EventPhaseCI;

}  // namespace fl_events

namespace ClassTraits {

namespace fl_events {

class EventPhase : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::EventPhase ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Object InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::Object InstanceType;
    EventPhase(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[3];
};

}  // namespace fl_events

}  // namespace ClassTraits

namespace Classes {

namespace fl_events {

class EventPhase : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::EventPhase SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::EventPhase ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_events::EventPhase;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::EventPhaseTI; }
    EventPhase(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_events::EventPhase & GetSelf();
public:
    const unsigned long AT_TARGET;  // 0x50
    const unsigned long BUBBLING_PHASE;  // 0x54
    const unsigned long CAPTURING_PHASE;  // 0x58
};

}  // namespace fl_events

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
