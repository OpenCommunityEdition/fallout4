#include "f4_common.h"
#include "BSTArray.h"
#include <stdlib.h>
#include <new>
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <string.h>
#include <memory>
#include <intrin.h>
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <functional>

// @f4 0x142714630
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScrapScatterTable<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeI   bsthashmap.h:151
namespace f4m_142714640 {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438bda70;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor(InitObject* self)
{
    self->vtable = &DAT_1438bda70;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_142714640

// @f4 0x142714690
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScrapScatterTable<BSFixedString,BSTSmartPo   bsthashmap.h:151
namespace f4m_1427146a0 {
// The two handles the object takes from the database.
struct DatabaseHandles_1427146a0
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1427146a0
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1427146a0 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438bda78;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject_1427146a0* BSTHashMapBase_ctor_2(InitObject_1427146a0* self)
{
    self->vtable = &DAT_1438bda78;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1427146a0 handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1427146a0

// @f4 0x1427148b0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount> >::BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSScript::Obje   bstscattertable.h:1611
namespace f4m_1427148c0 {
struct Ref_1427148c0 {
    char pad00[8];
    volatile long refCount;  // 08
};
struct Object_1427148c0 {
    char head[8];
    Ref_1427148c0* ref;  // 08
};
void BSFixedString_ctor_3(Object_1427148c0* object);

// Constructs the object: its head through BSFixedString_ctor_3, then a new reference to ref.
Object_1427148c0* BSTScatterTableDefaultKVStorage_ctor(Object_1427148c0* object, void* unused, Ref_1427148c0** ref)
{
    BSFixedString_ctor_3(object);
    object->ref = *ref;
    if (*ref) {
        _InterlockedIncrement(&(*ref)->refCount);
    }
    return object;
}
}   // namespace f4m_1427148c0

// @f4 0x1427148f0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo,BSTSmartPointerIntrusiveRefCount> >::BSTScatterTableDefaultKVStorage<BSFixedString,BST   bstscattertable.h:1611
namespace f4m_142714900 {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

void BSFixedString_ctor_3(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

TargetObject* BSTScatterTableDefaultKVStorage_ctor_2(TargetObject* object, void* context, void** source)
{
    BSFixedString_ctor_3(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    return object;
}
}   // namespace f4m_142714900

// @f4 0x142714970
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScr   bstscattertable.h:70
namespace f4m_142714980 {
extern "C" void BSFixedString_ctor_3(void* self, const void* other);

struct BSFixedString_140de1590 {
    void* data;
};

struct RefCounted_140de1590 {
    void** vtable;
    volatile long refCount;
};

struct Target_140de1590 {
    BSFixedString_140de1590 str;
    RefCounted_140de1590* ptr;
    void* unk10;
};

extern "C" Target_140de1590* BSTScatterTableEntry_ctor(Target_140de1590* self, void* param_rdx, const void* param_r8, RefCounted_140de1590** param_r9)
{
    BSFixedString_ctor_3(&self->str, param_r8);
    RefCounted_140de1590* obj = *param_r9;
    self->ptr = obj;
    RefCounted_140de1590* obj2 = *param_r9;
    if (obj2 != nullptr) {
        _InterlockedIncrement(&obj2->refCount);
    }
    self->unk10 = param_rdx;
    return self;
}
}   // namespace f4m_142714980

// @f4 0x1427149c0
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedS   bstscattertable.h:70
namespace f4m_1427149d0 {
extern "C" void BSFixedString_ctor_3(void* dest, void* src);
extern "C" long _InterlockedIncrement(long volatile* addend);

struct CountedRef {
    long volatile refCount;
};

struct RefHolder {
    CountedRef* ref;
};

struct TargetObject {
    void* slot0;
    CountedRef* ref;
    void* slot10;
};

TargetObject* BSTScatterTableEntry_ctor_2(TargetObject* self, void* source, RefHolder* oldRef, RefHolder* newRef)
{
    BSFixedString_ctor_3(self, oldRef);
    self->ref = newRef->ref;
    if (newRef->ref)
        _InterlockedIncrement(&newRef->ref->refCount);
    self->slot10 = source;
    return self;
}
}   // namespace f4m_1427149d0

// @f4 0x142714b80
// BSTScrapHashMap<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount> >::BSTScrapHashMap<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrus   bstscraphashmap.h:81
namespace f4m_142714b90 {
struct ScratchHeap;
struct MemoryManager;
struct ScatterEntry;

extern ScatterEntry DAT_1438bda70;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ScratchHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);

struct ScratchStorage
{
    ScratchHeap* heap;
    ScatterEntry* entries;

    ScratchStorage(ScratchHeap* scratchHeap) : heap(scratchHeap), entries(0) {}
};

struct ScratchScatterTable
{
    void** dispatch;
    uint32_t population;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    ScatterEntry* chainEnd;
    ScratchStorage storage;

    ScratchScatterTable* BSTScrapHashMap_ctor_2();
};

ScratchScatterTable* ScratchScatterTable::BSTScrapHashMap_ctor_2()
{
    chainEnd = &DAT_1438bda70;
    capacity = 0;
    freeCount = 0;
    freeHint = 0;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    storage = ScratchStorage(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980));
    return this;
}
}   // namespace f4m_142714b90

// @f4 0x142714be0
// BSTScrapHashMap<BSFixedString,BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo,BSTSmartPointerIntrusiveRefCount> >::BSTScrapHashMap<BSFixedString,BSTSmartPointer<BSScript::Internal:   bstscraphashmap.h:81
namespace f4m_142714bf0 {
// The two handles the object takes from the database.
struct DatabaseHandles_142714bf0
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_142714bf0
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_142714bf0 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438bda78;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject_142714bf0* BSTScrapHashMap_ctor(InitObject_142714bf0* self)
{
    self->vtable = &DAT_1438bda78;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_142714bf0 handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_142714bf0

// @f4 0x1427155b0
// std::unique_ptr<BSTObjectArena<BSFixedString,BSTObjectArenaScrapAlloc,32>,std::default_delete<BSTObjectArena<BSFixedString,BSTObjectArenaScrapAlloc,32> > >::~unique_ptr<BSTObjectArena<BSFixedString,BS   memory:1398
namespace f4m_1427155c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void BSTObjectArena_dtor_2(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_unique_ptr_dtor(void* apArg1)
{
    void* arg1 = *(void**)apArg1;
    if (arg1 != 0)
    {
        BSTObjectArena_dtor_2(arg1);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, arg1, 0);
    }
}
}   // namespace f4m_1427155c0

// @f4 0x142715600
// std::unique_ptr<BSTScrapHashMap<BSFixedString,unsigned int>,std::default_delete<BSTScrapHashMap<BSFixedString,unsigned int> > >::~unique_ptr<BSTScrapHashMap<BSFixedString,unsigned int>,std::default_de   memory:1398
namespace f4m_142715610 {
extern "C" {
    void ScrapHeap_Deallocate(void* param1, void* param2);
    void BSTScatterTableBase_dtor(void* param);
}

void std_unique_ptr_dtor_2(void* param) {
    void* rbx = *reinterpret_cast<void**>(param);

    if (rbx != nullptr) {
        void* sub_ptr = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(rbx) + 8);
        BSTScatterTableBase_dtor(sub_ptr);

        void* param1 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) - 8);
        void* param2 = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(rbx) - 8);
        ScrapHeap_Deallocate(param1, param2);
    }
}
}   // namespace f4m_142715610

// @f4 0x1427156a0
// BSScrapArray<BSScript::Internal::ReadableStringTable::StringEntry>::operator new   bsscraparray.h:93
namespace f4m_1427156b0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* ScrapHeap_Allocate(void* heap, void* data, uint32_t size);

extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void* BSScrapArray_op_new(void* self)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    void* result = ScrapHeap_Allocate(heap, (uint8_t*)self + 8, 8);
    if (result != nullptr) {
        *(void**)result = heap;
        result = (uint8_t*)result + 8;
    }
    return result;
}
}   // namespace f4m_1427156b0

