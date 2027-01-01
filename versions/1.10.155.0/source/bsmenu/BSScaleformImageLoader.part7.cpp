#include "f4_common.h"
#include <string.h>
#include <new>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1422e6230
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSScaleformImageLoader::TextureEntry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocato   bstscattertable.h:438
namespace f4m_1422e6240 {
extern "C" {
void Scaleform_RefCountImpl_AddRef(void* obj);
void Scaleform_RefCountImpl_Release(void* obj);
}
struct TexEntry_1422e6240 {
    void* obj;
    uint64_t b;
    uint32_t c;
    __forceinline void InitFrom(const TexEntry_1422e6240& o) {
        if (o.obj) { Scaleform_RefCountImpl_AddRef(o.obj); }
        obj = o.obj;
        b = o.b;
        c = o.c;
    }
    __forceinline void Assign(const TexEntry_1422e6240& o) {
        if (o.obj) { Scaleform_RefCountImpl_AddRef(o.obj); }
        if (obj) { Scaleform_RefCountImpl_Release(obj); }
        obj = o.obj;
        b = o.b;
        c = o.c;
    }
};
struct ScatterEntry_1422e6240;
struct ScatterTable_1422e6240;

extern "C" {
void BSTScatterTableKernel_ConstructEntry(ScatterEntry_1422e6240* dst, ScatterEntry_1422e6240* next, const uint32_t* key, const TexEntry_1422e6240* value);
}
extern ScatterEntry_1422e6240* BSTScatterTableKernel_GetNewEntry(ScatterTable_1422e6240* table, ScatterEntry_1422e6240* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterEntry_1422e6240 {
    uint32_t key;
    TexEntry_1422e6240 value;
    ScatterEntry_1422e6240* next;

    __forceinline ScatterEntry_1422e6240(ScatterEntry_1422e6240* nextEntry, const uint32_t& newKey, const TexEntry_1422e6240& newValue) {
        key = newKey; value.InitFrom(newValue); next = nextEntry;
    }
};

struct ScatterTable_1422e6240 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1422e6240* sentinel;

    bool SetAt(ScatterEntry_1422e6240* entries, uint32_t hash, const uint32_t* key, const TexEntry_1422e6240* value);
};

// src: PC_PDB_2019 0x1422e6240
bool ScatterTable_1422e6240::SetAt(ScatterEntry_1422e6240* entries, uint32_t hash, const uint32_t* key, const TexEntry_1422e6240* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1422e6240* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1422e6240(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1422e6240* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value.Assign(*value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1422e6240* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1422e6240* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1422e6240), entry, sizeof(ScatterEntry_1422e6240));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1422e6240

// @f4 0x1422e6cf0
// BSScaleformExternalTexture::QRenderTarget   bsscaleformexternaltexture.h:47
namespace f4m_1422e6d00 {
struct Object_1422e6d00
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t BSScaleformExternalTexture_QRenderTarget(const Object_1422e6d00* object)
{
    return object->value;
}
}   // namespace f4m_1422e6d00
