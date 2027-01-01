#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include <cstring>
#include <intrin.h>

// @f4 0x14006c380
// EffectArchetypes::GetArchetypeName   effectarchetype.cpp:167
namespace f4m_14006c380 {
struct E {
    void* ptr;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

extern "C" E EffectArchetypes_Archetypes[];

void* EffectArchetypes_GetArchetypeName(int idx)
{
    return EffectArchetypes_Archetypes[idx].ptr;
}
}   // namespace f4m_14006c380

// @f4 0x14006c3a0
// EffectArchetypes::GetFixedActorValue   effectarchetype.cpp:176
namespace f4m_14006c3a0 {
struct E {
    void* ptr;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

extern "C" E DAT_1436cf0c8[];

void* EffectArchetypes_GetFixedActorValue(int idx)
{
    return DAT_1436cf0c8[idx].ptr;
}
}   // namespace f4m_14006c3a0

// @f4 0x14006c3c0
// EffectArchetypes::IsFlagSet   effectarchetype.cpp:185
namespace f4m_14006c3c0 {
// One 0x28-byte entry of a static type table; the first dword holds flag bits.
struct TypeTableEntry {
    uint32_t flags;
    uint8_t pad04[0x24];
};

extern TypeTableEntry DAT_1436cf0b8[];

// Tests whether any of the given flag bits are set for the entry at index.
bool EffectArchetypes_IsFlagSet(uint32_t index, uint32_t mask)
{
    return (DAT_1436cf0b8[index].flags & mask) != 0;
}
}   // namespace f4m_14006c3c0

// @f4 0x14006c3e0
// EffectArchetypes::GetEffectSettingFlags   effectarchetype.cpp:157
namespace f4m_14006c3e0 {
struct E {
    void* ptr;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
};

extern "C" E EffectArchetypes_Archetypes[];

void EffectArchetypes_GetEffectSettingFlags(int idx, uint32_t* out1, uint32_t* out2)
{
    *out1 = EffectArchetypes_Archetypes[idx].unk0c;
    *out2 = EffectArchetypes_Archetypes[idx].unk10;
}
}   // namespace f4m_14006c3e0

// @f4 0x14006c410
// EffectArchetypes::GetAssociatedFormType   effectarchetype.cpp:194
namespace f4m_14006c410 {
struct Entry40 {
    int value;
    char pad[36];
};

extern "C" Entry40 DAT_1436cf0d0[];

int EffectArchetypes_GetAssociatedFormType(int a1)
{
    return DAT_1436cf0d0[a1].value;
}
}   // namespace f4m_14006c410

// @f4 0x14006c430
// EffectArchetypes::InitArchetypeActorValuePointers   effectarchetype.cpp:108
namespace f4m_14006c430 {
void* BSTSingletonImplicit_QInstance();
extern void* DAT_1436cf1b8;
extern void* DAT_1436cf1e0;
extern void* DAT_1436cf208;
extern void* DAT_1436cf280;
extern void* DAT_1436cf2f8;
extern void* DAT_1436cf410;
extern void* DAT_1436cf488;
extern void* DAT_1436cf5a0;
extern void* DAT_1436cf6b8;
extern void* DAT_1436cf6e0;
extern void* DAT_1436cf758;
extern void* DAT_1436cf870;

void EffectArchetypes_InitArchetypeActorValuePointers()
{
    DAT_1436cf1b8 = *(void**)((char*)BSTSingletonImplicit_QInstance() + 0x10);
    DAT_1436cf1e0 = *(void**)((char*)BSTSingletonImplicit_QInstance() + 0x98);
    DAT_1436cf208 = *(void**)((char*)BSTSingletonImplicit_QInstance() + 0x10);
    DAT_1436cf280 = *(void**)((char*)BSTSingletonImplicit_QInstance() + 0x108);
    DAT_1436cf2f8 = *(void**)((char*)BSTSingletonImplicit_QInstance() + 0x168);
    DAT_1436cf410 = *(void**)((char*)BSTSingletonImplicit_QInstance() + 0x320);
    DAT_1436cf488 = *(void**)((char*)BSTSingletonImplicit_QInstance() + 0x98);
    DAT_1436cf5a0 = *(void**)((char*)BSTSingletonImplicit_QInstance() + 0xd8);
    DAT_1436cf6b8 = *(void**)((char*)BSTSingletonImplicit_QInstance() + 0x98);
    DAT_1436cf6e0 = *(void**)((char*)BSTSingletonImplicit_QInstance() + 0x290);
    DAT_1436cf758 = *(void**)((char*)BSTSingletonImplicit_QInstance() + 0x98);
    DAT_1436cf870 = *(void**)((char*)BSTSingletonImplicit_QInstance() + 0x108);
}
}   // namespace f4m_14006c430

// @f4 0x14006c530
// <lambda_ff2c418ed38f42be17d43578a7b30613>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14006c530 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_ff2c418e_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14006c530

// @f4 0x14006c5b0
// <lambda_5efdfb74239f3b5ee909ccb4b6ac1a6f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14006c5b0 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_5efdfb74_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14006c5b0

// @f4 0x14006c640
// <lambda_19620b8375fb5c14319a64e7c6a74b7b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14006c640 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_19620b83_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14006c640

// @f4 0x14006c660
// <lambda_19620b8375fb5c14319a64e7c6a74b7b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14006c660 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_19620b83(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14006c660

// @f4 0x14006c690
// <lambda_2904f9041182df7b89b249d0efc37976>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14006c690 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2904f904_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14006c690

// @f4 0x14006c6e0
// <lambda_2904f9041182df7b89b249d0efc37976>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14006c6e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2904f904(ManagedObject* const& object)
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
}   // namespace f4m_14006c6e0

// @f4 0x14006c750
// EffectArchetypes::MainStatusHandler::MainStatusHandler   effectarchetype.cpp:126
namespace f4m_14006c750 {
namespace EffectArchetypes
{
    class MainStatusHandler;
}

void MainStatus_RegisterForStageEvents(EffectArchetypes::MainStatusHandler* handler);

namespace EffectArchetypes
{
    class MainStatusHandler
    {
    public:
        virtual ~MainStatusHandler();