// @f4 0x142715a70
// std::unique_ptr<BSScrapArray<BSScript::Internal::ReadableStringTable::StringEntry>,std::default_delete<BSScrapArray<BSScript::Internal::ReadableStringTable::StringEntry> > >::operator=   memory:1310
namespace f4m_142715a80 {
uint64_t std_default_delete_op_call(uint64_t, uint64_t);

uint64_t std_unique_ptr_op_assign(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    if (value1 == 0) {
        return arg1;
    }
    std_default_delete_op_call(arg1, value1);
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    return arg1;
}
}   // namespace f4m_142715a80

// @f4 0x142715aa0
// std::unique_ptr<BSTObjectArena<BSFixedString,BSTObjectArenaScrapAlloc,32>,std::default_delete<BSTObjectArena<BSFixedString,BSTObjectArenaScrapAlloc,32> > >::operator=   memory:1310
namespace f4m_142715ab0 {
extern "C" void BSTObjectArena_dtor_2(void* ptr);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct FUN_1401253a0_Struct {
    void* ptr;
};

extern "C" FUN_1401253a0_Struct* std_unique_ptr_op_assign_2(FUN_1401253a0_Struct* self)
{
    void* ptr = self->ptr;
    if (ptr != nullptr) {
        BSTObjectArena_dtor_2(ptr);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
        self->ptr = nullptr;
    }
    return self;
}
}   // namespace f4m_142715ab0

