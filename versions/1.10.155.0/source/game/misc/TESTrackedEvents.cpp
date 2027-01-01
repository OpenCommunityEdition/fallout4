#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <emmintrin.h>
#include <stdlib.h>
#include <xmmintrin.h>

// @f4 0x140d65ae0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d65af0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d65af0

// @f4 0x140d65b30
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d65b40 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140d65b40 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140d65b40 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140d65b40* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140d65b40* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140d65b40** item)
{
    EntryManager140d65b40* manager = DAT_1458cd0a0;
    Entry140d65b40* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140d65b40

// @f4 0x140d65b80
// <lambda_2fa34147fc88004d6c163f873e01037a>::operator()   bgsbasealias.h:166
namespace f4m_140d65b90 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// lambda_2fa34147_op_call: notify the optional object, then report success.
int lambda_2fa34147_op_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140d65b90

// @f4 0x140d65bb0
// <lambda_2fa34147fc88004d6c163f873e01037a>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_140d65bc0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_2fa34147(char* arg0)
{
    if (arg0 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg0);
        (*reinterpret_cast<void (***)(char*)>(arg0))[6](arg0);
    }
    return 1;
}
}   // namespace f4m_140d65bc0

// @f4 0x140d65be0
// TESTrackedEvents::InitSDM   testrackedevents.cpp:828
namespace f4m_140d65bf0 {
struct MiscStatHandler;
struct Stat;
struct StatSource {
    uintptr_t unknown00[7];
    void* source;
};
struct EventManager {
    uintptr_t unknown00;
    uint8_t events[8];
};

extern __declspec(thread) uint32_t etMemContextS;
extern EventManager* DAT_1458d4980;
extern MiscStatHandler DAT_143790778;
extern Stat TESTrackedEvents_strMostCapsCarried;
extern void* pPlayer;
void TESTrackedEvents_InstallStats();
void BSTEventSource_RegisterSink(void* events, MiscStatHandler* handler);
int MiscStatManager_ModVal(Stat* stat, int increment, bool update);
StatSource* BSTSingletonImplicit_QInstance();
int TESObjectREFR_GetInventoryObjectCount(void* manager, void* source);

extern MiscStatHandler DAT_143790820;
void TravelMarkerStateChange_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler DAT_1437908b8;
void LocationCleared_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler DAT_1437907b8;
void DaysPassed_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler DAT_1437907b0;
void HoursPassed_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790780;
void JunkItemFound_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790770;
void ChestLooted_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790768;
void BooksRead_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790748;
void ActorItemEquipped_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790750;
void FusionCoreConsumed_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790758;
void FusionCoreEjected_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790760;
void PlayerAddicted_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790808;
void MineDisarmed_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790788;
void InventoryKill_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790828;
void CorpseEaten_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler DAT_1437907d0;
void SpeechChallengeSucceeded_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790858;
void BobbleheadCollected_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790840;
void SandmanKill_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler DAT_1437907a8;
void FatmanDeaths_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler DAT_1437908d0;
void InvestmentMade_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790818;
void LevelIncrease_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790790;
void QuestStatus_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790798;
void ObjectiveState_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790738;
void ActorKill_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler DAT_1437907c0;
void CriticalHitEvent_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler DAT_1437907c8;
void DisarmedEvent_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler DAT_1437908e8;
void RicochetHit_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790810;
void MysteriousStrangerVisits_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler DAT_1437907f0;
void ItemCrafted_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790730;
void TESHarvestEvent_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler DAT_1437907f8;
void Workshop_RegisterForItemScrappedEvent(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790800;
void Workshop_RegisterForItemPlaced(MiscStatHandler* handler);
extern MiscStatHandler DAT_1437908a0;
void LocksPicked_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler DAT_1437907d8;
void ItemPickpocketed_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler DAT_1437907e0;
void TerminalHacked_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler DAT_1437907e8;
void ItemSteal_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790870;
void AssaultCrime_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790888;
void MurderCrime_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler DAT_1437907a0;
void Trespass_RegisterSink(MiscStatHandler* handler);

class SavedThreadContext {
public:
    explicit SavedThreadContext(uint32_t context) : previous(etMemContextS) {
        etMemContextS = context;
    }
    void Restore() const { etMemContextS = previous; }
private:
    uint32_t previous;
};

// src: RTTI of the miscellaneous-stat event handlers registered here.
void RegisterMiscStatEventHandlers() {
    SavedThreadContext context(0x57);
    TESTrackedEvents_InstallStats();
    TravelMarkerStateChange_RegisterSink(&DAT_143790820);  // LocationDiscoveryMiscStatHandler
    LocationCleared_RegisterSink(&DAT_1437908b8);  // LocationCleared
    DaysPassed_RegisterSink(&DAT_1437907b8);  // DaysPassedToMiscStatHandler
    HoursPassed_RegisterSink(&DAT_1437907b0);  // HoursPassedToMiscStatHandler
    BSTEventSource_RegisterSink(DAT_1458d4980->events, &DAT_143790778);

    const int recorded = MiscStatManager_ModVal(&TESTrackedEvents_strMostCapsCarried, 0, true);
    const int current = TESObjectREFR_GetInventoryObjectCount(pPlayer, BSTSingletonImplicit_QInstance()->source);
    if (current > recorded)
        MiscStatManager_ModVal(&TESTrackedEvents_strMostCapsCarried, current - recorded, true);

    JunkItemFound_RegisterSink(&DAT_143790780);  // JunkItemFoundStatHandler
    ChestLooted_RegisterSink(&DAT_143790770);  // ChestLootedToMiscStatHandler
    BooksRead_RegisterSink(&DAT_143790768);  // BookReadToMiscStatHandler
    ActorItemEquipped_RegisterSink(&DAT_143790748);  // ActorItemEquippedToMiscStatHandler
    FusionCoreConsumed_RegisterSink(&DAT_143790750);  // FusionCoreConsumedToMiscStatHandler
    FusionCoreEjected_RegisterSink(&DAT_143790758);  // FusionCoreEjectedToMiscStatHandler
    PlayerAddicted_RegisterSink(&DAT_143790760);  // PlayerAddictedToMiscStatHandler
    MineDisarmed_RegisterSink(&DAT_143790808);  // MineDisarmedToMiscStatHandler
    InventoryKill_RegisterSink(&DAT_143790788);  // InventoryKillStatHandler
    CorpseEaten_RegisterSink(&DAT_143790828);  // CorpseEaten
    SpeechChallengeSucceeded_RegisterSink(&DAT_1437907d0);  // SpeechChallengeSucceededStatHandler
    BobbleheadCollected_RegisterSink(&DAT_143790858);  // BobbleheadCollected
    SandmanKill_RegisterSink(&DAT_143790840);  // SandmanKill
    FatmanDeaths_RegisterSink(&DAT_1437907a8);  // FatmanDeathsToMiscStatHandler
    InvestmentMade_RegisterSink(&DAT_1437908d0);  // InvestmentMade
    LevelIncrease_RegisterSink(&DAT_143790818);  // LevelIncreaseToMiscStatHandler
    QuestStatus_RegisterSink(&DAT_143790790);  // QuestStatusToMiscStatHandler
    ObjectiveState_RegisterSink(&DAT_143790798);  // ObjectiveStateToMiscStatHandler
    ActorKill_RegisterSink(&DAT_143790738);  // ActorKillToMiscStatHandler
    CriticalHitEvent_RegisterSink(&DAT_1437907c0);  // CriticalHitToMiscStatHandler
    DisarmedEvent_RegisterSink(&DAT_1437907c8);  // DisarmedToMiscStatHandler
    RicochetHit_RegisterSink(&DAT_1437908e8);  // RicochetHit
    MysteriousStrangerVisits_RegisterSink(&DAT_143790810);  // MysteriousStrangerToMiscStatHandler
    ItemCrafted_RegisterSink(&DAT_1437907f0);  // ItemCraftedToMiscStatHandler
    TESHarvestEvent_RegisterSink(&DAT_143790730);  // HarvestToMiscStatHandler
    Workshop_RegisterForItemScrappedEvent(&DAT_1437907f8);  // ItemScrappedToMiscStatHandler
    Workshop_RegisterForItemPlaced(&DAT_143790800);  // ItemPlacedToMiscStatHandler
    LocksPicked_RegisterSink(&DAT_1437908a0);  // LocksPicked
    ItemPickpocketed_RegisterSink(&DAT_1437907d8);  // ItemsPickpocketedToMiscStatHandler
    TerminalHacked_RegisterSink(&DAT_1437907e0);  // TerminalsHackedToMiscStatHandler
    ItemSteal_RegisterSink(&DAT_1437907e8);  // ItemsStolenToMiscStatHandler
    AssaultCrime_RegisterSink(&DAT_143790870);  // AssaultCrime
    MurderCrime_RegisterSink(&DAT_143790888);  // MurderCrime
    Trespass_RegisterSink(&DAT_1437907a0);  // TrespassToMiscStatHandler
    context.Restore();
}
}   // namespace f4m_140d65bf0

// @f4 0x140d65e50
// TESTrackedEvents::KillSDM   testrackedevents.cpp:971
namespace f4m_140d65e60 {
void TESHarvestEvent_UnregisterSink(char*);
void TravelMarkerStateChange_UnregisterSink(char*);
void LocationCleared_UnregisterSink(char*);
void DaysPassed_UnregisterSink(char*);
void HoursPassed_UnregisterSink(char*);
void BSTEventSource_UnregisterSink(char*, char*);
void JunkItemFound_UnregisterSink(char*);
void ChestLooted_UnregisterSink(char*);
void BooksRead_UnregisterSink(char*);
void ActorItemEquipped_UnregisterSink(char*);
void FusionCoreConsumed_UnregisterSink(char*);
void FusionCoreEjected_UnregisterSink(char*);
void PlayerAddicted_UnregisterSink(char*);
void MineDisarmed_UnregisterSink(char*);
void InventoryKill_UnregisterSink(char*);
void CorpseEaten_UnregisterSink(char*);
void SpeechChallengeSucceeded_UnregisterSink(char*);
void BobbleheadCollected_UnregisterSink(char*);
void SandmanKill_UnregisterSink(char*);
void FatmanDeaths_UnregisterSink(char*);
void InvestmentMade_UnregisterSink(char*);
void LevelIncrease_UnregisterSink(char*);
void QuestStatus_UnregisterSink(char*);
void ObjectiveState_UnregisterSink(char*);
void ActorKill_UnregisterSink(char*);
void CriticalHitEvent_UnregisterSink(char*);
void DisarmedEvent_UnregisterSink(char*);
void RicochetHit_UnregisterSink(char*);
void MysteriousStrangerVisits_UnregisterSink(char*);
void Workshop_UnregisterForItemScrappedEvent(char*);
void Workshop_UnregisterForItemPlaced(char*);
void LocksPicked_UnregisterSink(char*);
void ItemPickpocketed_UnregisterSink(char*);
void TerminalHacked_UnregisterSink(char*);
void ItemSteal_UnregisterSink(char*);
void AssaultCrime_UnregisterSink(char*);
void MurderCrime_UnregisterSink(char*);
void Trespass_UnregisterSink(char*);
extern char DAT_143790730[];
extern char DAT_143790738[];
extern char DAT_143790748[];
extern char DAT_143790750[];
extern char DAT_143790758[];
extern char DAT_143790760[];
extern char DAT_143790768[];
extern char DAT_143790770[];
extern char DAT_143790778[];
extern char DAT_143790780[];
extern char DAT_143790788[];
extern char DAT_143790790[];
extern char DAT_143790798[];
extern char DAT_1437907a0[];
extern char DAT_1437907a8[];
extern char DAT_1437907b0[];
extern char DAT_1437907b8[];
extern char DAT_1437907c0[];
extern char DAT_1437907c8[];
extern char DAT_1437907d0[];
extern char DAT_1437907d8[];
extern char DAT_1437907e0[];
extern char DAT_1437907e8[];
extern char DAT_1437907f8[];
extern char DAT_143790800[];
extern char DAT_143790808[];
extern char DAT_143790810[];
extern char DAT_143790818[];
extern char DAT_143790820[];
extern char DAT_143790828[];
extern char DAT_143790840[];
extern char DAT_143790858[];
extern char DAT_143790870[];
extern char DAT_143790888[];
extern char DAT_1437908a0[];
extern char DAT_1437908b8[];
extern char DAT_1437908d0[];
extern char DAT_1437908e8[];
extern char* DAT_1458d4980;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void TESTrackedEvents_KillSDM()
{
    TESHarvestEvent_UnregisterSink(DAT_143790730);
    TravelMarkerStateChange_UnregisterSink(DAT_143790820);
    LocationCleared_UnregisterSink(DAT_1437908b8);
    DaysPassed_UnregisterSink(DAT_1437907b8);
    HoursPassed_UnregisterSink(DAT_1437907b0);
    char* value6 = DAT_1458d4980;
    BSTEventSource_UnregisterSink((value6 + 0x8), DAT_143790778);
    JunkItemFound_UnregisterSink(DAT_143790780);
    ChestLooted_UnregisterSink(DAT_143790770);
    BooksRead_UnregisterSink(DAT_143790768);
    ActorItemEquipped_UnregisterSink(DAT_143790748);
    FusionCoreConsumed_UnregisterSink(DAT_143790750);
    FusionCoreEjected_UnregisterSink(DAT_143790758);
    PlayerAddicted_UnregisterSink(DAT_143790760);
    MineDisarmed_UnregisterSink(DAT_143790808);
    InventoryKill_UnregisterSink(DAT_143790788);
    CorpseEaten_UnregisterSink(DAT_143790828);
    SpeechChallengeSucceeded_UnregisterSink(DAT_1437907d0);
    BobbleheadCollected_UnregisterSink(DAT_143790858);
    SandmanKill_UnregisterSink(DAT_143790840);
    FatmanDeaths_UnregisterSink(DAT_1437907a8);
    InvestmentMade_UnregisterSink(DAT_1437908d0);
    LevelIncrease_UnregisterSink(DAT_143790818);
    QuestStatus_UnregisterSink(DAT_143790790);
    ObjectiveState_UnregisterSink(DAT_143790798);
    ActorKill_UnregisterSink(DAT_143790738);
    CriticalHitEvent_UnregisterSink(DAT_1437907c0);
    DisarmedEvent_UnregisterSink(DAT_1437907c8);
    RicochetHit_UnregisterSink(DAT_1437908e8);
    MysteriousStrangerVisits_UnregisterSink(DAT_143790810);
    ActorItemEquipped_UnregisterSink(DAT_143790748);
    TESHarvestEvent_UnregisterSink(DAT_143790730);
    Workshop_UnregisterForItemScrappedEvent(DAT_1437907f8);
    Workshop_UnregisterForItemPlaced(DAT_143790800);
    LocksPicked_UnregisterSink(DAT_1437908a0);
    ItemPickpocketed_UnregisterSink(DAT_1437907d8);
    TerminalHacked_UnregisterSink(DAT_1437907e0);
    ItemSteal_UnregisterSink(DAT_1437907e8);
    AssaultCrime_UnregisterSink(DAT_143790870);
    MurderCrime_UnregisterSink(DAT_143790888);
    Trespass_UnregisterSink(DAT_1437907a0);
}
}   // namespace f4m_140d65e60

// @f4 0x140d66060
// <lambda_f3f2666ad418f9aba10a55630ea28bf9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d66070 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_f3f2666a_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d66070

// @f4 0x140d660e0
// <lambda_e706e7d1f0480e885160d0ffaa1d436f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d660f0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_e706e7d1_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d660f0

// @f4 0x140d66160
// <lambda_5cb9db26a9a4ad66266dd62b53476aec>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d66170 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_5cb9db26_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d66170

// @f4 0x140d661f0
// <lambda_cb55aac6b8d8f132694e821b053f23f2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d66200 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_cb55aac6_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d66200

// @f4 0x140d66210
// <lambda_cb55aac6b8d8f132694e821b053f23f2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d66220 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_cb55aac6(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140d66220

// @f4 0x140d66260
// <lambda_ba76e8bfe4ce770119bca32240d30391>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d66270 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ba76e8bf_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140d66270

// @f4 0x140d662b0
// <lambda_ba76e8bfe4ce770119bca32240d30391>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d662c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ba76e8bf(ManagedObject* const& object)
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
}   // namespace f4m_140d662c0

// @f4 0x140d66330
// <lambda_3b3b69077a21d815fe0d734fa0f1f33b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d66340 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3b3b6907_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140d66340

// @f4 0x140d66380
// <lambda_3b3b69077a21d815fe0d734fa0f1f33b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d66390 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3b3b6907(ManagedObject* const& object)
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
}   // namespace f4m_140d66390

// @f4 0x140d66420
// BGSKeywordForm::ForEachKeyword<`anonymous namespace'::ActorKillToMiscStatHandler>   bgskeywordform.h:64
namespace f4m_140d66430 {
class BGSKeyword;
class BSFixedString;

class BGSDefaultObjectManager {
public:
    char pad0[0x840];
    BGSKeyword* pKillKeywordC;
    char pad1[0x850 - 0x848];
    BGSKeyword* pKillKeywordD;
};

BGSDefaultObjectManager& BSTSingletonImplicit_QInstance() throw();
int MiscStatManager_Increment(const BSFixedString& arStat, bool abIncrement) throw();

extern "C" {
extern BGSKeyword* DAT_1459db2a0;
extern BGSKeyword* DAT_1459db2d8;
extern BGSKeyword* DAT_1459db310;
extern BSFixedString TESTrackedEvents_strPeopleKilled;
extern BSFixedString TESTrackedEvents_strAnimalsKilled;
extern BSFixedString TESTrackedEvents_strRobotsKilled;
extern BSFixedString TESTrackedEvents_strSynthsKilled;
extern BSFixedString TESTrackedEvents_strTurretsKilled;
}

// The handler type lives in an anonymous namespace, so its name cannot be spelled here.
struct ActorKillToMiscStatHandler {
    void* pActor;
    bool bHandled;

    __forceinline void Handle(const BSFixedString& arStat) throw()
    {
        MiscStatManager_Increment(arStat, true);
        bHandled = true;
    }

