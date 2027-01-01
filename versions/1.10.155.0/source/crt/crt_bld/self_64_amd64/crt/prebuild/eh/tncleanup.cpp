#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x142936e74
// __clean_type_info_names   tncleanup.cpp:49
namespace f4m_142936e84 {
extern "C" void __clean_type_info_names_internal(void* apRoot);
extern char type_info_root_node;

void clean_type_info_names()
{
    __clean_type_info_names_internal(&type_info_root_node);
}
}   // namespace f4m_142936e84
