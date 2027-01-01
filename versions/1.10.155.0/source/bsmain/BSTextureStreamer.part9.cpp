#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include <string.h>
#include <stdlib.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <type_traits>
#include "NiRefObject.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <stddef.h>
#include "BSFixedString.h"
#include <atomic>
#include <windows.h>
#include "BSTEventSink.h"
#include <Windows.h>
#include "BSSpinLock.h"
#include "BSReadWriteLock.h"
#include "NiPointer_NiTexture.h"
#include <memory>
#include <math.h>
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x141cb6830
// BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>,BSResource::ID,4096>::GetAt   bstbtreefile.h:1798
namespace f4m_141cb6840 {
void BSTextureStreamer_NativeDesc_op_assign(void* target, void* entry);

struct Entry_141cb6840 {
    char bytes[0x80];
};

struct Table_141cb6840 {
    Entry_141cb6840 entries[0x1f];  // 000
    char unkf80[0x7c];
    unsigned int count;              // ffc (the high bit is a flag)
};

// src: reasoned; when the index is in range, hands that entry to BSTextureStreamer_NativeDesc_op_assign; returns whether it was. Name unknown.
bool BSBTreeFile_PGFSEDL_GetAt(Table_141cb6840* table, unsigned int index, void* target)
{
    bool valid = index < (table->count & 0x7fffffff);
    if (valid) {
        BSTextureStreamer_NativeDesc_op_assign(target, &table->entries[index]);
    }
    return valid;
}
}   // namespace f4m_141cb6840

// @f4 0x141cbaf10
// BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>,BSResource::ID,4096>::TryReplaceAt   bstbtreefile.h:1823
namespace f4m_141cbaf20 {
struct Slot_141cbaf20
{
    char data[128];
};

void BSTextureStreamer_NativeDesc_op_assign(void* dst, void* src);

bool BSBTreeFile_PGFSEDL_TryReplaceAt(Slot_141cbaf20* slots, void* first, uint32_t index, void* second)
{
    Slot_141cbaf20* slot = slots + index;
    BSTextureStreamer_NativeDesc_op_assign(second, slot);
    BSTextureStreamer_NativeDesc_op_assign(slot, first);
    return true;
}
}   // namespace f4m_141cbaf20
