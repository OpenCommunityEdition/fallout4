#include "scaleform/gfx/as3/obj/errors/as3_obj_errors_eoferror.h"
#include "scaleform/gfx/as3/obj/errors/as3_obj_errors_illegaloperationerror.h"
#include "scaleform/gfx/as3/obj/errors/as3_obj_errors_invalidswferror.h"
#include "scaleform/gfx/as3/obj/errors/as3_obj_errors_ioerror.h"
#include "scaleform/gfx/as3/obj/errors/as3_obj_errors_memoryerror.h"
#include "scaleform/gfx/as3/obj/errors/as3_obj_errors_scripttimeouterror.h"
#include "scaleform/gfx/as3/obj/errors/as3_obj_errors_stackoverflowerror.h"

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_errors {

EOFError::EOFError(VM &arVM, const ClassInfo &arClassInfo) : IOError(arVM, arClassInfo) {}

IOError::IOError(VM &arVM, const ClassInfo &arClassInfo) : fl::Error(arVM, arClassInfo) {}

IllegalOperationError::IllegalOperationError(VM &arVM, const ClassInfo &arClassInfo) : fl::Error(arVM, arClassInfo) {}

InvalidSWFError::InvalidSWFError(VM &arVM, const ClassInfo &arClassInfo) : fl::Error(arVM, arClassInfo) {}

MemoryError::MemoryError(VM &arVM, const ClassInfo &arClassInfo) : fl::Error(arVM, arClassInfo) {}

ScriptTimeoutError::ScriptTimeoutError(VM &arVM, const ClassInfo &arClassInfo) : fl::Error(arVM, arClassInfo) {}

StackOverflowError::StackOverflowError(VM &arVM, const ClassInfo &arClassInfo) : fl::Error(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_errors