        MainStatusHandler() { MainStatus_RegisterForStageEvents(this); }
        MainStatusHandler* EffectArchetypes_MainStatusHandler_ctor();
    };

    MainStatusHandler* MainStatusHandler::EffectArchetypes_MainStatusHandler_ctor()
    {
        this->MainStatusHandler::MainStatusHandler();
        return this;
    }
}
}   // namespace f4m_14006c750

// @f4 0x14006c790
// EffectArchetypes::MainStatusHandler::~MainStatusHandler   effectarchetype.cpp:132
namespace f4m_14006c790 {
namespace EffectArchetypes { class MainStatusHandler { public: virtual ~MainStatusHandler() {} }; }
namespace MainStatus { struct StageEvent {}; }
template<class T> class BSTEventSink { public: virtual ~BSTEventSink() {} };
void MainStatus_UnregisterForStageEvents(void*);

typedef BSTEventSink<MainStatus::StageEvent> Sink;

void EffectArchetypes_MainStatusHandler_dtor(EffectArchetypes::MainStatusHandler* self)
{
    self->EffectArchetypes::MainStatusHandler::MainStatusHandler();
    MainStatus_UnregisterForStageEvents(self);
    ((Sink*)self)->BSTEventSink<MainStatus::StageEvent>::BSTEventSink();
}
}   // namespace f4m_14006c790

// @f4 0x14006c7c0
// BSTEventSink<MainStatus::StageEvent>::`scalar deleting destructor'
namespace f4m_14006c7c0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4df38;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c4df38;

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
}   // namespace f4m_14006c7c0

