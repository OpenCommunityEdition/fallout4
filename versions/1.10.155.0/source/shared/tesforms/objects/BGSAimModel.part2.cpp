#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include "BSSpinLock.h"
#include <new>
#include "TESForm.h"
#include <type_traits>

// @f4 0x1402e4f20
// TESFile::GetChunkDataStruct<BGSAimModel::Data>   tesfile.h:628
namespace f4m_1402e4f30 {
void TESFile_GetChunkData_2(void*, void*, int);

void TESFile_GetChunkDataStruct(void* apArg1, void* apArg2)
{
    TESFile_GetChunkData_2(apArg1, apArg2, 0x40);
}
}   // namespace f4m_1402e4f30
