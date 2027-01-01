#include "f4_common.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x14036b950
// BSBTreeFile::PageBasics<BGSCombinedCellGeometryDB::CDXInfoKey,4096>::MoveLeft   bstbtreefile.h:324
#pragma push_macro("memmove_s")
namespace f4m_14036b960 {
extern int (__cdecl *imp_memmove_s)(void*, size_t, const void*, size_t);
#define memmove_s imp_memmove_s

struct Block_14036b960
{
    char pad[0xaa8];
    char small[1];

    void BSBTreeFile_PageBasics_MoveLeft(uint32_t to, uint32_t from, uint32_t count);
};

void Block_14036b960::BSBTreeFile_PageBasics_MoveLeft(uint32_t to, uint32_t from, uint32_t count)
{
    if (from == to) return;
    if (count == 0) return;
    uint32_t bytes = count << 4;
    uint32_t bytes8 = count * 8;
    memmove_s((char*)this + (uint64_t)to * 16, bytes, (char*)this + (uint64_t)from * 16, bytes);
    memmove_s((char*)this + 0xaa8 + (uint64_t)to * 8, bytes8, (char*)this + 0xaa8 + (uint64_t)from * 8, bytes8);
}
}   // namespace f4m_14036b960
#pragma pop_macro("memmove_s")
