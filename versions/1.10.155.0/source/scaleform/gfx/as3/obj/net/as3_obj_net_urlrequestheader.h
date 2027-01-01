#pragma once
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/gfx_asstring.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct MemberInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_net { class URLRequestHeader; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_net { class URLRequestHeader; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net { class URLRequestHeader; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_net { class URLRequestHeader; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_net {

extern const Scaleform::GFx::AS3::TypeInfo URLRequestHeaderTI;
extern const Scaleform::GFx::AS3::ClassInfo URLRequestHeaderCI;

}  // namespace fl_net

namespace Instances {

namespace fl_net {

class URLRequestHeader : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_net::URLRequestHeader SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_net::URLRequestHeader ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_net::URLRequestHeader TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_net::URLRequestHeader;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_net::URLRequestHeaderTI; }
protected:
    URLRequestHeader(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
public:
    Scaleform::GFx::ASString name;  // 0x40
    Scaleform::GFx::ASString value;  // 0x48
};

}  // namespace fl_net

}  // namespace Instances

namespace InstanceTraits {

namespace fl_net {

class URLRequestHeader : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_net::URLRequestHeader InstanceType;
    URLRequestHeader(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_net::URLRequestHeader> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_net::URLRequestHeader &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::URLRequestHeader> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_net::URLRequestHeader &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::MemberInfo mi[2];
};

}  // namespace fl_net

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_net {

class URLRequestHeader : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_net::URLRequestHeader InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_net::URLRequestHeader InstanceType;
    URLRequestHeader(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_net

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
