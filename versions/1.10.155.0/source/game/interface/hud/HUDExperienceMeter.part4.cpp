#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"

// @f4 0x140a2e2d0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a2e2e0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a2e2e0

// @f4 0x140a2e320
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a2e330 {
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
}   // namespace f4m_140a2e330

// @f4 0x140a2e500
// HUDExperienceMeter::~HUDExperienceMeter   hudexperiencemeter.cpp:41
namespace f4m_140a2e510 {
extern "C" void* DAT_142d156f8;
extern "C" void* DAT_142d15748;
extern "C" void* DAT_142d156e0;
extern "C" void* DAT_142d156c8;
extern "C" void* DAT_145a61110;
extern "C" void BSTEventSource_UnregisterSink(void* self, void* sink);
extern "C" void BSGFxShaderFXTarget_dtor(void* self);
extern "C" void HUDComponentBase_dtor(void* self);

struct Cls_140a2e510 {
    uint8_t unk00[0x50];
    uint8_t unk50[0x1a8];
    uint8_t unk1f8[0x60];
    uint8_t unk258[0x60];
    uint8_t unk2b8[0x50];
    uint8_t unk308[0xb0];
    uint8_t unk3b8[0x14];
    uint8_t unk3cc;
};

extern "C" void HUDExperienceMeter_dtor(Cls_140a2e510* self)
{
    *reinterpret_cast<void**>(self) = &DAT_142d156f8;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x50) = &DAT_142d15748;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x3b8) = &DAT_142d156e0;
    void* rcx = DAT_145a61110;
    if (rcx != nullptr) {
        BSTEventSource_UnregisterSink(reinterpret_cast<uint8_t*>(rcx) + 0x10, reinterpret_cast<uint8_t*>(self) + 0x3b8);
    }
    if (self->unk3cc != 0) {
        self->unk3cc = 0;
    }
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x3b8) = &DAT_142d156c8;
    BSGFxShaderFXTarget_dtor(reinterpret_cast<uint8_t*>(self) + 0x308);
    BSGFxShaderFXTarget_dtor(reinterpret_cast<uint8_t*>(self) + 0x258);
    BSGFxShaderFXTarget_dtor(reinterpret_cast<uint8_t*>(self) + 0x1a8);
    BSGFxShaderFXTarget_dtor(reinterpret_cast<uint8_t*>(self) + 0xf8);
    HUDComponentBase_dtor(self);
}
}   // namespace f4m_140a2e510

// @f4 0x140a2e8a0
// <lambda_013b96c52065e8d62955b8765781d534>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a2e8b0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_013b96c5_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a2e8b0

// @f4 0x140a2e920
// <lambda_69f812a30fb672c5436626776960ebe7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a2e930 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_69f812a3_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a2e930

// @f4 0x140a2e9b0
// <lambda_b1e2890bd6e0fdeefcc320d468bff287>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a2e9c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_b1e2890b_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a2e9c0

// @f4 0x140a2e9d0
// <lambda_b1e2890bd6e0fdeefcc320d468bff287>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a2e9e0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_b1e2890b(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a2e9e0

// @f4 0x140a2ea20
// <lambda_f0d0df917dc272e19fd978412f619579>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a2ea30 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a2ea30 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a2ea30 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a2ea30* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140a2ea30* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_f0d0df91_op_call(void* context, Entry140a2ea30** item)
{
    EntryManager140a2ea30* manager = DAT_1438ccfd0;
    Entry140a2ea30* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a2ea30

// @f4 0x140a2ea70
// <lambda_f0d0df917dc272e19fd978412f619579>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a2ea80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f0d0df91(ManagedObject* const& object)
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
}   // namespace f4m_140a2ea80

// @f4 0x140a2fa20
// HUDExperienceMeter::`scalar deleting destructor'
namespace f4m_140a2fa30 {
void HUDExperienceMeter_dtor(void* object);
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: reasoned name (scalar deleting destructor: runs the destructor, then returns the block to the pool)
void* PooledObject140a2fa30_DeletingDestructor(void* object, unsigned int flags)
{
    HUDExperienceMeter_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140a2fa30

// @f4 0x140a2fc30
// BSTValueEventSink<ExperienceMeterDisplayEvent>::CopyEventData   bstvalueevent.h:238
namespace f4m_140a2fc40 {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

struct ExperienceMeterDisplayData {
    uint32_t XPAmount;
    float ProgressPercent;
    bool ShowLevelUp;
    bool SyncedXP;
};

template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            new (&AlignedBuffer) T(a_other.AlignedBuffer);
            hasValue = true;
        }
    }
    void Reset()
    {
        if (hasValue) {
            hasValue = false;
        }
    }

    T AlignedBuffer;     // +0x00
    bool hasValue;       // +0x0c
};

template <class T>
class BSTValueEvent {
public:
    BSTOptional<T> OptionalValue;
};

class ExperienceMeterDisplayEvent : public BSTValueEvent<ExperienceMeterDisplayData> {};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<ExperienceMeterDisplayData> OptionalValue;     // +0x00
        bool EventReceived;     // +0x10
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x1c
};

// src: PC_PDB_2019 0x140a2fc40
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<ExperienceMeterDisplayEvent>::BSTEventValueData
BSTValueEventSink<ExperienceMeterDisplayEvent>::CopyEventData(CopyEventDataAction eActionFlag)
{
    BSAutoLock<BSSpinLock> lock(DataLock);
    BSTEventValueData result(EventDataStruct);
    if (IsActionSet(eActionFlag, kClearEventReceived)) {
        EventDataStruct.EventReceived = false;
    }
    if (IsActionSet(eActionFlag, kClearValue)) {
        EventDataStruct.OptionalValue.Reset();
    }
    return result;
}
}   // namespace f4m_140a2fc40

// @f4 0x142a79e10
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a79e20 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a79e20

// @f4 0x142a79e80
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a79e90 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a79e90

// @f4 0x142a79ea0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a79eb0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a79eb0

// @f4 0x142a79ec0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a79ed0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a79ed0

// @f4 0x142a79ee0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a79ef0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a79ef0

// @f4 0x142a79f00
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a79f10 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a61104;
extern float DAT_145a61108;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a61104 = fBS2HkScaleSC_f;
	DAT_145a61108 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a79f10

// @f4 0x142a79f30
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a79f40 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a610f4;
extern float DAT_145a610f8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a610f4 = fHk2BSScaleSC;
	DAT_145a610f8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a79f40

// @f4 0x142bc89e0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc89f0 {
struct HandleReference
{
    virtual ~HandleReference();
    virtual void DeleteThis();
    volatile long references;
};

struct HandleSlot
{
    HandleReference* object;
    uint32_t generation;
    uint32_t state;
};

extern HandleSlot DAT_1438cd038[0x200000];

void destroy_HandleEntries()
{
    int32_t index = 0x1fffff;
    HandleSlot* slot = DAT_1438cd038 + 0x200000;
    do {
        HandleReference* object = (--slot)->object;
        if (object && !(_InterlockedDecrement(&object->references) & 0x3ff))
            object->DeleteThis();
    } while (--index >= 0);
}
}   // namespace f4m_142bc89f0
