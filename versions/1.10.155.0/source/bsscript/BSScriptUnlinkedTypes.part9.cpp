#include "f4_common.h"
#include <algorithm>
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x142790010
// ClearArray<BSScript::UnlinkedTypes::FunctionDebugInfo,BSScrapArrayAllocator>   bstarrayalg.h:137
namespace f4m_142790020 {
struct Object_142790020 {
    char pad00[8];
    void* data;      // 08
    char pad10[8];
    uint32_t count;  // 18
};
void BSTArray_ForEach(Object_142790020* object, void** result);
void BSScrapArrayAllocator_Deallocate(Object_142790020* object);

// Runs BSTArray_ForEach, then, when there is data, frees it (BSScrapArrayAllocator_Deallocate) if asked and empties the object.
void ClearArray_f(Object_142790020* object, bool release)
{
    void* result;
    BSTArray_ForEach(object, &result);
    if (object->data) {
        if (release) {
            BSScrapArrayAllocator_Deallocate(object);
        }
        object->count = 0;
    }
}
}   // namespace f4m_142790020

// @f4 0x142790050
// ClearArray<BSScript::UnlinkedTypes::PropertyGroupInfo,BSScrapArrayAllocator>   bstarrayalg.h:137
namespace f4m_142790060 {
struct OwnedObject;

struct ObjectList_142790060 {
    void* unk00;
    BSTArrayHeapAllocator allocator;   // 0x08
    BSTArrayBase base;                 // 0x18
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void UnlinkedTypes_PropertyGroupInfo_dtor(OwnedObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, OwnedObject* object, int mode);
void BSScrapArrayAllocator_Deallocate(void* array);

void ClearArray_2(ObjectList_142790060* list, bool release)
{
    OwnedObject** cursor;
    if (list->base.size == 0)
        cursor = 0;
    else
        cursor = (OwnedObject**)list->allocator.data;
    OwnedObject** end;
    if (list->base.size == 0)
        end = 0;
    else
        end = (OwnedObject**)list->allocator.data + list->base.size;
    for (; cursor != end; ++cursor) {
        OwnedObject* object = *cursor;
        if (object != 0) {
            UnlinkedTypes_PropertyGroupInfo_dtor(object);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
        }
    }
    if (list->allocator.data != 0) {
        if (release)
            BSScrapArrayAllocator_Deallocate(list);
        list->base.size = 0;
    }
}
}   // namespace f4m_142790060

// @f4 0x142790120
// ClearArray<BSScript::UnlinkedTypes::StructOrderInfo,BSScrapArrayAllocator>   bstarrayalg.h:137
namespace f4m_142790130 {
struct OwnedObject;

struct ObjectList_142790130 {
    void* unk00;
    BSTArrayHeapAllocator allocator;   // 0x08
    BSTArrayBase base;                 // 0x18
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void UnlinkedTypes_StructOrderInfo_dtor(OwnedObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, OwnedObject* object, int mode);
void BSScrapArrayAllocator_Deallocate(void* array);

void ClearArray_3(ObjectList_142790130* list, bool release)
{
    OwnedObject** cursor;
    if (list->base.size == 0)
        cursor = 0;
    else
        cursor = (OwnedObject**)list->allocator.data;
    OwnedObject** end;
    if (list->base.size == 0)
        end = 0;
    else
        end = (OwnedObject**)list->allocator.data + list->base.size;
    for (; cursor != end; ++cursor) {
        OwnedObject* object = *cursor;
        if (object != 0) {
            UnlinkedTypes_StructOrderInfo_dtor(object);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
        }
    }
    if (list->allocator.data != 0) {
        if (release)
            BSScrapArrayAllocator_Deallocate(list);
        list->base.size = 0;
    }
}
}   // namespace f4m_142790130

// @f4 0x142790370
// BSTArray<BSScript::UnlinkedTypes::PropertyGroupInfo *,BSScrapArrayAllocator>::ForEach<BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::PropertyGroupInfo> >   bstarray.h:676
namespace f4m_142790380 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

class ScrapHeap;

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* pBlock, bool alignedBlock);
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// src: PC_PDB_2019 (class and member names)
class ScrapHeap {
public:
    void Deallocate(void* pBlock);
};

// The scrap-heap block of a BSTArray: its heap, then the data and capacity.  src: PC_PDB_2019 (class name)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    uint32_t capacity;
};

