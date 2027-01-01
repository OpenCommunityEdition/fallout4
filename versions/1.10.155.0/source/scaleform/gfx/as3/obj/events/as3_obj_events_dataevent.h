#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_textevent.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class VM; struct ClassInfo; struct MemberInfo; struct TypeInfo; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events { class DataEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events { class TextEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events { class TextEvent; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events { class DataEvent; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_events {

extern const Scaleform::GFx::AS3::TypeInfo DataEventTI;
extern const Scaleform::GFx::AS3::ClassInfo DataEventCI;

}  // namespace fl_events

namespace ClassTraits {

namespace fl_events {

class DataEvent : public Scaleform::GFx::AS3::ClassTraits::fl_events::TextEvent {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::DataEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::TextEvent InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_events::TextEvent InstanceType;
    DataEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[2];
};

}  // namespace fl_events

}  // namespace ClassTraits

namespace Classes {

namespace fl_events {

class DataEvent : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::DataEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::DataEvent ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_events::DataEvent;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::DataEventTI; }
    DataEvent(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_events::DataEvent & GetSelf();
public:
    const char * DATA;  // 0x50
    const char * UPLOAD_COMPLETE_DATA;  // 0x58
};

}  // namespace fl_events

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
