#include "f4_common.h"
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSFixedString.h"

// @f4 0x1405c2730
// <lambda_7ea81543200614987cce10756ce56dcb>::operator()   tesnpc.cpp:6414
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_1405c2740 {
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern const char DAT_142cbb024[];
struct VertexBlend;
struct NoOpPreviousValueFunctor {};
extern const NiPoint3 NiPoint3_UNIT_ALL;
extern char DAT_1436e408c;
extern const char* BSFixedString_QString(const BSFixedString*);
extern void BSFixedString_ctor(BSFixedString*, const char*);
extern void BSFixedString_dtor(BSFixedString*);
extern void BSCRC32_GenerateCRC(unsigned&, uint64_t, unsigned);
extern void lambda_ded00be0_op_call(VertexBlend*, const BSFixedString&, const NiPoint3*);
extern void* AllocateDefaultAlignedBytes(size_t);

struct VertexEntry {
    BSFixedString key;
    const NiPoint3* value;
    VertexEntry* next;
};
template <class Entry> struct ScatterKernel {
    unsigned state, capacity, freeCount, freeOffset;
    Entry* sentinel;
    void* allocator;
    Entry* entries;
};
struct VertexMap {
    void* traits;
    ScatterKernel<VertexEntry> kernel;
    __forceinline bool Get(const BSFixedString& key, const NiPoint3*& value) const {
        unsigned hash;
        BSCRC32_GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pData), 0);
        VertexEntry* found = 0;
        if (kernel.entries) {
            VertexEntry* entry = kernel.entries + (hash & (kernel.capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key.pData == key.pData) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != kernel.sentinel);
            }
        }
        const bool valid = found != 0;
        if (valid)
            value = found->value;
        return valid;
    }
};
struct PositionEntry {
    BSFixedString key;
    NiPoint3 value;
    PositionEntry* next;
};
struct PositionKernel : ScatterKernel<PositionEntry> {
    void SetAt(const BSFixedString& key, const NiPoint3& position);
};
extern bool BSTScatterTableKernel_SetAt(PositionKernel*, PositionEntry*, unsigned, const BSFixedString&, const NiPoint3&, NoOpPreviousValueFunctor&);
extern void BSTScatterTableBase_Rehash(PositionKernel*);
__forceinline void PositionKernel::SetAt(const BSFixedString& key, const NiPoint3& position) {
    unsigned crc;
    BSCRC32_GenerateCRC(crc, reinterpret_cast<uint64_t>(key.pData), 0);
    const unsigned hash = crc;
    NoOpPreviousValueFunctor handler;
    while (!BSTScatterTableKernel_SetAt(this, entries, hash, key, position, handler))
        BSTScatterTableBase_Rehash(this);
}

struct PositionMap {
    void* traits;
    PositionKernel kernel;
    static void* operator new(size_t size) throw() { return AllocateDefaultAlignedBytes(size); }
    PositionMap() {
        kernel.capacity = 0;
        kernel.freeCount = 0;
        kernel.freeOffset = 0;
        kernel.sentinel = reinterpret_cast<PositionEntry*>(&DAT_1436e408c);
        kernel.entries = 0;
    }

};
struct lambda_7ea81543200614987cce10756ce56dcb {
    VertexMap*& vertices;
    VertexBlend& blend;
    NiPoint3& position;
    PositionMap*& positions;
    unsigned operator()(NiAVObject* apObj) const;
};

// src: PC_PDB_2019 0x1405c2740
unsigned lambda_7ea81543200614987cce10756ce56dcb::operator()(NiAVObject* apObj) const {
    if (apObj) {
        const char* cname = BSFixedString_QString(&apObj->m_kName);
        if (cname) {
            size_t length = strlen(cname);
            if (length > 5 && !_stricmp(cname + length - 5, DAT_142cbb024)) {
                BSFixedString name;
                BSFixedString_ctor(&name, cname);
                const NiPoint3* value;
                if (vertices->Get(name, value)) {
                    lambda_ded00be0_op_call(&blend, name, value);
                    if (position != NiPoint3_UNIT_ALL) {
                        if (!positions)
                            positions = new PositionMap;
                        positions->kernel.SetAt(name, position);
                    }
                }
                BSFixedString_dtor(&name);
            }
        }
    }
    return 0;
}
}   // namespace f4m_1405c2740
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
