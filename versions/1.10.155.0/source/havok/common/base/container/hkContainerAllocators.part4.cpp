#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x142bfc040
// `dynamic atexit destructor for 'hkContainerDebugAllocator::s_alloc''
namespace f4m_142bfc050 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char hkContainerDebugAllocator_s_alloc;
void hkMemoryAllocator_dtor(void *object);

void destroy_s_alloc() { hkMemoryAllocator_dtor(&hkContainerDebugAllocator_s_alloc); }
}   // namespace f4m_142bfc050

// @f4 0x142bfc050
// `dynamic atexit destructor for 'hkContainerHeapAllocator::s_alloc''
namespace f4m_142bfc060 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char hkContainerHeapAllocator_s_alloc;
void hkMemoryAllocator_dtor(void *object);

void destroy_s_alloc_2() { hkMemoryAllocator_dtor(&hkContainerHeapAllocator_s_alloc); }
}   // namespace f4m_142bfc060

// @f4 0x142bfc060
// `dynamic atexit destructor for 'hkContainerTempAllocator::s_alloc''
namespace f4m_142bfc070 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char hkContainerTempAllocator_s_alloc;
void hkMemoryAllocator_dtor(void *object);

void destroy_s_alloc_3() { hkMemoryAllocator_dtor(&hkContainerTempAllocator_s_alloc); }
}   // namespace f4m_142bfc070
