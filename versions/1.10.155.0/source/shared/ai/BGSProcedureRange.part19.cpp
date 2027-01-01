#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include <float.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <stdlib.h>
#include <type_traits>
#include <stdint.h>
#include "BSSpinLock.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include <string.h>
#include <emmintrin.h>
#include "TESForm.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "hkPlanarPrelude.h"
#include <smmintrin.h>
#include <tmmintrin.h>
#include <stddef.h>
#include <math.h>
#include <stdio.h>
#include <limits.h>

// @f4 0x14001e7b0
// BSPathingStreamWrite::Write<BSPathingLocation>   bspathingstream.h:215
namespace f4m_14001e7b0 {
extern "C" void BSPathingLocation_Write(void*, void*);

bool BSPathingStreamWrite_Write(void* a, void* b)
{
    BSPathingLocation_Write(b, a);
    return true;
}
}   // namespace f4m_14001e7b0

// @f4 0x14001e880
// AutoRegisterCreator<BGSProcedureRange,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterCreator<BGSProcedureRange,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >   bstcreatefactory.h:124
namespace f4m_14001e880 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureRange, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const DAT_142c4b130;
// vtable of AutoRegisterCreator<BGSProcedureRange, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const DAT_142c4b150;

class BSFixedString;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl_3(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureRange, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedure
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureRange(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142c4b130;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_3(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    *creator = &DAT_142c4b150;
    return creator;
}
}   // namespace f4m_14001e880

// @f4 0x14001e8d0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureRange,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureRange,IProcedure>,BSTCrea   bstfactory.h:205
namespace f4m_14001e8d0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureRange, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const DAT_142c4b130;

class BSFixedString;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl_3(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSProcedureRange, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// (constructor): registers the creator under its key with the IProcedure factory manager.
const void** AutoRegisterFactory_BGSProcedureRange(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142c4b130;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_3(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_14001e8d0

// @f4 0x14001e990
// BSAutoLock<BSReadWriteLock,BSAutoLockReadLockPolicy>::BSAutoLock<BSReadWriteLock,BSAutoLockReadLockPolicy>   bsautolock.h:99
namespace f4m_14001e990 {
extern "C" void BSReadWriteLock_LockForRead(void*);

struct S990 {
    void* ptr;
};

S990* BSAutoLock_ctor(S990* self, void* p)
{
    self->ptr = p;
    BSReadWriteLock_LockForRead(p);
    return self;
}
}   // namespace f4m_14001e990

// @f4 0x14001e9b0
// BSAutoLock<BSSpinLock,BSAutoLockDefaultPolicy>::BSAutoLock<BSSpinLock,BSAutoLockDefaultPolicy>   bsautolock.h:99
namespace f4m_14001e9b0 {
extern "C" void BSSpinLock_Lock(void*, int);

struct S9b0 {
    void* ptr;
};

S9b0* BSAutoLock_ctor_2(S9b0* self, void* p)
{
    self->ptr = p;
    BSSpinLock_Lock(p, 0);
    return self;
}
}   // namespace f4m_14001e9b0

// @f4 0x14001eac0
// BSTArray<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>::BSTArray<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_14001eac0 {
class BSTArrayHeapAllocator;

class BSTArrayBase final {
public:
    struct __declspec(align(8)) IAllocatorFunctor {
        virtual ~IAllocatorFunctor() throw() {}
    };
};

template <class T> struct __declspec(align(8)) BSTArrayAllocatorFunctor : public BSTArrayBase::IAllocatorFunctor {
public:
    BSTArrayAllocatorFunctor(T* a) : allocator(a) {}
    T* allocator;
};

extern "C" void BSTArrayHeapAllocator_ctor(void*);
extern "C" void BSTArrayBase_ctor(void*);
extern "C" void BSTArrayBase_InitialReserve(void*, void*, uint32_t, uint32_t);

struct OuterEac0 {
    char pad[0x10];
    char array[0x30];
};

OuterEac0* BSTArray_ctor(OuterEac0* self, uint32_t arg)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(self->array);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)self);
    BSTArrayBase_InitialReserve(self->array, &functor, arg, 0x1c);
    return self;
}
}   // namespace f4m_14001eac0

// @f4 0x14001eb20
// BSTArray<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>::BSTArray<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14001eb20 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14001eb20

// @f4 0x14001ec00
// BSTBTree<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::BSTBTree<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,   bstbtree.h:1214
namespace f4m_14001ec00 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct StorageBlock
{
    uint8_t records[0x40];
    void* activeRecord;
    uint8_t entryData[0x20];
    uint32_t activeCount;
    uint8_t trailingData[0x14];
};

struct RecordStorage;
StorageBlock* BSTObjectArenaHeapAlloc_Allocate(RecordStorage* storage, uint32_t bytes);

struct RecordStorage
{
    uint32_t size;
    uint32_t capacity;
    StorageBlock* block;
    uint64_t readPosition;

    void Initialize()
    {
        capacity = 4;
        size = 0;
        block = 0;
        readPosition = 0;

        StorageBlock* buffer = BSTObjectArenaHeapAlloc_Allocate(this, sizeof(StorageBlock));
        buffer->activeCount = 0;
        buffer->activeRecord = 0;
        block = buffer;
    }
};

struct RecordQueue
{
    void* dispatch;
    RecordStorage storage;

    RecordQueue* BSTBTree_ctor();
};

// BSTBTree<BSFixedString,Setting * __ptr64,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::BSTBTree<BSFixedString,Setting * __ptr64,SettingCo in the 2019 PC symbols; placeholder name kept (template: BSTBTree<BSFixedString,Setting * __ptr64,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::)
RecordQueue* RecordQueue::BSTBTree_ctor()
{
    storage.Initialize();
    return this;
}
}   // namespace f4m_14001ec00

// @f4 0x14001ec60
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHe   bstbtree.h:227
namespace f4m_14001ec60 {
struct ResultEc60 {
    char pad40[0x40];
    void* f40;
    char pad48[0x20];
    uint32_t f68;
};

struct OuterEc60 {
    uint32_t f0;
    uint32_t f4;
    uint64_t f8;
    uint64_t f10;
};

extern "C" ResultEc60* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t);

OuterEc60* BSTBTreePolicy_ctor(OuterEc60* self)
{
    uint64_t zero = 0;
    self->f0 = (uint32_t)zero;
    self->f8 = zero;
    self->f10 = zero;
    self->f4 = 4;
    ResultEc60* r = BSTObjectArenaHeapAlloc_Allocate(self, 0x80);
    r->f68 = (uint32_t)zero;
    r->f40 = (void*)zero;
    self->f8 = (uint64_t)r;
    return self;
}
}   // namespace f4m_14001ec60

// @f4 0x14001ecd0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,Setting *,BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0> > >::BSTHashMapBase<BSTHashMapTraits<   bsthashmap.h:153
namespace f4m_14001ecd0 {
struct StorageBlock
{
    uint8_t records[0x40];
    void* activeRecord;
    uint8_t entryData[0x20];
    uint32_t activeCount;
    uint8_t trailingData[0x14];
};

struct RecordStorage;
StorageBlock* BSTObjectArenaHeapAlloc_Allocate(RecordStorage* storage, uint32_t bytes);

struct RecordStorage
{
    uint32_t size;
    uint32_t capacity;
    StorageBlock* block;
    uint64_t readPosition;

    void Initialize()
    {
        capacity = 4;
        size = 0;
        block = 0;
        readPosition = 0;

        StorageBlock* buffer = BSTObjectArenaHeapAlloc_Allocate(this, sizeof(StorageBlock));
        buffer->activeCount = 0;
        buffer->activeRecord = 0;
        block = buffer;
    }
};

struct RecordQueue
{
    void* dispatch;
    RecordStorage storage;