// @f4 0x142715b00
// std::unique_ptr<BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage,BSTObjectArenaScrapAlloc,1>,std::default_delete<BSTObjectArena<BSScript::Internal::ReadableStringTable::Str   memory:1310
namespace f4m_142715b10 {
extern "C" void BSTObjectArena_dtor(void* ptr);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct FUN_1401253a0_Struct {
    void* ptr;
};

extern "C" FUN_1401253a0_Struct* std_unique_ptr_op_assign_3(FUN_1401253a0_Struct* self)
{
    void* ptr = self->ptr;
    if (ptr != nullptr) {
        BSTObjectArena_dtor(ptr);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
        self->ptr = nullptr;
    }
    return self;
}
}   // namespace f4m_142715b10

// @f4 0x142715b60
// std::unique_ptr<BSTScrapHashMap<BSFixedString,unsigned int>,std::default_delete<BSTScrapHashMap<BSFixedString,unsigned int> > >::operator=   memory:1310
namespace f4m_142715b70 {
struct Heap;
struct TableStorage;

struct OwnedTable
{
    uint64_t tableMetadata;

    TableStorage* Storage()
    {
        return reinterpret_cast<TableStorage*>(this + 1);
    }

    Heap*& AllocationHeap()
    {
        return *(reinterpret_cast<Heap**>(this) - 1);
    }
};

void BSTScatterTableBase_dtor(TableStorage* storage);
void ScrapHeap_Deallocate(Heap* heap, void* allocation);

struct TableOwner
{
    OwnedTable* table;

    TableOwner* std_unique_ptr_op_assign_4();
};

TableOwner* TableOwner::std_unique_ptr_op_assign_4()
{
    OwnedTable* owned = table;
    if (owned)
    {
        BSTScatterTableBase_dtor(owned->Storage());
        Heap*& heap = owned->AllocationHeap();
        ScrapHeap_Deallocate(heap, &heap);
        table = 0;
    }
    return this;
}
}   // namespace f4m_142715b70

// @f4 0x142715db0
// std::default_delete<BSTObjectArena<BSFixedString,BSTObjectArenaScrapAlloc,32> >::operator()   memory:1149
namespace f4m_142715dc0 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void BSTObjectArena_dtor_2(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void std_default_delete_op_call_2(void* unused, void* object)
{
    if (object == nullptr)
        return;

    BSTObjectArena_dtor_2(object);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, object, false);
}
}   // namespace f4m_142715dc0

