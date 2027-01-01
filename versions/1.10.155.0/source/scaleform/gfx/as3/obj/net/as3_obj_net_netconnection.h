#pragma once
#include "scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_net { class NetConnection; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_net { class NetConnection; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net { class NetConnection; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_net { class NetConnection; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_net {

extern const Scaleform::GFx::AS3::TypeInfo NetConnectionTI;
extern const Scaleform::GFx::AS3::ClassInfo NetConnectionCI;

}  // namespace fl_net

namespace Instances {

namespace fl_net {

class NetConnection : public Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher {
public:
    enum MethodID {
        mid_clientGet,
        mid_clientSet,
        mid_connectedGet,
        mid_connectedProxyTypeGet,
        mid_defaultObjectEncodingSet,
        mid_objectEncodingGet,
        mid_objectEncodingSet,
        mid_proxyTypeGet,
        mid_proxyTypeSet,
        mid_uriGet,
        mid_usingTLSGet,
        mid_addHeader,
        mid_call,
        mid_close,
        mid_connect,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_net::NetConnection SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_net::NetConnection ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_net::NetConnection TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_net::NetConnection;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_net::NetConnectionTI; }
protected:
    NetConnection(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> clientGet();
    void clientGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> &);
    void clientSet(const Scaleform::GFx::AS3::Value &);
    void clientSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    bool connectedGet();
    void connectedGet(bool &);
    Scaleform::GFx::ASString connectedProxyTypeGet();
    void connectedProxyTypeGet(Scaleform::GFx::ASString &);
    void defaultObjectEncodingSet(unsigned long);
    void defaultObjectEncodingSet(const Scaleform::GFx::AS3::Value &, unsigned long);
    unsigned long objectEncodingGet();
    void objectEncodingGet(unsigned long &);
    void objectEncodingSet(unsigned long);
    void objectEncodingSet(const Scaleform::GFx::AS3::Value &, unsigned long);
    Scaleform::GFx::ASString proxyTypeGet();
    void proxyTypeGet(Scaleform::GFx::ASString &);
    void proxyTypeSet(const Scaleform::GFx::ASString &);
    void proxyTypeSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString uriGet();
    void uriGet(Scaleform::GFx::ASString &);
    bool usingTLSGet();
    void usingTLSGet(bool &);
    void addHeader(const Scaleform::GFx::ASString &, bool, const Scaleform::GFx::AS3::Value &);
    void addHeader(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &, bool, const Scaleform::GFx::AS3::Value &);
    void call(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    void close();
    void close(const Scaleform::GFx::AS3::Value &);
    void connect(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
};

}  // namespace fl_net

}  // namespace Instances

namespace InstanceTraits {

namespace fl_net {

class NetConnection : public Scaleform::GFx::AS3::InstanceTraits::fl_events::EventDispatcher {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_net::NetConnection InstanceType;
    NetConnection(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_net::NetConnection> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_net::NetConnection &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::NetConnection> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_net::NetConnection &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[15];
    static const Scaleform::GFx::AS3::TypeInfo * tit[25];
};

}  // namespace fl_net

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_net {

class NetConnection : public Scaleform::GFx::AS3::ClassTraits::fl_events::EventDispatcher {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_net::NetConnection InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_net::NetConnection InstanceType;
    NetConnection(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_net

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
