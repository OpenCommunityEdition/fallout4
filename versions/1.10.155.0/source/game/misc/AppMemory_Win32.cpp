#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140d0c4e0
// ScrapHeap::QMaxMemory   appmemory_win32.cpp:97
namespace f4m_140d0c4f0 {
// Returns the fixed value 0x4000000; what the value means is not known yet.
int ScrapHeap_QMaxMemory()
{
    return 0x4000000;
}
}   // namespace f4m_140d0c4f0
