#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include "BSFixedString.h"
#include <string.h>
#include <cstdint>
#include "MemoryManager.h"
#include <new>
#include <type_traits>
#include <stddef.h>
#include <atomic>
#include "BSSpinLock.h"
#include <emmintrin.h>
#include "NiPoint3.h"
#include <ctype.h>
#include <wctype.h>

// @f4 0x141b72fd0
// Find<BSTEventSink<BSResource::ArchiveRegisteredEvent> *,ArrayEqualFunctor<BSTEventSink<BSResource::ArchiveRegisteredEvent> *,BSTEventSink<BSResource::ArchiveRegisteredEvent> *>,BSTArrayHeapAllocator,B   bstarrayalg.h:197
namespace f4m_141b72fe0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141b72fe0

// @f4 0x141b73020
// Find<BSTEventSink<BSResource::ArchiveRegisteredEvent> *,BSTArrayHeapAllocator,BSTEventSink<BSResource::ArchiveRegisteredEvent> *>   bstarrayalg.h:220
namespace f4m_141b73030 {
class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    int32_t GetItemIndex(void* const& item) const;
};

int32_t BSTPointerArray::GetItemIndex(void* const& item) const
{
    int32_t index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i) {
        if (static_cast<void**>(data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141b73030

// @f4 0x141b73250
// Find<BSResource::SDirectory2::Cursor *,ArrayEqualFunctor<BSResource::SDirectory2::Cursor *,BSResource::SDirectory2::Cursor *>,BSTArrayHeapAllocator,BSResource::SDirectory2::Cursor *>   bstarrayalg.h:197
namespace f4m_141b73260 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_5(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141b73260

// @f4 0x141b732a0
// Find<BSResource::SDirectory2::Cursor *,BSTArrayHeapAllocator,BSResource::SDirectory2::Cursor *>   bstarrayalg.h:220
namespace f4m_141b732b0 {
struct BSResource_SDirectory2_Cursor;  // BSResource::SDirectory2::Cursor

// BSTArray<BSResource::SDirectory2::Cursor*, BSTArrayHeapAllocator>
struct BSResource_SDirectory2_CursorPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSResource_SDirectory2_CursorPtrArray& array, BSResource_SDirectory2_Cursor*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSResource_SDirectory2_Cursor**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141b732b0

// @f4 0x141b733a0
// IsInArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *,ArrayEqualFunctor<BSTEventSink<BSResource::ArchiveRegisteredEvent> *,BSTEventSink<BSResource::ArchiveRegisteredEvent> *>,BSTArrayHeapAlloca   bstarrayalg.h:305
namespace f4m_141b733b0 {
struct BSTEventSinkBSResource_ArchiveRegisteredEvent;  // BSTEventSink<BSResource::ArchiveRegisteredEvent>

// BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_ArchiveRegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSResource::ArchiveRegisteredEvent>*, BSTEventSink<BSResource::ArchiveRegisteredEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSResource_ArchiveRegisteredEventEqualFunctor {
    bool operator()(const BSTEventSinkBSResource_ArchiveRegisteredEvent* a, const BSTEventSinkBSResource_ArchiveRegisteredEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSResource_ArchiveRegisteredEventPtrArray& array, BSTEventSinkBSResource_ArchiveRegisteredEvent*& key, BSTEventSinkBSResource_ArchiveRegisteredEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSResource_ArchiveRegisteredEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141b733b0

// @f4 0x141b73400
// IsInArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *,BSTArrayHeapAllocator,BSTEventSink<BSResource::ArchiveRegisteredEvent> *>   bstarrayalg.h:310
namespace f4m_141b73410 {
namespace BSResource
{
// An archive that has just been registered with the resource manager.
struct ArchiveRegisteredEvent
{
};
}

// Base of every event sink; only a vtable and the event type matter here.  src: PDB 1.10.155
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

typedef BSTEventSink<BSResource::ArchiveRegisteredEvent> ArchiveSink;

// Heap-backed array of archive event sinks; the shared base supplies the element count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// IsInArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *>  // src: PDB 1.10.155
bool IsInArray_f(const SinkArray* arArray, ArchiveSink* const* arValue)
{
    uint32_t iSize = arArray->size;
    int foundIndex = -1;
    uint32_t index = 0;

    if (iSize == 0)
        goto done;
    size_t byteOffset = 0;
scan:
    if (foundIndex != -1)
        goto done;
    if (*(ArchiveSink**)((char*)arArray->data + byteOffset) == *arValue)
        foundIndex = (int)index;
    ++index;
    byteOffset += sizeof(ArchiveSink*);
    if (index < iSize)
        goto scan;
done:
    return foundIndex != -1;
}
}   // namespace f4m_141b73410

// @f4 0x141b73970
// BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager,BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry,BSResource::ID,4096>,16>::BPTree<BSResource::Archive2::Index::Pager,BSBTreeFile::PGFSEDL<   bstbtreefile.h:784
namespace f4m_141b73980 {
// src: reasoned name
struct Owner;

// A 0x1000-byte block whose last dword holds flags.  src: reasoned name
struct Block {
    char unknown000[0xffc];
    uint32_t flags;
};

bool BSBTreeFile_MemoryPager_AcquireRoot(Owner* owner, Block** block, void** cursor, uint32_t* isNew);

// The walk position.  src: reasoned name
struct WalkState141b73980 {
    Block* block;
    void* cursor;
    WalkState141b73980() : block(0) {}
};

// Walks an owner's blocks.  src: reasoned name
struct BlockWalker141b73980 {
    Owner* owner;
    WalkState141b73980 state;
    uint32_t index;
    uint32_t count;

    BlockWalker141b73980(Owner* owner);
};

BlockWalker141b73980::BlockWalker141b73980(Owner* owner)
    : owner(owner), index(0), count(0)
{
    state.cursor = 0;
    Block* first = 0;
    uint32_t isNew = 0;
    bool found = BSBTreeFile_MemoryPager_AcquireRoot(this->owner, &first, &state.cursor, &isNew);
    state.block = first;
    if (isNew)
        first->flags = 0x80000000;
    count += found;
}
}   // namespace f4m_141b73980

// @f4 0x141b739e0
// BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141b739f0 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_141b739f0

// @f4 0x141b73a60
// BSTArray<BSResource::SDirectory2::Cursor *,BSTArrayHeapAllocator>::BSTArray<BSResource::SDirectory2::Cursor *,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_141b73a70 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_ctor_5(PointerEntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_141b73a70

// @f4 0x141b73b50
// BSTEventSource<BSResource::ArchiveRegisteredEvent>::BSTEventSource<BSResource::ArchiveRegisteredEvent>   bstevent.h:126
namespace f4m_141b73b60 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141B73B60 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141B73B60();
};

// Starts unlocked with empty lists.
LockedLists141B73B60::LockedLists141B73B60() : flag(false)
{
}
}   // namespace f4m_141b73b60

// @f4 0x141b73d10
// BSTObjectArena<BSResource::Archive2::Index::Entry,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BSResource::Archive2::Index::Entry,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_141b73d20 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_141b73d20

// @f4 0x141b73df0
// BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSResource::ID *,BSResource::Archive2::Index::NameIDAccess> >::BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSResource::ID *,BSRe   bstsmallindexscattertable.h:207
namespace f4m_141b73e00 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)
extern char BSTSmallIndexScatterTableUtil_uiInvalidTableA;      // shared empty bucket storage

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);
void BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(void* data, uint32_t count);
uint32_t RoundUpToPowerOfTwo(uint32_t v);

inline void* Allocate_141b73e00(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

inline uint32_t Capacity_141b73e00(uint32_t n)
{
    return n > 2 ? RoundUpToPowerOfTwo(n) : 2;
}

struct Table_141b73e00
{
    uint64_t pad0;
    void* data;         // 0x08
    uint32_t capacity;  // 0x10
    uint32_t mask;      // 0x14
    uint32_t capacity2; // 0x18
    uint32_t mask2;     // 0x1c
};

Table_141b73e00* BSTSmallIndexScatterTable_ctor(Table_141b73e00* self, uint16_t count)
{
    void* storage;
    if (count != 0) {
        uint32_t n = Capacity_141b73e00(count);
        storage = Allocate_141b73e00((uint64_t)n * 4);
    } else {
        storage = &BSTSmallIndexScatterTableUtil_uiInvalidTableA;
    }
    self->data = storage;
    uint32_t cap = Capacity_141b73e00(count);
    self->capacity = cap;
    self->mask = cap - 1;
    self->capacity2 = cap;
    self->mask2 = cap - 1;
    if (self->data != &BSTSmallIndexScatterTableUtil_uiInvalidTableA)
        BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(self->data, cap);
    return self;
}
}   // namespace f4m_141b73e00

// @f4 0x141b74e60
// BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141b74e70 {
struct BSTEventSinkBSResource_ArchiveRegisteredEvent;  // BSTEventSink<BSResource::ArchiveRegisteredEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_ArchiveRegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSResource_ArchiveRegisteredEventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141b74e70

// @f4 0x141b74f60
// BSTArray<BSResource::SDirectory2::Cursor *,BSTArrayHeapAllocator>::~BSTArray<BSResource::SDirectory2::Cursor *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141b74f70 {
struct BSResource_SDirectory2_Cursor;  // BSResource::SDirectory2::Cursor
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSResource::SDirectory2::Cursor*, BSTArrayHeapAllocator>
struct BSResource_SDirectory2_CursorPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_5();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSResource_SDirectory2_CursorPtrArray::BSTArray_dtor_5()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141b74f70

// @f4 0x141b759b0
// BSTSmartPointer<BSResource::AsyncStream,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_141b759c0 {
struct RefCounted_141b759c0 {
    virtual void Release(int flag);
    uint8_t unk08[4];
    volatile long refCount;
};

extern "C" RefCounted_141b759c0** BSTSmartPointer_op_assign_3(RefCounted_141b759c0** self, RefCounted_141b759c0** other)
{
    RefCounted_141b759c0* r9 = *other;
    RefCounted_141b759c0* r8 = *self;
    if (r9 != r8) {
        if (r9 != nullptr) {
            long eax = r9->refCount;
            long edx;
            do {
                edx = eax;
                long ecx = eax + 0x1000;
                eax = _InterlockedCompareExchange(&r9->refCount, ecx, eax);
            } while (eax != edx);
        }
        *self = r9;
        if (r8 != nullptr) {
            long eax = r8->refCount;
            long edx;
            long ecx;
            do {
                edx = eax;
                ecx = eax - 0x1000;
                eax = _InterlockedCompareExchange(&r8->refCount, ecx, eax);
            } while (eax != edx);
            if ((ecx & 0xfffff000) == 0) {
                r8->Release(1);
            }
        }
    }
    return self;
}
}   // namespace f4m_141b759c0

// @f4 0x141b76000
// BSTEventSink<BSThreadEvent::ThreadEvent>::`scalar deleting destructor'
namespace f4m_141b76010 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSThreadEvent {
    struct ThreadEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UThreadEvent@BSThreadEvent@@@@)
template <>
class BSTEventSink<BSThreadEvent::ThreadEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSThreadEvent::ThreadEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSThreadEvent::ThreadEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BSThreadEvent::ThreadEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b76010

// @f4 0x141b76430
// BSResource::Stream::`scalar deleting destructor'
namespace f4m_141b76440 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVStreamBase@BSResource@@)
namespace BSResource {
    class StreamBase {
    public:
        virtual ~StreamBase() {}
    };
}

// src: RTTI (.?AVStream@BSResource@@)
namespace BSResource {
    class Stream : public BSResource::StreamBase {
    public:
        virtual ~Stream() {}
    };
}

// src: RTTI (slot 0 of BSResource::Stream's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSResource::Stream* object, unsigned int flags)
{
    object->BSResource::Stream::~Stream();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b76440

// @f4 0x141b76480
// BSResource::StreamBase::`scalar deleting destructor'
namespace f4m_141b76490 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVStreamBase@BSResource@@)
namespace BSResource {
    class StreamBase {
    public:
        virtual ~StreamBase() {}
    };
}

// src: RTTI (slot 0 of BSResource::StreamBase's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSResource::StreamBase* object, unsigned int flags)
{
    object->BSResource::StreamBase::~StreamBase();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b76490

// @f4 0x141b76550
// BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141b76560 {
struct BSTEventSinkBSResource_ArchiveRegisteredEvent;  // BSTEventSink<BSResource::ArchiveRegisteredEvent>

// BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_ArchiveRegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkBSResource_ArchiveRegisteredEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSResource_ArchiveRegisteredEventPtrArray::Add(BSTEventSinkBSResource_ArchiveRegisteredEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSResource_ArchiveRegisteredEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSResource_ArchiveRegisteredEvent**>(data)[index]) BSTEventSinkBSResource_ArchiveRegisteredEvent*(item);
    }
    return index;
}
}   // namespace f4m_141b76560

