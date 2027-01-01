#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include <limits.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <windows.h>
#include <new>

// @f4 0x1414ae1d0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Search   bsresourceentrycache.h:814
namespace f4m_1414ae1e0 {
struct HashKey_1414ae1e0
{
    unsigned int low;    // 00
    unsigned int high;   // 04
    unsigned int extra;  // 08
};

struct HashTable
{
    void* unk00;            // 00
    HashKey_1414ae1e0** entries;      // 08
    unsigned int capacity;  // 10
};

static unsigned long long CombineKey(const HashKey_1414ae1e0* key)
{
    return ((unsigned long long)key->high << 32) | key->low;
}

HashKey_1414ae1e0** BSResource_REntryCache_Search(HashTable* table, const HashKey_1414ae1e0* key, HashKey_1414ae1e0* removed)
{
    unsigned int probes = table->capacity;
    unsigned int mask = probes - 1;
    HashKey_1414ae1e0** result = 0;
    unsigned int index = key->low & mask;
    do {
        HashKey_1414ae1e0** slot = &table->entries[index];
        HashKey_1414ae1e0* entry = *slot;
        if (entry == 0) {
            if (result == 0) {
                result = slot;
            }
            probes = 1;
        } else if (entry == removed) {
            if (result == 0) {
                result = slot;
            }
            index = (index * 5 + 1) & mask;
        } else {
            bool sameId = CombineKey(entry) == CombineKey(key);
            bool sameExtra = entry->extra == key->extra;
            if (sameId & sameExtra) {
                result = slot;
                probes = 1;
            } else {
                index = (index * 5 + 1) & mask;
            }
        }
    } while (--probes != 0);
    return result;
}
}   // namespace f4m_1414ae1e0

// @f4 0x1414ae760
// BShkbHkxDB::StreamAdaptor::read   bshkbhkxdb.cpp:158
namespace f4m_1414ae770 {
class DispatchInterface1414ae770_1e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, int64_t, uint64_t) = 0;
};

uint64_t BShkbHkxDB_StreamAdaptor_read(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0xc);
    if (!((value2 & 1) != 0)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1);
        reinterpret_cast<DispatchInterface1414ae770_1e*>(value1)->Invoke(arg2, static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg3))), reinterpret_cast<uintptr_t>(&outputValue1));
        const uint64_t value5 = outputValue1;
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x18) + value5);
        return value5;
    }
    const uint64_t value3 = outputValue1;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x18) + value3);
    return value3;
}
}   // namespace f4m_1414ae770

// @f4 0x1414ae7a0
// BShkbHkxDB::StreamAdaptor::seekTellSupported   bshkbhkxdb.cpp:176
namespace f4m_1414ae7b0 {
unsigned char* BShkbHkxDB_StreamAdaptor_seekTellSupported(const void* context, unsigned char* value)
{
    *value = 0;
    return value;
}
}   // namespace f4m_1414ae7b0

// @f4 0x1414ae7c0
// BShkbHkxDB::StreamAdaptor::tell   bshkbhkxdb.cpp:174
namespace f4m_1414ae7d0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
};
int BShkbHkxDB_StreamAdaptor_tell(const UnknownRecord* record)
{
    return record->unk18;
}
}   // namespace f4m_1414ae7d0
