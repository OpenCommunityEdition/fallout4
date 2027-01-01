#include "f4_common.h"
#include "BSSpinLock.h"
#include <new>
#include <string.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include <stddef.h>

// @f4 0x1426ea590
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:1133
namespace f4m_1426ea5a0 {
extern "C" void BSCRC32_GenerateCRC(void* out, void* data, uint32_t len);
extern "C" void BSTSmallSharedArray_op_assign(void* self, void* value);

struct Cls_1426ea5a0 {
    uint32_t unk00;
    uint32_t unk04;
    uint8_t unk08[0x8];
    void* unk10;
    uint8_t unk18[0x8];
    void* unk20;
};

struct Node_1426ea5a0 {
    void* key;
    uint8_t unk08[0x10];
    Node_1426ea5a0* next;
};

extern "C" bool BSTScatterTableBase_GetAtImpl_2(Cls_1426ea5a0* self, void** keyPtr, void* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *keyPtr, 0);
    Node_1426ea5a0* found = nullptr;
    void* table = self->unk20;
    if (table != nullptr) {
        uint32_t mask = self->unk04 - 1;
        Node_1426ea5a0* node = reinterpret_cast<Node_1426ea5a0*>(
            reinterpret_cast<uint8_t*>(table) + (static_cast<uint64_t>(mask & hash) << 5));
        if (node != nullptr && node->next != nullptr) {
            void* key = *keyPtr;
            do {
                if (node->key == key) {
                    found = node;
                    break;
                }
                node = node->next;
                if (node == nullptr) {
                    break;
                }
            } while (node != self->unk10);
        }
    }
    bool result = found != nullptr;
    if (result) {
        BSTSmallSharedArray_op_assign(out, reinterpret_cast<uint8_t*>(found) + 8);
    }
    return result;
}
}   // namespace f4m_1426ea5a0

// @f4 0x1426eb010
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >,BSTDefaultScatterTable<unsigned __int64,BSTSmallSharedArr   bsthashmap.h:228
namespace f4m_1426eb020 {
// CRC-32 of a 64-bit key, written through the first argument.
void BSCRC32_GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);

struct ScatterEntry1426eb020;

// Hash table keyed by a 64-bit value: capacity at +0x04, sentinel at +0x10, entries at +0x20.
struct ScatterTable1426eb020 {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    void* sentinel;
    void* unk18;
    ScatterEntry1426eb020* entries;

    // Removes the entry for the key, handing its value to the receiver first.
    bool BSTScatterTableKernel_ConditionalRemoveAt_2(ScatterEntry1426eb020* table, uint32_t hash, const uint64_t& key, void* const* receiver);
};

// Stand-in: the table sits at +0x08.
struct Stand1426eb020 {
    void* unk00;
    ScatterTable1426eb020 table;

    bool BSTHashMapBase_RemoveAt(const uint64_t& key, void* receiver);
};

bool Stand1426eb020::BSTHashMapBase_RemoveAt(const uint64_t& key, void* receiver)
{
    ScatterTable1426eb020& map = table;
    uint32_t crc;
    BSCRC32_GenerateCRC(crc, key, 0);
    void* target = receiver;
    return map.BSTScatterTableKernel_ConditionalRemoveAt_2(map.entries, crc, key, &target);
}
}   // namespace f4m_1426eb020

// @f4 0x1426eb070
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >,BSTScatterTableDefaultKVStorage,BSTScatterTab   bstscattertable.h:681
namespace f4m_1426eb080 {
void BSTScatterTableKernel_ConditionalRemoveAt_2(void* object, void* source, void* count, void* context, void*& value);

void BSTScatterTableKernel_RemoveAt(void* object, void* source, void* count, void* context, void* value)
{
    void* copy = value;
    BSTScatterTableKernel_ConditionalRemoveAt_2(object, source, count, context, copy);
}
}   // namespace f4m_1426eb080

// @f4 0x1426eb0a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:1150
namespace f4m_1426eb0b0 {
// BSTScatterTableBase_RemoveAtImpl: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1426eb0b0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_2(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl(void* const& a_key, void* a_value);
};

void Table_1426eb0b0::BSTScatterTableBase_RemoveAtImpl(void* const& a_key, void* a_value)
{
	Table_1426eb0b0* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_2(t->entries, hash, a_key, value);
}
}   // namespace f4m_1426eb0b0
