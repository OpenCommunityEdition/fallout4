#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_mouseevent.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class Object; class VM; class Value; struct ClassInfo; struct MemberInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx { class MouseEventEx; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_gfx { class MouseEventEx; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events { class Event; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_gfx { class MouseEventEx; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_gfx { class MouseEventEx; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_gfx {

extern const Scaleform::GFx::AS3::TypeInfo MouseEventExTI;
extern const Scaleform::GFx::AS3::ClassInfo MouseEventExCI;

}  // namespace fl_gfx

namespace Instances {

namespace fl_gfx {

class MouseEventEx : public Scaleform::GFx::AS3::Instances::fl_events::MouseEvent {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_gfx::MouseEventEx SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::MouseEventEx ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_gfx::MouseEventEx TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_gfx::MouseEventEx;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_gfx::MouseEventExTI; }
protected:
    MouseEventEx(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual Scaleform::GFx::AS3::Object * GetEventClass() const;
    virtual Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> Clone() const;
public:
    void SetMouseIdx(unsigned int value) { mouseIdx = value; }
    void SetButtonIdx(unsigned int value) { buttonIdx = value; }
    void SetNestingIdx(unsigned int value) { nestingIdx = value; }
    unsigned long mouseIdx;  // 0x88
    unsigned long buttonIdx;  // 0x8c
    unsigned long nestingIdx;  // 0x90
};

}  // namespace fl_gfx

}  // namespace Instances

namespace InstanceTraits {

namespace fl_gfx {

class MouseEventEx : public Scaleform::GFx::AS3::InstanceTraits::fl_events::MouseEvent {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_gfx::MouseEventEx InstanceType;
    MouseEventEx(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_gfx::MouseEventEx> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_gfx::MouseEventEx &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_gfx::MouseEventEx> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_gfx::MouseEventEx &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::MemberInfo mi[3];
};

}  // namespace fl_gfx

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_gfx {

class MouseEventEx : public Scaleform::GFx::AS3::ClassTraits::fl_events::MouseEvent {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::MouseEventEx ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_gfx::MouseEventEx InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_gfx::MouseEventEx InstanceType;
    MouseEventEx(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[3];
};

}  // namespace fl_gfx

}  // namespace ClassTraits

namespace Classes {

namespace fl_gfx {

class MouseEventEx : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::MouseEventEx SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::MouseEventEx ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_gfx::MouseEventEx;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_gfx::MouseEventExTI; }
    MouseEventEx(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_gfx::MouseEventEx & GetSelf();
public:
    const unsigned long LEFT_BUTTON;  // 0x50
    const unsigned long RIGHT_BUTTON;  // 0x54
    const unsigned long MIDDLE_BUTTON;  // 0x58
};

}  // namespace fl_gfx

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
