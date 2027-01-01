#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_event.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Object; class VM; class Value; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_events { class ProgressEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events { class ProgressEvent; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events { class ProgressEvent; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_events { class ProgressEvent; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_events {

extern const Scaleform::GFx::AS3::TypeInfo ProgressEventTI;
extern const Scaleform::GFx::AS3::ClassInfo ProgressEventCI;

}  // namespace fl_events

namespace Instances {

namespace fl_events {

class ProgressEvent : public Scaleform::GFx::AS3::Instances::fl_events::Event {
public:
    enum MethodID {
        mid_bytesLoadedGet,
        mid_bytesLoadedSet,
        mid_bytesTotalGet,
        mid_bytesTotalSet,
        mid_clone,
        mid_toString,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_events::ProgressEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::ProgressEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::ProgressEvent TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_events::ProgressEvent;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::ProgressEventTI; }
protected:
    ProgressEvent(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    void SetBytesTotal(unsigned __int64 bytesTotal) { BytesTotal = bytesTotal; }
    void SetBytesLoaded(unsigned __int64 bytesLoaded) { BytesLoaded = bytesLoaded; }
    virtual Scaleform::GFx::AS3::Object * GetEventClass() const;
    virtual Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> Clone() const;
    double bytesLoadedGet();
    void bytesLoadedGet(double &);
    void bytesLoadedSet(double);
    void bytesLoadedSet(const Scaleform::GFx::AS3::Value &, double);
    double bytesTotalGet();
    void bytesTotalGet(double &);
    void bytesTotalSet(double);
    void bytesTotalSet(const Scaleform::GFx::AS3::Value &, double);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> clone();
    void clone(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> &);
    Scaleform::GFx::ASString toString();
    void toString(Scaleform::GFx::ASString &);
protected:
    unsigned __int64 BytesLoaded;  // 0x60
    unsigned __int64 BytesTotal;  // 0x68
};

}  // namespace fl_events

}  // namespace Instances

namespace InstanceTraits {

namespace fl_events {

class ProgressEvent : public Scaleform::GFx::AS3::InstanceTraits::fl_events::Event {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_events::ProgressEvent InstanceType;
    ProgressEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::ProgressEvent> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_events::ProgressEvent &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::ProgressEvent> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_events::ProgressEvent &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[6];
    static const Scaleform::GFx::AS3::TypeInfo * tit[8];
};

}  // namespace fl_events

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_events {

class ProgressEvent : public Scaleform::GFx::AS3::ClassTraits::fl_events::Event {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::ProgressEvent ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::ProgressEvent InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_events::ProgressEvent InstanceType;
    ProgressEvent(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[2];
};

}  // namespace fl_events

}  // namespace ClassTraits

namespace Classes {

namespace fl_events {

class ProgressEvent : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_events::ProgressEvent SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_events::ProgressEvent ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_events::ProgressEvent;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_events::ProgressEventTI; }
    ProgressEvent(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_events::ProgressEvent & GetSelf();
public:
    const char * PROGRESS;  // 0x50
    const char * SOCKET_DATA;  // 0x58
};

}  // namespace fl_events

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