    RecordQueue* BSTHashMapBase_ctor();
};

RecordQueue* RecordQueue::BSTHashMapBase_ctor()
{
    storage.Initialize();
    return this;
}
}   // namespace f4m_14001ecd0

// @f4 0x14001ed30
// BSTObjectArena<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapA   bstobjectarena.h:145
namespace f4m_14001ed30 {
struct Node;

struct NodeList
{
    uint8_t unknown000[0x8];
    Node* headNode;
    Node** headLink;
    void* tailNode;
    void* owner;
    void* allocator;
    void* storage;
    uint32_t count;
};

void BSTObjectArenaScrapAllocBase_ctor(NodeList* object);

NodeList* BSTObjectArena_ctor(NodeList* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->tailNode = 0;
    object->owner = 0;
    object->headNode = 0;
    object->headLink = &object->headNode;
    object->allocator = 0;
    object->storage = 0;
    object->count = 0;
    return object;
}
}   // namespace f4m_14001ed30

// @f4 0x14001ef00
// SettingCollectionMap<Setting>::SettingCollectionMap<Setting>   setting.h:547
namespace f4m_14001ef00 {
// vftable of SettingCollectionMap<Setting>  src: RTTI
// (??_7?$SettingCollectionMap@VSetting@@@@6B@)
extern char DAT_142c4a858[];

// The 0x80-byte table the map constructor allocates and then clears.
struct AllocResult {
    char pad00[0x40];
    uint64_t field40;
    char pad48[0x20];
    uint32_t field68;
    char pad6c[0x14];
};

// The map embedded in the collection at offset 0x120.
struct SubMap {
    uint32_t count;
    uint32_t capacity;
    void* entries;
    void* allocator;
};

extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void* obj, uint32_t size);

struct Obj {
    char pad0[8];
    bool flag8;
    char pad09[0x107];
    void* field110;
    char pad118[8];
    SubMap map;
};

// Constructs a SettingCollectionMap<Setting>: installs its vftable, clears its
// fields, and allocates and links an empty table into the embedded map.
// src: RTTI (vftable of SettingCollectionMap<Setting>)
void* SettingCollectionMapCtor(Obj* self) {
    self->field110 = nullptr;
    self->flag8 = false;
    ((void**)self)[0] = DAT_142c4a858;
    SubMap* map = &self->map;
    map->count = 0;
    map->capacity = 4;
    map->entries = nullptr;
    map->allocator = nullptr;
    AllocResult* result = (AllocResult*)BSTObjectArenaHeapAlloc_Allocate(map, 0x80);
    result->field68 = 0;
    result->field40 = 0;
    map->entries = result;
    return self;
}
}   // namespace f4m_14001ef00

// @f4 0x14001f380
// BSTObjectArenaScrapAlloc::BSTObjectArenaScrapAlloc   bstobjectarena.h:617
namespace f4m_14001f380 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

void* BSTObjectArenaScrapAlloc_ctor(void* first)
{
    BSTObjectArenaScrapAllocBase_ctor(first);
    return first;
}
}   // namespace f4m_14001f380

// @f4 0x14001faf0
// AutoRegisterCreator<BGSProcedureRange,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::~AutoRegisterCreator<BGSProcedureRange,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >
namespace f4m_14001faf0 {
// Object whose vtable is installed here (src: RTTI IBSTCreator<IProcedure>).
struct IBSTCreator_IProcedure {
    const void* const* vtable;
};

// vtable of IBSTCreator<IProcedure> (src: RTTI .?AU?$IBSTCreator@VIProcedure@@@@)
extern const void* const DAT_142c49d38[];

// src: RTTI (constructor of IBSTCreator<IProcedure> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_IProcedure_14001faf0(IBSTCreator_IProcedure* object)
{
    object->vtable = DAT_142c49d38;
}
}   // namespace f4m_14001faf0

// @f4 0x14001fb00
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureRange,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::~AutoRegisterFactory<BSTDerivedCreator<BGSProcedureRange,IProcedure>,BSTCre
namespace f4m_14001fb00 {
// Object whose vtable is installed here (src: RTTI IBSTCreator<IProcedure>).
struct IBSTCreator_IProcedure {
    const void* const* vtable;
};

// vtable of IBSTCreator<IProcedure> (src: RTTI .?AU?$IBSTCreator@VIProcedure@@@@)
extern const void* const DAT_142c49d38[];

// src: RTTI (constructor of IBSTCreator<IProcedure> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_IProcedure_14001fb00(IBSTCreator_IProcedure* object)
{
    object->vtable = DAT_142c49d38;
}
}   // namespace f4m_14001fb00

// @f4 0x14001fb10
// BGSPackageDataTypeCheck<BGSPackageDataInt,BGSPackageDataInt>::~BGSPackageDataTypeCheck<BGSPackageDataInt,BGSPackageDataInt>
namespace f4m_14001fb10 {
// Object whose vtable is installed here (src: RTTI IPackageDataTypeCheck).
struct IPackageDataTypeCheck {
    const void* const* vtable;
};

// vtable of IPackageDataTypeCheck (src: RTTI .?AVIPackageDataTypeCheck@@)
extern const void* const DAT_142c49858[];

// src: RTTI (constructor of IPackageDataTypeCheck with nothing to do but install its vtable)
void ConstructIPackageDataTypeCheck(IPackageDataTypeCheck* object)
{
    object->vtable = DAT_142c49858;
}
}   // namespace f4m_14001fb10

// @f4 0x14001fb40
// BSAutoLock<BSReadWriteLock,BSAutoLockReadLockPolicy>::~BSAutoLock<BSReadWriteLock,BSAutoLockReadLockPolicy>   bsautolock.h:144
namespace f4m_14001fb40 {
void BSReadWriteLock_UnlockRead(void* apObject);

void BSAutoLock_dtor(void** apThis)
{
	if (*apThis)
		BSReadWriteLock_UnlockRead(*apThis);
}
}   // namespace f4m_14001fb40

