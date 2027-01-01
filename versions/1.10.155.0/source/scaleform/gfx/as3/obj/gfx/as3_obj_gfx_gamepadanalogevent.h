#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_event.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Object; class VM; class Value; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx { class GamePadAnalogEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_gfx { class GamePadAnalogEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_gfx { class GamePadAnalogEvent; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_gfx { class GamePadAnalogEvent; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_gfx {

extern const Scaleform::GFx::AS3::TypeInfo GamePadAnalogEventTI;
extern const Scaleform::GFx::AS3::ClassInfo GamePadAnalogEventCI;

}  // namespace fl_gfx

namespace Instances {

namespace fl_gfx {

class GamePadAnalogEvent : public Scaleform::GFx::AS3::Instances::fl_events::Event {
public:
    enum MethodID {
        mid_codeGet,
        mid_codeSet,
        mid_controllerIdxGet,
        mid_controllerIdxSet,
        mid_xvalueGet,
        mid_xvalueSet,
        mid_yvalueGet,
        mid_yvalueSet,
        mid_clone,
        mid_toString,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::GamePadAnalogEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_gfx::GamePadAnalogEvent TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_gfx::GamePadAnalogEvent;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_gfx::GamePadAnalogEventTI; }
protected:
    GamePadAnalogEvent(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
    virtual Scaleform::GFx::AS3::Object * GetEventClass() const;
    virtual Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> Clone() const;
public:
    unsigned long codeGet();
    void codeGet(unsigned long &);
    void codeSet(unsigned long);
    void codeSet(const Scaleform::GFx::AS3::Value &, unsigned long);
    unsigned long controllerIdxGet();
    void controllerIdxGet(unsigned long &);
    void controllerIdxSet(unsigned long);
    void controllerIdxSet(const Scaleform::GFx::AS3::Value &, unsigned long);
    double xvalueGet();
    void xvalueGet(double &);
    void xvalueSet(double);
    void xvalueSet(const Scaleform::GFx::AS3::Value &, double);
    double yvalueGet();
    void yvalueGet(double &);
    void yvalueSet(double);
    void yvalueSet(const Scaleform::GFx::AS3::Value &, double);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> clone();
    void clone(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> &);
    Scaleform::GFx::ASString toString();
    void toString(Scaleform::GFx::ASString &);
    unsigned long Code;  // 0x60
    unsigned long ControllerIdx;  // 0x64
    double XValue;  // 0x68
    double YValue;  // 0x70
};

}  // namespace fl_gfx

}  // namespace Instances

namespace InstanceTraits {

namespace fl_gfx {

class GamePadAnalogEvent : public Scaleform::GFx::AS3::InstanceTraits::fl_events::Event {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent InstanceType;
    GamePadAnalogEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_gfx::GamePadAnalogEvent &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_gfx::GamePadAnalogEvent &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[10];
    static const Scaleform::GFx::AS3::TypeInfo * tit[14];
};

}  // namespace fl_gfx

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_gfx {

class GamePadAnalogEvent : public Scaleform::GFx::AS3::ClassTraits::fl_events::Event {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::GamePadAnalogEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_gfx::GamePadAnalogEvent InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent InstanceType;
    GamePadAnalogEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[1];
};

}  // namespace fl_gfx

}  // namespace ClassTraits

namespace Classes {

namespace fl_gfx {

class GamePadAnalogEvent : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::GamePadAnalogEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::GamePadAnalogEvent ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_gfx::GamePadAnalogEvent;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_gfx::GamePadAnalogEventTI; }
    GamePadAnalogEvent(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_gfx::GamePadAnalogEvent & GetSelf();
public:
    const char * CHANGE;  // 0x50
};

}  // namespace fl_gfx

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