// @f4 0x141b766d0
// BSTArray<BSResource::SDirectory2::Cursor *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141b766e0 {
struct BSResource_SDirectory2_Cursor;  // BSResource::SDirectory2::Cursor

// BSTArray<BSResource::SDirectory2::Cursor*, BSTArrayHeapAllocator>
struct BSResource_SDirectory2_CursorPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSResource_SDirectory2_Cursor* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSResource_SDirectory2_CursorPtrArray::Add(BSResource_SDirectory2_Cursor* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSResource_SDirectory2_Cursor*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSResource_SDirectory2_Cursor**>(data)[index]) BSResource_SDirectory2_Cursor*(item);
    }
    return index;
}
}   // namespace f4m_141b766e0

// @f4 0x141b76d80
// BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141b76d90 {
struct BSTEventSinkBSResource_ArchiveRegisteredEvent;  // BSTEventSink<BSResource::ArchiveRegisteredEvent>

// BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_ArchiveRegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSResource_ArchiveRegisteredEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSResource_ArchiveRegisteredEvent*));
}
}   // namespace f4m_141b76d90

// @f4 0x141b76e80
// BSTArray<BSResource::SDirectory2::Cursor *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141b76e90 {
struct BSResource_SDirectory2_Cursor;  // BSResource::SDirectory2::Cursor

// BSTArray<BSResource::SDirectory2::Cursor*, BSTArrayHeapAllocator>
struct BSResource_SDirectory2_CursorPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSResource_SDirectory2_CursorPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSResource_SDirectory2_Cursor*));
}
}   // namespace f4m_141b76e90

// @f4 0x141b77450
// BSTObjectArena<BSResource::Archive2::Index::Entry,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_141b77460 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary500_141b77460(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x500) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x500);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_141b77460

// @f4 0x141b77570
// BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141b77580 {
struct BSTEventSinkBSResource_ArchiveRegisteredEvent;  // BSTEventSink<BSResource::ArchiveRegisteredEvent>

// BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_ArchiveRegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSResource_ArchiveRegisteredEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141b77580

// @f4 0x141b77630
// BSTArray<BSResource::SDirectory2::Cursor *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141b77640 {
struct BSResource_SDirectory2_Cursor;  // BSResource::SDirectory2::Cursor

// BSTArray<BSResource::SDirectory2::Cursor*, BSTArrayHeapAllocator>
struct BSResource_SDirectory2_CursorPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSResource_SDirectory2_CursorPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141b77640

// @f4 0x141b777c0
// BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSResource::ID *,BSResource::Archive2::Index::NameIDAccess> >::Clear   bstsmallindexscattertable.h:226
namespace f4m_141b777d0 {
extern unsigned char BSTSmallIndexScatterTableUtil_uiInvalidTableA[];

void BSTSmallIndexScatterTableUtil_DeleteTable(unsigned char* pointer);
void BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(unsigned char* pointer, int32_t count);

struct Object
{
    uint8_t unknown000[0x8];
    unsigned char* unknown008;
    int32_t unknown010;
    int32_t unknown014;
    int32_t unknown018;
    int32_t unknown01c;
};

void BSTSmallIndexScatterTable_Clear(Object* object, bool flag)
{
    unsigned char* pointer = object->unknown008;
    if (pointer == BSTSmallIndexScatterTableUtil_uiInvalidTableA)
        return;

    if (flag)
    {
        BSTSmallIndexScatterTableUtil_DeleteTable(pointer);
        object->unknown008 = BSTSmallIndexScatterTableUtil_uiInvalidTableA;
        object->unknown014 = 1;
        object->unknown010 = 2;
        object->unknown018 = 0;
        object->unknown01c = 1;
        return;
    }

    BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(pointer, object->unknown010);
    int32_t value = object->unknown010;
    object->unknown018 = value;
    object->unknown01c = value - 1;
}
}   // namespace f4m_141b777d0

// @f4 0x141b77920
// BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager,BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry,BSResource::ID,4096>,16>::CursorBalancedInsert   bstbtreefile.h:1271
namespace f4m_141b77930 {
bool BSBTreeFile_BPTree_CursorTrySiblingOverflow(uint64_t object, uint64_t source, uint64_t value, uint64_t context, uint32_t count, uint32_t flags);
void BSBTreeFile_BPTree_CursorInsertSplitNonRoot(uint64_t object, uint64_t source, uint64_t value, uint64_t context, uint32_t count, uint32_t flags);

void BSBTreeFile_BPTree_CursorBalancedInsert(uint64_t object, uint64_t source, uint64_t value, uint64_t context, uint32_t count, uint32_t flags)
{
    if (!BSBTreeFile_BPTree_CursorTrySiblingOverflow(object, source, value, context, count, flags))
        BSBTreeFile_BPTree_CursorInsertSplitNonRoot(object, source, value, context, count, flags);
}
}   // namespace f4m_141b77930

// @f4 0x141b779b0
// BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager,BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry,BSResource::ID,4096>,16>::CursorGetAt   bstbtreefile.h:859
namespace f4m_141b779c0 {
namespace BSResource { namespace Archive2 { namespace Index {
class Entry
{
public:
    const Entry& operator=(const Entry& other);
    char data[40];
};
} } }
typedef BSResource::Archive2::Index::Entry Entry_141b779c0;

struct Page_141b779c0
{
    Entry_141b779c0 entries[102];           // 0x000
    char pad[0xffc - 102 * 40];
    uint32_t pageInfo;                      // 0xffc

