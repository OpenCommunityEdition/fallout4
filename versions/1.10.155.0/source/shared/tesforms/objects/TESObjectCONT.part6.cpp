#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "TESObjectREFR.h"
#include "Setting.h"
#include <string.h>
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "IKeywordFormBase.h"
#include "NiPoint3.h"

// @f4 0x14033a860
// TESFile::GetChunkFormID<BGSListForm>   tesfile.h:600
namespace f4m_14033a870 {
bool TESFile_GetChunkData(void* source, uint32_t* out, uint32_t size);

bool TESFile_GetChunkFormID(void* source, uint64_t* out)
{
    uint32_t value = 0;
    bool ok = TESFile_GetChunkData(source, &value, 4);
    if (ok)
        *out = value;
    return ok;
}
}   // namespace f4m_14033a870
