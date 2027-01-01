#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x141720410
// hkbContext::hkbContext   hkbcontext.cpp:41
namespace f4m_141720420 {
// Shared object with a 16-bit use count in the low half of its counter word; the high half
// is nonzero while the object takes part in counting.
struct CountedShared
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();  // 18

    uint16_t useCount;  // 08
    uint16_t counted;   // 0A
};

// Adds one to the low 16 bits of the counter word, leaving the high half alone.
__forceinline void AddUse(CountedShared* object)
{
    if (object && object->counted) {
        long* word = (long*)&object->useCount;
        long old;
        do {
            old = *word;
        } while (_InterlockedCompareExchange(word, ((old + 1) ^ old) & 0xFFFF ^ old, old) != old);
    }
}

// Removes one from the low 16 bits; deletes the object when they reach zero.
__forceinline void ReleaseUse(CountedShared* object)
{
    if (object && object->counted) {
        long* word = (long*)&object->useCount;
        long old;
        long updated;
        do {
            old = *word;
            updated = ((old - 1) ^ old) & 0xFFFF ^ old;
        } while (_InterlockedCompareExchange(word, updated, old) != old);
        if ((uint16_t)updated == 0) {
            object->DeleteThis();
        }
    }
}

// Pointer that holds a use on a CountedShared.
struct CountedSharedPtr
{
    CountedSharedPtr() : object(0) {}
    __forceinline CountedSharedPtr& operator=(const CountedSharedPtr& other)
    {
        AddUse(other.object);
        ReleaseUse(object);
        object = other.object;
        return *this;
    }

    CountedShared* object;
};

struct Owner141720420;
void hkbAttachmentManager_setPhysicsInterface(Owner141720420* owner, CountedShared* object);

// Record with a counted shared object and an owner that is told about it.
struct Record141720420
{
    Record141720420* hkbContext_ctor(const Record141720420& other);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    bool unk40;
    uint64_t unk48;
    CountedSharedPtr shared;  // 50
    Owner141720420* owner;    // 58
};

// Copy-constructs this record from another: copies the plain fields, takes a use on the
// shared object and registers it with the owner when there is one.
Record141720420* Record141720420::hkbContext_ctor(const Record141720420& other)
{
    shared.object = 0;
    unk00 = other.unk00;
    unk08 = other.unk08;
    unk10 = other.unk10;
    unk18 = other.unk18;
    unk20 = other.unk20;
    unk28 = other.unk28;
    unk30 = other.unk30;
    unk38 = other.unk38;
    unk40 = other.unk40;
    unk48 = other.unk48;
    shared = other.shared;
    owner = other.owner;
    if (owner) {
        hkbAttachmentManager_setPhysicsInterface(owner, shared.object);
    }
    return this;
}
}   // namespace f4m_141720420

// @f4 0x141720520
// hkbContext::hkbContext   hkbcontext.cpp:75
namespace f4m_141720530 {
class hkbCharacter;
class hkbAttachmentManager;
class hkbBehaviorGraph;

class hkReferencedObject {
public:
    void* pVtable;
    union {
        volatile long iReferences;
        struct {
            uint16_t usCount;
            uint16_t usAllocatedSize;
        };
    };

    void AddReference() const {
        if (!usAllocatedSize) {
            return;
        }
        long iBefore;
        long iAfter;
        do {
            iBefore = iReferences;
            union PackedCount {
                long iWord;
                struct {
                    unsigned uiCount : 16;
                    unsigned uiAlloc : 16;
                };
            } kNext;
            kNext.iWord = iBefore;
            ++kNext.uiCount;
            iAfter = kNext.iWord;
        } while (_InterlockedCompareExchange(
                     &const_cast<hkReferencedObject*>(this)->iReferences,
                     iAfter,
                     iBefore) != iBefore);
    }
};

class hkbPhysicsInterface : public hkReferencedObject {};

void hkbAttachmentManager_setPhysicsInterface(hkbAttachmentManager* apManager, hkbPhysicsInterface* apPhysics);

struct hkBool {
    char m_bool;
    hkBool(bool b) : m_bool(b) {}
};

struct PhysicsRefPtr {
    hkbPhysicsInterface* pPtr;