    uint32_t Count() const { return pageInfo & 0x7fffffff; }
    bool GetAt(uint32_t index, Entry_141b779c0& out) const
    {
        bool result = index < Count();
        if (result)
        {
            const Entry_141b779c0& src = entries[index];
            out = src;
        }
        return result;
    }
};

struct PageEntry_141b779c0
{
    Page_141b779c0* pPage;
    uint64_t uiPageIndex;
};

struct Cursor_141b779c0
{
    PageEntry_141b779c0 PageA[16];          // 0x000
    uint32_t uiPosA[16];                    // 0x100
    uint32_t uiDepth;                       // 0x140
};

struct Tree_141b779c0
{
    char pad[0x1c];
    uint32_t uiDepth;                       // 0x1c

    bool BSBTreeFile_BPTree_CursorGetAt(const Cursor_141b779c0& arCursor, Entry_141b779c0& arEntry) const;
};

bool Tree_141b779c0::BSBTreeFile_BPTree_CursorGetAt(const Cursor_141b779c0& arCursor, Entry_141b779c0& arEntry) const
{
    if (arCursor.uiDepth == uiDepth)
    {
        uint32_t last = uiDepth - 1;
        Page_141b779c0* page = arCursor.PageA[last].pPage;
        uint32_t index = arCursor.uiPosA[last];
        if (page->GetAt(index, arEntry))
            return true;
    }
    return false;
}
}   // namespace f4m_141b779c0

// @f4 0x141b77a80
// BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager,BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry,BSResource::ID,4096>,16>::CursorGoto   bstbtreefile.h:809
namespace f4m_141b77a90 {
struct ResourceId
{
    uint32_t name;
    uint32_t extension;
    uint32_t directory;
};

struct ResourceNode
{
    ResourceNode* const& Child(uint32_t index) const
    {
        const size_t childrenOffset = 0x990;
        const char* bytes = reinterpret_cast<const char*>(this);
        return reinterpret_cast<ResourceNode* const*>(bytes + childrenOffset)[index];
    }

    ResourceNode* Branch()
    {
        const size_t flagsOffset = 0xffc;
        const uint32_t leafFlag = 0x80000000;
        const char* bytes = reinterpret_cast<const char*>(this);
        return (*reinterpret_cast<const uint32_t*>(bytes + flagsOffset) & leafFlag) ? 0 : this;
    }
};

uint32_t BSBTreeFile_PageBasics_QPosForKey(ResourceNode* node, const ResourceId& id);
bool BSBTreeFile_PGFSEDL_Search(ResourceNode* node, const ResourceId& id, uint32_t* index);

struct NodeCursor
{
    ResourceNode* node;
    ResourceNode* cached;
};

struct ResourcePath
{
    NodeCursor levels[16];
    uint32_t indices[16];
    uint32_t depth;
};

struct ResourceTree
{
    void* storage;
    NodeCursor root;
    uint32_t entryCount;
    uint32_t height;

    bool BSBTreeFile_BPTree_CursorGoto(ResourcePath& path, const ResourceId& id);
};

bool ResourceTree::BSBTreeFile_BPTree_CursorGoto(ResourcePath& path, const ResourceId& id)
{
    bool found = false;
    uint32_t depth = 0;
    if (path.levels[0].node != root.node)
    {
        path.levels[0].node = root.node;
        path.levels[0].cached = root.cached;
    }

    do
    {
        const uint32_t level = depth;
        ResourceNode* node = path.levels[level].node;
        ResourceNode* branch = node->Branch();
        if (branch)
        {
            const uint32_t index = BSBTreeFile_PageBasics_QPosForKey(branch, id);
            ++depth;
            path.indices[level] = index;
            ResourceNode* const& child = branch->Child(index);
            if (path.levels[depth].cached != child)
            {
                path.levels[depth].node = child;
                path.levels[depth].cached = child;
            }
        }
        else
        {
            found = BSBTreeFile_PGFSEDL_Search(node, id, &path.indices[level]);
            ++depth;
        }
    } while (depth < height);

    path.depth = depth;
    return found;
}
}   // namespace f4m_141b77a90

// @f4 0x141b78300
// BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager,BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry,BSResource::ID,4096>,16>::CursorTrySiblingOverflow   bstbtreefile.h:1296
namespace f4m_141b78310 {
namespace BSResource
{
    struct ID
    {
        uint32_t uiFile;
        uint32_t uiExt;
        uint32_t uiDir;
    };

    namespace Archive2
    {
        namespace Index
        {
            class Pager;
            class Entry;
        }
    }
}

namespace BSBTreeFile
{
    template <class TKey, unsigned int PAGE_SIZE>
    struct PageBasics
    {
        struct InteriorNode
        {
            TKey KeyA[204];
            void* ChildA[205];
            uint32_t uiReserved;
            uint32_t uiKeyCount;
        };
    };

    template <class TEntry, class TKey, unsigned int PAGE_SIZE>
    struct PGFSEDL
    {
        typedef typename PageBasics<TKey, PAGE_SIZE>::InteriorNode InteriorNode;

        struct LeafNode;

        static bool BalancedInsert(
            LeafNode* __restrict apLeft,
            LeafNode* __restrict apRight,
            LeafNode* __restrict apLeaf,
            const TEntry& arEntry,
            unsigned int auiLeafPos,
            InteriorNode* __restrict apParent,
            unsigned int auiParentPos,
            unsigned int& aruiDirtyMask);
    };

    template <class TPager, class TPageLayout, unsigned int MAX_DEPTH>
    class BPTree : public TPageLayout
    {
    public:
        typedef typename TPageLayout::LeafNode LeafNode;
        typedef typename TPageLayout::InteriorNode InteriorNode;

        struct PagePtr
        {
            PagePtr() : pPage(0) {}
            PagePtr(void* apPage) : pPage(apPage) {}
            void* pPage;
        };

        struct Cursor
        {
            struct PageEntry
            {
                InteriorNode* pPage;
                uint64_t uiPageIndex;
            };

            PageEntry PageA[MAX_DEPTH];
            unsigned int uiPosA[MAX_DEPTH];
            unsigned int uiDepth;
        };

    private:
        bool CursorTrySiblingOverflow(
            const Cursor& arCursor,
            LeafNode* apLeaf,
            const BSResource::Archive2::Index::Entry& arEntry,
            unsigned int auiLeafPos,
            unsigned int auiParentIndex) const;

        TPager* pFPol;
        PagePtr pRoot;
        uint64_t uiRootPageIndex;
        unsigned int uiActive;
        unsigned int uiDepth;
    };
}

// src: PC_PDB_2019 0x141b78310
template <>
bool BSBTreeFile::BPTree<
    BSResource::Archive2::Index::Pager,
    BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>,
    16>::CursorTrySiblingOverflow(
    const Cursor& arCursor,
    LeafNode* apLeaf,
    const BSResource::Archive2::Index::Entry& arEntry,
    unsigned int auiLeafPos,
    unsigned int auiParentIndex) const
{
    InteriorNode* pParent = arCursor.PageA[auiParentIndex].pPage;
    PagePtr kLeft;
    PagePtr kRight;
    unsigned int uiParentPos = arCursor.uiPosA[auiParentIndex];

    unsigned int uiSiblings = (uiParentPos != 0)
        ? (kLeft.pPage = pParent->ChildA[uiParentPos - 1], true)
        : false;
    uiSiblings += (uiParentPos + 1 <= pParent->uiKeyCount)
        ? (kRight.pPage = pParent->ChildA[uiParentPos + 1], true)
        : false;
    if (uiSiblings != 0)
    {
        unsigned int uidirtyMask;
        return BalancedInsert(
            static_cast<LeafNode*>(kLeft.pPage),
            static_cast<LeafNode*>(kRight.pPage),
            apLeaf,
            arEntry,
            auiLeafPos,
            pParent,
            uiParentPos,
            uidirtyMask);
    }

    return false;
}
}   // namespace f4m_141b78310

