#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class VM; struct ClassInfo; struct MemberInfo; struct TypeInfo; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_net { class URLLoaderDataFormat; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_net { class URLLoaderDataFormat; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_net {

extern const Scaleform::GFx::AS3::TypeInfo URLLoaderDataFormatTI;
extern const Scaleform::GFx::AS3::ClassInfo URLLoaderDataFormatCI;

}  // namespace fl_net

namespace ClassTraits {

namespace fl_net {

class URLLoaderDataFormat : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_net::URLLoaderDataFormat ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Object InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::Object InstanceType;
    URLLoaderDataFormat(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[3];
};

}  // namespace fl_net

}  // namespace ClassTraits

namespace Classes {

namespace fl_net {

class URLLoaderDataFormat : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_net::URLLoaderDataFormat SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_net::URLLoaderDataFormat ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_net::URLLoaderDataFormat;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_net::URLLoaderDataFormatTI; }
    URLLoaderDataFormat(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_net::URLLoaderDataFormat & GetSelf();
public:
    const char * BINARY;  // 0x50
    const char * TEXT;  // 0x58
    const char * VARIABLES;  // 0x60
};

}  // namespace fl_net

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
