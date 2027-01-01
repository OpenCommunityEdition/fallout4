#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <Windows.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x140c56b50
// bhkTelekinesisListener::SubscribeForContacts   bhktelekinesislistener.cpp:30
namespace f4m_140c56b60 {
extern unsigned char bhkTelekinesisListener_onContactImpulseEvent[];
extern unsigned char DAT_142d2d9b0[];
extern __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks;
void hkSignal2_subscribe(__int64, __int64, __int64);
__int64 hknpWorld_getEventSignal(__int64, int, int);
void hknpBSWorld_markForWrite(__int64);
void hknpBSWorld_unmarkForWrite(__int64);
void hknpBSWorld_unmarkForRead(__int64);
__int64 bhkNPCollisionObject_GetBodyId(__int64, __int64);
__int64 bhkNPCollisionObject_AccessWorld();

void bhkTelekinesisListener_SubscribeForContacts(__int64 value)
{
    __int64 value2;
    __int64 value3;
    __int64 value4;
    unsigned int value5;
    __int64 value6;
    __int64 value7;
    value2 = bhkNPCollisionObject_AccessWorld();
    value3 = value2;
    if (value2 != 0) {
        value4 = value2;
        value5 = 1;
        if (bhkAutoWorldMark_UseEmptyMarks == 0) {
            hknpBSWorld_markForWrite(value4);
        } else {
            value4 = 0;
            value5 = (unsigned int)value4 + 2;
        }
        hkSignal2_subscribe(hknpWorld_getEventSignal(value3, 3, (unsigned int)*(int*)bhkNPCollisionObject_GetBodyId(value, (__int64)&value7)), (__int64)bhkTelekinesisListener_onContactImpulseEvent, (__int64)DAT_142d2d9b0);
        if (value4 != 0) {
            value6 = value4;
            if (value5 == 0) {
                hknpBSWorld_unmarkForRead(value6);
                goto done;
            }
            hknpBSWorld_unmarkForWrite(value6);
        }
        done:;
    }
}
}   // namespace f4m_140c56b60

// @f4 0x140c56c20
// bhkTelekinesisListener::UnsubscribeForContacts   bhktelekinesislistener.cpp:39
namespace f4m_140c56c30 {
// src: Havok (hkBool)
class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) : m_bool((char)b) {}

    char m_bool;
};

// src: Havok (hknpBodyId)
struct hknpBodyId
{
    hknpBodyId() {}

    unsigned int m_serialAndIndex;
};

// src: Havok (hknpEventType)
struct hknpEventType
{
    enum Enum
    {
        CONTACT_IMPULSE = 3
    };
};

struct hknpEventHandlerInput;
struct hknpEvent;

// src: Havok (hkSignal)
class hkSignal
{
public:
    hkBool unsubscribeInternal(void* object, const void* method, int methodSize);
};

// src: Havok (hknpEventSignal: hkSignal2<const hknpEventHandlerInput&, const hknpEvent&>)
struct hknpEventSignal : public hkSignal
{
    typedef void (*Callback)(const hknpEventHandlerInput&, const hknpEvent&);

    hkBool unsubscribe(Callback callback) { return unsubscribeInternal(0, &callback, sizeof(callback)); }
};

// src: Havok (hknpWorld)
class hknpWorld
{
public:
    hknpEventSignal& getEventSignal(hknpEventType::Enum type, hknpBodyId bodyId);
};

// src: PC_PDB_2019 (hknpBSWorld)
class hknpBSWorld : public hknpWorld
{
};

void hknpBSWorld_markForWrite(hknpBSWorld* apWorld) throw();  // hknpBSWorld::markForWrite
void hknpBSWorld_unmarkForWrite(hknpBSWorld* apWorld) throw();  // hknpBSWorld::unmarkForWrite
void hknpBSWorld_unmarkForRead(hknpBSWorld* apWorld) throw();  // hknpBSWorld::unmarkForRead

// Set while this thread is inside the Havok step, so the world is not marked again.
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// Marks a world for writing for the lifetime of the object, unless this thread is inside the Havok step.  Reasoned name.
struct bhkWorldWriteScope
{
    enum Mode
    {
        MODE_READ = 0,
        MODE_WRITE = 1,
        MODE_NONE = 2
    };