// @f4 0x141b78500
// BSResource::Stream::DoCreateAsync   bsresourcestream.h:160
namespace f4m_141b78510 {
template <class T> class BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;

namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class Stream;
class AsyncStream;

// DoCreateAsync is unsupported for this stream or location.
ErrorCode BSResource_Stream_DoCreateAsync(const Stream*, BSTSmartPointer<AsyncStream>&)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace f4m_141b78510

// @f4 0x141b78510
// BSResource::Stream::DoCreateOp   bsresourcestream.h:164
namespace f4m_141b78520 {
template <class T> class BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;

namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class Stream;
class ICacheDriveOp;

// DoCreateOp is unsupported for this stream or location.
ErrorCode BSResource_Stream_DoCreateOp(const Stream*, BSTSmartPointer<ICacheDriveOp>&, const char*)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace f4m_141b78520

// @f4 0x141b78520
// BSResource::StreamBase::DoGetInfo   bsresourcestreambase.h:157
namespace f4m_141b78530 {
namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class Info;
class StreamBase;

// src: RTTI and the modding community resource stream interface.
ErrorCode DoGetInfo(StreamBase*, Info&)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace f4m_141b78530

// @f4 0x141b78530
// BSResource::Stream::DoGetIsFromArchive   bsresourcestream.h:166
namespace f4m_141b78540 {
namespace BSResource {
    class Stream;
}

// src: RTTI (slot 19 of BSResource::Stream's vtable, shared with 4 other vtables); the function's name is not known. It returns false.
bool BSResource_Stream_DoGetIsFromArchive(BSResource::Stream* object)
{
    return false;
}
}   // namespace f4m_141b78540

// @f4 0x141b78540
// BSResource::StreamBase::DoGetKey   bsresourcestreambase.h:156
namespace f4m_141b78550 {
// Returns the constant.
uint64_t BSResource_StreamBase_DoGetKey()
{
    return 0xffffffff00000000ULL;
}
}   // namespace f4m_141b78550

// @f4 0x141b78550
// BSResource::Stream::DoGetName   bsresourcestream.h:157
namespace f4m_141b78560 {
extern "C" void* BSFixedString_ctor_2(void* self, uint32_t value);
extern "C" void BSFixedString_op_assign_2(void* self, void* ptr);
extern "C" void BSFixedString_dtor(void* self);

extern "C" bool BSResource_Stream_DoGetName(void* self, void* arg)
{
    void* local;
    void* result = BSFixedString_ctor_2(&local, 0);
    BSFixedString_op_assign_2(arg, result);
    BSFixedString_dtor(&local);
    return false;
}
}   // namespace f4m_141b78560

// @f4 0x141b785c0
// BSResource::Stream::DoPrefetchAll   bsresourcestream.h:154
namespace f4m_141b785d0 {
namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class Stream;

// src: RTTI and the modding community resource stream interface.
ErrorCode DoPrefetchAll(const Stream*, uint32_t)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace f4m_141b785d0

// @f4 0x141b785d0
// BSResource::AsyncStream::DoPrefetchAt   bsresourceasyncstream.h:204
namespace f4m_141b785e0 {
namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class AsyncStream;

// src: RTTI and the modding community resource stream interface.
ErrorCode DoPrefetchAt(const AsyncStream*, uint64_t, uint64_t, uint32_t)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace f4m_141b785e0

// @f4 0x141b785e0
// BSResource::Stream::DoPrefetchAt   bsresourcestream.h:148
namespace f4m_141b785f0 {
namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class Stream;

// src: RTTI and the modding community resource stream interface.
ErrorCode DoPrefetchAt(const Stream*, uint64_t, uint64_t, uint32_t)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace f4m_141b785f0

// @f4 0x141b785f0
// BSResource::Stream::DoQTaggedPrioritizedReadSupported   bsresourcestream.h:162
namespace f4m_141b78600 {
namespace BSResource {
    class Stream;
}

// src: RTTI (slot 17 of BSResource::Stream's vtable, shared with 4 other vtables); the function's name is not known. It returns false.
bool BSResource_Stream_DoQTaggedPrioritizedReadSupported(BSResource::Stream* object)
{
    return false;
}
}   // namespace f4m_141b78600

// @f4 0x141b78610
// BSResource::Stream::DoSetEndOfStream   bsresourcestream.h:146
namespace f4m_141b78620 {
namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class Stream;

// src: RTTI and the modding community resource stream interface.
ErrorCode DoSetEndOfStream(Stream*)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace f4m_141b78620

// @f4 0x141b78700
// BSResource::Stream::DoWaitTags   bsresourcestream.h:152
namespace f4m_141b78710 {
class BSEventFlag;

namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class Stream;

// DoWaitTags is unsupported for this stream or location.
ErrorCode BSResource_Stream_DoWaitTags(const Stream*, volatile uint32_t*, uint32_t, BSEventFlag*)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace f4m_141b78710

// @f4 0x141b78710
// BSTObjectArena<BSResource::Archive2::Index::Entry,BSTObjectArenaScrapAlloc,32>::End   bstobjectarena.h:535
namespace f4m_141b78720 {
// src: REASONED builds the current iterator state, following the next chunk when needed.
uintptr_t* GetCurrentChunkIteratorAtBoundary500(const uintptr_t* fields, uintptr_t* result) {
    const uintptr_t chunk = fields[3];
    uintptr_t current = fields[5];
    if (chunk && current >= chunk + 0x500) {
        const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x500);
        current = next ? next : current;
    }
    result[0] = current;
    result[1] = 0;
    return result;
}
}   // namespace f4m_141b78720

// @f4 0x141b787b0
// BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry,BSResource::ID,4096>::GetAt   bstbtreefile.h:1798
namespace f4m_141b787c0 {
// A 0x28-byte slot.
struct Slot_141b787c0
{
    uint8_t unk00[0x28];
};

struct Target_141b787c0;

void Index_Entry_op_assign(Target_141b787c0* target, Slot_141b787c0* slot);

struct Table_141b787c0
{
    bool BSBTreeFile_PGFSEDL_GetAt(uint32_t index, Target_141b787c0* target);