namespace BSContainer {
    // Deletes each element it visits.  src: PC_PDB_2019 (class name)
    template <class T>
    struct ArrayElementDeleter {
        ForEachResult operator()(T*& arpElement)
        {
            delete arpElement;
            return Continue;
        }
    };
}

namespace BSScript {
    namespace UnlinkedTypes {
        // src: PC_PDB_2019 (class name and destructor)
        struct PropertyGroupInfo {
            ~PropertyGroupInfo();

            static void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }
        };
    }
}

// src: PC_PDB_2019 0x142790380
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BSScript::UnlinkedTypes::PropertyGroupInfo*, BSScrapArrayAllocator>::ForEach(BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::PropertyGroupInfo>&);
}   // namespace f4m_142790380

// @f4 0x142790400
// BSTArray<BSScript::UnlinkedTypes::StructOrderInfo *,BSScrapArrayAllocator>::ForEach<BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::StructOrderInfo> >   bstarray.h:676
namespace f4m_142790410 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// A BSTArray block taken from a scrap heap.  src: modding community (Buffout 4 PDB)
class ScrapHeap;
// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

namespace BSScript {
namespace UnlinkedTypes {
// The member order of a script struct being loaded.  src: modding community (Buffout 4 PDB)
struct StructOrderInfo {
    ~StructOrderInfo() { UnlinkedTypes_StructOrderInfo_dtor(); }

    // BSScript::UnlinkedTypes::StructOrderInfo::~StructOrderInfo  // src: modding community (Buffout 4 PDB)
    void UnlinkedTypes_StructOrderInfo_dtor();

    static void operator delete(void* memory) { GetMemoryManager().Deallocate(memory, false); }

    void* data;
};
}
}

