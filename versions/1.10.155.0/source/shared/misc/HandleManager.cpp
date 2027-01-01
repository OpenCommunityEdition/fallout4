#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1401d4be0
// HandleManager::KillSDM   handlemanager.cpp:30
namespace f4m_1401d4bf0 {
void BSPointerHandleManager_KillSDM();

void HandleManager_KillSDM(void)
{
    BSPointerHandleManager_KillSDM();
    return;
}
}   // namespace f4m_1401d4bf0

// @f4 0x1401d4bf0
// HandleManager::WarnForUndestroyedHandles   handlemanager.cpp:43
namespace f4m_1401d4c00 {
struct BSReadWriteLock {
    void BSReadWriteLock_LockForRead();
    void BSReadWriteLock_UnlockRead();
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();

    long refCount;
};

class TESForm {
public:
    virtual ~TESForm();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

struct HandleEntry {
    uint32_t flags;
    uint32_t unk04;
    BSHandleRefObject* object;
};

extern BSReadWriteLock BSPointerHandleManager_HandleManagerLock;
extern HandleEntry BSPointerHandleManager_HandleEntries[0x200000];

// Visits every live reference in the handle table under the read lock.
void HandleManager_WarnForUndestroyedHandles()
{
    BSPointerHandleManager_HandleManagerLock.BSReadWriteLock_LockForRead();
    HandleEntry* entry = BSPointerHandleManager_HandleEntries;
    for (int i = 0; i < 0x200000; ++i) {
        const HandleEntry& e = *entry;
        if (e.flags & 0x4000000) {
            BSHandleRefObject* object = e.object;
            if (object) {
                TESObjectREFR* ref = reinterpret_cast<TESObjectREFR*>(reinterpret_cast<uint8_t*>(object) - 0x20);
                if (ref) {
                    ref->Slot58();
                }
            }
        }
        ++entry;
    }
    BSPointerHandleManager_HandleManagerLock.BSReadWriteLock_UnlockRead();
}
}   // namespace f4m_1401d4c00

// @f4 0x1401d4c70
// <lambda_7be5bd62e49dc730184db9e933a2ea42>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401d4c80 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_7be5bd62_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401d4c80

// @f4 0x1401d4cf0
// <lambda_e741fc29d3e9a9e400852e57aefc4889>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401d4d00 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_e741fc29_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401d4d00

// @f4 0x1401d4d80
// <lambda_cacb699c3f1483d011179ed1b376a059>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401d4d90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_cacb699c_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401d4d90

// @f4 0x1401d4dd0
// <lambda_cacb699c3f1483d011179ed1b376a059>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1401d4de0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_cacb699c(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401d4de0

// @f4 0x1401d4e50
// <lambda_a06b38bfa99496107920c479b587b591>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401d4e60 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_a06b38bf_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1401d4e60

// @f4 0x1401d4e70
// <lambda_a06b38bfa99496107920c479b587b591>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1401d4e80 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_a06b38bf(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1401d4e80

// @f4 0x1401d4ec0
// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::KillSDM   bspointerhandlemanager.h:144
namespace f4m_1401d4ed0 {
extern "C" void BSReadWriteLock_LockForWrite(void*);
extern "C" void BSReadWriteLock_UnlockWrite(void*);

struct RefObject_1401d4ed0 {
    virtual void Unused();
    virtual void Delete();
    volatile long m_refCount;
};

struct HandleEntry_1401d4ed0 {
    unsigned int m_flags;
    unsigned int m_pad;
    RefObject_1401d4ed0* m_pObject;
};

struct HalfEntry_1401d4ed0 {
    unsigned int m_flags;
    unsigned int m_pad;
};

extern char BSPointerHandleManager_HandleManagerLock;
extern int BSPointerHandleManager_iFreeListHead;
extern volatile unsigned int BSPointerHandleManager_iFreeListTail;
extern HandleEntry_1401d4ed0 BSPointerHandleManager_HandleEntries[];

// addr: 0x1401d4ed0
// src: Fallout PC_PDB_2019 0x1401d4ed0
void BSPointerHandleManager_KillSDM()
{
    BSReadWriteLock_LockForWrite(&BSPointerHandleManager_HandleManagerLock);

    for (unsigned int i = 0; i < 0x200000; ++i) {
        HandleEntry_1401d4ed0& entry = BSPointerHandleManager_HandleEntries[i];
        if (entry.m_flags & 0x4000000) {
            RefObject_1401d4ed0* pObject = entry.m_pObject;
            pObject->m_refCount &= 0x3ff;
            RefObject_1401d4ed0* pObject2 = entry.m_pObject;
            if (pObject2 != 0) {
                entry.m_pObject = 0;
                long now = _InterlockedDecrement(&pObject2->m_refCount);
                if ((now & 0x3ff) == 0)
                    pObject2->Delete();
            }

            unsigned int next = BSPointerHandleManager_iFreeListTail;
            entry.m_flags &= 0xfbffffff;
            if (next == 0xffffffff) {
                BSPointerHandleManager_iFreeListHead = (int)i;
            } else {
                unsigned long long n = BSPointerHandleManager_iFreeListTail;
                HalfEntry_1401d4ed0* p = (HalfEntry_1401d4ed0*)BSPointerHandleManager_HandleEntries;
                p[n * 2].m_flags = (p[n * 2].m_flags & 0xffe00000) | (i & 0x1fffff);
            }
            entry.m_flags = (entry.m_flags & 0xffe00000) | (i & 0x1fffff);
            BSPointerHandleManager_iFreeListTail = i;
        }
    }

    BSReadWriteLock_UnlockWrite(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1401d4ed0

// @f4 0x1429b2380
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429b2390 {
class BSHandleRefObject;

struct HandleEntry
{
    BSHandleRefObject* object;
    uint64_t unk08;
};

extern HandleEntry DAT_1438cd038[0x200000];

void destroy_HandleEntries();
int atexit_f(void (*func)());

// Clears the object pointer of every handle entry and schedules the table's release at exit.
void init_HandleEntries()
{
    int remaining = 0x1fffff;
    HandleEntry* entry = DAT_1438cd038;
    do
    {
        entry->object = 0;
        ++entry;
    } while (--remaining >= 0);
    atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_1429b2390

// @f4 0x1429b23b0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429b23c0 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429b23c0

// @f4 0x1429b23c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429b23d0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429b23d0

// @f4 0x1429b23d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429b23e0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429b23e0

// @f4 0x1429b23e0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429b23f0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429b23f0

// @f4 0x142b5aa20
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b5aa30 {
class BSHandleRefObject142b5aa30 {
public:
    virtual ~BSHandleRefObject142b5aa30();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b5aa30 {
    BSHandleRefObject142b5aa30* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b5aa30 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b5aa30()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b5aa30* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b5aa30* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b5aa30

// @f4 0x142b5aa80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b5aa90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b5aa90

// @f4 0x142b5aa90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b5aaa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b5aaa0
