#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <new>
#include "MemoryManager.h"
#include <windows.h>

// @f4 0x141b8db40
// BSTHashMap<BSResource::ID,BSTSmartPointer<BSResource::MemoryFileBuffer,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable>::BSTHashMap<BSResource::ID,BSTSmartPointer<BSResource::MemoryFileBuffer   bsthashmap.h:455
namespace f4m_141b8db50 {
void BSTScatterTableBase_ctor(void*);

void* BSTHashMap_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_141b8db50

// @f4 0x141b8db60
// BSTHashMapBase<BSTHashMapTraits<BSResource::ID,BSTSmartPointer<BSResource::MemoryFileBuffer,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<BSResource::ID,BSTSmartPointer<BSResource::MemoryFi   bsthashmap.h:153
namespace f4m_141b8db70 {
void BSTScatterTableBase_ctor(void*);

void* BSTHashMapBase_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_141b8db70

// @f4 0x141b8e6b0
// BSTHashMapBase<BSTHashMapTraits<BSResource::ID,BSTSmartPointer<BSResource::MemoryFileBuffer,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<BSResource::ID,BSTSmartPointer<BSResource::MemoryFi   bsthashmap.h:211
namespace f4m_141b8e6c0 {
struct Obj20 {
    uint8_t unk00[0x20];
    void* ptr20;
};

struct Outer08 {
    uint8_t unk00[8];
    Obj20 sub08;
};

extern void BSCRC32_GenerateCRC(uint32_t* out, void* a2, uint32_t c, uint32_t zero);
extern uint8_t* BSTScatterTableKernel_GetAt(Obj20* self, void* ptr20, uint32_t val, void* a2);
extern void BSTSmartPointer_op_assign(void* a3, void* sub);

bool lookup_and_copy_08(Outer08* self, void* a2, void* a3) {
    Obj20* sub = &self->sub08;
    uint32_t local;
    BSCRC32_GenerateCRC(&local, a2, 0xc, 0);
    uint8_t* found = BSTScatterTableKernel_GetAt(sub, sub->ptr20, local, a2);
    bool ok = (found != nullptr);
    if (ok) {
        BSTSmartPointer_op_assign(a3, found + 0x10);
    }
    return ok;
}
}   // namespace f4m_141b8e6c0

// @f4 0x141b8e7a0
// BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID,BSTSmartPointer<BSResource::MemoryFileBuffer,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy   bstscattertable.h:1133
namespace f4m_141b8e7b0 {
struct Obj20 {
    uint8_t unk00[0x20];
    void* ptr20;
};

extern void BSCRC32_GenerateCRC(uint32_t* out, void* a2, uint32_t c, uint32_t zero);
extern uint8_t* BSTScatterTableKernel_GetAt(Obj20* self, void* ptr20, uint32_t val, void* a2);
extern void BSTSmartPointer_op_assign(void* a3, void* sub);

bool lookup_and_copy(Obj20* self, void* a2, void* a3) {
    uint32_t local;
    BSCRC32_GenerateCRC(&local, a2, 0xc, 0);
    uint8_t* found = BSTScatterTableKernel_GetAt(self, self->ptr20, local, a2);
    bool ok = (found != nullptr);
    if (ok) {
        BSTSmartPointer_op_assign(a3, found + 0x10);
    }
    return ok;
}
}   // namespace f4m_141b8e7b0

// @f4 0x141b8ead0
// BSTHashMapBase<BSTHashMapTraits<BSResource::ID,BSTSmartPointer<BSResource::MemoryFileBuffer,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<BSResource::ID,BSTSmartPointer<BSResource::MemoryFi   bsthashmap.h:228
namespace f4m_141b8eae0 {
namespace BSResource {

// src: PC_PDB_2019 (BSResource::ID)
class ID {
public:
    uint32_t m_uiFile;    // +0x00
    uint32_t m_uiExt;     // +0x04
    unsigned int uiDir;   // +0x08
};

}

// src: PC_PDB_2019 (BSTSmartPointer<...>)
class BSTSmartPointer {
public:
    void* pPtr;   // +0x00
};

// src: PC_PDB_2019 (BSTDefaultScatterTable)
class BSTDefaultScatterTable {
public:
    uint8_t m_pad000[0x20];
    void* m_pEntry;   // +0x20
};

// src: PC_PDB_2019 0x141b8eae0 (BSTHashMapBase<...>)
class BSTHashMapBase {
public:
    uint8_t m_pad000[8];
    BSTDefaultScatterTable m_table;   // +0x08

    bool RemoveAt(const BSResource::ID& arKey, BSTSmartPointer& arOut);
};

// BSCRC32::GenerateCRC(hash&, data, size, init).  src: traced callee 0x141b10740
extern "C" void BSCRC32_GenerateCRC(unsigned int& arHash, const void* apData,
                              unsigned int auiSize, unsigned int auiInit);

// BSTScatterTableKernel::ConditionalRemoveAt(entry, hash, key, functor).
// src: traced callee 0x141b8d570
extern "C" bool BSTScatterTableKernel_ConditionalRemoveAt(void* apTable, void* apEntry, unsigned int auiHash,
                              const void* apKey, void* apFunctor);

// src: PC_PDB_2019 (AlwaysMatchExtractValueFunctor)
struct AlwaysMatchExtractValueFunctor {
    BSTSmartPointer* pOut;   // +0x00

    AlwaysMatchExtractValueFunctor(BSTSmartPointer& arOut) : pOut(&arOut) {}
};

// Removes the entry for the id from the map and moves its value into arOut.
//
// The reference local to the scatter table is load-bearing: it makes cl form
// `lea rsi,[rcx+8]` once (the table at this+8) and address everything through
// rsi, instead of using `this` and adding 8 at the call.
bool BSTHashMapBase::RemoveAt(const BSResource::ID& arKey, BSTSmartPointer& arOut)
{
    BSTDefaultScatterTable& rTable = m_table;

    unsigned int uiHash;
    BSCRC32_GenerateCRC(uiHash, &arKey, 12, 0);

    AlwaysMatchExtractValueFunctor functor(arOut);
    return BSTScatterTableKernel_ConditionalRemoveAt(&rTable, rTable.m_pEntry, uiHash, &arKey, &functor);
}
}   // namespace f4m_141b8eae0

// @f4 0x141b8eb30
// BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID,BSTSmartPointer<BSResource::MemoryFileBuffer,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPoli   bstscattertable.h:681
namespace f4m_141b8eb40 {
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
}   // namespace f4m_141b8eb40

// @f4 0x141b8eb60
// BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID,BSTSmartPointer<BSResource::MemoryFileBuffer,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy   bstscattertable.h:1150
namespace f4m_141b8eb70 {
struct TripleKey
{
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

struct TripleEntry;

void BSCRC32_GenerateCRC(uint32_t& crc, const void* data, uint32_t size, uint32_t seed);

struct TripleScatterTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    TripleEntry* sentinel;
    void* unk18;
    TripleEntry* entries;

    bool BSTScatterTableKernel_ConditionalRemoveAt(TripleEntry* table, uint32_t hash, const TripleKey& key, void* const& value);
    bool BSTScatterTableBase_RemoveAtImpl(const TripleKey& key, void* value);
};

bool TripleScatterTable::BSTScatterTableBase_RemoveAtImpl(const TripleKey& key, void* value)
{
    uint32_t crc;
    BSCRC32_GenerateCRC(crc, &key, sizeof(TripleKey), 0);
    void* item = value;
    return BSTScatterTableKernel_ConditionalRemoveAt(entries, crc, key, item);
}
}   // namespace f4m_141b8eb70
