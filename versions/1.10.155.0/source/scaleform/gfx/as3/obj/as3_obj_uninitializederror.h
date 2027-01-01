#pragma once
#include "scaleform/gfx/as3/obj/as3_obj_error.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class ClassCallConstruct; class VM; struct ClassInfo; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class Error; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Error; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { struct TypeInfo; }}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl {

extern const Scaleform::GFx::AS3::TypeInfo UninitializedErrorTI;
extern const Scaleform::GFx::AS3::ClassInfo UninitializedErrorCI;

}  // namespace fl

namespace ClassTraits {

namespace fl {

class UninitializedError : public Scaleform::GFx::AS3::ClassTraits::fl::Error {
public:
    typedef Scaleform::GFx::AS3::ClassCallConstruct ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Error InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::Error InstanceType;
    UninitializedError(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