    Slot_141b787c0 slots[0x66];   // 0x000
    uint8_t        unkFF0[0xC];
    uint32_t       countAndFlag;  // 0xFFC, top bit is a flag
};

// Hands the slot to the target when the index is in range; returns whether it was.
bool Table_141b787c0::BSBTreeFile_PGFSEDL_GetAt(uint32_t index, Target_141b787c0* target)
{
    bool valid = index < (countAndFlag & 0x7FFFFFFF);
    if (valid)
    {
        Index_Entry_op_assign(target, &slots[index]);
    }
    return valid;
}
}   // namespace f4m_141b787c0

// @f4 0x141b78cd0
// BSTSingletonSDM<BSResource::Archive2::Manager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141b78ce0 {
extern unsigned char DAT_145c06000[];
extern void* DAT_145c05fe8;
void* Archive2_Manager_ctor(void*);

void BSTSingletonSDM_InitSDM()
{
    if (DAT_145c05fe8 == 0)
    {
        DAT_145c05fe8 = Archive2_Manager_ctor(DAT_145c06000);
    }
}
}   // namespace f4m_141b78ce0

// @f4 0x141b78d00
// BSTSingletonSDM<BSResource::SDirectory2::ThreadCursor,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141b78d10 {
extern unsigned char DAT_145c07e60[];
extern void* DAT_145c05ff0;
void* SDirectory2_ThreadCursor_ctor(void*);

void BSTSingletonSDM_InitSDM_2()
{
    if (DAT_145c05ff0 == 0)
    {
        DAT_145c05ff0 = SDirectory2_ThreadCursor_ctor(DAT_145c07e60);
    }
}
}   // namespace f4m_141b78d10

// @f4 0x141b78d30
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::Archive2::Manager,BSTSingletonSDMOpStaticBuffer<BSResource::Archive2::Manager> > >::InitSDM   bstsingleton.h:101
namespace f4m_141b78d40 {
extern unsigned char DAT_145c06000[];
extern void* DAT_145c05fe8;
void* Archive2_Manager_ctor(void*);

void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_145c05fe8 == 0)
    {
        DAT_145c05fe8 = Archive2_Manager_ctor(DAT_145c06000);
    }
}
}   // namespace f4m_141b78d40

// @f4 0x141b78d60
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::SDirectory2::ThreadCursor,BSTSingletonSDMOpStaticBuffer<BSResource::SDirectory2::ThreadCursor> > >::InitSDM   bstsingleton.h:101
namespace f4m_141b78d70 {
extern unsigned char DAT_145c07e60[];
extern void* DAT_145c05ff0;
void* SDirectory2_ThreadCursor_ctor(void*);

void BSTSingletonSDMBase_InitSDM_2()
{
    if (DAT_145c05ff0 == 0)
    {
        DAT_145c05ff0 = SDirectory2_ThreadCursor_ctor(DAT_145c07e60);
    }
}
}   // namespace f4m_141b78d70

// @f4 0x141b78d90
// BSTArray<BSResource::SDirectory2::Cursor *,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_141b78da0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 8);
}
}   // namespace f4m_141b78da0

// @f4 0x141b78e00
// BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSResource::ID *,BSResource::Archive2::Index::NameIDAccess> >::Insert   bstsmallindexscattertable.h:250
namespace f4m_141b78e10 {
class IndexedHashEntries;

struct IndexHashTable {
    void* unknown00;
    int32_t* buckets;
    uint32_t size;
    uint32_t mask;
    uint32_t capacity;
};

extern int32_t BSTSmallIndexScatterTableUtil_uiInvalidTableA[];

int32_t* BSTSmallIndexScatterTableUtil_NewTable(uint32_t capacity);
bool BSTSmallIndexScatterTable_BaseInsert(IndexHashTable* table, uint32_t index, const IndexedHashEntries* entries);
void BSTSmallIndexScatterTable_Resize(IndexHashTable* table, const IndexedHashEntries* entries);

// src: reasoned name from initializing empty buckets and retrying insertion after a grow.
bool InsertHashIndexWithGrowth(IndexHashTable* table, uint32_t index, const IndexedHashEntries* entries)
{
    if (table->buckets == BSTSmallIndexScatterTableUtil_uiInvalidTableA) {
        int32_t* buckets = BSTSmallIndexScatterTableUtil_NewTable(2);
        table->capacity = 2;
        table->buckets = buckets;
    } else {
        const bool inserted = BSTSmallIndexScatterTable_BaseInsert(table, index, entries);
        if (inserted) {
            return inserted;
        }
        BSTSmallIndexScatterTable_Resize(table, entries);
    }

    return BSTSmallIndexScatterTable_BaseInsert(table, index, entries);
}
}   // namespace f4m_141b78e10

// @f4 0x141b78fe0
// BSBTreeFile::PageBasics<BSResource::ID,4096>::InsertSplit   bstbtreefile.h:422
namespace f4m_141b78ff0 {
extern "C" __declspec(dllimport) errno_t __cdecl memcpy_s(void*, size_t, const void*, size_t);
namespace BSResource {
struct FileID { unsigned int uiFile, uiExt;
    FileID() {}
    FileID(const FileID& other) : uiFile(other.uiFile), uiExt(other.uiExt) {}
    FileID& operator=(const FileID& other) { unsigned __int64 value = ((unsigned __int64)other.uiExt << 32) | other.uiFile; uiFile = (unsigned int)value; uiExt = (unsigned int)(value >> 32); return *this; }
};
struct ID : FileID { unsigned int uiDir;
    ID(const ID& other) : FileID(other), uiDir(other.uiDir) {}
    ID& operator=(const ID& other) { uiDir = other.uiDir; FileID::operator=(other); return *this; }
};
}
namespace BSBTreeFile {
template<class Key, unsigned int Size> struct PageBasics {
    struct InteriorNode { Key KeyA[204]; unsigned __int64 uiPageIndexA[205]; unsigned int uiReserved; unsigned int uiCount; };
    static void InsertSplit(InteriorNode* __restrict apDest, InteriorNode* __restrict apSrc, Key& arKeySplit, unsigned __int64 auiPageIndex, unsigned int auiPos);
};
}
typedef BSBTreeFile::PageBasics<BSResource::ID,4096>::InteriorNode Node;
void BSBTreeFile_PageBasics_ShiftRight(Node*, unsigned int, unsigned int);
void BSBTreeFile_PageBasics_MoveToNode(Node* __restrict, unsigned int, Node* __restrict, unsigned int, unsigned int);
// src: PC_PDB_2019 0x141b78ff0
template<> void BSBTreeFile::PageBasics<BSResource::ID,4096>::InsertSplit(Node* __restrict apDest, Node* __restrict apSrc, BSResource::ID& arKeySplit, unsigned __int64 auiPageIndex, unsigned int auiPos)
{
    unsigned __int64 firstChild = auiPageIndex;
    if (auiPos < 102) {
        BSResource::ID savedKey(arKeySplit);
        firstChild = apSrc->uiPageIndexA[102];
        arKeySplit = apSrc->KeyA[101];
        memcpy_s(apDest, 1224, &apSrc->KeyA[102], 1224);
        memcpy_s(&apDest->uiPageIndexA[1], 816, &apSrc->uiPageIndexA[103], 816);
        BSBTreeFile_PageBasics_ShiftRight(apSrc, auiPos, 101);
        new (&apSrc->KeyA[auiPos]) BSResource::ID(savedKey);
        apSrc->uiPageIndexA[auiPos + 1] = auiPageIndex;
    } else {
        unsigned int destIndex = 0;
        auiPos -= 102;
        if (!auiPos) goto copyRemaining;
        {
            BSResource::ID savedKey(arKeySplit);
            firstChild = apSrc->uiPageIndexA[103];
            arKeySplit = apSrc->KeyA[102];
            unsigned int index = auiPos - 1;
            BSBTreeFile_PageBasics_MoveToNode(apDest, 0, apSrc, 103, index);
            new (&apDest->KeyA[index]) BSResource::ID(savedKey);
            apDest->uiPageIndexA[index + 1] = auiPageIndex;
            destIndex = auiPos;
        }
        if (auiPos >= 102) goto finish;
copyRemaining:
        BSBTreeFile_PageBasics_MoveToNode(apDest, destIndex, apSrc, destIndex + 102, 102 - destIndex);
    }
finish:
    apDest->uiCount = 102;
    apDest->uiPageIndexA[0] = firstChild;
    apSrc->uiCount = 102;
}
}   // namespace f4m_141b78ff0

// @f4 0x141b791b0
// BSTSingletonSDM<BSResource::Archive2::Manager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141b791c0 {
extern void* DAT_145c05fe8;
void Archive2_Manager_dtor(void*);

void BSTSingletonSDM_KillSDM()
{
    if (DAT_145c05fe8 != 0)
    {
        Archive2_Manager_dtor(DAT_145c05fe8);
        DAT_145c05fe8 = 0;
    }
}
}   // namespace f4m_141b791c0

// @f4 0x141b791e0
// BSTSingletonSDM<BSResource::SDirectory2::ThreadCursor,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141b791f0 {
// BSResource::SDirectory2::ThreadCursor: the singleton object (destroyed through its virtual destructor).
class BSResource_SDirectory2_ThreadCursor {
public:
    virtual ~BSResource_SDirectory2_ThreadCursor();
};

extern BSResource_SDirectory2_ThreadCursor* g_145c05ff0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::SDirectory2::ThreadCursor,BSTSingletonSDMOpStaticBuffer>
struct BSResource_SDirectory2_ThreadCursorSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_SDirectory2_ThreadCursorSDM::KillSDM()
{
    if (g_145c05ff0) {
        g_145c05ff0->~BSResource_SDirectory2_ThreadCursor();
        g_145c05ff0 = nullptr;
    }
}
}   // namespace f4m_141b791f0

// @f4 0x141b79210
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::Archive2::Manager,BSTSingletonSDMOpStaticBuffer<BSResource::Archive2::Manager> > >::KillSDM   bstsingleton.h:128
namespace f4m_141b79220 {
extern void* DAT_145c05fe8;
void Archive2_Manager_dtor(void*);

void BSTSingletonSDMBase_KillSDM()
{
    if (DAT_145c05fe8 != 0)
    {
        Archive2_Manager_dtor(DAT_145c05fe8);
        DAT_145c05fe8 = 0;
    }
}
}   // namespace f4m_141b79220

// @f4 0x141b79240
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::SDirectory2::ThreadCursor,BSTSingletonSDMOpStaticBuffer<BSResource::SDirectory2::ThreadCursor> > >::KillSDM   bstsingleton.h:128
namespace f4m_141b79250 {
// BSResource::SDirectory2::ThreadCursor: the singleton object (destroyed through its virtual destructor).
class BSResource_SDirectory2_ThreadCursor {
public:
    virtual ~BSResource_SDirectory2_ThreadCursor();
};

extern BSResource_SDirectory2_ThreadCursor* g_145c05ff0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::SDirectory2::ThreadCursor,BSTSingletonSDMOpStaticBuffer<BSResource::SDirectory2::ThreadCursor>>>
struct BSResource_SDirectory2_ThreadCursorSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_SDirectory2_ThreadCursorSDMBase::KillSDM()
{
    if (g_145c05ff0) {
        g_145c05ff0->~BSResource_SDirectory2_ThreadCursor();
        g_145c05ff0 = nullptr;
    }
}
}   // namespace f4m_141b79250

// @f4 0x141b792a0
// BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141b792b0 {
struct BSTEventSinkBSResource_ArchiveRegisteredEvent;  // BSTEventSink<BSResource::ArchiveRegisteredEvent>

// BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_ArchiveRegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSResource_ArchiveRegisteredEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSResource_ArchiveRegisteredEvent*));
}
}   // namespace f4m_141b792b0

// @f4 0x141b79360
// BSTArray<BSResource::SDirectory2::Cursor *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141b79370 {
struct BSResource_SDirectory2_Cursor;  // BSResource::SDirectory2::Cursor

// BSTArray<BSResource::SDirectory2::Cursor*, BSTArrayHeapAllocator>
struct BSResource_SDirectory2_CursorPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSResource_SDirectory2_CursorPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSResource_SDirectory2_Cursor*));
}
}   // namespace f4m_141b79370

// @f4 0x141b793d0
// BSBTreeFile::PageBasics<BSResource::ID,4096>::MoveLeft   bstbtreefile.h:324
namespace f4m_141b793e0 {
struct Vec3_141b793e0 { float x, y, z; };

void BSBTreeFile_PageBasics_MoveLeft(Vec3_141b793e0* base, uint32_t dst, uint32_t src, uint32_t count)
{
    if (src == dst)
        return;
    if (count == 0)
        return;
    uint32_t bytes12 = count * sizeof(Vec3_141b793e0);
    uint32_t bytes8 = count * sizeof(uint64_t);
    memmove_s(base + dst, bytes12, base + src, bytes12);
    uint64_t* second = (uint64_t*)base;
    memmove_s(second + ((uint64_t)dst + 0x133), bytes8, second + ((uint64_t)src + 0x133), bytes8);
}
}   // namespace f4m_141b793e0