// @f4 0x14001fb50
// BSAutoLock<BSSpinLock,BSAutoLockDefaultPolicy>::~BSAutoLock<BSSpinLock,BSAutoLockDefaultPolicy>   bsautolock.h:144
namespace f4m_14001fb50 {
// src: Fallout 4 1.10.163 x64 disassembly
void ReleaseSpinLockIfPresent(BSSpinLock* const* lockSlot)
{
    BSSpinLock* lock = *lockSlot;
    if (lock)
    {
        const uint32_t count = lock->lockCount;
        const uint32_t remaining = count - 1;
        if (remaining == 0)
        {
            lock->owningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(
                (long*)&lock->lockCount,
                static_cast<long>(remaining),
                static_cast<long>(count));
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace f4m_14001fb50

// @f4 0x14001fb80
// BSAutoLockDefaultPolicy<BSSpinLock>::~BSAutoLockDefaultPolicy<BSSpinLock>   bsautolock.h:50
namespace f4m_14001fb80 {
// Does nothing (an empty override or callback).
void BSAutoLockDefaultPolicy_dtor()
{
}
}   // namespace f4m_14001fb80

// @f4 0x14001fb90
// BSAutoLockReadLockPolicy<BSReadWriteLock>::~BSAutoLockReadLockPolicy<BSReadWriteLock>   bsautolock.h:67
namespace f4m_14001fb90 {
// Does nothing (an empty override or callback).
void BSAutoLockReadLockPolicy_dtor()
{
}
}   // namespace f4m_14001fb90

// @f4 0x14001fc70
// BSTArray<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14001fc70 {
struct BGSProcedureRangeExecState_WaypointRecord;  // BGSProcedureRangeExecState::WaypointRecord
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>
struct BGSProcedureRangeExecState_WaypointRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureRangeExecState_WaypointRecordArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14001fc70

// @f4 0x14001fcf0
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::~BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>   bstarray.h:835
namespace f4m_14001fcf0 {
// Object whose vtable is installed here (src: RTTI BSTArrayBase::IAllocatorFunctor).
struct BSTArrayBase_IAllocatorFunctor {
    const void* const* vtable;
};

// vtable of BSTArrayBase::IAllocatorFunctor (src: RTTI .?AUIAllocatorFunctor@BSTArrayBase@@)
extern const void* const DAT_142c496c8[];

// src: RTTI (constructor of BSTArrayBase::IAllocatorFunctor with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSTArrayBase_IAllocatorFunctor_14001fcf0(BSTArrayBase_IAllocatorFunctor* object)
{
    object->vtable = DAT_142c496c8;
}
}   // namespace f4m_14001fcf0

// @f4 0x14001fd00
// BSTArrayConstIterator<BSNavmeshWaypoint>::~BSTArrayConstIterator<BSNavmeshWaypoint>   bstarray.inl:1567
namespace f4m_14001fd00 {
// Does nothing (an empty override or callback).
void BSTArrayConstIterator_dtor()
{
}
}   // namespace f4m_14001fd00

// @f4 0x14001fd10
// BSTArrayConstIterator<BGSProcedureRangeExecState::WaypointRecord>::~BSTArrayConstIterator<BGSProcedureRangeExecState::WaypointRecord>   bstarray.inl:1567
namespace f4m_14001fd10 {
// Does nothing (an empty override or callback).
void BSTArrayConstIterator_dtor_2()
{
}
}   // namespace f4m_14001fd10

// @f4 0x14001fd30
// BSTArrayIterator<BSNavmeshWaypoint>::~BSTArrayIterator<BSNavmeshWaypoint>   bstarray.inl:1668
namespace f4m_14001fd30 {
// Does nothing (an empty override or callback).
void BSTArrayIterator_dtor()
{
}
}   // namespace f4m_14001fd30

// @f4 0x14001fd40
// BSTArrayIterator<BGSProcedureRangeExecState::WaypointRecord>::~BSTArrayIterator<BGSProcedureRangeExecState::WaypointRecord>   bstarray.inl:1668
namespace f4m_14001fd40 {
// Does nothing (an empty override or callback).
void BSTArrayIterator_dtor_2()
{
}
}   // namespace f4m_14001fd40

// @f4 0x14001fd60
// BSTBTree<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::~BSTBTree<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128   bstbtree.h:1219
namespace f4m_14001fd60 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTBTreePolicy_dtor(void*);

void BSTBTree_dtor(Object* apArg1)
{
    BSTBTreePolicy_dtor(&apArg1->m8);
}
}   // namespace f4m_14001fd60

// @f4 0x14001fd70
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::~BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaH   bstbtree.h:237
namespace f4m_14001fd70 {
// src: reasoned name (recursive B-tree style arena block, deduced from the release walk).
struct BTreeBlock {
    struct Value {
        uint64_t key;
        uint64_t payload;
    };

    Value values[4];          // +0x00
    BTreeBlock* children[5];  // +0x40
    uint32_t count;           // +0x68
};

// src: reasoned name (owner of the tree and its free list).
struct BTreeOwner {
    uint32_t nodeCount;       // +0x00
    uint32_t statCounter;     // +0x04
    BTreeBlock* root;         // +0x08
    BTreeBlock* freeList;     // +0x10
};

void BSTBTreePolicy_ClearNode(BTreeOwner* owner, BTreeBlock** link, void* context, bool release);
void BSFixedString_dtor(void* value);
void BSTObjectArenaHeapAlloc_Deallocate(BTreeOwner* owner, void* block);

// Releases every node owned by the tree and empties its free list.
void BSTBTreePolicy_dtor(BTreeOwner* owner)  // src: reasoned name (tree teardown)
{
    void* context;
    BTreeBlock* block = owner->root;
    if (block) {
        uint32_t count = block->count;
        if (count) {
            BTreeBlock::Value* value = block->values;
            BTreeBlock** child = block->children;
            do {
                BSTBTreePolicy_ClearNode(owner, child, &context, true);
                BSFixedString_dtor(value);
                value = value + 1;
                ++child;
            } while (--count);
            BSTBTreePolicy_ClearNode(owner, child, &context, true);
        }
        BSTObjectArenaHeapAlloc_Deallocate(owner, block);
        owner->statCounter -= 4;
    }
    BTreeBlock*& freeListRef = owner->freeList;
    owner->root = nullptr;
    BTreeBlock* freeBlock = freeListRef;
    while (freeBlock) {
        BTreeBlock* dead = freeBlock;
        freeBlock = dead->children[0];
        BSTObjectArenaHeapAlloc_Deallocate(owner, dead);
    }
    owner->nodeCount = 0;
}
}   // namespace f4m_14001fd70

// @f4 0x14001fe60
// BSTObjectArena<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrap   bstobjectarena.h:149
namespace f4m_14001fe60 {
class RefCountedItem
{
public:
    virtual void Destroy(uint32_t flags);

    long refCount;  // 08

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            Destroy(1);
        }
    }
};

class ItemQueue;

// A block holds 32 item slots followed by the link to the next block.
void BSTObjectArenaScrapAlloc_Deallocate(ItemQueue* queue, void** block);
void BSTObjectArenaScrapAllocBase_dtor(ItemQueue* queue);

class ItemQueue
{
public:
    enum { kBlockItems = 32 };

    uint64_t unk00;     // 00
    void** head;        // 08
    void*** tailLink;   // 10
    void** tail;        // 18
    void** freeBlocks;  // 20
    uint64_t unk28;     // 28
    void** front;       // 30
    uint32_t count;     // 38

    void PopBlock()
    {
        void** next = static_cast<void**>(head[kBlockItems]);
        if (head == tail) {
            unk28 = 0;
            front = 0;
            tailLink = &head;
            tail = 0;
        } else {
            front = next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, head);
        head = next;
    }

    void BSTObjectArena_dtor();
};

void ItemQueue::BSTObjectArena_dtor()
{
    while (count != 0) {
        RefCountedItem* item = static_cast<RefCountedItem*>(*front);
        if (item) {
            item->DecRef();
        }
        ++front;
        if (front >= head + kBlockItems) {
            PopBlock();
        }
        --count;
    }
    while (head) {
        PopBlock();
    }
    tail = 0;
    unk28 = 0;
    front = 0;
    tailLink = &head;
    while (freeBlocks) {
        void** next = static_cast<void**>(freeBlocks[kBlockItems]);
        BSTObjectArenaScrapAlloc_Deallocate(this, freeBlocks);
        freeBlocks = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_14001fe60

// @f4 0x1400201a0
// SettingCollectionMap<Setting>::~SettingCollectionMap<Setting>   setting.h:549
namespace f4m_1400201a0 {
// src: RTTI ??_7?$SettingCollectionMap@VSetting@@@@6B@
extern char DAT_142c4a858[];
// src: RTTI ??_7?$SettingCollection@VSetting@@@@6B@
extern char DAT_142c4a6a8[];
extern "C" void BSTBTreePolicy_dtor(void*);
struct S { char pad[0x120]; };
void* SettingCollectionMap_dtor(S* self)
{
    *(void**)self = DAT_142c4a858;
    BSTBTreePolicy_dtor((char*)self + 0x120);
    void* r = DAT_142c4a6a8;
    *(void**)self = r;
    return r;
}
}   // namespace f4m_1400201a0

// @f4 0x1400202d0
// BSTObjectArenaScrapAlloc::~BSTObjectArenaScrapAlloc   bstobjectarena.h:620
namespace f4m_1400202d0 {
extern void BSTObjectArenaScrapAllocBase_dtor();

void BSTObjectArenaScrapAlloc_dtor()
{
    BSTObjectArenaScrapAllocBase_dtor();
}
}   // namespace f4m_1400202d0

// @f4 0x140020610
// BSTSmartPointer<MovementParameters,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_140020610 {
struct Ref { void** vtbl; long refs; };
struct Holder { Ref* ptr; };

Holder* BSTSmartPointer_op_assign_3(Holder* self, Ref* p)
{
    Ref* old = self->ptr;
    if (p == old) return self;
    if (p) _InterlockedIncrement(&p->refs);
    self->ptr = p;
    if (old) {
        long r = _InterlockedDecrement(&old->refs);
        if (r == 0) {
            void** vt = old->vtbl;
            ((void (*)(Ref*, int))vt[0])(old, 1);
        }
    }
    return self;
}
}   // namespace f4m_140020610

// @f4 0x140021180
// AutoRegisterCreator<BGSProcedureRange,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace f4m_140021180 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

class IProcedure;
#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<IProcedure>* AutoRegisterCreator_scalar_deleting_destructor(IBSTCreator<IProcedure>* object, unsigned int flags)
{
    object->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140021180
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x1400211d0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureRange,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace f4m_1400211d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

class IProcedure;
#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<IProcedure>* AutoRegisterFactory_scalar_deleting_destructor(IBSTCreator<IProcedure>* object, unsigned int flags)
{
    object->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400211d0
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x140021220
// BGSPackageDataTypeCheck<BGSPackageDataInt,BGSPackageDataInt>::`scalar deleting destructor'
#pragma push_macro("IPackageDataTypeCheck_DESTRUCTOR_DECLARED")
namespace f4m_140021220 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef IPackageDataTypeCheck_DESTRUCTOR_DECLARED
#define IPackageDataTypeCheck_DESTRUCTOR_DECLARED
class IPackageDataTypeCheck {
public:
    virtual ~IPackageDataTypeCheck() {}
};
#endif

IPackageDataTypeCheck* BGSPackageDataTypeCheck_scalar_deleting_destructor(IPackageDataTypeCheck* object, unsigned int flags)
{
    object->IPackageDataTypeCheck::~IPackageDataTypeCheck();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140021220
#pragma pop_macro("IPackageDataTypeCheck_DESTRUCTOR_DECLARED")

// @f4 0x140021380
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_140021380 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c496c8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTArrayAllocatorFunctor_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c496c8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140021380

// @f4 0x1400213d0
// BSTDerivedCreator<BGSProcedureRange,IProcedure>::`scalar deleting destructor'
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace f4m_1400213d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

class IProcedure;
#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<IProcedure>* BSTDerivedCreator_scalar_deleting_destructor(IBSTCreator<IProcedure>* object, unsigned int flags)
{
    object->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400213d0
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x140021420
// BSTEventSink<MovementMessageUpdateRequestImmediate>::`scalar deleting destructor'
namespace f4m_140021420 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4ac78;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c4ac78;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140021420

// @f4 0x140021510
// BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'
namespace f4m_140021510 {
// Destroys a holder of one counted reference (releasing it) and, when bit 0 of the flags is set, frees the holder to
// the game heap; returns the holder.

class CountedObject
{
public:
	virtual void* DeleteThis(uint32_t a_flags);  // slot 0: deleting destructor

	long refCount;  // 08
};

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	void MemoryManager_Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

struct RefHolder
{
	RefHolder* BSTSmartPointer_scalar_deleting_destructor(uint32_t a_flags);

	CountedObject* object;  // 00
};

RefHolder* RefHolder::BSTSmartPointer_scalar_deleting_destructor(uint32_t a_flags)
{
	CountedObject* held = object;
	if (held && _InterlockedDecrement(&held->refCount) == 0)
		held->DeleteThis(1);
	if (a_flags & 1) {
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
		DAT_1438cc980.MemoryManager_Deallocate(this, false);
	}
	return this;
}
}   // namespace f4m_140021510

// @f4 0x140021630
// SettingCollectionMap<Setting>::`scalar deleting destructor'
namespace f4m_140021630 {
extern "C" {
void BSTBTreePolicy_dtor(void* self);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, int c);
}

extern int DAT_1438cce00;
extern char DAT_1438cc980[];

class Setting { public: virtual void f(); };
template<class T> class SettingCollection { public: virtual void f(); };
template<class T> class SettingCollectionMap { public: virtual void f(); };

void* SettingCollectionMap_scalar_deleting_destructor(void* self, int flag)
{
    ((SettingCollectionMap<Setting>*)self)->SettingCollectionMap<Setting>::SettingCollectionMap();
    BSTBTreePolicy_dtor((char*)self + 0x120);
    ((SettingCollection<Setting>*)self)->SettingCollection<Setting>::SettingCollection();
    if (flag & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_140021630

// @f4 0x140021c40
// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140021c40 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_4(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140021c40

// @f4 0x140021ca0
// BSTArray<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140021ca0 {
struct Outer {
    uint64_t* data;
    uint32_t count;
    uint32_t f12;
    BSTArrayBase array;
};

struct Item {
    uint32_t a, b, c, d, e;
    uint16_t f;
    uint16_t pad;
    uint32_t g;
};

uint32_t BSTArray_Add_3(Outer* self, Item* src)
{
    uint32_t count = self->count;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f((BSTArrayHeapAllocator*)self);
    uint32_t idx = self->array.AddUninitialized(f, count, 0x1c);
    if (idx != 0xFFFFFFFFu) {
        Item* slot = &((Item*)self->data)[idx];
        if (slot) {
            slot->a = src->a;
            slot->b = src->b;
            slot->c = src->c;
            slot->d = src->d;
            slot->e = src->e;
            slot->f = src->f;
            slot->g = src->g;
        }
    }
    return idx;
}
}   // namespace f4m_140021ca0

// @f4 0x1400221b0
// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1400221b0 {
struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkMovementMessageUpdateRequestImmediate*));
}
}   // namespace f4m_1400221b0

// @f4 0x1400221f0
// BSTArray<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1400221f0 {
struct BGSProcedureRangeExecState_WaypointRecord;  // BGSProcedureRangeExecState::WaypointRecord

// BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>
struct BGSProcedureRangeExecState_WaypointRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSProcedureRangeExecState_WaypointRecordArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 28  /* sizeof(BGSProcedureRangeExecState::WaypointRecord) */);
}
}   // namespace f4m_1400221f0

// @f4 0x1400222d0
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::Allocate   bstarray.h:838
namespace f4m_1400222d0 {
class PinnedArrayAllocator;
void BSTArrayHeapAllocator_Allocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_Allocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_Allocate()
{
    BSTArrayHeapAllocator_Allocate(allocator);
}
}   // namespace f4m_1400222d0

// @f4 0x1400224a0
// BSTObjectArena<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_1400224a0 {
// Returns the read position of a paged buffer: at the end of the current page, the start of the next page when
// there is one; otherwise the current position with its owner.

struct Page
{
    unsigned char data[0x100];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x100 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_Begin() const;