// @f4 0x142715e00
// std::default_delete<BSTScrapHashMap<BSFixedString,unsigned int> >::operator()   memory:1149
namespace f4m_142715e10 {
struct Block_142715e10 {
    void* owner;     // -8
};
void BSTScatterTableBase_dtor(void* member);
void ScrapHeap_Deallocate(void* heap, void* block);

// Destroys the object (its member at +8) and frees its block, which starts 8 bytes before it.
void std_default_delete_op_call_3(void* context, char* object)
{
    if (object) {
        BSTScatterTableBase_dtor(object + 8);
        void** block = reinterpret_cast<void**>(object - 8);
        ScrapHeap_Deallocate(*block, block);
    }
}
}   // namespace f4m_142715e10

// @f4 0x142715f90
// BSTScrapHashMap<BSFixedString,unsigned int>::`scalar deleting destructor'
namespace f4m_142715fa0 {
void BSTScatterTableBase_dtor(void* apArg1, int apArg2);
void ScrapHeap_Deallocate(void*, void*);

void* BSTScrapHashMap_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor((uint8_t*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0 && apArg1 != 0)
    {
        ScrapHeap_Deallocate(*(void**)((uint8_t*)apArg1 - 8), (uint8_t*)apArg1 - 8);
    }
    return apArg1;
}
}   // namespace f4m_142715fa0

