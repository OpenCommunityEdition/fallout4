#include "f4_common.h"
#include <stdint.h>
#include <windows.h>

// @f4 0x142adfe50
// `dynamic initializer for 'hkContainerDebugAllocator::s_alloc''   hkcontainerallocators.cpp:28
namespace f4m_142adfe60 {
void atexit_f(void (*)());
void destroy_s_alloc();

void init_s_alloc()
{
    atexit_f(destroy_s_alloc);
}
}   // namespace f4m_142adfe60

// @f4 0x142adfe60
// `dynamic initializer for 'hkContainerHeapAllocator::s_alloc''   hkcontainerallocators.cpp:37
namespace f4m_142adfe70 {
void atexit_f(void (*)());
void destroy_s_alloc_2();

void init_s_alloc_2()
{
    atexit_f(destroy_s_alloc_2);
}
}   // namespace f4m_142adfe70

// @f4 0x142adfe70
// `dynamic initializer for 'hkContainerTempAllocator::s_alloc''   hkcontainerallocators.cpp:19
namespace f4m_142adfe80 {
void atexit_f(void (*)());
void destroy_s_alloc_3();

void init_s_alloc_3()
{
    atexit_f(destroy_s_alloc_3);
}
}   // namespace f4m_142adfe80