    unsigned char unknown000[8];
    void* owner;
    unsigned char unknown010[8];
    Page* page;
    unsigned char unknown020[8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_Begin() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_1400224a0

// @f4 0x1400225e0
// BSTArray<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1400225e0 {
struct BGSProcedureRangeExecState_WaypointRecord;  // BGSProcedureRangeExecState::WaypointRecord

// BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>
struct BGSProcedureRangeExecState_WaypointRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSProcedureRangeExecState_WaypointRecordArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400225e0

// @f4 0x140022640
// BSTObjectArena<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_140022640 {
// Reference-counted object with a virtual destructor.
class RefObject_140022640 {
public:
    virtual ~RefObject_140022640() throw();

    volatile long refCount;
};

struct DequeEntry_140022640 {
    RefObject_140022640* object;

    ~DequeEntry_140022640() throw() {
        RefObject_140022640* o = object;
        if (o && _InterlockedDecrement(&o->refCount) == 0)
            delete o;
    }
};

struct DequeBlock_140022640 {
    DequeEntry_140022640 entries[32];
    DequeBlock_140022640* next;
};

// Paged deque of entries (blocks of 32, spare blocks kept for reuse).
struct BlockDeque_140022640 {
    typedef DequeBlock_140022640 Block;

    void* allocator;
    Block* firstBlock;          // 0x08
    Block** lastLink;           // 0x10
    Block* lastBlock;           // 0x18
    Block* spareBlocks;         // 0x20
    DequeEntry_140022640* back; // 0x28
    DequeEntry_140022640* front;// 0x30
    uint32_t count;             // 0x38

    void BSTObjectArenaScrapAlloc_Deallocate(Block* block) throw();
    void BSTObjectArena_Clear(bool release);
};

void BlockDeque_140022640::BSTObjectArena_Clear(bool release) {
    while (count != 0) {
        front->~DequeEntry_140022640();
        Block* first = firstBlock;
        ++front;
        if (front >= first->entries + 32) {
            Block* next = first->next;
            if (first == lastBlock) {
                back = 0;
                front = 0;
                lastLink = &firstBlock;
                lastBlock = 0;
            } else {
                front = next->entries;
            }
            if (release) {
                BSTObjectArenaScrapAlloc_Deallocate(first);
            } else {
                first->next = spareBlocks;
                spareBlocks = firstBlock;
            }
            firstBlock = next;
        }
        --count;
    }

    while (firstBlock != 0) {
        Block* next = firstBlock->next;
        if (firstBlock == lastBlock) {
            back = 0;
            front = 0;
            lastLink = &firstBlock;
            lastBlock = 0;
        } else {
            front = next->entries;
        }
        if (release) {
            BSTObjectArenaScrapAlloc_Deallocate(firstBlock);
        } else {
            firstBlock->next = spareBlocks;
            spareBlocks = firstBlock;
        }
        firstBlock = next;
    }

    lastBlock = 0;
    back = 0;
    front = 0;
    lastLink = &firstBlock;
    if (release) {
        while (spareBlocks != 0) {
            Block* next = spareBlocks->next;
            BSTObjectArenaScrapAlloc_Deallocate(spareBlocks);
            spareBlocks = next;
        }
    }
}
}   // namespace f4m_140022640

// @f4 0x1400227d0
// BSTObjectArena<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_1400227d0 {
extern "C" {
    void BSTObjectArena_RemoveHeadPage(void* self, uint32_t b);
}

struct S {
    uint64_t f0;
    uint64_t base;
    char pad[0x20];
    uint64_t cur;
    uint32_t count;
};

void BSTObjectArena_ClearFront(S* self, uint8_t b)
{
    void* p = *(void**)self->cur;
    if (p) {
        if (_InterlockedDecrement((long*)((char*)p + 8)) == 0) {
            void** vt = *(void***)p;
            ((void(*)(void*, int))vt[0])(p, 1);
        }
    }
    uint64_t limit = self->base + 0x100;
    self->cur += 8;
    if (self->cur >= limit) BSTObjectArena_RemoveHeadPage(self, b);
    self->count--;
}
}   // namespace f4m_1400227d0

// @f4 0x140022830
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::ClearImpl   bstbtree.h:401
namespace f4m_140022830 {
extern "C" {
    void BSTBTreePolicy_ClearNode(void*, void*, void*, bool);
    void BSTObjectArenaHeapAlloc_Deallocate(void*, void*);
}

struct Node {
    char pad[0x40];
    Node* next;
};

struct S {
    uint32_t f0;
    char pad[4];
    Node* list;
    Node* head;
};

void BSTBTreePolicy_ClearImpl(S* self, bool flag)
{
    char tmp;
    BSTBTreePolicy_ClearNode(self, &self->list, &tmp, flag);
    if (flag) {
        Node* p = self->head;
        while (p) {
            Node* cur = p;
            p = p->next;
            BSTObjectArenaHeapAlloc_Deallocate(self, cur);
        }
    }
    self->f0 = 0;
}
}   // namespace f4m_140022830

// @f4 0x1400228a0
// BSTArray<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_1400228a0 {
// Does nothing (an empty override or callback).
void BSTArray_ConstructDefaultItems()
{
}
}   // namespace f4m_1400228a0

