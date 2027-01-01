#pragma once
#include "scaleform/gfx/as3/obj/events/as3_obj_events_keyboardevent.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class Object; class VM; class Value; struct ClassInfo; struct MemberInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx { class KeyboardEventEx; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_gfx { class KeyboardEventEx; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events { class Event; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_gfx { class KeyboardEventEx; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_gfx { class KeyboardEventEx; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_gfx {

extern const Scaleform::GFx::AS3::TypeInfo KeyboardEventExTI;
extern const Scaleform::GFx::AS3::ClassInfo KeyboardEventExCI;

}  // namespace fl_gfx

namespace Instances {

namespace fl_gfx {

class KeyboardEventEx : public Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_gfx::KeyboardEventEx SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::KeyboardEventEx ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_gfx::KeyboardEventEx TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_gfx::KeyboardEventEx;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_gfx::KeyboardEventExTI; }
protected:
    KeyboardEventEx(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual Scaleform::GFx::AS3::Object * GetEventClass() const;
    virtual Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> Clone() const;
public:
    void SetControllerIdx(unsigned int value) { controllerIdx = value; }
    unsigned long controllerIdx;  // 0x78
};

}  // namespace fl_gfx

}  // namespace Instances

namespace InstanceTraits {

namespace fl_gfx {

class KeyboardEventEx : public Scaleform::GFx::AS3::InstanceTraits::fl_events::KeyboardEvent {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_gfx::KeyboardEventEx InstanceType;
    KeyboardEventEx(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_gfx::KeyboardEventEx> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_gfx::KeyboardEventEx &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_gfx::KeyboardEventEx> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_gfx::KeyboardEventEx &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::MemberInfo mi[1];
};

}  // namespace fl_gfx

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_gfx {

class KeyboardEventEx : public Scaleform::GFx::AS3::ClassTraits::fl_events::KeyboardEvent {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_gfx::KeyboardEventEx InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_gfx::KeyboardEventEx InstanceType;
    KeyboardEventEx(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_gfx

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
