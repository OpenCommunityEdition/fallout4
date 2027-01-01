#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"
#include <stdint.h>
#include <stdlib.h>

// @f4 0x1404bcc70
// TESFile::GetChunkDataStruct<BGSReverbParameters::ReverbParams>   tesfile.h:628
namespace f4m_1404bcc80 {
void TESFile_GetChunkData(void*, void*, int);

void TESFile_GetChunkDataStruct(void* apArg1, void* apArg2)
{
    TESFile_GetChunkData(apArg1, apArg2, 0xe);
}
}   // namespace f4m_1404bcc80
