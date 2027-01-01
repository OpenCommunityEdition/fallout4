#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <stdint.h>
#include <functional>
#include "BSScrapArray.h"
#include <new>
#include <string.h>
#include <stdlib.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"

// @f4 0x1427a1b60
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::ObjVariable,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloc   bstscattertable.h:342
namespace f4m_1427a1b70 {
struct FixedString
{
	FixedString& BSFixedString_op_assign(const FixedString& a_rhs);  // assign

	const char* data;  // 00
};

struct LookupValue
{
	LookupValue& operator=(const LookupValue& a_rhs)
	{
		name.BSFixedString_op_assign(a_rhs.name);
		number = a_rhs.number;
		flag = a_rhs.flag;
		return *this;
	}

	FixedString name;    // 00
	uint32_t    number;  // 08
	uint8_t     flag;    // 0C
};

struct LookupEntry
{
	uint64_t     key;    // 00
	LookupValue  value;  // 08
	LookupEntry* next;   // 18
};

class LookupTable
{
public:
	bool BSTScatterTableKernel_GetAt_2(LookupEntry* a_entries, uint32_t a_hash, const uint64_t& a_key, LookupValue& a_value);

	uint32_t     pad00;     // 00
	uint32_t     capacity;  // 04
	uint32_t     free;      // 08
	uint32_t     good;      // 0C
	LookupEntry* sentinel;  // 10
};

bool LookupTable::BSTScatterTableKernel_GetAt_2(LookupEntry* a_entries, uint32_t a_hash, const uint64_t& a_key, LookupValue& a_value)
{
	LookupEntry* found = 0;
	if (a_entries) {
		LookupEntry* probe = &a_entries[a_hash & (capacity - 1)];
		if (probe && probe->next) {
			do {
				if (probe->key == a_key) {
					found = probe;
					break;
				}
				probe = probe->next;
			} while (probe && probe != sentinel);
		}
	}
	bool result = found != 0;
	if (result)
		a_value = found->value;
	return result;
}
}   // namespace f4m_1427a1b70

// @f4 0x1427a1c90
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::ByteCode::Argument,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BST   bstscattertable.h:342
namespace f4m_1427a1ca0 {
// BSTScatterTableKernel<...>::GetAt<BSScript::ByteCode::Argument>  // src: PDB 1.10.155

struct ScriptArgument {
    char data[16];
};

struct StringKey {
    const char* pData;
};

struct ArgumentEntry {
    StringKey Key;          // 0x00
    ScriptArgument Value;   // 0x08
    ArgumentEntry* pNext;   // 0x18
};

struct ScatterTableKernel {
    char gap0;
    uint32_t uiSize;             // 0x04
    uint32_t uiFree;
    uint32_t uiLastFree;
    ArgumentEntry* pTerminator;  // 0x10
};

// BSScript::ByteCode::Argument::operator=  // src: PDB 1.10.155
void ByteCode_Argument_op_assign(ScriptArgument* destination, const ScriptArgument* source);

bool BSTScatterTableKernel_GetAt_4(ScatterTableKernel* table, const ArgumentEntry* apTable,
                   uint32_t auiHashValue, const StringKey* aKey,
                   ScriptArgument* aValue)
{
    const ArgumentEntry* found = nullptr;
    if (apTable != nullptr)
    {
        const ArgumentEntry* entry = &apTable[auiHashValue & (table->uiSize - 1)];
        if (entry != nullptr && entry->pNext != nullptr)
        {
        checkEntry:
            if (entry->Key.pData == aKey->pData)
                goto foundEntry;
            entry = entry->pNext;
            if (entry == nullptr)
                goto done;
            if (entry != table->pTerminator)
                goto checkEntry;
            goto done;
        foundEntry:
            found = entry;
        }
    }
done:

    const bool result = found != nullptr;
    if (result)
        ByteCode_Argument_op_assign(aValue, &found->Value);
    return result;
}
}   // namespace f4m_1427a1ca0

// @f4 0x1427a4240
// BSScrapArray<BSScript::UnlinkedTypes::FunctionDebugInfo *>::BSScrapArray<BSScript::UnlinkedTypes::FunctionDebugInfo *>   bsscraparray.inl:23
namespace f4m_1427a4250 {
struct ArraySize {
    uint32_t count;
    ArraySize* BSTArrayBase_ctor();
};

struct BufferStorage {
    void* heap;
    void* buffer;
    uint32_t capacity;
};

struct BufferArray : BufferStorage {
    ArraySize size;
    BufferArray* BSScrapArray_ctor();
};

BufferArray* BufferArray::BSScrapArray_ctor() {
    heap = 0;
    buffer = 0;
    capacity = 0;
    size.BSTArrayBase_ctor();
    return this;
}
}   // namespace f4m_1427a4250

