#include "f4_common.h"
#include <math.h>
#include <new>
#include <stdint.h>
#include <type_traits>

// @f4 0x1424733c0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::GlyphParamHash,Scaleform::Render::GlyphNode *,Scaleform::Render::GlyphParamHash>,Scaleform::HashNode<Scaleform::Render::GlyphParamHash,Sca   sf_hash.h:467
namespace f4m_1424733d0 {
struct Object;
struct Type1_0;

struct Object
{
	Type1_0* p0;
	unsigned __int64 u8;
};

struct Type1_0
{
	unsigned __int64 u0;
};



unsigned __int64 HashSetBase_ConstIterator_op_arrow(Object* apThis)
{

	return ((apThis->u8 + 1) << 5) + apThis->p0->u0;
}
}   // namespace f4m_1424733d0

// @f4 0x1424733e0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::GlyphParamHash,Scaleform::Render::GlyphNode *,Scaleform::Render::GlyphParamHash>,Scaleform::HashNode<Scaleform::Render::GlyphParamHash,Sca   sf_hash.h:473
namespace f4m_1424733f0 {
// src: PC_PDB_2019 0x1424733f0

struct GlyphNodeEntry {
    int64_t hashKey;       // +0x00
    uint64_t reserved08;   // +0x08
    uint64_t reserved10;   // +0x10
    uint64_t reserved18;   // +0x18
};

struct GlyphHashSetTable {
    uint64_t reserved00;          // +0x00
    size_t count;                 // +0x08
    GlyphNodeEntry entries[1];    // +0x10
};

struct GlyphHashSet {
    GlyphHashSetTable* table;     // +0x00
};

struct GlyphHashSetConstIterator {
    GlyphHashSet* set;            // +0x00
    size_t index;                 // +0x08
};

void HashSetBase_ConstIterator_op_increment(GlyphHashSetConstIterator* it)
{
    GlyphHashSet* p1 = it->set;
    GlyphHashSet* p2 = it->set;
    if ((int64_t)it->index > (int64_t)p1->table->count)
        return;
    ++it->index;
    if (it->index > p2->table->count)
        return;
    do {
        if (p1->table->entries[it->index].hashKey != -2)
            return;
        ++it->index;
    } while (it->index <= p2->table->count);
}
}   // namespace f4m_1424733f0
