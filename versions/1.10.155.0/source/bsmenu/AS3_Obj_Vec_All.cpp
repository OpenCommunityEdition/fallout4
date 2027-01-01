#include "scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h"

namespace Scaleform { namespace GFx { namespace AS3 {

ArrayBase::ArrayBase(VM &arVM) : Fixed(false), VMRef(arVM) {}

ArrayBase::~ArrayBase() {}

}}}  // namespace Scaleform::GFx::AS3