// @f4 0x141b794a0
// BSBTreeFile::PageBasics<BSResource::ID,4096>::MoveRight   bstbtreefile.h:345
namespace f4m_141b794b0 {
extern "C" {
extern void* imp_memmove_s;
}

namespace BSResource {
struct ID {
    uint8_t data[12];
};
}

namespace BSBTreeFile {

template <typename T, unsigned int N>
struct PageBasics {
    struct InteriorNode {
        BSResource::ID KeyA[204];
        uint64_t uiPageIndexA[205];
    };

    static void MoveRight(InteriorNode* apNode, unsigned int auiStart, unsigned int auiDest, unsigned int auiCount);
};

}

// src: PC_PDB_2019 0x141b794b0
void BSBTreeFile::PageBasics<BSResource::ID, 4096>::MoveRight(InteriorNode* apNode, unsigned int auiStart, unsigned int auiDest, unsigned int auiCount)
{
    if (auiDest == auiStart)
        return;
    if (!auiCount)
        return;

    unsigned int start = auiStart;
    unsigned int dest = auiDest;
    unsigned int keyBytes = auiCount * sizeof(BSResource::ID);
    unsigned int indexBytes = auiCount * sizeof(uint64_t);

    ((void* (__cdecl*)(void*, size_t, const void*, size_t))imp_memmove_s)(apNode->KeyA + dest, keyBytes, apNode->KeyA + start, keyBytes);
    ((void* (__cdecl*)(void*, size_t, const void*, size_t))imp_memmove_s)((uint8_t*)apNode + 2456 + dest * sizeof(uint64_t), indexBytes, (uint8_t*)apNode + 2456 + start * sizeof(uint64_t), indexBytes);
}
}   // namespace f4m_141b794b0

// @f4 0x141b79570
// BSBTreeFile::PageBasics<BSResource::ID,4096>::MoveToNode   bstbtreefile.h:304
namespace f4m_141b79580 {
// src: PC_PDB_2019 0x141b79580

namespace BSResource {

struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;

    __forceinline uint64_t GetValue64() const {
        return (static_cast<uint64_t>(uiExt) << 32) | uiFile;
    }
    __forceinline void SetValue64(uint64_t aVal) {
        uiFile = static_cast<uint32_t>(aVal);
        uiExt = static_cast<uint32_t>(aVal >> 32);
    }
    __forceinline FileID& operator=(const FileID& arOther) {
        SetValue64(arOther.GetValue64());
        return *this;
    }
    __forceinline bool operator==(const FileID& arOther) const {
        return GetValue64() == arOther.GetValue64();
    }
    __forceinline bool operator<(const FileID& arOther) const {
        return GetValue64() < arOther.GetValue64();
    }
    __forceinline bool operator>(const FileID& arOther) const {
        return GetValue64() > arOther.GetValue64();
    }
};

struct ID : FileID {
    uint32_t uiDir;

    __forceinline ID& operator=(const ID& arOther) {
        uiDir = arOther.uiDir;
        FileID::operator=(arOther);
        return *this;
    }
    __forceinline bool operator==(const ID& arOther) const {
        return (uiDir == arOther.uiDir) & FileID::operator==(arOther);
    }
    __forceinline bool operator<(const ID& arOther) const {
        return (uiDir < arOther.uiDir) | ((uiDir == arOther.uiDir) & FileID::operator<(arOther));
    }
    __forceinline bool operator>(const ID& arOther) const {
        return (uiDir > arOther.uiDir) | ((uiDir == arOther.uiDir) & FileID::operator>(arOther));
    }
};

class Stream {
public:
    virtual ~Stream();
    uint32_t pad08;
    long uiRefCount;

    __forceinline void DecRef() {
        long expected = uiRefCount;
        long oldVal;
        long newVal;
        do {
            oldVal = expected;
            newVal = oldVal - 0x1000;
            expected = _InterlockedCompareExchange(&uiRefCount, newVal, oldVal);
        } while (expected != oldVal);
        if ((newVal & 0xfffff000) == 0) {
            delete this;
        }
    }
};

namespace Archive2 {
namespace Index {
class Pager;
struct EntryHeader {
    BSResource::ID NameID;
    uint8_t DataFileIndex;
    uint8_t ChunkCount;
    uint16_t ChunkOffsetOrType;
};
class Entry : public EntryHeader {
public:
    char Buffer[16];
    void* StringName;

    Entry(const Entry& arOther);
    ~Entry();
    Entry& operator=(const Entry& arOther);
    __forceinline const BSResource::ID& GetKey() const { return NameID; }
};
}
}

} // namespace BSResource

namespace BGSCombinedCellGeometryDB {
class CDXInfoKey {
public:
    uint64_t HighBits;
    uint64_t LowBits;

    __forceinline const CDXInfoKey& GetKey() const { return *this; }
    __forceinline bool operator==(const CDXInfoKey& o) const {
        return HighBits == o.HighBits && LowBits == o.LowBits;
    }
    __forceinline bool operator<(const CDXInfoKey& o) const {
        return HighBits < o.HighBits || (HighBits == o.HighBits && LowBits < o.LowBits);
    }
    __forceinline bool operator>(const CDXInfoKey& o) const {
        return HighBits > o.HighBits || (HighBits == o.HighBits && LowBits > o.LowBits);
    }
};
namespace CDX { class Pager; }
} // namespace BGSCombinedCellGeometryDB

namespace BSTextureArray {
class PagerType;
class MasterTexture;

struct Info {
    uint32_t uiWidth;
    uint32_t uiHeight;
    uint32_t uiFormat;
    uint32_t uiUserKey;

    __forceinline uint64_t Low64() const {
        return (static_cast<uint64_t>(uiHeight) << 32) | uiWidth;
    }
    __forceinline uint64_t High64() const {
        return (static_cast<uint64_t>(uiUserKey) << 32) | uiFormat;
    }
    __forceinline bool operator==(const Info& o) const {
        return Low64() == o.Low64() && High64() == o.High64();
    }
    __forceinline bool operator<(const Info& o) const {
        return Low64() <= o.Low64() && (Low64() != o.Low64() || High64() < o.High64());
    }
    __forceinline bool operator>(const Info& o) const {
        return o < *this;
    }
};

namespace MasterTextureDB {
struct Entry {
    Info Key;
    MasterTexture* pValue;

    __forceinline const Info& GetKey() const { return Key; }
};
}

class MasterTexture {
public:
    struct IDToVirtualEntry {
        BSResource::ID ID;
        uint32_t uiVirtualIndex;

        __forceinline const BSResource::ID& GetKey() const { return ID; }
    };
};

} // namespace BSTextureArray

namespace BSGraphics {
struct TextureHeader {
    uint64_t ui64;
};
}

namespace BSTextureStreamer {
class Pager;
struct TextureDescHeader {
    BSResource::ID ID;
    uint8_t ucDataFileIndex;
    uint8_t ucChunkCount;
    uint16_t usChunkOffset;
};
struct ChunkDesc {
    uint64_t uiDataFileOffset;
    uint32_t uiSize;
    uint32_t uiUncompressedSize;
    uint16_t usMipFirst;
    uint16_t usMipLast;
    uint32_t uiPadding;
};
template <class Hdr>
struct NativeDesc : TextureDescHeader {
    Hdr Info;
    ChunkDesc ChunkA[4];
    BSFixedString StreamName;

    NativeDesc(const NativeDesc& arOther);
    const NativeDesc& operator=(const NativeDesc& arOther);

    __forceinline const BSResource::ID& GetKey() const { return ID; }
};
}

namespace BSStaticTriShapeDB {
namespace Index {
class Pager;
struct Entry {
    BSResource::ID NameID;
    uint32_t BaseOffset;
    BSResource::Stream* Stream;
    uint64_t VertexDesc;
    uint32_t VertexCount;
    uint32_t IndexCount;

    Entry(const Entry& arOther);
    __forceinline ~Entry() {
        if (Stream) {
            Stream->DecRef();
        }
    }
    __forceinline const BSResource::ID& GetKey() const { return NameID; }
};
}
}

namespace BSBTreeFile {

template <class Pager, class NodePolicy, uint32_t MAX_DEPTH>
class BPTree {
public:
    struct NOOPFunctor {
        template <class T>
        __forceinline void operator()(T&) {}
    };
};

template <class Key, uint32_t PAGE_SIZE>
struct PageBasics {
    static const uint32_t FooterOffset = PAGE_SIZE - sizeof(uint32_t);
    static const uint32_t MaxInteriorKeys = ((PAGE_SIZE - 12U) / (sizeof(Key) + sizeof(uint64_t))) & ~1U;
    static const uint32_t HalfInteriorKeys = MaxInteriorKeys / 2;

    struct InteriorNode {
        Key KeyA[MaxInteriorKeys];
        uint64_t uiPageIndexA[MaxInteriorKeys + 1];
    };

