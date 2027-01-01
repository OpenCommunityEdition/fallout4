#include "f4_common.h"
#include <new>
#include <assert.h>
#include <intrin.h>
#include <type_traits>
#include <stdint.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "Setting.h"

// @f4 0x142c045e0
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Iostream_object''
namespace f4m_142c045a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Iostream_object;

void destroy_Iostream_object()
{
    std_Error_objects_Iostream_object = &DAT_142c67040;
}
}   // namespace f4m_142c045a0