    __forceinline void operator()(BGSKeyword* apKeyword) throw()
    {
        BGSKeyword* pKeywordB = DAT_1459db2a0;
        BGSKeyword* pKeywordC = BSTSingletonImplicit_QInstance().pKillKeywordC;
        BGSKeyword* pKeywordD = BSTSingletonImplicit_QInstance().pKillKeywordD;
        if (apKeyword == DAT_1459db2d8)
            Handle(TESTrackedEvents_strSynthsKilled);
        else if (apKeyword == pKeywordB)
            Handle(TESTrackedEvents_strPeopleKilled);
        else if (apKeyword == pKeywordC)
            Handle(TESTrackedEvents_strAnimalsKilled);
        else if (apKeyword == pKeywordD)
            Handle(TESTrackedEvents_strRobotsKilled);
        else if (apKeyword == DAT_1459db310)
            Handle(TESTrackedEvents_strTurretsKilled);
    }
};

class BGSKeywordForm {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual BGSKeyword* GetDefaultKeyword() const throw();
    char pad[0x8];
    BGSKeyword** pKeywordsA;
    unsigned int uiNumKeywords;
    void ForEachKeyword(ActorKillToMiscStatHandler& arFunc) const throw();
};

// BGSKeywordForm_ForEachKeyword stands for BGSKeywordForm::ForEachKeyword<(anonymous namespace)::ActorKillToMiscStatHandler>; the handler type cannot be spelled.
void BGSKeywordForm_ForEachKeyword(const BGSKeywordForm* apForm, ActorKillToMiscStatHandler& arFunc) throw()
{
    for (unsigned int i = 0; i < apForm->uiNumKeywords; ++i)
        arFunc(apForm->pKeywordsA[i]);
    BGSKeyword* pDefault = apForm->GetDefaultKeyword();
    if (pDefault)
        arFunc(pDefault);
}
}   // namespace f4m_140d66430

// @f4 0x140d66f80
// `anonymous namespace'::ActorKillToMiscStatHandler::operator()   testrackedevents.cpp:249
namespace f4m_140d66f90 {
class TESFile;
struct TESFileContainer
{
    TESFile** files;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class BGSKeyword : public TESForm {};
class BGSDefaultObjectManager : public TESForm
{
public:
    TESForm* objects[394]; // Default form table cleared by ClearAllData.
};

template <class T> class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class BSFixedString;
namespace MiscStatManager
{
    int Increment(const BSFixedString&, bool);
}
namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

namespace ActorKill { struct Event; }
template <class Event> class BSTEventSource;
enum BSEventNotifyControl { kContinue = 0, kStop = 1 };
template <class Event> class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event& arEvent, BSTEventSource<Event>* apSource) = 0;
};

extern BGSKeyword* DAT_1459db2a0;
extern BGSKeyword* DAT_1459db2d8;
extern BGSKeyword* DAT_1459db310;
extern BSFixedString TESTrackedEvents_strSynthsKilled;
extern BSFixedString TESTrackedEvents_strPeopleKilled;
extern BSFixedString TESTrackedEvents_strAnimalsKilled;
extern BSFixedString TESTrackedEvents_strRobotsKilled;
extern BSFixedString TESTrackedEvents_strTurretsKilled;

namespace {
struct ActorKillToMiscStatHandler : public BSTEventSink<ActorKill::Event>
{
    virtual ~ActorKillToMiscStatHandler();
    virtual BSEventNotifyControl ProcessEvent(const ActorKill::Event& arEvent, BSTEventSource<ActorKill::Event>* apSource);
    BSContainer::ForEachResult operator()(const BGSKeyword* apKeyword);
    // Reasoned name: ProcessEvent clears it, runs this functor over the keywords, and counts a fallback stat if it
    // stays false.
    bool bStatIncremented;
};

// src: PC_PDB_2019 0x140d66f90
BSContainer::ForEachResult ActorKillToMiscStatHandler::operator()(const BGSKeyword* apKeyword)
{
    const BGSKeyword* first = DAT_1459db2a0;
    const TESForm* second = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().objects[260];
    const TESForm* third = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().objects[262];

    if (apKeyword == DAT_1459db2d8)
    {
        MiscStatManager::Increment(TESTrackedEvents_strSynthsKilled, true);
        bStatIncremented = true;
    }
    else if (apKeyword == first)
    {
        MiscStatManager::Increment(TESTrackedEvents_strPeopleKilled, true);
        bStatIncremented = true;
    }
    else if (apKeyword == second)
    {
        MiscStatManager::Increment(TESTrackedEvents_strAnimalsKilled, true);
        bStatIncremented = true;
    }
    else if (apKeyword == third)
    {
        MiscStatManager::Increment(TESTrackedEvents_strRobotsKilled, true);
        bStatIncremented = true;
    }
    else if (apKeyword == DAT_1459db310)
    {
        MiscStatManager::Increment(TESTrackedEvents_strTurretsKilled, true);
        bStatIncremented = true;
    }
    return BSContainer::kContinue;
}
}
}   // namespace f4m_140d66f90

// @f4 0x140d67030
// BSTEventSink<InventoryInterface::CountChangedEvent>::`scalar deleting destructor'
namespace f4m_140d67040 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace InventoryInterface {
    struct CountChangedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UCountChangedEvent@InventoryInterface@@@@)
template <>
class BSTEventSink<InventoryInterface::CountChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<InventoryInterface::CountChangedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<InventoryInterface::CountChangedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<InventoryInterface::CountChangedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d67040

// @f4 0x140d67080
// BSTEventSink<ActorKill::Event>::`scalar deleting destructor'
namespace f4m_140d67090 {
extern void MemoryManager_UpdateInitState(void *cbuffer, void *initFence);          // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void *cbuffer, void *ptr, bool zero);     // MemoryManager::Deallocate  // src: PDB 1.10.155

extern void *DAT_142d3e488;       // BSTEventSink<ActorKill::Event> vtable
extern unsigned char DAT_1438cc980[];   // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;      // MemoryManager initFence

// BSTEventSink<ActorKill::Event>::`scalar deleting destructor'  // src: PDB 1.10.155
void *BSTEventSink_scalar_deleting_destructor(void *thisPtr, int shouldDeallocate)
{
    *reinterpret_cast<void **>(thisPtr) = &DAT_142d3e488;

    if (shouldDeallocate & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, thisPtr, false);
    }

    return thisPtr;
}
}   // namespace f4m_140d67090