// @f4 0x1427a4270
// BSScrapArray<BSScript::UnlinkedTypes::PropertyGroupInfo *>::BSScrapArray<BSScript::UnlinkedTypes::PropertyGroupInfo *>   bsscraparray.inl:23
namespace f4m_1427a4280 {
struct InitializedOwner1427a4280 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner1427a4280* BSScrapArray_ctor_2(InitializedOwner1427a4280* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_1427a4280

// @f4 0x1427a42a0
// BSScrapArray<BSScript::UnlinkedTypes::StructOrderInfo *>::BSScrapArray<BSScript::UnlinkedTypes::StructOrderInfo *>   bsscraparray.inl:23
namespace f4m_1427a42b0 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSScrapArray_ctor_3(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1427a42b0

// @f4 0x1427a4300
// BSTArray<BSScript::UnlinkedTypes::FunctionDebugInfo *,BSScrapArrayAllocator>::BSTArray<BSScript::UnlinkedTypes::FunctionDebugInfo *,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1427a4310 {
struct InitializedOwner1427a4310 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner1427a4310* BSTArray_ctor(InitializedOwner1427a4310* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_1427a4310

// @f4 0x1427a4330
// BSTArray<BSScript::UnlinkedTypes::PropertyGroupInfo *,BSScrapArrayAllocator>::BSTArray<BSScript::UnlinkedTypes::PropertyGroupInfo *,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1427a4340 {
struct InitializedOwner1427a4340 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner1427a4340* BSTArray_ctor_2(InitializedOwner1427a4340* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_1427a4340

// @f4 0x1427a4360
// BSTArray<BSScript::UnlinkedTypes::StructOrderInfo *,BSScrapArrayAllocator>::BSTArray<BSScript::UnlinkedTypes::StructOrderInfo *,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1427a4370 {
struct InitializedOwner1427a4370 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner1427a4370* BSTArray_ctor_3(InitializedOwner1427a4370* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_1427a4370

// @f4 0x1427a4440
// BSTDefaultScrapScatterTable<BSFixedString,BSScript::UnlinkedTypes::ObjStruct *>::BSTDefaultScrapScatterTable<BSFixedString,BSScript::UnlinkedTypes::ObjStruct *>   bstscraphashmap.h:61
namespace f4m_1427a4450 {
extern const char DAT_1438be1b4[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor_2(Entry* entry)
{
    entry->field_10 = DAT_1438be1b4;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_1427a4450

// @f4 0x1427a44a0
// BSTDefaultScrapScatterTable<BSFixedString,BSScript::UnlinkedTypes::Property *>::BSTDefaultScrapScatterTable<BSFixedString,BSScript::UnlinkedTypes::Property *>   bstscraphashmap.h:61
namespace f4m_1427a44b0 {
extern const char DAT_1438be1ac[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor_3(Entry* entry)
{
    entry->field_10 = DAT_1438be1ac;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_1427a44b0

// @f4 0x1427a4500
// BSTDefaultScrapScatterTable<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *> *>::BSTDefaultScrapScatterTable<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::Unlin   bstscraphashmap.h:61
namespace f4m_1427a4510 {
extern const char DAT_1438be1b8[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor_4(Entry* entry)
{
    entry->field_10 = DAT_1438be1b8;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_1427a4510

// @f4 0x1427a4760
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSScript::UnlinkedTypes::ObjStruct *,BSTDefaultScrapScatterTable<BSFixedString,BSScript::UnlinkedTypes::ObjStruct *> > >::BSTHashMapBase<BSTHashMapTraits<   bsthashmap.h:151
namespace f4m_1427a4770 {
// The two handles the object takes from the database.
struct DatabaseHandles_1427a4770
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1427a4770
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1427a4770 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438be1b4;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject_1427a4770* BSTHashMapBase_ctor_2(InitObject_1427a4770* self)
{
    self->vtable = &DAT_1438be1b4;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1427a4770 handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1427a4770

// @f4 0x1427a47c0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSScript::UnlinkedTypes::Property *,BSTDefaultScrapScatterTable<BSFixedString,BSScript::UnlinkedTypes::Property *> > >::BSTHashMapBase<BSTHashMapTraits<BS   bsthashmap.h:151
namespace f4m_1427a47d0 {
// The two handles the object takes from the database.
struct DatabaseHandles_1427a47d0
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1427a47d0
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1427a47d0 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438be1ac;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject_1427a47d0* BSTHashMapBase_ctor_3(InitObject_1427a47d0* self)
{
    self->vtable = &DAT_1438be1ac;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1427a47d0 handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1427a47d0

// @f4 0x1427a4820
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *> *,BSTDefaultScrapScatterTable<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::Unl   bsthashmap.h:151
namespace f4m_1427a4830 {
// The two handles the object takes from the database.
struct DatabaseHandles_1427a4830
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1427a4830
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1427a4830 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438be1b8;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject_1427a4830* BSTHashMapBase_ctor_4(InitObject_1427a4830* self)
{
    self->vtable = &DAT_1438be1b8;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1427a4830 handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1427a4830

// @f4 0x1427a4a80
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::ObjStruct *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:1004
namespace f4m_1427a4a90 {
extern const char DAT_1438be1b4[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_3(Entry* entry)
{
    entry->field_10 = DAT_1438be1b4;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_1427a4a90

// @f4 0x1427a4ae0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Property *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:1004
namespace f4m_1427a4af0 {
extern const char DAT_1438be1ac[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_4(Entry* entry)
{
    entry->field_10 = DAT_1438be1ac;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_1427a4af0

// @f4 0x1427a4b40
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStr   bstscattertable.h:1004
namespace f4m_1427a4b50 {
extern const char DAT_1438be1b8[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_5(Entry* entry)
{
    entry->field_10 = DAT_1438be1b8;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_1427a4b50

// @f4 0x1427a52f0
// BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::ObjStruct *>::BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::ObjStruct *>   bstscraphashmap.h:81
namespace f4m_1427a5300 {
// The two handles the object takes from the database.
struct DatabaseHandles_1427a5300
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1427a5300
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1427a5300 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438be1b4;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject_1427a5300* BSTScrapHashMap_ctor_2(InitObject_1427a5300* self)
{
    self->vtable = &DAT_1438be1b4;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1427a5300 handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1427a5300

// @f4 0x1427a5350
// BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Property *>::BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Property *>   bstscraphashmap.h:81
namespace f4m_1427a5360 {
// The two handles the object takes from the database.
struct DatabaseHandles_1427a5360
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1427a5360
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1427a5360 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438be1ac;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject_1427a5360* BSTScrapHashMap_ctor_3(InitObject_1427a5360* self)
{
    self->vtable = &DAT_1438be1ac;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1427a5360 handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1427a5360

// @f4 0x1427a53b0
// BSTScrapHashMap<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *> *>::BSTScrapHashMap<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *> *>   bstscraphashmap.h:81
namespace f4m_1427a53c0 {
// The two handles the object takes from the database.
struct DatabaseHandles_1427a53c0
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1427a53c0
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1427a53c0 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438be1b8;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject_1427a53c0* BSTScrapHashMap_ctor_4(InitObject_1427a53c0* self)
{
    self->vtable = &DAT_1438be1b8;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1427a53c0 handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1427a53c0

// @f4 0x1427a7170
// BSScript::UnlinkedTypes::ObjVariable::operator=
namespace f4m_1427a7180 {
void BSFixedString_op_assign(void*, void*);

void* UnlinkedTypes_ObjVariable_op_assign(void* apArg1, void* apArg2)
{
    BSFixedString_op_assign(apArg1, apArg2);
    int value = *(int*)((uint8_t*)apArg2 + 8);
    *(int*)((uint8_t*)apArg1 + 8) = value;
    uint8_t flag = *(uint8_t*)((uint8_t*)apArg2 + 0xc);
    *(uint8_t*)((uint8_t*)apArg1 + 0xc) = flag;
    return apArg1;
}
}   // namespace f4m_1427a7180

// @f4 0x1427a8aa0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSScript::UnlinkedTypes::ObjVariable,BSTDefaultScrapScatterTable<BSFixedString,BSScript::UnlinkedTypes::ObjVariable> > >::GetAt   bsthashmap.h:211
namespace f4m_1427a8ab0 {
struct HashTable;

void BSCRC32_GenerateCRC(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_2(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(hash, key, 0);
        return BSTScatterTableKernel_GetAt_2(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_1427a8ab0

// @f4 0x1427a8d40
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::ObjVariable,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:1133
namespace f4m_1427a8d50 {
// BSTScatterTableBase_GetAtImpl: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1427a8d50
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_2(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl(void* const& a_key, void* a_value);
};

void Table_1427a8d50::BSTScatterTableBase_GetAtImpl(void* const& a_key, void* a_value)
{
	Table_1427a8d50* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_2(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_1427a8d50

// @f4 0x1427a8e00
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::ByteCode::Argument,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTSc   bstscattertable.h:1133
namespace f4m_1427a8e10 {
extern "C" void BSCRC32_GenerateCRC(void* out, void* data, uint32_t len);
extern "C" void ByteCode_Argument_op_assign(void* self, void* value);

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

extern "C" bool BSTScatterTableBase_GetAtImpl_3(Cls_1426ea5a0* self, void** keyPtr, void* out)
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
        ByteCode_Argument_op_assign(out, reinterpret_cast<uint8_t*>(found) + 8);
    }
    return result;
}
}   // namespace f4m_1427a8e10
