#include "f4_common.h"
#include <string.h>
#include <new>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14253ab70
// BSTScatterTableBase<BSTScatterTableTraits<unsigned char,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned char>,BSTStaticHashMapBase<unsigned char,BSFixedString,6   bstscattertable.h:1133
namespace f4m_14253ab80 {
struct InternedStringValue { const char* value; };
struct ByteStringMapEntry {
    uint8_t key;
    InternedStringValue value;
    ByteStringMapEntry* next;
};

struct ByteStringMap {
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ByteStringMapEntry* sentinel;
    ByteStringMapEntry inlineEntries[8];
    ByteStringMapEntry* entries;
    bool FindString(const uint8_t& key, InternedStringValue& output) const;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, const void* bytes, uint32_t length, uint32_t seed);
extern InternedStringValue& BSFixedString_op_assign(InternedStringValue* destination, const InternedStringValue* source);

// src: reasoned name; hashes a byte key and copies its interned string when present.
bool ByteStringMap::FindString(const uint8_t& key, InternedStringValue& output) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, &key, 1, 0);
    ByteStringMapEntry* result = 0;
    if (entries) {
        ByteStringMapEntry* entry = entries + ((capacity - 1) & hash);
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    bool found = result != 0;
    if (found)
        BSFixedString_op_assign(&output, &result->value);
    return found;
}
}   // namespace f4m_14253ab80