// @f4 0x14006c810
// EffectArchetypes::MainStatusHandler::`scalar deleting destructor'
namespace f4m_14006c810 {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char DAT_142c4df50[];
    extern char DAT_142c4df38[];
    extern int DAT_1438cce00;
    extern char DAT_1438cc980[];
    void MainStatus_UnregisterForStageEvents(void*);
    void MemoryManager_UpdateInitState(void*, void*);
    void MemoryManager_Deallocate(void*, void*, void*);
}

struct EffectArchetypes_MainStatusHandler_scalar_deleting_destructor {
    void* vptr;

    EffectArchetypes_MainStatusHandler_scalar_deleting_destructor(int flag);
};

EffectArchetypes_MainStatusHandler_scalar_deleting_destructor::EffectArchetypes_MainStatusHandler_scalar_deleting_destructor(int flag)
{
    vptr = DAT_142c4df50;
    MainStatus_UnregisterForStageEvents(this);
    vptr = DAT_142c4df38;
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
}
}   // namespace f4m_14006c810

// @f4 0x14006c880
// EffectArchetypes::MainStatusHandler::ProcessEvent   effectarchetype.cpp:141
namespace f4m_14006c880 {
namespace MainStatus {
struct StageEvent {
    uint32_t stage;
};
}
template<class Event> class BSTEventSource;
template<class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual uint32_t ProcessEvent(const Event* event, BSTEventSource<Event>* source) = 0;
};
namespace EffectArchetypes {
class MainStatusHandler : public BSTEventSink<MainStatus::StageEvent> {
public:
    virtual ~MainStatusHandler();
    virtual uint32_t ProcessEvent(const MainStatus::StageEvent* event,
                                 BSTEventSource<MainStatus::StageEvent>* source);
};
}
extern void EffectArchetypes_InitArchetypeActorValuePointers(EffectArchetypes::MainStatusHandler* handler,
                          const MainStatus::StageEvent* event,
                          BSTEventSource<MainStatus::StageEvent>* source);

// src: RTTI for MainStatusHandler; handles the first main-status stage and continues event delivery.
uint32_t EffectArchetypes::MainStatusHandler::ProcessEvent(
    const MainStatus::StageEvent* event, BSTEventSource<MainStatus::StageEvent>* source)
{
    if (event->stage == 1)
        EffectArchetypes_InitArchetypeActorValuePointers(this, event, source);
    return 0;
}
}   // namespace f4m_14006c880

// @f4 0x14006c8a0
// ActorValue::QAGGRESSION   actorvalue.h:193
namespace f4m_14006c8a0 {
struct SharedEffectResources;
extern SharedEffectResources* BSTSingletonImplicit_QInstance();

void* ActorValue_QAGGRESSION()
{
    SharedEffectResources* resources = BSTSingletonImplicit_QInstance();
    return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(resources) + 0x10);
}
}   // namespace f4m_14006c8a0

// @f4 0x14006c8c0
// ActorValue::QCONFIDENCE   actorvalue.h:210
namespace f4m_14006c8c0 {
struct SharedEffectResources;
extern SharedEffectResources* BSTSingletonImplicit_QInstance();

void* ActorValue_QCONFIDENCE()
{
    SharedEffectResources* resources = BSTSingletonImplicit_QInstance();
    return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(resources) + 0x98);
}
}   // namespace f4m_14006c8c0

// @f4 0x14006c8e0
// ActorValue::QHEALTH   actorvalue.h:218
namespace f4m_14006c8e0 {
struct SharedEffectResources;
extern SharedEffectResources* BSTSingletonImplicit_QInstance();

void* ActorValue_QHEALTH()
{
    SharedEffectResources* resources = BSTSingletonImplicit_QInstance();
    return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(resources) + 0xd8);
}
}   // namespace f4m_14006c8e0

