#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_event.h"
#include "scaleform/gfx/gfx_asstring.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class VM; class Value; struct ClassInfo; struct MemberInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx { class MouseCursorEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_gfx { class MouseCursorEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_gfx { class MouseCursorEvent; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_gfx { class MouseCursorEvent; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_gfx {

extern const Scaleform::GFx::AS3::TypeInfo MouseCursorEventTI;
extern const Scaleform::GFx::AS3::ClassInfo MouseCursorEventCI;

}  // namespace fl_gfx

namespace Instances {

namespace fl_gfx {

class MouseCursorEvent : public Scaleform::GFx::AS3::Instances::fl_events::Event {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_gfx::MouseCursorEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::MouseCursorEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_gfx::MouseCursorEvent TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_gfx::MouseCursorEvent;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_gfx::MouseCursorEventTI; }
protected:
    MouseCursorEvent(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    void SetControllerIdx(unsigned long value) { mouseIdx = value; }
    void SetCursor(const Scaleform::GFx::ASString & value) { cursor = value; }
    Scaleform::GFx::ASString cursor;  // 0x60
    unsigned long mouseIdx;  // 0x68
};

}  // namespace fl_gfx

}  // namespace Instances

namespace InstanceTraits {

namespace fl_gfx {

class MouseCursorEvent : public Scaleform::GFx::AS3::InstanceTraits::fl_events::Event {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_gfx::MouseCursorEvent InstanceType;
    MouseCursorEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_gfx::MouseCursorEvent> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_gfx::MouseCursorEvent &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_gfx::MouseCursorEvent> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_gfx::MouseCursorEvent &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::MemberInfo mi[2];
};

}  // namespace fl_gfx

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_gfx {

class MouseCursorEvent : public Scaleform::GFx::AS3::ClassTraits::fl_events::Event {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::MouseCursorEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_gfx::MouseCursorEvent InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_gfx::MouseCursorEvent InstanceType;
    MouseCursorEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[1];
};

}  // namespace fl_gfx

}  // namespace ClassTraits

namespace Classes {

namespace fl_gfx {

class MouseCursorEvent : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::MouseCursorEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::MouseCursorEvent ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_gfx::MouseCursorEvent;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_gfx::MouseCursorEventTI; }
    MouseCursorEvent(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_gfx::MouseCursorEvent & GetSelf();
public:
    const char * CURSOR_CHANGE;  // 0x50
};

}  // namespace fl_gfx

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