    explicit PhysicsRefPtr(hkbPhysicsInterface* apPtr) {
        if (apPtr) {
            apPtr->AddReference();
        }
        pPtr = apPtr;
    }
};

// src: PC_PDB_2019 0x141720530
class hkbContext {
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* pRootBehavior;
    hkbBehaviorGraph* pBehavior;
    const void* pNodeToIndexMap;
    void* pEventQueue;
    void* pSharedEventQueue;
    void* pGeneratorOutputListener;
    void* pSyncVariableSetup;
    hkBool m_eventTriggeredTransition;
    void* pNodeIdToInternalState;
    PhysicsRefPtr spPhysicsInterface;
    hkbAttachmentManager* pAttachmentManager;

    hkbContext(hkbCharacter* character, hkbPhysicsInterface* physicsInterface, hkbAttachmentManager* attachmentManager);
};

hkbContext::hkbContext(
    hkbCharacter* character,
    hkbPhysicsInterface* physicsInterface,
    hkbAttachmentManager* attachmentManager)
    : m_character(character),
      pRootBehavior(0),
      pBehavior(0),
      pNodeToIndexMap(0),
      pEventQueue(0),
      pSharedEventQueue(0),
      pGeneratorOutputListener(0),
      pSyncVariableSetup(0),
      m_eventTriggeredTransition(false),
      pNodeIdToInternalState(0),
      spPhysicsInterface(physicsInterface),
      pAttachmentManager(attachmentManager) {
    if (pAttachmentManager) {
        hkbAttachmentManager_setPhysicsInterface(pAttachmentManager, spPhysicsInterface.pPtr);
    }
}
}   // namespace f4m_141720530

// @f4 0x1417205a0
// hkbContext::~hkbContext   hkbcontext.cpp:85
namespace f4m_1417205b0 {
struct RefCounted_14023afc0 {
    void** vtable;
    uint16_t refCount;
    uint16_t unk0a;
};

struct Object_14023afc0 {
    uint64_t unk00[10];
    RefCounted_14023afc0* ptr50;
};

extern "C" void hkbContext_dtor(Object_14023afc0* self)
{
    RefCounted_14023afc0* p = self->ptr50;
    if (p != nullptr && p->unk0a != 0) {
        uint32_t oldVal;
        uint32_t newVal;
        do {
            oldVal = *(uint32_t*)&p->refCount;
            newVal = (oldVal - 1) ^ oldVal;
            newVal = (newVal & 0xFFFF) ^ oldVal;
        } while (_InterlockedCompareExchange((long*)&p->refCount, (long)newVal, (long)oldVal) != (long)oldVal);
        if ((uint16_t)newVal == 0) {
            void** vt = p->vtable;
            typedef void (*Dtor)(RefCounted_14023afc0*);
            ((Dtor)vt[3])(p);
        }
    }
    self->ptr50 = nullptr;
}
}   // namespace f4m_1417205b0

// @f4 0x141720610
// hkbContext::getPhysicsInterface   hkbcontext.cpp:98
namespace f4m_141720620 {
uint64_t hkbContext_getPhysicsInterface(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    if (!(value1 != 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0xa0);
        if (!(value3 == 0)) {
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + 0xf8);
            return value4;
        }
        return value3;
    }
    return value1;
}
}   // namespace f4m_141720620

// @f4 0x141720640
// hkbContext::getWorldUpWS   hkbcontext.cpp:114
namespace f4m_141720650 {
// src: reasoned layout: the fallback record keeps its value at +0x10
struct Record_141720650 {
    void* unk00;  // 00
    void* unk08;  // 08
    char value[8];  // 10
};

struct Inner_141720650 {
    char unk00[0x88];
    Record_141720650* fallback;  // 88
    char unk90[0x10];
    void* primary;               // a0
};

struct Handle_141720650 {
    Inner_141720650* inner;  // 00
};

void* hkbWorld_getUp(void* primary);

// src: reasoned; hkbWorld_getUp on the primary object, or the fallback record's +0x10 value. Name unknown.
void* hkbContext_getWorldUpWS(const Handle_141720650* handle)
{
    Inner_141720650* inner = handle->inner;
    void* primary = inner->primary;
    if (primary) {
        return hkbWorld_getUp(primary);
    }
    return inner->fallback->value;
}
}   // namespace f4m_141720650

// @f4 0x141720670
// hkbContext::getAttachmentManager   hkbcontext.cpp:136
namespace f4m_141720680 {
uint64_t hkbContext_getAttachmentManager(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    if (!(value1 != 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0xa0);
        if (!(value3 == 0)) {
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + 0xf0);
            return value4;
        }
        return value3;
    }
    return value1;
}
}   // namespace f4m_141720680