// @f4 0x14006c900
// ActorValue::QINVISIBILITY   actorvalue.h:224
namespace f4m_14006c900 {
struct SharedEffectResources;
extern SharedEffectResources* BSTSingletonImplicit_QInstance();

void* ActorValue_QINVISIBILITY()
{
    SharedEffectResources* resources = BSTSingletonImplicit_QInstance();
    return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(resources) + 0x108);
}
}   // namespace f4m_14006c900

// @f4 0x14006c920
// ActorValue::QNIGHT_EYE_BONUS   actorvalue.h:236
namespace f4m_14006c920 {
struct SharedEffectResources;
extern SharedEffectResources* BSTSingletonImplicit_QInstance();

void* ActorValue_QNIGHT_EYE_BONUS()
{
    SharedEffectResources* resources = BSTSingletonImplicit_QInstance();
    return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(resources) + 0x168);
}
}   // namespace f4m_14006c920

// @f4 0x14006c940
// ActorValue::QPARALYSIS   actorvalue.h:292
namespace f4m_14006c940 {
struct SharedEffectResources;
extern SharedEffectResources* BSTSingletonImplicit_QInstance();

void* ActorValue_QPARALYSIS()
{
    SharedEffectResources* resources = BSTSingletonImplicit_QInstance();
    return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(resources) + 0x320);
}
}   // namespace f4m_14006c940

// @f4 0x14006c970
// ActorValue::QWEAPON_SPEED_MULT   actorvalue.h:274
namespace f4m_14006c970 {
struct SharedEffectResources;
extern SharedEffectResources* BSTSingletonImplicit_QInstance();

void* ActorValue_QWEAPON_SPEED_MULT()
{
    SharedEffectResources* resources = BSTSingletonImplicit_QInstance();
    return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(resources) + 0x290);
}
}   // namespace f4m_14006c970

