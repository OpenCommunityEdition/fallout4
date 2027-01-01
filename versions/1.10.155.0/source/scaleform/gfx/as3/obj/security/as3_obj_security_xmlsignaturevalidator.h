#pragma once
#include "scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; struct ClassInfo; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events { class EventDispatcher; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events { class EventDispatcher; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { struct TypeInfo; }}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_security {

extern const Scaleform::GFx::AS3::TypeInfo XMLSignatureValidatorTI;
extern const Scaleform::GFx::AS3::ClassInfo XMLSignatureValidatorCI;

}  // namespace fl_security

namespace ClassTraits {

namespace fl_security {

class XMLSignatureValidator : public Scaleform::GFx::AS3::ClassTraits::fl_events::EventDispatcher {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::EventDispatcher InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher InstanceType;
    XMLSignatureValidator(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_security

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