// @f4 0x1417206a0
// hkbContext::setPhysicsInterface   hkbcontext.cpp:89
namespace f4m_1417206b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    void* m58; // +0x58
};


void hkbAttachmentManager_setPhysicsInterface(void*, void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        unsigned long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (0xffff0000 & oldVal) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkbContext_setPhysicsInterface(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    if (apArg1->m50 != 0)
    {
        HkRemoveReference(apArg1->m50);
    }
    (&apArg1->m50)[0] = apArg2;
    if (apArg1->m58 != 0)
    {
        hkbAttachmentManager_setPhysicsInterface(apArg1->m58, apArg2);
    }
}
}   // namespace f4m_1417206b0

// @f4 0x141720740
// hkbContext::isActive   hkbcontext.cpp:157
namespace f4m_141720750 {
class hkbVariableBindingSet;
class hkbEventQueue;

class hkbBindable : public hkReferencedObject
{
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

struct hkbNodeInfo
{
    hkUint8 precedingMembers[0x3c];
    hkInt8 m_flags;

    bool isActive() const { return ((static_cast<unsigned int>(m_flags) >> 4) & 1) != 0; }
};

class hkbNode : public hkbBindable
{
public:
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbBehaviorGraph
{
public:
    hkbNode* getNodeClone(hkbNode* node) const;

    bool isActive(const hkbNode* node) const
    {
        const hkbNode* clone = getNodeClone(const_cast<hkbNode*>(node));
        return clone && clone->m_nodeInfo && clone->m_nodeInfo->isActive();
    }
};

class hkbCharacter
{
public:
    hkUint8 precedingMembers[0x80];
    hkbBehaviorGraph* m_behavior;
};

class hkbContext
{
public:
    bool isActive(hkbNode* node) const;

private:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_behavior;
    hkbEventQueue* m_eventQueue;
    hkPointerMap<hkbNode*, hkbNode*>* m_nodeToCloneMap;
};

// src: PC_PDB_2019 0x141720750
bool hkbContext::isActive(hkbNode* node) const
{
    if (m_nodeToCloneMap)
        return m_nodeToCloneMap->hasKey(node);

    const hkbBehaviorGraph* behavior = m_behavior ? m_behavior : m_character->m_behavior;
    return behavior->isActive(node);
}
}   // namespace f4m_141720750

// @f4 0x1417207f0
// hkbContext::sendEventToCharacter   hkbcontext.cpp:169
namespace f4m_141720800 {
// src: PC_PDB_2019 0x141720800
// Havok behavior types (src: PC_PDB_2019, layouts from the claim's type table).
extern "C" {
void __declspec(dllimport) EnterCriticalSection(void* lock);
void __declspec(dllimport) LeaveCriticalSection(void* lock);
}

class hkMemoryAllocator {};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkbNode {};

class hkbEventBase {
public:
    int m_id;
    char pad0[4];
    uint64_t m_payload;
};

class hkbEvent : public hkbEventBase {
public:
    hkbEvent() {}
    hkbEvent(const hkbEvent&) {}
    hkbNode* m_sender;
};

class hkbCharacter;

class hkbSymbolIdMap {
public:
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual int convertEventId(int id) const = 0;
};

template <class T> class hkQueue {
public:
    void enqueue(const T& event);
};

class hkbQueuedEvent {
public:
    int m_id;
    char pad0[4];
    uint64_t m_payload;
    hkbNode* m_sender;
    hkbCharacter* m_character;
    int m_queueIndex;
    char pad1[4];
};

class hkbEventQueue {
public:
    hkbQueuedEvent* m_data;
    int m_size;
    int m_capacity;
    char m_lock[0x28];
};

class hkbCharacter {
public:
    char reserved[0xb8];
    hkQueue<hkbEvent>* m_eventQueue;
};

class hkbContext {
public:
    char reserved[0x28];
    hkbEventQueue* m_eventQueue;

