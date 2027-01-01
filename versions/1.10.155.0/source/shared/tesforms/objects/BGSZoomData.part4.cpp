#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <string.h>

// @f4 0x140309ec0
// TESFile::GetChunkDataStruct<BGSZoomData::Data>   tesfile.h:628
namespace f4m_140309ed0 {
void TESFile_GetChunkData_2(void*, void*, int);

void TESFile_GetChunkDataStruct(void* apArg1, void* apArg2)
{
    TESFile_GetChunkData_2(apArg1, apArg2, 0x18);
}
}   // namespace f4m_140309ed0
