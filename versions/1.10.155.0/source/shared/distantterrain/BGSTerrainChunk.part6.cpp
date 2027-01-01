#include "f4_common.h"
#include <intrin.h>
#include "BSNonReentrantSpinLock.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <Windows.h>
#include <emmintrin.h>
#include <limits.h>

// @f4 0x1407b9730
// BGSTerrainChunk::OnLoadFinished   bgsterrainchunk.cpp:322
namespace f4m_1407b9740 {
extern "C" void BGSTerrainManager_SetNeedsImmediateUpdate(void* self, int* a, int* b);

struct FUN_1407b9740_Struct {
    void* unk00;
    uint8_t unk08[0x18];
    uint8_t unk20;
};

extern "C" void BGSTerrainChunk_OnLoadFinished(FUN_1407b9740_Struct* self)
{
    self->unk20 = 1;
    uint8_t* p = reinterpret_cast<uint8_t*>(self->unk00);
    int v30 = static_cast<int>(*reinterpret_cast<int16_t*>(p + 0x4A));
    int v38 = static_cast<int>(*reinterpret_cast<int16_t*>(p + 0x48));
    void* inner = *reinterpret_cast<void**>(p);
    BGSTerrainManager_SetNeedsImmediateUpdate(inner, &v38, &v30);
}
}   // namespace f4m_1407b9740
