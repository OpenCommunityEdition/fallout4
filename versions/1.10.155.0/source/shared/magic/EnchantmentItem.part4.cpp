#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "Setting.h"
#include <new>
#include "TESForm.h"
#include <intrin.h>

// @f4 0x1400742e0
// TESFile::GetChunkDataStructStream<EnchantmentItem::Data>   tesfile.h:638
namespace f4m_1400742e0 {
struct Key_1400742e0
{
    void* ptr;          // 0x00
    uint32_t count;     // 0x08
    void* data;         // 0x10
    uint16_t id;        // 0x18
};

Key_1400742e0* BSStreamer_ScrapAllocator_Allocate(Key_1400742e0* self) throw();
void BSStreamer_ScrapAllocator_Free(Key_1400742e0* self) throw();

struct Owner_1400742e0
{
    char pad00[0x2b0];
    uint16_t id;        // 0x2b0
    uint16_t pad2b2[3];
    uint32_t count;     // 0x2b8

    bool TESFile_GetChunkData(void* ptr, uint32_t count) throw();
    bool TESFile_GetChunkDataStructStream(void* out);
};

void EnchantmentItem_Data_LoadFrom(void* out, Key_1400742e0* key) throw();

bool Owner_1400742e0::TESFile_GetChunkDataStructStream(void* out)
{
    Key_1400742e0 key;
    key.count = count;
    BSStreamer_ScrapAllocator_Allocate(&key);
    key.data = key.ptr;
    key.id = id;
    bool ok = TESFile_GetChunkData(key.ptr, key.count);
    if (ok)
        EnchantmentItem_Data_LoadFrom(out, &key);
    BSStreamer_ScrapAllocator_Free(&key);
    return ok;
}
}   // namespace f4m_1400742e0