// @f4 0x140d670d0
// BSTEventSink<AssaultCrime::Event>::`scalar deleting destructor'
namespace f4m_140d670e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace AssaultCrime {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@AssaultCrime@@@@)
template <>
class BSTEventSink<AssaultCrime::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<AssaultCrime::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<AssaultCrime::Event>* object, unsigned int flags)
{
    object->BSTEventSink<AssaultCrime::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d670e0

// @f4 0x140d67120
// BSTEventSink<BobbleheadCollected::Event>::`scalar deleting destructor'
namespace f4m_140d67130 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BobbleheadCollected {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@BobbleheadCollected@@@@)
template <>
class BSTEventSink<BobbleheadCollected::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BobbleheadCollected::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BobbleheadCollected::Event>* object, unsigned int flags)
{
    object->BSTEventSink<BobbleheadCollected::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d67130

// @f4 0x140d67170
// BSTEventSink<BooksRead::Event>::`scalar deleting destructor'
namespace f4m_140d67180 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BooksRead {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@BooksRead@@@@)
template <>
class BSTEventSink<BooksRead::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BooksRead::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BooksRead::Event>* object, unsigned int flags)
{
    object->BSTEventSink<BooksRead::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d67180

// @f4 0x140d671c0
// BSTEventSink<ChestLooted::Event>::`scalar deleting destructor'
namespace f4m_140d671d0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace ChestLooted {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@ChestLooted@@@@)
template <>
class BSTEventSink<ChestLooted::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ChestLooted::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ChestLooted::Event>* object, unsigned int flags)
{
    object->BSTEventSink<ChestLooted::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d671d0

// @f4 0x140d67210
// BSTEventSink<CorpseEaten::Event>::`scalar deleting destructor'
namespace f4m_140d67220 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace CorpseEaten {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@CorpseEaten@@@@)
template <>
class BSTEventSink<CorpseEaten::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<CorpseEaten::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<CorpseEaten::Event>* object, unsigned int flags)
{
    object->BSTEventSink<CorpseEaten::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d67220

// @f4 0x140d67260
// BSTEventSink<CriticalHitEvent::Event>::`scalar deleting destructor'
namespace f4m_140d67270 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace CriticalHitEvent {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@CriticalHitEvent@@@@)
template <>
class BSTEventSink<CriticalHitEvent::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<CriticalHitEvent::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<CriticalHitEvent::Event>* object, unsigned int flags)
{
    object->BSTEventSink<CriticalHitEvent::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d67270

// @f4 0x140d672b0
// BSTEventSink<DaysPassed::Event>::`scalar deleting destructor'
namespace f4m_140d672c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace DaysPassed {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@DaysPassed@@@@)
template <>
class BSTEventSink<DaysPassed::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<DaysPassed::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<DaysPassed::Event>* object, unsigned int flags)
{
    object->BSTEventSink<DaysPassed::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d672c0

// @f4 0x140d67300
// BSTEventSink<DisarmedEvent::Event>::`scalar deleting destructor'
namespace f4m_140d67310 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace DisarmedEvent {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@DisarmedEvent@@@@)
template <>
class BSTEventSink<DisarmedEvent::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<DisarmedEvent::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<DisarmedEvent::Event>* object, unsigned int flags)
{
    object->BSTEventSink<DisarmedEvent::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d67310

// @f4 0x140d67350
// BSTEventSink<FatmanDeaths::Event>::`scalar deleting destructor'
namespace f4m_140d67360 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace FatmanDeaths {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@FatmanDeaths@@@@)
template <>
class BSTEventSink<FatmanDeaths::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<FatmanDeaths::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<FatmanDeaths::Event>* object, unsigned int flags)
{
    object->BSTEventSink<FatmanDeaths::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d67360

// @f4 0x140d673a0
// BSTEventSink<FusionCoreConsumed::Event>::`scalar deleting destructor'
namespace f4m_140d673b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace FusionCoreConsumed {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@FusionCoreConsumed@@@@)
template <>
class BSTEventSink<FusionCoreConsumed::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<FusionCoreConsumed::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<FusionCoreConsumed::Event>* object, unsigned int flags)
{
    object->BSTEventSink<FusionCoreConsumed::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d673b0

// @f4 0x140d673f0
// BSTEventSink<FusionCoreEjected::Event>::`scalar deleting destructor'
namespace f4m_140d67400 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace FusionCoreEjected {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@FusionCoreEjected@@@@)
template <>
class BSTEventSink<FusionCoreEjected::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<FusionCoreEjected::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<FusionCoreEjected::Event>* object, unsigned int flags)
{
    object->BSTEventSink<FusionCoreEjected::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d67400

// @f4 0x140d67440
// BSTEventSink<HoursPassed::Event>::`scalar deleting destructor'
namespace f4m_140d67450 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace HoursPassed {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@HoursPassed@@@@)
template <>
class BSTEventSink<HoursPassed::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<HoursPassed::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<HoursPassed::Event>* object, unsigned int flags)
{
    object->BSTEventSink<HoursPassed::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d67450

// @f4 0x140d67490
// BSTEventSink<InventoryKill::Event>::`scalar deleting destructor'
namespace f4m_140d674a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace InventoryKill {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@InventoryKill@@@@)
template <>
class BSTEventSink<InventoryKill::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<InventoryKill::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<InventoryKill::Event>* object, unsigned int flags)
{
    object->BSTEventSink<InventoryKill::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d674a0

// @f4 0x140d674e0
// BSTEventSink<InvestmentMade::Event>::`scalar deleting destructor'
namespace f4m_140d674f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace InvestmentMade {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@InvestmentMade@@@@)
template <>
class BSTEventSink<InvestmentMade::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<InvestmentMade::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<InvestmentMade::Event>* object, unsigned int flags)
{
    object->BSTEventSink<InvestmentMade::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d674f0

// @f4 0x140d67530
// BSTEventSink<ItemCrafted::Event>::`scalar deleting destructor'
namespace f4m_140d67540 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace ItemCrafted {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@ItemCrafted@@@@)
template <>
class BSTEventSink<ItemCrafted::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ItemCrafted::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ItemCrafted::Event>* object, unsigned int flags)
{
    object->BSTEventSink<ItemCrafted::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d67540

// @f4 0x140d67580
// BSTEventSink<ItemPickpocketed::Event>::`scalar deleting destructor'
namespace f4m_140d67590 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace ItemPickpocketed {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@ItemPickpocketed@@@@)
template <>
class BSTEventSink<ItemPickpocketed::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ItemPickpocketed::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ItemPickpocketed::Event>* object, unsigned int flags)
{
    object->BSTEventSink<ItemPickpocketed::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d67590

// @f4 0x140d675d0
// BSTEventSink<ItemSteal::Event>::`scalar deleting destructor'
namespace f4m_140d675e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace ItemSteal {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@ItemSteal@@@@)
template <>
class BSTEventSink<ItemSteal::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ItemSteal::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ItemSteal::Event>* object, unsigned int flags)
{
    object->BSTEventSink<ItemSteal::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d675e0

// @f4 0x140d67620
// BSTEventSink<JunkItemFound::Event>::`scalar deleting destructor'
namespace f4m_140d67630 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace JunkItemFound {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@JunkItemFound@@@@)
template <>
class BSTEventSink<JunkItemFound::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<JunkItemFound::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<JunkItemFound::Event>* object, unsigned int flags)
{
    object->BSTEventSink<JunkItemFound::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d67630

// @f4 0x140d67670
// BSTEventSink<LocationCleared::Event>::`scalar deleting destructor'
namespace f4m_140d67680 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace LocationCleared {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@LocationCleared@@@@)
template <>
class BSTEventSink<LocationCleared::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<LocationCleared::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<LocationCleared::Event>* object, unsigned int flags)
{
    object->BSTEventSink<LocationCleared::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d67680

// @f4 0x140d676c0
// BSTEventSink<LocksPicked::Event>::`scalar deleting destructor'
namespace f4m_140d676d0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace LocksPicked {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@LocksPicked@@@@)
template <>
class BSTEventSink<LocksPicked::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<LocksPicked::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<LocksPicked::Event>* object, unsigned int flags)
{
    object->BSTEventSink<LocksPicked::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d676d0

// @f4 0x140d67710
// BSTEventSink<MineDisarmed::Event>::`scalar deleting destructor'
namespace f4m_140d67720 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace MineDisarmed {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@MineDisarmed@@@@)
template <>
class BSTEventSink<MineDisarmed::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<MineDisarmed::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<MineDisarmed::Event>* object, unsigned int flags)
{
    object->BSTEventSink<MineDisarmed::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d67720

// @f4 0x140d67760
// BSTEventSink<MurderCrime::Event>::`scalar deleting destructor'
namespace f4m_140d67770 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace MurderCrime {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@MurderCrime@@@@)
template <>
class BSTEventSink<MurderCrime::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<MurderCrime::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<MurderCrime::Event>* object, unsigned int flags)
{
    object->BSTEventSink<MurderCrime::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d67770

// @f4 0x140d677b0
// BSTEventSink<MysteriousStrangerVisits::Event>::`scalar deleting destructor'
namespace f4m_140d677c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace MysteriousStrangerVisits {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@MysteriousStrangerVisits@@@@)
template <>
class BSTEventSink<MysteriousStrangerVisits::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<MysteriousStrangerVisits::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<MysteriousStrangerVisits::Event>* object, unsigned int flags)
{
    object->BSTEventSink<MysteriousStrangerVisits::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d677c0

// @f4 0x140d67800
// BSTEventSink<ObjectiveState::Event>::`scalar deleting destructor'
namespace f4m_140d67810 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace ObjectiveState {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@ObjectiveState@@@@)
template <>
class BSTEventSink<ObjectiveState::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ObjectiveState::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ObjectiveState::Event>* object, unsigned int flags)
{
    object->BSTEventSink<ObjectiveState::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d67810

// @f4 0x140d67850
// BSTEventSink<PlayerAddicted::Event>::`scalar deleting destructor'
namespace f4m_140d67860 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace PlayerAddicted {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@PlayerAddicted@@@@)
template <>
class BSTEventSink<PlayerAddicted::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<PlayerAddicted::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<PlayerAddicted::Event>* object, unsigned int flags)
{
    object->BSTEventSink<PlayerAddicted::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d67860

// @f4 0x140d678a0
// BSTEventSink<QuestStatus::Event>::`scalar deleting destructor'
namespace f4m_140d678b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace QuestStatus {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@QuestStatus@@@@)
template <>
class BSTEventSink<QuestStatus::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<QuestStatus::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<QuestStatus::Event>* object, unsigned int flags)
{
    object->BSTEventSink<QuestStatus::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d678b0

// @f4 0x140d678f0
// BSTEventSink<RicochetHit::Event>::`scalar deleting destructor'
namespace f4m_140d67900 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace RicochetHit {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@RicochetHit@@@@)
template <>
class BSTEventSink<RicochetHit::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<RicochetHit::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<RicochetHit::Event>* object, unsigned int flags)
{
    object->BSTEventSink<RicochetHit::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d67900

// @f4 0x140d67940
// BSTEventSink<SandmanKill::Event>::`scalar deleting destructor'
namespace f4m_140d67950 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace SandmanKill {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@SandmanKill@@@@)
template <>
class BSTEventSink<SandmanKill::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<SandmanKill::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<SandmanKill::Event>* object, unsigned int flags)
{
    object->BSTEventSink<SandmanKill::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d67950

// @f4 0x140d67990
// BSTEventSink<SpeechChallengeSucceeded::Event>::`scalar deleting destructor'
namespace f4m_140d679a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace SpeechChallengeSucceeded {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@SpeechChallengeSucceeded@@@@)
template <>
class BSTEventSink<SpeechChallengeSucceeded::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<SpeechChallengeSucceeded::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<SpeechChallengeSucceeded::Event>* object, unsigned int flags)
{
    object->BSTEventSink<SpeechChallengeSucceeded::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d679a0

// @f4 0x140d679e0
// BSTEventSink<TerminalHacked::Event>::`scalar deleting destructor'
namespace f4m_140d679f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace TerminalHacked {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@TerminalHacked@@@@)
template <>
class BSTEventSink<TerminalHacked::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<TerminalHacked::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<TerminalHacked::Event>* object, unsigned int flags)
{
    object->BSTEventSink<TerminalHacked::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d679f0

// @f4 0x140d67a30
// BSTEventSink<Trespass::Event>::`scalar deleting destructor'
namespace f4m_140d67a40 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace Trespass {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@Trespass@@@@)
template <>
class BSTEventSink<Trespass::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<Trespass::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<Trespass::Event>* object, unsigned int flags)
{
    object->BSTEventSink<Trespass::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d67a40

// @f4 0x140d67a80
// BSTEventSink<Workshop::ItemPlacedEvent>::`scalar deleting destructor'
namespace f4m_140d67a90 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace Workshop {
    struct ItemPlacedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UItemPlacedEvent@Workshop@@@@)
template <>
class BSTEventSink<Workshop::ItemPlacedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<Workshop::ItemPlacedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<Workshop::ItemPlacedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<Workshop::ItemPlacedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d67a90

// @f4 0x140d67ad0
// BSTEventSink<Workshop::ItemScrappedEvent>::`scalar deleting destructor'
namespace f4m_140d67ae0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace Workshop {
    struct ItemScrappedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UItemScrappedEvent@Workshop@@@@)
template <>
class BSTEventSink<Workshop::ItemScrappedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<Workshop::ItemScrappedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<Workshop::ItemScrappedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<Workshop::ItemScrappedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d67ae0

// @f4 0x140d67b20
// `anonymous namespace'::MiscStatIncrementer<AssaultCrime::Event>::`scalar deleting destructor'
namespace f4m_140d67b30 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d3ea40[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* MiscStatIncrementer_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142d3ea40;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140d67b30

// @f4 0x140d67b70
// `anonymous namespace'::MiscStatIncrementer<BobbleheadCollected::Event>::`scalar deleting destructor'
namespace f4m_140d67b80 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d3ea10[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* MiscStatIncrementer_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    *self = DAT_142d3ea10;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140d67b80

// @f4 0x140d67bc0
// `anonymous namespace'::MiscStatIncrementer<CorpseEaten::Event>::`scalar deleting destructor'
namespace f4m_140d67bd0 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142d3e9b0[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink140d67bd0 {
    const void* const* vftable;

    EventSink140d67bd0* MiscStatIncrementer_scalar_deleting_destructor_3(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink140d67bd0* EventSink140d67bd0::MiscStatIncrementer_scalar_deleting_destructor_3(uint32_t flags)
{
    vftable = DAT_142d3e9b0;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140d67bd0

// @f4 0x140d67c10
// `anonymous namespace'::MiscStatIncrementer<InvestmentMade::Event>::`scalar deleting destructor'
namespace f4m_140d67c20 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d3eb00[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* MiscStatIncrementer_scalar_deleting_destructor_4(void** self, uint32_t flags) {
    *self = DAT_142d3eb00;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140d67c20

// @f4 0x140d67c60
// `anonymous namespace'::MiscStatIncrementer<LocationCleared::Event>::`scalar deleting destructor'
namespace f4m_140d67c70 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d3ead0[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* MiscStatIncrementer_scalar_deleting_destructor_5(void** self, uint32_t flags) {
    *self = DAT_142d3ead0;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140d67c70

// @f4 0x140d67cb0
// `anonymous namespace'::MiscStatIncrementer<LocksPicked::Event>::`scalar deleting destructor'
namespace f4m_140d67cc0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d3eaa0[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* MiscStatIncrementer_scalar_deleting_destructor_6(void** self, uint32_t flags) {
    *self = DAT_142d3eaa0;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140d67cc0

// @f4 0x140d67d00
// `anonymous namespace'::MiscStatIncrementer<MurderCrime::Event>::`scalar deleting destructor'
namespace f4m_140d67d10 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d3ea70[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* MiscStatIncrementer_scalar_deleting_destructor_7(void** self, uint32_t flags) {
    *self = DAT_142d3ea70;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140d67d10

// @f4 0x140d67d50
// `anonymous namespace'::MiscStatIncrementer<RicochetHit::Event>::`scalar deleting destructor'
namespace f4m_140d67d60 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d3eb30[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* MiscStatIncrementer_scalar_deleting_destructor_8(void** self, uint32_t flags) {
    *self = DAT_142d3eb30;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140d67d60

// @f4 0x140d67da0
// `anonymous namespace'::MiscStatIncrementer<SandmanKill::Event>::`scalar deleting destructor'
namespace f4m_140d67db0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d3e9e0[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* MiscStatIncrementer_scalar_deleting_destructor_9(void** self, uint32_t flags) {
    *self = DAT_142d3e9e0;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140d67db0

// @f4 0x140d67df0
// `anonymous namespace'::ActorItemEquippedToMiscStatHandler::`scalar deleting destructor'
namespace f4m_140d67e00 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace ActorItemEquipped {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@ActorItemEquipped@@@@)
template <>
class BSTEventSink<ActorItemEquipped::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUActorItemEquippedToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct ActorItemEquippedToMiscStatHandler : public BSTEventSink<ActorItemEquipped::Event> {
public:
    virtual ~ActorItemEquippedToMiscStatHandler() {}
};

// src: RTTI (slot 0 of ActorItemEquippedToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ActorItemEquippedToMiscStatHandler* object, unsigned int flags)
{
    object->ActorItemEquippedToMiscStatHandler::~ActorItemEquippedToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d67e00

// @f4 0x140d67e40
// `anonymous namespace'::ActorKillToMiscStatHandler::`scalar deleting destructor'
namespace f4m_140d67e50 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace ActorKill {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@ActorKill@@@@)
template <>
class BSTEventSink<ActorKill::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUActorKillToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct ActorKillToMiscStatHandler : public BSTEventSink<ActorKill::Event> {
public:
    virtual ~ActorKillToMiscStatHandler() {}
};

// src: RTTI (slot 0 of ActorKillToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ActorKillToMiscStatHandler* object, unsigned int flags)
{
    object->ActorKillToMiscStatHandler::~ActorKillToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d67e50

// @f4 0x140d67e90
// `anonymous namespace'::BookReadToMiscStatHandler::`scalar deleting destructor'
namespace f4m_140d67ea0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BooksRead {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@BooksRead@@@@)
template <>
class BSTEventSink<BooksRead::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUBookReadToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct BookReadToMiscStatHandler : public BSTEventSink<BooksRead::Event> {
public:
    virtual ~BookReadToMiscStatHandler() {}
};

// src: RTTI (slot 0 of BookReadToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BookReadToMiscStatHandler* object, unsigned int flags)
{
    object->BookReadToMiscStatHandler::~BookReadToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d67ea0

// @f4 0x140d67ee0
// `anonymous namespace'::ChestLootedToMiscStatHandler::`scalar deleting destructor'
namespace f4m_140d67ef0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace ChestLooted {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@ChestLooted@@@@)
template <>
class BSTEventSink<ChestLooted::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUChestLootedToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct ChestLootedToMiscStatHandler : public BSTEventSink<ChestLooted::Event> {
public:
    virtual ~ChestLootedToMiscStatHandler() {}
};

// src: RTTI (slot 0 of ChestLootedToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ChestLootedToMiscStatHandler* object, unsigned int flags)
{
    object->ChestLootedToMiscStatHandler::~ChestLootedToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d67ef0

// @f4 0x140d67f30
// `anonymous namespace'::CriticalHitToMiscStatHandler::`scalar deleting destructor'
namespace f4m_140d67f40 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace CriticalHitEvent {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@CriticalHitEvent@@@@)
template <>
class BSTEventSink<CriticalHitEvent::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUCriticalHitToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct CriticalHitToMiscStatHandler : public BSTEventSink<CriticalHitEvent::Event> {
public:
    virtual ~CriticalHitToMiscStatHandler() {}
};

// src: RTTI (slot 0 of CriticalHitToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CriticalHitToMiscStatHandler* object, unsigned int flags)
{
    object->CriticalHitToMiscStatHandler::~CriticalHitToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d67f40

// @f4 0x140d67f80
// `anonymous namespace'::DaysPassedToMiscStatHandler::`scalar deleting destructor'
namespace f4m_140d67f90 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace DaysPassed {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@DaysPassed@@@@)
template <>
class BSTEventSink<DaysPassed::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUDaysPassedToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct DaysPassedToMiscStatHandler : public BSTEventSink<DaysPassed::Event> {
public:
    virtual ~DaysPassedToMiscStatHandler() {}
};

// src: RTTI (slot 0 of DaysPassedToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DaysPassedToMiscStatHandler* object, unsigned int flags)
{
    object->DaysPassedToMiscStatHandler::~DaysPassedToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d67f90

// @f4 0x140d67fd0
// `anonymous namespace'::DisarmedToMiscStatHandler::`scalar deleting destructor'
namespace f4m_140d67fe0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace DisarmedEvent {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@DisarmedEvent@@@@)
template <>
class BSTEventSink<DisarmedEvent::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUDisarmedToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct DisarmedToMiscStatHandler : public BSTEventSink<DisarmedEvent::Event> {
public:
    virtual ~DisarmedToMiscStatHandler() {}
};

// src: RTTI (slot 0 of DisarmedToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DisarmedToMiscStatHandler* object, unsigned int flags)
{
    object->DisarmedToMiscStatHandler::~DisarmedToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d67fe0

// @f4 0x140d68020
// `anonymous namespace'::FatmanDeathsToMiscStatHandler::`scalar deleting destructor'
namespace f4m_140d68030 {
namespace FatmanDeaths
{
    struct Event;
}
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}

    BSTEventSink* FatmanDeathsToMiscStatHandler_scalar_deleting_destructor(uint8_t deleteFlags)
    {
        this->BSTEventSink::~BSTEventSink();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class BSTEventSink<FatmanDeaths::Event>;
}   // namespace f4m_140d68030

// @f4 0x140d68070
// `anonymous namespace'::FusionCoreConsumedToMiscStatHandler::`scalar deleting destructor'
namespace f4m_140d68080 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace FusionCoreConsumed {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@FusionCoreConsumed@@@@)
template <>
class BSTEventSink<FusionCoreConsumed::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUFusionCoreConsumedToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct FusionCoreConsumedToMiscStatHandler : public BSTEventSink<FusionCoreConsumed::Event> {
public:
    virtual ~FusionCoreConsumedToMiscStatHandler() {}
};

// src: RTTI (slot 0 of FusionCoreConsumedToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FusionCoreConsumedToMiscStatHandler* object, unsigned int flags)
{
    object->FusionCoreConsumedToMiscStatHandler::~FusionCoreConsumedToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d68080

// @f4 0x140d680c0
// `anonymous namespace'::FusionCoreEjectedToMiscStatHandler::`scalar deleting destructor'
namespace f4m_140d680d0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace FusionCoreEjected {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@FusionCoreEjected@@@@)
template <>
class BSTEventSink<FusionCoreEjected::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUFusionCoreEjectedToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct FusionCoreEjectedToMiscStatHandler : public BSTEventSink<FusionCoreEjected::Event> {
public:
    virtual ~FusionCoreEjectedToMiscStatHandler() {}
};

// src: RTTI (slot 0 of FusionCoreEjectedToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FusionCoreEjectedToMiscStatHandler* object, unsigned int flags)
{
    object->FusionCoreEjectedToMiscStatHandler::~FusionCoreEjectedToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d680d0

// @f4 0x140d68110
// `anonymous namespace'::HarvestToMiscStatHandler::`scalar deleting destructor'
namespace f4m_140d68120 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace TESHarvestEvent {
    struct ItemHarvested;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UItemHarvested@TESHarvestEvent@@@@)
template <>
class BSTEventSink<TESHarvestEvent::ItemHarvested> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUHarvestToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct HarvestToMiscStatHandler : public BSTEventSink<TESHarvestEvent::ItemHarvested> {
public:
    virtual ~HarvestToMiscStatHandler() {}
};

// src: RTTI (slot 0 of HarvestToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(HarvestToMiscStatHandler* object, unsigned int flags)
{
    object->HarvestToMiscStatHandler::~HarvestToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d68120

// @f4 0x140d68160
// `anonymous namespace'::HoursPassedToMiscStatHandler::`scalar deleting destructor'
namespace f4m_140d68170 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace HoursPassed {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@HoursPassed@@@@)
template <>
class BSTEventSink<HoursPassed::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUHoursPassedToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct HoursPassedToMiscStatHandler : public BSTEventSink<HoursPassed::Event> {
public:
    virtual ~HoursPassedToMiscStatHandler() {}
};

// src: RTTI (slot 0 of HoursPassedToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(HoursPassedToMiscStatHandler* object, unsigned int flags)
{
    object->HoursPassedToMiscStatHandler::~HoursPassedToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d68170

// @f4 0x140d681b0
// `anonymous namespace'::InventoryKillStatHandler::`scalar deleting destructor'
namespace f4m_140d681c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace InventoryKill {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@InventoryKill@@@@)
template <>
class BSTEventSink<InventoryKill::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUInventoryKillStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct InventoryKillStatHandler : public BSTEventSink<InventoryKill::Event> {
public:
    virtual ~InventoryKillStatHandler() {}
};

// src: RTTI (slot 0 of InventoryKillStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(InventoryKillStatHandler* object, unsigned int flags)
{
    object->InventoryKillStatHandler::~InventoryKillStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d681c0

// @f4 0x140d68200
// `anonymous namespace'::InventoryToMiscStatHandler::`scalar deleting destructor'
namespace f4m_140d68210 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace InventoryInterface {
    struct CountChangedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UCountChangedEvent@InventoryInterface@@@@)
template <>
class BSTEventSink<InventoryInterface::CountChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUInventoryToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct InventoryToMiscStatHandler : public BSTEventSink<InventoryInterface::CountChangedEvent> {
public:
    virtual ~InventoryToMiscStatHandler() {}
};

// src: RTTI (slot 0 of InventoryToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(InventoryToMiscStatHandler* object, unsigned int flags)
{
    object->InventoryToMiscStatHandler::~InventoryToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d68210

// @f4 0x140d68250
// `anonymous namespace'::ItemCraftedToMiscStatHandler::`scalar deleting destructor'
namespace f4m_140d68260 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace ItemCrafted {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@ItemCrafted@@@@)
template <>
class BSTEventSink<ItemCrafted::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUItemCraftedToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct ItemCraftedToMiscStatHandler : public BSTEventSink<ItemCrafted::Event> {
public:
    virtual ~ItemCraftedToMiscStatHandler() {}
};

// src: RTTI (slot 0 of ItemCraftedToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ItemCraftedToMiscStatHandler* object, unsigned int flags)
{
    object->ItemCraftedToMiscStatHandler::~ItemCraftedToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d68260

// @f4 0x140d682a0
// `anonymous namespace'::ItemPlacedToMiscStatHandler::`scalar deleting destructor'
namespace f4m_140d682b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace Workshop {
    struct ItemPlacedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UItemPlacedEvent@Workshop@@@@)
template <>
class BSTEventSink<Workshop::ItemPlacedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUItemPlacedToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct ItemPlacedToMiscStatHandler : public BSTEventSink<Workshop::ItemPlacedEvent> {
public:
    virtual ~ItemPlacedToMiscStatHandler() {}
};

// src: RTTI (slot 0 of ItemPlacedToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ItemPlacedToMiscStatHandler* object, unsigned int flags)
{
    object->ItemPlacedToMiscStatHandler::~ItemPlacedToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d682b0

// @f4 0x140d682f0
// `anonymous namespace'::ItemScrappedToMiscStatHandler::`scalar deleting destructor'
namespace f4m_140d68300 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace Workshop {
    struct ItemScrappedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UItemScrappedEvent@Workshop@@@@)
template <>
class BSTEventSink<Workshop::ItemScrappedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUItemScrappedToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct ItemScrappedToMiscStatHandler : public BSTEventSink<Workshop::ItemScrappedEvent> {
public:
    virtual ~ItemScrappedToMiscStatHandler() {}
};

// src: RTTI (slot 0 of ItemScrappedToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ItemScrappedToMiscStatHandler* object, unsigned int flags)
{
    object->ItemScrappedToMiscStatHandler::~ItemScrappedToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d68300

// @f4 0x140d68340
// `anonymous namespace'::ItemsPickpocketedToMiscStatHandler::`scalar deleting destructor'
namespace f4m_140d68350 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace ItemPickpocketed {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@ItemPickpocketed@@@@)
template <>
class BSTEventSink<ItemPickpocketed::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUItemsPickpocketedToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct ItemsPickpocketedToMiscStatHandler : public BSTEventSink<ItemPickpocketed::Event> {
public:
    virtual ~ItemsPickpocketedToMiscStatHandler() {}
};

// src: RTTI (slot 0 of ItemsPickpocketedToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ItemsPickpocketedToMiscStatHandler* object, unsigned int flags)
{
    object->ItemsPickpocketedToMiscStatHandler::~ItemsPickpocketedToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d68350

// @f4 0x140d68390
// `anonymous namespace'::ItemsStolenToMiscStatHandler::`scalar deleting destructor'
namespace f4m_140d683a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace ItemSteal {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@ItemSteal@@@@)
template <>
class BSTEventSink<ItemSteal::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUItemsStolenToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct ItemsStolenToMiscStatHandler : public BSTEventSink<ItemSteal::Event> {
public:
    virtual ~ItemsStolenToMiscStatHandler() {}
};

// src: RTTI (slot 0 of ItemsStolenToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ItemsStolenToMiscStatHandler* object, unsigned int flags)
{
    object->ItemsStolenToMiscStatHandler::~ItemsStolenToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d683a0

// @f4 0x140d683e0
// `anonymous namespace'::JunkItemFoundStatHandler::`scalar deleting destructor'
namespace f4m_140d683f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace JunkItemFound {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@JunkItemFound@@@@)
template <>
class BSTEventSink<JunkItemFound::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUJunkItemFoundStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct JunkItemFoundStatHandler : public BSTEventSink<JunkItemFound::Event> {
public:
    virtual ~JunkItemFoundStatHandler() {}
};

// src: RTTI (slot 0 of JunkItemFoundStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(JunkItemFoundStatHandler* object, unsigned int flags)
{
    object->JunkItemFoundStatHandler::~JunkItemFoundStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d683f0

// @f4 0x140d68430
// `anonymous namespace'::LevelIncreaseToMiscStatHandler::`scalar deleting destructor'
namespace f4m_140d68440 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace LevelIncrease {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@LevelIncrease@@@@)
template <>
class BSTEventSink<LevelIncrease::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AULevelIncreaseToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct LevelIncreaseToMiscStatHandler : public BSTEventSink<LevelIncrease::Event> {
public:
    virtual ~LevelIncreaseToMiscStatHandler() {}
};

// src: RTTI (slot 0 of LevelIncreaseToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(LevelIncreaseToMiscStatHandler* object, unsigned int flags)
{
    object->LevelIncreaseToMiscStatHandler::~LevelIncreaseToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d68440

// @f4 0x140d68480
// `anonymous namespace'::LocationDiscoveryMiscStatHandler::`scalar deleting destructor'
namespace f4m_140d68490 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace TravelMarkerStateChange {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@TravelMarkerStateChange@@@@)
template <>
class BSTEventSink<TravelMarkerStateChange::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AULocationDiscoveryMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct LocationDiscoveryMiscStatHandler : public BSTEventSink<TravelMarkerStateChange::Event> {
public:
    virtual ~LocationDiscoveryMiscStatHandler() {}
};

// src: RTTI (slot 0 of LocationDiscoveryMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(LocationDiscoveryMiscStatHandler* object, unsigned int flags)
{
    object->LocationDiscoveryMiscStatHandler::~LocationDiscoveryMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d68490

// @f4 0x140d684d0
// `anonymous namespace'::MineDisarmedToMiscStatHandler::`scalar deleting destructor'
namespace f4m_140d684e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace MineDisarmed {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@MineDisarmed@@@@)
template <>
class BSTEventSink<MineDisarmed::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUMineDisarmedToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct MineDisarmedToMiscStatHandler : public BSTEventSink<MineDisarmed::Event> {
public:
    virtual ~MineDisarmedToMiscStatHandler() {}
};

// src: RTTI (slot 0 of MineDisarmedToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MineDisarmedToMiscStatHandler* object, unsigned int flags)
{
    object->MineDisarmedToMiscStatHandler::~MineDisarmedToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d684e0

// @f4 0x140d68520
// `anonymous namespace'::MysteriousStrangerToMiscStatHandler::`scalar deleting destructor'
namespace f4m_140d68530 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace MysteriousStrangerVisits {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@MysteriousStrangerVisits@@@@)
template <>
class BSTEventSink<MysteriousStrangerVisits::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUMysteriousStrangerToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct MysteriousStrangerToMiscStatHandler : public BSTEventSink<MysteriousStrangerVisits::Event> {
public:
    virtual ~MysteriousStrangerToMiscStatHandler() {}
};

// src: RTTI (slot 0 of MysteriousStrangerToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MysteriousStrangerToMiscStatHandler* object, unsigned int flags)
{
    object->MysteriousStrangerToMiscStatHandler::~MysteriousStrangerToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d68530

// @f4 0x140d68570
// `anonymous namespace'::ObjectiveStateToMiscStatHandler::`scalar deleting destructor'
namespace f4m_140d68580 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace ObjectiveState {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@ObjectiveState@@@@)
template <>
class BSTEventSink<ObjectiveState::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUObjectiveStateToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct ObjectiveStateToMiscStatHandler : public BSTEventSink<ObjectiveState::Event> {
public:
    virtual ~ObjectiveStateToMiscStatHandler() {}
};

// src: RTTI (slot 0 of ObjectiveStateToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ObjectiveStateToMiscStatHandler* object, unsigned int flags)
{
    object->ObjectiveStateToMiscStatHandler::~ObjectiveStateToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d68580

// @f4 0x140d685c0
// `anonymous namespace'::PlayerAddictedToMiscStatHandler::`scalar deleting destructor'
namespace f4m_140d685d0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace PlayerAddicted {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@PlayerAddicted@@@@)
template <>
class BSTEventSink<PlayerAddicted::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUPlayerAddictedToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct PlayerAddictedToMiscStatHandler : public BSTEventSink<PlayerAddicted::Event> {
public:
    virtual ~PlayerAddictedToMiscStatHandler() {}
};

// src: RTTI (slot 0 of PlayerAddictedToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerAddictedToMiscStatHandler* object, unsigned int flags)
{
    object->PlayerAddictedToMiscStatHandler::~PlayerAddictedToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d685d0

// @f4 0x140d68610
// `anonymous namespace'::QuestStatusToMiscStatHandler::`scalar deleting destructor'
namespace f4m_140d68620 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace QuestStatus {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@QuestStatus@@@@)
template <>
class BSTEventSink<QuestStatus::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUQuestStatusToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct QuestStatusToMiscStatHandler : public BSTEventSink<QuestStatus::Event> {
public:
    virtual ~QuestStatusToMiscStatHandler() {}
};

// src: RTTI (slot 0 of QuestStatusToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(QuestStatusToMiscStatHandler* object, unsigned int flags)
{
    object->QuestStatusToMiscStatHandler::~QuestStatusToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d68620

// @f4 0x140d68660
// `anonymous namespace'::SpeechChallengeSucceededStatHandler::`scalar deleting destructor'
namespace f4m_140d68670 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace SpeechChallengeSucceeded {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@SpeechChallengeSucceeded@@@@)
template <>
class BSTEventSink<SpeechChallengeSucceeded::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUSpeechChallengeSucceededStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct SpeechChallengeSucceededStatHandler : public BSTEventSink<SpeechChallengeSucceeded::Event> {
public:
    virtual ~SpeechChallengeSucceededStatHandler() {}
};

// src: RTTI (slot 0 of SpeechChallengeSucceededStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(SpeechChallengeSucceededStatHandler* object, unsigned int flags)
{
    object->SpeechChallengeSucceededStatHandler::~SpeechChallengeSucceededStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d68670

// @f4 0x140d686b0
// `anonymous namespace'::TerminalsHackedToMiscStatHandler::`scalar deleting destructor'
namespace f4m_140d686c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace TerminalHacked {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@TerminalHacked@@@@)
template <>
class BSTEventSink<TerminalHacked::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUTerminalsHackedToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct TerminalsHackedToMiscStatHandler : public BSTEventSink<TerminalHacked::Event> {
public:
    virtual ~TerminalsHackedToMiscStatHandler() {}
};

// src: RTTI (slot 0 of TerminalsHackedToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(TerminalsHackedToMiscStatHandler* object, unsigned int flags)
{
    object->TerminalsHackedToMiscStatHandler::~TerminalsHackedToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d686c0

// @f4 0x140d68700
// `anonymous namespace'::TrespassToMiscStatHandler::`scalar deleting destructor'
namespace f4m_140d68710 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace Trespass {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@Trespass@@@@)
template <>
class BSTEventSink<Trespass::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUTrespassToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct TrespassToMiscStatHandler : public BSTEventSink<Trespass::Event> {
public:
    virtual ~TrespassToMiscStatHandler() {}
};

// src: RTTI (slot 0 of TrespassToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(TrespassToMiscStatHandler* object, unsigned int flags)
{
    object->TrespassToMiscStatHandler::~TrespassToMiscStatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d68710

// @f4 0x140d68780
// `anonymous namespace'::MiscStatIncrementer<AssaultCrime::Event>::ProcessEvent   testrackedevents.cpp:174
namespace f4m_140d68790 {
struct Stats_140d68790;
void MiscStatManager_Increment(Stats_140d68790* stats, uint32_t amount) throw();

struct Incrementer_140d68790
{
    uint64_t pad;
    Stats_140d68790* stats;     // 0x08
    uint8_t amount;             // 0x10
};

int MiscStatIncrementer_ProcessEvent(Incrementer_140d68790* self)
{
    MiscStatManager_Increment(self->stats, self->amount);
    return 0;
}
}   // namespace f4m_140d68790

// @f4 0x140d687a0
// `anonymous namespace'::MiscStatIncrementer<BobbleheadCollected::Event>::ProcessEvent   testrackedevents.cpp:174
namespace f4m_140d687b0 {
struct Object {
    uint64_t field0;
    uint64_t field8;
    uint8_t field10;
};

void MiscStatManager_Increment(uint64_t, uint32_t);

int MiscStatIncrementer_ProcessEvent_2(Object* apObject)
{
    uint32_t value = apObject->field10;
    MiscStatManager_Increment(apObject->field8, value);
    return 0;
}
}   // namespace f4m_140d687b0

// @f4 0x140d687c0
// `anonymous namespace'::MiscStatIncrementer<CorpseEaten::Event>::ProcessEvent   testrackedevents.cpp:174
namespace f4m_140d687d0 {
struct Object {
    uint64_t field0;
    uint64_t field8;
    uint8_t field10;
};

void MiscStatManager_Increment(uint64_t, uint32_t);

int MiscStatIncrementer_ProcessEvent_3(Object* apObject)
{
    uint32_t value = apObject->field10;
    MiscStatManager_Increment(apObject->field8, value);
    return 0;
}
}   // namespace f4m_140d687d0

// @f4 0x140d687e0
// `anonymous namespace'::MiscStatIncrementer<InvestmentMade::Event>::ProcessEvent   testrackedevents.cpp:174
namespace f4m_140d687f0 {
struct Object {
    uint64_t field0;
    uint64_t field8;
    uint8_t field10;
};

void MiscStatManager_Increment(uint64_t, uint32_t);

int MiscStatIncrementer_ProcessEvent_4(Object* apObject)
{
    uint32_t value = apObject->field10;
    MiscStatManager_Increment(apObject->field8, value);
    return 0;
}
}   // namespace f4m_140d687f0

// @f4 0x140d68800
// `anonymous namespace'::MiscStatIncrementer<LocationCleared::Event>::ProcessEvent   testrackedevents.cpp:174
namespace f4m_140d68810 {
struct Object {
    uint64_t field0;
    uint64_t field8;
    uint8_t field10;
};

void MiscStatManager_Increment(uint64_t, uint32_t);

int MiscStatIncrementer_ProcessEvent_5(Object* apObject)
{
    uint32_t value = apObject->field10;
    MiscStatManager_Increment(apObject->field8, value);
    return 0;
}
}   // namespace f4m_140d68810

// @f4 0x140d68820
// `anonymous namespace'::MiscStatIncrementer<LocksPicked::Event>::ProcessEvent   testrackedevents.cpp:174
namespace f4m_140d68830 {
struct Object {
    uint64_t field0;
    uint64_t field8;
    uint8_t field10;
};

void MiscStatManager_Increment(uint64_t, uint32_t);

int MiscStatIncrementer_ProcessEvent_6(Object* apObject)
{
    uint32_t value = apObject->field10;
    MiscStatManager_Increment(apObject->field8, value);
    return 0;
}
}   // namespace f4m_140d68830

// @f4 0x140d68840
// `anonymous namespace'::MiscStatIncrementer<MurderCrime::Event>::ProcessEvent   testrackedevents.cpp:174
namespace f4m_140d68850 {
struct Object {
    uint64_t field0;
    uint64_t field8;
    uint8_t field10;
};

void MiscStatManager_Increment(uint64_t, uint32_t);

int MiscStatIncrementer_ProcessEvent_7(Object* apObject)
{
    uint32_t value = apObject->field10;
    MiscStatManager_Increment(apObject->field8, value);
    return 0;
}
}   // namespace f4m_140d68850

// @f4 0x140d68860
// `anonymous namespace'::MiscStatIncrementer<RicochetHit::Event>::ProcessEvent   testrackedevents.cpp:174
namespace f4m_140d68870 {
struct Object {
    uint64_t field0;
    uint64_t field8;
    uint8_t field10;
};

void MiscStatManager_Increment(uint64_t, uint32_t);

int MiscStatIncrementer_ProcessEvent_8(Object* apObject)
{
    uint32_t value = apObject->field10;
    MiscStatManager_Increment(apObject->field8, value);
    return 0;
}
}   // namespace f4m_140d68870

// @f4 0x140d68880
// `anonymous namespace'::MiscStatIncrementer<SandmanKill::Event>::ProcessEvent   testrackedevents.cpp:174
namespace f4m_140d68890 {
struct Object {
    uint64_t field0;
    uint64_t field8;
    uint8_t field10;
};

void MiscStatManager_Increment(uint64_t, uint32_t);

int MiscStatIncrementer_ProcessEvent_9(Object* apObject)
{
    uint32_t value = apObject->field10;
    MiscStatManager_Increment(apObject->field8, value);
    return 0;
}
}   // namespace f4m_140d68890

// @f4 0x140d688a0
// `anonymous namespace'::ActorItemEquippedToMiscStatHandler::ProcessEvent   testrackedevents.cpp:290
namespace f4m_140d688b0 {
class BSFixedString;

namespace MiscStatManager
{
    // src: PC_PDB_2019 0x1401e1320
    int Increment(const BSFixedString& statName, bool notify);
}

class TESForm;

// Base of all form components.  src: modding community
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

// Keyword interface of a form.  src: modding community
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(TESForm* keyword, void* instanceData) const;
};

// Keyword component of a form.  src: modding community
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    TESForm** keywords;
    uint32_t keywordCount;
};

// Leading part of a consumable item form, up to its keyword component.  src: reasoned name
class ConsumableItemBase
{
public:
    virtual ~ConsumableItemBase();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05A();
    virtual void Unk05B();
    virtual void Unk05C();
    virtual void Unk05D();
    virtual void Unk05E();
    virtual void Unk05F();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06A();
    virtual void Unk06B();
    virtual void Unk06C();
    virtual void Unk06D();
    virtual void Unk06E();
    virtual void Unk06F();
    virtual void Unk070();
    virtual bool IsFood() const;  // src: reasoned name

    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
};

// Consumable item form (AlchemyItem or IngredientItem).  src: reasoned name
class ConsumableItemForm : public ConsumableItemBase, public BGSKeywordForm
{
};

// src: modding community
class BGSDefaultObjectManager
{
public:
    TESForm* objects[400];
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class Actor;

// Event sent when an actor consumes an item.  src: reasoned name
struct ItemConsumedEvent
{
    ConsumableItemForm* item;
    Actor* actor;
};

extern Actor* TESObjectREFR_pPlayerRefr;
extern TESForm* DAT_1459dcb78;
extern ConsumableItemForm* DAT_1459dcc20;
extern ConsumableItemForm* DAT_1459dcc58;
extern BSFixedString TESTrackedEvents_strFoodEaten;
extern BSFixedString TESTrackedEvents_strStimpaksTaken;
extern BSFixedString TESTrackedEvents_strRadXTaken;
extern BSFixedString TESTrackedEvents_strRadAwayTaken;
extern BSFixedString TESTrackedEvents_strChemsTaken;

// Counts consumed items in the player's statistics.  src: reasoned name
class ItemConsumedStatSink
{
public:
    int ActorItemEquippedToMiscStatHandler_ProcessEvent(const ItemConsumedEvent& event, void* source);
};

int ItemConsumedStatSink::ActorItemEquippedToMiscStatHandler_ProcessEvent(const ItemConsumedEvent& event, void* source)
{
    ConsumableItemForm* item = event.item;
    if (item && event.actor && event.actor == TESObjectREFR_pPlayerRefr) {
        if (item->formType == 0x30) {
            TESForm* firstKeyword = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().objects[392];
            if (item->HasKeyword(firstKeyword, 0)) {
                MiscStatManager::Increment(TESTrackedEvents_strFoodEaten, true);
            } else {
                TESForm* secondKeyword = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().objects[390];
                if (item->HasKeyword(secondKeyword, 0)) {
                    MiscStatManager::Increment(TESTrackedEvents_strChemsTaken, true);
                }
            }
            if (item->HasKeyword(DAT_1459dcb78, 0)) {
                MiscStatManager::Increment(TESTrackedEvents_strStimpaksTaken, true);
            } else if (item == DAT_1459dcc20) {
                MiscStatManager::Increment(TESTrackedEvents_strRadAwayTaken, true);
            } else if (item == DAT_1459dcc58) {
                MiscStatManager::Increment(TESTrackedEvents_strRadXTaken, true);
            }
        } else if (item->formType == 0x21 && item->IsFood()) {
            MiscStatManager::Increment(TESTrackedEvents_strFoodEaten, true);
        }
    }
    return 0;
}
}   // namespace f4m_140d688b0

// @f4 0x140d689d0
// `anonymous namespace'::ActorKillToMiscStatHandler::ProcessEvent   testrackedevents.cpp:212
namespace f4m_140d689e0 {
// src: PC_PDB_2019 0x140d689e0 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_1458d05b8;
extern uint64_t TESObjectREFR_pPlayerRefr;
extern uint64_t DAT_1459db348;
extern uint64_t DAT_1459db380;
extern uint64_t pPlayer;
extern uint8_t TESTrackedEvents_strCreaturesKilled[];
extern uint8_t TESTrackedEvents_strCreaturesKilledDLC03[];
extern uint8_t TESTrackedEvents_strLegendaryEnemiesKilled[];
extern uint8_t TESTrackedEvents_strCreaturesKilledNukaWorld[];
bool MagicTarget_IsSpellTarget(uint8_t*, uint8_t*);
bool ActorUtils_IsLegendaryNPC(uint8_t*);
int32_t MiscStatManager_Increment(uint8_t*, bool);
void BGSKeywordForm_ForEachKeyword(uint64_t, uint64_t);

uint32_t ActorKillToMiscStatHandler_ProcessEvent(uint64_t a0, uint8_t* a1)
{
    uint64_t v0;
    uint32_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint32_t v6;
    uint64_t v7;
    uint64_t v8;
    uint64_t v9;
    uint64_t v10;
    uint64_t v11;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    uint64_t t5;
    uint64_t t6;
    uint64_t r7;
    int32_t r8;
    uint64_t t9;
    uint64_t t10;
    uint64_t r11;
    uint8_t* t12;
    uint64_t t13;
    uint64_t t14;
    bool r15;
    int32_t r16;
    uint64_t t17;
    bool r18;
    int32_t r19;
    t0 = *(uint64_t*)(a1 + 0x8);
    if ((t0 != (uint64_t)0)) {
        t1 = *(uint64_t*)(a1);
        if ((t1 != (uint64_t)0)) {
            if ((t1 == TESObjectREFR_pPlayerRefr)) {
                t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x418);
                if ((t2 != (uint64_t)0)) {
                    *(uint8_t*)((uint8_t*)(uint8_t*)a0 + 0x8) = (uint8_t)0x0;
                    BGSKeywordForm_ForEachKeyword((t2 + (uint64_t)0x78), a0);
                    if ((*(uint8_t*)((uint8_t*)(uint8_t*)a0 + 0x8) == (uint8_t)0x0)) {
                        MiscStatManager_Increment(TESTrackedEvents_strCreaturesKilled, true);
                    }
                    t3 = *(uint64_t*)(a1 + 0x8);
                    t4 = DAT_1459db348;
                    t5 = DAT_1459db380;
                    t6 = *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x50);
                    r7 = ((uint64_t (*)(uint64_t, uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t6 + 0x8))((t3 + (uint64_t)0x50), t4, 0);
                    if (((uint8_t)r7 != (uint8_t)0x0)) {
                        r8 = MiscStatManager_Increment(TESTrackedEvents_strCreaturesKilledDLC03, true);
                        v0 = (uint64_t)r8;
                    } else {
                        v0 = (uint64_t)0;
                    }
                    t9 = *(uint64_t*)(a1 + 0x8);
                    t10 = *(uint64_t*)((uint8_t*)(uint8_t*)t9 + 0x50);
                    r11 = ((uint64_t (*)(uint64_t, uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t10 + 0x8))((t9 + (uint64_t)0x50), t5, 0);
                    t12 = *(uint8_t**)((uint8_t*)(uint8_t*)t10 + 0x8);
                    if (((uint8_t)r11 != (uint8_t)0x0)) {
                        t13 = DAT_1458d05b8;
                        if ((t13 != (uint64_t)0)) {
                            t14 = pPlayer;
                            r15 = MagicTarget_IsSpellTarget((uint8_t*)(t14 + (uint64_t)0x110), (uint8_t*)t13);
                            if (((uint8_t)r15 != (uint8_t)0x0)) {
                                r16 = MiscStatManager_Increment(TESTrackedEvents_strCreaturesKilledNukaWorld, true);
                                v1 = (uint32_t)r16;
                            } else {
                                v1 = 0;
                            }
                            v2 = (uint64_t)v1;
                        } else {
                            v2 = r11;
                        }
                        v3 = v2;
                    } else {
                        v3 = (uint64_t)0;
                    }
                    v4 = v3;
                    v5 = t5;
                } else {
                    v4 = t1;
                    v5 = a0;
                }
                t17 = *(uint64_t*)(a1 + 0x8);
                r18 = ActorUtils_IsLegendaryNPC((uint8_t*)t17);
                if (((uint8_t)r18 != (uint8_t)0x0)) {
                    r19 = MiscStatManager_Increment(TESTrackedEvents_strLegendaryEnemiesKilled, true);
                    v6 = (uint32_t)r19;
                } else {
                    v6 = 0;
                }
                v7 = (uint64_t)v6;
                v8 = v5;
            } else {
                v7 = t1;
                v8 = a0;
            }
            v9 = v7;
            v10 = v8;
        } else {
            v9 = (uint64_t)0;
            v10 = a0;
        }
        v11 = v10;
    } else {
        v11 = a0;
    }
    return 0;
}
}   // namespace f4m_140d689e0

// @f4 0x140d68ae0
// `anonymous namespace'::BookReadToMiscStatHandler::ProcessEvent   testrackedevents.cpp:363
namespace f4m_140d68af0 {
extern "C" unsigned char TESTrackedEvents_strSkillBooksRead[];
extern "C" unsigned __int64 DAT_1459d7430;

// src: PDB 1.10.155  MiscStatManager::Increment
void MiscStatManager_Increment(__int64, char);

// Keyword interface of a TESForm; HasKeyword is virtual slot 1.
struct IKeywordFormBase  // src: PDB 1.10.155
{
    virtual void firstSlot();
    virtual bool HasKeyword(const void* keyword, const void* extra);
};

// The book shown to the player; its keyword interface lives at 0x148.
struct BookObject  // src: PDB 1.10.155
{
    char reserved[0x148];
    IKeywordFormBase keywordFormBase;
};

// BooksRead event: the book the player read.
struct BooksReadEvent  // src: PDB 1.10.155
{
    BookObject* pBook;
};

// src: PDB 1.10.155  `anonymous namespace'::BookReadToMiscStatHandler::ProcessEvent
__int64 BookReadToMiscStatHandler_ProcessEvent(void* self, const BooksReadEvent* arEvt, void* source)
{
    BookObject* book = arEvt->pBook;
    if (book != nullptr)
    {
        const void* keyword = (const void*)DAT_1459d7430;
        if (book->keywordFormBase.HasKeyword(keyword, nullptr))
            MiscStatManager_Increment((__int64)TESTrackedEvents_strSkillBooksRead, 1);
    }
    return 0;
}
}   // namespace f4m_140d68af0

// @f4 0x140d68bf0
// `anonymous namespace'::CriticalHitToMiscStatHandler::ProcessEvent   testrackedevents.cpp:585
namespace f4m_140d68c00 {
extern "C" void MiscStatManager_Increment(void* self, bool flag);
extern "C" char TESTrackedEvents_strCriticalStrikes;
extern "C" char TESTrackedEvents_strSneakAttacks;
extern "C" char TESTrackedEvents_strBackstabs;

struct Cls_140d68c00 {
    void* unk00;
    uint8_t* unk08;
    uint8_t unk10;
};

extern "C" int CriticalHitToMiscStatHandler_ProcessEvent(Cls_140d68c00* self, Cls_140d68c00* other)
{
    MiscStatManager_Increment(&TESTrackedEvents_strCriticalStrikes, true);
    if (other->unk10 != 0) {
        MiscStatManager_Increment(&TESTrackedEvents_strSneakAttacks, true);
        if (other->unk00 != nullptr && other->unk08 != nullptr) {
            uint32_t eax = static_cast<uint32_t>(static_cast<signed char>(other->unk08[0x2cf]));
            if (eax <= 4 || eax == 8) {
                ++eax;
                if (eax <= 7) {
                    MiscStatManager_Increment(&TESTrackedEvents_strBackstabs, true);
                }
            }
        }
    }
    return 0;
}
}   // namespace f4m_140d68c00

// @f4 0x140d68c60
// `anonymous namespace'::DaysPassedToMiscStatHandler::ProcessEvent   testrackedevents.cpp:568
namespace f4m_140d68c70 {
uint64_t MiscStatManager_ModVal(uint64_t, uint32_t, uint8_t);
uint64_t PlayerCharacter_GetDifficultyLevel(uint64_t);

extern unsigned char TESTrackedEvents_strDaysPassed[];
extern uint64_t pPlayer;
extern unsigned char TESTrackedEvents_strDaysSurvived[];

uint32_t DaysPassedToMiscStatHandler_ProcessEvent(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    MiscStatManager_ModVal(reinterpret_cast<uintptr_t>(TESTrackedEvents_strDaysPassed), value1, 1);
    const uint64_t value3 = pPlayer;
    const uint64_t callResult2 = PlayerCharacter_GetDifficultyLevel(value3);
    if (static_cast<uint32_t>(callResult2) != 6) {
        return 0;
    }
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2);
    MiscStatManager_ModVal(reinterpret_cast<uintptr_t>(TESTrackedEvents_strDaysSurvived), value5, 1);
    return 0;
}
}   // namespace f4m_140d68c70

// @f4 0x140d68cb0
// `anonymous namespace'::DisarmedToMiscStatHandler::ProcessEvent   testrackedevents.cpp:606
namespace f4m_140d68cc0 {
class Actor;
extern Actor* TESObjectREFR_pPlayerRefr;

struct MiscStat;
extern MiscStat TESTrackedEvents_strWeaponsDisarmed;
void MiscStatManager_Increment(MiscStat* stat, bool increment);

struct DisarmedEvent {
    Actor* actor;
};

// Counts "disarmed" misc stat events for the player.  src: RTTI
class DisarmedToMiscStatHandler {
public:
    uint32_t DisarmedToMiscStatHandler_ProcessEvent(const DisarmedEvent* event);
};

// Bumps the misc stat when the player was the one disarmed; always continues.
uint32_t DisarmedToMiscStatHandler::DisarmedToMiscStatHandler_ProcessEvent(const DisarmedEvent* event) {
    if (event->actor && event->actor == TESObjectREFR_pPlayerRefr) {
        MiscStatManager_Increment(&TESTrackedEvents_strWeaponsDisarmed, true);
    }
    return 0;
}
}   // namespace f4m_140d68cc0

// @f4 0x140d68ce0
// `anonymous namespace'::FatmanDeathsToMiscStatHandler::ProcessEvent   testrackedevents.cpp:536
namespace f4m_140d68cf0 {
extern "C" void MiscStatManager_Increment(void* self, uint8_t flag);
extern "C" void* TESObjectREFR_pPlayerRefr;
extern "C" void* TESTrackedEvents_strFatmanDeaths;

extern "C" int32_t FatmanDeathsToMiscStatHandler_ProcessEvent(void* self, void* obj)
{
    void* p = *reinterpret_cast<void**>(obj);
    if (p != nullptr && p == TESObjectREFR_pPlayerRefr) {
        MiscStatManager_Increment(&TESTrackedEvents_strFatmanDeaths, 1);
    }
    return 0;
}
}   // namespace f4m_140d68cf0

// @f4 0x140d68d10
// `anonymous namespace'::FusionCoreConsumedToMiscStatHandler::ProcessEvent   testrackedevents.cpp:323
namespace f4m_140d68d20 {
struct ResourceRegistration;
extern ResourceRegistration TESTrackedEvents_strFusionCoresConsumed;

int32_t MiscStatManager_Increment(ResourceRegistration* registration, bool notify);

int32_t FusionCoreConsumedToMiscStatHandler_ProcessEvent()
{
    MiscStatManager_Increment(&TESTrackedEvents_strFusionCoresConsumed, true);
    return 0;
}
}   // namespace f4m_140d68d20

// @f4 0x140d68d30
// `anonymous namespace'::FusionCoreEjectedToMiscStatHandler::ProcessEvent   testrackedevents.cpp:336
namespace f4m_140d68d40 {
extern unsigned char TESTrackedEvents_strCoresEjected[];
void MiscStatManager_Increment(void*, unsigned char);

int FusionCoreEjectedToMiscStatHandler_ProcessEvent()
{
    MiscStatManager_Increment(TESTrackedEvents_strCoresEjected, 1);
    return 0;
}
}   // namespace f4m_140d68d40

// @f4 0x140d68d50
// `anonymous namespace'::HarvestToMiscStatHandler::ProcessEvent   testrackedevents.cpp:194
namespace f4m_140d68d60 {
extern "C" void* TESObjectREFR_pPlayerRefr;
extern "C" void* TESTrackedEvents_strPlantsHarvested;
extern "C" void MiscStatManager_Increment(void* self, uint8_t flag);

extern "C" int32_t HarvestToMiscStatHandler_ProcessEvent(void* self, uint8_t* obj)
{
    void* p = *reinterpret_cast<void**>(obj + 0x10);
    if (p != nullptr && p == TESObjectREFR_pPlayerRefr && *reinterpret_cast<void**>(obj) != nullptr) {
        MiscStatManager_Increment(&TESTrackedEvents_strPlantsHarvested, 1);
    }
    return 0;
}
}   // namespace f4m_140d68d60

// @f4 0x140d68d90
// `anonymous namespace'::HoursPassedToMiscStatHandler::ProcessEvent   testrackedevents.cpp:552
namespace f4m_140d68da0 {
struct MiscStat
{
    void* data;
};

extern MiscStat TESTrackedEvents_strHoursSlept;
extern MiscStat TESTrackedEvents_strHoursWaiting;

void MiscStatManager_Increment(MiscStat* stat, bool increment);

struct HoursPassedEvent
{
    bool sleeping;
};

// Adds the passed hours to the sleeping or waiting statistic.
struct HoursPassedHandler
{
    int HoursPassedToMiscStatHandler_ProcessEvent(const HoursPassedEvent* event, void* source);
};

int HoursPassedHandler::HoursPassedToMiscStatHandler_ProcessEvent(const HoursPassedEvent* event, void* source)
{
    if (event->sleeping)
        MiscStatManager_Increment(&TESTrackedEvents_strHoursSlept, true);
    else
        MiscStatManager_Increment(&TESTrackedEvents_strHoursWaiting, true);
    return 0;
}
}   // namespace f4m_140d68da0

// @f4 0x140d68dc0
// `anonymous namespace'::InventoryKillStatHandler::ProcessEvent   testrackedevents.cpp:450
namespace f4m_140d68dd0 {
struct EventSink;
struct EventSource;
struct EventHandler;

struct SourceEvent
{
    void* payload;
    EventSource* source;
};

extern EventSource* pPlayer;
extern EventHandler TESTrackedEvents_strPantsExploded;

void MiscStatManager_ModVal(EventHandler* handler, uint32_t event, bool active);

uint32_t InventoryKillStatHandler_ProcessEvent(EventSink*, const SourceEvent& event)
{
    if (event.source == pPlayer)
        MiscStatManager_ModVal(&TESTrackedEvents_strPantsExploded, 1, true);
    return 0;
}
}   // namespace f4m_140d68dd0

// @f4 0x140d68df0
// `anonymous namespace'::InventoryToMiscStatHandler::ProcessEvent   testrackedevents.cpp:408
namespace f4m_140d68e00 {
struct PlayerRef {
    uint8_t unk00[0x14];
    uint32_t formID;
};

struct CombatSingleton {
    uint8_t unk00[0x38];
    void* combatTarget;
};

struct DamageEvent {
    uint32_t targetID;
    uint32_t source;
    int32_t before;
    int32_t after;
};

extern void* DAT_1458d4980;
extern PlayerRef* pPlayer;
extern uint8_t TESTrackedEvents_strCapsFound[];
void* BGSInventoryInterface_GetObjectA(void* lookup, const uint32_t* source);
CombatSingleton* BSTSingletonImplicit_QInstance();
class DamageSink;
void InventoryToMiscStatHandler_UpdateMaxGold(DamageSink* sink);
void MiscStatManager_ModVal(void* counter, int32_t amount, bool notify);

// Handles damage the player took from the current combat target: notifies and records the amount lost.
uint32_t InventoryToMiscStatHandler_ProcessEvent(DamageSink* sink, const DamageEvent* event) {
    void* source = BGSInventoryInterface_GetObjectA(DAT_1458d4980, &event->source);
    if (event->targetID == pPlayer->formID && source && source == BSTSingletonImplicit_QInstance()->combatTarget) {
        InventoryToMiscStatHandler_UpdateMaxGold(sink);
        if (event->before > event->after) {
            MiscStatManager_ModVal(TESTrackedEvents_strCapsFound, event->before - event->after, true);
        }
    }
    return 0;
}
}   // namespace f4m_140d68e00

// @f4 0x140d68e70
// `anonymous namespace'::ItemCraftedToMiscStatHandler::ProcessEvent   testrackedevents.cpp:678
namespace f4m_140d68e80 {
extern "C" unsigned char TESTrackedEvents_strWeaponsImproved[];
extern "C" unsigned char TESTrackedEvents_strArmorImproved[];
extern "C" unsigned char TESTrackedEvents_strChemsCrafted[];
extern "C" unsigned char TESTrackedEvents_strFoodCooked[];
extern "C" unsigned char TESTrackedEvents_strRobotsImproved[];
extern "C" unsigned char TESTrackedEvents_strItemsCraftedDLC03[];
extern "C" unsigned char TESTrackedEvents_strNukaColaFlavorsCreated[];
extern "C" unsigned __int64 DAT_1458e2ef0;
extern "C" unsigned __int64 DAT_1458e2f28;
extern "C" unsigned __int64 DAT_1458e3448;
extern "C" unsigned __int64 DAT_1458e3480;

// src: PDB 1.10.155  MiscStatManager::Increment
void MiscStatManager_Increment(const void* statName, bool increment);
// src: PDB 1.10.155  BGSKeywordForm::GetFormAsKeywordForm
void* BGSKeywordForm_GetFormAsKeywordForm(void* form);

// Keyword interface of a TESForm; HasKeyword is virtual slot 1 (index 1, offset 8).
// src: PDB 1.10.155
struct IKeywordFormBase
{
    virtual void firstSlot();
    virtual bool HasKeyword(const void* keyword, const void* extra);
};

// The workbench (TESFurniture) has its keyword form base at offset 0xD8.
// src: PDB 1.10.155
struct TESFurniture
{
    char reserved[0xD8];
    IKeywordFormBase keywordFormBase;
    char reserved2[0x98];
    signed char cType; // WBData.cType at offset 0x178
};

// BGSConstructibleObject recipe with created item at offset 0x60.
// src: PDB 1.10.155
struct BGSConstructibleObject
{
    char reserved[0x60];
    void* pCreatedItem;
};

// BGSKeywordForm has its keyword form base at offset 0x08.
// src: PDB 1.10.155
struct BGSKeywordForm
{
    char reserved[0x08];
    IKeywordFormBase keywordFormBase;
};

// ItemCrafted event data.
// src: PDB 1.10.155
struct ItemCraftedEvent
{
    TESFurniture* pWorkbench;
    BGSConstructibleObject* pRecipe;
};

// src: PDB 1.10.155  `anonymous namespace'::ItemCraftedToMiscStatHandler::ProcessEvent
__int64 ItemCraftedToMiscStatHandler_ProcessEvent(void* self, const ItemCraftedEvent* arEvt, void* source)
{
    TESFurniture* pWorkbench = arEvt->pWorkbench;
    if (pWorkbench != nullptr)
    {
        const void* statName;
        int cType = pWorkbench->cType;
        switch (cType)
        {
        case 2:
            statName = TESTrackedEvents_strWeaponsImproved; // strWeaponsImproved
            goto LABEL_13;
        case 5:
            // WorkbenchCookingKeyword
            if (pWorkbench->keywordFormBase.HasKeyword((const void*)DAT_1458e3448, nullptr))
            {
                statName = TESTrackedEvents_strFoodCooked; // strFoodCooked
                goto LABEL_13;
            }
            // WorkbenchChemlabKeyword
            if (arEvt->pWorkbench->keywordFormBase.HasKeyword((const void*)DAT_1458e3480, nullptr))
            {
                statName = TESTrackedEvents_strChemsCrafted; // strChemsCrafted
                goto LABEL_13;
            }
            break;
        case 7:
            statName = TESTrackedEvents_strArmorImproved; // strArmorImproved
            goto LABEL_13;
        case 9:
            statName = TESTrackedEvents_strRobotsImproved; // strRobotsImproved
            goto LABEL_13;
        default:
            break;
        LABEL_13:
            MiscStatManager_Increment(statName, true);
            break;
        }
    }

    BGSConstructibleObject* pRecipe = arEvt->pRecipe;
    if (pRecipe != nullptr)
    {
        void* pCreatedItem = pRecipe->pCreatedItem;
        if (pCreatedItem != nullptr)
        {
            BGSKeywordForm* formAsKeywordForm = reinterpret_cast<BGSKeywordForm*>(BGSKeywordForm_GetFormAsKeywordForm(pCreatedItem));
            if (formAsKeywordForm != nullptr)
            {
                // CraftedItemDLC03
                const void* keyword = (const void*)DAT_1458e2ef0;
                if (formAsKeywordForm->keywordFormBase.HasKeyword(keyword, nullptr))
                {
                    MiscStatManager_Increment(TESTrackedEvents_strItemsCraftedDLC03, true); // strItemsCraftedDLC03
                    return 0;
                }

                // NukaColaRecipe
                keyword = (const void*)DAT_1458e2f28;
                if (formAsKeywordForm->keywordFormBase.HasKeyword(keyword, nullptr))
                {
                    MiscStatManager_Increment(TESTrackedEvents_strNukaColaFlavorsCreated, true); // strNukaColaFlavorsCreated
                }
            }
        }
    }

    return 0;
}
}   // namespace f4m_140d68e80

// @f4 0x140d68f90
// `anonymous namespace'::ItemPlacedToMiscStatHandler::ProcessEvent   testrackedevents.cpp:746
namespace f4m_140d68fa0 {
extern unsigned char TESTrackedEvents_strObjectsBuilt[];
void MiscStatManager_Increment(void*, unsigned char);

int ItemPlacedToMiscStatHandler_ProcessEvent()
{
    MiscStatManager_Increment(TESTrackedEvents_strObjectsBuilt, 1);
    return 0;
}
}   // namespace f4m_140d68fa0

// @f4 0x140d68fb0
// `anonymous namespace'::ItemScrappedToMiscStatHandler::ProcessEvent   testrackedevents.cpp:733
namespace f4m_140d68fc0 {
extern unsigned char TESTrackedEvents_strItemsScrapped[];
void MiscStatManager_Increment(void*, unsigned char);

int ItemScrappedToMiscStatHandler_ProcessEvent()
{
    MiscStatManager_Increment(TESTrackedEvents_strItemsScrapped, 1);
    return 0;
}
}   // namespace f4m_140d68fc0

// @f4 0x140d68fd0
// `anonymous namespace'::ItemsPickpocketedToMiscStatHandler::ProcessEvent   testrackedevents.cpp:633
namespace f4m_140d68fe0 {
uint64_t MiscStatManager_Increment(uint64_t, uint8_t);

extern uint64_t TESObjectREFR_pPlayerRefr;
extern unsigned char TESTrackedEvents_strItemsStolen[];
extern unsigned char TESTrackedEvents_strPocketsPicked[];

uint32_t ItemsPickpocketedToMiscStatHandler_ProcessEvent(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    if (!(value41 == 0)) {
        const uint64_t value111 = *reinterpret_cast<const uint64_t*>(arg2);
        if (!(value111 == 0)) {
            const uint64_t value191 = TESObjectREFR_pPlayerRefr;
            if (!(value111 != value191)) {
                const uint8_t value281 = *reinterpret_cast<const uint8_t*>(arg2 + 0x10);
                if (!(value281 == 0)) {
                    MiscStatManager_Increment(reinterpret_cast<uintptr_t>(TESTrackedEvents_strPocketsPicked), 1);
                }
                MiscStatManager_Increment(reinterpret_cast<uintptr_t>(TESTrackedEvents_strItemsStolen), 1);
            }
        }
    }
    return 0;
}
}   // namespace f4m_140d68fe0

// @f4 0x140d69020
// `anonymous namespace'::ItemsStolenToMiscStatHandler::ProcessEvent   testrackedevents.cpp:665
namespace f4m_140d69030 {
// Event sink: forwards the event's 32-bit ID to the manager at TESTrackedEvents_strItemsStolen (with the flag set) and keeps the event
// going (returns 0, continue).

struct Manager1458df3e0
{
	void MiscStatManager_ModVal(uint32_t a_id, bool a_flag);
};

extern Manager1458df3e0 TESTrackedEvents_strItemsStolen;

struct IdEvent
{
	uint32_t id;  // 00
};

struct EventSink140d69030
{
	uint32_t ItemsStolenToMiscStatHandler_ProcessEvent(const IdEvent& a_event, void* a_source);
};

uint32_t EventSink140d69030::ItemsStolenToMiscStatHandler_ProcessEvent(const IdEvent& a_event, void* a_source)
{
	TESTrackedEvents_strItemsStolen.MiscStatManager_ModVal(a_event.id, true);
	return 0;
}
}   // namespace f4m_140d69030

// @f4 0x140d69040
// `anonymous namespace'::JunkItemFoundStatHandler::ProcessEvent   testrackedevents.cpp:438
namespace f4m_140d69050 {
uint64_t MiscStatManager_ModVal(uint64_t, uint32_t, uint8_t);

extern unsigned char TESTrackedEvents_strJunkCollected[];

uint32_t JunkItemFoundStatHandler_ProcessEvent(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    MiscStatManager_ModVal(reinterpret_cast<uintptr_t>(TESTrackedEvents_strJunkCollected), value1, 1);
    return 0;
}
}   // namespace f4m_140d69050

// @f4 0x140d69060
// `anonymous namespace'::LevelIncreaseToMiscStatHandler::ProcessEvent   testrackedevents.cpp:785
namespace f4m_140d69070 {
extern unsigned char TESTrackedEvents_strSurvivalLevelUps[];
extern void* pPlayer;

void MiscStatManager_Increment(void*, bool);
uint32_t PlayerCharacter_GetDifficultyLevel(void*);

int LevelIncreaseToMiscStatHandler_ProcessEvent()
{
    if (PlayerCharacter_GetDifficultyLevel(pPlayer) == 6) {
        MiscStatManager_Increment(TESTrackedEvents_strSurvivalLevelUps, true);
    }
    return 0;
}
}   // namespace f4m_140d69070

// @f4 0x140d69090
// `anonymous namespace'::LocationDiscoveryMiscStatHandler::ProcessEvent   testrackedevents.cpp:798
namespace f4m_140d690a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0xb8];
    void* mb8; // +0xb8
};

struct Object2
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
    uint8_t pad41[0x87];
    void* mc8; // +0xc8
};

struct Object3
{
    uint8_t pad0[0x14];
    unsigned char m14; // +0x14
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern unsigned char TESTrackedEvents_strLocationsDiscovered[];
extern unsigned char TESTrackedEvents_strLocationsDiscoveredDLC03[];
extern void* DAT_1459d97c0;
void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
void* MiscStatManager_Increment(void*, unsigned char);

int LocationDiscoveryMiscStatHandler_ProcessEvent(void* apArg1, Object3* apArg2)
{
    Object* tmp;
    tmp = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(apArg2, &tmp);
    Object2* value2;
    if (tmp != 0)
    {
        value2 = (Object2*)tmp->mb8;
    }
    else
    {
        value2 = 0;
    }
    void* value3 = 0;
    if (value2 != 0 && (value2->m40 & 1) == 0)
    {
        value3 = value2->mc8;
    }
    Object4* value8 = (Object4*)tmp;
    if (apArg2->m14 != 0)
    {
        void* value6 = tmp;
        if (value3 != 0 && (void*)value3 == (void*)DAT_1459d97c0)
        {
            void* value4 = tmp;
            MiscStatManager_Increment(TESTrackedEvents_strLocationsDiscoveredDLC03, 1);
            value6 = value4;
        }
        MiscStatManager_Increment(TESTrackedEvents_strLocationsDiscovered, 1);
        value8 = (Object4*)value6;
    }
    if (value8 != 0)
    {
        Object5* sub = (Object5*)&value8->m20;
        long result4 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result4 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
    }
    return 0;
}
}   // namespace f4m_140d690a0

// @f4 0x140d69140
// `anonymous namespace'::MineDisarmedToMiscStatHandler::ProcessEvent   testrackedevents.cpp:759
namespace f4m_140d69150 {
extern unsigned char TESTrackedEvents_strMinesDisarmed[];
void MiscStatManager_Increment(void*, unsigned char);

int MineDisarmedToMiscStatHandler_ProcessEvent()
{
    MiscStatManager_Increment(TESTrackedEvents_strMinesDisarmed, 1);
    return 0;
}
}   // namespace f4m_140d69150

// @f4 0x140d69160
// `anonymous namespace'::MysteriousStrangerToMiscStatHandler::ProcessEvent   testrackedevents.cpp:772
namespace f4m_140d69170 {
struct MiscStat;
struct MysteriousStrangerEvent;
struct MysteriousStrangerEventSource;
struct MysteriousStrangerToMiscStatHandler;

extern MiscStat TESTrackedEvents_strMysteriousStrangerVisits;
void MiscStatManager_Increment(MiscStat* stat, uint8_t increment);

enum EventResult
{
    ContinueEvent = 0
};

EventResult MysteriousStrangerToMiscStatHandler_ProcessEvent(MysteriousStrangerToMiscStatHandler* handler,
                         const MysteriousStrangerEvent& event,
                         MysteriousStrangerEventSource* source)
{
    MiscStatManager_Increment(&TESTrackedEvents_strMysteriousStrangerVisits, 1);
    return ContinueEvent;
}
}   // namespace f4m_140d69170

// @f4 0x140d69180
// `anonymous namespace'::ObjectiveStateToMiscStatHandler::ProcessEvent   testrackedevents.cpp:504
namespace f4m_140d69190 {
// The subject the objective refers to.  src: reasoned name
struct QuestSubject {
    char pad00[0x08];
    void* form;     // +0x08
    char pad10[0x10];
    uint8_t flags;  // +0x20
};

// The form behind the subject.  src: reasoned name
struct SubjectForm {
    char pad00[0xf7];
    uint8_t type;   // +0xf7
};

// One objective state change.  src: reasoned name
struct ObjectiveEvent {
    uint32_t state;     // +0x00
    uint32_t newState;  // +0x04
    QuestSubject* who;  // +0x08
};

extern "C" char TESTrackedEvents_strMiscObjectivesCompleted[];
void MiscStatManager_Increment(void* name, bool flag);

// Reports an objective state change as a miscellaneous statistic event.  src: reasoned name
int ObjectiveStateToMiscStatHandler_ProcessEvent(void* self, ObjectiveEvent* ev)
{
    QuestSubject* who = ev->who;
    if ((who->flags & 2) > 0)
        return 0;
    if (ev->state == ev->newState)
        return 0;
    if (ev->newState != 3)
        return 0;
    if (((SubjectForm*)who->form)->type != 6)
        return 0;

    MiscStatManager_Increment(TESTrackedEvents_strMiscObjectivesCompleted, true);
    return 0;
}
}   // namespace f4m_140d69190

// @f4 0x140d691c0
// `anonymous namespace'::PlayerAddictedToMiscStatHandler::ProcessEvent   testrackedevents.cpp:349
namespace f4m_140d691d0 {
extern "C" void* TESTrackedEvents_strTimesAddicted;
extern "C" void MiscStatManager_Increment(void* self, uint8_t flag);

extern "C" int32_t PlayerAddictedToMiscStatHandler_ProcessEvent(void* self, void* obj)
{
    if (*reinterpret_cast<void**>(obj) != nullptr) {
        MiscStatManager_Increment(&TESTrackedEvents_strTimesAddicted, 1);
    }
    return 0;
}
}   // namespace f4m_140d691d0

// @f4 0x140d691e0
// `anonymous namespace'::QuestStatusToMiscStatHandler::ProcessEvent   testrackedevents.cpp:466
namespace f4m_140d691f0 {
// A counted string; src: RTTI (BSFixedString).
class BSFixedString {
public:
    ~BSFixedString();

private:
    const char* data;
};

// src: RTTI (QuestStatusToMiscStatHandler)

struct QuestRecord {
    char pad[0xf7];
    uint8_t status;
};

struct HandlerArg {
    uint32_t flags;
    char pad04[4];
    QuestRecord* record;
};

class QuestStatusToMiscStatHandler {
public:
    int QuestStatusToMiscStatHandler_ProcessEvent(HandlerArg* arg);
};

extern "C" {
void BSFixedString_ctor(BSFixedString* self);
void BSFixedString_op_assign(BSFixedString* self, const BSFixedString& source);
int BSFixedString_QLength(const BSFixedString* name);
void MiscStatManager_Increment(const BSFixedString* name, bool enabled);

extern BSFixedString TESTrackedEvents_strQuestsCompleted;
extern BSFixedString TESTrackedEvents_strMainQuestsCompleted;
extern BSFixedString TESTrackedEvents_strSideQuestsCompleted;
extern BSFixedString TESTrackedEvents_strBoSQuestsCompleted;
extern BSFixedString TESTrackedEvents_strInstQuestsCompleted;
extern BSFixedString TESTrackedEvents_strMMQuestsCompleted;
extern BSFixedString TESTrackedEvents_strRRQuestsCompleted;
extern BSFixedString TESTrackedEvents_strDLC01QuestsCompleted;
}

int QuestStatusToMiscStatHandler::QuestStatusToMiscStatHandler_ProcessEvent(HandlerArg* arg)
{
    BSFixedString name;
    BSFixedString_ctor(&name);

    switch (arg->record->status) {
    case 2:
        BSFixedString_op_assign(&name, TESTrackedEvents_strBoSQuestsCompleted);
        break;
    case 3:
        BSFixedString_op_assign(&name, TESTrackedEvents_strInstQuestsCompleted);
        break;
    case 4:
        BSFixedString_op_assign(&name, TESTrackedEvents_strMMQuestsCompleted);
        break;
    case 5:
        BSFixedString_op_assign(&name, TESTrackedEvents_strRRQuestsCompleted);
        break;
    case 1:
        BSFixedString_op_assign(&name, TESTrackedEvents_strMainQuestsCompleted);
        break;
    case 7:
        BSFixedString_op_assign(&name, TESTrackedEvents_strSideQuestsCompleted);
        break;
    case 8:
        BSFixedString_op_assign(&name, TESTrackedEvents_strDLC01QuestsCompleted);
        break;
    }

    if (arg->record->status != 6 && arg->flags == 0) {
        if (BSFixedString_QLength(&name))
            MiscStatManager_Increment(&name, true);
        MiscStatManager_Increment(&TESTrackedEvents_strQuestsCompleted, true);
    }
    return 0;
}
}   // namespace f4m_140d691f0

// @f4 0x140d692d0
// `anonymous namespace'::SpeechChallengeSucceededStatHandler::ProcessEvent   testrackedevents.cpp:620
namespace f4m_140d692e0 {
extern unsigned char TESTrackedEvents_strSpeechSuccesses[];
void MiscStatManager_Increment(void*, unsigned char);

int SpeechChallengeSucceededStatHandler_ProcessEvent()
{
    MiscStatManager_Increment(TESTrackedEvents_strSpeechSuccesses, 1);
    return 0;
}
}   // namespace f4m_140d692e0

// @f4 0x140d692f0
// `anonymous namespace'::TerminalsHackedToMiscStatHandler::ProcessEvent   testrackedevents.cpp:652
namespace f4m_140d69300 {
extern unsigned char TESTrackedEvents_strComputersHacked[];
void MiscStatManager_Increment(void*, unsigned char);

int TerminalsHackedToMiscStatHandler_ProcessEvent()
{
    MiscStatManager_Increment(TESTrackedEvents_strComputersHacked, 1);
    return 0;
}
}   // namespace f4m_140d69300

// @f4 0x140d69310
// `anonymous namespace'::TrespassToMiscStatHandler::ProcessEvent   testrackedevents.cpp:520
namespace f4m_140d69320 {
extern "C" void MiscStatManager_Increment(void* self, uint8_t flag);
extern "C" void* TESObjectREFR_pPlayerRefr;
extern "C" void* TESTrackedEvents_strTrespasses;

extern "C" int32_t TrespassToMiscStatHandler_ProcessEvent(void* self, void* obj)
{
    void* p = *reinterpret_cast<void**>(obj);
    if (p != nullptr && p == TESObjectREFR_pPlayerRefr) {
        MiscStatManager_Increment(&TESTrackedEvents_strTrespasses, 1);
    }
    return 0;
}
}   // namespace f4m_140d69320

// @f4 0x140d69350
// BSTEventSource<InventoryInterface::CountChangedEvent>::RegisterSink   bstevent.h:131
namespace f4m_140d69360 {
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
}   // namespace f4m_140d69360

// @f4 0x140d69500
// BSTEventSource<InventoryInterface::CountChangedEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140d69510 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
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

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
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
}   // namespace f4m_140d69510

// @f4 0x140d696a0
// `anonymous namespace'::InventoryToMiscStatHandler::UpdateMaxGold   testrackedevents.cpp:421
namespace f4m_140d696b0 {
extern "C" int MiscStatManager_ModVal(void* self, int count, bool flag);
extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" int TESObjectREFR_GetInventoryObjectCount(void* a, void* b);
extern "C" char TESTrackedEvents_strMostCapsCarried;
extern "C" void* pPlayer;

extern "C" int InventoryToMiscStatHandler_UpdateMaxGold()
{
    int ebx = MiscStatManager_ModVal(&TESTrackedEvents_strMostCapsCarried, 0, true);
    void* rax = BSTSingletonImplicit_QInstance();
    int eax = TESObjectREFR_GetInventoryObjectCount(pPlayer, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x38));
    if (eax > ebx) {
        return MiscStatManager_ModVal(&TESTrackedEvents_strMostCapsCarried, eax - ebx, true);
    }
    return eax;
}
}   // namespace f4m_140d696b0

// @f4 0x142aa4080
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142aa4090 {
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
}   // namespace f4m_142aa4090

// @f4 0x142aa40b0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142aa40c0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142aa40c0

// @f4 0x142aa40c0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142aa40d0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142aa40d0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142aa40d0

// @f4 0x142aa4110
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142aa4120 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142aa4120

// @f4 0x142aa4120
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142aa4130 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142aa4130

// @f4 0x142aa4130
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142aa4140 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142aa4140

// @f4 0x142aa4140
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142aa4150 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142aa4150

// @f4 0x142aa4150
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142aa4160 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142aa4160

// @f4 0x142aa4160
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142aa4170 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142aa4170

// @f4 0x142aa4170
// `anonymous namespace'::`dynamic initializer for 'ActorItemEquippedHandler''   testrackedevents.cpp:315
namespace f4m_142aa4180 {
void destroy_ActorItemEquippedHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_143790748 is statically initialised with the `anonymous namespace'::ActorItemEquippedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::ActorItemEquippedToMiscStatHandler object.
int RegisterExitDestructor_ActorItemEquippedToMiscStatHandler()
{
    return atexit_f(destroy_ActorItemEquippedHandler);
}
}   // namespace f4m_142aa4180

// @f4 0x142aa4180
// `anonymous namespace'::`dynamic initializer for 'ActorKillHandler''   testrackedevents.cpp:282
namespace f4m_142aa4190 {
void destroy_ActorKillHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_143790738 is statically initialised with the `anonymous namespace'::ActorKillToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::ActorKillToMiscStatHandler object.
int RegisterExitDestructor_ActorKillToMiscStatHandler()
{
    return atexit_f(destroy_ActorKillHandler);
}
}   // namespace f4m_142aa4190

// @f4 0x142aa4190
// `anonymous namespace'::`dynamic initializer for 'AssaultsMiscHandler''   testrackedevents.cpp:818
namespace f4m_142aa41a0 {
void destroy_AssaultsMiscHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_143790870 is statically initialised with the MiscStatIncrementer<AssaultCrime::Event> vtable)
// Registers the exit-time destructor of that MiscStatIncrementer<AssaultCrime::Event> object.
int RegisterExitDestructor_MiscStatIncrementer_AssaultCrimeEvent()
{
    return atexit_f(destroy_AssaultsMiscHandler);
}
}   // namespace f4m_142aa41a0

// @f4 0x142aa41a0
// `anonymous namespace'::`dynamic initializer for 'BobbleheadCollectedMiscHandler''   testrackedevents.cpp:817
namespace f4m_142aa41b0 {
void destroy_BobbleheadCollectedMiscHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_143790858 is statically initialised with the MiscStatIncrementer<BobbleheadCollected::Event> vtable)
// Registers the exit-time destructor of that MiscStatIncrementer<BobbleheadCollected::Event> object.
int RegisterExitDestructor_MiscStatIncrementer_BobbleheadCollectedEvent()
{
    return atexit_f(destroy_BobbleheadCollectedMiscHandler);
}
}   // namespace f4m_142aa41b0

// @f4 0x142aa41b0
// `anonymous namespace'::`dynamic initializer for 'BookReadHandler''   testrackedevents.cpp:374
namespace f4m_142aa41c0 {
void destroy_BookReadHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_143790768 is statically initialised with the `anonymous namespace'::BookReadToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::BookReadToMiscStatHandler object.
int RegisterExitDestructor_BookReadToMiscStatHandler()
{
    return atexit_f(destroy_BookReadHandler);
}
}   // namespace f4m_142aa41c0

// @f4 0x142aa41c0
// `anonymous namespace'::`dynamic initializer for 'ChestLootedHandler''   testrackedevents.cpp:400
namespace f4m_142aa41d0 {
void destroy_ChestLootedHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_143790770 is statically initialised with the `anonymous namespace'::ChestLootedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::ChestLootedToMiscStatHandler object.
int RegisterExitDestructor_ChestLootedToMiscStatHandler()
{
    return atexit_f(destroy_ChestLootedHandler);
}
}   // namespace f4m_142aa41d0

// @f4 0x142aa41d0
// `anonymous namespace'::`dynamic initializer for 'CorpseEatenMiscHandler''   testrackedevents.cpp:815
namespace f4m_142aa41e0 {
void destroy_CorpseEatenMiscHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_143790828 is statically initialised with the MiscStatIncrementer<CorpseEaten::Event> vtable)
// Registers the exit-time destructor of that MiscStatIncrementer<CorpseEaten::Event> object.
int RegisterExitDestructor_MiscStatIncrementer_CorpseEatenEvent()
{
    return atexit_f(destroy_CorpseEatenMiscHandler);
}
}   // namespace f4m_142aa41e0

// @f4 0x142aa41e0
// `anonymous namespace'::`dynamic initializer for 'CriticalHitMiscHandler''   testrackedevents.cpp:598
namespace f4m_142aa41f0 {
void destroy_CriticalHitMiscHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_1437907c0 is statically initialised with the `anonymous namespace'::CriticalHitToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::CriticalHitToMiscStatHandler object.
int RegisterExitDestructor_CriticalHitToMiscStatHandler()
{
    return atexit_f(destroy_CriticalHitMiscHandler);
}
}   // namespace f4m_142aa41f0

// @f4 0x142aa41f0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142aa4200 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142aa4200

// @f4 0x142aa4210
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142aa4220 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142aa4220

// @f4 0x142aa4230
// `anonymous namespace'::`dynamic initializer for 'DaysPassedMiscHandler''   testrackedevents.cpp:577
namespace f4m_142aa4240 {
void destroy_DaysPassedMiscHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_1437907b8 is statically initialised with the `anonymous namespace'::DaysPassedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::DaysPassedToMiscStatHandler object.
int RegisterExitDestructor_DaysPassedToMiscStatHandler()
{
    return atexit_f(destroy_DaysPassedMiscHandler);
}
}   // namespace f4m_142aa4240

// @f4 0x142aa4240
// `anonymous namespace'::`dynamic initializer for 'DisarmedMiscHandler''   testrackedevents.cpp:612
namespace f4m_142aa4250 {
void destroy_DisarmedMiscHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_1437907c8 is statically initialised with the `anonymous namespace'::DisarmedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::DisarmedToMiscStatHandler object.
int RegisterExitDestructor_DisarmedToMiscStatHandler()
{
    return atexit_f(destroy_DisarmedMiscHandler);
}
}   // namespace f4m_142aa4250

// @f4 0x142aa4250
// `anonymous namespace'::`dynamic initializer for 'DungeonClearedHandler''   testrackedevents.cpp:821
namespace f4m_142aa4260 {
void destroy_DungeonClearedHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_1437908b8 is statically initialised with the MiscStatIncrementer<LocationCleared::Event> vtable)
// Registers the exit-time destructor of that MiscStatIncrementer<LocationCleared::Event> object.
int RegisterExitDestructor_MiscStatIncrementer_LocationClearedEvent()
{
    return atexit_f(destroy_DungeonClearedHandler);
}
}   // namespace f4m_142aa4260

// @f4 0x142aa4260
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142aa4270 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142aa4270

// @f4 0x142aa4270
// `anonymous namespace'::`dynamic initializer for 'FatmanDeathsHandler''   testrackedevents.cpp:544
namespace f4m_142aa4280 {
void destroy_FatmanDeathsHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_1437907a8 is statically initialised with the `anonymous namespace'::FatmanDeathsToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::FatmanDeathsToMiscStatHandler object.
int RegisterExitDestructor_FatmanDeathsToMiscStatHandler()
{
    return atexit_f(destroy_FatmanDeathsHandler);
}
}   // namespace f4m_142aa4280

// @f4 0x142aa4280
// `anonymous namespace'::`dynamic initializer for 'FusionCoreConsumedHandler''   testrackedevents.cpp:328
namespace f4m_142aa4290 {
void destroy_FusionCoreConsumedHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_143790750 is statically initialised with the `anonymous namespace'::FusionCoreConsumedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::FusionCoreConsumedToMiscStatHandler object.
int RegisterExitDestructor_FusionCoreConsumedToMiscStatHandler()
{
    return atexit_f(destroy_FusionCoreConsumedHandler);
}
}   // namespace f4m_142aa4290

// @f4 0x142aa4290
// `anonymous namespace'::`dynamic initializer for 'FusionCoreEjectedHandler''   testrackedevents.cpp:341
namespace f4m_142aa42a0 {
void destroy_FusionCoreEjectedHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_143790758 is statically initialised with the `anonymous namespace'::FusionCoreEjectedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::FusionCoreEjectedToMiscStatHandler object.
int RegisterExitDestructor_FusionCoreEjectedToMiscStatHandler()
{
    return atexit_f(destroy_FusionCoreEjectedHandler);
}
}   // namespace f4m_142aa42a0

// @f4 0x142aa42a0
// `anonymous namespace'::`dynamic initializer for 'HarvestHandler''   testrackedevents.cpp:201
namespace f4m_142aa42b0 {
void destroy_HarvestHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_143790730 is statically initialised with the `anonymous namespace'::HarvestToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::HarvestToMiscStatHandler object.
int RegisterExitDestructor_HarvestToMiscStatHandler()
{
    return atexit_f(destroy_HarvestHandler);
}
}   // namespace f4m_142aa42b0

// @f4 0x142aa42b0
// `anonymous namespace'::`dynamic initializer for 'HoursPassedHandler''   testrackedevents.cpp:560
namespace f4m_142aa42c0 {
void destroy_HoursPassedHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_1437907b0 is statically initialised with the `anonymous namespace'::HoursPassedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::HoursPassedToMiscStatHandler object.
int RegisterExitDestructor_HoursPassedToMiscStatHandler()
{
    return atexit_f(destroy_HoursPassedHandler);
}
}   // namespace f4m_142aa42c0

// @f4 0x142aa42c0
// `anonymous namespace'::`dynamic initializer for 'InventoryKillHandler''   testrackedevents.cpp:458
namespace f4m_142aa42d0 {
void destroy_InventoryKillHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_143790788 is statically initialised with the `anonymous namespace'::InventoryKillStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::InventoryKillStatHandler object.
int RegisterExitDestructor_InventoryKillStatHandler()
{
    return atexit_f(destroy_InventoryKillHandler);
}
}   // namespace f4m_142aa42d0

// @f4 0x142aa42d0
// `anonymous namespace'::`dynamic initializer for 'InventoryMiscStatHandler''   testrackedevents.cpp:430
namespace f4m_142aa42e0 {
void destroy_InventoryMiscStatHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_143790778 is statically initialised with the `anonymous namespace'::InventoryToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::InventoryToMiscStatHandler object.
int RegisterExitDestructor_InventoryToMiscStatHandler()
{
    return atexit_f(destroy_InventoryMiscStatHandler);
}
}   // namespace f4m_142aa42e0

// @f4 0x142aa42e0
// `anonymous namespace'::`dynamic initializer for 'InvestmentMadeHandler''   testrackedevents.cpp:822
namespace f4m_142aa42f0 {
void destroy_InvestmentMadeHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_1437908d0 is statically initialised with the MiscStatIncrementer<InvestmentMade::Event> vtable)
// Registers the exit-time destructor of that MiscStatIncrementer<InvestmentMade::Event> object.
int RegisterExitDestructor_MiscStatIncrementer_InvestmentMadeEvent()
{
    return atexit_f(destroy_InvestmentMadeHandler);
}
}   // namespace f4m_142aa42f0

// @f4 0x142aa42f0
// `anonymous namespace'::`dynamic initializer for 'ItemCraftedMiscHandler''   testrackedevents.cpp:725
namespace f4m_142aa4300 {
void destroy_ItemCraftedMiscHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_1437907f0 is statically initialised with the `anonymous namespace'::ItemCraftedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::ItemCraftedToMiscStatHandler object.
int RegisterExitDestructor_ItemCraftedToMiscStatHandler()
{
    return atexit_f(destroy_ItemCraftedMiscHandler);
}
}   // namespace f4m_142aa4300

// @f4 0x142aa4300
// `anonymous namespace'::`dynamic initializer for 'ItemPlacedMiscHandler''   testrackedevents.cpp:751
namespace f4m_142aa4310 {
void destroy_ItemPlacedMiscHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_143790800 is statically initialised with the `anonymous namespace'::ItemPlacedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::ItemPlacedToMiscStatHandler object.
int RegisterExitDestructor_ItemPlacedToMiscStatHandler()
{
    return atexit_f(destroy_ItemPlacedMiscHandler);
}
}   // namespace f4m_142aa4310

// @f4 0x142aa4310
// `anonymous namespace'::`dynamic initializer for 'ItemScrappedMiscHandler''   testrackedevents.cpp:738
namespace f4m_142aa4320 {
void destroy_ItemScrappedMiscHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_1437907f8 is statically initialised with the `anonymous namespace'::ItemScrappedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::ItemScrappedToMiscStatHandler object.
int RegisterExitDestructor_ItemScrappedToMiscStatHandler()
{
    return atexit_f(destroy_ItemScrappedMiscHandler);
}
}   // namespace f4m_142aa4320

// @f4 0x142aa4320
// `anonymous namespace'::`dynamic initializer for 'ItemsPickpocketedMiscHandler''   testrackedevents.cpp:644
namespace f4m_142aa4330 {
void destroy_ItemsPickpocketedMiscHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_1437907d8 is statically initialised with the `anonymous namespace'::ItemsPickpocketedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::ItemsPickpocketedToMiscStatHandler object.
int RegisterExitDestructor_ItemsPickpocketedToMiscStatHandler()
{
    return atexit_f(destroy_ItemsPickpocketedMiscHandler);
}
}   // namespace f4m_142aa4330

// @f4 0x142aa4330
// `anonymous namespace'::`dynamic initializer for 'ItemsStolenMiscHandler''   testrackedevents.cpp:670
namespace f4m_142aa4340 {
void destroy_ItemsStolenMiscHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_1437907e8 is statically initialised with the `anonymous namespace'::ItemsStolenToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::ItemsStolenToMiscStatHandler object.
int RegisterExitDestructor_ItemsStolenToMiscStatHandler()
{
    return atexit_f(destroy_ItemsStolenMiscHandler);
}
}   // namespace f4m_142aa4340

// @f4 0x142aa4340
// `anonymous namespace'::`dynamic initializer for 'JunkItemFoundHandler''   testrackedevents.cpp:443
namespace f4m_142aa4350 {
void destroy_JunkItemFoundHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_143790780 is statically initialised with the `anonymous namespace'::JunkItemFoundStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::JunkItemFoundStatHandler object.
int RegisterExitDestructor_JunkItemFoundStatHandler()
{
    return atexit_f(destroy_JunkItemFoundHandler);
}
}   // namespace f4m_142aa4350

// @f4 0x142aa4350
// `anonymous namespace'::`dynamic initializer for 'LevelIncreaseMiscHandler''   testrackedevents.cpp:791
namespace f4m_142aa4360 {
void destroy_LevelIncreaseMiscHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_143790818 is statically initialised with the `anonymous namespace'::LevelIncreaseToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::LevelIncreaseToMiscStatHandler object.
int RegisterExitDestructor_LevelIncreaseToMiscStatHandler()
{
    return atexit_f(destroy_LevelIncreaseMiscHandler);
}
}   // namespace f4m_142aa4360

// @f4 0x142aa4360
// `anonymous namespace'::`dynamic initializer for 'LocationDiscoveryHandler''   testrackedevents.cpp:813
namespace f4m_142aa4370 {
void destroy_LocationDiscoveryHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_143790820 is statically initialised with the `anonymous namespace'::LocationDiscoveryMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::LocationDiscoveryMiscStatHandler object.
int RegisterExitDestructor_LocationDiscoveryMiscStatHandler()
{
    return atexit_f(destroy_LocationDiscoveryHandler);
}
}   // namespace f4m_142aa4370

// @f4 0x142aa4370
// `anonymous namespace'::`dynamic initializer for 'LocksPickedMiscHandler''   testrackedevents.cpp:820
namespace f4m_142aa4380 {
void destroy_LocksPickedMiscHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_1437908a0 is statically initialised with the MiscStatIncrementer<LocksPicked::Event> vtable)
// Registers the exit-time destructor of that MiscStatIncrementer<LocksPicked::Event> object.
int RegisterExitDestructor_MiscStatIncrementer_LocksPickedEvent()
{
    return atexit_f(destroy_LocksPickedMiscHandler);
}
}   // namespace f4m_142aa4380

// @f4 0x142aa4380
// `anonymous namespace'::`dynamic initializer for 'MineDisarmedMiscHandler''   testrackedevents.cpp:764
namespace f4m_142aa4390 {
void destroy_MineDisarmedMiscHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_143790808 is statically initialised with the `anonymous namespace'::MineDisarmedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::MineDisarmedToMiscStatHandler object.
int RegisterExitDestructor_MineDisarmedToMiscStatHandler()
{
    return atexit_f(destroy_MineDisarmedMiscHandler);
}
}   // namespace f4m_142aa4390

// @f4 0x142aa4390
// `anonymous namespace'::`dynamic initializer for 'MurdersMiscHandler''   testrackedevents.cpp:819
namespace f4m_142aa43a0 {
void destroy_MurdersMiscHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_143790888 is statically initialised with the MiscStatIncrementer<MurderCrime::Event> vtable)
// Registers the exit-time destructor of that MiscStatIncrementer<MurderCrime::Event> object.
int RegisterExitDestructor_MiscStatIncrementer_MurderCrimeEvent()
{
    return atexit_f(destroy_MurdersMiscHandler);
}
}   // namespace f4m_142aa43a0

// @f4 0x142aa43a0
// `anonymous namespace'::`dynamic initializer for 'MysteriousStrangerMiscHandler''   testrackedevents.cpp:777
namespace f4m_142aa43b0 {
void destroy_MysteriousStrangerMiscHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_143790810 is statically initialised with the `anonymous namespace'::MysteriousStrangerToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::MysteriousStrangerToMiscStatHandler object.
int RegisterExitDestructor_MysteriousStrangerToMiscStatHandler()
{
    return atexit_f(destroy_MysteriousStrangerMiscHandler);
}
}   // namespace f4m_142aa43b0

// @f4 0x142aa43b0
// `anonymous namespace'::`dynamic initializer for 'ObjectiveStateHandler''   testrackedevents.cpp:512
namespace f4m_142aa43c0 {
void destroy_ObjectiveStateHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_143790798 is statically initialised with the `anonymous namespace'::ObjectiveStateToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::ObjectiveStateToMiscStatHandler object.
int RegisterExitDestructor_ObjectiveStateToMiscStatHandler()
{
    return atexit_f(destroy_ObjectiveStateHandler);
}
}   // namespace f4m_142aa43c0

// @f4 0x142aa43c0
// `anonymous namespace'::`dynamic initializer for 'PlayerAddictedHandler''   testrackedevents.cpp:355
namespace f4m_142aa43d0 {
void destroy_PlayerAddictedHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_143790760 is statically initialised with the `anonymous namespace'::PlayerAddictedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::PlayerAddictedToMiscStatHandler object.
int RegisterExitDestructor_PlayerAddictedToMiscStatHandler()
{
    return atexit_f(destroy_PlayerAddictedHandler);
}
}   // namespace f4m_142aa43d0

// @f4 0x142aa43d0
// `anonymous namespace'::`dynamic initializer for 'QuestStatusHandler''   testrackedevents.cpp:496
namespace f4m_142aa43e0 {
void destroy_QuestStatusHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_143790790 is statically initialised with the `anonymous namespace'::QuestStatusToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::QuestStatusToMiscStatHandler object.
int RegisterExitDestructor_QuestStatusToMiscStatHandler()
{
    return atexit_f(destroy_QuestStatusHandler);
}
}   // namespace f4m_142aa43e0

// @f4 0x142aa43e0
// `anonymous namespace'::`dynamic initializer for 'RicochetHandler''   testrackedevents.cpp:823
namespace f4m_142aa43f0 {
void destroy_RicochetHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_1437908e8 is statically initialised with the MiscStatIncrementer<RicochetHit::Event> vtable)
// Registers the exit-time destructor of that MiscStatIncrementer<RicochetHit::Event> object.
int RegisterExitDestructor_MiscStatIncrementer_RicochetHitEvent()
{
    return atexit_f(destroy_RicochetHandler);
}
}   // namespace f4m_142aa43f0

// @f4 0x142aa43f0
// `anonymous namespace'::`dynamic initializer for 'SandmanKillMiscHandler''   testrackedevents.cpp:816
namespace f4m_142aa4400 {
void destroy_SandmanKillMiscHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_143790840 is statically initialised with the MiscStatIncrementer<SandmanKill::Event> vtable)
// Registers the exit-time destructor of that MiscStatIncrementer<SandmanKill::Event> object.
int RegisterExitDestructor_MiscStatIncrementer_SandmanKillEvent()
{
    return atexit_f(destroy_SandmanKillMiscHandler);
}
}   // namespace f4m_142aa4400

// @f4 0x142aa4400
// `anonymous namespace'::`dynamic initializer for 'SpeechChallengeSucceededMiscHandler''   testrackedevents.cpp:625
namespace f4m_142aa4410 {
void destroy_SpeechChallengeSucceededMiscHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_1437907d0 is statically initialised with the `anonymous namespace'::SpeechChallengeSucceededStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::SpeechChallengeSucceededStatHandler object.
int RegisterExitDestructor_SpeechChallengeSucceededStatHandler()
{
    return atexit_f(destroy_SpeechChallengeSucceededMiscHandler);
}
}   // namespace f4m_142aa4410

// @f4 0x142aa4410
// `anonymous namespace'::`dynamic initializer for 'TerminalsHackedMiscHandler''   testrackedevents.cpp:657
namespace f4m_142aa4420 {
void destroy_TerminalsHackedMiscHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_1437907e0 is statically initialised with the `anonymous namespace'::TerminalsHackedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::TerminalsHackedToMiscStatHandler object.
int RegisterExitDestructor_TerminalsHackedToMiscStatHandler()
{
    return atexit_f(destroy_TerminalsHackedMiscHandler);
}
}   // namespace f4m_142aa4420

// @f4 0x142aa4420
// `anonymous namespace'::`dynamic initializer for 'TrespassHandler''   testrackedevents.cpp:528
namespace f4m_142aa4430 {
void destroy_TrespassHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_1437907a0 is statically initialised with the `anonymous namespace'::TrespassToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::TrespassToMiscStatHandler object.
int RegisterExitDestructor_TrespassToMiscStatHandler()
{
    return atexit_f(destroy_TrespassHandler);
}
}   // namespace f4m_142aa4430

// @f4 0x142aa4430
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142aa4440 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142aa4440

// @f4 0x142aa4450
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142aa4460 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142aa4460

// @f4 0x142aa4470
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142aa4480 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142aa4480

// @f4 0x142aa4490
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142aa44a0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142aa44a0

// @f4 0x142aa44b0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142aa44c0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ac6594;
extern float DAT_145ac6598;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ac6594 = fBS2HkScaleSC_f;
	DAT_145ac6598 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142aa44c0

// @f4 0x142aa44e0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142aa44f0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ac6584;
extern float DAT_145ac6588;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ac6584 = fHk2BSScaleSC;
	DAT_145ac6588 = fHk2BSScaleSC;
}
}   // namespace f4m_142aa44f0

// @f4 0x142bdc7e0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bdc7f0 {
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
void DestroyNiPtrArray_142bdc7f0() {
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
}   // namespace f4m_142bdc7f0

// @f4 0x142bdc840
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bdc850 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bdc850

// @f4 0x142bdc850
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bdc860 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bdc860

// @f4 0x142bdc860
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bdc870 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bdc870

// @f4 0x142bdc870
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bdc880 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bdc880

// @f4 0x142bdc880
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bdc890 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bdc890

// @f4 0x142bdc890
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bdc8a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bdc8a0

// @f4 0x142bdc8a0
// `anonymous namespace'::`dynamic atexit destructor for 'ActorItemEquippedHandler''
namespace f4m_142bdc8b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d2a3e0;
extern void* DAT_143790748;

void destroy_ActorItemEquippedHandler_2()
{
    DAT_143790748 = &DAT_142d2a3e0;
}
}   // namespace f4m_142bdc8b0

// @f4 0x142bdc8b0
// `anonymous namespace'::`dynamic atexit destructor for 'ActorKillHandler''
namespace f4m_142bdc8c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e488;
extern void* DAT_143790738;

void destroy_ActorKillHandler_2()
{
    DAT_143790738 = &DAT_142d3e488;
}
}   // namespace f4m_142bdc8c0

// @f4 0x142bdc8c0
// `anonymous namespace'::`dynamic atexit destructor for 'AssaultsMiscHandler''
namespace f4m_142bdc8d0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3ea40;
extern void* DAT_143790870;

void destroy_AssaultsMiscHandler_2()
{
    DAT_143790870 = &DAT_142d3ea40;
}
}   // namespace f4m_142bdc8d0

// @f4 0x142bdc8d0
// `anonymous namespace'::`dynamic atexit destructor for 'BobbleheadCollectedMiscHandler''
namespace f4m_142bdc8e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3ea10;
extern void* DAT_143790858;

void destroy_BobbleheadCollectedMiscHandler_2()
{
    DAT_143790858 = &DAT_142d3ea10;
}
}   // namespace f4m_142bdc8e0

// @f4 0x142bdc8e0
// `anonymous namespace'::`dynamic atexit destructor for 'BookReadHandler''
namespace f4m_142bdc8f0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e560;
extern void* DAT_143790768;

void destroy_BookReadHandler_2()
{
    DAT_143790768 = &DAT_142d3e560;
}
}   // namespace f4m_142bdc8f0

// @f4 0x142bdc8f0
// `anonymous namespace'::`dynamic atexit destructor for 'ChestLootedHandler''
namespace f4m_142bdc900 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e590;
extern void* DAT_143790770;

void destroy_ChestLootedHandler_2()
{
    DAT_143790770 = &DAT_142d3e590;
}
}   // namespace f4m_142bdc900

// @f4 0x142bdc900
// `anonymous namespace'::`dynamic atexit destructor for 'CorpseEatenMiscHandler''
namespace f4m_142bdc910 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e9b0;
extern void* DAT_143790828;

void destroy_CorpseEatenMiscHandler_2()
{
    DAT_143790828 = &DAT_142d3e9b0;
}
}   // namespace f4m_142bdc910

// @f4 0x142bdc910
// `anonymous namespace'::`dynamic atexit destructor for 'CriticalHitMiscHandler''
namespace f4m_142bdc920 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e770;
extern void* DAT_1437907c0;

void destroy_CriticalHitMiscHandler_2()
{
    DAT_1437907c0 = &DAT_142d3e770;
}
}   // namespace f4m_142bdc920

// @f4 0x142bdc920
// `anonymous namespace'::`dynamic atexit destructor for 'DaysPassedMiscHandler''
namespace f4m_142bdc930 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e740;
extern void* DAT_1437907b8;

void destroy_DaysPassedMiscHandler_2()
{
    DAT_1437907b8 = &DAT_142d3e740;
}
}   // namespace f4m_142bdc930

// @f4 0x142bdc930
// `anonymous namespace'::`dynamic atexit destructor for 'DisarmedMiscHandler''
namespace f4m_142bdc940 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e7a0;
extern void* DAT_1437907c8;

void destroy_DisarmedMiscHandler_2()
{
    DAT_1437907c8 = &DAT_142d3e7a0;
}
}   // namespace f4m_142bdc940

// @f4 0x142bdc940
// `anonymous namespace'::`dynamic atexit destructor for 'DungeonClearedHandler''
namespace f4m_142bdc950 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3ead0;
extern void* DAT_1437908b8;

void destroy_DungeonClearedHandler_2()
{
    DAT_1437908b8 = &DAT_142d3ead0;
}
}   // namespace f4m_142bdc950

// @f4 0x142bdc950
// `anonymous namespace'::`dynamic atexit destructor for 'FatmanDeathsHandler''
namespace f4m_142bdc960 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e6e0;
extern void* DAT_1437907a8;

void destroy_FatmanDeathsHandler_2()
{
    DAT_1437907a8 = &DAT_142d3e6e0;
}
}   // namespace f4m_142bdc960

// @f4 0x142bdc960
// `anonymous namespace'::`dynamic atexit destructor for 'FusionCoreConsumedHandler''
namespace f4m_142bdc970 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e4d0;
extern void* DAT_143790750;

void destroy_FusionCoreConsumedHandler_2()
{
    DAT_143790750 = &DAT_142d3e4d0;
}
}   // namespace f4m_142bdc970

// @f4 0x142bdc970
// `anonymous namespace'::`dynamic atexit destructor for 'FusionCoreEjectedHandler''
namespace f4m_142bdc980 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e500;
extern void* DAT_143790758;

void destroy_FusionCoreEjectedHandler_2()
{
    DAT_143790758 = &DAT_142d3e500;
}
}   // namespace f4m_142bdc980

// @f4 0x142bdc980
// `anonymous namespace'::`dynamic atexit destructor for 'HarvestHandler''
namespace f4m_142bdc990 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c66380;
extern void* DAT_143790730;

void destroy_HarvestHandler_2()
{
    DAT_143790730 = &DAT_142c66380;
}
}   // namespace f4m_142bdc990

// @f4 0x142bdc990
// `anonymous namespace'::`dynamic atexit destructor for 'HoursPassedHandler''
namespace f4m_142bdc9a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e710;
extern void* DAT_1437907b0;

void destroy_HoursPassedHandler_2()
{
    DAT_1437907b0 = &DAT_142d3e710;
}
}   // namespace f4m_142bdc9a0

// @f4 0x142bdc9a0
// `anonymous namespace'::`dynamic atexit destructor for 'InventoryKillHandler''
namespace f4m_142bdc9b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e620;
extern void* DAT_143790788;

void destroy_InventoryKillHandler_2()
{
    DAT_143790788 = &DAT_142d3e620;
}
}   // namespace f4m_142bdc9b0

// @f4 0x142bdc9b0
// `anonymous namespace'::`dynamic atexit destructor for 'InventoryMiscStatHandler''
namespace f4m_142bdc9c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e5c0;
extern void* DAT_143790778;

void destroy_InventoryMiscStatHandler_2()
{
    DAT_143790778 = &DAT_142d3e5c0;
}
}   // namespace f4m_142bdc9c0

// @f4 0x142bdc9c0
// `anonymous namespace'::`dynamic atexit destructor for 'InvestmentMadeHandler''
namespace f4m_142bdc9d0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3eb00;
extern void* DAT_1437908d0;

void destroy_InvestmentMadeHandler_2()
{
    DAT_1437908d0 = &DAT_142d3eb00;
}
}   // namespace f4m_142bdc9d0

// @f4 0x142bdc9d0
// `anonymous namespace'::`dynamic atexit destructor for 'ItemCraftedMiscHandler''
namespace f4m_142bdc9e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e890;
extern void* DAT_1437907f0;

void destroy_ItemCraftedMiscHandler_2()
{
    DAT_1437907f0 = &DAT_142d3e890;
}
}   // namespace f4m_142bdc9e0

// @f4 0x142bdc9e0
// `anonymous namespace'::`dynamic atexit destructor for 'ItemPlacedMiscHandler''
namespace f4m_142bdc9f0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e8f0;
extern void* DAT_143790800;

void destroy_ItemPlacedMiscHandler_2()
{
    DAT_143790800 = &DAT_142d3e8f0;
}
}   // namespace f4m_142bdc9f0

// @f4 0x142bdc9f0
// `anonymous namespace'::`dynamic atexit destructor for 'ItemScrappedMiscHandler''
namespace f4m_142bdca00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e8c0;
extern void* DAT_1437907f8;

void destroy_ItemScrappedMiscHandler_2()
{
    DAT_1437907f8 = &DAT_142d3e8c0;
}
}   // namespace f4m_142bdca00

// @f4 0x142bdca00
// `anonymous namespace'::`dynamic atexit destructor for 'ItemsPickpocketedMiscHandler''
namespace f4m_142bdca10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e800;
extern void* DAT_1437907d8;

void destroy_ItemsPickpocketedMiscHandler_2()
{
    DAT_1437907d8 = &DAT_142d3e800;
}
}   // namespace f4m_142bdca10

// @f4 0x142bdca10
// `anonymous namespace'::`dynamic atexit destructor for 'ItemsStolenMiscHandler''
namespace f4m_142bdca20 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e860;
extern void* DAT_1437907e8;

void destroy_ItemsStolenMiscHandler_2()
{
    DAT_1437907e8 = &DAT_142d3e860;
}
}   // namespace f4m_142bdca20

// @f4 0x142bdca20
// `anonymous namespace'::`dynamic atexit destructor for 'JunkItemFoundHandler''
namespace f4m_142bdca30 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e5f0;
extern void* DAT_143790780;

void destroy_JunkItemFoundHandler_2()
{
    DAT_143790780 = &DAT_142d3e5f0;
}
}   // namespace f4m_142bdca30

// @f4 0x142bdca30
// `anonymous namespace'::`dynamic atexit destructor for 'LevelIncreaseMiscHandler''
namespace f4m_142bdca40 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d2a350;
extern void* DAT_143790818;

void destroy_LevelIncreaseMiscHandler_2()
{
    DAT_143790818 = &DAT_142d2a350;
}
}   // namespace f4m_142bdca40

// @f4 0x142bdca40
// `anonymous namespace'::`dynamic atexit destructor for 'LocationDiscoveryHandler''
namespace f4m_142bdca50 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d2a278;
extern void* DAT_143790820;

void destroy_LocationDiscoveryHandler_2()
{
    DAT_143790820 = &DAT_142d2a278;
}
}   // namespace f4m_142bdca50

// @f4 0x142bdca50
// `anonymous namespace'::`dynamic atexit destructor for 'LocksPickedMiscHandler''
namespace f4m_142bdca60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3eaa0;
extern void* DAT_1437908a0;

void destroy_LocksPickedMiscHandler_2()
{
    DAT_1437908a0 = &DAT_142d3eaa0;
}
}   // namespace f4m_142bdca60

// @f4 0x142bdca60
// `anonymous namespace'::`dynamic atexit destructor for 'MineDisarmedMiscHandler''
namespace f4m_142bdca70 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e920;
extern void* DAT_143790808;

void destroy_MineDisarmedMiscHandler_2()
{
    DAT_143790808 = &DAT_142d3e920;
}
}   // namespace f4m_142bdca70

// @f4 0x142bdca70
// `anonymous namespace'::`dynamic atexit destructor for 'MurdersMiscHandler''
namespace f4m_142bdca80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3ea70;
extern void* DAT_143790888;

void destroy_MurdersMiscHandler_2()
{
    DAT_143790888 = &DAT_142d3ea70;
}
}   // namespace f4m_142bdca80

// @f4 0x142bdca80
// `anonymous namespace'::`dynamic atexit destructor for 'MysteriousStrangerMiscHandler''
namespace f4m_142bdca90 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e950;
extern void* DAT_143790810;

void destroy_MysteriousStrangerMiscHandler_2()
{
    DAT_143790810 = &DAT_142d3e950;
}
}   // namespace f4m_142bdca90

// @f4 0x142bdca90
// `anonymous namespace'::`dynamic atexit destructor for 'ObjectiveStateHandler''
namespace f4m_142bdcaa0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e680;
extern void* DAT_143790798;

void destroy_ObjectiveStateHandler_2()
{
    DAT_143790798 = &DAT_142d3e680;
}
}   // namespace f4m_142bdcaa0

// @f4 0x142bdcaa0
// `anonymous namespace'::`dynamic atexit destructor for 'PlayerAddictedHandler''
namespace f4m_142bdcab0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e530;
extern void* DAT_143790760;

void destroy_PlayerAddictedHandler_2()
{
    DAT_143790760 = &DAT_142d3e530;
}
}   // namespace f4m_142bdcab0

// @f4 0x142bdcab0
// `anonymous namespace'::`dynamic atexit destructor for 'QuestStatusHandler''
namespace f4m_142bdcac0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e650;
extern void* DAT_143790790;

void destroy_QuestStatusHandler_2()
{
    DAT_143790790 = &DAT_142d3e650;
}
}   // namespace f4m_142bdcac0

// @f4 0x142bdcac0
// `anonymous namespace'::`dynamic atexit destructor for 'RicochetHandler''
namespace f4m_142bdcad0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3eb30;
extern void* DAT_1437908e8;

void destroy_RicochetHandler_2()
{
    DAT_1437908e8 = &DAT_142d3eb30;
}
}   // namespace f4m_142bdcad0

// @f4 0x142bdcad0
// `anonymous namespace'::`dynamic atexit destructor for 'SandmanKillMiscHandler''
namespace f4m_142bdcae0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e9e0;
extern void* DAT_143790840;

void destroy_SandmanKillMiscHandler_2()
{
    DAT_143790840 = &DAT_142d3e9e0;
}
}   // namespace f4m_142bdcae0

// @f4 0x142bdcae0
// `anonymous namespace'::`dynamic atexit destructor for 'SpeechChallengeSucceededMiscHandler''
namespace f4m_142bdcaf0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e7d0;
extern void* DAT_1437907d0;

void destroy_SpeechChallengeSucceededMiscHandler_2()
{
    DAT_1437907d0 = &DAT_142d3e7d0;
}
}   // namespace f4m_142bdcaf0

// @f4 0x142bdcaf0
// `anonymous namespace'::`dynamic atexit destructor for 'TerminalsHackedMiscHandler''
namespace f4m_142bdcb00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e830;
extern void* DAT_1437907e0;

void destroy_TerminalsHackedMiscHandler_2()
{
    DAT_1437907e0 = &DAT_142d3e830;
}
}   // namespace f4m_142bdcb00

// @f4 0x142bdcb00
// `anonymous namespace'::`dynamic atexit destructor for 'TrespassHandler''
namespace f4m_142bdcb10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e6b0;
extern void* DAT_1437907a0;

void destroy_TrespassHandler_2()
{
    DAT_1437907a0 = &DAT_142d3e6b0;
}
}   // namespace f4m_142bdcb10