// @f4 0x142716640
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:209
namespace f4m_142716650 {
struct RefCounted
{
    uint8_t unknown000[8];
    long refCount;
};

struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void BSFixedString_ctor_3(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void BSTScatterTableKernel_ConstructEntry_2(TargetObject* object, void* value, void* context, RefCounted** source)
{
    if (object == NULL)
        return;
    BSFixedString_ctor_3(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement(&(*source)->refCount);
    object->unknown010 = value;
}
}   // namespace f4m_142716650

// @f4 0x142716690
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatt   bstscattertable.h:209
namespace f4m_1427166a0 {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void BSFixedString_ctor_3(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void BSTScatterTableKernel_ConstructEntry(TargetObject* object, void* value, void* context, void** source)
{
    if (object == NULL)
        return;
    BSFixedString_ctor_3(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    object->unknown010 = value;
}
}   // namespace f4m_1427166a0

// @f4 0x1427168f0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatter   bstscattertable.h:1133
namespace f4m_142716900 {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_op_assign(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        BSTSmartPointer_op_assign(destination, &found->value);
    return result;
}
}   // namespace f4m_142716900

// @f4 0x142716e00
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:236
namespace f4m_142716e10 {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSFixedStringBSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSFixedStringBSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_142716e10

// @f4 0x142716e60
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatt   bstscattertable.h:236
namespace f4m_142716e70 {
// Hash-map bucket entry: a 0x10-byte value followed by the chain link (null marks a free bucket).
struct HashEntry
{
    uint8_t value[0x10];
    HashEntry* next;  // 0x10
};

// Hash-map bookkeeping: bucket count (power of two), free bucket count and the free-search cursor.
struct HashTable
{
    uint32_t unk00;
    uint32_t capacity;    // 0x04
    uint32_t freeCount;   // 0x08
    uint32_t freeCursor;  // 0x0c

    HashEntry* BSTScatterTableKernel_GetNewEntry(HashEntry* entries);
};

// Walks the cursor backwards to the next free bucket and takes it; returns null when none are left.
HashEntry* HashTable::BSTScatterTableKernel_GetNewEntry(HashEntry* entries)
{
    HashEntry* result = nullptr;
    if (freeCount)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeCursor = (freeCursor - 1) & mask;
            HashEntry* entry = entries + freeCursor;
            if (!entry->next)
                result = entry;
        } while (!result);
        --freeCount;
    }
    return result;
}
}   // namespace f4m_142716e70

// @f4 0x1427170c0
// BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage,BSTObjectArenaScrapAlloc,1>::PageEnd   bstobjectarena.h:66
namespace f4m_1427170d0 {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEnd(Obj* self) { return (Obj*)((char*)self + 0x1010); }
}   // namespace f4m_1427170d0

// @f4 0x142717130
// BSScript::Internal::VDescTable::QParamCount   bsscriptinternalvdesctable.h:53
namespace f4m_142717140 {
// The object this accessor reads from: a 64-bit field followed by the 16-bit value it returns.
struct Rec142717140 {
    uint64_t unk00;   // 0x00
    uint16_t unk08;   // 0x08
};

uint16_t Internal_VDescTable_QParamCount(Rec142717140* self)
{
    return self->unk08;
}
}   // namespace f4m_142717140

// @f4 0x142717140
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,unsigned int,BSTDefaultScrapScatterTable<BSFixedString,unsigned int> > >::QSize   bsthashmap.h:309
namespace f4m_142717150 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_142717150

// @f4 0x142717150
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScrapScatterTable<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeI   bsthashmap.h:309
namespace f4m_142717160 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_2(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_142717160

// @f4 0x142717170
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<   bstscattertable.h:1243
namespace f4m_142717180 {
// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint32_t SubtractDwordFieldsAt4And8_142717180(const uint32_t* fields) {
    return fields[1] - fields[2];
}
}   // namespace f4m_142717180

// @f4 0x142717180
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFi   bstscattertable.h:1243
namespace f4m_142717190 {
// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint32_t SubtractDwordFieldsAt4And8_142717190(const uint32_t* fields) {
    return fields[1] - fields[2];
}
}   // namespace f4m_142717190

// @f4 0x142717250
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFi   bstscattertable.h:916
namespace f4m_142717260 {
struct Entry {
    void* key;
    void* field_08;
    void* value;
};

struct Table {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

extern void BSCRC32_GenerateCRC(uint32_t* hash, void* key, int flags);
extern Entry* ScrapHeap_Allocate(void* allocator, size_t bytes, int alignment);
extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSTScatterTableKernel_SetAt_2(Table* table, Entry* entries, uint32_t hash, Entry* entry);

// Grows a hash table's entry array and reinserts the old entries.
void BSTScatterTableBase_Rehash(Table* table) {
    uint32_t oldCount = table->capacity;
    Entry* oldEntries = table->entries;
    uint32_t newCount = oldCount != 0 ? oldCount * 2 : 8;
    Entry* fresh = ScrapHeap_Allocate(table->allocator, newCount * sizeof(Entry), 16);
    table->capacity = newCount;
    table->field_08 = newCount;
    table->entries = fresh;
    table->field_0c = newCount;
    if (fresh != 0 && newCount != 0) {
        Entry* entry = fresh;
        uint32_t remaining = newCount;
        do {
            entry->value = 0;
            ++entry;
            --remaining;
        } while (remaining != 0);
    }
    if (oldEntries != 0) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCount;
        while (remaining != 0) {
            --remaining;
            if (entry->value != 0) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_2(table, table->entries, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->allocator, oldEntries);
    }
}
}   // namespace f4m_142717260

// @f4 0x142717320
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatter   bstscattertable.h:916
namespace f4m_142717330 {
struct Entry {
    void* key;
    void* field_08;
    void* value;
};

struct Table {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

extern void BSCRC32_GenerateCRC(uint32_t* hash, void* key, int flags);
extern Entry* ScrapHeap_Allocate(void* allocator, size_t bytes, int alignment);
extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSTScatterTableKernel_SetAt_3(Table* table, Entry* entries, uint32_t hash, Entry* entry);

// Grows a hash table's entry array and reinserts the old entries.
void BSTScatterTableBase_Rehash_3(Table* table) {
    uint32_t oldCount = table->capacity;
    Entry* oldEntries = table->entries;
    uint32_t newCount = oldCount != 0 ? oldCount * 2 : 8;
    Entry* fresh = ScrapHeap_Allocate(table->allocator, newCount * sizeof(Entry), 16);
    table->capacity = newCount;
    table->field_08 = newCount;
    table->entries = fresh;
    table->field_0c = newCount;
    if (fresh != 0 && newCount != 0) {
        Entry* entry = fresh;
        uint32_t remaining = newCount;
        do {
            entry->value = 0;
            ++entry;
            --remaining;
        } while (remaining != 0);
    }
    if (oldEntries != 0) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCount;
        while (remaining != 0) {
            --remaining;
            if (entry->value != 0) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_3(table, table->entries, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->allocator, oldEntries);
    }
}
}   // namespace f4m_142717330

// @f4 0x142717530
// BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage,BSTObjectArenaScrapAlloc,1>::Reserve   bstobjectarena.h:72
namespace f4m_142717540 {
struct Pool_142717540;

extern "C" void* BSTObjectArenaScrapAlloc_Allocate(Pool_142717540* pool, unsigned int size);

struct Block_142717540
{
    unsigned char data[0x1010];
    Block_142717540* next;
};

struct Pool_142717540
{
    unsigned char pad_0[0x10];
    Block_142717540** tail;
    Block_142717540* current;
    Block_142717540* recycled;
    unsigned char* cursor;
    Block_142717540* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc_142717540(Pool_142717540* pool)
{
    Block_142717540* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0x1010)
    {
        Block_142717540* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block_142717540*)BSTObjectArenaScrapAlloc_Allocate(pool, 0x1018);
        }
        if (fresh != 0)
        {
            Block_142717540** link = &fresh->next;
            *link = 0;
            Block_142717540** oldTail = pool->tail;
            *oldTail = fresh;
            pool->tail = link;
        }
        pool->current = fresh;
        pool->cursor = fresh->data;
        if (pool->first == 0)
        {
            pool->first = fresh;
        }
    }
    unsigned char* result = pool->cursor;
    ++pool->allocCount;
    pool->cursor = result + 0x1010;
    return result;
}
}   // namespace f4m_142717540

// @f4 0x1427175c0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatter   bstscattertable.h:1030
namespace f4m_1427175d0 {
// BSTScatterTableBase_ReserveImpl: gives an empty scatter table its first entry block: room for the requested count rounded up to a power
// of two (at most 31 doublings), taken from the table's allocator, with every entry marked free. Does nothing for a
// zero count or a table that already has entries. The table is a private stand-in of BSTScatterTable (field names
// after CommonLibF4 BSTHashMap.h) until include/ has the type.

class TableAllocator;

void* ScrapHeap_Allocate(TableAllocator* allocator, uint64_t size, uint32_t alignment);   // allocates a block

class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    void BSTScatterTableBase_ReserveImpl(uint32_t count);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    TableAllocator* allocator;
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_ReserveImpl(uint32_t count)
{
    if (count && !entries && !capacity)
    {
        uint32_t newCapacity = 1;
        uint32_t doublings = 31;
        while (newCapacity < count && doublings--)
            newCapacity *= 2;
        entries = static_cast<Entry*>(ScrapHeap_Allocate(allocator, newCapacity * sizeof(Entry), 0x10));
        if (entries)
        {
            capacity = newCapacity;
            freeCount = newCapacity;
            freeIndex = newCapacity;
            Entry* entry = entries;
            for (uint32_t left = newCapacity; left; --left)
            {
                entry->next = 0;
                ++entry;
            }
        }
    }
}
}   // namespace f4m_1427175d0

// @f4 0x1427176a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:370
namespace f4m_1427176b0 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1427176b0

// @f4 0x1427177f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatt   bstscattertable.h:370
namespace f4m_142717800 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_3(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_142717800

// @f4 0x142717ab0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFi   bstscattertable.h:1120
namespace f4m_142717ac0 {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table as far as this function needs it: the key and the next entry of the chain.
struct ScatterEntry_142717ac0
{
	unsigned __int64 m_key;           // 00
	ScatterEntry_142717ac0* m_next;   // 08
};

// A scatter (open hash) table keyed by an eight-byte value, its entries at +0x20.
struct ScatterTable_142717ac0
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry_142717ac0* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry_142717ac0* m_entries;     // 20

	// Places the key in the entries: 0 when the table is full (the table is grown and the call repeated), 1 when
	// inserted, otherwise already present. The value and the flag are not read by this table kind.
	int BSTScatterTableKernel_SetAtIfNotPresent(ScatterEntry_142717ac0* a_entries, unsigned int a_hash, const unsigned __int64& a_key,
		void* a_value, bool* a_inserted);
	void BSTScatterTableBase_Rehash();  // grows the table

	bool BSTScatterTableBase_SetAtIfNotPresentImpl_4(const unsigned __int64& a_key, void* a_value);
};

// The key's CRC-32 hash.
inline unsigned int HashKey(const unsigned __int64& a_key)
{
	unsigned int hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	return hash;
}

// Inserts the key with its value, growing the table while it is full; true when the key was new.
bool ScatterTable_142717ac0::BSTScatterTableBase_SetAtIfNotPresentImpl_4(const unsigned __int64& a_key, void* a_value)
{
	unsigned int hash = HashKey(a_key);
	bool inserted;
	int result;
	while ((result = BSTScatterTableKernel_SetAtIfNotPresent(m_entries, hash, a_key, a_value, &inserted)) == 0)
		BSTScatterTableBase_Rehash();
	return result == 1;
}
}   // namespace f4m_142717ac0

// @f4 0x142717bf0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatter   bstscattertable.h:1077
namespace f4m_142717c00 {
struct HashMap_142717c00
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_142717c00* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_3(HashMap_142717c00* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_142717c00* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_3(map);
}
}   // namespace f4m_142717c00

// @f4 0x142717c80
// BSTArray<BSScript::Internal::ReadableStringTable::StringEntry,BSScrapArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_142717c90 {
// The block of a BSTArray taken from a thread's scrap heap.  src: PC_PDB_2019 (class name)
class BSScrapArrayAllocator
{
public:
    // src: PC_PDB_2019
    bool Allocate(uint32_t count, uint32_t itemSize);
    // src: PC_PDB_2019
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

    uint64_t unk00;
    void* data;
    uint32_t capacity;
};

// src: PC_PDB_2019 (class name)
class BSFixedString
{
public:
    // src: PC_PDB_2019
    ~BSFixedString();

    uint64_t unk00;
};

class BSScript
{
public:
    class Internal
    {
    public:
        class ReadableStringTable
        {
        public:
            // An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
            class StringEntry
            {
            public:
                uint64_t unk00;
                BSFixedString unk08;
            };
        };
    };
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

private:
    // src: PC_PDB_2019
    void ConstructDefaultItems(uint32_t index, uint32_t count);
    // src: PC_PDB_2019
    void DestructItems(uint32_t index, uint32_t count);
};

// Sets the element count, growing the block and building or destroying elements as needed.
// src: PC_PDB_2019 0x142717c90
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > this->capacity) {
        if (this->capacity == 0) {
            result = this->Allocate(newSize, sizeof(T));
        } else {
            result = this->Reallocate(newSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize < size) {
        DestructItems(newSize, size - newSize);
    } else {
        ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}

template bool BSTArray<BSScript::Internal::ReadableStringTable::StringEntry, BSScrapArrayAllocator>::SetSize(uint32_t);
}   // namespace f4m_142717c90

// @f4 0x142717e10
// std::unique_ptr<BSTObjectArena<BSFixedString,BSTObjectArenaScrapAlloc,32>,std::default_delete<BSTObjectArena<BSFixedString,BSTObjectArenaScrapAlloc,32> > >::_Delete   memory:1442
namespace f4m_142717e20 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

class Payload_FUN_1400390c0
{
public:
    ~Payload_FUN_1400390c0() throw();

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }

    char pad[8];
};

class Holder_142717e20
{
public:
    ~Holder_142717e20() throw()
    {
        if (object)
            delete object;
    }

