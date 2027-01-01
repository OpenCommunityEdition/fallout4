#include "f4_common.h"
#include <string.h>
#include "BSScrapArray.h"
#include <limits.h>
#include "TESForm.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>

// @f4 0x140052970
// TESFile::GetFormVersion   tesfile.h:394
namespace f4m_140052970 {
// An object holding a 16-bit field at offset 0x2B0.
struct Object140052970 {
    uint8_t unk000[0x2B0];
    uint16_t unk2B0;

    uint16_t TESFile_GetFormVersion();
};

// Returns the 16-bit field at 0x2B0.
uint16_t Object140052970::TESFile_GetFormVersion()
{
    return unk2B0;
}
}   // namespace f4m_140052970
