#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include <new>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140725170
// PackageEventAction::GetTopicInfo   packageeventaction.cpp:72
namespace f4m_140725180 {
extern "C" void BGSTopicSubtypeUnion_GetTopicInfo(void* param_rcx, void* param_rdx, uint32_t param_r8, void* param_r9);

void PackageEventAction_GetTopicInfo(void* param_rcx, void* param_rdx)
{
    void* stack_buffer_r9;
    BGSTopicSubtypeUnion_GetTopicInfo((uint8_t*)param_rcx + 0xC, param_rdx, 0, &stack_buffer_r9);
}
}   // namespace f4m_140725180