    Payload_FUN_1400390c0* object;
};

void std_unique_ptr_Delete(Holder_142717e20* self)
{
    self->~Holder_142717e20();
}
}   // namespace f4m_142717e20

// @f4 0x142717e60
// std::unique_ptr<BSTScrapHashMap<BSFixedString,unsigned int>,std::default_delete<BSTScrapHashMap<BSFixedString,unsigned int> > >::_Delete   memory:1442
namespace f4m_142717e70 {
extern "C" {
    void ScrapHeap_Deallocate(void* param1, void* param2);
    void BSTScatterTableBase_dtor(void* param);
}

void std_unique_ptr_Delete_2(void* param) {
    void* rbx = *reinterpret_cast<void**>(param);

    if (rbx != nullptr) {
        void* sub_ptr = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(rbx) + 8);
        BSTScatterTableBase_dtor(sub_ptr);

        void* param1 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) - 8);
        void* param2 = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(rbx) - 8);
        ScrapHeap_Deallocate(param1, param2);
    }
}
}   // namespace f4m_142717e70

// @f4 0x142717ee0
// std::unique_ptr<BSScrapArray<BSScript::Internal::ReadableStringTable::StringEntry>,std::default_delete<BSScrapArray<BSScript::Internal::ReadableStringTable::StringEntry> > >::reset   memory:1432
namespace f4m_142717ef0 {
struct Holder_142717ef0 {
    void* object;
};
void std_default_delete_op_call(Holder_142717ef0* holder, void* object);

// Replaces the held object, releasing the old one through std_default_delete_op_call.
void std_unique_ptr_reset_3(Holder_142717ef0* holder, void* object)
{
    void* old = holder->object;
    if (object != old) {
        if (old) {
            std_default_delete_op_call(holder, old);
        }
        holder->object = object;
    }
}
}   // namespace f4m_142717ef0

