#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x1401e1090
// Message::GetMessageA   message.cpp:19
namespace f4m_1401e10a0 {
// Returns the object itself.
void* Message_GetMessageA(void* self) { return self; }
}   // namespace f4m_1401e10a0

// @f4 0x1401e10a0
// Message::GetMessage2   message.cpp:26
namespace f4m_1401e10b0 {
void* Message_GetMessage2(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace f4m_1401e10b0
