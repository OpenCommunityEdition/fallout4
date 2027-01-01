#include "scaleform/gfx/as3/abc/as3_abc.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_memory.h"

namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {

bool IsValidValueKind(unsigned char vk) {
    switch (vk) {
    case 0:
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 8:
    case 10:
    case 11:
    case 12:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
        return true;
    default:
        return false;
    }
}

MethodBodyInfo::MethodBodyInfo() : method_info_ind(-1), max_stack(-1), local_reg_count(-1), init_scope_depth(-1), max_scope_depth(-1) {}

MethodBodyInfo::~MethodBodyInfo() {}

MethodBodyInfo::ExceptionInfo::ExceptionInfo() : from(0), to(0), target(0), exc_type_ind(0), var_name_ind(0) {}

MethodBodyInfo::ExceptionInfo::ExceptionInfo(unsigned long aiValue, unsigned long aiValue2, unsigned long aiValue3, unsigned long aiValue4,
                                             unsigned long aiValue5) : from(aiValue), to(aiValue2), target(aiValue3),
                                             exc_type_ind(aiValue4), var_name_ind(aiValue5) {}

}}}}  // namespace Scaleform::GFx::AS3::Abc

bool Scaleform::GFx::AS3::Abc::MethodBodyInfo::Exception::FindExceptionInfo(unsigned __int64 offset, unsigned __int64 &handler_num) const {
    unsigned __int64 size = info.GetSize();
    for (; handler_num < size; ++handler_num) {
        if (offset >= info.GetDataPtr()[handler_num].GetFrom() && offset <= info.GetDataPtr()[handler_num].GetTo())
            return true;
    }
    return false;
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {

File::~File() {}

}}}}  // namespace Scaleform::GFx::AS3::Abc