    void sendEventToCharacter(hkbEvent e, hkbCharacter* character, hkbSymbolIdMap* eventIdMap) const;
};

// src: PC_PDB_2019 0x141720800
void hkbContext::sendEventToCharacter(hkbEvent e, hkbCharacter* character, hkbSymbolIdMap* eventIdMap) const
{
    if (m_eventQueue)
    {
        const int id = eventIdMap->convertEventId(e.m_id);
        e.m_id = id;
        const uint64_t payload = e.m_payload;
        hkbNode* const sender = e.m_sender;
        hkbEventQueue* const queue = m_eventQueue;
        EnterCriticalSection(queue->m_lock);
        if (queue->m_size == (queue->m_capacity & 0x3fffffff))
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, queue, 0x28);
        hkbQueuedEvent* elem = queue->m_data + queue->m_size;
        if (elem)
        {
            elem->m_id = id;
            elem->m_payload = payload;
            elem->m_sender = sender;
            elem->m_character = character;
            elem->m_queueIndex = -1;
        }
        ++queue->m_size;
        LeaveCriticalSection(queue->m_lock);
    }
    else
    {
        hkbEvent copy;
        copy.m_id = e.m_id;
        copy.m_payload = e.m_payload;
        copy.m_sender = e.m_sender;
        hkQueue<hkbEvent>* const dest = character->m_eventQueue;
        if (eventIdMap)
            copy.m_id = eventIdMap->convertEventId(copy.m_id);
        dest->enqueue(copy);
    }
}
}   // namespace f4m_141720800

// @f4 0x141720900
// hkbContext::markPhysicsForWrite   hkbcontext.cpp:187
namespace f4m_141720910 {
// Does nothing (an empty override or callback).
void hkbContext_markPhysicsForWrite()
{
}
}   // namespace f4m_141720910

// @f4 0x141720910
// hkbContext::unmarkPhysicsForWrite   hkbcontext.cpp:198
namespace f4m_141720920 {
// Does nothing (an empty override or callback).
void hkbContext_unmarkPhysicsForWrite()
{
}
}   // namespace f4m_141720920

// @f4 0x141720920
// hkbContext::assertNotMultithreading   hkbcontext.cpp:209
namespace f4m_141720930 {
// Does nothing (an empty override or callback).
void hkbContext_assertNotMultithreading()
{
}
}   // namespace f4m_141720930

// @f4 0x141720930
// hkPointerMap<hkbNode const *,int,hkContainerHeapAllocator>::StoreCast<hkbNode const *>   hkpointermap.h:91
namespace f4m_141720940 {
void* hkPointerMap_StoreCast(void* value)
{
    return value;
}
}   // namespace f4m_141720940

// @f4 0x141720940
// hkArrayUtil::constructWithCopy<hkbSharedEventQueue::QueueEntry>   hkarrayutil.inl:33
namespace f4m_141720950 {
struct Record
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint32_t unknown020;
};

void hkArrayUtil_constructWithCopy(Record* buffer, int count, const Record* source)
{
    int64_t index = count;
    if (count > 0)
    {
        Record* current = buffer;
        for (; index != 0; --index)
        {
            if (current != nullptr)
            {
                current->unknown000 = source->unknown000;
                current->unknown008 = source->unknown008;
                current->unknown010 = source->unknown010;
                current->unknown018 = source->unknown018;
                current->unknown020 = source->unknown020;
            }
            ++current;
        }
    }
}
}   // namespace f4m_141720950

// @f4 0x141720990
// hkAddByteOffsetConst<hkbSharedEventQueue::QueueEntry>   hkbasetypes.h:57
namespace f4m_1417209a0 {
// hkAddByteOffsetConst_f: adds a byte offset to a buffer pointer.
char* hkAddByteOffsetConst_f(char* a, size_t b) {
    return a + b;
}
}   // namespace f4m_1417209a0

// @f4 0x1417209a0
// hkRefPtr<hkbPhysicsInterface>::hkRefPtr<hkbPhysicsInterface>   hkrefptr.inl:49
namespace f4m_1417209b0 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_1417209b0 {
    hkRefPtr_1417209b0(hkReferencedObject* pointer);

    hkReferencedObject* object;
};

// src: reasoned (hkRefPtr constructor from a pointer: takes a reference)
hkRefPtr_1417209b0::hkRefPtr_1417209b0(hkReferencedObject* pointer)
{
    if (pointer)
        pointer->addReference();
    object = pointer;
}
}   // namespace f4m_1417209b0