// @f4 0x1429a3050
// EffectArchetypes::`dynamic initializer for 'Archetypes''   effectarchetype.cpp:53
namespace f4m_1429a3060 {
struct ActorValueInfo;
extern ActorValueInfo** BSTSingletonImplicit_QInstance();

struct EffectArchetype {
    const char* name;
    unsigned flags;
    unsigned castingType;
    unsigned delivery;
    ActorValueInfo* actorValue;
    unsigned valueMode;


};

extern EffectArchetype DAT_1436cf1a0[];

void EffectArchetypes_init_Archetypes() {
    DAT_1436cf1a0[0].actorValue = BSTSingletonImplicit_QInstance()[2];
    DAT_1436cf1a0[0].valueMode = 0;
    DAT_1436cf1a0[1].name = "Demoralize";
    DAT_1436cf1a0[1].flags = 2;
    DAT_1436cf1a0[1].castingType = 0;
    DAT_1436cf1a0[1].delivery = 0;
    DAT_1436cf1a0[1].actorValue = BSTSingletonImplicit_QInstance()[19];
    DAT_1436cf1a0[1].valueMode = 0;
    DAT_1436cf1a0[2].name = "Frenzy";
    DAT_1436cf1a0[2].flags = 2;
    DAT_1436cf1a0[2].castingType = 0;
    DAT_1436cf1a0[2].delivery = 0;
    DAT_1436cf1a0[2].actorValue = BSTSingletonImplicit_QInstance()[2];
    DAT_1436cf1a0[2].valueMode = 0;
    DAT_1436cf1a0[3].name = "Disarm";
    DAT_1436cf1a0[3].flags = 0;
    DAT_1436cf1a0[3].castingType = 0;
    DAT_1436cf1a0[3].delivery = 0;
    DAT_1436cf1a0[3].actorValue = 0;
    DAT_1436cf1a0[3].valueMode = 0;
    DAT_1436cf1a0[4].name = "Command Summoned";
    DAT_1436cf1a0[4].flags = 0;
    DAT_1436cf1a0[4].castingType = 0;
    DAT_1436cf1a0[4].delivery = 0;
    DAT_1436cf1a0[4].actorValue = 0;
    DAT_1436cf1a0[4].valueMode = 0;
    DAT_1436cf1a0[5].name = "Invisibility";
    DAT_1436cf1a0[5].flags = 0x22;
    DAT_1436cf1a0[5].castingType = 0;
    DAT_1436cf1a0[5].delivery = 0;
    DAT_1436cf1a0[5].actorValue = BSTSingletonImplicit_QInstance()[33];
    DAT_1436cf1a0[5].valueMode = 0;
    DAT_1436cf1a0[6].name = "Light";
    DAT_1436cf1a0[6].flags = 0x104;
    DAT_1436cf1a0[6].castingType = 0;
    DAT_1436cf1a0[6].delivery = 0;
    DAT_1436cf1a0[6].actorValue = 0;
    DAT_1436cf1a0[6].valueMode = 0x22;
    DAT_1436cf1a0[7].name = "Darkness";
    DAT_1436cf1a0[7].flags = 1;
    DAT_1436cf1a0[7].castingType = 0;
    DAT_1436cf1a0[7].delivery = 0;
    DAT_1436cf1a0[7].actorValue = 0;
    DAT_1436cf1a0[7].valueMode = 0;
    DAT_1436cf1a0[8].name = "Night Eye";
    DAT_1436cf1a0[8].flags = 3;
    DAT_1436cf1a0[8].castingType = 0;
    DAT_1436cf1a0[8].delivery = 0;
    DAT_1436cf1a0[8].actorValue = BSTSingletonImplicit_QInstance()[45];
    DAT_1436cf1a0[8].valueMode = 0;
    DAT_1436cf1a0[9].name = "Lock";
    DAT_1436cf1a0[9].flags = 0;
    DAT_1436cf1a0[9].castingType = 0;
    DAT_1436cf1a0[9].delivery = 0;
    DAT_1436cf1a0[9].actorValue = 0;
    DAT_1436cf1a0[9].valueMode = 0;
    DAT_1436cf1a0[10].name = "Open";
    DAT_1436cf1a0[10].flags = 0;
    DAT_1436cf1a0[10].castingType = 0;
    DAT_1436cf1a0[10].delivery = 0;
    DAT_1436cf1a0[10].actorValue = 0;
    DAT_1436cf1a0[10].valueMode = 0;
    DAT_1436cf1a0[11].name = "Bound Weapon";
    DAT_1436cf1a0[11].flags = 0x94;
    DAT_1436cf1a0[11].castingType = 0;
    DAT_1436cf1a0[11].delivery = 0;
    DAT_1436cf1a0[11].actorValue = 0;
    DAT_1436cf1a0[11].valueMode = 0x2b;
    DAT_1436cf1a0[12].name = "Summon Creature";
    DAT_1436cf1a0[12].flags = 0x94;
    DAT_1436cf1a0[12].castingType = 0;
    DAT_1436cf1a0[12].delivery = 0;
    DAT_1436cf1a0[12].actorValue = 0;
    DAT_1436cf1a0[12].valueMode = 0x2d;
    DAT_1436cf1a0[13].name = "Detect Life";
    DAT_1436cf1a0[13].flags = 0x80;
    DAT_1436cf1a0[13].castingType = 0;
    DAT_1436cf1a0[13].delivery = 0;
    DAT_1436cf1a0[13].actorValue = 0;
    DAT_1436cf1a0[13].valueMode = 0;
    DAT_1436cf1a0[14].name = "Telekinesis";
    DAT_1436cf1a0[14].flags = 0x80;
    DAT_1436cf1a0[14].castingType = 0;
    DAT_1436cf1a0[14].delivery = 0;
    DAT_1436cf1a0[14].actorValue = 0;
    DAT_1436cf1a0[14].valueMode = 0;
    DAT_1436cf1a0[15].name = "Paralysis";
    DAT_1436cf1a0[15].flags = 0x12;
    DAT_1436cf1a0[15].castingType = 0;
    DAT_1436cf1a0[15].delivery = 0;
    DAT_1436cf1a0[15].actorValue = BSTSingletonImplicit_QInstance()[100];
    DAT_1436cf1a0[15].valueMode = 0;
    DAT_1436cf1a0[16].name = "Reanimate";
    DAT_1436cf1a0[16].flags = 0x280;
    DAT_1436cf1a0[16].castingType = 0;
    DAT_1436cf1a0[16].delivery = 0;
    DAT_1436cf1a0[16].actorValue = 0;
    DAT_1436cf1a0[16].valueMode = 0;
    DAT_1436cf1a0[17].name = "Soul Trap";
    DAT_1436cf1a0[17].flags = 0;
    DAT_1436cf1a0[17].castingType = 0;
    DAT_1436cf1a0[17].delivery = 0;
    DAT_1436cf1a0[17].actorValue = 0;
    DAT_1436cf1a0[17].valueMode = 0;
    DAT_1436cf1a0[18].name = "Turn Undead";
    DAT_1436cf1a0[18].flags = 2;
    DAT_1436cf1a0[18].castingType = 0;
    DAT_1436cf1a0[18].delivery = 0;
    DAT_1436cf1a0[18].actorValue = BSTSingletonImplicit_QInstance()[19];
    DAT_1436cf1a0[18].valueMode = 0;
    DAT_1436cf1a0[19].name = "Guide";
    DAT_1436cf1a0[19].flags = 4;
    DAT_1436cf1a0[19].castingType = 0;
    DAT_1436cf1a0[19].delivery = 0;
    DAT_1436cf1a0[19].actorValue = 0;
    DAT_1436cf1a0[19].valueMode = 0x34;
    DAT_1436cf1a0[20].name = "";
    DAT_1436cf1a0[20].flags = 0;
    DAT_1436cf1a0[20].castingType = 0;
    DAT_1436cf1a0[20].delivery = 0;
    DAT_1436cf1a0[20].actorValue = 0;
    DAT_1436cf1a0[20].valueMode = 0;
    DAT_1436cf1a0[21].name = "Cure Paralysis";
    DAT_1436cf1a0[21].flags = 0;
    DAT_1436cf1a0[21].castingType = 0;
    DAT_1436cf1a0[21].delivery = 0;
    DAT_1436cf1a0[21].actorValue = 0;
    DAT_1436cf1a0[21].valueMode = 0;
    DAT_1436cf1a0[22].name = "Cure Addiction";
    DAT_1436cf1a0[22].flags = 0;
    DAT_1436cf1a0[22].castingType = 0;
    DAT_1436cf1a0[22].delivery = 0;
    DAT_1436cf1a0[22].actorValue = 0;
    DAT_1436cf1a0[22].valueMode = 0;
    DAT_1436cf1a0[23].name = "Cure Poison";
    DAT_1436cf1a0[23].flags = 0;
    DAT_1436cf1a0[23].castingType = 0;
    DAT_1436cf1a0[23].delivery = 0;
    DAT_1436cf1a0[23].actorValue = 0;
    DAT_1436cf1a0[23].valueMode = 0;
    DAT_1436cf1a0[24].name = "Concussion";
    DAT_1436cf1a0[24].flags = 0;
    DAT_1436cf1a0[24].castingType = 0;
    DAT_1436cf1a0[24].delivery = 0;
    DAT_1436cf1a0[24].actorValue = 0;
    DAT_1436cf1a0[24].valueMode = 0;
    DAT_1436cf1a0[25].name = "Stimpak";
    DAT_1436cf1a0[25].flags = 0x9a;
    DAT_1436cf1a0[25].castingType = 0;
    DAT_1436cf1a0[25].delivery = 0;
    DAT_1436cf1a0[25].actorValue = BSTSingletonImplicit_QInstance()[27];
    DAT_1436cf1a0[25].valueMode = 0;
    DAT_1436cf1a0[26].name = "Accum. Magnitude";
    DAT_1436cf1a0[26].flags = 0x9a;
    DAT_1436cf1a0[26].castingType = 0;
    DAT_1436cf1a0[26].delivery = 0;
    DAT_1436cf1a0[26].actorValue = 0;
    DAT_1436cf1a0[26].valueMode = 0;
    DAT_1436cf1a0[27].name = "Stagger";
    DAT_1436cf1a0[27].flags = 0;
    DAT_1436cf1a0[27].castingType = 0;
    DAT_1436cf1a0[27].delivery = 0;
    DAT_1436cf1a0[27].actorValue = 0;
    DAT_1436cf1a0[27].valueMode = 0;
    DAT_1436cf1a0[28].name = "Peak Value Modifier";
    DAT_1436cf1a0[28].flags = 0x8e;
    DAT_1436cf1a0[28].castingType = 0;
    DAT_1436cf1a0[28].delivery = 0;
    DAT_1436cf1a0[28].actorValue = 0;
    DAT_1436cf1a0[28].valueMode = 4;
    DAT_1436cf1a0[29].name = "Cloak";
    DAT_1436cf1a0[29].flags = 4;
    DAT_1436cf1a0[29].castingType = 0;
    DAT_1436cf1a0[29].delivery = 0;
    DAT_1436cf1a0[29].actorValue = 0;
    DAT_1436cf1a0[29].valueMode = 0x19;
    DAT_1436cf1a0[30].name = "";
    DAT_1436cf1a0[30].flags = 0;
    DAT_1436cf1a0[30].castingType = 0;
    DAT_1436cf1a0[30].delivery = 0;
    DAT_1436cf1a0[30].actorValue = 0;
    DAT_1436cf1a0[30].valueMode = 0;
    DAT_1436cf1a0[31].name = "Slow Time";
    DAT_1436cf1a0[31].flags = 4;
    DAT_1436cf1a0[31].castingType = 0;
    DAT_1436cf1a0[31].delivery = 0;
    DAT_1436cf1a0[31].actorValue = 0;
    DAT_1436cf1a0[31].valueMode = 0x16;
    DAT_1436cf1a0[32].name = "Rally";
    DAT_1436cf1a0[32].flags = 2;
    DAT_1436cf1a0[32].castingType = 0;
    DAT_1436cf1a0[32].delivery = 0;
    DAT_1436cf1a0[32].actorValue = BSTSingletonImplicit_QInstance()[19];
    DAT_1436cf1a0[32].valueMode = 0;
    DAT_1436cf1a0[33].name = "Enhance Weapon";
    DAT_1436cf1a0[33].flags = 6;
    DAT_1436cf1a0[33].castingType = 0;
    DAT_1436cf1a0[33].delivery = 0;
    DAT_1436cf1a0[33].actorValue = BSTSingletonImplicit_QInstance()[82];
    DAT_1436cf1a0[33].valueMode = 0x18;
    DAT_1436cf1a0[34].name = "Spawn Hazard";
    DAT_1436cf1a0[34].flags = 4;
    DAT_1436cf1a0[34].castingType = 0;
    DAT_1436cf1a0[34].delivery = 0;
    DAT_1436cf1a0[34].actorValue = 0;
    DAT_1436cf1a0[34].valueMode = 0x34;
    DAT_1436cf1a0[35].name = "Etherealize";
    DAT_1436cf1a0[35].flags = 0;
    DAT_1436cf1a0[35].castingType = 0;
    DAT_1436cf1a0[35].delivery = 0;
    DAT_1436cf1a0[35].actorValue = 0;
    DAT_1436cf1a0[35].valueMode = 0;
    DAT_1436cf1a0[36].name = "Banish";
    DAT_1436cf1a0[36].flags = 2;
    DAT_1436cf1a0[36].castingType = 0;
    DAT_1436cf1a0[36].delivery = 0;
    DAT_1436cf1a0[36].actorValue = BSTSingletonImplicit_QInstance()[19];
    DAT_1436cf1a0[36].valueMode = 0;
    DAT_1436cf1a0[37].name = "Spawn Scripted Ref";
    DAT_1436cf1a0[37].flags = 0x44;
    DAT_1436cf1a0[37].castingType = 0;
    DAT_1436cf1a0[37].delivery = 0;
    DAT_1436cf1a0[37].actorValue = 0;
    DAT_1436cf1a0[37].valueMode = 0x16;
    DAT_1436cf1a0[38].name = "Disguise";
    DAT_1436cf1a0[38].flags = 0;
    DAT_1436cf1a0[38].castingType = 0;
    DAT_1436cf1a0[38].delivery = 0;
    DAT_1436cf1a0[38].actorValue = 0;
    DAT_1436cf1a0[38].valueMode = 0;
    DAT_1436cf1a0[39].name = "Damage";
    DAT_1436cf1a0[39].flags = 4;
    DAT_1436cf1a0[39].castingType = 5;
    DAT_1436cf1a0[39].delivery = 0;
    DAT_1436cf1a0[39].actorValue = 0;
    DAT_1436cf1a0[39].valueMode = 0xc;
    DAT_1436cf1a0[40].name = "Immunity";
    DAT_1436cf1a0[40].flags = 4;
    DAT_1436cf1a0[40].castingType = 2;
    DAT_1436cf1a0[40].delivery = 5;
    DAT_1436cf1a0[40].actorValue = 0;
    DAT_1436cf1a0[40].valueMode = 0xc;
    DAT_1436cf1a0[41].name = "Permanent Reanimate";
    DAT_1436cf1a0[41].flags = 0x80;
    DAT_1436cf1a0[41].castingType = 0;
    DAT_1436cf1a0[41].delivery = 0;
    DAT_1436cf1a0[41].actorValue = 0;
    DAT_1436cf1a0[41].valueMode = 0;
    DAT_1436cf1a0[42].name = "Jetpack";
    DAT_1436cf1a0[42].flags = 2;
    DAT_1436cf1a0[42].castingType = 0x204;
    DAT_1436cf1a0[42].delivery = 0;
    DAT_1436cf1a0[42].actorValue = 0;
    DAT_1436cf1a0[42].valueMode = 0;
    DAT_1436cf1a0[43].name = "Chameleon";
    DAT_1436cf1a0[43].flags = 0x22;
    DAT_1436cf1a0[43].castingType = 0;
    DAT_1436cf1a0[43].delivery = 0;
    DAT_1436cf1a0[43].actorValue = BSTSingletonImplicit_QInstance()[33];
    DAT_1436cf1a0[43].valueMode = 0;
}
}   // namespace f4m_1429a3060