// Deletes every item of the array.
template <>
template <>
BSContainer::ForEachResult BSTArray<BSScript::UnlinkedTypes::StructOrderInfo*, BSScrapArrayAllocator>::ForEach<BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::StructOrderInfo> >(
    BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::StructOrderInfo>& functor)
{
    for (BSScript::UnlinkedTypes::StructOrderInfo*& item : *this) {
        if (functor(item) == BSContainer::kStop) {
            return BSContainer::kStop;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_142790410

// @f4 0x142790790
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::ObjStruct *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:962
namespace f4m_1427907a0 {
// Clears a table of owned entries: destroys each live entry's object and key,
// then frees the entry block when asked to.
// src: reasoned name (table clear)

struct OwnedObject;
struct RefSlot;

void BSTScatterTableBase_dtor_9(void*);
void BSTScatterTableBase_dtor_7(void*);
void BSTScatterTableBase_dtor_6(void*);
void MemoryManager_Deallocate(void*, OwnedObject*, int);
void MemoryManager_UpdateInitState(void*, int*);
void ScrapHeap_Deallocate(void*, void*);
void BSFixedString_dtor(RefSlot*);

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

struct EntryObject_1427907a0 {
    uint64_t unk00;
    uint8_t unk08[0x30];  // 0x08
    uint8_t unk38[0x30];  // 0x38
    uint8_t unk68[0x20];  // 0x68
};

struct Entry_1427907a0 {
    RefSlot* key;                 // 0x00
    EntryObject_1427907a0* object;  // 0x08
    int64_t unk10;                // 0x10
};

struct Table_1427907a0 {
    uint32_t unk00;                // 0x00
    uint32_t count;                // 0x04
    uint32_t unk08;                // 0x08
    uint32_t unk0c;                // 0x0c
    uint32_t unk10;                // 0x10
    uint32_t unk14;                // 0x14
    void* allocator;               // 0x18
    Entry_1427907a0* entries;      // 0x20
};

int BSTScatterTableBase_KillTable_3(Table_1427907a0* table, void* unused, bool freeAll)
{
    Entry_1427907a0* entry = table->entries;
    if (entry != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->unk10 != 0) {
                    EntryObject_1427907a0* object = entry->object;
                    if (object != 0) {
                        BSTScatterTableBase_dtor_9(object->unk68);
                        BSTScatterTableBase_dtor_7(object->unk38);
                        BSTScatterTableBase_dtor_6(object->unk08);
                        if (DAT_1438cce00 != 2) {
                            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                        }
                        MemoryManager_Deallocate(&DAT_1438cc980, (OwnedObject*)object, 0);
                    }
                    entry->unk10 = 0;
                    BSFixedString_dtor((RefSlot*)entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeAll) {
            ScrapHeap_Deallocate(table->allocator, table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->unk08 = table->count;
    table->unk0c = table->count;
    return table->count;
}
}   // namespace f4m_1427907a0

// @f4 0x1427918e0
// BSTArray<BSScript::UnlinkedTypes::FunctionDebugInfo *,BSScrapArrayAllocator>::~BSTArray<BSScript::UnlinkedTypes::FunctionDebugInfo *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1427918f0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1427918f0

// @f4 0x142791910
// BSTArray<BSScript::UnlinkedTypes::PropertyGroupInfo *,BSScrapArrayAllocator>::~BSTArray<BSScript::UnlinkedTypes::PropertyGroupInfo *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_142791920 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_3();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_3()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_142791920

// @f4 0x142791940
// BSTArray<BSScript::UnlinkedTypes::StructOrderInfo *,BSScrapArrayAllocator>::~BSTArray<BSScript::UnlinkedTypes::StructOrderInfo *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_142791950 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_4();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_4()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_142791950

// @f4 0x142791f50
// BSScript::UnlinkedTypes::ObjStruct::~ObjStruct
namespace f4m_142791f60 {
struct Object_142791f60 {
    char pad00[8];
    char a[0x30];   // 08
    char b[0x30];   // 38
    char c[1];      // 68
};
void BSTScatterTableBase_dtor_9(void* member);
void BSTScatterTableBase_dtor_7(void* member);
void BSTScatterTableBase_dtor_6(void* member);

// Tears down the members at +0x68, +0x38 and +8.
void UnlinkedTypes_ObjStruct_dtor(Object_142791f60* object)
{
    BSTScatterTableBase_dtor_9(object->c);
    BSTScatterTableBase_dtor_7(object->b);
    BSTScatterTableBase_dtor_6(object->a);
}
}   // namespace f4m_142791f60

// @f4 0x142792130
// BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::PropertyGroupInfo>::operator()   bstarrayalg.h:114
namespace f4m_142792140 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void UnlinkedTypes_PropertyGroupInfo_dtor(void*, void*);

int BSContainer_ArrayElementDeleter_op_call(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        UnlinkedTypes_PropertyGroupInfo_dtor(apArg2, apArg2);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg2, 0);
    }
    return 1;
}
}   // namespace f4m_142792140

// @f4 0x142792180
// BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::StructOrderInfo>::operator()   bstarrayalg.h:114
namespace f4m_142792190 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void UnlinkedTypes_StructOrderInfo_dtor(void*, void*);

int BSContainer_ArrayElementDeleter_op_call_2(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        UnlinkedTypes_StructOrderInfo_dtor(apArg2, apArg2);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg2, 0);
    }
    return 1;
}
}   // namespace f4m_142792190

// @f4 0x1427921d0
// BSContainer::HashMapDeleter<BSFixedString,BSScript::UnlinkedTypes::ObjStruct *>::operator()   bsthashmaputils.h:36
namespace f4m_1427921e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct Object_1427921e0 {
    char pad00[8];
    char a[0x30];  // 08
    char b[0x30];  // 38
    char c[8];     // 68
};
void BSTScatterTableBase_dtor_9(void* member);
void BSTScatterTableBase_dtor_7(void* member);
void BSTScatterTableBase_dtor_6(void* member);

// Deletes the object (members at +0x68, +0x38, +8, then the block on the engine heap); always 1.
uint32_t BSContainer_HashMapDeleter_op_call(void* a, void* b, Object_1427921e0* object)
{
    if (object) {
        BSTScatterTableBase_dtor_9(object->c);
        BSTScatterTableBase_dtor_7(object->b);
        BSTScatterTableBase_dtor_6(object->a);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return 1;
}
}   // namespace f4m_1427921e0