// @f4 0x1417209f0
// hkRefPtr<hkbPhysicsInterface>::hkRefPtr<hkbPhysicsInterface>   hkrefptr.inl:11
namespace f4m_141720a00 {
struct C141720a00 {
    char* vptr;               // 0x00
};

// src: reasoned - constructor step that clears the vtable and returns the object
C141720a00* hkRefPtr_ctor(C141720a00* self)
{
    self->vptr = 0;
    return self;
}
}   // namespace f4m_141720a00

// @f4 0x141720a00
// hkbSharedEventQueue::QueueEntry::QueueEntry
namespace f4m_141720a10 {
// Record of a 32-bit key, three pointer-sized values and a trailing 32-bit value.
struct KeyedRecord {
    uint32_t key;
    void* first;
    void* second;
    void* third;
    uint32_t extra;

    KeyedRecord& hkbSharedEventQueue_QueueEntry_ctor(const KeyedRecord& other);
};

// Copies every field from the other record and returns this one.
KeyedRecord& KeyedRecord::hkbSharedEventQueue_QueueEntry_ctor(const KeyedRecord& other)
{
    key = other.key;
    first = other.first;
    second = other.second;
    third = other.third;
    extra = other.extra;
    return *this;
}
}   // namespace f4m_141720a10

// @f4 0x141720a30
// hkbSharedEventQueue::QueueEntry::QueueEntry
namespace f4m_141720a40 {
struct TargetStruct
{
    int32_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* hkbSharedEventQueue_QueueEntry_ctor_2(TargetStruct* self)
{
    self->unk00 = -1;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_141720a40

// @f4 0x141720a50
// hkRefPtr<hkbPhysicsInterface>::~hkRefPtr<hkbPhysicsInterface>   hkrefptr.inl:61
namespace f4m_141720a60 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace f4m_141720a60

// @f4 0x141720ab0
// hkRefPtr<hkbPhysicsInterface>::operator=   hkrefptr.inl:73
namespace f4m_141720ac0 {
struct RefCountedObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void DeleteThis();

    uint16_t refCount;
    uint16_t flags;
};

static inline void IncRef(RefCountedObject* obj)
{
    long* word = (long*)&obj->refCount;
    long oldValue;
    long newValue;
    do {
        oldValue = *word;
        newValue = (oldValue & 0xFFFF0000) | ((oldValue + 1) & 0xFFFF);
    } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
}

static inline uint16_t DecRef(RefCountedObject* obj)
{
    long* word = (long*)&obj->refCount;
    long oldValue;
    long newValue;
    do {
        oldValue = *word;
        newValue = (oldValue & 0xFFFF0000) | ((oldValue - 1) & 0xFFFF);
    } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
    return (uint16_t)newValue;
}

struct RefPtr_141720ac0 {
    RefCountedObject* object;
};

void hkRefPtr_op_assign(RefPtr_141720ac0* self, RefPtr_141720ac0* other)
{
    RefCountedObject* incoming = other->object;
    if (incoming && incoming->flags) {
        IncRef(incoming);
    }
    RefCountedObject* old = self->object;
    if (old && old->flags) {
        if (DecRef(old) == 0) {
            old->DeleteThis();
        }
    }
    self->object = other->object;
}
}   // namespace f4m_141720ac0

// @f4 0x141720b50
// hkRefPtr<hkbPhysicsInterface>::operator=   hkrefptr.inl:109
namespace f4m_141720b60 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_op_assign_2(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_141720b60

// @f4 0x141720c00
// hkArrayBase<hkbSharedEventQueue::QueueEntry>::_pushBack   hkarray.inl:274
namespace f4m_141720c10 {
extern "C" void hkArrayUtil_reserveMore(void* self, void* a, uint32_t size);

struct Cls_141720c10 {
    void* data;
    int32_t size;
    uint32_t flags;
};

struct Elem_141720c10 {
    uint32_t unk00;
    uint32_t pad04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

extern "C" void hkArrayBase_pushBack(Cls_141720c10* self, void* a, Elem_141720c10* src)
{
    uint32_t cap = self->flags & 0x3fffffff;
    if (static_cast<uint32_t>(self->size) == cap) {
        hkArrayUtil_reserveMore(a, self, 0x28);
    }
    int64_t idx = self->size;
    Elem_141720c10* dst = reinterpret_cast<Elem_141720c10*>(
        static_cast<uint8_t*>(self->data) + (idx + idx * 4) * 8);
    if (dst != nullptr) {
        dst->unk00 = src->unk00;
        dst->unk08 = src->unk08;
        dst->unk10 = src->unk10;
        dst->unk18 = src->unk18;
        dst->unk20 = src->unk20;
    }
    ++self->size;
}
}   // namespace f4m_141720c10

// @f4 0x141720c90
// hkbSharedEventQueue::enqueue   hkbsharedeventqueue.inl:10
namespace f4m_141720ca0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
extern "C" void hkArrayUtil_reserveMore(void* a, void* b, uint32_t c);
extern "C" float hkContainerHeapAllocator_s_alloc;

struct Cls_141720ca0 {
    void* data;
    int32_t count;
    uint32_t unk0c;
    uint8_t cs[0x28];
};

struct Entry_141720ca0 {
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
    void* unk18;
    uint32_t unk20;
};

extern "C" void hkbSharedEventQueue_enqueue(Cls_141720ca0* self, const uint64_t* key, void* value)
{
    uint64_t rbp = key[0];
    void* r14 = *reinterpret_cast<void* const*>(reinterpret_cast<const uint8_t*>(key) + 8);
    void* r15 = *reinterpret_cast<void* const*>(reinterpret_cast<const uint8_t*>(key) + 0x10);
    EnterCriticalSection(self->cs);
    uint32_t eax = self->unk0c & 0x3fffffffU;
    if (static_cast<uint32_t>(self->count) == eax) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, self, 0x28);
    }
    int64_t idx = self->count;
    Entry_141720ca0* entry = reinterpret_cast<Entry_141720ca0*>(
        reinterpret_cast<uint8_t*>(self->data) + idx * 0x28);
    if (entry != nullptr) {
        entry->unk00 = static_cast<uint32_t>(rbp);
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(entry) + 8) = r14;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(entry) + 0x10) = r15;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(entry) + 0x18) = value;
        entry->unk20 = 0xffffffffU;
    }
    ++self->count;
    LeaveCriticalSection(self->cs);
}
}   // namespace f4m_141720ca0