    static __forceinline uint32_t GetInteriorCount(const InteriorNode* apNode) {
        return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(apNode) + FooterOffset);
    }
    static __forceinline void SetInteriorCount(InteriorNode* apNode, uint32_t auiCount) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(apNode) + FooterOffset) = auiCount;
    }
    static __forceinline uint32_t GetLeafCount(const void* apPage) {
        return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(apPage) + FooterOffset) & 0x7fffffffU;
    }
    static __forceinline void SetLeafCount(void* apPage, uint32_t auiCount) {
        *reinterpret_cast<uint32_t*>(static_cast<char*>(apPage) + FooterOffset) = auiCount | 0x80000000U;
    }

    static void MoveToNode(InteriorNode* __restrict apDest, uint32_t auiDestPos, InteriorNode* __restrict apSrc, uint32_t auiSourcePos, uint32_t auiCount);
    static void ShiftRight(InteriorNode* apNode, uint32_t auiStart, uint32_t auiEnd);
    static void ShiftLeft(InteriorNode* apNode, uint32_t auiStart, uint32_t auiEnd);
    static void MoveLeft(InteriorNode* apNode, uint32_t auiDest, uint32_t auiStart, uint32_t auiCount);
    static void MoveRight(InteriorNode* apNode, uint32_t auiStart, uint32_t auiDest, uint32_t auiCount);
    static bool TryInsertAt(InteriorNode* apNode, const Key& arKey, uint64_t auiPageIndex, uint32_t auiPos);
    static uint32_t QPosForKey(const InteriorNode* apNode, const Key& arKey);
    static void InsertSplit(InteriorNode* __restrict apDest, InteriorNode* __restrict apSrc, Key& arKeySplit, uint64_t auiPageIndex, uint32_t auiPos);
};

template <class Entry, class Key, uint32_t PAGE_SIZE>
struct PGFSEDL : PageBasics<Key, PAGE_SIZE> {
    static const uint32_t MaxLeafEntries = ((PAGE_SIZE - sizeof(uint32_t)) / sizeof(Entry)) & ~1U;
    static const uint32_t HalfEntries = MaxLeafEntries / 2;

    struct LeafNode {
        Entry EntryA[MaxLeafEntries];
    };

private:
    static inline void MoveToNode(LeafNode* __restrict apDest, uint32_t auiDestPos, LeafNode* __restrict apSrc, uint32_t auiSrcPos, uint32_t auiCount) {
        if (auiCount != 0) {
            Entry* pDest = apDest->EntryA + auiDestPos;
            Entry* pSrc = apSrc->EntryA + auiSrcPos;
            size_t bytes = uint32_t(auiCount * uint32_t(sizeof(Entry)));
            memcpy_s(pDest, bytes, pSrc, bytes);
        }
    }
    static __forceinline void ShiftRight(LeafNode* apNode, uint32_t auiStart, uint32_t auiEnd) {
        auiEnd -= auiStart;
        if (auiEnd != 0) {
            Entry* p = apNode->EntryA + auiStart;
            size_t bytes = uint32_t(auiEnd * uint32_t(sizeof(Entry)));
            memmove_s(p + 1, bytes, p, bytes);
        }
    }
    static __forceinline void ShiftLeft(LeafNode* apNode, uint32_t auiStart, uint32_t auiEnd) {
        auiEnd -= auiStart;
        if (auiEnd != 0) {
            Entry* p = apNode->EntryA + auiStart;
            size_t bytes = uint32_t(auiEnd * uint32_t(sizeof(Entry)));
            memmove_s(p, bytes, p + 1, bytes);
        }
    }

public:
    template <class Functor>
    static void ClearEach(LeafNode* apNode, Functor& arFunctor);
    static bool TryRemoveAt(LeafNode* __restrict apNode, Entry& arPrev, uint32_t auiPos, uint32_t& aruiUnderflow);
    static bool Search(const LeafNode* apNode, const Key& arKey, uint32_t& aruiPos);
};

} // namespace BSBTreeFile

namespace BSBTreeFile {
template <>
void PageBasics<BSResource::ID, 4096>::MoveToNode(InteriorNode* __restrict apDest, uint32_t auiDestPos, InteriorNode* __restrict apSrc, uint32_t auiSourcePos, uint32_t auiCount) {
    if (auiCount != 0) {
        uint32_t keyBytes = auiCount * uint32_t(sizeof(BSResource::ID));
        uint32_t idxBytes = auiCount * uint32_t(sizeof(uint64_t));
        memcpy_s(apDest->KeyA + auiDestPos, keyBytes, apSrc->KeyA + auiSourcePos, keyBytes);
        memcpy_s(&apDest->uiPageIndexA[1] + auiDestPos, idxBytes, &apSrc->uiPageIndexA[1] + auiSourcePos, idxBytes);
    }
}
}
}   // namespace f4m_141b79580

// @f4 0x141b79610
// BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager,BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry,BSResource::ID,4096>,16>::NewPage   bstbtreefile.h:1619
namespace f4m_141b79620 {
uint64_t BSBTreeFile_MemoryPager_AllocatePage(uint64_t, uint64_t);

uint64_t BSBTreeFile_BPTree_NewPage(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    outputValue1 = 0;
    const uint64_t callResult1 = BSBTreeFile_MemoryPager_AllocatePage(value1, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value4 = outputValue1;
    *reinterpret_cast<uint64_t*>(arg2) = value4;
    return callResult1;
}
}   // namespace f4m_141b79620

// @f4 0x141b79640
// BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager,BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry,BSResource::ID,4096>,16>::NewRoot   bstbtreefile.h:1633
namespace f4m_141b79650 {
struct BlockAllocator;

// One 4 KiB state block.
struct StateBlock
{
    NiPoint3 position;              // 0x000
    uint8_t pad00c[0x990 - 0x00c];
    void* handle;                   // 0x990
    void* context;                  // 0x998
    uint8_t pad9a0[0xffc - 0x9a0];
    uint32_t active;                // 0xffc
};

bool BSBTreeFile_MemoryPager_AllocatePage(BlockAllocator* allocator, StateBlock** block, void** handle);

// Stack of saved state blocks over the current one.
struct StateStack
{
    BlockAllocator* allocator;  // 0x00
    StateBlock* current;        // 0x08
    uint8_t pad10[0x0c];
    uint32_t depth;             // 0x1c

