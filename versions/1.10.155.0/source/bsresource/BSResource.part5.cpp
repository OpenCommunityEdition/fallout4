#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <ctype.h>
#include <string.h>
#include <wctype.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x141b83430
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSResource::IEntryDB *,BSTStaticHashMapBase<unsigned int,BSResource::IEntryDB *,128,BSResource::Hash::HPol>::ScatterTableType<unsigned int,BSResource::IEnt   bsthashmap.h:228
namespace f4m_141b83440 {
struct Arg;
struct Table;

// src: reasoned name
struct Key {
    uint32_t id;
};

struct Inner {
    char unknown000[0xc18];
    Table* table;
};

struct Object {
    void* unknown000;
    Inner inner;

    void BSTHashMapBase_RemoveAt(const Key* key, Arg* arg);
};

void BSTScatterTableKernel_ConditionalRemoveAt(Inner* inner, Table* table, uint32_t id, const Key* key, Arg** arg);

// Forwards the key and argument to the inner table.
void Object::BSTHashMapBase_RemoveAt(const Key* key, Arg* arg)
{
    Inner* target = &inner;
    Arg* copy = arg;
    BSTScatterTableKernel_ConditionalRemoveAt(target, target->table, key->id, key, &copy);
}
}   // namespace f4m_141b83440

// @f4 0x141b83460
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSResource::IEntryDB *,BSTScatterTableDefaultKVStorage,BSResource::Hash::HPol<unsigned int>,BSTStaticHashMapBase<unsigned int,BSResource::IEntr   bstscattertable.h:681
namespace f4m_141b83470 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt(a, b, c, d, &value);
}
}   // namespace f4m_141b83470

// @f4 0x141b83490
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSResource::IEntryDB *,BSTScatterTableDefaultKVStorage,BSResource::Hash::HPol<unsigned int>,BSTStaticHashMapBase<unsigned int,BSResource::IEntryD   bstscattertable.h:1150
namespace f4m_141b834a0 {
uint64_t BSTScatterTableKernel_ConditionalRemoveAt(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t);

uint64_t BSTScatterTableBase_RemoveAtImpl(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    outputValue1 = arg3;
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0xc18);
    const uint64_t callResult1 = BSTScatterTableKernel_ConditionalRemoveAt(arg1, value3, value2, arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}
}   // namespace f4m_141b834a0
