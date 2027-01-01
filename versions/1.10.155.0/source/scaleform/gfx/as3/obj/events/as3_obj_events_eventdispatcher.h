#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/kernel/sf_autoptr.h"
#include "scaleform/kernel/sf_memory.h"

namespace Scaleform { struct ArrayDefaultPolicy; template <class T, int U, class V> class ArrayLH; template <class T, int U, int V> class ArrayStaticBuff; template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; class DisplayObject; class EventId; class MovieDefImpl; }}
namespace Scaleform { namespace GFx { namespace AS3 { class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; template <int T> class RefCountBaseGC; template <int T> class RefCountCollector; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events { class EventDispatcher; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events { class EventDispatcher; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class DisplayObject; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events { class AccelerometerEvent; class Event; class EventDispatcher; class FocusEvent; class GeolocationEvent; class IOErrorEvent; class KeyboardEvent; class MouseEvent; class NetStatusEvent; class ProgressEvent; class StatusEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_gfx { class GamePadAnalogEvent; class MouseCursorEvent; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events { class EventDispatcher; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_events {

extern const Scaleform::GFx::AS3::TypeInfo EventDispatcherTI;
extern const Scaleform::GFx::AS3::ClassInfo EventDispatcherCI;

}  // namespace fl_events

namespace Instances {

namespace fl_events {

class EventDispatcher : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    enum MethodID {
        mid_addEventListener,
        mid_dispatchEvent,
        mid_hasEventListener,
        mid_removeEventListener,
        mid_willTrigger,
    };
    struct Listener {
        Listener(unsigned int priority, const Scaleform::GFx::AS3::Value & function) : Priority(priority), mFunction(function) { }
        Listener() : Priority(0) {}
        ~Listener() {}
        unsigned int Priority;  // 0x0
        Scaleform::GFx::AS3::Value mFunction;  // 0x8
    };
    struct ListenersHash : public Scaleform::GFx::ASStringHash<Scaleform::ArrayLH<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::Listener, 2, Scaleform::ArrayDefaultPolicy> *> {
        ~ListenersHash() {
            for (Iterator it = Begin(); !it.IsEnd(); ++it)
                delete it->Second;
        }

