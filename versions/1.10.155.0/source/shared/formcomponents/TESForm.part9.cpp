#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include "TESForm.h"
#include <stdlib.h>
#include "BSFixedString.h"
#include <windows.h>
#include <stddef.h>
#include <intrin.h>

// @f4 0x1401581b0
// TESDataHandler::GetActiveFile   tesdatahandler.h:545
namespace f4m_1401581c0 {
struct Obj {
    char m_pad_0x0[0xfa8];
    void* m_value;
};

void* TESDataHandler_GetActiveFile(Obj* self) { return self->m_value; }
}   // namespace f4m_1401581c0