// @f4 0x140022be0
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::Deallocate   bstarray.h:847
namespace f4m_140022be0 {
void BSTArrayHeapAllocator_Deallocate(void*);

struct Object
{
    uint64_t pad0;
    void* vtable;
};

void BSTArrayAllocatorFunctor_Deallocate(Object* apObject)
{
    BSTArrayHeapAllocator_Deallocate(apObject->vtable);
}
}   // namespace f4m_140022be0

// @f4 0x140022cb0
// BSTDerivedCreator<BGSProcedureRange,IProcedure>::Destroy   bstcreatefactory.h:111
namespace f4m_140022cb0 {
class BGSProcedureRange
{
public:
    virtual ~BGSProcedureRange();
};

class BGSProcedureRangeCreator
{
public:
    void BSTDerivedCreator_Destroy(BGSProcedureRange* procedure);
};

void BGSProcedureRangeCreator::BSTDerivedCreator_Destroy(BGSProcedureRange* procedure)
{
    delete procedure;
}
}   // namespace f4m_140022cb0

// @f4 0x140022cf0
// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140022cf0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_140022cf0

// @f4 0x140022d00
// BSTArray<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140022d00 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_140022d00

// @f4 0x140022e00
// BSTObjectArena<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::End   bstobjectarena.h:535
namespace f4m_140022e00 {
struct Page
{
    unsigned char data[0x100];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

struct PagedBuffer
{
    uint8_t unknown000[0x18];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;

