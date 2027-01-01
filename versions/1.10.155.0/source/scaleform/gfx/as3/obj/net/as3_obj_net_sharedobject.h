#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.h"
#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/kernel/sf_string.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; class SharedObjectVisitor; }}
namespace Scaleform { namespace GFx { namespace AS3 { class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; template <int T> class RefCountBaseGC; template <int T> class RefCountCollector; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { struct ConstValue; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_net { class SharedObject; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_net { class SharedObject; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net { class NetConnection; class SharedObject; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_net { class SharedObject; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_net {

extern const Scaleform::GFx::AS3::TypeInfo SharedObjectTI;
extern const Scaleform::GFx::AS3::ClassInfo SharedObjectCI;

}  // namespace fl_net

namespace Instances {

namespace fl_net {

class SharedObject : public Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher {
public:
    enum MethodID {
        mid_clientGet,
        mid_clientSet,
        mid_dataGet,
        mid_defaultObjectEncodingSet,
        mid_fpsSet,
        mid_objectEncodingGet,
        mid_objectEncodingSet,
        mid_sizeGet,
        mid_clear,
        mid_close,
        mid_connect,
        mid_flush,
        mid_send,
        mid_setDirty,
        mid_setProperty,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_net::SharedObject SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_net::SharedObject ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_net::SharedObject TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_net::SharedObject;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_net::SharedObjectTI; }
protected:
    SharedObject(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    const Scaleform::String & GetName() const;
    const Scaleform::String & GetLocalPath() const;
    bool SetNameAndLocalPath(const Scaleform::GFx::ASString &, const Scaleform::GFx::ASString &);
    void SetDataObject(Scaleform::GFx::AS3::Instances::fl::Object * pobject) { DataObj.SetPtr(pobject); }
protected:
    bool FlushImpl(Scaleform::GFx::SharedObjectVisitor *);
public:
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> clientGet();
    void clientGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> &);
    void clientSet(const Scaleform::GFx::AS3::Value &);
    void clientSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> dataGet();
    void dataGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> &);
    void defaultObjectEncodingSet(unsigned long);
    void defaultObjectEncodingSet(const Scaleform::GFx::AS3::Value &, unsigned long);
    void fpsSet(double);
    void fpsSet(const Scaleform::GFx::AS3::Value &, double);
    unsigned long objectEncodingGet();
    void objectEncodingGet(unsigned long &);
    void objectEncodingSet(unsigned long);
    void objectEncodingSet(const Scaleform::GFx::AS3::Value &, unsigned long);
    unsigned long sizeGet();
    void sizeGet(unsigned long &);
    void clear();
    void clear(const Scaleform::GFx::AS3::Value &);
    void close();
    void close(const Scaleform::GFx::AS3::Value &);
    void connect(Scaleform::GFx::AS3::Instances::fl_net::NetConnection *, const Scaleform::GFx::ASString &);
    void connect(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_net::NetConnection *, const Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString flush(long);
    void flush(Scaleform::GFx::ASString &, long);
    void send(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    void setDirty(const Scaleform::GFx::ASString &);
    void setDirty(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    void setProperty(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Value &);
    void setProperty(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Value &);
protected:
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> DataObj;  // 0x58
    Scaleform::String Name;  // 0x60
    Scaleform::String LocalPath;  // 0x68
};

}  // namespace fl_net

}  // namespace Instances

namespace InstanceTraits {

namespace fl_net {

class SharedObject : public Scaleform::GFx::AS3::InstanceTraits::fl_events::EventDispatcher {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_net::SharedObject InstanceType;
    SharedObject(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_net::SharedObject> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_net::SharedObject &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_net::SharedObject &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[15];
    static const Scaleform::GFx::AS3::TypeInfo * tit[25];
    static const Scaleform::GFx::AS3::Abc::ConstValue dva[1];
};

}  // namespace fl_net

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_net {

class SharedObject : public Scaleform::GFx::AS3::ClassTraits::fl_events::EventDispatcher {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_net::SharedObject ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_net::SharedObject InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_net::SharedObject InstanceType;
    SharedObject(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[2];
    static const Scaleform::GFx::AS3::TypeInfo * tit[9];
    static const Scaleform::GFx::AS3::Abc::ConstValue dva[5];
};

}  // namespace fl_net

}  // namespace ClassTraits

namespace Classes {

namespace fl_net {

class SharedObject : public Scaleform::GFx::AS3::Class {
public:
    enum MethodID {
        mid_getLocal,
        mid_getRemote,
    };
    typedef Scaleform::GFx::AS3::Classes::fl_net::SharedObject SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_net::SharedObject ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_net::SharedObject;
    typedef Scaleform::GFx::ASStringHash<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject> > SOLookupType;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_net::SharedObjectTI; }
    SharedObject(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_net::SharedObject & GetSelf();
public:
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject> getLocal(const Scaleform::GFx::ASString &, const Scaleform::GFx::ASString &, bool);
    void getLocal(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject> &, const Scaleform::GFx::ASString &, const Scaleform::GFx::ASString &, bool);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject> getRemote(const Scaleform::GFx::ASString &, const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Value &, bool);
    void getRemote(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject> &, const Scaleform::GFx::ASString &, const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Value &, bool);
protected:
    Scaleform::GFx::ASStringHash<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject> > SharedObjects;  // 0x50
};

}  // namespace fl_net

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
