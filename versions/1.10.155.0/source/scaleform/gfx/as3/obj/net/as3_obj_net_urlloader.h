#pragma once
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.h"
#include "scaleform/gfx/gfx_asstring.h"

namespace Scaleform { struct ArrayDefaultPolicy; template <class T, int U, class V> class ArrayPOD; template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_net { class URLLoader; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_net { class URLLoader; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net { class URLLoader; class URLRequest; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_net { class URLLoader; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_net {

extern const Scaleform::GFx::AS3::TypeInfo URLLoaderTI;
extern const Scaleform::GFx::AS3::ClassInfo URLLoaderCI;

}  // namespace fl_net

namespace Instances {

namespace fl_net {

class URLLoader : public Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher {
public:
    enum MethodID {
        mid_addEventListener,
        mid_close,
        mid_load,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_net::URLLoader SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_net::URLLoader ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_net::URLLoader TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_net::URLLoader;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_net::URLLoaderTI; }
protected:
    URLLoader(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
public:
    void ExecuteOpenEvent();
    void ExecuteProgressEvent(unsigned long, unsigned long);
    void ExecuteCompleteEvent();
    void ExecuteErrorEvent(const char *);
    bool IsLoadingVariables() const;
    bool IsLoadingText() const;
    bool IsLoadingBinary() const;
    void SetVariablesDataString(const char *);
    void SetTextString(const char *);
    void SetBinaryData(const Scaleform::ArrayPOD<unsigned char, 2, Scaleform::ArrayDefaultPolicy> &);
    void addEventListener(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Value &, bool, long, bool);
    void addEventListener(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Value &, bool, long, bool);
    void close();
    void close(const Scaleform::GFx::AS3::Value &);
    void load(Scaleform::GFx::AS3::Instances::fl_net::URLRequest *);
    void load(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_net::URLRequest *);
    unsigned long bytesLoaded;  // 0x58
    unsigned long bytesTotal;  // 0x5c
    Scaleform::GFx::AS3::Value data;  // 0x60
    Scaleform::GFx::ASString dataFormat;  // 0x80
};

}  // namespace fl_net

}  // namespace Instances

namespace InstanceTraits {

namespace fl_net {

class URLLoader : public Scaleform::GFx::AS3::InstanceTraits::fl_events::EventDispatcher {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_net::URLLoader InstanceType;
    URLLoader(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_net::URLLoader> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_net::URLLoader &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::URLLoader> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_net::URLLoader &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::MemberInfo mi[4];
    static const Scaleform::GFx::AS3::ThunkInfo ti[3];
    static const Scaleform::GFx::AS3::TypeInfo * tit[9];
};

}  // namespace fl_net

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_net {

class URLLoader : public Scaleform::GFx::AS3::ClassTraits::fl_events::EventDispatcher {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_net::URLLoader InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_net::URLLoader InstanceType;
    URLLoader(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_net

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