    Position BSTObjectArena_End() const;
};

Position PagedBuffer::BSTObjectArena_End() const
{
    unsigned char* where = start;
    if (page && where >= page->data + 0x100 && page->next)
        where = page->next->data;
    return Position(where, 0);
}
}   // namespace f4m_140022e00

// @f4 0x140022fa0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,Setting *,BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0> > >::GetAt   bsthashmap.h:211
namespace f4m_140022fa0 {
extern "C" bool BSTBTreePolicy_Search(void* a, void* b, void* c);

struct Holder {
    char pad[0x10];
    void* ptr;
};

bool BSTHashMapBase_GetAt_4(Holder* self, void* arg2, void* arg3)
{
    void* local = arg3;
    void* p = self->ptr;
    if (p)
        return BSTBTreePolicy_Search(p, arg2, &local);
    return false;
}
}   // namespace f4m_140022fa0

// @f4 0x140023090
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::GetAtImpl   bstbtree.h:338
namespace f4m_140023090 {
extern "C" bool BSTBTreePolicy_Search(void* a, void* b, void* c);

struct Holder {
    void* pad;
    void* ptr;
};

bool BSTBTreePolicy_GetAtImpl(Holder* self, void* arg2, void* arg3)
{
    void* local = arg3;
    void* p = self->ptr;
    if (p)
        return BSTBTreePolicy_Search(p, arg2, &local);
    return false;
}
}   // namespace f4m_140023090

// @f4 0x140023430
// BGSPackageDataTypeCheck<BGSPackageDataInt,BGSPackageDataInt>::GetDefaultTypeName   ipackagedata.h:148
namespace f4m_140023430 {
extern uint8_t kPackageDataIntTypeName_f[];

// Returns the address of a static object.
void* BGSPackageDataTypeCheck_GetDefaultTypeName()
{
    return kPackageDataIntTypeName_f;
}
}   // namespace f4m_140023430

// @f4 0x1400236f0
// BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>::GetPtr   bstsmartpointer.h:76
namespace f4m_1400236f0 {
// Object read by this accessor: the pointer it holds sits at 0.
struct Source00
{
    void* unk00;
};

void* BSTSmartPointer_GetPtr(Source00* self)
{
    return self->unk00;
}
}   // namespace f4m_1400236f0

// @f4 0x140023700
// BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>::GetPtr   bstsmartpointer.h:76
namespace f4m_140023700 {
// Object read by this accessor: the pointer it holds sits at 0.
struct RawHolder
{
    void* unk00;
};

void* BSTSmartPointer_GetPtr_2(RawHolder* self)
{
    return self->unk00;
}
}   // namespace f4m_140023700

// @f4 0x140023a70
// BGSPackageDataTypeCheck<BGSPackageDataInt,BGSPackageDataInt>::GetTypeName   ipackagedata.h:143
namespace f4m_140023a70 {
// Static data object of the package data type check.
extern uint8_t kPackageDataIntTypeName_f[];

// src: RTTI (BGSPackageDataTypeCheck<BGSPackageDataInt>, virtual slot 1)
struct BGSPackageDataTypeCheck140023a70 {
    void* BGSPackageDataTypeCheck_GetTypeName();
};

// Returns the address of the static type data.
void* BGSPackageDataTypeCheck140023a70::BGSPackageDataTypeCheck_GetTypeName()
{
    return kPackageDataIntTypeName_f;
}
}   // namespace f4m_140023a70

// @f4 0x1400241b0
// BSTArray<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1400241b0 {
void BSTArrayBase_InitialReserve(void*, void*, uint32_t, uint32_t);

void BSTArray_InitialReserve(void* self, uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)self);
    BSTArrayBase_InitialReserve((char*)self + 0x10, &functor, count, 0x1c);
}
}   // namespace f4m_1400241b0

// @f4 0x140024230
// BSTArray<BSPathingNode,BSTArrayHeapAllocator>::Insert   bstarray.inl:745
namespace f4m_140024230 {
struct Arr {
    void* data;
    uint32_t capacity;
    uint32_t pad;
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(void*, void*, void*, uint32_t, uint32_t, uint32_t);
void BSPathingNode_ctor(void*, void*);

bool BSTArray_Insert(Arr* self, uint32_t index, void* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)self);
    bool ok = BSTArrayBase_InsertUninitialized(&self->base, &functor, self->data, self->capacity, index, 0x48);
    if (ok) {
        void* p = (char*)self->data + (uint64_t)index * 72;
        if (p)
            BSPathingNode_ctor(p, value);
    }
    return ok;
}
}   // namespace f4m_140024230

// @f4 0x1400242e0
// BSTArray<BSPathingNode,BSTArrayHeapAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_1400242e0 {
extern "C" uint32_t BSTArrayBase_InsertUninitialized(
    BSTArrayBase* array,
    BSTArrayBase::IAllocatorFunctor& allocator,
    void* items,
    uint32_t capacity,
    uint32_t index,
    uint32_t itemSize);

// src: BSTArrayHeapAllocator insertion wrapper
uint32_t InsertUninitialized72(BSTArrayHeapAllocator* allocator, uint32_t index)
{
    const uint32_t capacity = allocator->capacity;
    void* const items = allocator->data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(allocator);
    return BSTArrayBase_InsertUninitialized(
        reinterpret_cast<BSTArrayBase*>(allocator + 1),
        functor, items, capacity, index, 0x48);
}
}   // namespace f4m_1400242e0

// @f4 0x1400244d0
// BSSpinLock::Lock   bsspinlock.h:87
namespace f4m_1400244d0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PDB 1.10.155
// BSSpinLock::Lock
void BSSpinLock_Lock(BSSpinLock* lock, const char* formal)
{
    unsigned long currentThreadId;

    currentThreadId = GetCurrentThreadId();
    if (lock->owningThread == currentThreadId) {
        _InterlockedIncrement((long*)&lock->lockCount);
    } else {
        unsigned int spinCount = 0;
        while (_InterlockedCompareExchange((long*)&lock->lockCount, 1, 0) != 0) {
            unsigned long sleepMs;
            if (spinCount < 0x2710) {
                ++spinCount;
                sleepMs = 0;
            } else {
                sleepMs = 1;
            }
            Sleep(sleepMs);
        }
        lock->owningThread = (unsigned int)currentThreadId;
        _mm_mfence();
    }
}
}   // namespace f4m_1400244d0

// @f4 0x140024550
// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140024550 {
struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkMovementMessageUpdateRequestImmediate*));
}
}   // namespace f4m_140024550

// @f4 0x1400248a0
// BSTObjectArena<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::PageEnd   bstobjectarena.h:66
namespace f4m_1400248a0 {
struct Owner1400248a0 {
    uint8_t unk000[0x100];
    uint8_t unk100[8];

    void* BSTObjectArena_PageEnd();
};

// Returns the address of the member block at offset 0x100.
void* Owner1400248a0::BSTObjectArena_PageEnd()
{
    return unk100;
}
}   // namespace f4m_1400248a0

// @f4 0x1400248b0
// BSTObjectArena<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::PageEndT   bstobjectarena.h:68
namespace f4m_1400248b0 {
struct Owner1400248b0 {
    uint8_t unk000[0x100];
    uint8_t unk100[8];

    void* BSTObjectArena_PageEndT();
};

// Returns the address of the member block at offset 0x100.
void* Owner1400248b0::BSTObjectArena_PageEndT()
{
    return unk100;
}
}   // namespace f4m_1400248b0

// @f4 0x1400248c0
// BSTArray<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_1400248c0 {
// A read-only word at offset 8.
struct DwordAt08
{
    void* unk00;      // 00
    uint32_t unk08;   // 08
};

uint32_t BSTArray_QAllocSize(DwordAt08* self)
{
    return self->unk08;
}
}   // namespace f4m_1400248c0

// @f4 0x1400248d0
// BSTArrayHeapAllocator::QAllocSize   bstarray.h:875
namespace f4m_1400248d0 {
// A read-only word at offset 8 (distinct from the DwordAt08 type already in this unit).
struct DwordAt08B
{
    void* unk00;      // 00
    uint32_t unk08;   // 08
};

uint32_t BSTArrayHeapAllocator_QAllocSize(DwordAt08B* self)
{
    return self->unk08;
}
}   // namespace f4m_1400248d0

// @f4 0x140024900
// SettingT<GameSettingCollection>::QCollection   setting.h:1131
namespace f4m_140024900 {
extern void* SettingT_pCollection;
void SettingT_InitCollection();

void* SettingT_QCollection()
{
    SettingT_InitCollection();
    return SettingT_pCollection;
}
}   // namespace f4m_140024900

// @f4 0x140024920
// SettingT<INISettingCollection>::QCollection   setting.h:1131
namespace f4m_140024920 {
extern void* SettingT_pCollection_2;
void SettingT_InitCollection_2();

void* SettingT_QCollection_2()
{
    SettingT_InitCollection_2();
    return SettingT_pCollection_2;
}
}   // namespace f4m_140024920

// @f4 0x140024a20
// BSTSingletonExplicit<BSPathing>::QInstance   bstsingleton.h:336
namespace f4m_140024a20 {
extern void* DAT_1458ceb18;

// Returns the pointer stored in the global DAT_1458ceb18.
void* BSTSingletonExplicit_QInstance()
{
    return DAT_1458ceb18;
}
}   // namespace f4m_140024a20

// @f4 0x140024a30
// BSTSingletonSDM<BGSRangeFormationsSingleton,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_140024a30 {
extern void* DAT_1458ceb20;

