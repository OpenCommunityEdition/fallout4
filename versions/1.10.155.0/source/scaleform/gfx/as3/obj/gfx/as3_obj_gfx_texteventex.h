#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_textevent.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class Object; class VM; class Value; struct ClassInfo; struct MemberInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx { class TextEventEx; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_gfx { class TextEventEx; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events { class Event; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_gfx { class TextEventEx; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_gfx { class TextEventEx; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_gfx {

extern const Scaleform::GFx::AS3::TypeInfo TextEventExTI;
extern const Scaleform::GFx::AS3::ClassInfo TextEventExCI;

}  // namespace fl_gfx

namespace Instances {

namespace fl_gfx {

class TextEventEx : public Scaleform::GFx::AS3::Instances::fl_events::TextEvent {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_gfx::TextEventEx SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::TextEventEx ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_gfx::TextEventEx TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_gfx::TextEventEx;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_gfx::TextEventExTI; }
protected:
    TextEventEx(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual Scaleform::GFx::AS3::Object * GetEventClass() const;
    virtual Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> Clone() const;
public:
    void SetControllerIdx(unsigned int value) { controllerIdx = value; }
    void SetButtonIdx(unsigned int value) { buttonIdx = value; }
    unsigned long controllerIdx;  // 0x68
    unsigned long buttonIdx;  // 0x6c
};

}  // namespace fl_gfx

}  // namespace Instances

namespace InstanceTraits {

namespace fl_gfx {

class TextEventEx : public Scaleform::GFx::AS3::InstanceTraits::fl_events::TextEvent {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_gfx::TextEventEx InstanceType;
    TextEventEx(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_gfx::TextEventEx> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_gfx::TextEventEx &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_gfx::TextEventEx> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_gfx::TextEventEx &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::MemberInfo mi[2];
};

}  // namespace fl_gfx

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_gfx {

class TextEventEx : public Scaleform::GFx::AS3::ClassTraits::fl_events::TextEvent {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::TextEventEx ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_gfx::TextEventEx InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_gfx::TextEventEx InstanceType;
    TextEventEx(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[2];
};

}  // namespace fl_gfx

}  // namespace ClassTraits

namespace Classes {

namespace fl_gfx {

class TextEventEx : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::TextEventEx SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::TextEventEx ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_gfx::TextEventEx;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_gfx::TextEventExTI; }
    TextEventEx(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_gfx::TextEventEx & GetSelf();
public:
    const char * LINK_MOUSE_OVER;  // 0x50
    const char * LINK_MOUSE_OUT;  // 0x58
};

}  // namespace fl_gfx

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
