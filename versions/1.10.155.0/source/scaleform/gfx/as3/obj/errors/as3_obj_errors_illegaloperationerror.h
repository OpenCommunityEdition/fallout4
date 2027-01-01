#pragma once
#include "scaleform/gfx/as3/obj/as3_obj_error.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; struct ClassInfo; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class Error; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Error; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { struct TypeInfo; }}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_errors {

extern const Scaleform::GFx::AS3::TypeInfo IllegalOperationErrorTI;
extern const Scaleform::GFx::AS3::ClassInfo IllegalOperationErrorCI;

}  // namespace fl_errors

namespace ClassTraits {

namespace fl_errors {

class IllegalOperationError : public Scaleform::GFx::AS3::ClassTraits::fl::Error {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Error InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::Error InstanceType;
    IllegalOperationError(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_errors

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