// Returns the pointer stored in the global DAT_1458ceb20.
void* BSTSingletonSDM_QInstance()
{
    return DAT_1458ceb20;
}
}   // namespace f4m_140024a30

// @f4 0x140024a40
// BSTSingletonSDM<MenuTopicManager,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_140024a40 {
extern void* DAT_1458ceb30;

// Returns the pointer stored in the global DAT_1458ceb30.
void* BSTSingletonSDM_QInstance_2()
{
    return DAT_1458ceb30;
}
}   // namespace f4m_140024a40

// @f4 0x140024a50
// BSTSingletonSDM<PlayerCamera,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_140024a50 {
extern void* DAT_1458ceb28;

// Returns the pointer stored in the global DAT_1458ceb28.
void* BSTSingletonSDM_QInstance_3()
{
    return DAT_1458ceb28;
}
}   // namespace f4m_140024a50

// @f4 0x140024a60
// BSTSingletonSDMBase<BSTSDMTraits<BGSRangeFormationsSingleton,BSTSingletonSDMOpStaticBuffer<BGSRangeFormationsSingleton> > >::QInstance   bstsingleton.h:138
namespace f4m_140024a60 {
extern void* DAT_1458ceb20;

// Returns the pointer stored in the global DAT_1458ceb20.
void* BSTSingletonSDMBase_QInstance()
{
    return DAT_1458ceb20;
}
}   // namespace f4m_140024a60

// @f4 0x140024a70
// BSTSingletonSDMBase<BSTSDMTraits<MenuTopicManager,BSTSingletonSDMOpStaticBuffer<MenuTopicManager> > >::QInstance   bstsingleton.h:138
namespace f4m_140024a70 {
extern void* DAT_1458ceb30;

// Returns the pointer stored in the global DAT_1458ceb30.
void* BSTSingletonSDMBase_QInstance_2()
{
    return DAT_1458ceb30;
}
}   // namespace f4m_140024a70

// @f4 0x140024a80
// BSTSingletonSDMBase<BSTSDMTraits<PlayerCamera,BSTSingletonSDMOpStaticBuffer<PlayerCamera> > >::QInstance   bstsingleton.h:138
namespace f4m_140024a80 {
extern void* DAT_1458ceb28;

// Returns the pointer stored in the global DAT_1458ceb28.
void* BSTSingletonSDMBase_QInstance_3()
{
    return DAT_1458ceb28;
}
}   // namespace f4m_140024a80

// @f4 0x140024a90
// BSTSingletonSDMBase<BSTSDMTraits<BGSRangeFormationsSingleton,BSTSingletonSDMOpStaticBuffer<BGSRangeFormationsSingleton> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_140024a90 {
extern void* DAT_1458ceb20;

// Returns the address of the global slot DAT_1458ceb20.
void** BSTSingletonSDMBase_QInstancePtr()
{
    return &DAT_1458ceb20;
}
}   // namespace f4m_140024a90

// @f4 0x140024aa0
// BSTSingletonSDMBase<BSTSDMTraits<MenuTopicManager,BSTSingletonSDMOpStaticBuffer<MenuTopicManager> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_140024aa0 {
extern void* DAT_1458ceb30;

// Returns the address of the global slot DAT_1458ceb30.
void** BSTSingletonSDMBase_QInstancePtr_2()
{
    return &DAT_1458ceb30;
}
}   // namespace f4m_140024aa0

// @f4 0x140024ab0
// BSTSingletonSDMBase<BSTSDMTraits<PlayerCamera,BSTSingletonSDMOpStaticBuffer<PlayerCamera> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_140024ab0 {
extern void* DAT_1458ceb28;

// Returns the address of the global slot DAT_1458ceb28.
void** BSTSingletonSDMBase_QInstancePtr_3()
{
    return &DAT_1458ceb28;
}
}   // namespace f4m_140024ab0

// @f4 0x140024ac0
// BGSPackageDataTypeCheck<BGSPackageDataInt,BGSPackageDataInt>::QInstanceS   ipackagedata.h:153
namespace f4m_140024ac0 {
class BGSPackageDataInt {};
template <class A, class B>
class BGSPackageDataTypeCheck {
public:
    virtual void anchor() {}
};

extern uint32_t DAT_1458ceb10;
extern void* DAT_1458ceb08;
extern char QInstanceS_2_destroy_Instance;
void atexit_f(void*);

void* BGSPackageDataTypeCheck_QInstanceS()
{
    uint32_t f = DAT_1458ceb10;
    if ((f & 1) == 0) {
        DAT_1458ceb10 = f | 1;
        BGSPackageDataTypeCheck<BGSPackageDataInt, BGSPackageDataInt> tmp;
        DAT_1458ceb08 = *(void**)&tmp;
        atexit_f(&QInstanceS_2_destroy_Instance);
    }
    return &DAT_1458ceb08;
}
}   // namespace f4m_140024ac0

// @f4 0x140024cf0
// BGSTypedItem<BGSProcedureRangeExecState,IProcedureTreeExecState>::QType   bgstypeditem.h:46
namespace f4m_140024cf0 {
extern char BGSTypedItem_TypeName;

class BGSProcedureRangeExecState
{
public:
    const void* BGSTypedItem_QType() const;
};

const void* BGSProcedureRangeExecState::BGSTypedItem_QType() const
{
    return &BGSTypedItem_TypeName;
}
}   // namespace f4m_140024cf0

// @f4 0x140024d00
// BGSPackageDataBasicTemplate<IPackageData,int,kPackageDataIntTypeName,&iPackageDataIntDefault>::QTypeS   bgsnamedpackagedata.h:383
namespace f4m_140024d00 {
extern void* kPackageDataIntTypeName_f;

// Returns the address of the global slot kPackageDataIntTypeName_f.
void** BGSPackageDataBasicTemplate_QTypeS()
{
    return &kPackageDataIntTypeName_f;
}
}   // namespace f4m_140024d00

// @f4 0x140024d80
// BSTSingletonExplicit<BSPathing>::QinstancePtr   bstsingleton.h:306
namespace f4m_140024d80 {
extern void* DAT_1458ceb18;

// Returns the address of the global slot DAT_1458ceb18.
void** BSTSingletonExplicit_QinstancePtr()
{
    return &DAT_1458ceb18;
}
}   // namespace f4m_140024d80

// @f4 0x140024fa0
// SettingCollectionMap<Setting>::ReadSettings   setting.h:719
namespace f4m_140024fa0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_140024fa0
{
    explicit ScopedMemoryContext_140024fa0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140024fa0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class Collection_140024fa0;

struct Closure_140024fa0
{
    bool* result;
    Collection_140024fa0* owner;
};

struct Node_140024fa0;
void BSTBTreePolicy_IterateNode(Node_140024fa0* node, Closure_140024fa0* closure) throw();

class Collection_140024fa0
{
public:
    bool SettingCollectionMap_ReadSettings();

    char pad00[0x110];
    void* items;                // 0x110
    char pad118[0x128 - 0x118];
    Node_140024fa0* root;       // 0x128
};

bool Collection_140024fa0::SettingCollectionMap_ReadSettings()
{
    ScopedMemoryContext_140024fa0 scope(0x63);
    bool result = items != 0;
    if (result)
    {
        Closure_140024fa0 closure = { &result, this };
        if (root)
            BSTBTreePolicy_IterateNode(root, &closure);
    }
    return result;
}
}   // namespace f4m_140024fa0

// @f4 0x140025030
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::Reallocate   bstarray.h:844
namespace f4m_140025030 {
class PinnedArrayAllocator;
void BSTArrayHeapAllocator_Reallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_Reallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_Reallocate()
{
    BSTArrayHeapAllocator_Reallocate(allocator);
}
}   // namespace f4m_140025030