    bhkWorldWriteScope(hknpBSWorld* apWorld) : pWorld(apWorld), eMode(MODE_WRITE)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (pWorld)
                hknpBSWorld_markForWrite(pWorld);
        }
        else
        {
            pWorld = 0;
            eMode = MODE_NONE;
        }
    }

    ~bhkWorldWriteScope()
    {
        if (pWorld)
        {
            if (eMode == MODE_READ)
                hknpBSWorld_unmarkForRead(pWorld);
            else
                hknpBSWorld_unmarkForWrite(pWorld);
        }
    }

    hknpBSWorld* pWorld;
    int eMode;
};

// src: PC_PDB_2019 (bhkNPCollisionObject)
class bhkNPCollisionObject
{
public:
    hknpBodyId GetBodyId() const;
};

hknpBSWorld* bhkNPCollisionObject_AccessWorld(bhkNPCollisionObject* apColObj) throw();  // bhkNPCollisionObject::AccessWorld (src: PC_PDB_2019)

namespace bhkTelekinesisListener
{
    void onContactImpulseEvent(const hknpEventHandlerInput& arInput, const hknpEvent& arEvent);
    void UnsubscribeForContacts(bhkNPCollisionObject* apColObj) throw();
}

// src: PC_PDB_2019 0x140c56c30
// Stops listening for the contact impulses of the collision object's body.
void bhkTelekinesisListener::UnsubscribeForContacts(bhkNPCollisionObject* apColObj) throw()
{
    hknpBSWorld* pWorld = bhkNPCollisionObject_AccessWorld(apColObj);
    if (pWorld)
    {
        bhkWorldWriteScope kLock(pWorld);
        hknpEventSignal& kSignal = pWorld->getEventSignal(hknpEventType::CONTACT_IMPULSE, apColObj->GetBodyId());
        kSignal.unsubscribe(onContactImpulseEvent);
    }
}
}   // namespace f4m_140c56c30

// @f4 0x140c56d00
// bhkTelekinesisListener::onContactImpulseEvent   bhktelekinesislistener.cpp:48
namespace f4m_140c56d10 {
struct RefCounted {
    virtual void vf0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Form {
    char pad[0x20];
    RefCounted ref;
};

struct Link {
    char pad[16];
    void* owner;
    void* GetOwner() const { return owner; }
};

struct Entry {
    char pad[0x88];
    Link* link;
};

struct Table {
    char pad[0x20];
    Entry* entries;
    char pad28[0x668];
    char lock[8];
};

struct Selector {
    Table* table;
    char pad[0x18];
    int side;
};

struct IdPair {
    char pad[8];
    int ids[2];
};

void hknpThreadSafetyCheck_acquireReadAccess(void* lock);
void hknpThreadSafetyCheck_releaseReadAccess(void* lock);
Form* TESObjectREFR_FindReferenceFor3D(void* owner);

void bhkTelekinesisListener_onContactImpulseEvent_2(Selector* selector, IdPair* pair)
{
    if (pair->ids[0] == 0x7FFFFFFF || pair->ids[1] == 0x7FFFFFFF)
        return;
    Table* table = selector->table;
    unsigned int which = 1 - selector->side;
    __int64 id = pair->ids[which];
    hknpThreadSafetyCheck_acquireReadAccess(table->lock);
    Entry* entry = &table->entries[id];
    hknpThreadSafetyCheck_releaseReadAccess(table->lock);
    Link* link = entry->link;
    void* owner = link ? link->GetOwner() : 0;
    if (owner) {
        Form* form = TESObjectREFR_FindReferenceFor3D(owner);
        if (form) {
            _InterlockedIncrement(&form->ref.refCount);
            RefCounted* ref = &form->ref;
            if ((_InterlockedDecrement(&ref->refCount) & 0x3FF) == 0)
                ref->DeleteThis();
        }
    }
}
}   // namespace f4m_140c56d10

// @f4 0x142a94730
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a94740 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a94740

// @f4 0x142a94760
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a94770 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a94770

// @f4 0x142bd4970
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd4980 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bd4980() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bd4980