// @f4 0x142717f10
// std::unique_ptr<BSTObjectArena<BSFixedString,BSTObjectArenaScrapAlloc,32>,std::default_delete<BSTObjectArena<BSFixedString,BSTObjectArenaScrapAlloc,32> > >::reset   memory:1432
namespace f4m_142717f20 {
extern "C" void BSTObjectArena_dtor_2(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_140b09510_Struct
{
    void* unk00;
};

extern "C" void std_unique_ptr_reset_2(FUN_140b09510_Struct* self, void* param_rdx)
{
    void* rbx = self->unk00;
    if (param_rdx == rbx) {
        return;
    }
    if (rbx != nullptr) {
        BSTObjectArena_dtor_2(rbx);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, rbx, false);
    }
    self->unk00 = param_rdx;
}
}   // namespace f4m_142717f20

// @f4 0x142717f80
// std::unique_ptr<BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage,BSTObjectArenaScrapAlloc,1>,std::default_delete<BSTObjectArena<BSScript::Internal::ReadableStringTable::Str   memory:1432
namespace f4m_142717f90 {
extern "C" void BSTObjectArena_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_140b09510_Struct
{
    void* unk00;
};

extern "C" void std_unique_ptr_reset(FUN_140b09510_Struct* self, void* param_rdx)
{
    void* rbx = self->unk00;
    if (param_rdx == rbx) {
        return;
    }
    if (rbx != nullptr) {
        BSTObjectArena_dtor(rbx);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, rbx, false);
    }
    self->unk00 = param_rdx;
}
}   // namespace f4m_142717f90

// @f4 0x142717ff0
// std::unique_ptr<BSTScrapHashMap<BSFixedString,unsigned int>,std::default_delete<BSTScrapHashMap<BSFixedString,unsigned int> > >::reset   memory:1432
namespace f4m_142718000 {
struct Object_142718000 {
    char pad00[8];
    char member[8];  // 08
};
void BSTScatterTableBase_dtor(void* member);
void ScrapHeap_Deallocate(void* heap, void* block);

// Replaces the held object, deleting the old one (BSTScatterTableBase_dtor, then its block 8 bytes before it).
void std_unique_ptr_reset_4(Object_142718000** holder, Object_142718000* object)
{
    Object_142718000* old = *holder;
    if (object != old) {
        if (old) {
            BSTScatterTableBase_dtor(old->member);
            char* block = reinterpret_cast<char*>(old) - 8;
            ScrapHeap_Deallocate(*reinterpret_cast<void**>(block), block);
        }
        *holder = object;
    }
}
}   // namespace f4m_142718000
