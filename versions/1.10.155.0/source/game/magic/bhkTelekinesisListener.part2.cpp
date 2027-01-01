#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <Windows.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x140c56ab0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c56ac0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c56ac0

// @f4 0x140c56b00
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c56b10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c56b10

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

// @f4 0x140c56dd0
// <lambda_764327661dc99f0161180f49fdd30bb8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c56de0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_76432766_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c56de0

// @f4 0x140c56e50
// <lambda_87c73fc5b0eeb44eed31efe69b461279>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c56e60 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_87c73fc5_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c56e60

// @f4 0x140c56ee0
// <lambda_2492ca077d4cd03eec4f9355711ac86e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c56ef0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_2492ca07_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c56ef0

// @f4 0x140c56f00
// <lambda_2492ca077d4cd03eec4f9355711ac86e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c56f10 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_2492ca07(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140c56f10

// @f4 0x140c56f50
// <lambda_b5208c8687f0970c7d4bf3680e9a1d9a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c56f60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b5208c86_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c56f60

// @f4 0x140c56fa0
// <lambda_b5208c8687f0970c7d4bf3680e9a1d9a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c56fb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b5208c86(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c56fb0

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

// @f4 0x142a94770
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a94780 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a94780

// @f4 0x142a94780
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a94790 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a94790

// @f4 0x142a94790
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a947a0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a947a0

// @f4 0x142a947a0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a947b0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a947b0

// @f4 0x142a947c0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a947d0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a947d0

// @f4 0x142a947e0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a947f0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a947f0

// @f4 0x142a947f0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a94800 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a94800

// @f4 0x142a94810
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a94820 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a94820

// @f4 0x142a94830
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a94840 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a94840

// @f4 0x142a94850
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a94860 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a94860

// @f4 0x142a94870
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a94880 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a69f94;
extern float DAT_145a69f98;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a69f94 = fBS2HkScaleSC_f;
	DAT_145a69f98 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a94880

// @f4 0x142a948a0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a948b0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a69f84;
extern float DAT_145a69f88;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a69f84 = fHk2BSScaleSC;
	DAT_145a69f88 = fHk2BSScaleSC;
}
}   // namespace f4m_142a948b0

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

// @f4 0x142bd49d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd49e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd49e0

// @f4 0x142bd49e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd49f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd49f0

// @f4 0x142bd49f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd4a00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd4a00