// @f4 0x1429a3870
// EffectArchetypes::`dynamic initializer for 'StatusHandler''   effectarchetype.cpp:149
namespace f4m_1429a3880 {
void MainStatus_RegisterForStageEvents(void* object);
void atexit_f(void (*callback)());
void EffectArchetypes_destroy_StatusHandler();
extern uint64_t EffectArchetypes_StatusHandler;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void EffectArchetypes_init_StatusHandler() {
    MainStatus_RegisterForStageEvents(&EffectArchetypes_StatusHandler);
    atexit_f(EffectArchetypes_destroy_StatusHandler);
}
}   // namespace f4m_1429a3880

// @f4 0x142b52b20
// EffectArchetypes::`dynamic atexit destructor for 'StatusHandler''
namespace f4m_142b52b30 {
extern void* EffectArchetypes_StatusHandler;
extern void* DAT_142c4df50[];
extern void* DAT_142c4df38[];
void MainStatus_UnregisterForStageEvents(void* apThis);

void EffectArchetypes_destroy_StatusHandler()
{
	EffectArchetypes_StatusHandler = DAT_142c4df50;
	MainStatus_UnregisterForStageEvents(&EffectArchetypes_StatusHandler);
	EffectArchetypes_StatusHandler = DAT_142c4df38;
}
}   // namespace f4m_142b52b30
