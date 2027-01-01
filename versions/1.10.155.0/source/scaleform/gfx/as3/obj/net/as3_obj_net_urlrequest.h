#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_stringmanager.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/as3_obj_array.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/gfx_asstring.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; template <int T> class RefCountBaseGC; template <int T> class RefCountCollector; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_net { class URLRequest; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_net { class URLRequest; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Array; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net { class URLRequest; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_net { class URLRequest; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_net {

extern const Scaleform::GFx::AS3::TypeInfo URLRequestTI;
extern const Scaleform::GFx::AS3::ClassInfo URLRequestCI;

}  // namespace fl_net

namespace Instances {

namespace fl_net {

class URLRequest : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    enum MethodID {
        mid_authenticateGet,
        mid_authenticateSet,
        mid_cacheResponseGet,
        mid_cacheResponseSet,
        mid_contentTypeGet,
        mid_contentTypeSet,
        mid_dataGet,
        mid_dataSet,
        mid_digestGet,
        mid_digestSet,
        mid_followRedirectsGet,
        mid_followRedirectsSet,
        mid_manageCookiesGet,
        mid_manageCookiesSet,
        mid_methodGet,
        mid_methodSet,
        mid_requestHeadersGet,
        mid_requestHeadersSet,
        mid_urlGet,
        mid_urlSet,
        mid_useCacheGet,
        mid_useCacheSet,
        mid_userAgentGet,
        mid_userAgentSet,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_net::URLRequest SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_net::URLRequest ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_net::URLRequest TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_net::URLRequest;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_net::URLRequestTI; }
protected:
    URLRequest(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
public:
    const Scaleform::GFx::ASString & GetUrl() const;
    bool authenticateGet();
    void authenticateGet(bool &);
    void authenticateSet(bool);
    void authenticateSet(const Scaleform::GFx::AS3::Value &, bool);
    bool cacheResponseGet();
    void cacheResponseGet(bool &);
    void cacheResponseSet(bool);
    void cacheResponseSet(const Scaleform::GFx::AS3::Value &, bool);
    Scaleform::GFx::ASString contentTypeGet();
    void contentTypeGet(Scaleform::GFx::ASString &);
    void contentTypeSet(const Scaleform::GFx::ASString &);
    void contentTypeSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::Value dataGet();
    void dataGet(Scaleform::GFx::AS3::Value &);
    void dataSet(const Scaleform::GFx::AS3::Value &);
    void dataSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::ASString digestGet();
    void digestGet(Scaleform::GFx::ASString &);
    void digestSet(const Scaleform::GFx::ASString &);
    void digestSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    bool followRedirectsGet();
    void followRedirectsGet(bool &);
    void followRedirectsSet(bool);
    void followRedirectsSet(const Scaleform::GFx::AS3::Value &, bool);
    bool manageCookiesGet();
    void manageCookiesGet(bool &);
    void manageCookiesSet(bool);
    void manageCookiesSet(const Scaleform::GFx::AS3::Value &, bool);
    Scaleform::GFx::ASString methodGet() {
        ASString result(GetStringManager().CreateEmptyString());
        methodGet(result);
        return result;
    }

    void methodGet(Scaleform::GFx::ASString &);
    void methodSet(const Scaleform::GFx::ASString &);
    void methodSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> requestHeadersGet();
    void requestHeadersGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> &);
    void requestHeadersSet(Scaleform::GFx::AS3::Instances::fl::Array *);
    void requestHeadersSet(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl::Array *);
    Scaleform::GFx::ASString urlGet() {
        ASString result(GetStringManager().CreateEmptyString());
        urlGet(result);
        return result;
    }

    void urlGet(Scaleform::GFx::ASString &);
    void urlSet(const Scaleform::GFx::ASString &);
    void urlSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    bool useCacheGet();
    void useCacheGet(bool &);
    void useCacheSet(bool);
    void useCacheSet(const Scaleform::GFx::AS3::Value &, bool);
    Scaleform::GFx::ASString userAgentGet();
    void userAgentGet(Scaleform::GFx::ASString &);
    void userAgentSet(const Scaleform::GFx::ASString &);
    void userAgentSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
protected:
    Scaleform::GFx::ASString Url;  // 0x40
    Scaleform::GFx::AS3::Value DataObj;  // 0x48
    Scaleform::GFx::ASString Method;  // 0x68
    Scaleform::GFx::ASString ContentType;  // 0x70
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> Headers;  // 0x78
};

}  // namespace fl_net

}  // namespace Instances

namespace InstanceTraits {

namespace fl_net {

class URLRequest : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_net::URLRequest InstanceType;
    URLRequest(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_net::URLRequest> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_net::URLRequest &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::URLRequest> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_net::URLRequest &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[24];
    static const Scaleform::GFx::AS3::TypeInfo * tit[36];
};

}  // namespace fl_net

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_net {

class URLRequest : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_net::URLRequest InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_net::URLRequest InstanceType;
    URLRequest(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_net

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