// @f4 0x1427928c0
// BSScript::UnlinkedTypes::FunctionDebugInfo::`scalar deleting destructor'
namespace f4m_1427928d0 {
struct MemoryManager;
struct FixedString;
struct BufferStorage;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSScrapArrayAllocator_Deallocate(BufferStorage* storage) throw();
void BSTArrayBase_dtor(uint32_t* count) throw();
void BSFixedString_dtor(FixedString* string) throw();
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct FixedString
{
    const char* text;

    __forceinline ~FixedString() throw()
    {
        BSFixedString_dtor(this);
    }
};

struct BufferStorage
{
    void* allocator;
    void* buffer;
    uint32_t capacity;
};

struct BufferArray
{
    BufferStorage storage;
    uint32_t count;

    __forceinline ~BufferArray() throw()
    {
        if (storage.buffer)
        {
            BSScrapArrayAllocator_Deallocate(&storage);
            count = 0;
        }
        BSTArrayBase_dtor(&count);
    }
};

struct StringBufferRecord
{
    void* dispatchTable;
    FixedString name;
    FixedString type;
    FixedString path;
    BufferArray buffers;

    __forceinline ~StringBufferRecord() throw() {}
    StringBufferRecord* UnlinkedTypes_FunctionDebugInfo_scalar_deleting_destructor(uint32_t flags);
};

StringBufferRecord* StringBufferRecord::UnlinkedTypes_FunctionDebugInfo_scalar_deleting_destructor(uint32_t flags)
{
    this->StringBufferRecord::~StringBufferRecord();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1427928d0

// @f4 0x142792ad0
// BSScript::UnlinkedTypes::ObjStruct::`scalar deleting destructor'
namespace f4m_142792ae0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct TableAllocator;
struct TableEntry;

struct StateTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextSlot;
    const TableEntry* sentinel;
    TableAllocator* allocator;
    TableEntry* entries;
    uint64_t tableState;
};

void BSTScatterTableBase_dtor_9(StateTable* table);
void BSTScatterTableBase_dtor_6(StateTable* table);
void BSTScatterTableBase_dtor_7(StateTable* table);

struct RenderState
{
    const void* vtable;
    StateTable primary;
    StateTable secondary;
    StateTable auxiliary;

    RenderState* UnlinkedTypes_ObjStruct_scalar_deleting_destructor(uint32_t flags);
};

RenderState* RenderState::UnlinkedTypes_ObjStruct_scalar_deleting_destructor(uint32_t flags)
{
    BSTScatterTableBase_dtor_9(&auxiliary);
    BSTScatterTableBase_dtor_7(&secondary);
    BSTScatterTableBase_dtor_6(&primary);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_142792ae0

// @f4 0x142792ba0
// BSScript::UnlinkedTypes::PropertyGroupInfo::`scalar deleting destructor'
namespace f4m_142792bb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void UnlinkedTypes_PropertyGroupInfo_dtor(void*, int);

void* UnlinkedTypes_PropertyGroupInfo_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    UnlinkedTypes_PropertyGroupInfo_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142792bb0

// @f4 0x142792c00
// BSScript::UnlinkedTypes::StructOrderInfo::`scalar deleting destructor'
namespace f4m_142792c10 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

class StringTableRecord
{
public:
    StringTableRecord* UnlinkedTypes_StructOrderInfo_scalar_deleting_destructor(uint32_t deleteFlags);
};

void UnlinkedTypes_StructOrderInfo_dtor(StringTableRecord* record);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

StringTableRecord* StringTableRecord::UnlinkedTypes_StructOrderInfo_scalar_deleting_destructor(uint32_t deleteFlags)
{
    UnlinkedTypes_StructOrderInfo_dtor(this);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_142792c10

// @f4 0x142792d30
// BSTArray<BSScript::UnlinkedTypes::PropertyGroupInfo *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_142792d40 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_142792d40

// @f4 0x142792d60
// BSTArray<BSScript::UnlinkedTypes::StructOrderInfo *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_142792d70 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_2(bool enable);
};

void NiCamera::BSTArray_Clear_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_142792d70