    void BSBTreeFile_BPTree_NewRoot(const NiPoint3& position, void* context);
};

// Saves the current block into a newly allocated one and restarts the current block at position.
void StateStack::BSBTreeFile_BPTree_NewRoot(const NiPoint3& position, void* context)
{
    void* handle = 0;
    StateBlock* saved = 0;
    if (BSBTreeFile_MemoryPager_AllocatePage(allocator, &saved, &handle))
    {
        memcpy_s(saved, sizeof(StateBlock), current, sizeof(StateBlock));
        StateBlock* block = current;
        void* blockHandle = handle;
        new (&block->position) NiPoint3(position);
        block->handle = blockHandle;
        block->context = context;
        block->active = 1;
        ++depth;
    }
}
}   // namespace f4m_141b79650

// @f4 0x141b79770
// BSTEventSource<BSResource::ArchiveRegisteredEvent>::Notify   bstevent.h:207
namespace f4m_141b79780 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141b79780Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown141b79780Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent141b79780;
class Unknown141b79780;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141b79780 {
public:
    virtual ~UnknownSink141b79780();
    virtual int ProcessEvent(const UnknownEvent141b79780* event, Unknown141b79780* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141b79780 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141b79780*> sinks;
    BSTArray<UnknownSink141b79780*> pendingRegisters;
    BSTArray<UnknownSink141b79780*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_2(const UnknownEvent141b79780* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141b79780::BSTEventSource_Notify_2(const UnknownEvent141b79780* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_141b79780

// @f4 0x141b7a690
// BSBTreeFile::PageBasics<BSResource::ID,4096>::QPosForKey   bstbtreefile.h:362
namespace f4m_141b7a6a0 {
namespace BSResource
{
    struct FileID
    {
        uint32_t uiFile;
        uint32_t uiExt;
        uint64_t Key() const { return ((uint64_t)uiExt << 32) | uiFile; }
    };

    struct ID : FileID
    {
        uint32_t uiDir;
        bool operator==(const ID& r) const { return (uiDir == r.uiDir) & (Key() == r.Key()); }
        bool operator<(const ID& r) const { return ((Key() < r.Key()) & (uiDir == r.uiDir)) | (uiDir < r.uiDir); }
    };
}

namespace BSBTreeFile
{
    template <class Key, unsigned int PAGE_SIZE>
    struct PageBasics
    {
        struct InteriorNode
        {
            Key KeyA[204];
            uint64_t uiPageIndexA[205];
        };

        struct InteriorPage
        {
            InteriorNode Node;
            uint32_t uiPad;
            uint32_t uiCount;
        };

        static unsigned int QPosForKey(const InteriorNode* apNode, const Key& arKey);
    };

    template <class Key, unsigned int PAGE_SIZE>
    unsigned int PageBasics<Key, PAGE_SIZE>::QPosForKey(const InteriorNode* apNode, const Key& arKey)
    {
        const InteriorPage* pPage = (const InteriorPage*)apNode;
        unsigned int uiLow = 0;
        unsigned int uiHigh = pPage->uiCount;
        while (uiLow < uiHigh)
        {
            unsigned int uiMid = (uiLow + uiHigh) >> 1;
            const Key& rKey = apNode->KeyA[uiMid];
            if (arKey == rKey)
            {
                uiHigh = uiMid;
                break;
            }
            if (arKey < rKey)
                uiHigh = uiMid;
            else
                uiLow = uiMid + 1;
        }
        return uiHigh;
    }
}

// src: PC_PDB_2019 0x141b7a6a0
template unsigned int BSBTreeFile::PageBasics<BSResource::ID, 4096>::QPosForKey(const BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode* apNode, const BSResource::ID& arKey);
}   // namespace f4m_141b7a6a0

// @f4 0x141b7ad30
// BSTEventSource<BSResource::ArchiveRegisteredEvent>::RegisterSink   bstevent.h:131
namespace f4m_141b7ad40 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink_4(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_141b7ad40

// @f4 0x141b7b3f0
// BSTArray<BSResource::SDirectory2::Cursor *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_141b7b400 {
void BSTArray_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_141b7b400

// @f4 0x141b7b450
// BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_141b7b460 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_141b7b460

// @f4 0x141b7b5d0
// BSTObjectArena<BSResource::Archive2::Index::Entry,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_141b7b5e0 {
struct Block_141b7b5e0 {
    uint64_t raw[0x500 / 8];
    Block_141b7b5e0* next;
};

struct BlockQueue_141b7b5e0 {
    uint64_t unk00;
    Block_141b7b5e0* head;
    Block_141b7b5e0** tailPtr;
    Block_141b7b5e0* tail;
    Block_141b7b5e0* freeList;
    uint64_t unk28;
    Block_141b7b5e0* cur;

    void BSTObjectArenaScrapAlloc_Deallocate(Block_141b7b5e0* blk);
    void BSTObjectArena_RemoveHeadPage(bool freeBlock);
};

// src: reasoned name (pop head block from queue and free or recycle)
void BlockQueue_141b7b5e0::BSTObjectArena_RemoveHeadPage(bool freeBlock) {
    Block_141b7b5e0* blk = head;
    Block_141b7b5e0* next = blk->next;
    if (blk == tail) {
        tailPtr = &head;
        unk28 = 0;
        cur = 0;
        tail = 0;
    } else {
        cur = next;
    }
    if (freeBlock) {
        BSTObjectArenaScrapAlloc_Deallocate(blk);
        head = next;
        return;
    }
    blk->next = freeList;
    freeList = head;
    head = next;
}
}   // namespace f4m_141b7b5e0

// @f4 0x141b7b650
// BSTObjectArena<BSResource::Archive2::Index::Entry,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_141b7b660 {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x500];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x500) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x508);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x28;
    return slot;
}
}   // namespace f4m_141b7b660

// @f4 0x141b7b9e0
// BSBTreeFile::PageBasics<BSResource::ID,4096>::SetAt   bstbtreefile.h:393
namespace f4m_141b7b9f0 {
struct Triple
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
};

struct Object
{
    Triple unknown000[204];
    void* unknown990[1];
};

void BSBTreeFile_PageBasics_SetAt(Object* object, const Triple* source, void* value, uint32_t index)
{
    Triple* destination = &object->unknown000[index];
    if (destination != nullptr)
    {
        destination->unknown000 = source->unknown000;
        destination->unknown004 = source->unknown004;
        destination->unknown008 = source->unknown008;
    }
    object->unknown990[index + 1] = value;
}
}   // namespace f4m_141b7b9f0

// @f4 0x141b7ba80
// BSBTreeFile::PageBasics<BSResource::ID,4096>::ShiftRight   bstbtreefile.h:269
namespace f4m_141b7ba90 {
struct ResourceID_141b7ba90
{
    uint32_t id;
    uint32_t type;
    uint32_t flags;
};

struct InteriorNode_141b7ba90
{
    ResourceID_141b7ba90 KeyA[204];
    uint8_t pad0990[8];
    uint64_t uiPageIndexA[205];
};

extern "C" void* imp_memmove_s;

// src: PC_PDB_2019 0x141b7ba90
void BSBTreeFile_PageBasics_ShiftRight(InteriorNode_141b7ba90* apNode, unsigned int auiStart, unsigned int auiEnd)
{
    unsigned int count = auiEnd - auiStart;
    if (count)
    {
        unsigned int keyBytes = count * sizeof(ResourceID_141b7ba90);
        unsigned int indexBytes = count * sizeof(uint64_t);
        ((errno_t (*)(void*, size_t, const void*, size_t))imp_memmove_s)(apNode->KeyA + auiStart + 1, keyBytes, apNode->KeyA + auiStart, keyBytes);
        ((errno_t (*)(void*, size_t, const void*, size_t))imp_memmove_s)(apNode->uiPageIndexA + auiStart + 1, indexBytes, apNode->uiPageIndexA + auiStart, indexBytes);
    }
}
}   // namespace f4m_141b7ba90

// @f4 0x141b7bb40
// BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry,BSResource::ID,4096>::TryInsertAt   bstbtreefile.h:1837
#pragma push_macro("memmove_s")
namespace f4m_141b7bb50 {
extern int (__cdecl *imp_memmove_s)(void*, size_t, const void*, size_t);
#define memmove_s imp_memmove_s

struct Element_141b7bb50
{
    char data[0x28];
};

Element_141b7bb50* Index_Entry_ctor(Element_141b7bb50* self, const Element_141b7bb50* source) throw();

struct SmallArray_141b7bb50
{
    Element_141b7bb50 items[0x66];
    uint32_t pad[3];
    uint32_t countAndFlag;      // 0xffc

    bool BSBTreeFile_PGFSEDL_TryInsertAt(const Element_141b7bb50* element, uint32_t index);
};

bool SmallArray_141b7bb50::BSBTreeFile_PGFSEDL_TryInsertAt(const Element_141b7bb50* element, uint32_t index)
{
    uint32_t count = countAndFlag & 0x7fffffff;
    if (count < 0x66)
    {
        uint32_t move = count - index;
        if (move != 0)
        {
            uint32_t bytes = move * sizeof(Element_141b7bb50);
            memmove_s(&items[(uint64_t)index + 1], bytes, &items[index], bytes);
        }
        Element_141b7bb50* slot = &items[index];
        if (slot)
            Index_Entry_ctor(slot, element);
        uint32_t newCount = count + 1;
        countAndFlag = newCount | 0x80000000;
        return true;
    }
    return false;
}
}   // namespace f4m_141b7bb50
#pragma pop_macro("memmove_s")

// @f4 0x141b7bbd0
// BSBTreeFile::PageBasics<BSResource::ID,4096>::TryInsertAt   bstbtreefile.h:403
namespace f4m_141b7bbe0 {
struct PathPoint {
    float x;
    float y;
    float z;
};

struct PathBuffer {
    bool BSBTreeFile_PageBasics_TryInsertAt(const PathPoint* point, void* data, uint32_t index);

    PathPoint points[0xcc];
    void* data[0xcd];
    uint32_t unkff8;
    uint32_t count;
};

void BSBTreeFile_PageBasics_ShiftRight(PathBuffer* buffer, uint32_t index, uint32_t count);

// Inserts a point (and its data) at index when there is room.
bool PathBuffer::BSBTreeFile_PageBasics_TryInsertAt(const PathPoint* point, void* pointData, uint32_t index) {
    uint32_t current = count;
    bool hasRoom = current < 0xcc;
    if (hasRoom) {
        BSBTreeFile_PageBasics_ShiftRight(this, index, current);
        new (&points[index]) PathPoint(*point);
        data[index + 1] = pointData;
        count = current + 1;
    }
    return hasRoom;
}
}   // namespace f4m_141b7bbe0

// @f4 0x141b7c1e0
// BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry,BSResource::ID,4096>::TryReplaceAt   bstbtreefile.h:1823
namespace f4m_141b7c1f0 {
extern "C" void Index_Entry_op_assign(void* dst, void* src);

extern "C" bool BSBTreeFile_PGFSEDL_TryReplaceAt(void* self, void* src, uint32_t index, void* src2)
{
    uint64_t offset = static_cast<uint64_t>(index) * 0x28;
    void* dst = static_cast<uint8_t*>(self) + offset;
    Index_Entry_op_assign(src2, dst);
    Index_Entry_op_assign(dst, src);
    return true;
}
}   // namespace f4m_141b7c1f0

// @f4 0x141b7c240
// BSTEventSource<BSResource::ArchiveRegisteredEvent>::UnregisterSink   bstevent.h:166
namespace f4m_141b7c250 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_RemoveFast(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_UnregisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_141b7c250

// @f4 0x141b7cb30
// BSTObjectArena<BSResource::Archive2::Index::Entry,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_141b7cb40 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary500_141b7cb40(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x500) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x500);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_141b7cb40