// @f4 0x141720d40
// hkbEventQueue::enqueueWithInternalId   hkbeventqueue.inl:29
namespace f4m_141720d50 {
extern "C" void hkQueue_enqueue(void* self, void* value);

struct VTable_141720d50 {
    uint64_t unk_field_1[4];
    uint32_t (*func20)(void* self, uint32_t value);
};

struct Object_141720d50 {
    VTable_141720d50* vtable;
};

extern "C" void hkbEventQueue_enqueueWithInternalId(void* self, uint32_t* value, Object_141720d50* obj)
{
    if (obj != nullptr) {
        uint32_t result = obj->vtable->func20(obj, *value);
        *value = result;
    }
    hkQueue_enqueue(self, value);
}
}   // namespace f4m_141720d50

// @f4 0x141720de0
// hkPointerMap<hkbNode const *,int,hkContainerHeapAllocator>::hasKey   hkpointermap.h:179
namespace f4m_141720df0 {
int hkMapBase_findKey(void* object, long long key);

struct Object_141720df0 {
    char unk00[0xc];
    int limit;  // 0c
};

// src: reasoned; writes whether hkMapBase_findKey's value stays within the limit to *result and returns result. Name unknown.
bool* hkPointerMap_hasKey(Object_141720df0* object, bool* result, long long key)
{
    *result = hkMapBase_findKey(object, key) <= object->limit;
    return result;
}
}   // namespace f4m_141720df0

// @f4 0x141720e50
// hkArray<hkbSharedEventQueue::QueueEntry,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141720e60 {
struct Entry_141720e60 {
    uint32_t key;       
    uint64_t unk08;     
    uint64_t unk10;     
    uint64_t unk18;     
    uint32_t value;     
};

struct EntryArray_141720e60 {
    Entry_141720e60* items;   
    int32_t size;             
    uint32_t sizeAndFlags;    
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, EntryArray_141720e60* array, int32_t itemSize);

void hkArray_pushBack(EntryArray_141720e60* array, const Entry_141720e60* entry)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x28);

    Entry_141720e60* slot = &array->items[array->size];
    if (slot != 0)
    {
        slot->key = entry->key;
        slot->unk08 = entry->unk08;
        slot->unk10 = entry->unk10;
        slot->unk18 = entry->unk18;
        slot->value = entry->value;
    }
    ++array->size;
}
}   // namespace f4m_141720e60
