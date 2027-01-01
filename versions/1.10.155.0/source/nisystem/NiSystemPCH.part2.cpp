#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142bfdce0
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Generic_object''
namespace f4m_142bfdcf0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Generic_object;

void destroy_Generic_object()
{
    std_Error_objects_Generic_object = &DAT_142c67040;
}
}   // namespace f4m_142bfdcf0

// @f4 0x142bfdcf0
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Iostream_object''
namespace f4m_142bfdd00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Iostream_object;

void destroy_Iostream_object()
{
    std_Error_objects_Iostream_object = &DAT_142c67040;
}
}   // namespace f4m_142bfdd00

// @f4 0x142bfdd00
// `dynamic atexit destructor for 'std::_Error_objects<int>::_System_object''
namespace f4m_142bfdd10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_System_object;

void destroy_System_object()
{
    std_Error_objects_System_object = &DAT_142c67040;
}
}   // namespace f4m_142bfdd10