        void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **), const Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher &, bool) const;
    };
    struct EventDispatcherImpl : public Scaleform::NewOverrideBase<323> {
        EventDispatcherImpl() : Flags(0), CaptureButtonHandlersCnt(0), ButtonHandlersCnt(0) { }
        Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::ListenersHash CaptureListeners;  // 0x0
        Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::ListenersHash Listeners;  // 0x8
        unsigned short Flags;  // 0x10
        unsigned char CaptureButtonHandlersCnt;  // 0x12
        unsigned char ButtonHandlersCnt;  // 0x13
    };
    typedef Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::EventDispatcher ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::EventDispatcher TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_events::EventDispatcher;
    typedef Scaleform::ArrayLH<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::Listener, 2, Scaleform::ArrayDefaultPolicy> ListenersArray;
    typedef Scaleform::ArrayStaticBuff<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>, 32, 2> EventFlowArrayType;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::EventDispatcherTI; }
protected:
    EventDispatcher(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
public:
    virtual ~EventDispatcher();
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> CreateEventObject(const Scaleform::GFx::ASString &, bool, bool);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::ProgressEvent> CreateProgressEventObject(const Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::FocusEvent> CreateFocusEventObject(const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *, unsigned int, bool, unsigned int);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::IOErrorEvent> CreateIOErrorEventObject(const char *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::NetStatusEvent> CreateNetStatusEvent(const Scaleform::GFx::ASString &, const Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_gfx::MouseCursorEvent> CreateMouseCursorEventObject(const Scaleform::GFx::ASString &, unsigned int);
    bool Dispatch(Scaleform::GFx::AS3::Instances::fl_events::Event *, Scaleform::GFx::DisplayObject *);
    bool Dispatch(const Scaleform::GFx::EventId &, Scaleform::GFx::DisplayObject *);
    bool DispatchToTarget(const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl::Object *, bool, Scaleform::GFx::DisplayObject *);
    bool MayHaveEnterFrameHandler() const;
    bool MayHaveFrameConstructedHandler() const;
    bool MayHaveExitFrameHandler() const;
    bool HasEventHandler(const Scaleform::GFx::ASString &, bool) const;
    bool HasButtonHandlers() const;
    bool MayHaveActivateHandler() const;
    bool MayHaveDeactivateHandler() const;
    bool MayHaveRenderHandler() const;
    bool WillTrigger(const Scaleform::GFx::ASString &, bool) const;
protected:
    void RemoveListenersForMovieDef(Scaleform::GFx::MovieDefImpl *, Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::ListenersHash &);
public:
    void RemoveListenersForMovieDef(Scaleform::GFx::MovieDefImpl *);
protected:
    void DoDispatchEvent(Scaleform::GFx::AS3::Instances::fl_events::Event *, Scaleform::GFx::DisplayObject *);
    void CaptureEventFlow(Scaleform::GFx::DisplayObject *, Scaleform::ArrayStaticBuff<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>, 32, 2> &);
    bool ExecuteCapturePhase(Scaleform::GFx::AS3::Instances::fl_events::Event *, Scaleform::ArrayStaticBuff<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>, 32, 2> &);
    bool ExecuteBubblePhase(Scaleform::GFx::AS3::Instances::fl_events::Event *, Scaleform::ArrayStaticBuff<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>, 32, 2> &);
    bool DispatchSingleEvent(Scaleform::GFx::AS3::Instances::fl_events::Event *, bool);
    void OnRemoveEventListener(const Scaleform::GFx::ASString &, bool, unsigned __int64);
public:
    void addEventListener(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Value &, bool, long, bool);
    void addEventListener(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Value &, bool, long, bool);
    bool dispatchEvent(Scaleform::GFx::AS3::Instances::fl_events::Event *);
    void dispatchEvent(bool &, Scaleform::GFx::AS3::Instances::fl_events::Event *);
    bool hasEventListener(const Scaleform::GFx::ASString &);
    void hasEventListener(bool &, const Scaleform::GFx::ASString &);
    void removeEventListener(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Value &, bool);
    void removeEventListener(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Value &, bool);
    bool willTrigger(const Scaleform::GFx::ASString &);
    void willTrigger(bool &, const Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::VM & VMRef;  // 0x40
    Scaleform::AutoPtr<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::EventDispatcherImpl> pImpl;  // 0x48
};

}  // namespace fl_events

}  // namespace Instances

namespace InstanceTraits {

namespace fl_events {

class EventDispatcher : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher InstanceType;
    EventDispatcher(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_events::EventDispatcher &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_events::EventDispatcher &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[5];
    static const Scaleform::GFx::AS3::TypeInfo * tit[16];
};

}  // namespace fl_events

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_events {

class EventDispatcher : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::EventDispatcher ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::EventDispatcher InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher InstanceType;
    EventDispatcher(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_events

}  // namespace ClassTraits

namespace Classes {

namespace fl_events {

class EventDispatcher : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::EventDispatcher SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::EventDispatcher ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_events::EventDispatcher;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::EventDispatcherTI; }
    EventDispatcher(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_events::EventDispatcher & GetSelf();
public:
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    void CacheEventTraits();
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> CreateEventObject(const Scaleform::GFx::ASString &, bool, bool);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::MouseEvent> CreateMouseEventObject(const Scaleform::GFx::EventId &, const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl::Object *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent> CreateKeyboardEventObject(const Scaleform::GFx::EventId &, const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl::Object *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::ProgressEvent> CreateProgressEventObject(const Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::FocusEvent> CreateFocusEventObject(const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *, unsigned int, bool, unsigned int);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::IOErrorEvent> CreateIOErrorEventObject(const char *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent> CreateGamePadAnalogEventObject(const Scaleform::GFx::EventId &, const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl::Object *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::NetStatusEvent> CreateNetStatusEvent(const Scaleform::GFx::ASString &, const Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_gfx::MouseCursorEvent> CreateMouseCursorEventObject(const Scaleform::GFx::ASString &, unsigned int);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::StatusEvent> CreateStatusEventObject(const Scaleform::GFx::EventId &, const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl::Object *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent> CreateAccelerometerEventObject(const Scaleform::GFx::EventId &, const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl::Object *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent> CreateGeolocationEventObject(const Scaleform::GFx::EventId &, const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl::Object *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::InstanceTraits::Traits> EventTraits;  // 0x50
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::InstanceTraits::Traits> MouseEventTraits;  // 0x58
};

}  // namespace fl_events

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
