#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/gfx_asstring.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class Object; class VM; class Value; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; template <int T> class RefCountBaseGC; template <int T> class RefCountCollector; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events { class Event; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events { class Event; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events { class Event; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events { class Event; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_events {

extern const Scaleform::GFx::AS3::TypeInfo EventTI;
extern const Scaleform::GFx::AS3::ClassInfo EventCI;

}  // namespace fl_events

namespace Instances {

namespace fl_events {

class Event : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    enum MethodID {
        mid_bubblesGet,
        mid_cancelableGet,
        mid_currentTargetGet,
        mid_eventPhaseGet,
        mid_targetGet,
        mid_typeGet,
        mid_clone,
        mid_formatToString,
        mid_isDefaultPrevented,
        mid_preventDefault,
        mid_stopImmediatePropagation,
        mid_stopPropagation,
        mid_toString,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_events::Event SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::Event ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::Event TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_events::Event;
protected:
    virtual const char * GetEventName() const { return "Event"; }
    virtual Scaleform::GFx::AS3::Object * GetEventClass() const;
public:
    virtual Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> Clone() const;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::EventTI; }
protected:
    Event(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
public:
    virtual ~Event();
    bool IsPropagationStopped() const { return PropagationStopped || ImmPropagationStopped; }
    bool IsImmPropagationStopped() const { return ImmPropagationStopped; }
    bool IsDefaultPrevented() const { return DefaultPrevented; }
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    bool NeedsCloning() const;
    bool bubblesGet();
    void bubblesGet(bool &);
    bool cancelableGet();
    void cancelableGet(bool &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> currentTargetGet();
    void currentTargetGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> &);
    unsigned long eventPhaseGet();
    void eventPhaseGet(unsigned long &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> targetGet();
    void targetGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> &);
    Scaleform::GFx::ASString typeGet();
    void typeGet(Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> clone();
    void clone(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> &);
    void formatToString(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    bool isDefaultPrevented();
    void isDefaultPrevented(bool &);
    void preventDefault();
    void preventDefault(const Scaleform::GFx::AS3::Value &);
    void stopImmediatePropagation();
    void stopImmediatePropagation(const Scaleform::GFx::AS3::Value &);
    void stopPropagation();
    void stopPropagation(const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::ASString toString();
    void toString(Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString Type;  // 0x40
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> CurrentTarget;  // 0x48
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> Target;  // 0x50
    unsigned int Phase;  // 0x58
    bool Bubbles : 1;  // 0x5c
    bool Cancelable : 1;  // 0x5c
    bool DefaultPrevented : 1;  // 0x5c
    bool PropagationStopped : 1;  // 0x5c
    bool ImmPropagationStopped : 1;  // 0x5c
    bool WasDispatched : 1;  // 0x5c
};

}  // namespace fl_events

}  // namespace Instances

namespace InstanceTraits {

namespace fl_events {

class Event : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_events::Event InstanceType;
    Event(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::Event> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_events::Event &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_events::Event &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[13];
    static const Scaleform::GFx::AS3::TypeInfo * tit[14];
};

}  // namespace fl_events

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_events {

class Event : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::Event ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::Event InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_events::Event InstanceType;
    Event(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[38];
};

}  // namespace fl_events

}  // namespace ClassTraits

namespace Classes {

namespace fl_events {

class Event : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::Event SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::Event ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_events::Event;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::EventTI; }
    Event(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_events::Event & GetSelf();
public:
    const char * ACTIVATE;  // 0x50
    const char * ADDED;  // 0x58
    const char * ADDED_TO_STAGE;  // 0x60
    const char * CANCEL;  // 0x68
    const char * CHANGE;  // 0x70
    const char * CLOSE;  // 0x78
    const char * CLOSING;  // 0x80
    const char * COMPLETE;  // 0x88
    const char * CONNECT;  // 0x90
    const char * DEACTIVATE;  // 0x98
    const char * DISPLAYING;  // 0xa0
    const char * ENTER_FRAME;  // 0xa8
    const char * EXITING;  // 0xb0
    const char * EXIT_FRAME;  // 0xb8
    const char * FRAME_CONSTRUCTED;  // 0xc0
    const char * FULLSCREEN;  // 0xc8
    const char * HTML_BOUNDS_CHANGE;  // 0xd0
    const char * HTML_DOM_INITIALIZE;  // 0xd8
    const char * HTML_RENDER;  // 0xe0
    const char * ID3;  // 0xe8
    const char * INIT;  // 0xf0
    const char * LOCATION_CHANGE;  // 0xf8
    const char * MOUSE_LEAVE;  // 0x100
    const char * NETWORK_CHANGE;  // 0x108
    const char * OPEN;  // 0x110
    const char * REMOVED;  // 0x118
    const char * REMOVED_FROM_STAGE;  // 0x120
    const char * RENDER;  // 0x128
    const char * RESIZE;  // 0x130
    const char * SCROLL;  // 0x138
    const char * SELECT;  // 0x140
    const char * SOUND_COMPLETE;  // 0x148
    const char * TAB_CHILDREN_CHANGE;  // 0x150
    const char * TAB_ENABLED_CHANGE;  // 0x158
    const char * TAB_INDEX_CHANGE;  // 0x160
    const char * UNLOAD;  // 0x168
    const char * USER_IDLE;  // 0x170
    const char * USER_PRESENT;  // 0x178
};

}  // namespace fl_events

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
