#include "scaleform/gfx/as3/abc/as3_abc.h"
#include "scaleform/kernel/sf_memory.h"

namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {

MethodBodyInfo::MethodBodyInfo() : method_info_ind(-1), max_stack(-1), local_reg_count(-1), init_scope_depth(-1), max_scope_depth(-1) {}

MethodBodyInfo::~MethodBodyInfo() {}

MethodBodyInfo::ExceptionInfo::ExceptionInfo() : from(0), to(0), target(0), exc_type_ind(0), var_name_ind(0) {}

MethodBodyInfo::ExceptionInfo::ExceptionInfo(unsigned long aiValue, unsigned long aiValue2, unsigned long aiValue3, unsigned long aiValue4,
                                             unsigned long aiValue5) : from(aiValue), to(aiValue2), target(aiValue3),
                                             exc_type_ind(aiValue4), var_name_ind(aiValue5) {}

File::~File() {}

}}}}  // namespace Scaleform::GFx::AS3::Abc