// @f4 0x140025040
// BSTEventSource<MovementMessageUpdateRequestImmediate>::RegisterSink   bstevent.h:131
namespace f4m_140025040 {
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

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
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
        if (list->Find(sink) == 0xFFFFFFFF)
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
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140025040

// @f4 0x140025af0
// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140025af0 {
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
}   // namespace f4m_140025af0

// @f4 0x140025c40
// BSTObjectArena<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140025c40 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_140025c40

// @f4 0x140025cc0
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::RemoveImpl   bstbtree.h:326
namespace f4m_140025cc0 {
// BSTBTreePolicy<BSFixedString,Setting*,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>
// (the kit's Setting.h does not model SettingCollectionMap<T>::Entry yet, so placeholder names are used)
class BSFixedString;

struct SettingEntry_140025cc0
{
    void* key;
    void* value;
};

class BTreePolicy_140025cc0
{
public:
    struct Node
    {
        SettingEntry_140025cc0 entries[4];  // 0x00
        Node* children[5];                  // 0x40
        uint32_t count;                     // 0x68
    };
    struct NoOpFunctor {};

    bool BSTBTreePolicy_RemoveImpl(const BSFixedString& arKey);

    uint32_t uiSize;    // 0x00
    Node* pRoot;        // 0x08
    Node* pFreeList;    // 0x10
};

bool BSTBTreePolicy_RemoveEntry(BTreePolicy_140025cc0* tree, BTreePolicy_140025cc0::Node* node, uint32_t& underflow,
                   const BSFixedString& key, BTreePolicy_140025cc0::NoOpFunctor& functor);

// src: PC_PDB_2019 0x140025cc0 (RemoveImpl)
bool BTreePolicy_140025cc0::BSTBTreePolicy_RemoveImpl(const BSFixedString& arKey)
{
    Node* root = pRoot;
    if (root)
    {
        NoOpFunctor functor;
        uint32_t underflow = 0;
        bool removed = BSTBTreePolicy_RemoveEntry(this, root, underflow, arKey, functor);
        if (underflow && root->count == 0 && root->children[0])
        {
            pRoot = root->children[0];
            root->children[0] = pFreeList;
            root->count = 0;
            pFreeList = root;
        }
        uiSize -= removed;
        return removed;
    }
    return false;
}
}   // namespace f4m_140025cc0

// @f4 0x140025e50
// BSTArray<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140025e50 {
struct BGSProcedureRangeExecState_WaypointRecord;  // BGSProcedureRangeExecState::WaypointRecord
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>
struct BGSProcedureRangeExecState_WaypointRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BGSProcedureRangeExecState_WaypointRecordArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 28  /* sizeof(BGSProcedureRangeExecState::WaypointRecord) */);
}
}   // namespace f4m_140025e50

// @f4 0x140026520
// BSTArray<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140026520 {
struct BGSProcedureRangeExecState_WaypointRecord;  // BGSProcedureRangeExecState::WaypointRecord
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>
struct BGSProcedureRangeExecState_WaypointRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BGSProcedureRangeExecState_WaypointRecordArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 28  /* sizeof(BGSProcedureRangeExecState::WaypointRecord) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 28  /* sizeof(BGSProcedureRangeExecState::WaypointRecord) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140026520

// @f4 0x140026a70
// BSAutoLockDefaultPolicy<BSSpinLock>::Unlock   bsautolock.h:46
namespace f4m_140026a70 {
void BSAutoLockDefaultPolicy_Unlock(BSSpinLock* lock)
{
    uint32_t c = lock->lockCount;
    uint32_t next = c - 1;
    if (next == 0) {
        lock->owningThread = next;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, (long)next, (long)c);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}
}   // namespace f4m_140026a70

// @f4 0x140026a90
// BSAutoLockReadLockPolicy<BSReadWriteLock>::Unlock   bsautolock.h:63
namespace f4m_140026a90 {
extern "C" void BSReadWriteLock_UnlockRead(void* self);
// src: PC_PDB_2019 0x140026a90
void BSAutoLockReadLockPolicy_Unlock(void* self) { BSReadWriteLock_UnlockRead(self); }
}   // namespace f4m_140026a90

// @f4 0x140026aa0
// BSSpinLock::Unlock   bsspinlock.h:125
namespace f4m_140026aa0 {
void BSSpinLock_Unlock(BSSpinLock* lock)
{
    uint32_t c = lock->lockCount;
    uint32_t next = c - 1;
    if (next == 0) {
        lock->owningThread = next;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, (long)next, (long)c);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}
}   // namespace f4m_140026aa0

// @f4 0x140026ac0
// BSTEventSource<MovementMessageUpdateRequestImmediate>::UnregisterSink   bstevent.h:166
namespace f4m_140026ac0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140026ac0

// @f4 0x140026c80
// BSPathingStream::Trait<BSPathingLocation>::Write   bspathingstream.h:64
namespace f4m_140026c80 {
bool BSPathingLocation_Write(void*, void*);

bool BSPathingStream_Trait_Write(void* a, void* b)
{
    BSPathingLocation_Write(b, a);
    return true;
}
}   // namespace f4m_140026c80

// @f4 0x140026da0
// SettingCollectionMap<Setting>::WriteSettings   setting.h:697
namespace f4m_140026da0 {
struct CheckContext {
    bool* result;
    void* owner;
};

extern "C" void BSTBTreePolicy_IterateNode_2(void* context, CheckContext* check);

bool SettingCollectionMap_WriteSettings(void* owner)
{
    unsigned char* fields = static_cast<unsigned char*>(owner);
    bool result = *reinterpret_cast<void**>(fields + 0x110) != 0;
    if (result) {
        CheckContext check;
        check.owner = owner;
        void* context = *reinterpret_cast<void**>(fields + 0x128);
        check.result = &result;
        if (context)
            BSTBTreePolicy_IterateNode_2(context, &check);
    }
    return result;
}
}   // namespace f4m_140026da0

// @f4 0x140026f60
// BSTArray<BSNavmeshWaypoint,BSTArrayHeapAllocator>::begin   bstarray.inl:286
namespace f4m_140026f60 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};


Object2* BSTArray_begin(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m10 == 0)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    apArg2->m0 = apArg1->m0;
    return apArg2;
}
}   // namespace f4m_140026f60

// @f4 0x140026f80
// BSTArray<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>::begin   bstarray.inl:286
namespace f4m_140026f80 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};


Object2* BSTArray_begin_2(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m10 == 0)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    apArg2->m0 = apArg1->m0;
    return apArg2;
}
}   // namespace f4m_140026f80

// @f4 0x140026fa0
// BSTArray<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>::begin   bstarray.inl:276
namespace f4m_140026fa0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};


Object2* BSTArray_begin_3(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m10 == 0)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    apArg2->m0 = apArg1->m0;
    return apArg2;
}
}   // namespace f4m_140026fa0

// @f4 0x140026fe0
// BSTObjectArena<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_140026fe0 {
// Returns the read position of a paged buffer: at the end of the current page, the start of the next page when
// there is one; otherwise the current position with its owner.

struct Page
{
    unsigned char data[0x100];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x100 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_begin() const;

    unsigned char unknown000[8];
    void* owner;
    unsigned char unknown010[8];
    Page* page;
    unsigned char unknown020[8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_begin() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_140026fe0

// @f4 0x142b51d50
// `BGSPackageDataTypeCheck<BGSPackageDataInt,BGSPackageDataInt>::QInstanceS'::`2'::`dynamic atexit destructor for 'Instance''
namespace f4m_142b51d60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49858;
extern void* DAT_1458ceb08;

void QInstanceS_2_destroy_Instance_5()
{
    DAT_1458ceb08 = &DAT_142c49858;
}
}   // namespace f4m_142b51d60
