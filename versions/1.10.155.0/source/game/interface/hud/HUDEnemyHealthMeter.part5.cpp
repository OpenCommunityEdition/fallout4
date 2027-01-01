#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"

// @f4 0x140a2bbb0
// <lambda_a4ba6ccc50f846d66371908ee2f92103>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a2bbc0 {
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

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_a4ba6ccc_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a2bbc0

// @f4 0x140a2bc30
// <lambda_58cd7102786d45452aafc36ac49d7e62>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a2bc40 {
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
bool lambda_58cd7102_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a2bc40

// @f4 0x140a2bcc0
// <lambda_77e58088e7b152de30f49bce6ac1f598>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a2bcd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_77e58088_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140a2bcd0

// @f4 0x140a2bd10
// <lambda_77e58088e7b152de30f49bce6ac1f598>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a2bd20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_77e58088(ManagedObject* const& object)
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
}   // namespace f4m_140a2bd20

// @f4 0x140a2bd90
// <lambda_624b43d834e36b08a598e6de54bdc977>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a2bda0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_624b43d8_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a2bda0

// @f4 0x140a2bdb0
// <lambda_624b43d834e36b08a598e6de54bdc977>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a2bdc0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_624b43d8(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a2bdc0

// @f4 0x140a2cb80
// HUDEnemyHealthMeter::~HUDEnemyHealthMeter
namespace f4m_140a2cb90 {
// Destructor of a HUD element record (name unknown): its two Scaleform values (+0x418, +0x368, destroyed by
// BSGFxShaderFXTarget_dtor), its value event sink for HUDEnemyHealthDisplayEvent (+0x330: unregisters from the global source
// DAT_145a60fe0 via BSTEventSource_UnregisterSink and drops its stored event), then the first part (+0, HUDMeterBase_dtor).
// src: RTTI (BSTEventSink<HUDEnemyHealthDisplayEvent>, BSTValueEventSink<HUDEnemyHealthDisplayEvent>)

// src: symbol map (~BSFixedString is bound)
class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

// src: RTTI (HUDEnemyHealthDisplayEvent)
class HUDEnemyHealthDisplayEvent
{
public:
    BSFixedString name;   // 00
    float health;         // 08
    uint32_t unk0c;       // 0c
    bool display;         // 10
};

struct EventSource140a2cb90
{
    char unk00[0x10];
    char sinks[8];   // 10
};

extern EventSource140a2cb90* DAT_145a60fe0;   // the HUDEnemyHealthDisplayEvent source
void BSTEventSource_UnregisterSink(void* sinks, void* sink) throw();   // removes a sink

// src: RTTI (BSTEventSink<T>)
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// src: modding community (BSTOptional<T>)
template <class T>
struct BSTOptional
{
    ~BSTOptional()
    {
        if (hasValue) {
            ((T*)storage)->~T();
            hasValue = false;
        }
    }

    union
    {
        char storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: RTTI (BSTValueEventSink<T>)
template <class T>
class BSTValueEventSink : public BSTEventSink<T>
{
public:
    virtual ~BSTValueEventSink()
    {
        EventSource140a2cb90* source = DAT_145a60fe0;
        if (source)
            BSTEventSource_UnregisterSink(source->sinks, this);
    }
    virtual int ProcessEvent(const T& event, void* source);

    BSTOptional<T> optionalValue;   // 08
};

struct FirstPart140a2cb90
{
    ~FirstPart140a2cb90() throw() { HUDMeterBase_dtor(); }
    void HUDMeterBase_dtor() throw();

    char unk00[0x330];
};

// src: Scaleform SDK (GFx::Value)
struct ScaleformValue140a2cb90
{
    ~ScaleformValue140a2cb90() throw() { BSGFxShaderFXTarget_dtor(); }
    void BSGFxShaderFXTarget_dtor() throw();

    char unk00[0x30];
};

struct Record140a2cb90
{
    ~Record140a2cb90();

    FirstPart140a2cb90 first;                                     // 000
    BSTValueEventSink<HUDEnemyHealthDisplayEvent> healthSink;     // 330
    char unk358[0x368 - 0x358];
    ScaleformValue140a2cb90 firstValue;                           // 368
    char unk398[0x418 - 0x398];
    ScaleformValue140a2cb90 secondValue;                          // 418
};

Record140a2cb90::~Record140a2cb90()
{
}
}   // namespace f4m_140a2cb90

// @f4 0x140a2cf50
// HUDEnemyHealthMeter::`scalar deleting destructor'
namespace f4m_140a2cf60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDEnemyHealthMeter_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDEnemyHealthMeter_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDEnemyHealthMeter_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a2cf60

// @f4 0x142a79ac0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a79ad0 {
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
}   // namespace f4m_142a79ad0

// @f4 0x142a79af0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a79b00 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a79b00

// @f4 0x142a79b00
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a79b10 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a79b10()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a79b10

// @f4 0x142a79b50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a79b60 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a79b60

// @f4 0x142a79b60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a79b70 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a79b70

// @f4 0x142a79b70
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a79b80 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a79b80

// @f4 0x142bc8860
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc8870 {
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
void DestroyNiPtrArray_142bc8870() {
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
}   // namespace f4m_142bc8870

// @f4 0x142bc88c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc88d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bc88d0

// @f4 0x142bc88d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc88e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc88e0
