#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <new>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdlib.h>
#include <stddef.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1406b2d90
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1406b2da0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1406b2da0

// @f4 0x1406b2db0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1406b2dc0 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1406b2dc0

// @f4 0x1406b2df0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1406b2e00 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406b2e00

// @f4 0x1406b2e00
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406b2e10 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406b2e10

// @f4 0x1406b2e50
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406b2e60 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406b2e60

// @f4 0x1406b2ea0
// BGSPackageProcedureSDM::InitSDM   bgspackageproceduresdm.cpp:79
namespace f4m_1406b2eb0 {
struct FixedString { const char* text; };
struct Creator { const void* dispatch; };
struct Entry { FixedString key; Creator* creator; Entry* next; };
struct KeyPolicy {};
template <size_t Count> struct FactoryMap {
    uint32_t allocationFlags, capacity, freeCount, freeHint;
    const Entry* sentinel;
    Entry inlineEntries[Count];
    Entry* entries;
};
template <size_t Count> struct FactoryRegistry {
    const void* dispatch;
    FactoryMap<Count> factories;
};
extern bool bBGSPackagesAndProceduresInitialized;
FixedString* BSFixedString_ctor(FixedString*, const char*);
void BSFixedString_op_assign(FixedString*, const FixedString*);
void BSFixedString_dtor(FixedString*);
void BSCRC32_GenerateCRC(uint32_t*, const char*, uint32_t);
int atexit_f(void (*)());

inline void SetName(FixedString& name, const char* text) {
    FixedString temporary;
    BSFixedString_op_assign(&name, BSFixedString_ctor(&temporary, text));
    BSFixedString_dtor(&temporary);
}
extern FixedString BGSTypedItem_TypeName;
extern uint32_t DAT_145a03258;
extern Creator regBGSAIWorldLocationRefRadius_f;
void InitSDM_5_destroy_regBGSAIWorldLocationRefRadius();
extern const void* const DAT_142cf05b0[]; // BGSAIWorldLocationRefRadius
extern const void* const DAT_142cf05d0[]; // BGSAIWorldLocationRefRadius
FactoryRegistry<16>* BSTSingletonImplicit_QInstance();
bool BSTScatterTableKernel_SetAt(FactoryMap<16>*, Entry*, uint32_t, const FixedString&, Creator* const&, const KeyPolicy&);
void BSTScatterTableBase_Rehash(FactoryMap<16>*);
extern FixedString BGSTypedItem_TypeName_2;
extern Creator regBGSAIWorldLocationPointRadius_f;
void InitSDM_5_destroy_regBGSAIWorldLocationPointRadius();
extern const void* const DAT_142cf0618[]; // BGSAIWorldLocationPointRadius
extern const void* const DAT_142cf0638[]; // BGSAIWorldLocationPointRadius
extern FixedString BGSTypedItem_TypeName_3;
extern Creator regBGSAIWorldLocationInteriorCell_f;
void InitSDM_5_destroy_regBGSAIWorldLocationInteriorCell();
extern const void* const DAT_142cf0680[]; // BGSAIWorldLocationInteriorCell
extern const void* const DAT_142cf06a0[]; // BGSAIWorldLocationInteriorCell
extern FixedString BGSTypedItem_TypeName_4;
extern Creator regBGSAIWorldLocationPrimitive_f;
void InitSDM_5_destroy_regBGSAIWorldLocationPrimitive();
extern const void* const DAT_142cf06e8[]; // BGSAIWorldLocationPrimitive
extern const void* const DAT_142cf0708[]; // BGSAIWorldLocationPrimitive
extern Creator* BGSAIWorldLocationRefRadius_LocFactory;
extern Creator* BGSAIWorldLocationPointRadius_LocFactory;
extern Creator* BGSAIWorldLocationInteriorCell_LocFactory;
extern Creator* BGSAIWorldLocationPrimitive_LocFactory;
void RegisterPackageDataTopicFactory();
extern FixedString BGSTypedItem_TypeName_5;
extern Creator regBGSProcedureTreeProcedure_f;
void InitSDM_5_destroy_regBGSProcedureTreeProcedure();
extern const void* const DAT_142cf0778[]; // BGSProcedureTreeProcedure
extern const void* const DAT_142cf0798[]; // BGSProcedureTreeProcedure
FactoryRegistry<32>* BSTSingletonImplicit_QInstance_2();
bool BSTScatterTableKernel_SetAt_2(FactoryMap<32>*, Entry*, uint32_t, const FixedString&, Creator* const&, const KeyPolicy&);
void BSTScatterTableBase_Rehash_2(FactoryMap<32>*);
extern FixedString BGSTypedItem_TypeName_6;
extern Creator regBGSProcedureTreeSequence_f;
void InitSDM_5_destroy_regBGSProcedureTreeSequence();
extern const void* const DAT_142cf07e8[]; // BGSProcedureTreeSequence
extern const void* const DAT_142cf0808[]; // BGSProcedureTreeSequence
extern FixedString BGSTypedItem_TypeName_7;
extern Creator regBGSProcedureTreeStacked_f;
void InitSDM_5_destroy_regBGSProcedureTreeStacked();
extern const void* const DAT_142cf0850[]; // BGSProcedureTreeStacked
extern const void* const DAT_142cf0870[]; // BGSProcedureTreeStacked
extern FixedString BGSTypedItem_TypeName_8;
extern Creator regBGSProcedureTreeSimultaneous_f;
void InitSDM_5_destroy_regBGSProcedureTreeSimultaneous();
extern const void* const DAT_142cf08c0[]; // BGSProcedureTreeSimultaneous
extern const void* const DAT_142cf08e0[]; // BGSProcedureTreeSimultaneous
extern FixedString BGSTypedItem_TypeName_9;
extern Creator regBGSProcedureTreeRandom_f;
void InitSDM_5_destroy_regBGSProcedureTreeRandom();
extern const void* const DAT_142cf0928[]; // BGSProcedureTreeRandom
extern const void* const DAT_142cf0948[]; // BGSProcedureTreeRandom
void RegisterProcedureAcquireFactory();
void RegisterProcedureActivateFactory();
void RegisterProcedureDialogueFactory();
void RegisterProcedureDialogueActivateFactory();
void RegisterProcedureDoneFactory();
void RegisterProcedureEatFactory();
void RegisterProcedureEscortFactory();
void RegisterProcedureFindFactory();
void RegisterProcedureFleeFactory();
void RegisterProcedureFlightGrabFactory();
void RegisterProcedureFollowFactory();
void RegisterProcedureFollowToFactory();
void RegisterProcedureForceGreetFactory();
void RegisterProcedureGuardFactory();
void RegisterProcedureGuardAreaFactory();
void RegisterProcedureHeadtrackFactory();
void RegisterProcedureHoldPositionFactory();
void RegisterProcedureHoverFactory();
void RegisterProcedureKeepAnEyeOnFactory();
void RegisterProcedureLockFactory();
void RegisterProcedureOrbitFactory();
void RegisterProcedurePatrolFactory();
void RegisterProcedurePlayIdleFactory();
void BGSProcedurePursue_InitSDM();
void RegisterProcedureSandboxFactory();
void RegisterProcedureSayFactory();
void RegisterProcedureSitFactory();
void RegisterProcedureSleepFactory();
void RegisterProcedureStayAwayFactory();
void RegisterProcedureTravelFactory();
void RegisterProcedureUnlockFactory();
void RegisterProcedureUseIdleMarkerFactory();
void RegisterProcedureUseMagicFactory();
void RegisterProcedureUseWeaponFactory();
void RegisterProcedureWanderFactory();
void RegisterProcedureWaitFactory();
void RegisterProcedureRangeFactory();
extern FixedString BGSTypedItem_TypeName_10;
extern Creator regBGSProcedureTreeSequenceExecState_f;
void InitSDM_5_destroy_regBGSProcedureTreeSequenceExecState();
extern const void* const DAT_142cf09a8[]; // BGSProcedureTreeSequenceExecState
extern const void* const DAT_142cf09c8[]; // BGSProcedureTreeSequenceExecState
FactoryRegistry<256>* BSTSingletonImplicit_QInstance_3();
bool BSTScatterTableKernel_SetAt_3(FactoryMap<256>*, Entry*, uint32_t, const FixedString&, Creator* const&, const KeyPolicy&);
void BSTScatterTableBase_Rehash_3(FactoryMap<256>*);
extern FixedString BGSTypedItem_TypeName_11;
extern Creator regBGSProcedureTreeStackedExecState_f;
void InitSDM_5_destroy_regBGSProcedureTreeStackedExecState();
extern const void* const DAT_142cf0a08[]; // BGSProcedureTreeStackedExecState
extern const void* const DAT_142cf0a28[]; // BGSProcedureTreeStackedExecState
extern FixedString BGSTypedItem_TypeName_12;
extern Creator regBGSProcedureTreeSimultaneousExecState_f;
void InitSDM_5_destroy_regBGSProcedureTreeSimultaneousExecState();
extern const void* const DAT_142cf0a68[]; // BGSProcedureTreeSimultaneousExecState
extern const void* const DAT_142cf0a88[]; // BGSProcedureTreeSimultaneousExecState
extern FixedString BGSTypedItem_TypeName_13;
extern Creator regBGSProcedureTreeRandomExecState_f;
void InitSDM_5_destroy_regBGSProcedureTreeRandomExecState();
extern const void* const DAT_142cf0ac8[]; // BGSProcedureTreeRandomExecState
extern const void* const DAT_142cf0ae8[]; // BGSProcedureTreeRandomExecState
extern FixedString BGSTypedItem_TypeName_14;
extern Creator regBGSProcedureAcquireExecState_f;
void InitSDM_5_destroy_regBGSProcedureAcquireExecState();
extern const void* const DAT_142cf0b30[]; // BGSProcedureAcquireExecState
extern const void* const DAT_142cf0b50[]; // BGSProcedureAcquireExecState
extern FixedString BGSTypedItem_TypeName_15;
extern Creator regBGSProcedureActivateExecState_f;
void InitSDM_5_destroy_regBGSProcedureActivateExecState();
extern const void* const DAT_142cf0b90[]; // BGSProcedureActivateExecState
extern const void* const DAT_142cf0bb0[]; // BGSProcedureActivateExecState
extern FixedString BGSTypedItem_TypeName_16;
extern Creator regBGSProcedureDialogueActivateExecState_f;
void InitSDM_5_destroy_regBGSProcedureDialogueActivateExecState();
extern const void* const DAT_142cf0c08[]; // BGSProcedureDialogueActivateExecState
extern const void* const DAT_142cf0c28[]; // BGSProcedureDialogueActivateExecState
extern FixedString BGSTypedItem_TypeName_17;
extern Creator regBGSProcedureDialogueExecState_f;
void InitSDM_5_destroy_regBGSProcedureDialogueExecState();
extern const void* const DAT_142cf0c78[]; // BGSProcedureDialogueExecState
extern const void* const DAT_142cf0c98[]; // BGSProcedureDialogueExecState
extern FixedString BGSTypedItem_TypeName_18;
extern Creator regBGSProcedureDoneExecState_f;
void InitSDM_5_destroy_regBGSProcedureDoneExecState();
extern const void* const DAT_142cf0cd8[]; // BGSProcedureDoneExecState
extern const void* const DAT_142cf0cf8[]; // BGSProcedureDoneExecState
extern FixedString BGSTypedItem_TypeName_19;
extern Creator regBGSProcedureEatExecState_f;
void InitSDM_5_destroy_regBGSProcedureEatExecState();
extern const void* const DAT_142cf0d40[]; // BGSProcedureEatExecState
extern const void* const DAT_142cf0d60[]; // BGSProcedureEatExecState
extern FixedString BGSTypedItem_TypeName_20;
extern Creator regBGSProcedureEscortExecState_f;
void InitSDM_5_destroy_regBGSProcedureEscortExecState();
extern const void* const DAT_142cf0da8[]; // BGSProcedureEscortExecState
extern const void* const DAT_142cf0dc8[]; // BGSProcedureEscortExecState
extern FixedString BGSTypedItem_TypeName_21;
extern Creator regBGSProcedureFindExecState_f;
void InitSDM_5_destroy_regBGSProcedureFindExecState();
extern const void* const DAT_142cf0e10[]; // BGSProcedureFindExecState
extern const void* const DAT_142cf0e30[]; // BGSProcedureFindExecState
extern FixedString BGSTypedItem_TypeName_22;
extern Creator regBGSProcedureFleeExecState_f;
void InitSDM_5_destroy_regBGSProcedureFleeExecState();
extern const void* const DAT_142cf0e70[]; // BGSProcedureFleeExecState
extern const void* const DAT_142cf0e90[]; // BGSProcedureFleeExecState
extern FixedString BGSTypedItem_TypeName_23;
extern Creator regBGSProcedureFlightGrabExecState_f;
void InitSDM_5_destroy_regBGSProcedureFlightGrabExecState();
extern const void* const DAT_142cf0ee0[]; // BGSProcedureFlightGrabExecState
extern const void* const DAT_142cf0f00[]; // BGSProcedureFlightGrabExecState
extern FixedString BGSTypedItem_TypeName_24;
extern Creator regBGSProcedureFollowExecState_f;
void InitSDM_5_destroy_regBGSProcedureFollowExecState();
extern const void* const DAT_142cf0f40[]; // BGSProcedureFollowExecState
extern const void* const DAT_142cf0f60[]; // BGSProcedureFollowExecState
extern FixedString BGSTypedItem_TypeName_25;
extern Creator regBGSProcedureGuardExecState_f;
void InitSDM_5_destroy_regBGSProcedureGuardExecState();
extern const void* const DAT_142cf0fa8[]; // BGSProcedureGuardExecState
extern const void* const DAT_142cf0fc8[]; // BGSProcedureGuardExecState
extern FixedString BGSTypedItem_TypeName_26;
extern Creator regBGSProcedureHeadtrackExecState_f;
void InitSDM_5_destroy_regBGSProcedureHeadtrackExecState();
extern const void* const DAT_142cf1008[]; // BGSProcedureHeadtrackExecState
extern const void* const DAT_142cf1028[]; // BGSProcedureHeadtrackExecState
extern FixedString BGSTypedItem_TypeName_27;
extern Creator regBGSProcedureHoldPositionExecState_f;
void InitSDM_5_destroy_regBGSProcedureHoldPositionExecState();
extern const void* const DAT_142cf1078[]; // BGSProcedureHoldPositionExecState
extern const void* const DAT_142cf1098[]; // BGSProcedureHoldPositionExecState
extern FixedString BGSTypedItem_TypeName_28;
extern Creator regBGSProcedureHoverExecState_f;
void InitSDM_5_destroy_regBGSProcedureHoverExecState();
extern const void* const DAT_142cf10e0[]; // BGSProcedureHoverExecState
extern const void* const DAT_142cf1100[]; // BGSProcedureHoverExecState
extern FixedString BGSTypedItem_TypeName_29;
extern Creator regBGSProcedureKeepAnEyeOnExecState_f;
void InitSDM_5_destroy_regBGSProcedureKeepAnEyeOnExecState();
extern const void* const DAT_142cf1150[]; // BGSProcedureKeepAnEyeOnExecState
extern const void* const DAT_142cf1170[]; // BGSProcedureKeepAnEyeOnExecState
extern FixedString BGSTypedItem_TypeName_30;
extern Creator regBGSProcedureLockUnlockExecState_f;
void InitSDM_5_destroy_regBGSProcedureLockUnlockExecState();
extern const void* const DAT_142cf11c0[]; // BGSProcedureLockUnlockExecState
extern const void* const DAT_142cf11e0[]; // BGSProcedureLockUnlockExecState
void BSTScatterTableBase_SetAtImpl(FactoryMap<256>*, const FixedString&, Creator* const&);
extern FixedString BGSTypedItem_TypeName_31;
extern Creator regBGSProcedureOrbitExecState_f;
void InitSDM_5_destroy_regBGSProcedureOrbitExecState();
extern const void* const DAT_142cf1228[]; // BGSProcedureOrbitExecState
extern const void* const DAT_142cf1248[]; // BGSProcedureOrbitExecState
extern FixedString BGSTypedItem_TypeName_32;
extern Creator regBGSProcedurePatrolExecState_f;
void InitSDM_5_destroy_regBGSProcedurePatrolExecState();
extern const void* const DAT_142cf1290[]; // BGSProcedurePatrolExecState
extern const void* const DAT_142cf12b0[]; // BGSProcedurePatrolExecState
extern FixedString BGSTypedItem_TypeName_33;
extern uint32_t DAT_145a03360;
extern Creator regBGSProcedurePlayIdleExecState_f;
void InitSDM_5_destroy_regBGSProcedurePlayIdleExecState();
extern const void* const DAT_142cf12f0[]; // BGSProcedurePlayIdleExecState
extern const void* const DAT_142cf1310[]; // BGSProcedurePlayIdleExecState
extern FixedString BGSTypedItem_TypeName_34;
extern Creator regBGSProcedureSandboxExecState_f;
void InitSDM_5_destroy_regBGSProcedureSandboxExecState();
extern const void* const DAT_142cf1358[]; // BGSProcedureSandboxExecState
extern const void* const DAT_142cf1378[]; // BGSProcedureSandboxExecState
extern FixedString BGSTypedItem_TypeName_35;
extern Creator regBGSProcedureSayExecState_f;
void InitSDM_5_destroy_regBGSProcedureSayExecState();
extern const void* const DAT_142cf13b8[]; // BGSProcedureSayExecState
extern const void* const DAT_142cf13d8[]; // BGSProcedureSayExecState
extern FixedString BGSTypedItem_TypeName_36;
extern Creator regBGSProcedureSitSleepExecState_f;
void InitSDM_5_destroy_regBGSProcedureSitSleepExecState();
extern const void* const DAT_142cf1428[]; // BGSProcedureSitSleepExecState
extern const void* const DAT_142cf1448[]; // BGSProcedureSitSleepExecState
extern FixedString BGSTypedItem_TypeName_37;
extern Creator regBGSProcedureStayAwayExecState_f;
void InitSDM_5_destroy_regBGSProcedureStayAwayExecState();
extern const void* const DAT_142cf1488[]; // BGSProcedureStayAwayExecState
extern const void* const DAT_142cf14a8[]; // BGSProcedureStayAwayExecState
extern FixedString BGSTypedItem_TypeName_38;
extern Creator regBGSProcedureTravelExecState_f;
void InitSDM_5_destroy_regBGSProcedureTravelExecState();
extern const void* const DAT_142cf14e8[]; // BGSProcedureTravelExecState
extern const void* const DAT_142cf1508[]; // BGSProcedureTravelExecState
extern FixedString BGSTypedItem_TypeName_39;
extern Creator regBGSProcedureUseIdleMarkerExecState_f;
void InitSDM_5_destroy_regBGSProcedureUseIdleMarkerExecState();
extern const void* const DAT_142cf1558[]; // BGSProcedureUseIdleMarkerExecState
extern const void* const DAT_142cf1578[]; // BGSProcedureUseIdleMarkerExecState
extern FixedString BGSTypedItem_TypeName_40;
extern Creator regBGSProcedureUseMagicExecState_f;
void InitSDM_5_destroy_regBGSProcedureUseMagicExecState();
extern const void* const DAT_142cf15c8[]; // BGSProcedureUseMagicExecState
extern const void* const DAT_142cf15e8[]; // BGSProcedureUseMagicExecState
extern FixedString BGSTypedItem_TypeName_41;
extern Creator regBGSProcedureUseWeaponExecState_f;
void InitSDM_5_destroy_regBGSProcedureUseWeaponExecState();
extern const void* const DAT_142cf1628[]; // BGSProcedureUseWeaponExecState
extern const void* const DAT_142cf1648[]; // BGSProcedureUseWeaponExecState
extern FixedString BGSTypedItem_TypeName_42;
extern Creator regBGSProcedureWaitExecState_f;
void InitSDM_5_destroy_regBGSProcedureWaitExecState();
extern const void* const DAT_142cf1688[]; // BGSProcedureWaitExecState
extern const void* const DAT_142cf16a8[]; // BGSProcedureWaitExecState
extern FixedString BGSTypedItem_TypeName_43;
extern Creator regBGSProcedureWanderExecState_f;
void InitSDM_5_destroy_regBGSProcedureWanderExecState();
extern const void* const DAT_142cf16f0[]; // BGSProcedureWanderExecState
extern const void* const DAT_142cf1710[]; // BGSProcedureWanderExecState
extern FixedString BGSTypedItem_TypeName_44;
extern Creator regBGSProcedureRangeExecState_f;
void InitSDM_5_destroy_regBGSProcedureRangeExecState();
extern const void* const DAT_142cf1750[]; // BGSProcedureRangeExecState
extern const void* const DAT_142cf1770[]; // BGSProcedureRangeExecState

void BGSPackageProcedureSDM_InitSDM() {
    if (!bBGSPackagesAndProceduresInitialized) {
        SetName(BGSTypedItem_TypeName, "LocRef");
        if (!(DAT_145a03258 & 0x1u)) {
            DAT_145a03258 |= 0x1u;
            regBGSAIWorldLocationRefRadius_f.dispatch = DAT_142cf05b0;
            Creator* creator = &regBGSAIWorldLocationRefRadius_f;
            FactoryMap<16>* map = &BSTSingletonImplicit_QInstance()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, BGSTypedItem_TypeName.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, BGSTypedItem_TypeName, creator, policy))
                BSTScatterTableBase_Rehash(map);
            regBGSAIWorldLocationRefRadius_f.dispatch = DAT_142cf05d0;
            atexit_f(InitSDM_5_destroy_regBGSAIWorldLocationRefRadius);
        }
        SetName(BGSTypedItem_TypeName_2, "LocPt");
        if (!(DAT_145a03258 & 0x2u)) {
            DAT_145a03258 |= 0x2u;
            regBGSAIWorldLocationPointRadius_f.dispatch = DAT_142cf0618;
            Creator* creator = &regBGSAIWorldLocationPointRadius_f;
            FactoryMap<16>* map = &BSTSingletonImplicit_QInstance()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, BGSTypedItem_TypeName_2.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, BGSTypedItem_TypeName_2, creator, policy))
                BSTScatterTableBase_Rehash(map);
            regBGSAIWorldLocationPointRadius_f.dispatch = DAT_142cf0638;
            atexit_f(InitSDM_5_destroy_regBGSAIWorldLocationPointRadius);
        }
        SetName(BGSTypedItem_TypeName_3, "LocCell");
        if (!(DAT_145a03258 & 0x4u)) {
            DAT_145a03258 |= 0x4u;
            regBGSAIWorldLocationInteriorCell_f.dispatch = DAT_142cf0680;
            Creator* creator = &regBGSAIWorldLocationInteriorCell_f;
            FactoryMap<16>* map = &BSTSingletonImplicit_QInstance()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, BGSTypedItem_TypeName_3.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, BGSTypedItem_TypeName_3, creator, policy))
                BSTScatterTableBase_Rehash(map);
            regBGSAIWorldLocationInteriorCell_f.dispatch = DAT_142cf06a0;
            atexit_f(InitSDM_5_destroy_regBGSAIWorldLocationInteriorCell);
        }
        SetName(BGSTypedItem_TypeName_4, "Prim");
        if (!(DAT_145a03258 & 0x8u)) {
            DAT_145a03258 |= 0x8u;
            regBGSAIWorldLocationPrimitive_f.dispatch = DAT_142cf06e8;
            Creator* creator = &regBGSAIWorldLocationPrimitive_f;
            FactoryMap<16>* map = &BSTSingletonImplicit_QInstance()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, BGSTypedItem_TypeName_4.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, BGSTypedItem_TypeName_4, creator, policy))
                BSTScatterTableBase_Rehash(map);
            regBGSAIWorldLocationPrimitive_f.dispatch = DAT_142cf0708;
            atexit_f(InitSDM_5_destroy_regBGSAIWorldLocationPrimitive);
        }
        BGSAIWorldLocationRefRadius_LocFactory = &regBGSAIWorldLocationRefRadius_f;
        BGSAIWorldLocationPointRadius_LocFactory = &regBGSAIWorldLocationPointRadius_f;
        BGSAIWorldLocationInteriorCell_LocFactory = &regBGSAIWorldLocationInteriorCell_f;
        BGSAIWorldLocationPrimitive_LocFactory = &regBGSAIWorldLocationPrimitive_f;
        RegisterPackageDataTopicFactory();
        SetName(BGSTypedItem_TypeName_5, "Procedure");
        if (!(DAT_145a03258 & 0x10u)) {
            DAT_145a03258 |= 0x10u;
            regBGSProcedureTreeProcedure_f.dispatch = DAT_142cf0778;
            Creator* creator = &regBGSProcedureTreeProcedure_f;
            FactoryMap<32>* map = &BSTSingletonImplicit_QInstance_2()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, BGSTypedItem_TypeName_5.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, BGSTypedItem_TypeName_5, creator, policy))
                BSTScatterTableBase_Rehash_2(map);
            regBGSProcedureTreeProcedure_f.dispatch = DAT_142cf0798;
            atexit_f(InitSDM_5_destroy_regBGSProcedureTreeProcedure);
        }
        SetName(BGSTypedItem_TypeName_6, "Sequence");
        if (!(DAT_145a03258 & 0x20u)) {
            DAT_145a03258 |= 0x20u;
            regBGSProcedureTreeSequence_f.dispatch = DAT_142cf07e8;
            Creator* creator = &regBGSProcedureTreeSequence_f;
            FactoryMap<32>* map = &BSTSingletonImplicit_QInstance_2()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, BGSTypedItem_TypeName_6.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, BGSTypedItem_TypeName_6, creator, policy))
                BSTScatterTableBase_Rehash_2(map);
            regBGSProcedureTreeSequence_f.dispatch = DAT_142cf0808;
            atexit_f(InitSDM_5_destroy_regBGSProcedureTreeSequence);
        }
        SetName(BGSTypedItem_TypeName_7, "Stacked");
        if (!(DAT_145a03258 & 0x40u)) {
            DAT_145a03258 |= 0x40u;
            regBGSProcedureTreeStacked_f.dispatch = DAT_142cf0850;
            Creator* creator = &regBGSProcedureTreeStacked_f;
            FactoryMap<32>* map = &BSTSingletonImplicit_QInstance_2()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, BGSTypedItem_TypeName_7.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, BGSTypedItem_TypeName_7, creator, policy))
                BSTScatterTableBase_Rehash_2(map);
            regBGSProcedureTreeStacked_f.dispatch = DAT_142cf0870;
            atexit_f(InitSDM_5_destroy_regBGSProcedureTreeStacked);
        }
        SetName(BGSTypedItem_TypeName_8, "Simultaneous");
        if (!(DAT_145a03258 & 0x80u)) {
            DAT_145a03258 |= 0x80u;
            regBGSProcedureTreeSimultaneous_f.dispatch = DAT_142cf08c0;
            Creator* creator = &regBGSProcedureTreeSimultaneous_f;
            FactoryMap<32>* map = &BSTSingletonImplicit_QInstance_2()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, BGSTypedItem_TypeName_8.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, BGSTypedItem_TypeName_8, creator, policy))
                BSTScatterTableBase_Rehash_2(map);
            regBGSProcedureTreeSimultaneous_f.dispatch = DAT_142cf08e0;
            atexit_f(InitSDM_5_destroy_regBGSProcedureTreeSimultaneous);
        }
        SetName(BGSTypedItem_TypeName_9, "Random");
        if (!(DAT_145a03258 & 0x100u)) {
            DAT_145a03258 |= 0x100u;
            regBGSProcedureTreeRandom_f.dispatch = DAT_142cf0928;
            Creator* creator = &regBGSProcedureTreeRandom_f;
            FactoryMap<32>* map = &BSTSingletonImplicit_QInstance_2()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, BGSTypedItem_TypeName_9.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, BGSTypedItem_TypeName_9, creator, policy))
                BSTScatterTableBase_Rehash_2(map);
            regBGSProcedureTreeRandom_f.dispatch = DAT_142cf0948;
            atexit_f(InitSDM_5_destroy_regBGSProcedureTreeRandom);
        }
        RegisterProcedureAcquireFactory();
        RegisterProcedureActivateFactory();
        RegisterProcedureDialogueFactory();
        RegisterProcedureDialogueActivateFactory();
        RegisterProcedureDoneFactory();
        RegisterProcedureEatFactory();
        RegisterProcedureEscortFactory();
        RegisterProcedureFindFactory();
        RegisterProcedureFleeFactory();
        RegisterProcedureFlightGrabFactory();
        RegisterProcedureFollowFactory();
        RegisterProcedureFollowToFactory();
        RegisterProcedureForceGreetFactory();
        RegisterProcedureGuardFactory();
        RegisterProcedureGuardAreaFactory();
        RegisterProcedureHeadtrackFactory();
        RegisterProcedureHoldPositionFactory();
        RegisterProcedureHoverFactory();
        RegisterProcedureKeepAnEyeOnFactory();
        RegisterProcedureLockFactory();
        RegisterProcedureOrbitFactory();
        RegisterProcedurePatrolFactory();
        RegisterProcedurePlayIdleFactory();
        BGSProcedurePursue_InitSDM();
        RegisterProcedureSandboxFactory();
        RegisterProcedureSayFactory();
        RegisterProcedureSitFactory();
        RegisterProcedureSleepFactory();
        RegisterProcedureStayAwayFactory();
        RegisterProcedureTravelFactory();
        RegisterProcedureUnlockFactory();
        RegisterProcedureUseIdleMarkerFactory();
        RegisterProcedureUseMagicFactory();
        RegisterProcedureUseWeaponFactory();
        RegisterProcedureWanderFactory();
        RegisterProcedureWaitFactory();
        RegisterProcedureRangeFactory();
        SetName(BGSTypedItem_TypeName_10, "Sequence");
        if (!(DAT_145a03258 & 0x200u)) {
            DAT_145a03258 |= 0x200u;
            regBGSProcedureTreeSequenceExecState_f.dispatch = DAT_142cf09a8;
            Creator* creator = &regBGSProcedureTreeSequenceExecState_f;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_3()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, BGSTypedItem_TypeName_10.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, BGSTypedItem_TypeName_10, creator, policy))
                BSTScatterTableBase_Rehash_3(map);
            regBGSProcedureTreeSequenceExecState_f.dispatch = DAT_142cf09c8;
            atexit_f(InitSDM_5_destroy_regBGSProcedureTreeSequenceExecState);
        }
        SetName(BGSTypedItem_TypeName_11, "Stacked");
        if (!(DAT_145a03258 & 0x400u)) {
            DAT_145a03258 |= 0x400u;
            regBGSProcedureTreeStackedExecState_f.dispatch = DAT_142cf0a08;
            Creator* creator = &regBGSProcedureTreeStackedExecState_f;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_3()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, BGSTypedItem_TypeName_11.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, BGSTypedItem_TypeName_11, creator, policy))
                BSTScatterTableBase_Rehash_3(map);
            regBGSProcedureTreeStackedExecState_f.dispatch = DAT_142cf0a28;
            atexit_f(InitSDM_5_destroy_regBGSProcedureTreeStackedExecState);
        }
        SetName(BGSTypedItem_TypeName_12, "Simultaneous");
        if (!(DAT_145a03258 & 0x800u)) {
            DAT_145a03258 |= 0x800u;
            regBGSProcedureTreeSimultaneousExecState_f.dispatch = DAT_142cf0a68;
            Creator* creator = &regBGSProcedureTreeSimultaneousExecState_f;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_3()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, BGSTypedItem_TypeName_12.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, BGSTypedItem_TypeName_12, creator, policy))
                BSTScatterTableBase_Rehash_3(map);
            regBGSProcedureTreeSimultaneousExecState_f.dispatch = DAT_142cf0a88;
            atexit_f(InitSDM_5_destroy_regBGSProcedureTreeSimultaneousExecState);
        }
        SetName(BGSTypedItem_TypeName_13, "Random");
        if (!(DAT_145a03258 & 0x1000u)) {
            DAT_145a03258 |= 0x1000u;
            regBGSProcedureTreeRandomExecState_f.dispatch = DAT_142cf0ac8;
            Creator* creator = &regBGSProcedureTreeRandomExecState_f;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_3()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, BGSTypedItem_TypeName_13.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, BGSTypedItem_TypeName_13, creator, policy))
                BSTScatterTableBase_Rehash_3(map);
            regBGSProcedureTreeRandomExecState_f.dispatch = DAT_142cf0ae8;
            atexit_f(InitSDM_5_destroy_regBGSProcedureTreeRandomExecState);
        }
        SetName(BGSTypedItem_TypeName_14, "Acquire");
        if (!(DAT_145a03258 & 0x2000u)) {
            DAT_145a03258 |= 0x2000u;
            regBGSProcedureAcquireExecState_f.dispatch = DAT_142cf0b30;
            Creator* creator = &regBGSProcedureAcquireExecState_f;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_3()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, BGSTypedItem_TypeName_14.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, BGSTypedItem_TypeName_14, creator, policy))
                BSTScatterTableBase_Rehash_3(map);
            regBGSProcedureAcquireExecState_f.dispatch = DAT_142cf0b50;
            atexit_f(InitSDM_5_destroy_regBGSProcedureAcquireExecState);
        }
        SetName(BGSTypedItem_TypeName_15, "Activate");
        if (!(DAT_145a03258 & 0x4000u)) {
            DAT_145a03258 |= 0x4000u;
            regBGSProcedureActivateExecState_f.dispatch = DAT_142cf0b90;
            Creator* creator = &regBGSProcedureActivateExecState_f;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_3()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, BGSTypedItem_TypeName_15.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, BGSTypedItem_TypeName_15, creator, policy))
                BSTScatterTableBase_Rehash_3(map);
            regBGSProcedureActivateExecState_f.dispatch = DAT_142cf0bb0;
            atexit_f(InitSDM_5_destroy_regBGSProcedureActivateExecState);
        }
        SetName(BGSTypedItem_TypeName_16, "DialogueActivate");
        if (!(DAT_145a03258 & 0x8000u)) {
            DAT_145a03258 |= 0x8000u;
            regBGSProcedureDialogueActivateExecState_f.dispatch = DAT_142cf0c08;
            Creator* creator = &regBGSProcedureDialogueActivateExecState_f;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_3()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, BGSTypedItem_TypeName_16.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, BGSTypedItem_TypeName_16, creator, policy))
                BSTScatterTableBase_Rehash_3(map);
            regBGSProcedureDialogueActivateExecState_f.dispatch = DAT_142cf0c28;
            atexit_f(InitSDM_5_destroy_regBGSProcedureDialogueActivateExecState);
        }
        SetName(BGSTypedItem_TypeName_17, "Dialogue");
        if (!(DAT_145a03258 & 0x10000u)) {
            DAT_145a03258 |= 0x10000u;
            regBGSProcedureDialogueExecState_f.dispatch = DAT_142cf0c78;
            Creator* creator = &regBGSProcedureDialogueExecState_f;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_3()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, BGSTypedItem_TypeName_17.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, BGSTypedItem_TypeName_17, creator, policy))
                BSTScatterTableBase_Rehash_3(map);
            regBGSProcedureDialogueExecState_f.dispatch = DAT_142cf0c98;
            atexit_f(InitSDM_5_destroy_regBGSProcedureDialogueExecState);
        }
        SetName(BGSTypedItem_TypeName_18, "Done");
        if (!(DAT_145a03258 & 0x20000u)) {
            DAT_145a03258 |= 0x20000u;
            regBGSProcedureDoneExecState_f.dispatch = DAT_142cf0cd8;
            Creator* creator = &regBGSProcedureDoneExecState_f;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_3()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, BGSTypedItem_TypeName_18.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, BGSTypedItem_TypeName_18, creator, policy))
                BSTScatterTableBase_Rehash_3(map);
            regBGSProcedureDoneExecState_f.dispatch = DAT_142cf0cf8;
            atexit_f(InitSDM_5_destroy_regBGSProcedureDoneExecState);
        }
        SetName(BGSTypedItem_TypeName_19, "Eat");
        if (!(DAT_145a03258 & 0x40000u)) {
            DAT_145a03258 |= 0x40000u;
            regBGSProcedureEatExecState_f.dispatch = DAT_142cf0d40;
            Creator* creator = &regBGSProcedureEatExecState_f;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_3()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, BGSTypedItem_TypeName_19.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, BGSTypedItem_TypeName_19, creator, policy))
                BSTScatterTableBase_Rehash_3(map);
            regBGSProcedureEatExecState_f.dispatch = DAT_142cf0d60;
            atexit_f(InitSDM_5_destroy_regBGSProcedureEatExecState);
        }
        SetName(BGSTypedItem_TypeName_20, "Escort");
        if (!(DAT_145a03258 & 0x80000u)) {
            DAT_145a03258 |= 0x80000u;
            regBGSProcedureEscortExecState_f.dispatch = DAT_142cf0da8;
            Creator* creator = &regBGSProcedureEscortExecState_f;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_3()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, BGSTypedItem_TypeName_20.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, BGSTypedItem_TypeName_20, creator, policy))
                BSTScatterTableBase_Rehash_3(map);
            regBGSProcedureEscortExecState_f.dispatch = DAT_142cf0dc8;
            atexit_f(InitSDM_5_destroy_regBGSProcedureEscortExecState);
        }
        SetName(BGSTypedItem_TypeName_21, "Find");
        if (!(DAT_145a03258 & 0x100000u)) {
            DAT_145a03258 |= 0x100000u;
            regBGSProcedureFindExecState_f.dispatch = DAT_142cf0e10;
            Creator* creator = &regBGSProcedureFindExecState_f;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_3()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, BGSTypedItem_TypeName_21.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, BGSTypedItem_TypeName_21, creator, policy))
                BSTScatterTableBase_Rehash_3(map);
            regBGSProcedureFindExecState_f.dispatch = DAT_142cf0e30;
            atexit_f(InitSDM_5_destroy_regBGSProcedureFindExecState);
        }
        SetName(BGSTypedItem_TypeName_22, "Flee");
        if (!(DAT_145a03258 & 0x200000u)) {
            DAT_145a03258 |= 0x200000u;
            regBGSProcedureFleeExecState_f.dispatch = DAT_142cf0e70;
            Creator* creator = &regBGSProcedureFleeExecState_f;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_3()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, BGSTypedItem_TypeName_22.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, BGSTypedItem_TypeName_22, creator, policy))
                BSTScatterTableBase_Rehash_3(map);
            regBGSProcedureFleeExecState_f.dispatch = DAT_142cf0e90;
            atexit_f(InitSDM_5_destroy_regBGSProcedureFleeExecState);
        }
        SetName(BGSTypedItem_TypeName_23, "FlightGrab");
        if (!(DAT_145a03258 & 0x400000u)) {
            DAT_145a03258 |= 0x400000u;
            regBGSProcedureFlightGrabExecState_f.dispatch = DAT_142cf0ee0;
            Creator* creator = &regBGSProcedureFlightGrabExecState_f;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_3()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, BGSTypedItem_TypeName_23.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, BGSTypedItem_TypeName_23, creator, policy))
                BSTScatterTableBase_Rehash_3(map);
            regBGSProcedureFlightGrabExecState_f.dispatch = DAT_142cf0f00;
            atexit_f(InitSDM_5_destroy_regBGSProcedureFlightGrabExecState);
        }
        SetName(BGSTypedItem_TypeName_24, "Follow");
        if (!(DAT_145a03258 & 0x800000u)) {
            DAT_145a03258 |= 0x800000u;
            regBGSProcedureFollowExecState_f.dispatch = DAT_142cf0f40;
            Creator* creator = &regBGSProcedureFollowExecState_f;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_3()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, BGSTypedItem_TypeName_24.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, BGSTypedItem_TypeName_24, creator, policy))
                BSTScatterTableBase_Rehash_3(map);
            regBGSProcedureFollowExecState_f.dispatch = DAT_142cf0f60;
            atexit_f(InitSDM_5_destroy_regBGSProcedureFollowExecState);
        }
        SetName(BGSTypedItem_TypeName_25, "Guard");
        if (!(DAT_145a03258 & 0x1000000u)) {
            DAT_145a03258 |= 0x1000000u;
            regBGSProcedureGuardExecState_f.dispatch = DAT_142cf0fa8;
            Creator* creator = &regBGSProcedureGuardExecState_f;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_3()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, BGSTypedItem_TypeName_25.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, BGSTypedItem_TypeName_25, creator, policy))
                BSTScatterTableBase_Rehash_3(map);
            regBGSProcedureGuardExecState_f.dispatch = DAT_142cf0fc8;
            atexit_f(InitSDM_5_destroy_regBGSProcedureGuardExecState);
        }
        SetName(BGSTypedItem_TypeName_26, "Headtrack");
        if (!(DAT_145a03258 & 0x2000000u)) {
            DAT_145a03258 |= 0x2000000u;
            regBGSProcedureHeadtrackExecState_f.dispatch = DAT_142cf1008;
            Creator* creator = &regBGSProcedureHeadtrackExecState_f;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_3()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, BGSTypedItem_TypeName_26.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, BGSTypedItem_TypeName_26, creator, policy))
                BSTScatterTableBase_Rehash_3(map);
            regBGSProcedureHeadtrackExecState_f.dispatch = DAT_142cf1028;
            atexit_f(InitSDM_5_destroy_regBGSProcedureHeadtrackExecState);
        }
        SetName(BGSTypedItem_TypeName_27, "HoldPosition");
        if (!(DAT_145a03258 & 0x4000000u)) {
            DAT_145a03258 |= 0x4000000u;
            regBGSProcedureHoldPositionExecState_f.dispatch = DAT_142cf1078;
            Creator* creator = &regBGSProcedureHoldPositionExecState_f;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_3()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, BGSTypedItem_TypeName_27.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, BGSTypedItem_TypeName_27, creator, policy))
                BSTScatterTableBase_Rehash_3(map);
            regBGSProcedureHoldPositionExecState_f.dispatch = DAT_142cf1098;
            atexit_f(InitSDM_5_destroy_regBGSProcedureHoldPositionExecState);
        }
        SetName(BGSTypedItem_TypeName_28, "Hover");
        if (!(DAT_145a03258 & 0x8000000u)) {
            DAT_145a03258 |= 0x8000000u;
            regBGSProcedureHoverExecState_f.dispatch = DAT_142cf10e0;
            Creator* creator = &regBGSProcedureHoverExecState_f;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_3()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, BGSTypedItem_TypeName_28.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, BGSTypedItem_TypeName_28, creator, policy))
                BSTScatterTableBase_Rehash_3(map);
            regBGSProcedureHoverExecState_f.dispatch = DAT_142cf1100;
            atexit_f(InitSDM_5_destroy_regBGSProcedureHoverExecState);
        }
        SetName(BGSTypedItem_TypeName_29, "KeepAnEyeOn");
        if (!(DAT_145a03258 & 0x10000000u)) {
            DAT_145a03258 |= 0x10000000u;
            regBGSProcedureKeepAnEyeOnExecState_f.dispatch = DAT_142cf1150;
            Creator* creator = &regBGSProcedureKeepAnEyeOnExecState_f;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_3()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC(&hash, BGSTypedItem_TypeName_29.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, BGSTypedItem_TypeName_29, creator, policy))
                BSTScatterTableBase_Rehash_3(map);
            regBGSProcedureKeepAnEyeOnExecState_f.dispatch = DAT_142cf1170;
            atexit_f(InitSDM_5_destroy_regBGSProcedureKeepAnEyeOnExecState);
        }
        SetName(BGSTypedItem_TypeName_30, "LockUnlock");
        if (!(DAT_145a03258 & 0x20000000u)) {
            DAT_145a03258 |= 0x20000000u;
            regBGSProcedureLockUnlockExecState_f.dispatch = DAT_142cf11c0;
            Creator* creator = &regBGSProcedureLockUnlockExecState_f;
            BSTScatterTableBase_SetAtImpl(&BSTSingletonImplicit_QInstance_3()->factories, BGSTypedItem_TypeName_30, creator);
            regBGSProcedureLockUnlockExecState_f.dispatch = DAT_142cf11e0;
            atexit_f(InitSDM_5_destroy_regBGSProcedureLockUnlockExecState);
        }
        SetName(BGSTypedItem_TypeName_31, "Orbit");
        if (!(DAT_145a03258 & 0x40000000u)) {
            DAT_145a03258 |= 0x40000000u;
            regBGSProcedureOrbitExecState_f.dispatch = DAT_142cf1228;
            Creator* creator = &regBGSProcedureOrbitExecState_f;
            BSTScatterTableBase_SetAtImpl(&BSTSingletonImplicit_QInstance_3()->factories, BGSTypedItem_TypeName_31, creator);
            regBGSProcedureOrbitExecState_f.dispatch = DAT_142cf1248;
            atexit_f(InitSDM_5_destroy_regBGSProcedureOrbitExecState);
        }
        SetName(BGSTypedItem_TypeName_32, "Patrol");
        if (!(DAT_145a03258 & 0x80000000u)) {
            DAT_145a03258 |= 0x80000000u;
            regBGSProcedurePatrolExecState_f.dispatch = DAT_142cf1290;
            Creator* creator = &regBGSProcedurePatrolExecState_f;
            BSTScatterTableBase_SetAtImpl(&BSTSingletonImplicit_QInstance_3()->factories, BGSTypedItem_TypeName_32, creator);
            regBGSProcedurePatrolExecState_f.dispatch = DAT_142cf12b0;
            atexit_f(InitSDM_5_destroy_regBGSProcedurePatrolExecState);
        }
        SetName(BGSTypedItem_TypeName_33, "PlayIdle");
        if (!(DAT_145a03360 & 0x1u)) {
            DAT_145a03360 |= 0x1u;
            regBGSProcedurePlayIdleExecState_f.dispatch = DAT_142cf12f0;
            Creator* creator = &regBGSProcedurePlayIdleExecState_f;
            BSTScatterTableBase_SetAtImpl(&BSTSingletonImplicit_QInstance_3()->factories, BGSTypedItem_TypeName_33, creator);
            regBGSProcedurePlayIdleExecState_f.dispatch = DAT_142cf1310;
            atexit_f(InitSDM_5_destroy_regBGSProcedurePlayIdleExecState);
        }
        SetName(BGSTypedItem_TypeName_34, "Sandbox");
        if (!(DAT_145a03360 & 0x2u)) {
            DAT_145a03360 |= 0x2u;
            regBGSProcedureSandboxExecState_f.dispatch = DAT_142cf1358;
            Creator* creator = &regBGSProcedureSandboxExecState_f;
            BSTScatterTableBase_SetAtImpl(&BSTSingletonImplicit_QInstance_3()->factories, BGSTypedItem_TypeName_34, creator);
            regBGSProcedureSandboxExecState_f.dispatch = DAT_142cf1378;
            atexit_f(InitSDM_5_destroy_regBGSProcedureSandboxExecState);
        }
        SetName(BGSTypedItem_TypeName_35, "Say");
        if (!(DAT_145a03360 & 0x4u)) {
            DAT_145a03360 |= 0x4u;
            regBGSProcedureSayExecState_f.dispatch = DAT_142cf13b8;
            Creator* creator = &regBGSProcedureSayExecState_f;
            BSTScatterTableBase_SetAtImpl(&BSTSingletonImplicit_QInstance_3()->factories, BGSTypedItem_TypeName_35, creator);
            regBGSProcedureSayExecState_f.dispatch = DAT_142cf13d8;
            atexit_f(InitSDM_5_destroy_regBGSProcedureSayExecState);
        }
        SetName(BGSTypedItem_TypeName_36, "SitSleep");
        if (!(DAT_145a03360 & 0x8u)) {
            DAT_145a03360 |= 0x8u;
            regBGSProcedureSitSleepExecState_f.dispatch = DAT_142cf1428;
            Creator* creator = &regBGSProcedureSitSleepExecState_f;
            BSTScatterTableBase_SetAtImpl(&BSTSingletonImplicit_QInstance_3()->factories, BGSTypedItem_TypeName_36, creator);
            regBGSProcedureSitSleepExecState_f.dispatch = DAT_142cf1448;
            atexit_f(InitSDM_5_destroy_regBGSProcedureSitSleepExecState);
        }
        SetName(BGSTypedItem_TypeName_37, "StayAway");
        if (!(DAT_145a03360 & 0x10u)) {
            DAT_145a03360 |= 0x10u;
            regBGSProcedureStayAwayExecState_f.dispatch = DAT_142cf1488;
            Creator* creator = &regBGSProcedureStayAwayExecState_f;
            BSTScatterTableBase_SetAtImpl(&BSTSingletonImplicit_QInstance_3()->factories, BGSTypedItem_TypeName_37, creator);
            regBGSProcedureStayAwayExecState_f.dispatch = DAT_142cf14a8;
            atexit_f(InitSDM_5_destroy_regBGSProcedureStayAwayExecState);
        }
        SetName(BGSTypedItem_TypeName_38, "Travel");
        if (!(DAT_145a03360 & 0x20u)) {
            DAT_145a03360 |= 0x20u;
            regBGSProcedureTravelExecState_f.dispatch = DAT_142cf14e8;
            Creator* creator = &regBGSProcedureTravelExecState_f;
            BSTScatterTableBase_SetAtImpl(&BSTSingletonImplicit_QInstance_3()->factories, BGSTypedItem_TypeName_38, creator);
            regBGSProcedureTravelExecState_f.dispatch = DAT_142cf1508;
            atexit_f(InitSDM_5_destroy_regBGSProcedureTravelExecState);
        }
        SetName(BGSTypedItem_TypeName_39, "UseIdleMarker");
        if (!(DAT_145a03360 & 0x40u)) {
            DAT_145a03360 |= 0x40u;
            regBGSProcedureUseIdleMarkerExecState_f.dispatch = DAT_142cf1558;
            Creator* creator = &regBGSProcedureUseIdleMarkerExecState_f;
            BSTScatterTableBase_SetAtImpl(&BSTSingletonImplicit_QInstance_3()->factories, BGSTypedItem_TypeName_39, creator);
            regBGSProcedureUseIdleMarkerExecState_f.dispatch = DAT_142cf1578;
            atexit_f(InitSDM_5_destroy_regBGSProcedureUseIdleMarkerExecState);
        }
        SetName(BGSTypedItem_TypeName_40, "UseMagic");
        if (!(DAT_145a03360 & 0x80u)) {
            DAT_145a03360 |= 0x80u;
            regBGSProcedureUseMagicExecState_f.dispatch = DAT_142cf15c8;
            Creator* creator = &regBGSProcedureUseMagicExecState_f;
            BSTScatterTableBase_SetAtImpl(&BSTSingletonImplicit_QInstance_3()->factories, BGSTypedItem_TypeName_40, creator);
            regBGSProcedureUseMagicExecState_f.dispatch = DAT_142cf15e8;
            atexit_f(InitSDM_5_destroy_regBGSProcedureUseMagicExecState);
        }
        SetName(BGSTypedItem_TypeName_41, "UseWeapon");
        if (!(DAT_145a03360 & 0x100u)) {
            DAT_145a03360 |= 0x100u;
            regBGSProcedureUseWeaponExecState_f.dispatch = DAT_142cf1628;
            Creator* creator = &regBGSProcedureUseWeaponExecState_f;
            BSTScatterTableBase_SetAtImpl(&BSTSingletonImplicit_QInstance_3()->factories, BGSTypedItem_TypeName_41, creator);
            regBGSProcedureUseWeaponExecState_f.dispatch = DAT_142cf1648;
            atexit_f(InitSDM_5_destroy_regBGSProcedureUseWeaponExecState);
        }
        SetName(BGSTypedItem_TypeName_42, "Wait");
        if (!(DAT_145a03360 & 0x200u)) {
            DAT_145a03360 |= 0x200u;
            regBGSProcedureWaitExecState_f.dispatch = DAT_142cf1688;
            Creator* creator = &regBGSProcedureWaitExecState_f;
            BSTScatterTableBase_SetAtImpl(&BSTSingletonImplicit_QInstance_3()->factories, BGSTypedItem_TypeName_42, creator);
            regBGSProcedureWaitExecState_f.dispatch = DAT_142cf16a8;
            atexit_f(InitSDM_5_destroy_regBGSProcedureWaitExecState);
        }
        SetName(BGSTypedItem_TypeName_43, "Wander");
        if (!(DAT_145a03360 & 0x400u)) {
            DAT_145a03360 |= 0x400u;
            regBGSProcedureWanderExecState_f.dispatch = DAT_142cf16f0;
            Creator* creator = &regBGSProcedureWanderExecState_f;
            BSTScatterTableBase_SetAtImpl(&BSTSingletonImplicit_QInstance_3()->factories, BGSTypedItem_TypeName_43, creator);
            regBGSProcedureWanderExecState_f.dispatch = DAT_142cf1710;
            atexit_f(InitSDM_5_destroy_regBGSProcedureWanderExecState);
        }
        SetName(BGSTypedItem_TypeName_44, "Range");
        if (!(DAT_145a03360 & 0x800u)) {
            DAT_145a03360 |= 0x800u;
            regBGSProcedureRangeExecState_f.dispatch = DAT_142cf1750;
            Creator* creator = &regBGSProcedureRangeExecState_f;
            BSTScatterTableBase_SetAtImpl(&BSTSingletonImplicit_QInstance_3()->factories, BGSTypedItem_TypeName_44, creator);
            regBGSProcedureRangeExecState_f.dispatch = DAT_142cf1770;
            atexit_f(InitSDM_5_destroy_regBGSProcedureRangeExecState);
        }
        bBGSPackagesAndProceduresInitialized = true;
    }
}
}   // namespace f4m_1406b2eb0

// @f4 0x1406b54a0
// BGSPackageProcedureSDM::KillSDM   bgspackageproceduresdm.cpp:201
namespace f4m_1406b54b0 {
extern uint8_t bBGSPackagesAndProceduresInitialized;

void BGSPackageProcedureSDM_KillSDM()
{
    bBGSPackagesAndProceduresInitialized = 0;
}
}   // namespace f4m_1406b54b0

// @f4 0x1406b54b0
// <lambda_132ad914bd85270571d81a76879c1a1b>::<lambda_132ad914bd85270571d81a76879c1a1b>   aiprocess.h:1380
namespace f4m_1406b54c0 {
void* lambda_132ad914_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1406b54c0

// @f4 0x1406b54c0
// <lambda_132ad914bd85270571d81a76879c1a1b>::operator()   aiprocess.h:1380
namespace f4m_1406b54d0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_132ad914_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_1406b54d0

// @f4 0x1406b54f0
// <lambda_180ca4f85e5f45e71d4c8973ed0ea5cc>::operator()   aiprocess.h:1395
namespace f4m_1406b5500 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_180ca4f8_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_1406b5500

// @f4 0x1406b5520
// <lambda_0e0dce735f06cd0371b4d73a6d2248ba>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406b5530 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_0e0dce73_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406b5530

// @f4 0x1406b55a0
// <lambda_84f669c32f0e233ecfca38f4b92275b9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406b55b0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_84f669c3_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406b55b0

// @f4 0x1406b5650
// <lambda_862526aac068ea913910d787dfff2e9c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406b5660 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_862526aa_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406b5660

// @f4 0x1406b5670
// <lambda_862526aac068ea913910d787dfff2e9c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406b5680 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_862526aa(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406b5680

// @f4 0x1406b56c0
// <lambda_cc5fa4047148cd23de12310c4cd3d069>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406b56d0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_cc5fa404_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406b56d0

// @f4 0x1406b5710
// <lambda_cc5fa4047148cd23de12310c4cd3d069>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406b5720 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_cc5fa404(ManagedObject* const& object)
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
}   // namespace f4m_1406b5720

// @f4 0x1406b5790
// <lambda_d1c87defcbff1b88557fd10ede54feeb>::operator()   aiprocess.h:1441
namespace f4m_1406b57a0 {
class TESForm;
class FormEntryArray;

struct FormEntry1406b57a0 {
    TESForm* form;
};

struct FormTypeCollector1406b57a0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add(FormEntryArray* output, const FormEntry1406b57a0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1406b57a0(FormTypeCollector1406b57a0* collector, const FormEntry1406b57a0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1406b57a0

// @f4 0x1406b57d0
// <lambda_b823099a5ffbbae6f8e60016189f9750>::operator()   aiprocess.h:1453
namespace f4m_1406b57e0 {
void BSTArray_Add_2(void* apArg1);

int lambda_b823099a_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1406b57e0

// @f4 0x1406b5810
// <lambda_ed48c094a43ade340af7c8230f76f476>::operator()   aiprocess.h:1441
namespace f4m_1406b5820 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_ed48c094_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406b5820

// @f4 0x1406b5870
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedureTreeExecState> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapB   bstscattertable.h:342
namespace f4m_1406b5880 {
// Hash lookup: walks one bucket chain of 24-byte entries and hands back the
// value of the entry whose key matches.
// src: reasoned name (hash bucket lookup)

struct HashEntry {
    void* key;        // 0x00
    void* value;      // 0x08
    HashEntry* next;  // 0x10
};

struct HashTable {
    uint32_t unk00;       // 0x00
    uint32_t bucketCount; // 0x04
    uint32_t unk08;       // 0x08
    uint32_t unk0c;       // 0x0c
    HashEntry* end;       // 0x10
};

bool BSTScatterTableKernel_GetAt(HashTable* table, HashEntry* buckets, uint32_t hash, void** key, void** out)
{
    HashEntry* found = 0;
    if (buckets != 0) {
        HashEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *out = found->value;
    return ok;
}
}   // namespace f4m_1406b5880

// @f4 0x1406b58e0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedureTreeExecState> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBas   bstscattertable.h:962
namespace f4m_1406b58f0 {
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,
//     IBSTCreator<IProcedureTreeExecState> const *, ...>, 256>::KillTable
// src: PDB 1.10.155

// BSFixedString holds a reference-counted string pointer. // src: PDB 1.10.155
struct KillTableFixedString
{
    const char *data;
};

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedureTreeExecState> const *,
//     BSTScatterTableDefaultKVStorage> // src: PDB 1.10.155
struct KillTableEntry
{
    KillTableFixedString Key; // +0
    const void *Value;        // +8
    KillTableEntry *pNext;    // +0x10
};

// The scatter table base for this instantiation. // src: PDB 1.10.155
struct KillTableScatterTable
{
    char pad_0;
    unsigned int uiSize;     // +4
    unsigned int uiFree;     // +8
    unsigned int uiLastFree; // +0xC
    char pad_10[0x1808];
    KillTableEntry *pTable;  // +0x1818
};

typedef void (__fastcall *KillTableFunctor)(const KillTableFixedString *key, const void *const *value);

void __fastcall BSFixedString_dtor(KillTableFixedString *str); // BSFixedString::~BSFixedString // src: PDB 1.10.155

void __fastcall BSTScatterTableBase_KillTable(KillTableScatterTable *table, KillTableFunctor functor, bool abFreeMemory)
{
    KillTableEntry *pTable = table->pTable;
    if (pTable != nullptr)
    {
        unsigned int i = table->uiSize;
        for (; i != 0; ++pTable)
        {
            --i;
            if (pTable->pNext != nullptr)
            {
                functor(&pTable->Key, &pTable->Value);
                pTable->pNext = nullptr;
                BSFixedString_dtor(&pTable->Key);
            }
        }
        if (abFreeMemory)
        {
            table->uiSize = 0;
            table->pTable = nullptr;
        }
    }
    else
    {
        table->uiSize = 0;
    }
    unsigned int uiSize = table->uiSize;
    table->uiFree = uiSize;
    table->uiLastFree = uiSize;
}
}   // namespace f4m_1406b58f0

// @f4 0x1406b5980
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedureTreeItem> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSF   bstscattertable.h:962
namespace f4m_1406b5990 {
// BSTScatterTableBase_KillTable_2: empties a scatter table keyed by fixed strings that keeps its entries in a fixed block inside the
// table: hands each entry in use (its key and value) to the callback, marks it free and destroys its key; when asked,
// also lets go of the entry block. Every slot is free afterwards. The table is a private stand-in of BSTScatterTable
// (field names after CommonLibF4 BSTHashMap.h); BSFixedString's destructor is bound by name.

class BSFixedString
{
public:
    ~BSFixedString();

    uint8_t unknown000[0x8];
};

class ScatterTable
{
public:
    struct Pair
    {
        BSFixedString key;
        void* value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    typedef void (*EntryCallback)(BSFixedString* key, void** value);

    void BSTScatterTableBase_KillTable_2(EntryCallback callback, bool release);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    unsigned char unknown010[0x308];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_KillTable_2(EntryCallback callback, bool release)
{
    if (entries)
    {
        Entry* entry = entries;
        uint32_t count = capacity;
        while (count--)
        {
            if (entry->next)
            {
                callback(&entry->pair.key, &entry->pair.value);
                entry->next = 0;
                entry->pair.~Pair();
            }
            ++entry;
        }
        if (release)
        {
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeIndex = capacity;
}
}   // namespace f4m_1406b5990

// @f4 0x1406b5a20
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IAIWorldLocation> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSF   bstscattertable.h:438
namespace f4m_1406b5a30 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_1406b5a30
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_1406b5a30* m_next;     // 10

	ScatterEntry_1406b5a30(const BSFixedString& a_key, void* const& a_value, ScatterEntry_1406b5a30* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry(ScatterEntry_1406b5a30* a_entry, ScatterEntry_1406b5a30* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_1406b5a30
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_1406b5a30* m_eolPtr;   // 10

	ScatterEntry_1406b5a30* BSTScatterTableKernel_GetNewEntry(ScatterEntry_1406b5a30* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_1406b5a30* Find(ScatterEntry_1406b5a30* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_1406b5a30* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt(ScatterEntry_1406b5a30* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_1406b5a30::BSTScatterTableKernel_SetAt(ScatterEntry_1406b5a30* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_1406b5a30* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_1406b5a30(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_1406b5a30* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_1406b5a30* freeEntry = BSTScatterTableKernel_GetNewEntry(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_1406b5a30* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_1406b5a30* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_1406b5a30), entry, sizeof(ScatterEntry_1406b5a30));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_1406b5a30

// @f4 0x1406b5b90
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedureTreeExecState> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapB   bstscattertable.h:438
namespace f4m_1406b5ba0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_1406b5ba0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_1406b5ba0* m_next;     // 10

	ScatterEntry_1406b5ba0(const BSFixedString& a_key, void* const& a_value, ScatterEntry_1406b5ba0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_2(ScatterEntry_1406b5ba0* a_entry, ScatterEntry_1406b5ba0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_1406b5ba0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_1406b5ba0* m_eolPtr;   // 10

	ScatterEntry_1406b5ba0* BSTScatterTableKernel_GetNewEntry_2(ScatterEntry_1406b5ba0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_1406b5ba0* Find(ScatterEntry_1406b5ba0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_1406b5ba0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_3(ScatterEntry_1406b5ba0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_1406b5ba0::BSTScatterTableKernel_SetAt_3(ScatterEntry_1406b5ba0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_1406b5ba0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_1406b5ba0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_1406b5ba0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_1406b5ba0* freeEntry = BSTScatterTableKernel_GetNewEntry_2(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_1406b5ba0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_2(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_1406b5ba0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_1406b5ba0), entry, sizeof(ScatterEntry_1406b5ba0));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_2(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_1406b5ba0

// @f4 0x1406b5d00
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedureTreeItem> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<B   bstscattertable.h:438
namespace f4m_1406b5d10 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_1406b5d10
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_1406b5d10* m_next;     // 10

	ScatterEntry_1406b5d10(const BSFixedString& a_key, void* const& a_value, ScatterEntry_1406b5d10* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_3(ScatterEntry_1406b5d10* a_entry, ScatterEntry_1406b5d10* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_1406b5d10
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_1406b5d10* m_eolPtr;   // 10

	ScatterEntry_1406b5d10* BSTScatterTableKernel_GetNewEntry_3(ScatterEntry_1406b5d10* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_1406b5d10* Find(ScatterEntry_1406b5d10* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_1406b5d10* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_2(ScatterEntry_1406b5d10* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_1406b5d10::BSTScatterTableKernel_SetAt_2(ScatterEntry_1406b5d10* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_1406b5d10* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_1406b5d10(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_1406b5d10* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_1406b5d10* freeEntry = BSTScatterTableKernel_GetNewEntry_3(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_1406b5d10* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_3(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_1406b5d10* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_1406b5d10), entry, sizeof(ScatterEntry_1406b5d10));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_3(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_1406b5d10

// @f4 0x1406b5e70
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<IAIWorldLocation> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFix   bstscattertable.h:1058
namespace f4m_1406b5e80 {
// BSCRC32::GenerateCRC // src: PDB 1.10.155
extern "C" void BSCRC32_GenerateCRC(unsigned int* outCRC, const char* str, unsigned int seed);

// BSTScatterTableKernel<...>::SetAt<NoOpPreviousValueFunctor> // src: PDB 1.10.155
extern "C" bool BSTScatterTableKernel_SetAt(void* self, void* pTable, unsigned int hash,
                              const void* key, const void* value, void* previousValue);

// BSTScatterTableBase<...>::Rehash // src: PDB 1.10.155
extern "C" void BSTScatterTableBase_Rehash(void* self);

struct BSFixedString {
    const char* pData;
};

struct ScatterTableBase {
    char pad[0x198];
    void* pTable;
};

// BSTScatterTableBase<...>::SetAtImpl<NoOpPreviousValueFunctor> // src: PDB 1.10.155
bool BSTScatterTableBase_SetAtImpl_2(ScatterTableBase* self, const BSFixedString* aKey,
                   const void* aValue, void* arPreviousValue)
{
    unsigned int crc;
    BSCRC32_GenerateCRC(&crc, aKey->pData, 0);
    unsigned int hash = crc;

    bool result;
    for (result = BSTScatterTableKernel_SetAt(self, self->pTable, hash, aKey, aValue, arPreviousValue);
         !result;
         result = BSTScatterTableKernel_SetAt(self, self->pTable, hash, aKey, aValue, arPreviousValue))
    {
        BSTScatterTableBase_Rehash(self);
    }
    return result;
}
}   // namespace f4m_1406b5e80

// @f4 0x1406b5f10
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedureTreeExecState> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBas   bstscattertable.h:1058
namespace f4m_1406b5f20 {
extern "C" {
void BSCRC32_GenerateCRC(unsigned int* outSlot, void*, unsigned int);
unsigned char BSTScatterTableKernel_SetAt_3(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void BSTScatterTableBase_Rehash_3(void* self);
}

struct EntryOwner_1406b5f20
{
    char pad_0[0x1818];
    void* entryList_1818;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke_1406b5f20(EntryOwner_1406b5f20* self, void** item, void* arg3, void* arg4)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    BSCRC32_GenerateCRC(&slot, *item, 0);
    index = slot;
    result = BSTScatterTableKernel_SetAt_3(self, self->entryList_1818, index, item, arg3, arg4);
    while (result == 0)
    {
        BSTScatterTableBase_Rehash_3(self);
        result = BSTScatterTableKernel_SetAt_3(self, self->entryList_1818, index, item, arg3, arg4);
    }
    return result;
}
}   // namespace f4m_1406b5f20

// @f4 0x1406b5fb0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedureTreeItem> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSF   bstscattertable.h:1058
namespace f4m_1406b5fc0 {
extern "C" {
void BSCRC32_GenerateCRC(unsigned int* outSlot, void*, unsigned int);
unsigned char BSTScatterTableKernel_SetAt_2(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void BSTScatterTableBase_Rehash_2(void* self);
}

struct EntryOwner_1406b5fc0
{
    char pad_0[0x318];
    void* entryList_318;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke_1406b5fc0(EntryOwner_1406b5fc0* self, void** item, void* arg3, void* arg4)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    BSCRC32_GenerateCRC(&slot, *item, 0);
    index = slot;
    result = BSTScatterTableKernel_SetAt_2(self, self->entryList_318, index, item, arg3, arg4);
    while (result == 0)
    {
        BSTScatterTableBase_Rehash_2(self);
        result = BSTScatterTableKernel_SetAt_2(self, self->entryList_318, index, item, arg3, arg4);
    }
    return result;
}
}   // namespace f4m_1406b5fc0

// @f4 0x1406b6050
// AutoRegisterCreator<BGSAIWorldLocationInteriorCell,BGSAIWorldLocationFactory>::AutoRegisterCreator<BGSAIWorldLocationInteriorCell,BGSAIWorldLocationFactory>   bstcreatefactory.h:124
namespace f4m_1406b6060 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationInteriorCell, IAIWorldLocation>, BGSAIWorldLocationFactory>
extern const void* const DAT_142cf0680;
// vtable of AutoRegisterCreator<BGSAIWorldLocationInteriorCell, BGSAIWorldLocationFactory>
extern const void* const DAT_142cf06a0;

class BSFixedString;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl_3(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSAIWorldLocationInteriorCell, BGSAIWorldLocationFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IAIWorldLocation
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSAIWorldLocationInteriorCell(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0680;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_3(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    *creator = &DAT_142cf06a0;
    return creator;
}
}   // namespace f4m_1406b6060

// @f4 0x1406b60a0
// AutoRegisterCreator<BGSAIWorldLocationPointRadius,BGSAIWorldLocationFactory>::AutoRegisterCreator<BGSAIWorldLocationPointRadius,BGSAIWorldLocationFactory>   bstcreatefactory.h:124
namespace f4m_1406b60b0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationPointRadius, IAIWorldLocation>, BGSAIWorldLocationFactory>
extern const void* const DAT_142cf0618;
// vtable of AutoRegisterCreator<BGSAIWorldLocationPointRadius, BGSAIWorldLocationFactory>
extern const void* const DAT_142cf0638;

class BSFixedString;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl_3(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSAIWorldLocationPointRadius, BGSAIWorldLocationFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IAIWorldLocation
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSAIWorldLocationPointRadius(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0618;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_3(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    *creator = &DAT_142cf0638;
    return creator;
}
}   // namespace f4m_1406b60b0

// @f4 0x1406b60f0
// AutoRegisterCreator<BGSAIWorldLocationPrimitive,BGSAIWorldLocationFactory>::AutoRegisterCreator<BGSAIWorldLocationPrimitive,BGSAIWorldLocationFactory>   bstcreatefactory.h:124
namespace f4m_1406b6100 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationPrimitive, IAIWorldLocation>, BGSAIWorldLocationFactory>
extern const void* const DAT_142cf06e8;
// vtable of AutoRegisterCreator<BGSAIWorldLocationPrimitive, BGSAIWorldLocationFactory>
extern const void* const DAT_142cf0708;

class BSFixedString;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl_3(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSAIWorldLocationPrimitive, BGSAIWorldLocationFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IAIWorldLocation
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSAIWorldLocationPrimitive(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf06e8;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_3(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    *creator = &DAT_142cf0708;
    return creator;
}
}   // namespace f4m_1406b6100

// @f4 0x1406b6140
// AutoRegisterCreator<BGSAIWorldLocationRefRadius,BGSAIWorldLocationFactory>::AutoRegisterCreator<BGSAIWorldLocationRefRadius,BGSAIWorldLocationFactory>   bstcreatefactory.h:124
namespace f4m_1406b6150 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationRefRadius, IAIWorldLocation>, BGSAIWorldLocationFactory>
extern const void* const DAT_142cf05b0;
// vtable of AutoRegisterCreator<BGSAIWorldLocationRefRadius, BGSAIWorldLocationFactory>
extern const void* const DAT_142cf05d0;

class BSFixedString;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl_3(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSAIWorldLocationRefRadius, BGSAIWorldLocationFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IAIWorldLocation
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSAIWorldLocationRefRadius(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf05b0;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_3(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    *creator = &DAT_142cf05d0;
    return creator;
}
}   // namespace f4m_1406b6150

// @f4 0x1406b6190
// AutoRegisterCreator<BGSProcedureAcquireExecState,BGSProcedureTreeExecStateFactory>::AutoRegisterCreator<BGSProcedureAcquireExecState,BGSProcedureTreeExecStateFactory>   bstcreatefactory.h:124
namespace f4m_1406b61a0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureAcquireExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0b30;
// vtable of AutoRegisterCreator<BGSProcedureAcquireExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0b50;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_3();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureAcquireExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedureTreeExecState
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureAcquireExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0b30;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance_3()) + 8, key, &self);
    *creator = &DAT_142cf0b50;
    return creator;
}
}   // namespace f4m_1406b61a0

// @f4 0x1406b61e0
// AutoRegisterCreator<BGSProcedureActivateExecState,BGSProcedureTreeExecStateFactory>::AutoRegisterCreator<BGSProcedureActivateExecState,BGSProcedureTreeExecStateFactory>   bstcreatefactory.h:124
namespace f4m_1406b61f0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureActivateExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0b90;
// vtable of AutoRegisterCreator<BGSProcedureActivateExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0bb0;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_3();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureActivateExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedureTreeExecState
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureActivateExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0b90;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance_3()) + 8, key, &self);
    *creator = &DAT_142cf0bb0;
    return creator;
}
}   // namespace f4m_1406b61f0

// @f4 0x1406b6230
// AutoRegisterCreator<BGSProcedureDialogueActivateExecState,BGSProcedureTreeExecStateFactory>::AutoRegisterCreator<BGSProcedureDialogueActivateExecState,BGSProcedureTreeExecStateFactory>   bstcreatefactory.h:124
namespace f4m_1406b6240 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0c08;
// vtable of AutoRegisterCreator<BGSProcedureDialogueActivateExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0c28;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_3();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureDialogueActivateExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedureTreeExecState
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureDialogueActivateExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0c08;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance_3()) + 8, key, &self);
    *creator = &DAT_142cf0c28;
    return creator;
}
}   // namespace f4m_1406b6240

// @f4 0x1406b6280
// AutoRegisterCreator<BGSProcedureDialogueExecState,BGSProcedureTreeExecStateFactory>::AutoRegisterCreator<BGSProcedureDialogueExecState,BGSProcedureTreeExecStateFactory>   bstcreatefactory.h:124
namespace f4m_1406b6290 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0c78;
// vtable of AutoRegisterCreator<BGSProcedureDialogueExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0c98;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_3();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureDialogueExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedureTreeExecState
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureDialogueExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0c78;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance_3()) + 8, key, &self);
    *creator = &DAT_142cf0c98;
    return creator;
}
}   // namespace f4m_1406b6290

// @f4 0x1406b62d0
// AutoRegisterCreator<BGSProcedureDoneExecState,BGSProcedureTreeExecStateFactory>::AutoRegisterCreator<BGSProcedureDoneExecState,BGSProcedureTreeExecStateFactory>   bstcreatefactory.h:124
namespace f4m_1406b62e0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDoneExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0cd8;
// vtable of AutoRegisterCreator<BGSProcedureDoneExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0cf8;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_3();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureDoneExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedureTreeExecState
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureDoneExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0cd8;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance_3()) + 8, key, &self);
    *creator = &DAT_142cf0cf8;
    return creator;
}
}   // namespace f4m_1406b62e0

// @f4 0x1406b6320
// AutoRegisterCreator<BGSProcedureEatExecState,BGSProcedureTreeExecStateFactory>::AutoRegisterCreator<BGSProcedureEatExecState,BGSProcedureTreeExecStateFactory>   bstcreatefactory.h:124
namespace f4m_1406b6330 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureEatExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0d40;
// vtable of AutoRegisterCreator<BGSProcedureEatExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0d60;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_3();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureEatExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedureTreeExecState
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureEatExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0d40;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance_3()) + 8, key, &self);
    *creator = &DAT_142cf0d60;
    return creator;
}
}   // namespace f4m_1406b6330

// @f4 0x1406b6370
// AutoRegisterCreator<BGSProcedureEscortExecState,BGSProcedureTreeExecStateFactory>::AutoRegisterCreator<BGSProcedureEscortExecState,BGSProcedureTreeExecStateFactory>   bstcreatefactory.h:124
namespace f4m_1406b6380 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureEscortExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0da8;
// vtable of AutoRegisterCreator<BGSProcedureEscortExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0dc8;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_3();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureEscortExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedureTreeExecState
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureEscortExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0da8;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance_3()) + 8, key, &self);
    *creator = &DAT_142cf0dc8;
    return creator;
}
}   // namespace f4m_1406b6380

// @f4 0x1406b63c0
// AutoRegisterCreator<BGSProcedureFindExecState,BGSProcedureTreeExecStateFactory>::AutoRegisterCreator<BGSProcedureFindExecState,BGSProcedureTreeExecStateFactory>   bstcreatefactory.h:124
namespace f4m_1406b63d0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFindExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0e10;
// vtable of AutoRegisterCreator<BGSProcedureFindExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0e30;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_3();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureFindExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedureTreeExecState
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureFindExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0e10;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance_3()) + 8, key, &self);
    *creator = &DAT_142cf0e30;
    return creator;
}
}   // namespace f4m_1406b63d0

// @f4 0x1406b6410
// AutoRegisterCreator<BGSProcedureFleeExecState,BGSProcedureTreeExecStateFactory>::AutoRegisterCreator<BGSProcedureFleeExecState,BGSProcedureTreeExecStateFactory>   bstcreatefactory.h:124
namespace f4m_1406b6420 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFleeExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0e70;
// vtable of AutoRegisterCreator<BGSProcedureFleeExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0e90;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_3();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureFleeExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedureTreeExecState
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureFleeExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0e70;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance_3()) + 8, key, &self);
    *creator = &DAT_142cf0e90;
    return creator;
}
}   // namespace f4m_1406b6420

// @f4 0x1406b6460
// AutoRegisterCreator<BGSProcedureFlightGrabExecState,BGSProcedureTreeExecStateFactory>::AutoRegisterCreator<BGSProcedureFlightGrabExecState,BGSProcedureTreeExecStateFactory>   bstcreatefactory.h:124
namespace f4m_1406b6470 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFlightGrabExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0ee0;
// vtable of AutoRegisterCreator<BGSProcedureFlightGrabExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0f00;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_3();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureFlightGrabExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedureTreeExecState
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureFlightGrabExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0ee0;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance_3()) + 8, key, &self);
    *creator = &DAT_142cf0f00;
    return creator;
}
}   // namespace f4m_1406b6470

// @f4 0x1406b64b0
// AutoRegisterCreator<BGSProcedureFollowExecState,BGSProcedureTreeExecStateFactory>::AutoRegisterCreator<BGSProcedureFollowExecState,BGSProcedureTreeExecStateFactory>   bstcreatefactory.h:124
namespace f4m_1406b64c0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollowExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0f40;
// vtable of AutoRegisterCreator<BGSProcedureFollowExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0f60;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_3();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureFollowExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedureTreeExecState
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureFollowExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0f40;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance_3()) + 8, key, &self);
    *creator = &DAT_142cf0f60;
    return creator;
}
}   // namespace f4m_1406b64c0

// @f4 0x1406b6500
// AutoRegisterCreator<BGSProcedureGuardExecState,BGSProcedureTreeExecStateFactory>::AutoRegisterCreator<BGSProcedureGuardExecState,BGSProcedureTreeExecStateFactory>   bstcreatefactory.h:124
namespace f4m_1406b6510 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuardExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0fa8;
// vtable of AutoRegisterCreator<BGSProcedureGuardExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0fc8;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_3();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureGuardExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureGuardExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0fa8;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance_3()) + 8, key, &self);
    *creator = &DAT_142cf0fc8;
    return creator;
}
}   // namespace f4m_1406b6510

// @f4 0x1406b6550
// AutoRegisterCreator<BGSProcedureHeadtrackExecState,BGSProcedureTreeExecStateFactory>::AutoRegisterCreator<BGSProcedureHeadtrackExecState,BGSProcedureTreeExecStateFactory>   bstcreatefactory.h:124
namespace f4m_1406b6560 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHeadtrackExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1008;
// vtable of AutoRegisterCreator<BGSProcedureHeadtrackExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1028;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_3();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureHeadtrackExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureHeadtrackExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf1008;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance_3()) + 8, key, &self);
    *creator = &DAT_142cf1028;
    return creator;
}
}   // namespace f4m_1406b6560

// @f4 0x1406b65a0
// AutoRegisterCreator<BGSProcedureHoldPositionExecState,BGSProcedureTreeExecStateFactory>::AutoRegisterCreator<BGSProcedureHoldPositionExecState,BGSProcedureTreeExecStateFactory>   bstcreatefactory.h:124
namespace f4m_1406b65b0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHoldPositionExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1078;
// vtable of AutoRegisterCreator<BGSProcedureHoldPositionExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1098;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_3();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureHoldPositionExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureHoldPositionExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf1078;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance_3()) + 8, key, &self);
    *creator = &DAT_142cf1098;
    return creator;
}
}   // namespace f4m_1406b65b0

// @f4 0x1406b65f0
// AutoRegisterCreator<BGSProcedureHoverExecState,BGSProcedureTreeExecStateFactory>::AutoRegisterCreator<BGSProcedureHoverExecState,BGSProcedureTreeExecStateFactory>   bstcreatefactory.h:124
namespace f4m_1406b6600 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHoverExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf10e0;
// vtable of AutoRegisterCreator<BGSProcedureHoverExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1100;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_3();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureHoverExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureHoverExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf10e0;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance_3()) + 8, key, &self);
    *creator = &DAT_142cf1100;
    return creator;
}
}   // namespace f4m_1406b6600

// @f4 0x1406b6640
// AutoRegisterCreator<BGSProcedureKeepAnEyeOnExecState,BGSProcedureTreeExecStateFactory>::AutoRegisterCreator<BGSProcedureKeepAnEyeOnExecState,BGSProcedureTreeExecStateFactory>   bstcreatefactory.h:124
namespace f4m_1406b6650 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureKeepAnEyeOnExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1150;
// vtable of AutoRegisterCreator<BGSProcedureKeepAnEyeOnExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1170;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_3();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureKeepAnEyeOnExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureKeepAnEyeOnExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf1150;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance_3()) + 8, key, &self);
    *creator = &DAT_142cf1170;
    return creator;
}
}   // namespace f4m_1406b6650

// @f4 0x1406b6690
// AutoRegisterCreator<BGSProcedureLockUnlockExecState,BGSProcedureTreeExecStateFactory>::AutoRegisterCreator<BGSProcedureLockUnlockExecState,BGSProcedureTreeExecStateFactory>   bstcreatefactory.h:124
namespace f4m_1406b66a0 {
struct ProcedureName
{
    const char* text;
};
struct ProcedureCreatorTable;
struct ProcedureCreator
{
    const ProcedureCreatorTable* vtable;
};
struct ProcedureRegistry
{
    uint32_t capacity;
};
struct ProcedureFactory
{
    void* factoryState;
    ProcedureRegistry registry;
};

extern const ProcedureCreatorTable DAT_142cf11c0;
extern const ProcedureCreatorTable DAT_142cf11e0;

ProcedureFactory* BSTSingletonImplicit_QInstance_3();
bool BSTScatterTableBase_SetAtImpl(ProcedureRegistry* registry, const ProcedureName* name,
                   ProcedureCreator** creator);

ProcedureCreator* AutoRegisterCreator_ctor(ProcedureCreator* creator, const ProcedureName* name)
{
    creator->vtable = &DAT_142cf11c0;
    ProcedureCreator* registration = creator;
    ProcedureFactory* factory = BSTSingletonImplicit_QInstance_3();
    BSTScatterTableBase_SetAtImpl(&factory->registry, name, &registration);
    creator->vtable = &DAT_142cf11e0;
    return creator;
}
}   // namespace f4m_1406b66a0

// @f4 0x1406b66e0
// AutoRegisterCreator<BGSProcedureOrbitExecState,BGSProcedureTreeExecStateFactory>::AutoRegisterCreator<BGSProcedureOrbitExecState,BGSProcedureTreeExecStateFactory>   bstcreatefactory.h:124
namespace f4m_1406b66f0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureOrbitExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1228;
// vtable of AutoRegisterCreator<BGSProcedureOrbitExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1248;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_3();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureOrbitExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureOrbitExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf1228;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance_3()) + 8, key, &self);
    *creator = &DAT_142cf1248;
    return creator;
}
}   // namespace f4m_1406b66f0

// @f4 0x1406b6730
// AutoRegisterCreator<BGSProcedurePatrolExecState,BGSProcedureTreeExecStateFactory>::AutoRegisterCreator<BGSProcedurePatrolExecState,BGSProcedureTreeExecStateFactory>   bstcreatefactory.h:124
namespace f4m_1406b6740 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePatrolExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1290;
// vtable of AutoRegisterCreator<BGSProcedurePatrolExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf12b0;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_3();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedurePatrolExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedurePatrolExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf1290;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance_3()) + 8, key, &self);
    *creator = &DAT_142cf12b0;
    return creator;
}
}   // namespace f4m_1406b6740

// @f4 0x1406b6780
// AutoRegisterCreator<BGSProcedurePlayIdleExecState,BGSProcedureTreeExecStateFactory>::AutoRegisterCreator<BGSProcedurePlayIdleExecState,BGSProcedureTreeExecStateFactory>   bstcreatefactory.h:124
namespace f4m_1406b6790 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePlayIdleExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf12f0;
// vtable of AutoRegisterCreator<BGSProcedurePlayIdleExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1310;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_3();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedurePlayIdleExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedurePlayIdleExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf12f0;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance_3()) + 8, key, &self);
    *creator = &DAT_142cf1310;
    return creator;
}
}   // namespace f4m_1406b6790

// @f4 0x1406b67d0
// AutoRegisterCreator<BGSProcedureRangeExecState,BGSProcedureTreeExecStateFactory>::AutoRegisterCreator<BGSProcedureRangeExecState,BGSProcedureTreeExecStateFactory>   bstcreatefactory.h:124
namespace f4m_1406b67e0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureRangeExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1750;
// vtable of AutoRegisterCreator<BGSProcedureRangeExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1770;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_3();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureRangeExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureRangeExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf1750;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance_3()) + 8, key, &self);
    *creator = &DAT_142cf1770;
    return creator;
}
}   // namespace f4m_1406b67e0

// @f4 0x1406b6820
// AutoRegisterCreator<BGSProcedureSandboxExecState,BGSProcedureTreeExecStateFactory>::AutoRegisterCreator<BGSProcedureSandboxExecState,BGSProcedureTreeExecStateFactory>   bstcreatefactory.h:124
namespace f4m_1406b6830 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSandboxExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1358;
// vtable of AutoRegisterCreator<BGSProcedureSandboxExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1378;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_3();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureSandboxExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureSandboxExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf1358;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance_3()) + 8, key, &self);
    *creator = &DAT_142cf1378;
    return creator;
}
}   // namespace f4m_1406b6830

// @f4 0x1406b6870
// AutoRegisterCreator<BGSProcedureSayExecState,BGSProcedureTreeExecStateFactory>::AutoRegisterCreator<BGSProcedureSayExecState,BGSProcedureTreeExecStateFactory>   bstcreatefactory.h:124
namespace f4m_1406b6880 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSayExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf13b8;
// vtable of AutoRegisterCreator<BGSProcedureSayExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf13d8;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_3();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureSayExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureSayExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf13b8;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance_3()) + 8, key, &self);
    *creator = &DAT_142cf13d8;
    return creator;
}
}   // namespace f4m_1406b6880

// @f4 0x1406b68c0
// AutoRegisterCreator<BGSProcedureSitSleepExecState,BGSProcedureTreeExecStateFactory>::AutoRegisterCreator<BGSProcedureSitSleepExecState,BGSProcedureTreeExecStateFactory>   bstcreatefactory.h:124
namespace f4m_1406b68d0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSitSleepExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1428;
// vtable of AutoRegisterCreator<BGSProcedureSitSleepExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1448;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_3();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureSitSleepExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureSitSleepExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf1428;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance_3()) + 8, key, &self);
    *creator = &DAT_142cf1448;
    return creator;
}
}   // namespace f4m_1406b68d0

// @f4 0x1406b6910
// AutoRegisterCreator<BGSProcedureStayAwayExecState,BGSProcedureTreeExecStateFactory>::AutoRegisterCreator<BGSProcedureStayAwayExecState,BGSProcedureTreeExecStateFactory>   bstcreatefactory.h:124
namespace f4m_1406b6920 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureStayAwayExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1488;
// vtable of AutoRegisterCreator<BGSProcedureStayAwayExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf14a8;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_3();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureStayAwayExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureStayAwayExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf1488;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance_3()) + 8, key, &self);
    *creator = &DAT_142cf14a8;
    return creator;
}
}   // namespace f4m_1406b6920

// @f4 0x1406b6960
// AutoRegisterCreator<BGSProcedureTravelExecState,BGSProcedureTreeExecStateFactory>::AutoRegisterCreator<BGSProcedureTravelExecState,BGSProcedureTreeExecStateFactory>   bstcreatefactory.h:124
namespace f4m_1406b6970 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTravelExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf14e8;
// vtable of AutoRegisterCreator<BGSProcedureTravelExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1508;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_3();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureTravelExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureTravelExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf14e8;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance_3()) + 8, key, &self);
    *creator = &DAT_142cf1508;
    return creator;
}
}   // namespace f4m_1406b6970

// @f4 0x1406b69b0
// AutoRegisterCreator<BGSProcedureTreeProcedure,BSTCreateFactoryManager<BSFixedString,IProcedureTreeItem,32> >::AutoRegisterCreator<BGSProcedureTreeProcedure,BSTCreateFactoryManager<BSFixedString,IProce   bstcreatefactory.h:124
namespace f4m_1406b69c0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeProcedure, IProcedureTreeItem>, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
extern const void* const DAT_142cf0778;
// vtable of AutoRegisterCreator<BGSProcedureTreeProcedure, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
extern const void* const DAT_142cf0798;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_2();
void BSTScatterTableBase_SetAtImpl_4(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureTreeProcedure, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// IProcedureTreeItem factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureTreeProcedure(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0778;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_4(static_cast<char*>(BSTSingletonImplicit_QInstance_2()) + 8, key, &self);
    *creator = &DAT_142cf0798;
    return creator;
}
}   // namespace f4m_1406b69c0

// @f4 0x1406b6a00
// AutoRegisterCreator<BGSProcedureTreeRandom,BSTCreateFactoryManager<BSFixedString,IProcedureTreeItem,32> >::AutoRegisterCreator<BGSProcedureTreeRandom,BSTCreateFactoryManager<BSFixedString,IProcedureTr   bstcreatefactory.h:124
namespace f4m_1406b6a10 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeRandom, IProcedureTreeItem>, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
extern const void* const DAT_142cf0928;
// vtable of AutoRegisterCreator<BGSProcedureTreeRandom, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
extern const void* const DAT_142cf0948;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_2();
void BSTScatterTableBase_SetAtImpl_4(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureTreeRandom, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// IProcedureTreeItem factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureTreeRandom(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0928;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_4(static_cast<char*>(BSTSingletonImplicit_QInstance_2()) + 8, key, &self);
    *creator = &DAT_142cf0948;
    return creator;
}
}   // namespace f4m_1406b6a10

// @f4 0x1406b6a50
// AutoRegisterCreator<BGSProcedureTreeRandomExecState,BGSProcedureTreeExecStateFactory>::AutoRegisterCreator<BGSProcedureTreeRandomExecState,BGSProcedureTreeExecStateFactory>   bstcreatefactory.h:124
namespace f4m_1406b6a60 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeRandomExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0ac8;
// vtable of AutoRegisterCreator<BGSProcedureTreeRandomExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0ae8;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_3();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureTreeRandomExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureTreeRandomExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0ac8;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance_3()) + 8, key, &self);
    *creator = &DAT_142cf0ae8;
    return creator;
}
}   // namespace f4m_1406b6a60

// @f4 0x1406b6aa0
// AutoRegisterCreator<BGSProcedureTreeSequence,BSTCreateFactoryManager<BSFixedString,IProcedureTreeItem,32> >::AutoRegisterCreator<BGSProcedureTreeSequence,BSTCreateFactoryManager<BSFixedString,IProcedu   bstcreatefactory.h:124
namespace f4m_1406b6ab0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeSequence, IProcedureTreeItem>, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
extern const void* const DAT_142cf07e8;
// vtable of AutoRegisterCreator<BGSProcedureTreeSequence, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
extern const void* const DAT_142cf0808;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_2();
void BSTScatterTableBase_SetAtImpl_4(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureTreeSequence, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// IProcedureTreeItem factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureTreeSequence(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf07e8;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_4(static_cast<char*>(BSTSingletonImplicit_QInstance_2()) + 8, key, &self);
    *creator = &DAT_142cf0808;
    return creator;
}
}   // namespace f4m_1406b6ab0

// @f4 0x1406b6af0
// AutoRegisterCreator<BGSProcedureTreeSequenceExecState,BGSProcedureTreeExecStateFactory>::AutoRegisterCreator<BGSProcedureTreeSequenceExecState,BGSProcedureTreeExecStateFactory>   bstcreatefactory.h:124
namespace f4m_1406b6b00 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeSequenceExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf09a8;
// vtable of AutoRegisterCreator<BGSProcedureTreeSequenceExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf09c8;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_3();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureTreeSequenceExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureTreeSequenceExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf09a8;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance_3()) + 8, key, &self);
    *creator = &DAT_142cf09c8;
    return creator;
}
}   // namespace f4m_1406b6b00

// @f4 0x1406b6b40
// AutoRegisterCreator<BGSProcedureTreeSimultaneous,BSTCreateFactoryManager<BSFixedString,IProcedureTreeItem,32> >::AutoRegisterCreator<BGSProcedureTreeSimultaneous,BSTCreateFactoryManager<BSFixedString,   bstcreatefactory.h:124
namespace f4m_1406b6b50 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeSimultaneous, IProcedureTreeItem>, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
extern const void* const DAT_142cf08c0;
// vtable of AutoRegisterCreator<BGSProcedureTreeSimultaneous, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
extern const void* const DAT_142cf08e0;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_2();
void BSTScatterTableBase_SetAtImpl_4(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureTreeSimultaneous, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// IProcedureTreeItem factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureTreeSimultaneous(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf08c0;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_4(static_cast<char*>(BSTSingletonImplicit_QInstance_2()) + 8, key, &self);
    *creator = &DAT_142cf08e0;
    return creator;
}
}   // namespace f4m_1406b6b50

// @f4 0x1406b6b90
// AutoRegisterCreator<BGSProcedureTreeSimultaneousExecState,BGSProcedureTreeExecStateFactory>::AutoRegisterCreator<BGSProcedureTreeSimultaneousExecState,BGSProcedureTreeExecStateFactory>   bstcreatefactory.h:124
namespace f4m_1406b6ba0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeSimultaneousExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0a68;
// vtable of AutoRegisterCreator<BGSProcedureTreeSimultaneousExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0a88;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_3();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureTreeSimultaneousExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureTreeSimultaneousExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0a68;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance_3()) + 8, key, &self);
    *creator = &DAT_142cf0a88;
    return creator;
}
}   // namespace f4m_1406b6ba0

// @f4 0x1406b6be0
// AutoRegisterCreator<BGSProcedureTreeStacked,BSTCreateFactoryManager<BSFixedString,IProcedureTreeItem,32> >::AutoRegisterCreator<BGSProcedureTreeStacked,BSTCreateFactoryManager<BSFixedString,IProcedure   bstcreatefactory.h:124
namespace f4m_1406b6bf0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeStacked, IProcedureTreeItem>, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
extern const void* const DAT_142cf0850;
// vtable of AutoRegisterCreator<BGSProcedureTreeStacked, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
extern const void* const DAT_142cf0870;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_2();
void BSTScatterTableBase_SetAtImpl_4(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureTreeStacked, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// IProcedureTreeItem factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureTreeStacked(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0850;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_4(static_cast<char*>(BSTSingletonImplicit_QInstance_2()) + 8, key, &self);
    *creator = &DAT_142cf0870;
    return creator;
}
}   // namespace f4m_1406b6bf0

// @f4 0x1406b6c30
// AutoRegisterCreator<BGSProcedureTreeStackedExecState,BGSProcedureTreeExecStateFactory>::AutoRegisterCreator<BGSProcedureTreeStackedExecState,BGSProcedureTreeExecStateFactory>   bstcreatefactory.h:124
namespace f4m_1406b6c40 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeStackedExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0a08;
// vtable of AutoRegisterCreator<BGSProcedureTreeStackedExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0a28;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_3();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureTreeStackedExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureTreeStackedExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0a08;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance_3()) + 8, key, &self);
    *creator = &DAT_142cf0a28;
    return creator;
}
}   // namespace f4m_1406b6c40

// @f4 0x1406b6c80
// AutoRegisterCreator<BGSProcedureUseIdleMarkerExecState,BGSProcedureTreeExecStateFactory>::AutoRegisterCreator<BGSProcedureUseIdleMarkerExecState,BGSProcedureTreeExecStateFactory>   bstcreatefactory.h:124
namespace f4m_1406b6c90 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseIdleMarkerExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1558;
// vtable of AutoRegisterCreator<BGSProcedureUseIdleMarkerExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1578;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_3();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureUseIdleMarkerExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureUseIdleMarkerExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf1558;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance_3()) + 8, key, &self);
    *creator = &DAT_142cf1578;
    return creator;
}
}   // namespace f4m_1406b6c90

// @f4 0x1406b6cd0
// AutoRegisterCreator<BGSProcedureUseMagicExecState,BGSProcedureTreeExecStateFactory>::AutoRegisterCreator<BGSProcedureUseMagicExecState,BGSProcedureTreeExecStateFactory>   bstcreatefactory.h:124
namespace f4m_1406b6ce0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseMagicExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf15c8;
// vtable of AutoRegisterCreator<BGSProcedureUseMagicExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf15e8;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_3();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureUseMagicExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureUseMagicExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf15c8;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance_3()) + 8, key, &self);
    *creator = &DAT_142cf15e8;
    return creator;
}
}   // namespace f4m_1406b6ce0

// @f4 0x1406b6d20
// AutoRegisterCreator<BGSProcedureUseWeaponExecState,BGSProcedureTreeExecStateFactory>::AutoRegisterCreator<BGSProcedureUseWeaponExecState,BGSProcedureTreeExecStateFactory>   bstcreatefactory.h:124
namespace f4m_1406b6d30 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseWeaponExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1628;
// vtable of AutoRegisterCreator<BGSProcedureUseWeaponExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1648;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_3();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureUseWeaponExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureUseWeaponExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf1628;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance_3()) + 8, key, &self);
    *creator = &DAT_142cf1648;
    return creator;
}
}   // namespace f4m_1406b6d30

// @f4 0x1406b6d70
// AutoRegisterCreator<BGSProcedureWaitExecState,BGSProcedureTreeExecStateFactory>::AutoRegisterCreator<BGSProcedureWaitExecState,BGSProcedureTreeExecStateFactory>   bstcreatefactory.h:124
namespace f4m_1406b6d80 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWaitExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1688;
// vtable of AutoRegisterCreator<BGSProcedureWaitExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf16a8;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_3();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureWaitExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureWaitExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf1688;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance_3()) + 8, key, &self);
    *creator = &DAT_142cf16a8;
    return creator;
}
}   // namespace f4m_1406b6d80

// @f4 0x1406b6dc0
// AutoRegisterCreator<BGSProcedureWanderExecState,BGSProcedureTreeExecStateFactory>::AutoRegisterCreator<BGSProcedureWanderExecState,BGSProcedureTreeExecStateFactory>   bstcreatefactory.h:124
namespace f4m_1406b6dd0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWanderExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf16f0;
// vtable of AutoRegisterCreator<BGSProcedureWanderExecState, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf1710;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_3();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureWanderExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureWanderExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf16f0;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance_3()) + 8, key, &self);
    *creator = &DAT_142cf1710;
    return creator;
}
}   // namespace f4m_1406b6dd0

// @f4 0x1406b6e10
// AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationInteriorCell,IAIWorldLocation>,BGSAIWorldLocationFactory>::AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationInteriorCell,IAIWorldLocation   bstfactory.h:205
namespace f4m_1406b6e20 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationInteriorCell, IAIWorldLocation>, BGSAIWorldLocationFactory>
extern const void* const DAT_142cf0680;

class BSFixedString;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl_3(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationInteriorCell, IAIWorldLocation>, BGSAIWorldLocationFactory>
// (constructor): registers the creator under its key with the BGSAIWorldLocationFactory.
const void** AutoRegisterFactory_BGSAIWorldLocationInteriorCell(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0680;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_3(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1406b6e20

// @f4 0x1406b6e60
// AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationPointRadius,IAIWorldLocation>,BGSAIWorldLocationFactory>::AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationPointRadius,IAIWorldLocation>,   bstfactory.h:205
namespace f4m_1406b6e70 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationPointRadius, IAIWorldLocation>, BGSAIWorldLocationFactory>
extern const void* const DAT_142cf0618;

class BSFixedString;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl_3(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationPointRadius, IAIWorldLocation>, BGSAIWorldLocationFactory>
// (constructor): registers the creator under its key with the BGSAIWorldLocationFactory.
const void** AutoRegisterFactory_BGSAIWorldLocationPointRadius(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0618;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_3(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1406b6e70

// @f4 0x1406b6eb0
// AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationPrimitive,IAIWorldLocation>,BGSAIWorldLocationFactory>::AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationPrimitive,IAIWorldLocation>,BGSA   bstfactory.h:205
namespace f4m_1406b6ec0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationPrimitive, IAIWorldLocation>, BGSAIWorldLocationFactory>
extern const void* const DAT_142cf06e8;

class BSFixedString;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl_3(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationPrimitive, IAIWorldLocation>, BGSAIWorldLocationFactory>
// (constructor): registers the creator under its key with the BGSAIWorldLocationFactory.
const void** AutoRegisterFactory_BGSAIWorldLocationPrimitive(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf06e8;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_3(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1406b6ec0

// @f4 0x1406b6f00
// AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationRefRadius,IAIWorldLocation>,BGSAIWorldLocationFactory>::AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationRefRadius,IAIWorldLocation>,BGSA   bstfactory.h:205
namespace f4m_1406b6f10 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationRefRadius, IAIWorldLocation>, BGSAIWorldLocationFactory>
extern const void* const DAT_142cf05b0;

class BSFixedString;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl_3(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationRefRadius, IAIWorldLocation>, BGSAIWorldLocationFactory>
// (constructor): registers the creator under its key with the BGSAIWorldLocationFactory.
const void** AutoRegisterFactory_BGSAIWorldLocationRefRadius(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf05b0;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_3(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1406b6f10

// @f4 0x1406b6f50
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureAcquireExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureAcquireExecState,IProce   bstfactory.h:205
namespace f4m_1406b6f60 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureAcquireExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0b30;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_3();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSProcedureAcquireExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// (constructor): registers the creator under its key with the BGSProcedureTreeExecStateFactory.
const void** AutoRegisterFactory_BGSProcedureAcquireExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0b30;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance_3()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1406b6f60

// @f4 0x1406b6fa0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureActivateExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureActivateExecState,IPro   bstfactory.h:205
namespace f4m_1406b6fb0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureActivateExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0b90;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_3();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSProcedureActivateExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// (constructor): registers the creator under its key with the BGSProcedureTreeExecStateFactory.
const void** AutoRegisterFactory_BGSProcedureActivateExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0b90;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance_3()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1406b6fb0

// @f4 0x1406b6ff0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueActivateExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueActiva   bstfactory.h:205
namespace f4m_1406b7000 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const DAT_142cf0c08;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_3();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// (constructor): registers the creator under its key with the BGSProcedureTreeExecStateFactory.
const void** AutoRegisterFactory_BGSProcedureDialogueActivateExecState(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf0c08;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance_3()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1406b7000

// @f4 0x1406b7040
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueExecState,IPro   bstfactory.h:205
namespace f4m_1406b7050 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf0c78;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_3(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf0c78;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_3(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7050

// @f4 0x1406b7090
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDoneExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDoneExecState,IProcedureTr   bstfactory.h:205
namespace f4m_1406b70a0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf0cd8;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_3(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_2(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf0cd8;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_3(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b70a0

// @f4 0x1406b70e0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureEatExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureEatExecState,IProcedureTree   bstfactory.h:205
namespace f4m_1406b70f0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf0d40;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_3(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_3(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf0d40;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_3(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b70f0

// @f4 0x1406b7130
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureEscortExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureEscortExecState,IProcedu   bstfactory.h:205
namespace f4m_1406b7140 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf0da8;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_3(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_4(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf0da8;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_3(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7140

// @f4 0x1406b7180
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFindExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFindExecState,IProcedureTr   bstfactory.h:205
namespace f4m_1406b7190 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf0e10;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_3(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_5(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf0e10;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_3(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7190

// @f4 0x1406b71d0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFleeExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFleeExecState,IProcedureTr   bstfactory.h:205
namespace f4m_1406b71e0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf0e70;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_3(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_6(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf0e70;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_3(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b71e0

// @f4 0x1406b7220
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFlightGrabExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFlightGrabExecState,   bstfactory.h:205
namespace f4m_1406b7230 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf0ee0;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_3(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_7(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf0ee0;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_3(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7230

// @f4 0x1406b7270
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollowExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollowExecState,IProcedu   bstfactory.h:205
namespace f4m_1406b7280 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf0f40;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_3(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_8(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf0f40;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_3(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7280

// @f4 0x1406b72c0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuardExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuardExecState,IProcedure   bstfactory.h:205
namespace f4m_1406b72d0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf0fa8;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_3(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_9(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf0fa8;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_3(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b72d0

// @f4 0x1406b7310
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHeadtrackExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHeadtrackExecState,IP   bstfactory.h:205
namespace f4m_1406b7320 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf1008;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_3(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_10(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf1008;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_3(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7320

// @f4 0x1406b7360
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHoldPositionExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHoldPositionExecSt   bstfactory.h:205
namespace f4m_1406b7370 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf1078;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_3(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_11(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf1078;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_3(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7370

// @f4 0x1406b73b0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHoverExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHoverExecState,IProcedure   bstfactory.h:205
namespace f4m_1406b73c0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf10e0;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_3(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_12(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf10e0;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_3(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b73c0

// @f4 0x1406b7400
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureKeepAnEyeOnExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureKeepAnEyeOnExecStat   bstfactory.h:205
namespace f4m_1406b7410 {
class BGSProcedureKeepAnEyeOnExecState;
class IProcedureTreeExecState;
class BSFixedString;

// src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator;

// The name-to-creator map; its layout is not known yet.
struct FactoryMap
{
    uint64_t unk00;
};

// src: RTTI
class BGSProcedureTreeExecStateFactory
{
public:
    uint64_t   unk00;
    FactoryMap creators; // 0x08
};

BGSProcedureTreeExecStateFactory* BSTSingletonImplicit_QInstance_3();

// src: RTTI
template <class Creator, class Factory>
class AutoRegisterFactory
{
public:
    AutoRegisterFactory(const BSFixedString& name);
    virtual ~AutoRegisterFactory();
};

void BSTScatterTableBase_SetAtImpl(FactoryMap* creators, const BSFixedString& name,
                   AutoRegisterFactory<BSTDerivedCreator<BGSProcedureKeepAnEyeOnExecState, IProcedureTreeExecState>,
                                       BGSProcedureTreeExecStateFactory>** creator);

// Registers this creator with the exec state factory under the given name.
template <>
AutoRegisterFactory<BSTDerivedCreator<BGSProcedureKeepAnEyeOnExecState, IProcedureTreeExecState>,
                    BGSProcedureTreeExecStateFactory>::AutoRegisterFactory(const BSFixedString& name)
{
    AutoRegisterFactory* self = this;
    BSTScatterTableBase_SetAtImpl(&BSTSingletonImplicit_QInstance_3()->creators, name, &self);
}
}   // namespace f4m_1406b7410

// @f4 0x1406b7450
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureLockUnlockExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureLockUnlockExecState,   bstfactory.h:205
namespace f4m_1406b7460 {
struct ProcedureName
{
    const void* entry;
};

struct ProcedureCreatorDispatch;
struct ProcedureCreator
{
    const ProcedureCreatorDispatch* dispatch;
};

struct ProcedureRegistry
{
    uint32_t capacity;
};

struct ProcedureFactory
{
    void* dispatch;
    ProcedureRegistry registry;
};

extern const ProcedureCreatorDispatch DAT_142cf11c0;

ProcedureFactory* BSTSingletonImplicit_QInstance_3();
bool BSTScatterTableBase_SetAtImpl(ProcedureRegistry* registry, const ProcedureName& name,
                   ProcedureCreator** creator);

ProcedureCreator* AutoRegisterFactory_ctor_13(ProcedureCreator* creator, const ProcedureName& name)
{
    creator->dispatch = &DAT_142cf11c0;
    ProcedureCreator* registration = creator;
    ProcedureFactory* factory = BSTSingletonImplicit_QInstance_3();
    BSTScatterTableBase_SetAtImpl(&factory->registry, name, &registration);
    return creator;
}
}   // namespace f4m_1406b7460

// @f4 0x1406b74a0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureOrbitExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureOrbitExecState,IProcedure   bstfactory.h:205
namespace f4m_1406b74b0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf1228;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_3(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_14(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf1228;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_3(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b74b0

// @f4 0x1406b74f0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePatrolExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePatrolExecState,IProcedu   bstfactory.h:205
namespace f4m_1406b7500 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf1290;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_3(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_15(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf1290;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_3(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7500

// @f4 0x1406b7540
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePlayIdleExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePlayIdleExecState,IPro   bstfactory.h:205
namespace f4m_1406b7550 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf12f0;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_3(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_16(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf12f0;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_3(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7550

// @f4 0x1406b7590
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureRangeExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureRangeExecState,IProcedure   bstfactory.h:205
namespace f4m_1406b75a0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf1750;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_3(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_17(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf1750;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_3(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b75a0

// @f4 0x1406b75e0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSandboxExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSandboxExecState,IProce   bstfactory.h:205
namespace f4m_1406b75f0 {
class BGSProcedureSandboxExecState;
class IProcedureTreeExecState;
template<class Derived, class Base> struct BSTDerivedCreator;

struct ProcedureCreatorTable {};
class BGSProcedureTreeExecStateFactory {
public:
    void* dispatch;
    ProcedureCreatorTable creators;
};

extern BGSProcedureTreeExecStateFactory* BSTSingletonImplicit_QInstance_3();

template<class Creator, class Manager>
class AutoRegisterFactory {
public:
    virtual IProcedureTreeExecState* Create();

    explicit AutoRegisterFactory(const uint32_t& type) {
        AutoRegisterFactory* factory = this;
        BSTScatterTableBase_SetAtImpl(&BSTSingletonImplicit_QInstance_3()->creators, &type, &factory);
    }

private:
    friend void BSTScatterTableBase_SetAtImpl(ProcedureCreatorTable*, const uint32_t*, AutoRegisterFactory**);
};

typedef BSTDerivedCreator<BGSProcedureSandboxExecState, IProcedureTreeExecState> SandboxCreator;
typedef AutoRegisterFactory<SandboxCreator, BGSProcedureTreeExecStateFactory> SandboxFactory;

SandboxFactory* AutoRegisterFactory_ctor_18(SandboxFactory* factory, const uint32_t& type) {
    factory->SandboxFactory::AutoRegisterFactory(type);
    return factory;
}
}   // namespace f4m_1406b75f0

// @f4 0x1406b7630
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSayExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSayExecState,IProcedureTree   bstfactory.h:205
namespace f4m_1406b7640 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf13b8;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_3(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_19(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf13b8;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_3(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7640

// @f4 0x1406b7680
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSitSleepExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSitSleepExecState,IPro   bstfactory.h:205
namespace f4m_1406b7690 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf1428;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_3(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_20(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf1428;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_3(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7690

// @f4 0x1406b76d0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureStayAwayExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureStayAwayExecState,IPro   bstfactory.h:205
namespace f4m_1406b76e0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf1488;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_3(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_21(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf1488;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_3(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b76e0

// @f4 0x1406b7720
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTravelExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTravelExecState,IProcedu   bstfactory.h:205
namespace f4m_1406b7730 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf14e8;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_3(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_22(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf14e8;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_3(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7730

// @f4 0x1406b7770
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeProcedure,IProcedureTreeItem>,BSTCreateFactoryManager<BSFixedString,IProcedureTreeItem,32> >::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTr   bstfactory.h:205
namespace f4m_1406b7780 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf0778;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_2(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_4(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_23(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf0778;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_2(object);
    BSTScatterTableBase_SetAtImpl_4(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7780

// @f4 0x1406b77c0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeRandom,IProcedureTreeItem>,BSTCreateFactoryManager<BSFixedString,IProcedureTreeItem,32> >::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeR   bstfactory.h:205
namespace f4m_1406b77d0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf0928;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_2(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_4(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_24(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf0928;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_2(object);
    BSTScatterTableBase_SetAtImpl_4(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b77d0

// @f4 0x1406b7810
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeRandomExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeRandomExecState,   bstfactory.h:205
namespace f4m_1406b7820 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf0ac8;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_3(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_25(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf0ac8;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_3(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7820

// @f4 0x1406b7860
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeSequence,IProcedureTreeItem>,BSTCreateFactoryManager<BSFixedString,IProcedureTreeItem,32> >::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTre   bstfactory.h:205
namespace f4m_1406b7870 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf07e8;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_2(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_4(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_26(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf07e8;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_2(object);
    BSTScatterTableBase_SetAtImpl_4(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7870

// @f4 0x1406b78b0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeSequenceExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeSequenceExecSt   bstfactory.h:205
namespace f4m_1406b78c0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf09a8;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_3(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_27(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf09a8;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_3(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b78c0

// @f4 0x1406b7900
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeSimultaneous,IProcedureTreeItem>,BSTCreateFactoryManager<BSFixedString,IProcedureTreeItem,32> >::AutoRegisterFactory<BSTDerivedCreator<BGSProcedur   bstfactory.h:205
namespace f4m_1406b7910 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf08c0;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_2(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_4(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_28(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf08c0;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_2(object);
    BSTScatterTableBase_SetAtImpl_4(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7910

// @f4 0x1406b7950
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeSimultaneo   bstfactory.h:205
namespace f4m_1406b7960 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf0a68;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_3(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_29(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf0a68;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_3(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7960

// @f4 0x1406b79a0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeStacked,IProcedureTreeItem>,BSTCreateFactoryManager<BSFixedString,IProcedureTreeItem,32> >::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTree   bstfactory.h:205
namespace f4m_1406b79b0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf0850;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_2(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_4(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_30(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf0850;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_2(object);
    BSTScatterTableBase_SetAtImpl_4(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b79b0

// @f4 0x1406b79f0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeStackedExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeStackedExecStat   bstfactory.h:205
namespace f4m_1406b7a00 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf0a08;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_3(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_31(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf0a08;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_3(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7a00

// @f4 0x1406b7a40
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseIdleMarkerExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseIdleMarkerExec   bstfactory.h:205
namespace f4m_1406b7a50 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf1558;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_3(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_32(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf1558;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_3(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7a50

// @f4 0x1406b7a90
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseMagicExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseMagicExecState,IPro   bstfactory.h:205
namespace f4m_1406b7aa0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf15c8;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_3(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_33(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf15c8;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_3(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7aa0

// @f4 0x1406b7ae0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseWeaponExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseWeaponExecState,IP   bstfactory.h:205
namespace f4m_1406b7af0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf1628;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_3(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_34(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf1628;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_3(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7af0

// @f4 0x1406b7b30
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWaitExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWaitExecState,IProcedureTr   bstfactory.h:205
namespace f4m_1406b7b40 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf1688;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_3(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_35(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf1688;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_3(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7b40

// @f4 0x1406b7b80
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWanderExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWanderExecState,IProcedu   bstfactory.h:205
namespace f4m_1406b7b90 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf16f0;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_3(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_36(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf16f0;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_3(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406b7b90

// @f4 0x1406b7c40
// BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>
namespace f4m_1406b7c50 {
struct ConditionList;
struct ArrayHeap;
struct ArrayCount;
void TESCondition_ctor(ConditionList* list) throw();
void BSTArrayHeapAllocator_ctor(ArrayHeap* heap) throw();
void BSTArrayBase_ctor(ArrayCount* count) throw();

// The item's conditions.  src: reasoned name
struct ConditionList {
    void* head;
    ConditionList() { TESCondition_ctor(this); }
};

// The heap block of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { BSTArrayHeapAllocator_ctor(this); }
};

// The count of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { BSTArrayBase_ctor(this); }
};

// The branch's children.  src: reasoned name
struct ChildArray {
    ArrayHeap heap;
    ArrayCount count;
};

// src: RTTI
class BGSProcedureTreeConditionalItem {
public:
    BGSProcedureTreeConditionalItem() {}
    virtual ~BGSProcedureTreeConditionalItem();

    ConditionList conditions;
};

// src: RTTI
class BGSProcedureTreeBranch : public BGSProcedureTreeConditionalItem {
public:
    BGSProcedureTreeBranch() {}
    virtual ~BGSProcedureTreeBranch();

    ChildArray children;
};

// src: RTTI
class BGSProcedureTreeRandom;

// A branch tagged with its concrete type.  src: RTTI
template <class T, class Base>
class BGSTypedItem : public Base {
public:
    BGSTypedItem();
    virtual ~BGSTypedItem();

    uint32_t unknown028;
};

template <>
BGSTypedItem<BGSProcedureTreeRandom, BGSProcedureTreeBranch>::BGSTypedItem()
    : unknown028(0)
{
}
}   // namespace f4m_1406b7c50

// @f4 0x1406b7cc0
// BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>
namespace f4m_1406b7cd0 {
struct ConditionList;
struct ArrayHeap;
struct ArrayCount;
void TESCondition_ctor(ConditionList* list) throw();
void BSTArrayHeapAllocator_ctor(ArrayHeap* heap) throw();
void BSTArrayBase_ctor(ArrayCount* count) throw();

// The item's conditions.  src: reasoned name
struct ConditionList {
    void* head;
    ConditionList() { TESCondition_ctor(this); }
};

// The heap block of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { BSTArrayHeapAllocator_ctor(this); }
};

// The count of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { BSTArrayBase_ctor(this); }
};

// The branch's children.  src: reasoned name
struct ChildArray {
    ArrayHeap heap;
    ArrayCount count;
};

// src: RTTI
class BGSProcedureTreeConditionalItem {
public:
    BGSProcedureTreeConditionalItem() {}
    virtual ~BGSProcedureTreeConditionalItem();

    ConditionList conditions;
};

// src: RTTI
class BGSProcedureTreeBranch : public BGSProcedureTreeConditionalItem {
public:
    BGSProcedureTreeBranch() {}
    virtual ~BGSProcedureTreeBranch();

    ChildArray children;
};

// src: RTTI
class BGSProcedureTreeSequence;

// A branch tagged with its concrete type.  src: RTTI
template <class T, class Base>
class BGSTypedItem : public Base {
public:
    BGSTypedItem();
    virtual ~BGSTypedItem();

    uint32_t unknown028;
};

template <>
BGSTypedItem<BGSProcedureTreeSequence, BGSProcedureTreeBranch>::BGSTypedItem()
    : unknown028(0)
{
}
}   // namespace f4m_1406b7cd0

// @f4 0x1406b7d40
// BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>
namespace f4m_1406b7d50 {
struct ConditionList;
struct ArrayHeap;
struct ArrayCount;
void TESCondition_ctor(ConditionList* list) throw();
void BSTArrayHeapAllocator_ctor(ArrayHeap* heap) throw();
void BSTArrayBase_ctor(ArrayCount* count) throw();

// The item's conditions.  src: reasoned name
struct ConditionList {
    void* head;
    ConditionList() { TESCondition_ctor(this); }
};

// The heap block of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { BSTArrayHeapAllocator_ctor(this); }
};

// The count of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { BSTArrayBase_ctor(this); }
};

// The branch's children.  src: reasoned name
struct ChildArray {
    ArrayHeap heap;
    ArrayCount count;
};

// src: RTTI
class BGSProcedureTreeConditionalItem {
public:
    BGSProcedureTreeConditionalItem() {}
    virtual ~BGSProcedureTreeConditionalItem();

    ConditionList conditions;
};

// src: RTTI
class BGSProcedureTreeBranch : public BGSProcedureTreeConditionalItem {
public:
    BGSProcedureTreeBranch() {}
    virtual ~BGSProcedureTreeBranch();

    ChildArray children;
};

// src: RTTI
class BGSProcedureTreeSimultaneous;

// A branch tagged with its concrete type.  src: RTTI
template <class T, class Base>
class BGSTypedItem : public Base {
public:
    BGSTypedItem();
    virtual ~BGSTypedItem();

    uint32_t unknown028;
};

template <>
BGSTypedItem<BGSProcedureTreeSimultaneous, BGSProcedureTreeBranch>::BGSTypedItem()
    : unknown028(0)
{
}
}   // namespace f4m_1406b7d50

// @f4 0x1406b7db0
// BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>
namespace f4m_1406b7dc0 {
struct ConditionList;
struct ArrayHeap;
struct ArrayCount;
void TESCondition_ctor(ConditionList* list) throw();
void BSTArrayHeapAllocator_ctor(ArrayHeap* heap) throw();
void BSTArrayBase_ctor(ArrayCount* count) throw();

// The item's conditions.  src: reasoned name
struct ConditionList {
    void* head;
    ConditionList() { TESCondition_ctor(this); }
};

// The heap block of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { BSTArrayHeapAllocator_ctor(this); }
};

// The count of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { BSTArrayBase_ctor(this); }
};

// The branch's children.  src: reasoned name
struct ChildArray {
    ArrayHeap heap;
    ArrayCount count;
};

// src: RTTI
class BGSProcedureTreeConditionalItem {
public:
    BGSProcedureTreeConditionalItem() {}
    virtual ~BGSProcedureTreeConditionalItem();

    ConditionList conditions;
};

// src: RTTI
class BGSProcedureTreeBranch : public BGSProcedureTreeConditionalItem {
public:
    BGSProcedureTreeBranch() {}
    virtual ~BGSProcedureTreeBranch();

    ChildArray children;
};

// src: RTTI
class BGSProcedureTreeStacked;

// A branch tagged with its concrete type.  src: RTTI
template <class T, class Base>
class BGSTypedItem : public Base {
public:
    BGSTypedItem();
    virtual ~BGSTypedItem();

    uint32_t unknown028;
};

template <>
BGSTypedItem<BGSProcedureTreeStacked, BGSProcedureTreeBranch>::BGSTypedItem()
    : unknown028(0)
{
}
}   // namespace f4m_1406b7dc0

// @f4 0x1406b7e40
// BSTArray<IProcedureTreeItem *,BSTArrayHeapAllocator>::BSTArray<IProcedureTreeItem *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1406b7e50 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1406b7e50

// @f4 0x1406b7e60
// BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo,BSTArrayHeapAllocator>::BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1406b7e70 {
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
}   // namespace f4m_1406b7e70

// @f4 0x1406b82a0
// BSTScatterTableDefaultKVStorage<BSFixedString,IBSTCreator<IAIWorldLocation> const *>::BSTScatterTableDefaultKVStorage<BSFixedString,IBSTCreator<IAIWorldLocation> const *>   bstscattertable.h:1611
namespace f4m_1406b82b0 {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_2(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_1406b82b0

// @f4 0x1406b82d0
// BSTScatterTableDefaultKVStorage<BSFixedString,IBSTCreator<IProcedureTreeExecState> const *>::BSTScatterTableDefaultKVStorage<BSFixedString,IBSTCreator<IProcedureTreeExecState> const *>   bstscattertable.h:1611
namespace f4m_1406b82e0 {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_2(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_2(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_1406b82e0

// @f4 0x1406b8300
// BSTScatterTableDefaultKVStorage<BSFixedString,IBSTCreator<IProcedureTreeItem> const *>::BSTScatterTableDefaultKVStorage<BSFixedString,IBSTCreator<IProcedureTreeItem> const *>   bstscattertable.h:1611
namespace f4m_1406b8310 {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_3(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_2(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_1406b8310

// @f4 0x1406b8330
// BSTScatterTableEntry<BSFixedString,IBSTCreator<IAIWorldLocation> const *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,IBSTCreator<IAIWorldLocation> const *,BSTScatterTableDefau   bstscattertable.h:70
namespace f4m_1406b8340 {
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_2(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_1406b8340

// @f4 0x1406b8370
// BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedureTreeExecState> const *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedureTreeExecState> const *,BSTSca   bstscattertable.h:70
namespace f4m_1406b8380 {
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_2(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_2(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_2(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_1406b8380

// @f4 0x1406b83b0
// BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedureTreeItem> const *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedureTreeItem> const *,BSTScatterTableD   bstscattertable.h:70
namespace f4m_1406b83c0 {
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_3(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_3(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_2(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_1406b83c0

// @f4 0x1406b8500
// BGSProcedureDialogueExecState::BGSProcedureDialogueExecState   bgsproceduredialogue.h:77
namespace f4m_1406b8510 {
extern "C" void* DAT_142cf0158;
extern "C" uint32_t BSUntypedPointerHandle_hNull;
extern "C" void BGSTopicSubtypeUnion_ctor(void* self);

struct BGSProcedureDialogueExecState_1406b8510 {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint8_t unk1c;
};

extern "C" BGSProcedureDialogueExecState_1406b8510* BGSProcedureDialogueExecState_ctor(BGSProcedureDialogueExecState_1406b8510* self)
{
    self->unk08 = 0;
    self->vtable = &DAT_142cf0158;
    self->unk0c = BSUntypedPointerHandle_hNull;
    self->unk10 = BSUntypedPointerHandle_hNull;
    BGSTopicSubtypeUnion_ctor(&self->unk14);
    self->unk1c = 0;
    return self;
}
}   // namespace f4m_1406b8510

// @f4 0x1406b8600
// BGSProcedureTreeBranch::BGSProcedureTreeBranch   bgsproceduretree.h:148
namespace f4m_1406b8610 {
struct ArrayHeap;
struct ArrayCount;
struct Condition;
void BSTArrayHeapAllocator_ctor(ArrayHeap* heap) throw();
void BSTArrayBase_ctor(ArrayCount* count) throw();
void TESCondition_ctor(Condition* condition) throw();

// src: RTTI BGSProcedureTreeConditionalItem
extern void* DAT_142cef788[];
// src: RTTI BGSProcedureTreeBranch
extern void* DAT_142cef828[];

// src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { BSTArrayHeapAllocator_ctor(this); }
};

// src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { BSTArrayBase_ctor(this); }
};

// src: reasoned name
struct Array {
    ArrayHeap heap;
    ArrayCount count;
};

// src: reasoned name
struct Condition {
    void* data;
    Condition() { TESCondition_ctor(this); }
};

// src: RTTI BGSProcedureTreeConditionalItem
struct ConditionalItemHead {
    void** vtable;
    ConditionalItemHead() { vtable = DAT_142cef788; }
};

// src: RTTI BGSProcedureTreeConditionalItem
struct ConditionalItem : ConditionalItemHead {
    Condition condition;
};

// src: RTTI BGSProcedureTreeBranch
struct BranchHead : ConditionalItem {
    BranchHead() { vtable = DAT_142cef828; }
};

// A procedure tree branch.  src: RTTI BGSProcedureTreeBranch
struct Branch : BranchHead {
    Array children;
    uint32_t flags;

    Branch();
};

Branch::Branch()
    : flags(0)
{
}
}   // namespace f4m_1406b8610

// @f4 0x1406b8660
// BGSProcedureTreeConditionalItem::BGSProcedureTreeConditionalItem   bgsproceduretree.h:61
namespace f4m_1406b8670 {
extern void* DAT_142cef788[];
void TESCondition_ctor(void* apThis);

void** BGSProcedureTreeConditionalItem_ctor(void** apThis)
{
	*apThis = DAT_142cef788;
	TESCondition_ctor(apThis + 1);
	return apThis;
}
}   // namespace f4m_1406b8670

// @f4 0x1406b86b0
// BGSProcedureTreeRandom::BGSProcedureTreeRandom   bgsproceduretree.h:508
namespace f4m_1406b86c0 {
// src: PC_PDB_2019 0x1406b86c0

void BSTArrayHeapAllocator_ctor(void* apThis);
void BSTArrayBase_ctor(void* apThis);

class TESCondition
{
public:
    TESCondition();

private:
    uint32_t m_unk00; // +0x00
    uint32_t m_unk04; // +0x04
};

class BGSProcedureTreeConditionalItem
{
public:
    BGSProcedureTreeConditionalItem() {}
    virtual void Unk00();

private:
    TESCondition m_kCondition; // +0x08
};

template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&m_kAllocator);
        BSTArrayBase_ctor(&m_kBase);
    }

private:
    BSTArrayHeapAllocator m_kAllocator; // +0x00
    BSTArrayBase m_kBase;               // +0x10
};

class BGSProcedureTreeBranch : public BGSProcedureTreeConditionalItem
{
public:
    BGSProcedureTreeBranch() {}
    virtual void Unk01();

private:
    BSTArray<void*> m_kChildren; // +0x10
};

class BGSProcedureTreeRandom : public BGSProcedureTreeBranch
{
public:
    BGSProcedureTreeRandom();
    virtual void Unk02();

private:
    int32_t m_iUnk28;               // +0x28
    int32_t m_iUnk2c;               // +0x2c
    bool m_bTryEachBeforeRepeating; // +0x30
};

BGSProcedureTreeRandom::BGSProcedureTreeRandom()
    : m_iUnk28(0)
    , m_bTryEachBeforeRepeating(true)
{
}
}   // namespace f4m_1406b86c0

// @f4 0x1406b8790
// BGSProcedureTreeSequence::BGSProcedureTreeSequence
namespace f4m_1406b87a0 {
// The constructor of BGSProcedureTreeSequence: a procedure-tree branch that runs its children one after another.
// src: RTTI (the three vtables it stores)

class TESCondition_1406b87a0 {
public:
    void* head;  // 00
};

void TESCondition_ctor(TESCondition_1406b87a0* a_condition);  // TESCondition's constructor
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);   // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// The branch's child list: a BSTArray of procedure-tree items.
struct ChildArray_1406b87a0 {
    ChildArray_1406b87a0()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~ChildArray_1406b87a0();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// One item of an AI procedure tree.  src: RTTI
class IProcedureTreeItem {
public:
    virtual void Unk00();
};

// A procedure-tree item with conditions.  src: RTTI
class BGSProcedureTreeConditionalItem : public IProcedureTreeItem {
public:
    BGSProcedureTreeConditionalItem() { TESCondition_ctor(&conditions); }

    TESCondition_1406b87a0 conditions;  // 08
};

// A procedure-tree item with child items.  src: RTTI
class BGSProcedureTreeBranch : public BGSProcedureTreeConditionalItem {
public:
    BGSProcedureTreeBranch() {}

    ChildArray_1406b87a0 children;  // 10
};

// Runs its children in order.  src: RTTI
class BGSProcedureTreeSequence : public BGSProcedureTreeBranch {
public:
    BGSProcedureTreeSequence();

    uint32_t current;  // 28
};

BGSProcedureTreeSequence::BGSProcedureTreeSequence() : current(0)
{
}
}   // namespace f4m_1406b87a0

// @f4 0x1406b8880
// BGSProcedureTreeSimultaneousExecState::BGSProcedureTreeSimultaneousExecState   bgsproceduretree.h:390
namespace f4m_1406b8890 {
// The state's virtual table.  src: reasoned name
extern "C" char DAT_142cefeb8[];

// Initialises the first sub-record.  src: reasoned name
extern "C" void* BSTArrayHeapAllocator_ctor(void* aField);

// Initialises the second sub-record.  src: reasoned name
extern "C" void* BSTArrayBase_ctor(void* aField);

// The exec state object.  src: reasoned name
struct Self
{
    void* m_pVtbl;        // 0x00
    char m_a08[0x10];     // 0x08
    char m_a18[0x08];     // 0x18
};

// Initialises the simultaneous exec state.
// src: reasoned name
Self* BGSProcedureTreeSimultaneousExecState_ctor(Self* self)
{
    self->m_pVtbl = DAT_142cefeb8;
    char* sub = (char*)self + 8;
    BSTArrayHeapAllocator_ctor(sub);
    BSTArrayBase_ctor(sub + 0x10);
    return self;
}
}   // namespace f4m_1406b8890

// @f4 0x1406b88c0
// BGSProcedureTreeStacked::BGSProcedureTreeStacked
namespace f4m_1406b88d0 {
struct ConditionList;
struct ArrayHeap;
struct ArrayCount;
void TESCondition_ctor(ConditionList* list) throw();
void BSTArrayHeapAllocator_ctor(ArrayHeap* heap) throw();
void BSTArrayBase_ctor(ArrayCount* count) throw();

// The item's conditions.  src: reasoned name
struct ConditionList {
    void* head;
    ConditionList() { TESCondition_ctor(this); }
};

// The heap block of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { BSTArrayHeapAllocator_ctor(this); }
};

// The count of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { BSTArrayBase_ctor(this); }
};

// The branch's children.  src: reasoned name
struct ChildArray {
    ArrayHeap heap;
    ArrayCount count;
};

// src: RTTI
class BGSProcedureTreeConditionalItem {
public:
    BGSProcedureTreeConditionalItem() {}
    virtual ~BGSProcedureTreeConditionalItem();

    ConditionList conditions;
};

// src: RTTI
class BGSProcedureTreeBranch : public BGSProcedureTreeConditionalItem {
public:
    BGSProcedureTreeBranch() {}
    virtual ~BGSProcedureTreeBranch();

    ChildArray children;
};

// src: RTTI
class BGSProcedureTreeStacked : public BGSProcedureTreeBranch {
public:
    BGSProcedureTreeStacked();
    virtual ~BGSProcedureTreeStacked();

    uint32_t unknown028;
};

// src: PC_PDB_2019 0x1406b88d0
BGSProcedureTreeStacked::BGSProcedureTreeStacked()
    : unknown028(0)
{
}
}   // namespace f4m_1406b88d0

// @f4 0x1406b8ff0
// BSTArray<IProcedureTreeItem *,BSTArrayHeapAllocator>::~BSTArray<IProcedureTreeItem *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1406b9000 {
struct IProcedureTreeItem;  // IProcedureTreeItem
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<IProcedureTreeItem*, BSTArrayHeapAllocator>
struct IProcedureTreeItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void IProcedureTreeItemPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1406b9000

// @f4 0x1406b9030
// BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1406b9040 {
struct BGSProcedureTreeSimultaneousExecState_ChildInfo;  // BGSProcedureTreeSimultaneousExecState::ChildInfo
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>
struct BGSProcedureTreeSimultaneousExecState_ChildInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureTreeSimultaneousExecState_ChildInfoArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1406b9040

// @f4 0x1406b93d0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedureTreeExecState> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBas   bstscattertable.h:1024
namespace f4m_1406b93e0 {
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

struct Entry_1406b93e0 {
    BSFixedString key;
    uint64_t unk08;
    void* ptr10;
};

extern "C" void BSTScatterTableKernel_NoOpFunctor(Entry_1406b93e0* entry, uint64_t* out);

struct Map_1406b93e0 {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[769];
    Entry_1406b93e0* items;

    void BSTScatterTableBase_dtor();
};

void Map_1406b93e0::BSTScatterTableBase_dtor() {
    Entry_1406b93e0* cur = items;
    if (cur != nullptr) {
        uint32_t n = count;
        if (n != 0) {
            do {
                --n;
                if (cur->ptr10 != nullptr) {
                    BSTScatterTableKernel_NoOpFunctor(cur, &cur->unk08);
                    cur->ptr10 = nullptr;
                    cur->key.~BSFixedString();
                }
                ++cur;
            } while (n != 0);
        }
        count = 0;
        unk08 = 0;
        items = nullptr;
        unk0c = 0;
    } else {
        count = 0;
        unk08 = 0;
        unk0c = 0;
    }
}
}   // namespace f4m_1406b93e0

// @f4 0x1406b9470
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedureTreeItem> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSF   bstscattertable.h:1024
namespace f4m_1406b9480 {
struct NamedScatterEntry;

// One slot of the table: a BSFixedString key, its value and the chain link.
struct NamedScatterEntry {
    const char* key;
    void* value;
    NamedScatterEntry* next;
};

// A scatter table keyed by BSFixedString whose slots live in a fixed inline buffer.
struct NamedScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    char storage[0x308];
    NamedScatterEntry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_2(NamedScatterEntry* entry, void** value);
void BSFixedString_dtor(NamedScatterEntry* key);  // BSFixedString destructor

// src: reasoned name (destroys every used slot and empties the table)
void BSTScatterTableBase_dtor_2(NamedScatterTable* table)
{
    NamedScatterEntry* entry = table->entries;
    if (entry) {
        uint32_t count = table->capacity;
        while (count) {
            --count;
            if (entry->next) {
                BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->value);
                entry->next = 0;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }
        table->capacity = 0;
        table->free = 0;
        table->entries = 0;
        table->lastFree = 0;
    } else {
        table->capacity = 0;
        table->free = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_1406b9480

// @f4 0x1406b9610
// BGSProcedureTreeConditionalItem::~BGSProcedureTreeConditionalItem   bgsproceduretree.h:62
namespace f4m_1406b9620 {
// Object with the vtable pointer at 0 and a stored member at 0x8.
struct ImplObject {
    void* vtable;
    char storage_0008;
};

extern char DAT_142cef788;
extern char DAT_142cef648;
void TESCondition_dtor(void* storage);

// Destroys the stored member, then leaves the object with the base vtable.
void BGSProcedureTreeConditionalItem_dtor(ImplObject* object) {
    object->vtable = &DAT_142cef788;
    TESCondition_dtor(&object->storage_0008);
    object->vtable = &DAT_142cef648;
}
}   // namespace f4m_1406b9620

// @f4 0x1406b9640
// BGSProcedureTreeOneChildExecState::~BGSProcedureTreeOneChildExecState   bgsproceduretree.h:230
namespace f4m_1406b9650 {
extern "C" void* BSTSingletonImplicit_QInstance_3();
extern "C" void* BSTFactoryManager_GetFactory(void* self, void* arg);
extern "C" void* DAT_142cef8c8;
extern "C" void* DAT_142c49808;

struct Cls_1406b9650 {
    void* vtable;
    void* unk08;
};

extern "C" void BGSProcedureTreeOneChildExecState_dtor(Cls_1406b9650* self)
{
    void* rsi = self->unk08;
    self->vtable = &DAT_142cef8c8;
    if (rsi != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(rsi);
        void* rbx = reinterpret_cast<void*(*)(void*)>(vtbl[5])(rsi);
        void* rax = BSTSingletonImplicit_QInstance_3();
        void* result = BSTFactoryManager_GetFactory(rax, rbx);
        if (result != nullptr) {
            void** vtbl2 = *reinterpret_cast<void***>(result);
            reinterpret_cast<void(*)(void*, void*)>(vtbl2[2])(result, rsi);
        }
    }
    self->unk08 = nullptr;
    self->vtable = &DAT_142c49808;
}
}   // namespace f4m_1406b9650

// @f4 0x1406b96d0
// BGSProcedureTreeRandomExecState::~BGSProcedureTreeRandomExecState
namespace f4m_1406b96e0 {
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray: the heap block, then the count.  src: modding community (BSTArray layout)
struct HeapArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    // Frees the block and tears both halves down.
    void Destroy()
    {
        if (heap.data) {
            heap.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&heap);
    }
};

// An object whose array sits at +0x18.  src: reasoned name
struct ArrayOwner {
    char unknown000[0x18];
    HeapArray array;

    void BGSProcedureTreeRandomExecState_dtor();
};

void BGSProcedureTreeOneChildExecState_dtor(ArrayOwner* owner);

// Tears the array down, then runs the base teardown.
void ArrayOwner::BGSProcedureTreeRandomExecState_dtor()
{
    array.Destroy();
    BGSProcedureTreeOneChildExecState_dtor(this);
}
}   // namespace f4m_1406b96e0

// @f4 0x1406b9860
// AutoRegisterCreator<BGSAIWorldLocationInteriorCell,BGSAIWorldLocationFactory>::`scalar deleting destructor'
namespace f4m_1406b9870 {
class IAIWorldLocation;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSAIWorldLocationInteriorCell, BGSAIWorldLocationFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IAIWorldLocation>* AutoRegisterCreator_BGSAIWorldLocationInteriorCell_ScalarDeletingDestructor(IBSTCreator<IAIWorldLocation>* creator, uint32_t flags)
{
    creator->IBSTCreator<IAIWorldLocation>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406b9870

// @f4 0x1406b98b0
// AutoRegisterCreator<BGSAIWorldLocationPointRadius,BGSAIWorldLocationFactory>::`scalar deleting destructor'
namespace f4m_1406b98c0 {
// IBSTCreator<IAIWorldLocation> vftable, addressed directly (checker compares resolved addresses).
extern char DAT_142cf0570;

extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls1406b98c0 {
public:
    void* vtbl;         // +0x00

    Cls1406b98c0* AutoRegisterCreator_scalar_deleting_destructor(int flags);
};

Cls1406b98c0* Cls1406b98c0::AutoRegisterCreator_scalar_deleting_destructor(int flags)
{
    vtbl = &DAT_142cf0570;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1406b98c0

// @f4 0x1406b9900
// AutoRegisterCreator<BGSAIWorldLocationPrimitive,BGSAIWorldLocationFactory>::`scalar deleting destructor'
namespace f4m_1406b9910 {
class IAIWorldLocation;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSAIWorldLocationPrimitive, BGSAIWorldLocationFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IAIWorldLocation>* AutoRegisterCreator_BGSAIWorldLocationPrimitive_ScalarDeletingDestructor(IBSTCreator<IAIWorldLocation>* creator, uint32_t flags)
{
    creator->IBSTCreator<IAIWorldLocation>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406b9910

// @f4 0x1406b9950
// AutoRegisterCreator<BGSAIWorldLocationRefRadius,BGSAIWorldLocationFactory>::`scalar deleting destructor'
namespace f4m_1406b9960 {
class IAIWorldLocation;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSAIWorldLocationRefRadius, BGSAIWorldLocationFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IAIWorldLocation>* AutoRegisterCreator_BGSAIWorldLocationRefRadius_ScalarDeletingDestructor(IBSTCreator<IAIWorldLocation>* creator, uint32_t flags)
{
    creator->IBSTCreator<IAIWorldLocation>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406b9960

// @f4 0x1406b99a0
// AutoRegisterCreator<BGSProcedureAcquireExecState,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406b99b0 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureAcquireExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureAcquireExecState_BGSProcedureTreeExecStateFactory_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406b99b0

// @f4 0x1406b99f0
// AutoRegisterCreator<BGSProcedureActivateExecState,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406b9a00 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureActivateExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureActivateExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406b9a00

// @f4 0x1406b9a40
// AutoRegisterCreator<BGSProcedureDialogueActivateExecState,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406b9a50 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureDialogueActivateExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureDialogueActivateExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406b9a50

// @f4 0x1406b9a90
// AutoRegisterCreator<BGSProcedureDialogueExecState,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406b9aa0 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureDialogueExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureDialogueExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406b9aa0

// @f4 0x1406b9ae0
// AutoRegisterCreator<BGSProcedureDoneExecState,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406b9af0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);

class IProcedureTreeExecState;

template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual T* Create() = 0;
};

class ProcedureTreeExecStateCreator : public IBSTCreator<IProcedureTreeExecState>
{
public:
    virtual ~ProcedureTreeExecStateCreator() {}
    virtual IProcedureTreeExecState* Create() { return 0; }
};

ProcedureTreeExecStateCreator* AutoRegisterCreator_scalar_deleting_destructor_2(ProcedureTreeExecStateCreator* creator, unsigned int flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, creator, false);
    }
    return creator;
}
}   // namespace f4m_1406b9af0

// @f4 0x1406b9b30
// AutoRegisterCreator<BGSProcedureEatExecState,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406b9b40 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: reasoned name (an exec-state creator scalar deleting destructor; the base IBSTCreator destructor is inline)
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_scalar_deleting_destructor_3(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406b9b40

// @f4 0x1406b9b80
// AutoRegisterCreator<BGSProcedureEscortExecState,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406b9b90 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureEscortExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureEscortExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406b9b90

// @f4 0x1406b9bd0
// AutoRegisterCreator<BGSProcedureFindExecState,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406b9be0 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureFindExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureFindExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406b9be0

// @f4 0x1406b9c20
// AutoRegisterCreator<BGSProcedureFleeExecState,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406b9c30 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureFleeExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureFleeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406b9c30

// @f4 0x1406b9c70
// AutoRegisterCreator<BGSProcedureFlightGrabExecState,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406b9c80 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureFlightGrabExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureFlightGrabExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406b9c80

// @f4 0x1406b9cc0
// AutoRegisterCreator<BGSProcedureFollowExecState,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406b9cd0 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureFollowExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureFollowExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406b9cd0

// @f4 0x1406b9d10
// AutoRegisterCreator<BGSProcedureGuardExecState,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406b9d20 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureGuardExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureGuardExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406b9d20

// @f4 0x1406b9d60
// AutoRegisterCreator<BGSProcedureHeadtrackExecState,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406b9d70 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureHeadtrackExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureHeadtrackExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406b9d70

// @f4 0x1406b9db0
// AutoRegisterCreator<BGSProcedureHoldPositionExecState,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406b9dc0 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureHoldPositionExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureHoldPositionExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406b9dc0

// @f4 0x1406b9e00
// AutoRegisterCreator<BGSProcedureHoverExecState,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406b9e10 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (AutoRegisterCreator<BGSProcedureHoverExecState, BGSProcedureTreeExecStateFactory> vtable slot 0, the
// scalar deleting destructor)
IBSTCreator<IProcedureTreeExecState>* HoverExecStateCreator_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406b9e10

// @f4 0x1406b9e50
// AutoRegisterCreator<BGSProcedureKeepAnEyeOnExecState,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406b9e60 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureKeepAnEyeOnExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureKeepAnEyeOnExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406b9e60

// @f4 0x1406b9ea0
// AutoRegisterCreator<BGSProcedureLockUnlockExecState,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406b9eb0 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureLockUnlockExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureLockUnlockExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406b9eb0

// @f4 0x1406b9ef0
// AutoRegisterCreator<BGSProcedureOrbitExecState,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406b9f00 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureOrbitExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureOrbitExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406b9f00

// @f4 0x1406b9f40
// AutoRegisterCreator<BGSProcedurePatrolExecState,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406b9f50 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedurePatrolExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedurePatrolExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406b9f50

// @f4 0x1406b9f90
// AutoRegisterCreator<BGSProcedurePlayIdleExecState,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406b9fa0 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedurePlayIdleExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedurePlayIdleExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406b9fa0

// @f4 0x1406b9fe0
// AutoRegisterCreator<BGSProcedureRangeExecState,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406b9ff0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0968;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_destructor_4(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0968;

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
}   // namespace f4m_1406b9ff0

// @f4 0x1406ba030
// AutoRegisterCreator<BGSProcedureSandboxExecState,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406ba040 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureSandboxExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureSandboxExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ba040

// @f4 0x1406ba080
// AutoRegisterCreator<BGSProcedureSayExecState,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406ba090 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureSayExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureSayExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ba090

// @f4 0x1406ba0d0
// AutoRegisterCreator<BGSProcedureSitSleepExecState,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406ba0e0 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (AutoRegisterCreator<BGSProcedureSitSleepExecState, BGSProcedureTreeExecStateFactory> vtable slot 0, the
// scalar deleting destructor)
IBSTCreator<IProcedureTreeExecState>* SitSleepExecStateCreator_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ba0e0

// @f4 0x1406ba120
// AutoRegisterCreator<BGSProcedureStayAwayExecState,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406ba130 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureStayAwayExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureStayAwayExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ba130

// @f4 0x1406ba170
// AutoRegisterCreator<BGSProcedureTravelExecState,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406ba180 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureTravelExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureTravelExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ba180

// @f4 0x1406ba1c0
// AutoRegisterCreator<BGSProcedureTreeProcedure,BSTCreateFactoryManager<BSFixedString,IProcedureTreeItem,32> >::`scalar deleting destructor'
namespace f4m_1406ba1d0 {
class IProcedureTreeItem;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureTreeProcedure, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeItem>* AutoRegisterCreator_BGSProcedureTreeProcedure_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeItem>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeItem>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ba1d0

// @f4 0x1406ba210
// AutoRegisterCreator<BGSProcedureTreeRandom,BSTCreateFactoryManager<BSFixedString,IProcedureTreeItem,32> >::`scalar deleting destructor'
namespace f4m_1406ba220 {
class IProcedureTreeItem;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureTreeRandom, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeItem>* AutoRegisterCreator_BGSProcedureTreeRandom_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeItem>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeItem>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ba220

// @f4 0x1406ba260
// AutoRegisterCreator<BGSProcedureTreeRandomExecState,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406ba270 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureTreeRandomExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureTreeRandomExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ba270

// @f4 0x1406ba2b0
// AutoRegisterCreator<BGSProcedureTreeSequence,BSTCreateFactoryManager<BSFixedString,IProcedureTreeItem,32> >::`scalar deleting destructor'
namespace f4m_1406ba2c0 {
class IProcedureTreeItem;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureTreeSequence, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeItem>* AutoRegisterCreator_BGSProcedureTreeSequence_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeItem>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeItem>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ba2c0

// @f4 0x1406ba300
// AutoRegisterCreator<BGSProcedureTreeSequenceExecState,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406ba310 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureTreeSequenceExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureTreeSequenceExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ba310

// @f4 0x1406ba350
// AutoRegisterCreator<BGSProcedureTreeSimultaneous,BSTCreateFactoryManager<BSFixedString,IProcedureTreeItem,32> >::`scalar deleting destructor'
namespace f4m_1406ba360 {
class IProcedureTreeItem;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureTreeSimultaneous, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeItem>* AutoRegisterCreator_BGSProcedureTreeSimultaneous_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeItem>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeItem>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ba360

// @f4 0x1406ba3a0
// AutoRegisterCreator<BGSProcedureTreeSimultaneousExecState,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406ba3b0 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureTreeSimultaneousExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureTreeSimultaneousExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ba3b0

// @f4 0x1406ba3f0
// AutoRegisterCreator<BGSProcedureTreeStacked,BSTCreateFactoryManager<BSFixedString,IProcedureTreeItem,32> >::`scalar deleting destructor'
namespace f4m_1406ba400 {
class IProcedureTreeItem;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureTreeStacked, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeItem>* AutoRegisterCreator_BGSProcedureTreeStacked_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeItem>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeItem>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ba400

// @f4 0x1406ba440
// AutoRegisterCreator<BGSProcedureTreeStackedExecState,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406ba450 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureTreeStackedExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureTreeStackedExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ba450

// @f4 0x1406ba490
// AutoRegisterCreator<BGSProcedureUseIdleMarkerExecState,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406ba4a0 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureUseIdleMarkerExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureUseIdleMarkerExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ba4a0

// @f4 0x1406ba4e0
// AutoRegisterCreator<BGSProcedureUseMagicExecState,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406ba4f0 {
extern "C" void MemoryManager_UpdateInitState(void *pool, int *state);
extern "C" void MemoryManager_Deallocate(void *pool, void *item, unsigned int mode);
extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[8];
extern "C" char DAT_142cf0968;

struct CreatorStub
{
    // src: RTTI vtable ??_7?$IBSTCreator@VIProcedureTreeExecState@@@@6B@ - IBSTCreatorDestructor
    // block through the shared pool when the low bit of the flag asks for it.
    void *IBSTCreatorDestructor_IProcedureTreeExecState(unsigned char flag);
};

void *CreatorStub::IBSTCreatorDestructor_IProcedureTreeExecState(unsigned char flag)
{
    *(void **)this = &DAT_142cf0968;

    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }

    return this;
}
}   // namespace f4m_1406ba4f0

// @f4 0x1406ba530
// AutoRegisterCreator<BGSProcedureUseWeaponExecState,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406ba540 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureUseWeaponExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureUseWeaponExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ba540

// @f4 0x1406ba580
// AutoRegisterCreator<BGSProcedureWaitExecState,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406ba590 {
struct ProcedureStateCreator
{
    const void* dispatch;

    ProcedureStateCreator* AutoRegisterCreator_scalar_deleting_destructor_5(uint32_t flags);
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142cf0968[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

ProcedureStateCreator* ProcedureStateCreator::AutoRegisterCreator_scalar_deleting_destructor_5(uint32_t flags)
{
    dispatch = DAT_142cf0968;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1406ba590

// @f4 0x1406ba5d0
// AutoRegisterCreator<BGSProcedureWanderExecState,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406ba5e0 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureWanderExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureWanderExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ba5e0

// @f4 0x1406ba620
// AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationInteriorCell,IAIWorldLocation>,BGSAIWorldLocationFactory>::`scalar deleting destructor'
namespace f4m_1406ba630 {
extern "C" void MemoryManager_UpdateInitState(void *pool, int *state);
extern "C" void MemoryManager_Deallocate(void *pool, void *item, unsigned int mode);
extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[8];
extern "C" char DAT_142cf0570;

struct CreatorStub
{
    // src: RTTI vtable ??_7?$IBSTCreator@VIAIWorldLocation@@@@6B@ - IBSTCreatorDestructor
    // block through the shared pool when the low bit of the flag asks for it.
    void *IBSTCreatorDestructor_IAIWorldLocation(unsigned char flag);
};

void *CreatorStub::IBSTCreatorDestructor_IAIWorldLocation(unsigned char flag)
{
    *(void **)this = &DAT_142cf0570;

    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }

    return this;
}
}   // namespace f4m_1406ba630

// @f4 0x1406ba670
// AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationPointRadius,IAIWorldLocation>,BGSAIWorldLocationFactory>::`scalar deleting destructor'
namespace f4m_1406ba680 {
class IAIWorldLocation;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationPointRadius, IAIWorldLocation>, BGSAIWorldLocationFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IAIWorldLocation>* AutoRegisterFactory_BSTDerivedCreator_BGSAIWorldLocationPointRadius_IAIWorldLocation_ScalarDeletingDestructor(IBSTCreator<IAIWorldLocation>* object, uint32_t flags)
{
    object->IBSTCreator<IAIWorldLocation>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406ba680

// @f4 0x1406ba6c0
// AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationPrimitive,IAIWorldLocation>,BGSAIWorldLocationFactory>::`scalar deleting destructor'
namespace f4m_1406ba6d0 {
class IAIWorldLocation;

template <class Product>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

struct WorldLocationCreator : IBSTCreator<IAIWorldLocation>
{
    WorldLocationCreator* AutoRegisterFactory_scalar_deleting_destructor(uint32_t deletionFlags);
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

WorldLocationCreator* WorldLocationCreator::AutoRegisterFactory_scalar_deleting_destructor(uint32_t deletionFlags)
{
    IBSTCreator<IAIWorldLocation>::~IBSTCreator();
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1406ba6d0

// @f4 0x1406ba710
// AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationRefRadius,IAIWorldLocation>,BGSAIWorldLocationFactory>::`scalar deleting destructor'
namespace f4m_1406ba720 {
class IAIWorldLocation;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationRefRadius, IAIWorldLocation>, BGSAIWorldLocationFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IAIWorldLocation>* AutoRegisterFactory_BSTDerivedCreator_BGSAIWorldLocationRefRadius_IAIWorldLocation_ScalarDeletingDestructor(IBSTCreator<IAIWorldLocation>* object, uint32_t flags)
{
    object->IBSTCreator<IAIWorldLocation>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406ba720

// @f4 0x1406ba760
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureAcquireExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406ba770 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

class IProcedureTreeExecState;

// Factory interface that creates objects of a base type.  src: RTTI
template <class Base>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual Base* Create() = 0;
};

// Creator of the acquire procedure execution state (BSTDerivedCreator, RTTI).
class AcquireExecStateCreator : public IBSTCreator<IProcedureTreeExecState>
{
public:
    IProcedureTreeExecState* Create();

    AcquireExecStateCreator* AutoRegisterFactory_scalar_deleting_destructor_2(uint32_t flags);
};

// Deleting destructor: tears down to the creator interface and frees the object when asked to.
AcquireExecStateCreator* AcquireExecStateCreator::AutoRegisterFactory_scalar_deleting_destructor_2(uint32_t flags)
{
    this->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_1406ba770

// @f4 0x1406ba7b0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureActivateExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406ba7c0 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedureActivateExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedureActivateExecState_IProcedureTreeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406ba7c0

// @f4 0x1406ba800
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueActivateExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406ba810 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedureDialogueActivateExecState_IProcedureTreeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406ba810

// @f4 0x1406ba850
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406ba860 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedureDialogueExecState_IProcedureTreeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406ba860

// @f4 0x1406ba8a0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDoneExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406ba8b0 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDoneExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedureDoneExecState_IProcedureTreeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406ba8b0

// @f4 0x1406ba8f0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureEatExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406ba900 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedureEatExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedureEatExecState_IProcedureTreeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406ba900

// @f4 0x1406ba940
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureEscortExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406ba950 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedureEscortExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedureEscortExecState_IProcedureTreeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406ba950

// @f4 0x1406ba990
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFindExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406ba9a0 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFindExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedureFindExecState_IProcedureTreeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406ba9a0

// @f4 0x1406ba9e0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFleeExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406ba9f0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0968;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor_3(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0968;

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
}   // namespace f4m_1406ba9f0

// @f4 0x1406baa30
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFlightGrabExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406baa40 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFlightGrabExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedureFlightGrabExecState_IProcedureTreeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406baa40

// @f4 0x1406baa80
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollowExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406baa90 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollowExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedureFollowExecState_IProcedureTreeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406baa90

// @f4 0x1406baad0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuardExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406baae0 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuardExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedureGuardExecState_IProcedureTreeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406baae0

// @f4 0x1406bab20
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHeadtrackExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406bab30 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHeadtrackExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedureHeadtrackExecState_IProcedureTreeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406bab30

// @f4 0x1406bab70
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHoldPositionExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406bab80 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0968;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor_4(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0968;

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
}   // namespace f4m_1406bab80

// @f4 0x1406babc0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHoverExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406babd0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0968;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor_5(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0968;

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
}   // namespace f4m_1406babd0

// @f4 0x1406bac10
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureKeepAnEyeOnExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406bac20 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0968;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor_6(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0968;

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
}   // namespace f4m_1406bac20

// @f4 0x1406bac60
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureLockUnlockExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406bac70 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0968;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor_7(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0968;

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
}   // namespace f4m_1406bac70

// @f4 0x1406bacb0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureOrbitExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406bacc0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0968;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor_8(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0968;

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
}   // namespace f4m_1406bacc0

// @f4 0x1406bad00
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePatrolExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406bad10 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0968;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor_9(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0968;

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
}   // namespace f4m_1406bad10

// @f4 0x1406bad50
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePlayIdleExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406bad60 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0968;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor_10(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0968;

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
}   // namespace f4m_1406bad60

// @f4 0x1406bada0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureRangeExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406badb0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0968;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor_11(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0968;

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
}   // namespace f4m_1406badb0

// @f4 0x1406badf0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSandboxExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406bae00 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0968;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor_12(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0968;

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
}   // namespace f4m_1406bae00

// @f4 0x1406bae40
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSayExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406bae50 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0968;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor_13(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0968;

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



}   // namespace f4m_1406bae50

// @f4 0x1406bae90
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSitSleepExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406baea0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0968;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor_14(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0968;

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



}   // namespace f4m_1406baea0

// @f4 0x1406baee0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureStayAwayExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406baef0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0968;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor_15(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0968;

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



}   // namespace f4m_1406baef0

// @f4 0x1406baf30
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTravelExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406baf40 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0968;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor_16(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0968;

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



}   // namespace f4m_1406baf40

// @f4 0x1406baf80
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeProcedure,IProcedureTreeItem>,BSTCreateFactoryManager<BSFixedString,IProcedureTreeItem,32> >::`scalar deleting destructor'
namespace f4m_1406baf90 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0738;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor_17(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0738;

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



}   // namespace f4m_1406baf90

// @f4 0x1406bafd0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeRandom,IProcedureTreeItem>,BSTCreateFactoryManager<BSFixedString,IProcedureTreeItem,32> >::`scalar deleting destructor'
namespace f4m_1406bafe0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0738;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor_18(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0738;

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



}   // namespace f4m_1406bafe0

// @f4 0x1406bb020
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeRandomExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406bb030 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0968;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor_19(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0968;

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
}   // namespace f4m_1406bb030

// @f4 0x1406bb070
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeSequence,IProcedureTreeItem>,BSTCreateFactoryManager<BSFixedString,IProcedureTreeItem,32> >::`scalar deleting destructor'
namespace f4m_1406bb080 {
struct MemoryManager;

struct ProcedureTreeFactory
{
    const void* dispatch;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142cf0738[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);

ProcedureTreeFactory* AutoRegisterFactory_scalar_deleting_destructor_20(ProcedureTreeFactory* factory, uint32_t deleteFlags)
{
    factory->dispatch = DAT_142cf0738;
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_1406bb080

// @f4 0x1406bb0c0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeSequenceExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406bb0d0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0968;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor_21(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0968;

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
}   // namespace f4m_1406bb0d0

// @f4 0x1406bb110
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeSimultaneous,IProcedureTreeItem>,BSTCreateFactoryManager<BSFixedString,IProcedureTreeItem,32> >::`scalar deleting destructor'
namespace f4m_1406bb120 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0738;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor_22(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0738;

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
}   // namespace f4m_1406bb120

// @f4 0x1406bb160
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406bb170 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0968;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor_23(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0968;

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
}   // namespace f4m_1406bb170

// @f4 0x1406bb1b0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeStacked,IProcedureTreeItem>,BSTCreateFactoryManager<BSFixedString,IProcedureTreeItem,32> >::`scalar deleting destructor'
namespace f4m_1406bb1c0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* DAT_142cf0738[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ProcedureTreeCreator
{
    const void** vtable;

    ProcedureTreeCreator* AutoRegisterFactory_scalar_deleting_destructor_24(uint8_t deleteFlags);
};

ProcedureTreeCreator* ProcedureTreeCreator::AutoRegisterFactory_scalar_deleting_destructor_24(uint8_t deleteFlags)
{
    vtable = DAT_142cf0738;
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1406bb1c0

// @f4 0x1406bb200
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeStackedExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406bb210 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0968;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor_25(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0968;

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
}   // namespace f4m_1406bb210

// @f4 0x1406bb250
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseIdleMarkerExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406bb260 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0968;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor_26(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0968;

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
}   // namespace f4m_1406bb260

// @f4 0x1406bb2a0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseMagicExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406bb2b0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0968;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor_27(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0968;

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
}   // namespace f4m_1406bb2b0

// @f4 0x1406bb2f0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseWeaponExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406bb300 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0968;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor_28(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0968;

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
}   // namespace f4m_1406bb300

// @f4 0x1406bb340
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWaitExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406bb350 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0968;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor_29(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0968;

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
}   // namespace f4m_1406bb350

// @f4 0x1406bb390
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWanderExecState,IProcedureTreeExecState>,BGSProcedureTreeExecStateFactory>::`scalar deleting destructor'
namespace f4m_1406bb3a0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf0968;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor_30(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf0968;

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
}   // namespace f4m_1406bb3a0

// @f4 0x1406bb3e0
// BGSTypedItem<BGSProcedureDialogueExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bb3f0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49808;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49808;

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



}   // namespace f4m_1406bb3f0

// @f4 0x1406bb430
// BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bb440 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49808;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_destructor_2(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49808;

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



}   // namespace f4m_1406bb440

// @f4 0x1406bb480
// BGSTypedItem<BGSProcedureEatExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bb490 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49808;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_destructor_3(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49808;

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



}   // namespace f4m_1406bb490

// @f4 0x1406bb4d0
// BGSTypedItem<BGSProcedureFindExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bb4e0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49808;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_destructor_4(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49808;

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



}   // namespace f4m_1406bb4e0

// @f4 0x1406bb520
// BGSTypedItem<BGSProcedureHoldPositionExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bb530 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49808;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_destructor_5(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49808;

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



}   // namespace f4m_1406bb530

// @f4 0x1406bb570
// BGSTypedItem<BGSProcedureKeepAnEyeOnExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bb580 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49808;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_destructor_6(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49808;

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



}   // namespace f4m_1406bb580

// @f4 0x1406bb5c0
// BGSTypedItem<BGSProcedureSayExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bb5d0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49808;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_destructor_7(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49808;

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



}   // namespace f4m_1406bb5d0

// @f4 0x1406bb610
// BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::`scalar deleting destructor'
namespace f4m_1406bb620 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSProcedureTreeBranch_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSTypedItem_scalar_deleting_destructor_8(void* object, uint32_t flags)
{
    BGSProcedureTreeBranch_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406bb620

// @f4 0x1406bb670
// BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::`scalar deleting destructor'
namespace f4m_1406bb680 {
// Virtual slot 0 (scalar deleting destructor) of a procedure-tree exec state item: destroys the object and, when
// bit 0 of a_flags is set, returns its memory to the pooled heap.

struct HeapPool
{
	void MemoryManager_UpdateInitState(int32_t* a_initState);
	void MemoryManager_Deallocate(void* a_memory, int32_t a_flags);
};

extern HeapPool DAT_1438cc980;
extern int32_t DAT_1438cce00;

struct PooledObject
{
	void BGSProcedureTreeOneChildExecState_dtor();
	PooledObject* BGSTypedItem_scalar_deleting_destructor_9(uint32_t a_flags);

	uint64_t unk00;  // 00
};

PooledObject* PooledObject::BGSTypedItem_scalar_deleting_destructor_9(uint32_t a_flags)
{
	BGSProcedureTreeOneChildExecState_dtor();
	if (a_flags & 1) {
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
		DAT_1438cc980.MemoryManager_Deallocate(this, 0);
	}
	return this;
}
}   // namespace f4m_1406bb680

// @f4 0x1406bb6d0
// BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::`scalar deleting destructor'
namespace f4m_1406bb6e0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSProcedureTreeBranch_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSTypedItem_scalar_deleting_destructor_10(void* object, uint32_t flags)
{
    BGSProcedureTreeBranch_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406bb6e0

// @f4 0x1406bb730
// BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::`scalar deleting destructor'
namespace f4m_1406bb740 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSProcedureTreeOneChildExecState_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSTypedItem_scalar_deleting_destructor_11(void* object, uint32_t flags)
{
    BGSProcedureTreeOneChildExecState_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406bb740

// @f4 0x1406bb790
// BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::`scalar deleting destructor'
namespace f4m_1406bb7a0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSProcedureTreeBranch_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSTypedItem_scalar_deleting_destructor_12(void* object, uint32_t flags)
{
    BGSProcedureTreeBranch_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406bb7a0

// @f4 0x1406bb7f0
// BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bb800 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49808;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_destructor_13(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49808;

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



}   // namespace f4m_1406bb800

// @f4 0x1406bb840
// BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::`scalar deleting destructor'
namespace f4m_1406bb850 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSProcedureTreeBranch_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSTypedItem_scalar_deleting_destructor_14(void* object, uint32_t flags)
{
    BGSProcedureTreeBranch_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406bb850

// @f4 0x1406bb8a0
// BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::`scalar deleting destructor'
namespace f4m_1406bb8b0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSProcedureTreeOneChildExecState_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSTypedItem_scalar_deleting_destructor_15(void* object, uint32_t flags)
{
    BGSProcedureTreeOneChildExecState_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406bb8b0

// @f4 0x1406bb900
// BGSTypedItem<BGSProcedureWaitExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bb910 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49808;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_destructor_16(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49808;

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



}   // namespace f4m_1406bb910

// @f4 0x1406bb950
// BSTDerivedCreator<BGSAIWorldLocationInteriorCell,IAIWorldLocation>::`scalar deleting destructor'
namespace f4m_1406bb960 {
class IAIWorldLocation;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (BSTDerivedCreator<BGSAIWorldLocationInteriorCell, IAIWorldLocation> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IAIWorldLocation>* BSTDerivedCreator_BGSAIWorldLocationInteriorCell_ScalarDeletingDestructor(IBSTCreator<IAIWorldLocation>* creator, uint32_t flags)
{
    creator->IBSTCreator<IAIWorldLocation>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bb960

// @f4 0x1406bb9a0
// BSTDerivedCreator<BGSAIWorldLocationPointRadius,IAIWorldLocation>::`scalar deleting destructor'
namespace f4m_1406bb9b0 {
class IAIWorldLocation;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (BSTDerivedCreator<BGSAIWorldLocationPointRadius, IAIWorldLocation> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IAIWorldLocation>* BSTDerivedCreator_BGSAIWorldLocationPointRadius_ScalarDeletingDestructor(IBSTCreator<IAIWorldLocation>* creator, uint32_t flags)
{
    creator->IBSTCreator<IAIWorldLocation>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bb9b0

// @f4 0x1406bb9f0
// BSTDerivedCreator<BGSAIWorldLocationPrimitive,IAIWorldLocation>::`scalar deleting destructor'
namespace f4m_1406bba00 {
class IAIWorldLocation;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (BSTDerivedCreator<BGSAIWorldLocationPrimitive, IAIWorldLocation> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IAIWorldLocation>* BSTDerivedCreator_BGSAIWorldLocationPrimitive_ScalarDeletingDestructor(IBSTCreator<IAIWorldLocation>* creator, uint32_t flags)
{
    creator->IBSTCreator<IAIWorldLocation>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bba00

// @f4 0x1406bba40
// BSTDerivedCreator<BGSAIWorldLocationRefRadius,IAIWorldLocation>::`scalar deleting destructor'
namespace f4m_1406bba50 {
class IAIWorldLocation;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (BSTDerivedCreator<BGSAIWorldLocationRefRadius, IAIWorldLocation> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IAIWorldLocation>* BSTDerivedCreator_BGSAIWorldLocationRefRadius_ScalarDeletingDestructor(IBSTCreator<IAIWorldLocation>* creator, uint32_t flags)
{
    creator->IBSTCreator<IAIWorldLocation>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bba50

// @f4 0x1406bba90
// BSTDerivedCreator<BGSProcedureAcquireExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bbaa0 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (BSTDerivedCreator<BGSProcedureAcquireExecState, IProcedureTreeExecState> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureAcquireExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bbaa0

// @f4 0x1406bbae0
// BSTDerivedCreator<BGSProcedureActivateExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bbaf0 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (BSTDerivedCreator<BGSProcedureActivateExecState, IProcedureTreeExecState> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureActivateExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bbaf0

// @f4 0x1406bbb30
// BSTDerivedCreator<BGSProcedureDialogueActivateExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bbb40 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (BSTDerivedCreator<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureDialogueActivateExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bbb40

// @f4 0x1406bbb80
// BSTDerivedCreator<BGSProcedureDialogueExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bbb90 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (BSTDerivedCreator<BGSProcedureDialogueExecState, IProcedureTreeExecState> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureDialogueExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bbb90

// @f4 0x1406bbbd0
// BSTDerivedCreator<BGSProcedureDoneExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bbbe0 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (BSTDerivedCreator<BGSProcedureDoneExecState, IProcedureTreeExecState> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureDoneExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bbbe0

// @f4 0x1406bbc20
// BSTDerivedCreator<BGSProcedureEatExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bbc30 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (BSTDerivedCreator<BGSProcedureEatExecState, IProcedureTreeExecState> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureEatExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bbc30

// @f4 0x1406bbc70
// BSTDerivedCreator<BGSProcedureEscortExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bbc80 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (BSTDerivedCreator<BGSProcedureEscortExecState, IProcedureTreeExecState> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureEscortExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bbc80

// @f4 0x1406bbcc0
// BSTDerivedCreator<BGSProcedureFindExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bbcd0 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (BSTDerivedCreator<BGSProcedureFindExecState, IProcedureTreeExecState> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureFindExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bbcd0

// @f4 0x1406bbd10
// BSTDerivedCreator<BGSProcedureFleeExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bbd20 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (BSTDerivedCreator<BGSProcedureFleeExecState, IProcedureTreeExecState> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureFleeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bbd20

// @f4 0x1406bbd60
// BSTDerivedCreator<BGSProcedureFlightGrabExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bbd70 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureFlightGrabExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureFlightGrabExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bbd70

// @f4 0x1406bbdb0
// BSTDerivedCreator<BGSProcedureFollowExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bbdc0 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureFollowExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureFollowExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bbdc0

// @f4 0x1406bbe00
// BSTDerivedCreator<BGSProcedureGuardExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bbe10 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureGuardExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureGuardExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bbe10

// @f4 0x1406bbe50
// BSTDerivedCreator<BGSProcedureHeadtrackExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bbe60 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureHeadtrackExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureHeadtrackExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bbe60

// @f4 0x1406bbea0
// BSTDerivedCreator<BGSProcedureHoldPositionExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bbeb0 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureHoldPositionExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureHoldPositionExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bbeb0

// @f4 0x1406bbef0
// BSTDerivedCreator<BGSProcedureHoverExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bbf00 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureHoverExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureHoverExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bbf00

// @f4 0x1406bbf40
// BSTDerivedCreator<BGSProcedureKeepAnEyeOnExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bbf50 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureKeepAnEyeOnExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureKeepAnEyeOnExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bbf50

// @f4 0x1406bbf90
// BSTDerivedCreator<BGSProcedureLockUnlockExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bbfa0 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureLockUnlockExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureLockUnlockExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bbfa0

// @f4 0x1406bbfe0
// BSTDerivedCreator<BGSProcedureOrbitExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bbff0 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureOrbitExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureOrbitExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bbff0

// @f4 0x1406bc030
// BSTDerivedCreator<BGSProcedurePatrolExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bc040 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedurePatrolExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedurePatrolExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bc040

// @f4 0x1406bc080
// BSTDerivedCreator<BGSProcedurePlayIdleExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bc090 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedurePlayIdleExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedurePlayIdleExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bc090

// @f4 0x1406bc0d0
// BSTDerivedCreator<BGSProcedureRangeExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bc0e0 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureRangeExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureRangeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bc0e0

// @f4 0x1406bc120
// BSTDerivedCreator<BGSProcedureSandboxExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bc130 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureSandboxExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureSandboxExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bc130

// @f4 0x1406bc170
// BSTDerivedCreator<BGSProcedureSayExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bc180 {
class IProcedureTreeExecState;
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
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* BSTDerivedCreator_scalar_deleting_destructor(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class IBSTCreator<IProcedureTreeExecState>;
}   // namespace f4m_1406bc180

// @f4 0x1406bc1c0
// BSTDerivedCreator<BGSProcedureSitSleepExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bc1d0 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureSitSleepExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureSitSleepExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bc1d0

// @f4 0x1406bc210
// BSTDerivedCreator<BGSProcedureStayAwayExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bc220 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureStayAwayExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureStayAwayExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bc220

// @f4 0x1406bc260
// BSTDerivedCreator<BGSProcedureTravelExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bc270 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureTravelExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureTravelExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bc270

// @f4 0x1406bc2b0
// BSTDerivedCreator<BGSProcedureTreeProcedure,IProcedureTreeItem>::`scalar deleting destructor'
namespace f4m_1406bc2c0 {
class IProcedureTreeItem;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureTreeProcedure, IProcedureTreeItem>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeItem>* BSTDerivedCreator_BGSProcedureTreeProcedure_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeItem>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeItem>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bc2c0

// @f4 0x1406bc300
// BSTDerivedCreator<BGSProcedureTreeRandom,IProcedureTreeItem>::`scalar deleting destructor'
namespace f4m_1406bc310 {
struct CreatorDispatch;
struct MemoryManager;

extern const CreatorDispatch DAT_142cf0738;
extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct RandomProcedureCreator {
    const CreatorDispatch* dispatch;

    RandomProcedureCreator* BSTDerivedCreator_scalar_deleting_destructor_2(uint32_t destructionFlags);
};

RandomProcedureCreator* RandomProcedureCreator::BSTDerivedCreator_scalar_deleting_destructor_2(uint32_t destructionFlags)
{
    dispatch = &DAT_142cf0738;
    if (destructionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1406bc310

// @f4 0x1406bc350
// BSTDerivedCreator<BGSProcedureTreeRandomExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bc360 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureTreeRandomExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureTreeRandomExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bc360

// @f4 0x1406bc3a0
// BSTDerivedCreator<BGSProcedureTreeSequence,IProcedureTreeItem>::`scalar deleting destructor'
namespace f4m_1406bc3b0 {
class IProcedureTreeItem;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureTreeSequence, IProcedureTreeItem>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeItem>* BSTDerivedCreator_BGSProcedureTreeSequence_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeItem>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeItem>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bc3b0

// @f4 0x1406bc3f0
// BSTDerivedCreator<BGSProcedureTreeSequenceExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bc400 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureTreeSequenceExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureTreeSequenceExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bc400

// @f4 0x1406bc440
// BSTDerivedCreator<BGSProcedureTreeSimultaneous,IProcedureTreeItem>::`scalar deleting destructor'
namespace f4m_1406bc450 {
class IProcedureTreeItem;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureTreeSimultaneous, IProcedureTreeItem>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeItem>* BSTDerivedCreator_BGSProcedureTreeSimultaneous_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeItem>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeItem>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bc450

// @f4 0x1406bc490
// BSTDerivedCreator<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bc4a0 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureTreeSimultaneousExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureTreeSimultaneousExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bc4a0

// @f4 0x1406bc4e0
// BSTDerivedCreator<BGSProcedureTreeStacked,IProcedureTreeItem>::`scalar deleting destructor'
namespace f4m_1406bc4f0 {
class IProcedureTreeItem;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureTreeStacked, IProcedureTreeItem>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeItem>* BSTDerivedCreator_BGSProcedureTreeStacked_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeItem>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeItem>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bc4f0

// @f4 0x1406bc530
// BSTDerivedCreator<BGSProcedureTreeStackedExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bc540 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureTreeStackedExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureTreeStackedExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bc540

// @f4 0x1406bc580
// BSTDerivedCreator<BGSProcedureUseIdleMarkerExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bc590 {
class IProcedureTreeExecState;

// The creator interface for one product type.  src: RTTI
template <class T>
struct IBSTCreator {
    const void* const* vtable;
};

struct HeapManager;

extern const void* DAT_142cf0968[];
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
void MemoryManager_Deallocate(HeapManager* manager, void* memory, bool aligned);

// Scalar deleting destructor of an exec-state creator: resets the vtable to the interface and frees the object when asked.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_scalar_deleting_destructor_3(IBSTCreator<IProcedureTreeExecState>* creator, unsigned int flags)
{
    creator->vtable = DAT_142cf0968;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, creator, false);
    }
    return creator;
}
}   // namespace f4m_1406bc590

// @f4 0x1406bc5d0
// BSTDerivedCreator<BGSProcedureUseMagicExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bc5e0 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureUseMagicExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureUseMagicExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bc5e0

// @f4 0x1406bc620
// BSTDerivedCreator<BGSProcedureUseWeaponExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bc630 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureUseWeaponExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureUseWeaponExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bc630

// @f4 0x1406bc670
// BSTDerivedCreator<BGSProcedureWaitExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bc680 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureWaitExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureWaitExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bc680

// @f4 0x1406bc6c0
// BSTDerivedCreator<BGSProcedureWanderExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bc6d0 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureWanderExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureWanderExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bc6d0

// @f4 0x1406bc710
// BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedureTreeExecState> const *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1406bc720 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace f4m_1406bc720

// @f4 0x1406bc770
// BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedureTreeItem> const *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1406bc780 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern "C" void BSFixedString_dtor(void* string);
extern "C" void MemoryManager_UpdateInitState(char* buffer, unsigned* fence);
extern "C" void MemoryManager_Deallocate(char* buffer, void* block, bool freeIt);

struct ProcedureItemCreatorEntry
{
	void* Key;
	void* Value;
	ProcedureItemCreatorEntry* pNext;
};

// BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedureTreeItem> const *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor' // src: PDB 1.10.155
ProcedureItemCreatorEntry* BSTScatterTableEntry_scalar_deleting_destructor_2(ProcedureItemCreatorEntry* entry, int flags)
{
	entry->pNext = nullptr;
	BSFixedString_dtor(entry);
	if (flags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState((char*)DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate((char*)DAT_1438cc980, entry, false);
	}
	return entry;
}
}   // namespace f4m_1406bc780

// @f4 0x1406bc7d0
// IBSTCreator<IAIWorldLocation>::`scalar deleting destructor'
namespace f4m_1406bc7e0 {
class IAIWorldLocation;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (IBSTCreator<IAIWorldLocation> vtable slot 0, the scalar deleting destructor)
IBSTCreator<IAIWorldLocation>* IBSTCreator_IAIWorldLocation_ScalarDeletingDestructor(IBSTCreator<IAIWorldLocation>* creator, uint32_t flags)
{
    creator->IBSTCreator<IAIWorldLocation>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bc7e0

// @f4 0x1406bc820
// IBSTCreator<IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406bc830 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (IBSTCreator<IProcedureTreeExecState> vtable slot 0, the scalar deleting destructor)
IBSTCreator<IProcedureTreeExecState>* IBSTCreator_IProcedureTreeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406bc830

// @f4 0x1406bc870
// IBSTCreator<IProcedureTreeItem>::`scalar deleting destructor'
namespace f4m_1406bc880 {
// MemoryManager globals and functions // src: PDB 1.10.155
extern const void * const DAT_142cf0738;
extern void *DAT_1438cc980;
extern unsigned int DAT_1438cce00;

void *MemoryManager_UpdateInitState(void *a1, void *a2);
void *MemoryManager_Deallocate(void *a1, void *a2, int a3);

struct IBSTCreator_IProcedureTreeItem {
    const void *vftable;
};

void *IBSTCreator_scalar_deleting_destructor(IBSTCreator_IProcedureTreeItem *thisPtr, int a2)
{
    thisPtr->vftable = &DAT_142cf0738;
    if (a2 & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, thisPtr, 0);
    }
    return thisPtr;
}
}   // namespace f4m_1406bc880

// @f4 0x1406bc8c0
// BGSProcedureDialogueExecState::`scalar deleting destructor'
namespace f4m_1406bc8d0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSProcedureDialogueExecState_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSProcedureDialogueExecState_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSProcedureDialogueExecState_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406bc8d0

// @f4 0x1406bc920
// BGSProcedureDoneExecState::`scalar deleting destructor'
namespace f4m_1406bc930 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49808;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSProcedureDoneExecState_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49808;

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
}   // namespace f4m_1406bc930

// @f4 0x1406bc970
// BGSProcedureEatExecState::`scalar deleting destructor'
namespace f4m_1406bc980 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSProcedureEatExecState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureEatExecState_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSProcedureEatExecState_dtor(apArg1, apArg2);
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
}   // namespace f4m_1406bc980

// @f4 0x1406bc9d0
// BGSProcedureFindExecState::`scalar deleting destructor'
namespace f4m_1406bc9e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSProcedureFindExecState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureFindExecState_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSProcedureFindExecState_dtor(apArg1, apArg2);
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
}   // namespace f4m_1406bc9e0

// @f4 0x1406bca30
// BGSProcedureHoldPositionExecState::`scalar deleting destructor'
namespace f4m_1406bca40 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);

struct PackageData
{
    PackageData* BGSProcedureHoldPositionExecState_scalar_deleting_destructor(uint32_t deletionFlags);
};

void BGSProcedureHoldPositionExecState_dtor(PackageData* data);

PackageData* PackageData::BGSProcedureHoldPositionExecState_scalar_deleting_destructor(uint32_t deletionFlags)
{
    BGSProcedureHoldPositionExecState_dtor(this);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1406bca40

// @f4 0x1406bca90
// BGSProcedureKeepAnEyeOnExecState::`scalar deleting destructor'
namespace f4m_1406bcaa0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSProcedureKeepAnEyeOnExecState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureKeepAnEyeOnExecState_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSProcedureKeepAnEyeOnExecState_dtor(apArg1, apArg2);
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
}   // namespace f4m_1406bcaa0

// @f4 0x1406bcaf0
// BGSProcedureSayExecState::`scalar deleting destructor'
namespace f4m_1406bcb00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSProcedureSayExecState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureSayExecState_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSProcedureSayExecState_dtor(apArg1, apArg2);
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
}   // namespace f4m_1406bcb00

// @f4 0x1406bcb50
// BGSProcedureTreeBranch::`scalar deleting destructor'
namespace f4m_1406bcb60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSProcedureTreeBranch_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTreeBranch_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSProcedureTreeBranch_dtor(apArg1, apArg2);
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
}   // namespace f4m_1406bcb60

// @f4 0x1406bcbb0
// BGSProcedureTreeConditionalItem::`scalar deleting destructor'
namespace f4m_1406bcbc0 {
extern const void* const DAT_142cef788[];
void TESCondition_dtor(void* subobject);
extern const void* const DAT_142cef648[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BGSProcedureTreeConditionalItem; REASONED destroys the object and conditionally releases its storage.
void* DeleteBGSProcedureTreeConditionalItem(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cef788;
    TESCondition_dtor(static_cast<unsigned char*>(object) + 8);
    *static_cast<const void* const**>(object) = DAT_142cef648;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1406bcbc0

// @f4 0x1406bcc20
// BGSProcedureTreeOneChildExecState::`scalar deleting destructor'
namespace f4m_1406bcc30 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// Execution state of a one-child procedure tree node (BGSProcedureTreeOneChildExecState).
struct ProcedureTreeOneChildExecState
{
    ProcedureTreeOneChildExecState* BGSProcedureTreeOneChildExecState_scalar_deleting_destructor(uint32_t flags);
};

void BGSProcedureTreeOneChildExecState_dtor(ProcedureTreeOneChildExecState* controller);

// Deleting destructor: runs the base destructor and frees the object when asked to.
ProcedureTreeOneChildExecState* ProcedureTreeOneChildExecState::BGSProcedureTreeOneChildExecState_scalar_deleting_destructor(uint32_t flags)
{
    BGSProcedureTreeOneChildExecState_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_1406bcc30

// @f4 0x1406bcc80
// BGSProcedureTreeRandom::`scalar deleting destructor'
namespace f4m_1406bcc90 {
struct MemoryManager;

class BGSProcedureTreeRandom
{
public:
    BGSProcedureTreeRandom* BGSProcedureTreeRandom_scalar_deleting_destructor(uint32_t deletionFlags);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BGSProcedureTreeBranch_dtor(BGSProcedureTreeRandom* tree);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

BGSProcedureTreeRandom* BGSProcedureTreeRandom::BGSProcedureTreeRandom_scalar_deleting_destructor(uint32_t deletionFlags)
{
    BGSProcedureTreeBranch_dtor(this);
    const uint32_t freeStorage = 1;
    if (deletionFlags & freeStorage)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1406bcc90

// @f4 0x1406bcce0
// BGSProcedureTreeRandomExecState::`scalar deleting destructor'
namespace f4m_1406bccf0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    int m28; // +0x28
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* BGSProcedureTreeOneChildExecState_dtor(Object*);
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*, int);
void* BSTArrayHeapAllocator_dtor(void*);

Object* BGSProcedureTreeRandomExecState_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m18 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m18, apArg2);
        apArg1->m28 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m28);
    BSTArrayHeapAllocator_dtor(&apArg1->m18);
    BGSProcedureTreeOneChildExecState_dtor(apArg1);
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
}   // namespace f4m_1406bccf0

// @f4 0x1406bcd70
// BGSProcedureTreeSequence::`scalar deleting destructor'
namespace f4m_1406bcd80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSProcedureTreeBranch_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTreeSequence_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSProcedureTreeBranch_dtor(apArg1, apArg2);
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
}   // namespace f4m_1406bcd80

// @f4 0x1406bcdd0
// BGSProcedureTreeSequenceExecState::`scalar deleting destructor'
namespace f4m_1406bcde0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSProcedureTreeOneChildExecState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTreeSequenceExecState_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSProcedureTreeOneChildExecState_dtor(apArg1, apArg2);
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
}   // namespace f4m_1406bcde0

// @f4 0x1406bce30
// BGSProcedureTreeSimultaneous::`scalar deleting destructor'
namespace f4m_1406bce40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSProcedureTreeBranch_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTreeSimultaneous_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSProcedureTreeBranch_dtor(apArg1, apArg2);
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
}   // namespace f4m_1406bce40

// @f4 0x1406bce90
// BGSProcedureTreeSimultaneousExecState::`scalar deleting destructor'
namespace f4m_1406bcea0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c49808[];
extern unsigned char DAT_142cefeb8[];
extern unsigned char DAT_1438cc980[];
void* BGSProcedureTreeSimultaneousExecState_RecycleChildren(Object*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

void* BGSProcedureTreeSimultaneousExecState_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cefeb8;
    BGSProcedureTreeSimultaneousExecState_RecycleChildren(apArg1, apArg2);
    if (apArg1->m8 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m8);
        apArg1->m18 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m18);
    BSTArrayHeapAllocator_dtor(&apArg1->m8);
    apArg1->m0 = DAT_142c49808;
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
}   // namespace f4m_1406bcea0

// @f4 0x1406bcf30
// BGSProcedureTreeStacked::`scalar deleting destructor'
namespace f4m_1406bcf40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSProcedureTreeBranch_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTreeStacked_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSProcedureTreeBranch_dtor(apArg1, apArg2);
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
}   // namespace f4m_1406bcf40

// @f4 0x1406bcf90
// BGSProcedureTreeStackedExecState::`scalar deleting destructor'
namespace f4m_1406bcfa0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

class BGSProcedureTreeStackedExecState
{
public:
    BGSProcedureTreeStackedExecState* BGSProcedureTreeStackedExecState_scalar_deleting_destructor(uint32_t flags);
};

void BGSProcedureTreeOneChildExecState_dtor(BGSProcedureTreeStackedExecState* object);

// Deleting destructor: runs the destructor and frees the object when asked to.
BGSProcedureTreeStackedExecState* BGSProcedureTreeStackedExecState::BGSProcedureTreeStackedExecState_scalar_deleting_destructor(uint32_t flags)
{
    BGSProcedureTreeOneChildExecState_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_1406bcfa0

// @f4 0x1406bcff0
// BGSProcedureWaitExecState::`scalar deleting destructor'
namespace f4m_1406bd000 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSProcedureWaitExecState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureWaitExecState_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSProcedureWaitExecState_dtor(apArg1, apArg2);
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
}   // namespace f4m_1406bd000

// @f4 0x1406bd050
// IProcedureTreeItem::`scalar deleting destructor'
namespace f4m_1406bd060 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cef648;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* IProcedureTreeItem_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cef648;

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
}   // namespace f4m_1406bd060

// @f4 0x1406bd0a0
// BSTArray<IProcedureTreeItem *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1406bd0b0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_3(PointerArray* array, void* const& item) {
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
}   // namespace f4m_1406bd0b0

// @f4 0x1406bd100
// BGSProcedureTreeBranch::AddChild   bgsproceduretree.h:164
namespace f4m_1406bd110 {
// src: RTTI (BGSProcedureTreeBranch, virtual slot 18) and a reasoned name: appends a child item to the branch's
// child array (+0x10).

class IProcedureTreeItem;

struct ChildArray1406bd110 : BSTArrayHeapAllocator, BSTArrayBase
{
    void push_back(IProcedureTreeItem* item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(IProcedureTreeItem*));
        if (index != 0xffffffff)
            ::new ((void*)&((IProcedureTreeItem**)data)[index]) IProcedureTreeItem*(item);
    }
};

// src: RTTI (BGSProcedureTreeBranch)
class BGSProcedureTreeBranch
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void AddChild(IProcedureTreeItem* child);

    void* unk08;                    // 08
    ChildArray1406bd110 children;   // 10
};

void BGSProcedureTreeBranch::AddChild(IProcedureTreeItem* child)
{
    children.push_back(child);
}
}   // namespace f4m_1406bd110

// @f4 0x1406bd160
// BSTArray<IProcedureTreeItem *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1406bd170 {
struct IProcedureTreeItem;  // IProcedureTreeItem

// BSTArray<IProcedureTreeItem*, BSTArrayHeapAllocator>
struct IProcedureTreeItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IProcedureTreeItemPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(IProcedureTreeItem*));
}
}   // namespace f4m_1406bd170

// @f4 0x1406bd1d0
// BGSProcedureTreeBranch::CanHaveFlagOverrides   bgsproceduretree.h:177
namespace f4m_1406bd1e0 {
class BGSProcedureTreeBranch;

bool BGSProcedureTreeBranch_CanHaveFlagOverrides(const BGSProcedureTreeBranch*)
{
    return false;
}
}   // namespace f4m_1406bd1e0

// @f4 0x1406bd1e0
// BGSProcedureTreeSimultaneous::CanHaveFlagOverrides   bgsproceduretree.h:361
namespace f4m_1406bd1f0 {
class BGSProcedureTreeSimultaneous;

bool BGSProcedureTreeSimultaneous_CanHaveFlagOverrides(const BGSProcedureTreeSimultaneous*)
{
    return true;
}
}   // namespace f4m_1406bd1f0

// @f4 0x1406bd1f0
// BGSProcedureDoneExecState::CleanUp   bgsprocedure.h:376
namespace f4m_1406bd200 {
// src: RTTI .?AVBGSProcedureDoneExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureDoneExecState {
public:
    virtual void BGSProcedureDoneExecState_CleanUp();  // vtable slot 1
    virtual void BGSProcedureDoneExecState_RecycleChildren();  // vtable slot 2
};

// Does nothing in this class.
void BGSProcedureDoneExecState::BGSProcedureDoneExecState_CleanUp()
{
}
}   // namespace f4m_1406bd200

// @f4 0x1406bd200
// BGSProcedureTreeOneChildExecState::CleanUp   bgsproceduretree.h:236
namespace f4m_1406bd210 {
struct VirtualObject {
  virtual void Unknown00();
  virtual void Unknown08();
};

struct Holder {
  void *unk00;
  VirtualObject *object;
};

void BGSProcedureTreeOneChildExecState_CleanUp(Holder *holder) {
  VirtualObject *object = holder->object;
  if (object) {
    object->Unknown08();
  }
}
}   // namespace f4m_1406bd210

// @f4 0x1406bd220
// BGSProcedureTreeSimultaneousExecState::CleanUp   bgsproceduretree.h:438
namespace f4m_1406bd230 {
class Object
{
public:
    virtual void unknown000();
    virtual void unknown008(void* handler);
};

struct Item
{
    uint8_t unknown000[8];
    Object* object;
};

struct Collection
{
    uint8_t unknown000[8];
    Item* data;
    uint8_t unknown010[8];
    uint32_t count;
};

void BGSProcedureTreeSimultaneousExecState_CleanUp(Collection* collection, void* handler)
{
    uint32_t count = collection->count;
    Item* end = 0;
    Item* begin = 0;
    if (count != 0)
    {
        begin = collection->data;
        end = begin + count;
    }
    for (Item* item = begin; item != end; ++item)
        item->object->unknown008(handler);
}
}   // namespace f4m_1406bd230

// @f4 0x1406bd280
// BSTArray<IProcedureTreeItem *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1406bd290 {
struct IProcedureTreeItem;  // IProcedureTreeItem

// BSTArray<IProcedureTreeItem*, BSTArrayHeapAllocator>
struct IProcedureTreeItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void IProcedureTreeItemPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1406bd290

// @f4 0x1406bd2b0
// BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1406bd2c0 {
struct BGSProcedureTreeSimultaneousExecState_ChildInfo;  // BGSProcedureTreeSimultaneousExecState::ChildInfo

// BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>
struct BGSProcedureTreeSimultaneousExecState_ChildInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSProcedureTreeSimultaneousExecState_ChildInfoArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1406bd2c0

// @f4 0x1406bd2e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IAIWorldLocation> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSF   bstscattertable.h:209
namespace f4m_1406bd2f0 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void BSFixedString_ctor_2(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedString_ctor_2(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_1406bd2f0

// @f4 0x1406bd330
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedureTreeExecState> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapB   bstscattertable.h:209
namespace f4m_1406bd340 {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct BSFixedString_14060ee40 {
    void* data;
};

struct Target_14060ee40 {
    BSFixedString_14060ee40 str;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void BSTScatterTableKernel_ConstructEntry_2(Target_14060ee40* self, uint64_t a2, const void* a3, const uint64_t* a4)
{
    if (self == nullptr) {
        return;
    }
    BSFixedString_ctor_2(&self->str, a3);
    uint64_t v = *a4;
    self->unk10 = a2;
    self->unk08 = v;
}
}   // namespace f4m_1406bd340

// @f4 0x1406bd380
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedureTreeItem> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<B   bstscattertable.h:209
namespace f4m_1406bd390 {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct BSFixedString_14060ee40 {
    void* data;
};

struct Target_14060ee40 {
    BSFixedString_14060ee40 str;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void BSTScatterTableKernel_ConstructEntry_3(Target_14060ee40* self, uint64_t a2, const void* a3, const uint64_t* a4)
{
    if (self == nullptr) {
        return;
    }
    BSFixedString_ctor_2(&self->str, a3);
    uint64_t v = *a4;
    self->unk10 = a2;
    self->unk08 = v;
}
}   // namespace f4m_1406bd390

// @f4 0x1406bd3d0
// BSTDerivedCreator<BGSAIWorldLocationInteriorCell,IAIWorldLocation>::Create   bstcreatefactory.h:110
namespace f4m_1406bd3e0 {
class MemoryManager;
class BGSAIWorldLocationInteriorCell;
class IAIWorldLocation;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSAIWorldLocationInteriorCell* BGSAIWorldLocationInteriorCell_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSAIWorldLocationInteriorCell, IAIWorldLocation> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSAIWorldLocationInteriorCell* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSAIWorldLocationInteriorCell* BSTDerivedCreator<BGSAIWorldLocationInteriorCell, IAIWorldLocation>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x20;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BGSAIWorldLocationInteriorCell_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406bd3e0

// @f4 0x1406bd420
// BSTDerivedCreator<BGSAIWorldLocationPointRadius,IAIWorldLocation>::Create   bstcreatefactory.h:110
namespace f4m_1406bd430 {
class MemoryManager;
class BGSAIWorldLocationPointRadius;
class IAIWorldLocation;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSAIWorldLocationPointRadius* BGSAIWorldLocationPointRadius_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSAIWorldLocationPointRadius, IAIWorldLocation> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSAIWorldLocationPointRadius* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSAIWorldLocationPointRadius* BSTDerivedCreator<BGSAIWorldLocationPointRadius, IAIWorldLocation>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x38;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BGSAIWorldLocationPointRadius_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406bd430

// @f4 0x1406bd470
// BSTDerivedCreator<BGSAIWorldLocationPrimitive,IAIWorldLocation>::Create   bstcreatefactory.h:110
namespace f4m_1406bd480 {
class MemoryManager;
class BGSAIWorldLocationPrimitive;
class IAIWorldLocation;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSAIWorldLocationPrimitive* BGSAIWorldLocationPrimitive_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSAIWorldLocationPrimitive, IAIWorldLocation> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSAIWorldLocationPrimitive* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSAIWorldLocationPrimitive* BSTDerivedCreator<BGSAIWorldLocationPrimitive, IAIWorldLocation>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x80;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BGSAIWorldLocationPrimitive_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406bd480

// @f4 0x1406bd4c0
// BSTDerivedCreator<BGSAIWorldLocationRefRadius,IAIWorldLocation>::Create   bstcreatefactory.h:110
namespace f4m_1406bd4d0 {
class MemoryManager;
class BGSAIWorldLocationRefRadius;
class IAIWorldLocation;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSAIWorldLocationRefRadius* BGSAIWorldLocationRefRadius_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSAIWorldLocationRefRadius, IAIWorldLocation> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSAIWorldLocationRefRadius* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSAIWorldLocationRefRadius* BSTDerivedCreator<BGSAIWorldLocationRefRadius, IAIWorldLocation>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x20;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BGSAIWorldLocationRefRadius_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406bd4d0

// @f4 0x1406bd510
// BSTDerivedCreator<BGSProcedureAcquireExecState,IProcedureTreeExecState>::Create   bstcreatefactory.h:110
namespace f4m_1406bd520 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void BGSProcedureAcquireExecState_ctor(void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTDerivedCreator_Create()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_Allocate(DAT_1438cc980, 72, 0, 0);
    if (result != 0) {
        BGSProcedureAcquireExecState_ctor(result);
    }
}
}   // namespace f4m_1406bd520

// @f4 0x1406bd560
// BSTDerivedCreator<BGSProcedureActivateExecState,IProcedureTreeExecState>::Create   bstcreatefactory.h:110
namespace f4m_1406bd570 {
class MemoryManager;
class BGSProcedureActivateExecState;
class IProcedureTreeExecState;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureActivateExecState* BGSProcedureActivateExecState_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureActivateExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureActivateExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureActivateExecState* BSTDerivedCreator<BGSProcedureActivateExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x68;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BGSProcedureActivateExecState_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406bd570

// @f4 0x1406bd5b0
// BSTDerivedCreator<BGSProcedureDialogueActivateExecState,IProcedureTreeExecState>::Create   bstcreatefactory.h:110
namespace f4m_1406bd5c0 {
class MemoryManager;
class BGSProcedureDialogueActivateExecState;
class IProcedureTreeExecState;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureDialogueActivateExecState* BGSProcedureDialogueActivateExecState_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureDialogueActivateExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureDialogueActivateExecState* BSTDerivedCreator<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x40;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BGSProcedureDialogueActivateExecState_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406bd5c0

// @f4 0x1406bd680
// BSTDerivedCreator<BGSProcedureDoneExecState,IProcedureTreeExecState>::Create   bstcreatefactory.h:110
namespace f4m_1406bd690 {
class MemoryManager {
public:
  void *Allocate(size_t bytes, uint32_t alignment, bool zero);
};
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager *manager, uint32_t *state);
class IProcedureTreeExecState {
public:
  virtual ~IProcedureTreeExecState();
};
class BGSProcedureDoneExecState : public IProcedureTreeExecState {
public:
  BGSProcedureDoneExecState() {}
  virtual ~BGSProcedureDoneExecState();
};
// src: RTTI for the derived procedure-state creator, reasoned allocation and
// construction.
IProcedureTreeExecState *CreateProcedureDoneExecState(void *creator) {
  (void)creator;
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
  void *memory =
      DAT_1438cc980.Allocate(sizeof(BGSProcedureDoneExecState), 0, false);
  return new (memory) BGSProcedureDoneExecState();
}
}   // namespace f4m_1406bd690

// @f4 0x1406bd6d0
// BSTDerivedCreator<BGSProcedureEatExecState,IProcedureTreeExecState>::Create   bstcreatefactory.h:110
namespace f4m_1406bd6e0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};

class TESBoundObject;
template<class T, class Base> class BGSTypedItem : public Base {};

class BGSProcedureEatExecState : public BGSTypedItem<BGSProcedureEatExecState, IProcedureTreeExecState> {
public:
    BGSProcedureEatExecState() : pTargetFoodObject(0), uiTargetFoodType(0), bAteRealFood(false), bCreateFakeFood(true) {}
    virtual ~BGSProcedureEatExecState();
private:
    TESBoundObject* pTargetFoodObject;
    unsigned uiTargetFoodType;
    bool bAteRealFood;
    bool bCreateFakeFood;
};

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x1406bd6e0
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template IProcedureTreeExecState* BSTDerivedCreator<BGSProcedureEatExecState, IProcedureTreeExecState>::Create() const;
}   // namespace f4m_1406bd6e0

// @f4 0x1406bd740
// BSTDerivedCreator<BGSProcedureEscortExecState,IProcedureTreeExecState>::Create   bstcreatefactory.h:110
namespace f4m_1406bd750 {
class MemoryManager;
class BGSProcedureEscortExecState;
class IProcedureTreeExecState;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureEscortExecState* BGSProcedureEscortExecState_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureEscortExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureEscortExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureEscortExecState* BSTDerivedCreator<BGSProcedureEscortExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x80;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BGSProcedureEscortExecState_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406bd750

// @f4 0x1406bd790
// BSTDerivedCreator<BGSProcedureFindExecState,IProcedureTreeExecState>::Create   bstcreatefactory.h:110
namespace f4m_1406bd7a0 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned) throw();
void  MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI
class IProcedureTreeExecState
{
public:
    IProcedureTreeExecState() throw() {}
    virtual ~IProcedureTreeExecState();
};

// src: RTTI
class BGSProcedureFindExecState : public IProcedureTreeExecState
{
public:
    BGSProcedureFindExecState() throw() : unk08(NULL), unk10(0), unk14(true) {}
    virtual ~BGSProcedureFindExecState();

    void*    unk08; // 0x08
    uint32_t unk10; // 0x10
    bool     unk14; // 0x14
};

// src: RTTI (BSTDerivedCreator<BGSProcedureFindExecState, IProcedureTreeExecState>)
struct FindExecStateCreator_1406bd7a0
{
    virtual void Unk00();
    virtual IProcedureTreeExecState* Create(); // slot 1
};

// Virtual slot 1: creates a new find state.
IProcedureTreeExecState* FindExecStateCreator_1406bd7a0::Create()
{
    void* memory = MemoryManager_Allocate(&MemoryManager::GetSingleton(), sizeof(BGSProcedureFindExecState), 0, false);
    return new (memory) BGSProcedureFindExecState();
}
}   // namespace f4m_1406bd7a0

// @f4 0x1406bd800
// BSTDerivedCreator<BGSProcedureFleeExecState,IProcedureTreeExecState>::Create   bstcreatefactory.h:110
namespace f4m_1406bd810 {
class MemoryManager;
class BGSProcedureFleeExecState;
class IProcedureTreeExecState;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureFleeExecState* BGSProcedureFleeExecState_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureFleeExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureFleeExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureFleeExecState* BSTDerivedCreator<BGSProcedureFleeExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x68;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BGSProcedureFleeExecState_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406bd810

// @f4 0x1406bd850
// BSTDerivedCreator<BGSProcedureFlightGrabExecState,IProcedureTreeExecState>::Create   bstcreatefactory.h:110
namespace f4m_1406bd860 {
class MemoryManager;
class BGSProcedureFlightGrabExecState;
class IProcedureTreeExecState;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureFlightGrabExecState* BGSProcedureFlightGrabExecState_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureFlightGrabExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureFlightGrabExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureFlightGrabExecState* BSTDerivedCreator<BGSProcedureFlightGrabExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x20;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BGSProcedureFlightGrabExecState_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406bd860

// @f4 0x1406bd8a0
// BSTDerivedCreator<BGSProcedureFollowExecState,IProcedureTreeExecState>::Create   bstcreatefactory.h:110
namespace f4m_1406bd8b0 {
class MemoryManager;
class BGSProcedureFollowExecState;
class IProcedureTreeExecState;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureFollowExecState* BGSProcedureFollowExecState_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureFollowExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureFollowExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureFollowExecState* BSTDerivedCreator<BGSProcedureFollowExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x70;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BGSProcedureFollowExecState_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406bd8b0

// @f4 0x1406bd8f0
// BSTDerivedCreator<BGSProcedureGuardExecState,IProcedureTreeExecState>::Create   bstcreatefactory.h:110
namespace f4m_1406bd900 {
class MemoryManager;
class BGSProcedureGuardExecState;
class IProcedureTreeExecState;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureGuardExecState* BGSProcedureGuardExecState_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureGuardExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureGuardExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureGuardExecState* BSTDerivedCreator<BGSProcedureGuardExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x30;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BGSProcedureGuardExecState_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406bd900

// @f4 0x1406bd940
// BSTDerivedCreator<BGSProcedureHeadtrackExecState,IProcedureTreeExecState>::Create   bstcreatefactory.h:110
namespace f4m_1406bd950 {
class MemoryManager;
class BGSProcedureHeadtrackExecState;
class IProcedureTreeExecState;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureHeadtrackExecState* BGSProcedureHeadtrackExecState_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureHeadtrackExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureHeadtrackExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureHeadtrackExecState* BSTDerivedCreator<BGSProcedureHeadtrackExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x10;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BGSProcedureHeadtrackExecState_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406bd950

// @f4 0x1406bd990
// BSTDerivedCreator<BGSProcedureHoldPositionExecState,IProcedureTreeExecState>::Create   bstcreatefactory.h:110
namespace f4m_1406bd9a0 {
// MemoryManager::Instance's scratch allocator state and the new state's vftable.
extern const unsigned char DAT_142cf0338[]; // BGSProcedureHoldPositionExecState vftable  // src: RTTI
extern unsigned char DAT_1438cc980[];       // MemoryManager::Instance cbuffer
extern unsigned DAT_1438cce00;              // MemoryManager::Instance uiinitFence

void MemoryManager_UpdateInitState(__int64 cbuffer, __int64 fence);
__int64 MemoryManager_Allocate(__int64 cbuffer, int size, int alignment, int zeroInit);

struct BGSProcedureHoldPositionExecState // src: PDB 1.10.155
{
    const void* vftable;
    void* field_8;
    void* field_10;
    void* field_18;

    static void* operator new(size_t size);
    BGSProcedureHoldPositionExecState();
};

void* BGSProcedureHoldPositionExecState::operator new(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState((__int64)DAT_1438cc980, (__int64)&DAT_1438cce00);
    return (void*)MemoryManager_Allocate((__int64)DAT_1438cc980, (int)size, 0, 0);
}

BGSProcedureHoldPositionExecState::BGSProcedureHoldPositionExecState()
    : vftable(DAT_142cf0338), field_8(nullptr), field_10(nullptr), field_18(nullptr) {}

// BSTDerivedCreator<BGSProcedureHoldPositionExecState,IProcedureTreeExecState>::Create  // src: PDB 1.10.155
__int64 BSTDerivedCreator_Create_2(__int64 creator)
{
    return (__int64) new BGSProcedureHoldPositionExecState();
}
}   // namespace f4m_1406bd9a0

// @f4 0x1406bda00
// BSTDerivedCreator<BGSProcedureHoverExecState,IProcedureTreeExecState>::Create   bstcreatefactory.h:110
namespace f4m_1406bda10 {
class MemoryManager;
class BGSProcedureHoverExecState;
class IProcedureTreeExecState;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureHoverExecState* BGSProcedureHoverExecState_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureHoverExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureHoverExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureHoverExecState* BSTDerivedCreator<BGSProcedureHoverExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x20;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BGSProcedureHoverExecState_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406bda10

// @f4 0x1406bda50
// BSTDerivedCreator<BGSProcedureKeepAnEyeOnExecState,IProcedureTreeExecState>::Create   bstcreatefactory.h:110
namespace f4m_1406bda60 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// The interface the creator returns.  src: modding community (Buffout 4 PDB, name)
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};

// What the keep-an-eye-on procedure keeps while it runs.  src: RTTI (vtable name); layout src: reasoned
class BGSProcedureKeepAnEyeOnExecState : public IProcedureTreeExecState {
public:
    BGSProcedureKeepAnEyeOnExecState() : target(0), location(0)
    {
    }
    ~BGSProcedureKeepAnEyeOnExecState();

    void* target;
    void* location;
};

// Allocates and constructs a new BGSProcedureKeepAnEyeOnExecState.  src: modding community (Buffout 4 PDB)
template <>
IProcedureTreeExecState* BSTDerivedCreator<BGSProcedureKeepAnEyeOnExecState, IProcedureTreeExecState>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x18, 0, false);  // sizeof(BGSProcedureKeepAnEyeOnExecState)
    return memory ? new (memory) BGSProcedureKeepAnEyeOnExecState : 0;
}
}   // namespace f4m_1406bda60

// @f4 0x1406bdab0
// BSTDerivedCreator<BGSProcedureLockUnlockExecState,IProcedureTreeExecState>::Create   bstcreatefactory.h:110
namespace f4m_1406bdac0 {
struct MemoryManager;

struct LockUnlockExecState
{
    const void* vtable;
    void* currentRequest;
    uint16_t phase;
    bool active;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
LockUnlockExecState* BGSProcedureLockUnlockExecState_ctor(void* memory);

LockUnlockExecState* BSTDerivedCreator_Create_3()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(LockUnlockExecState), 0, false);
    return memory ? BGSProcedureLockUnlockExecState_ctor(memory) : nullptr;
}
}   // namespace f4m_1406bdac0

// @f4 0x1406bdb00
// BSTDerivedCreator<BGSProcedureOrbitExecState,IProcedureTreeExecState>::Create   bstcreatefactory.h:110
namespace f4m_1406bdb10 {
class MemoryManager;
class BGSProcedureOrbitExecState;
class IProcedureTreeExecState;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureOrbitExecState* BGSProcedureOrbitExecState_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureOrbitExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureOrbitExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureOrbitExecState* BSTDerivedCreator<BGSProcedureOrbitExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x20;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BGSProcedureOrbitExecState_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406bdb10

// @f4 0x1406bdb50
// BSTDerivedCreator<BGSProcedurePatrolExecState,IProcedureTreeExecState>::Create   bstcreatefactory.h:110
namespace f4m_1406bdb60 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void BGSProcedurePatrolExecState_ctor(void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTDerivedCreator_Create_4()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_Allocate(DAT_1438cc980, 128, 0, 0);
    if (result != 0) {
        BGSProcedurePatrolExecState_ctor(result);
    }
}
}   // namespace f4m_1406bdb60

// @f4 0x1406bdba0
// BSTDerivedCreator<BGSProcedurePlayIdleExecState,IProcedureTreeExecState>::Create   bstcreatefactory.h:110
namespace f4m_1406bdbb0 {
class MemoryManager;
class BGSProcedurePlayIdleExecState;
class IProcedureTreeExecState;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedurePlayIdleExecState* BGSProcedurePlayIdleExecState_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedurePlayIdleExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedurePlayIdleExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedurePlayIdleExecState* BSTDerivedCreator<BGSProcedurePlayIdleExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x28;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BGSProcedurePlayIdleExecState_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406bdbb0

// @f4 0x1406bdbf0
// BSTDerivedCreator<BGSProcedureRangeExecState,IProcedureTreeExecState>::Create   bstcreatefactory.h:110
namespace f4m_1406bdc00 {
// Creates a VBGSProcedureRangeExecState through its BSTDerivedCreator virtual slot 1.
// src: RTTI (?$BSTDerivedCreator@VBGSProcedureRangeExecState@@VIProcedureTreeExecState, slot 1 Create)

extern "C" int32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void MemoryManager_UpdateInitState(void* manager, void* state);
extern "C" void* MemoryManager_Allocate(void* manager, size_t bytes, uint32_t a3, uint32_t a4);
extern "C" void* BGSProcedureRangeExecState_ctor(void* object);

void* CreateVBGSProcedureRangeExecState()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* object = MemoryManager_Allocate(&DAT_1438cc980, 0x100, 0, 0);
    if (object)
        return BGSProcedureRangeExecState_ctor(object);
    return nullptr;
}
}   // namespace f4m_1406bdc00

// @f4 0x1406bdc40
// BSTDerivedCreator<BGSProcedureSandboxExecState,IProcedureTreeExecState>::Create   bstcreatefactory.h:110
namespace f4m_1406bdc50 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Allocates from the game heap, setting the heap up first if needed.
inline void* GameHeapAllocate(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

class IProcedureTreeExecState;
class BGSProcedureSandboxExecState;

IProcedureTreeExecState* BGSProcedureSandboxExecState_ctor(void* memory);

// BSTDerivedCreator<BGSProcedureSandboxExecState, IProcedureTreeExecState>.
class SandboxExecStateCreator
{
public:
    IProcedureTreeExecState* BSTDerivedCreator_Create_5();
};

// Creates a new sandbox exec state on the game heap.
IProcedureTreeExecState* SandboxExecStateCreator::BSTDerivedCreator_Create_5()
{
    void* memory = GameHeapAllocate(0xf0);
    return memory ? BGSProcedureSandboxExecState_ctor(memory) : 0;
}
}   // namespace f4m_1406bdc50

// @f4 0x1406bdc90
// BSTDerivedCreator<BGSProcedureSayExecState,IProcedureTreeExecState>::Create   bstcreatefactory.h:110
namespace f4m_1406bdca0 {
class BGSProcedureSayExecState {
public:
    BGSProcedureSayExecState() : unk08(false) {}
    virtual ~BGSProcedureSayExecState() {}
    bool unk08;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* mm, int* guard);

void* BSTDerivedCreator_Create_6() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = DAT_1438cc980.Allocate(0x10, 0, false);
    if (mem != nullptr) {
        return new (mem) BGSProcedureSayExecState();
    }
    return nullptr;
}
}   // namespace f4m_1406bdca0

// @f4 0x1406bdcf0
// BSTDerivedCreator<BGSProcedureSitSleepExecState,IProcedureTreeExecState>::Create   bstcreatefactory.h:110
namespace f4m_1406bdd00 {
class MemoryManager;
class BGSProcedureSitSleepExecState;
class IProcedureTreeExecState;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureSitSleepExecState* BGSProcedureSitSleepExecState_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureSitSleepExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureSitSleepExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureSitSleepExecState* BSTDerivedCreator<BGSProcedureSitSleepExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x28;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BGSProcedureSitSleepExecState_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406bdd00

// @f4 0x1406bdd40
// BSTDerivedCreator<BGSProcedureStayAwayExecState,IProcedureTreeExecState>::Create   bstcreatefactory.h:110
namespace f4m_1406bdd50 {
class MemoryManager;
class BGSProcedureStayAwayExecState;
class IProcedureTreeExecState;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureStayAwayExecState* BGSProcedureStayAwayExecState_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureStayAwayExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureStayAwayExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureStayAwayExecState* BSTDerivedCreator<BGSProcedureStayAwayExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x40;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BGSProcedureStayAwayExecState_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406bdd50

// @f4 0x1406bdd90
// BSTDerivedCreator<BGSProcedureTravelExecState,IProcedureTreeExecState>::Create   bstcreatefactory.h:110
namespace f4m_1406bdda0 {
class MemoryManager;
class BGSProcedureTravelExecState;
class IProcedureTreeExecState;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureTravelExecState* BGSProcedureTravelExecState_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureTravelExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureTravelExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureTravelExecState* BSTDerivedCreator<BGSProcedureTravelExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x30;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BGSProcedureTravelExecState_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406bdda0

// @f4 0x1406bdde0
// BSTDerivedCreator<BGSProcedureTreeProcedure,IProcedureTreeItem>::Create   bstcreatefactory.h:110
namespace f4m_1406bddf0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// src: RTTI (class key)
class IProcedureTreeItem;

// src: RTTI (class key)
class BGSProcedureTreeProcedure {
public:
    // BGSProcedureTreeProcedure::BGSProcedureTreeProcedure  // src: reasoned (the constructor: it returns the object)
    IProcedureTreeItem* BGSProcedureTreeProcedure_ctor();
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// Allocates and constructs a new BGSProcedureTreeProcedure.  src: modding community (Buffout 4 PDB)
template <>
IProcedureTreeItem* BSTDerivedCreator<BGSProcedureTreeProcedure, IProcedureTreeItem>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x18, 0, false);  // sizeof(BGSProcedureTreeProcedure)
    if (memory) {
        return static_cast<BGSProcedureTreeProcedure*>(memory)->BGSProcedureTreeProcedure_ctor();
    }
    return 0;
}
}   // namespace f4m_1406bddf0

// @f4 0x1406bde30
// BSTDerivedCreator<BGSProcedureTreeRandom,IProcedureTreeItem>::Create   bstcreatefactory.h:110
namespace f4m_1406bde40 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// src: RTTI (class key)
class IProcedureTreeItem;

// src: RTTI (class key)
class BGSProcedureTreeRandom {
public:
    // BGSProcedureTreeRandom::BGSProcedureTreeRandom  // src: reasoned (the constructor: it returns the object)
    IProcedureTreeItem* BGSProcedureTreeRandom_ctor();
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// Allocates and constructs a new BGSProcedureTreeRandom.  src: modding community (Buffout 4 PDB)
template <>
IProcedureTreeItem* BSTDerivedCreator<BGSProcedureTreeRandom, IProcedureTreeItem>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x38, 0, false);  // sizeof(BGSProcedureTreeRandom)
    if (memory) {
        return static_cast<BGSProcedureTreeRandom*>(memory)->BGSProcedureTreeRandom_ctor();
    }
    return 0;
}
}   // namespace f4m_1406bde40

// @f4 0x1406bde80
// BSTDerivedCreator<BGSProcedureTreeRandomExecState,IProcedureTreeExecState>::Create   bstcreatefactory.h:110
namespace f4m_1406bde90 {
class MemoryManager;
class BGSProcedureTreeRandomExecState;
class IProcedureTreeExecState;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureTreeRandomExecState* BGSProcedureTreeRandomExecState_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureTreeRandomExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureTreeRandomExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureTreeRandomExecState* BSTDerivedCreator<BGSProcedureTreeRandomExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x30;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BGSProcedureTreeRandomExecState_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406bde90

// @f4 0x1406bded0
// BSTDerivedCreator<BGSProcedureTreeSequence,IProcedureTreeItem>::Create   bstcreatefactory.h:110
namespace f4m_1406bdee0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void BGSProcedureTreeSequence_ctor(void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTDerivedCreator_Create_7()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_Allocate(DAT_1438cc980, 48, 0, 0);
    if (result != 0) {
        BGSProcedureTreeSequence_ctor(result);
    }
}
}   // namespace f4m_1406bdee0

// @f4 0x1406bdf20
// BSTDerivedCreator<BGSProcedureTreeSequenceExecState,IProcedureTreeExecState>::Create   bstcreatefactory.h:110
namespace f4m_1406bdf30 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// The interface the creator returns.  src: modding community (Buffout 4 PDB, name)
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};

// Runs the procedures of a sequence one after another.  src: RTTI (vtable name); layout src: reasoned
class BGSProcedureTreeSequenceExecState : public IProcedureTreeExecState {
public:
    BGSProcedureTreeSequenceExecState() : current(0), index(0)
    {
    }
    ~BGSProcedureTreeSequenceExecState();

    void* current;
    uint32_t index;
};

// Allocates and constructs a new BGSProcedureTreeSequenceExecState.  src: modding community (Buffout 4 PDB)
template <>
IProcedureTreeExecState* BSTDerivedCreator<BGSProcedureTreeSequenceExecState, IProcedureTreeExecState>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x18, 0, false);  // sizeof(BGSProcedureTreeSequenceExecState)
    return memory ? new (memory) BGSProcedureTreeSequenceExecState : 0;
}
}   // namespace f4m_1406bdf30

// @f4 0x1406bdf80
// BSTDerivedCreator<BGSProcedureTreeSimultaneous,IProcedureTreeItem>::Create   bstcreatefactory.h:110
namespace f4m_1406bdf90 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];

extern "C" {
    void* MemoryManager_UpdateInitState(void* aManager, int* aState);
    void* MemoryManager_Allocate(void* aManager, uint32_t aSize, uint32_t aAlign, bool aZero);
    void* BGSProcedureTreeSimultaneous_ctor(void* aObject);
}

// BSTDerivedCreator<VBGSProcedureTreeSimultaneous, IProcedureTreeItem>::Create (virtual slot 1).
// src: RTTI owner class; sibling ?Create@@... BSTDerivedCreator symbols in the shared symbol map.
void* Create() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* object = MemoryManager_Allocate(DAT_1438cc980, 0x40, 0, false);
    if (object) {
        return BGSProcedureTreeSimultaneous_ctor(object);
    }
    return nullptr;
}
}   // namespace f4m_1406bdf90

// @f4 0x1406be050
// BSTDerivedCreator<BGSProcedureTreeStacked,IProcedureTreeItem>::Create   bstcreatefactory.h:110
namespace f4m_1406be060 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void BGSProcedureTreeStacked_ctor(void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTDerivedCreator_Create_8()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_Allocate(DAT_1438cc980, 48, 0, 0);
    if (result != 0) {
        BGSProcedureTreeStacked_ctor(result);
    }
}
}   // namespace f4m_1406be060

// @f4 0x1406be0a0
// BSTDerivedCreator<BGSProcedureTreeStackedExecState,IProcedureTreeExecState>::Create   bstcreatefactory.h:110
namespace f4m_1406be0b0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateMemory(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState() {}
    virtual IProcedureTreeExecState* Create() = 0;
    void* unk08;
    uint32_t unk10;
};

class BGSProcedureTreeStackedExecState : public IProcedureTreeExecState
{
public:
    BGSProcedureTreeStackedExecState()
    {
        unk08 = 0;
        unk10 = 0;
    }
    virtual IProcedureTreeExecState* Create();
};

// Allocates and constructs a stacked execution state.
IProcedureTreeExecState* BSTDerivedCreator_Create_9()
{
    void* memory = AllocateMemory(sizeof(BGSProcedureTreeStackedExecState));
    return memory ? new (memory) BGSProcedureTreeStackedExecState : 0;
}
}   // namespace f4m_1406be0b0

// @f4 0x1406be100
// BSTDerivedCreator<BGSProcedureUseIdleMarkerExecState,IProcedureTreeExecState>::Create   bstcreatefactory.h:110
namespace f4m_1406be110 {
class MemoryManager;
class BGSProcedureUseIdleMarkerExecState;
class IProcedureTreeExecState;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureUseIdleMarkerExecState* BGSProcedureUseIdleMarkerExecState_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureUseIdleMarkerExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureUseIdleMarkerExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureUseIdleMarkerExecState* BSTDerivedCreator<BGSProcedureUseIdleMarkerExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x48;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BGSProcedureUseIdleMarkerExecState_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406be110

// @f4 0x1406be150
// BSTDerivedCreator<BGSProcedureUseMagicExecState,IProcedureTreeExecState>::Create   bstcreatefactory.h:110
namespace f4m_1406be160 {
class MemoryManager;
class BGSProcedureUseMagicExecState;
class IProcedureTreeExecState;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureUseMagicExecState* BGSProcedureUseMagicExecState_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureUseMagicExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureUseMagicExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureUseMagicExecState* BSTDerivedCreator<BGSProcedureUseMagicExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x60;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BGSProcedureUseMagicExecState_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406be160

// @f4 0x1406be1a0
// BSTDerivedCreator<BGSProcedureUseWeaponExecState,IProcedureTreeExecState>::Create   bstcreatefactory.h:110
namespace f4m_1406be1b0 {
class MemoryManager;
class BGSProcedureUseWeaponExecState;
class IProcedureTreeExecState;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureUseWeaponExecState* BGSProcedureUseWeaponExecState_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureUseWeaponExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureUseWeaponExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureUseWeaponExecState* BSTDerivedCreator<BGSProcedureUseWeaponExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x50;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BGSProcedureUseWeaponExecState_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406be1b0

// @f4 0x1406be1f0
// BSTDerivedCreator<BGSProcedureWaitExecState,IProcedureTreeExecState>::Create   bstcreatefactory.h:110
namespace f4m_1406be200 {
// src: RTTI (?$BSTDerivedCreator@VBGSProcedureWaitExecState@@ virtual slot 1)

class BGSProcedureWaitExecState {
public:
    BGSProcedureWaitExecState() : unk08(-1.0f) {}
    virtual ~BGSProcedureWaitExecState() {}

    float unk08;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, void* guard);

BGSProcedureWaitExecState* BSTDerivedCreator_Create_10()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = DAT_1438cc980.Allocate(0x10, 0, false);
    if (mem != 0) {
        return new (mem) BGSProcedureWaitExecState();
    }
    return 0;
}
}   // namespace f4m_1406be200

// @f4 0x1406be250
// BSTDerivedCreator<BGSProcedureWanderExecState,IProcedureTreeExecState>::Create   bstcreatefactory.h:110
namespace f4m_1406be260 {
class MemoryManager;
class BGSProcedureWanderExecState;
class IProcedureTreeExecState;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureWanderExecState* BGSProcedureWanderExecState_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureWanderExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureWanderExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureWanderExecState* BSTDerivedCreator<BGSProcedureWanderExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x30;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BGSProcedureWanderExecState_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406be260

// @f4 0x1406be2c0
// BSTCreateFactoryManager<BSFixedString,IProcedureTreeExecState,256>::Destroy   bstcreatefactory.h:92
namespace f4m_1406be2d0 {
// src: RTTI (class key)
class IProcedureTreeExecState;

// class key unknown (no RTTI)
class BSFixedString;

// Makes and destroys objects of type T.  src: modding community (Buffout 4 PDB)
template <class T>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    // src: reasoned (creator slot 1)
    virtual T* CreateImpl() const = 0;
    // src: reasoned (creator slot 2)
    virtual void DestroyImpl(T* object) const = 0;
};

// src: modding community (Buffout 4 PDB)
template <class T>
class BSTSingletonImplicit;

// The creators registered for each key.  src: modding community (Buffout 4 PDB)
template <class Key, class Factory, uint32_t Size, template <class> class Singleton>
class BSTFactoryManager;

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit> IProcedureTreeExecStateFactoryManager;

template <>
class BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit> {
public:
    // BSTFactoryManager::GetFactory  // src: modding community (Buffout 4 PDB)
    IBSTCreator<IProcedureTreeExecState>* BSTFactoryManager_GetFactory(BSFixedString& key);
};

template <>
class BSTSingletonImplicit<IProcedureTreeExecStateFactoryManager> {
public:
    // BSTSingletonImplicit::QInstance  // src: modding community (Buffout 4 PDB)
    static IProcedureTreeExecStateFactoryManager* BSTSingletonImplicit_QInstance_3();
};

// Creates and destroys objects through the creator registered for a key.  src: modding community (Buffout 4 PDB)
template <class Key, class T, uint32_t Size>
class BSTCreateFactoryManager {
public:
    static T* Create(Key& key);
    static void Destroy(Key& key, T* object);
};

// Destroys a IProcedureTreeExecState with the creator registered for key.  src: modding community (Buffout 4 PDB)
template <>
void BSTCreateFactoryManager<BSFixedString, IProcedureTreeExecState, 256>::Destroy(BSFixedString& key, IProcedureTreeExecState* object)
{
    IBSTCreator<IProcedureTreeExecState>* factory = BSTSingletonImplicit<IProcedureTreeExecStateFactoryManager>::BSTSingletonImplicit_QInstance_3()->BSTFactoryManager_GetFactory(key);
    if (factory) {
        factory->DestroyImpl(object);
    }
}
}   // namespace f4m_1406be2d0

// @f4 0x1406be300
// BSTDerivedCreator<BGSAIWorldLocationInteriorCell,IAIWorldLocation>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IAIWorldLocation_DESTRUCTOR_DECLARED")
namespace f4m_1406be310 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IAIWorldLocation_DESTRUCTOR_DECLARED
#define IAIWorldLocation_DESTRUCTOR_DECLARED
class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
};
#endif

void BSTDerivedCreator_Destroy(void*, IAIWorldLocation* product)
{
    delete product;
}
}   // namespace f4m_1406be310
#pragma pop_macro("IAIWorldLocation_DESTRUCTOR_DECLARED")

// @f4 0x1406be320
// BSTDerivedCreator<BGSAIWorldLocationPointRadius,IAIWorldLocation>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IAIWorldLocation_DESTRUCTOR_DECLARED")
namespace f4m_1406be330 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IAIWorldLocation_DESTRUCTOR_DECLARED
#define IAIWorldLocation_DESTRUCTOR_DECLARED
class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
};
#endif

void BSTDerivedCreator_Destroy_2(void*, IAIWorldLocation* product)
{
    delete product;
}
}   // namespace f4m_1406be330
#pragma pop_macro("IAIWorldLocation_DESTRUCTOR_DECLARED")

// @f4 0x1406be340
// BSTDerivedCreator<BGSAIWorldLocationPrimitive,IAIWorldLocation>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IAIWorldLocation_DESTRUCTOR_DECLARED")
namespace f4m_1406be350 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IAIWorldLocation_DESTRUCTOR_DECLARED
#define IAIWorldLocation_DESTRUCTOR_DECLARED
class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
};
#endif

void BSTDerivedCreator_Destroy_3(void*, IAIWorldLocation* product)
{
    delete product;
}
}   // namespace f4m_1406be350
#pragma pop_macro("IAIWorldLocation_DESTRUCTOR_DECLARED")

// @f4 0x1406be360
// BSTDerivedCreator<BGSAIWorldLocationRefRadius,IAIWorldLocation>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IAIWorldLocation_DESTRUCTOR_DECLARED")
namespace f4m_1406be370 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IAIWorldLocation_DESTRUCTOR_DECLARED
#define IAIWorldLocation_DESTRUCTOR_DECLARED
class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
};
#endif

void BSTDerivedCreator_Destroy_4(void*, IAIWorldLocation* product)
{
    delete product;
}
}   // namespace f4m_1406be370
#pragma pop_macro("IAIWorldLocation_DESTRUCTOR_DECLARED")

// @f4 0x1406be380
// BSTDerivedCreator<BGSProcedureAcquireExecState,IProcedureTreeExecState>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be390 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_5(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be390
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be3a0
// BSTDerivedCreator<BGSProcedureActivateExecState,IProcedureTreeExecState>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be3b0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_6(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be3b0
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be3c0
// BSTDerivedCreator<BGSProcedureDialogueActivateExecState,IProcedureTreeExecState>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be3d0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_7(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be3d0
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be3e0
// BSTDerivedCreator<BGSProcedureDialogueExecState,IProcedureTreeExecState>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be3f0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_8(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be3f0
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be400
// BSTDerivedCreator<BGSProcedureDoneExecState,IProcedureTreeExecState>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be410 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_9(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be410
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be420
// BSTDerivedCreator<BGSProcedureEatExecState,IProcedureTreeExecState>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be430 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_10(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be430
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be440
// BSTDerivedCreator<BGSProcedureEscortExecState,IProcedureTreeExecState>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be450 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_11(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be450
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be460
// BSTDerivedCreator<BGSProcedureFindExecState,IProcedureTreeExecState>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be470 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_12(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be470
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be480
// BSTDerivedCreator<BGSProcedureFleeExecState,IProcedureTreeExecState>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be490 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_13(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be490
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be4a0
// BSTDerivedCreator<BGSProcedureFlightGrabExecState,IProcedureTreeExecState>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be4b0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_14(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be4b0
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be4c0
// BSTDerivedCreator<BGSProcedureFollowExecState,IProcedureTreeExecState>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be4d0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_15(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be4d0
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be4e0
// BSTDerivedCreator<BGSProcedureGuardExecState,IProcedureTreeExecState>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be4f0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_16(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be4f0
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be500
// BSTDerivedCreator<BGSProcedureHeadtrackExecState,IProcedureTreeExecState>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be510 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_17(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be510
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be520
// BSTDerivedCreator<BGSProcedureHoldPositionExecState,IProcedureTreeExecState>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be530 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_18(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be530
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be540
// BSTDerivedCreator<BGSProcedureHoverExecState,IProcedureTreeExecState>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be550 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_19(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be550
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be560
// BSTDerivedCreator<BGSProcedureKeepAnEyeOnExecState,IProcedureTreeExecState>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be570 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_20(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be570
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be580
// BSTDerivedCreator<BGSProcedureLockUnlockExecState,IProcedureTreeExecState>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be590 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_21(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be590
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be5a0
// BSTDerivedCreator<BGSProcedureOrbitExecState,IProcedureTreeExecState>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be5b0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_22(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be5b0
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be5c0
// BSTDerivedCreator<BGSProcedurePatrolExecState,IProcedureTreeExecState>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be5d0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_23(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be5d0
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be5e0
// BSTDerivedCreator<BGSProcedurePlayIdleExecState,IProcedureTreeExecState>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be5f0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_24(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be5f0
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be600
// BSTDerivedCreator<BGSProcedureRangeExecState,IProcedureTreeExecState>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be610 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_25(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be610
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be620
// BSTDerivedCreator<BGSProcedureSandboxExecState,IProcedureTreeExecState>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be630 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_26(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be630
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be640
// BSTDerivedCreator<BGSProcedureSayExecState,IProcedureTreeExecState>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be650 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_27(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be650
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be660
// BSTDerivedCreator<BGSProcedureSitSleepExecState,IProcedureTreeExecState>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be670 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_28(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be670
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be680
// BSTDerivedCreator<BGSProcedureStayAwayExecState,IProcedureTreeExecState>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be690 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_29(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be690
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be6a0
// BSTDerivedCreator<BGSProcedureTravelExecState,IProcedureTreeExecState>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be6b0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_30(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be6b0
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be6c0
// BSTDerivedCreator<BGSProcedureTreeProcedure,IProcedureTreeItem>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeItem_DESTRUCTOR_DECLARED")
namespace f4m_1406be6d0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeItem_DESTRUCTOR_DECLARED
#define IProcedureTreeItem_DESTRUCTOR_DECLARED
class IProcedureTreeItem {
public:
    virtual ~IProcedureTreeItem();
};
#endif

void BSTDerivedCreator_Destroy_31(void*, IProcedureTreeItem* product)
{
    delete product;
}
}   // namespace f4m_1406be6d0
#pragma pop_macro("IProcedureTreeItem_DESTRUCTOR_DECLARED")

// @f4 0x1406be6e0
// BSTDerivedCreator<BGSProcedureTreeRandom,IProcedureTreeItem>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeItem_DESTRUCTOR_DECLARED")
namespace f4m_1406be6f0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeItem_DESTRUCTOR_DECLARED
#define IProcedureTreeItem_DESTRUCTOR_DECLARED
class IProcedureTreeItem {
public:
    virtual ~IProcedureTreeItem();
};
#endif

void BSTDerivedCreator_Destroy_32(void*, IProcedureTreeItem* product)
{
    delete product;
}
}   // namespace f4m_1406be6f0
#pragma pop_macro("IProcedureTreeItem_DESTRUCTOR_DECLARED")

// @f4 0x1406be700
// BSTDerivedCreator<BGSProcedureTreeRandomExecState,IProcedureTreeExecState>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be710 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_33(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be710
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be720
// BSTDerivedCreator<BGSProcedureTreeSequence,IProcedureTreeItem>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeItem_DESTRUCTOR_DECLARED")
namespace f4m_1406be730 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeItem_DESTRUCTOR_DECLARED
#define IProcedureTreeItem_DESTRUCTOR_DECLARED
class IProcedureTreeItem {
public:
    virtual ~IProcedureTreeItem();
};
#endif

void BSTDerivedCreator_Destroy_34(void*, IProcedureTreeItem* product)
{
    delete product;
}
}   // namespace f4m_1406be730
#pragma pop_macro("IProcedureTreeItem_DESTRUCTOR_DECLARED")

// @f4 0x1406be740
// BSTDerivedCreator<BGSProcedureTreeSequenceExecState,IProcedureTreeExecState>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be750 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_35(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be750
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be760
// BSTDerivedCreator<BGSProcedureTreeSimultaneous,IProcedureTreeItem>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeItem_DESTRUCTOR_DECLARED")
namespace f4m_1406be770 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeItem_DESTRUCTOR_DECLARED
#define IProcedureTreeItem_DESTRUCTOR_DECLARED
class IProcedureTreeItem {
public:
    virtual ~IProcedureTreeItem();
};
#endif

void BSTDerivedCreator_Destroy_36(void*, IProcedureTreeItem* product)
{
    delete product;
}
}   // namespace f4m_1406be770
#pragma pop_macro("IProcedureTreeItem_DESTRUCTOR_DECLARED")

// @f4 0x1406be780
// BSTDerivedCreator<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be790 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_37(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be790
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be7a0
// BSTDerivedCreator<BGSProcedureTreeStacked,IProcedureTreeItem>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeItem_DESTRUCTOR_DECLARED")
namespace f4m_1406be7b0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeItem_DESTRUCTOR_DECLARED
#define IProcedureTreeItem_DESTRUCTOR_DECLARED
class IProcedureTreeItem {
public:
    virtual ~IProcedureTreeItem();
};
#endif

void BSTDerivedCreator_Destroy_38(void*, IProcedureTreeItem* product)
{
    delete product;
}
}   // namespace f4m_1406be7b0
#pragma pop_macro("IProcedureTreeItem_DESTRUCTOR_DECLARED")

// @f4 0x1406be7c0
// BSTDerivedCreator<BGSProcedureTreeStackedExecState,IProcedureTreeExecState>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be7d0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_39(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be7d0
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be7e0
// BSTDerivedCreator<BGSProcedureUseIdleMarkerExecState,IProcedureTreeExecState>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be7f0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_40(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be7f0
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be800
// BSTDerivedCreator<BGSProcedureUseMagicExecState,IProcedureTreeExecState>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be810 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_41(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be810
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be820
// BSTDerivedCreator<BGSProcedureUseWeaponExecState,IProcedureTreeExecState>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be830 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_42(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be830
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be840
// BSTDerivedCreator<BGSProcedureWaitExecState,IProcedureTreeExecState>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be850 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_43(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be850
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be860
// BSTDerivedCreator<BGSProcedureWanderExecState,IProcedureTreeExecState>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be870 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_44(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be870
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be880
// BGSProcedureTreeExecStateFactory::DestroySafe   iproceduretreeitem.h:78
namespace f4m_1406be890 {
extern "C" void* BSTSingletonImplicit_QInstance_3();
extern "C" void* BSTFactoryManager_GetFactory(void* self, void* arg);

extern "C" void BGSProcedureTreeExecStateFactory_DestroySafe(void* self)
{
    if (self == nullptr) {
        return;
    }
    void** vtable = *reinterpret_cast<void***>(self);
    typedef void* (__fastcall *Fn28)(void*);
    void* rbx = reinterpret_cast<Fn28>(vtable[5])(self);
    void* rax = BSTSingletonImplicit_QInstance_3();
    void* obj = BSTFactoryManager_GetFactory(rax, rbx);
    if (obj != nullptr) {
        void** vt = *reinterpret_cast<void***>(obj);
        typedef void (__fastcall *Fn10)(void*, void*);
        reinterpret_cast<Fn10>(vt[2])(obj, self);
    }
}
}   // namespace f4m_1406be890

// @f4 0x1406be910
// IProcedureTreeItem::GetAllowPreferredSpeed   iproceduretreeitem.h:130
namespace f4m_1406be920 {
class IProcedureTreeItem;

bool IProcedureTreeItem_GetAllowPreferredSpeed(const IProcedureTreeItem*)
{
    return false;
}
}   // namespace f4m_1406be920

// @f4 0x1406be920
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,IBSTCreator<IProcedureTreeExecState> const *,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedureTreeExecState> const *,256,BSTScatterTableDefaultHas   bsthashmap.h:211
namespace f4m_1406be930 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl(void*);

void BSTHashMapBase_GetAt(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl(&apArg1->m8);
}
}   // namespace f4m_1406be930

// @f4 0x1406be930
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedureTreeExecState> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapB   bstscattertable.h:301
namespace f4m_1406be940 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_2(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1406be940

// @f4 0x1406be990
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedureTreeExecState> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBas   bstscattertable.h:1133
namespace f4m_1406be9a0 {
// BSTScatterTableBase_GetAtImpl: looks a 64-bit key up in a scatter table that keeps its entries in a fixed block inside the table;
// when it is there, copies its value out. Returns whether it was found.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

// A BSTScatterTable with a fixed in-place allocator of 256 entries (field names after CommonLibF4); a private stand-in
// until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    bool BSTScatterTableBase_GetAtImpl(const uint64_t& key, uint64_t& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown018[0x1800];
    Entry* entries;
};

bool ScatterTable::BSTScatterTableBase_GetAtImpl(const uint64_t& key, uint64_t& value) const
{
    uint32_t hash = HashKey(key);
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        value = result->value;
    return found;
}
}   // namespace f4m_1406be9a0

// @f4 0x1406bea30
// IProcedureTreeItem::GetCombatProcedure   iproceduretreeitem.h:125
namespace f4m_1406bea40 {
class IProcedureTreeItem;

bool IProcedureTreeItem_GetCombatProcedure(const IProcedureTreeItem*)
{
    return false;
}
}   // namespace f4m_1406bea40

// @f4 0x1406bea40
// BGSProcedureDialogueExecState::GetDialogueTopicSelection   bgsproceduredialogue.h:85
namespace f4m_1406bea50 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint8_t unk14;
};

void* BGSProcedureDialogueExecState_GetDialogueTopicSelection(UnkObject* self) {
    return &self->unk14;
}
}   // namespace f4m_1406bea50

// @f4 0x1406bea50
// BGSProcedureTreeOneChildExecState::GetDialogueTopicSelection   bgsproceduretree.h:264
namespace f4m_1406bea60 {
// Hands out a value.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void* Get() = 0;  // vtable +0x18
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void* BGSProcedureTreeOneChildExecState_GetDialogueTopicSelection();
};

// The part's value, or null when there is no part.
void* Owner::BGSProcedureTreeOneChildExecState_GetDialogueTopicSelection()
{
    return part ? part->Get() : 0;
}
}   // namespace f4m_1406bea60

// @f4 0x1406bea70
// BGSProcedureTreeSimultaneousExecState::GetDialogueTopicSelection   bgsproceduretree.h:457
namespace f4m_1406bea80 {
class BGSTopicSubtypeUnion;

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual const BGSTopicSubtypeUnion* GetDialogueTopicSelection() const;
};

struct ChildInfo
{
    void* pUnknown00;
    IProcedureTreeExecState* spState;
};

// src: PC_PDB_2019 0x1406bea80
// children array: pointer, capacity, size
class BGSProcedureTreeSimultaneousExecState : public IProcedureTreeExecState
{
public:
    ChildInfo* pChildren;
    unsigned int uiCapacity;
    unsigned int uiUnknown14;
    unsigned int uiSize;
    bool empty() const { return uiSize == 0; }
    ChildInfo* begin() const { return empty() ? 0 : pChildren; }
    ChildInfo* end() const { return empty() ? 0 : pChildren + uiSize; }
    virtual const BGSTopicSubtypeUnion* GetDialogueTopicSelection() const;
};

const BGSTopicSubtypeUnion* BGSProcedureTreeSimultaneousExecState::GetDialogueTopicSelection() const
{
    const BGSTopicSubtypeUnion* r = 0;
    for (ChildInfo* it = begin(), *e = end(); it != e; ++it) {
        if (it->spState) {
            r = it->spState->GetDialogueTopicSelection();
            if (r) break;
        }
    }
    return r;
}
}   // namespace f4m_1406bea80

// @f4 0x1406bead0
// BSTFactoryManager<BSFixedString,IBSTCreator<IProcedureTreeExecState>,256,BSTSingletonImplicit>::GetFactory   bstfactory.h:124
namespace f4m_1406beae0 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_1406beae0 { uint64_t key; void* value; Entry_1406beae0* next; };

struct Table_1406beae0 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_1406beae0* sentinel;
    uint8_t pad18[0x1800];
    Entry_1406beae0* entries;

    __forceinline Entry_1406beae0* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_1406beae0* result = 0;
        if (entries) {
            Entry_1406beae0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_1406beae0 {
    uint8_t pad0[0x8];
    Table_1406beae0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_1406beae0(Owner_1406beae0* table, const uint64_t& key)
{
    void* value = 0;
    Entry_1406beae0* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_1406beae0

// @f4 0x1406beb60
// BGSProcedureTreeBranch::GetFlagOverrides   bgsproceduretree.h:175
namespace f4m_1406beb70 {
class BGSProcedureTreeBranch;

int BGSProcedureTreeBranch_GetFlagOverrides(const BGSProcedureTreeBranch*)
{
    return 0;
}
}   // namespace f4m_1406beb70

// @f4 0x1406beb70
// BGSProcedureTreeSimultaneous::GetFlagOverrides   bgsproceduretree.h:357
namespace f4m_1406beb80 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* BGSProcedureTreeSimultaneous_GetFlagOverrides(UnkObject* self) {
    return self->unk30;
}
}   // namespace f4m_1406beb80

// @f4 0x1406beb80
// BGSProcedureHoldPositionExecState::GetHoldPositionLocation   bgsprocedureholdposition.h:84
namespace f4m_1406beb90 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BGSProcedureHoldPositionExecState_GetHoldPositionLocation(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1406beb90

// @f4 0x1406beb90
// BGSProcedureTreeOneChildExecState::GetHoldPositionLocation   bgsproceduretree.h:266
namespace f4m_1406beba0 {
// Hands out a value.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void* Get() = 0;  // vtable +0x20
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void* BGSProcedureTreeOneChildExecState_GetHoldPositionLocation();
};

// The part's value, or null when there is no part.
void* Owner::BGSProcedureTreeOneChildExecState_GetHoldPositionLocation()
{
    return part ? part->Get() : 0;
}
}   // namespace f4m_1406beba0

// @f4 0x1406bebb0
// BGSProcedureTreeSimultaneousExecState::GetHoldPositionLocation   bgsproceduretree.h:473
namespace f4m_1406bebc0 {
class IProcedureTreeExecState  // src: RTTI
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual IProcedureTreeExecState* Unk04();
};

struct ChildState
{
    void* unk00;
    IProcedureTreeExecState* state;
};

struct ChildStateArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ChildState* begin() { return size == 0 ? 0 : static_cast<ChildState*>(data); }
    ChildState* end() { return size == 0 ? 0 : static_cast<ChildState*>(data) + size; }

};

class BGSProcedureTreeSimultaneousExecState  // src: RTTI
{
public:
    virtual ~BGSProcedureTreeSimultaneousExecState();

    ChildStateArray children;

    IProcedureTreeExecState* BGSProcedureTreeSimultaneousExecState_GetHoldPositionLocation();
};

IProcedureTreeExecState* BGSProcedureTreeSimultaneousExecState::BGSProcedureTreeSimultaneousExecState_GetHoldPositionLocation()
{
    IProcedureTreeExecState* result = 0;
    for (ChildState& child : children)
    {
        if (child.state)
        {
            result = child.state->Unk04();
            if (result)
                break;
        }
    }
    return result;
}
}   // namespace f4m_1406bebc0

// @f4 0x1406bec10
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IAIWorldLocation> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSF   bstscattertable.h:236
namespace f4m_1406bec20 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1406bec20

// @f4 0x1406bec70
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedureTreeExecState> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapB   bstscattertable.h:236
namespace f4m_1406bec80 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_2(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1406bec80

// @f4 0x1406becd0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedureTreeItem> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<B   bstscattertable.h:236
namespace f4m_1406bece0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_3(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1406bece0

// @f4 0x1406bed30
// IProcedureTreeItem::GetSuccessCompletesPackage   iproceduretreeitem.h:124
namespace f4m_1406bed40 {
class IProcedureTreeItem;

bool IProcedureTreeItem_GetSuccessCompletesPackage(const IProcedureTreeItem*)
{
    return false;
}
}   // namespace f4m_1406bed40

// @f4 0x1406bed40
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IAIWorldLocation> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSF   bstscattertable.h:217
namespace f4m_1406bed50 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1406bed50

// @f4 0x1406bed60
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedureTreeExecState> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapB   bstscattertable.h:217
namespace f4m_1406bed70 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_2(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1406bed70

// @f4 0x1406bed80
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedureTreeExecState> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapB   bstscattertable.h:215
namespace f4m_1406bed90 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_3(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1406bed90

// @f4 0x1406beda0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedureTreeItem> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<B   bstscattertable.h:217
namespace f4m_1406bedb0 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_4(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1406bedb0

// @f4 0x1406bedc0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedureTreeExecState> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapB   bstscattertable.h:213
namespace f4m_1406bedd0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1406bedd0

// @f4 0x1406bedd0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedureTreeItem> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<B   bstscattertable.h:213
namespace f4m_1406bede0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_2(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1406bede0

// @f4 0x1406bede0
// BGSTypedItem<BGSAIWorldLocationInteriorCell,BGSAIWorldLocation>::InitSDM   bgstypeditem.h:50
namespace f4m_1406bedf0 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_3[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_3, rcx);
}
}   // namespace f4m_1406bedf0

// @f4 0x1406bedf0
// BGSTypedItem<BGSAIWorldLocationPointRadius,BGSAIWorldLocation>::InitSDM   bgstypeditem.h:50
namespace f4m_1406bee00 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_2[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_2(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_2, rcx);
}
}   // namespace f4m_1406bee00

// @f4 0x1406bee00
// BGSTypedItem<BGSAIWorldLocationPrimitive,BGSAIWorldLocation>::InitSDM   bgstypeditem.h:50
namespace f4m_1406bee10 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_4[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_3(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_4, rcx);
}
}   // namespace f4m_1406bee10

// @f4 0x1406bee10
// BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::InitSDM   bgstypeditem.h:50
namespace f4m_1406bee20 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_4(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName, rcx);
}
}   // namespace f4m_1406bee20

// @f4 0x1406bee20
// BGSTypedItem<BGSProcedureAcquireExecState,IProcedureTreeExecState>::InitSDM   bgstypeditem.h:50
namespace f4m_1406bee30 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_14[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_5(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_14, rcx);
}
}   // namespace f4m_1406bee30

// @f4 0x1406bee30
// BGSTypedItem<BGSProcedureActivateExecState,IProcedureTreeExecState>::InitSDM   bgstypeditem.h:50
namespace f4m_1406bee40 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_15[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_6(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_15, rcx);
}
}   // namespace f4m_1406bee40

// @f4 0x1406bee40
// BGSTypedItem<BGSProcedureDialogueActivateExecState,IProcedureTreeExecState>::InitSDM   bgstypeditem.h:50
namespace f4m_1406bee50 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_16[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_7(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_16, rcx);
}
}   // namespace f4m_1406bee50

// @f4 0x1406bee50
// BGSTypedItem<BGSProcedureDialogueExecState,IProcedureTreeExecState>::InitSDM   bgstypeditem.h:50
namespace f4m_1406bee60 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_17[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_8(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_17, rcx);
}
}   // namespace f4m_1406bee60

// @f4 0x1406bee60
// BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::InitSDM   bgstypeditem.h:50
namespace f4m_1406bee70 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_18[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_9(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_18, rcx);
}
}   // namespace f4m_1406bee70

// @f4 0x1406bee70
// BGSTypedItem<BGSProcedureEatExecState,IProcedureTreeExecState>::InitSDM   bgstypeditem.h:50
namespace f4m_1406bee80 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_19[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_10(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_19, rcx);
}
}   // namespace f4m_1406bee80

// @f4 0x1406bee80
// BGSTypedItem<BGSProcedureEscortExecState,IProcedureTreeExecState>::InitSDM   bgstypeditem.h:50
namespace f4m_1406bee90 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_20[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_11(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_20, rcx);
}
}   // namespace f4m_1406bee90

// @f4 0x1406bee90
// BGSTypedItem<BGSProcedureFindExecState,IProcedureTreeExecState>::InitSDM   bgstypeditem.h:50
namespace f4m_1406beea0 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_21[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_12(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_21, rcx);
}
}   // namespace f4m_1406beea0

// @f4 0x1406beea0
// BGSTypedItem<BGSProcedureFleeExecState,IProcedureTreeExecState>::InitSDM   bgstypeditem.h:50
namespace f4m_1406beeb0 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_22[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_13(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_22, rcx);
}
}   // namespace f4m_1406beeb0

// @f4 0x1406beeb0
// BGSTypedItem<BGSProcedureFlightGrabExecState,IProcedureTreeExecState>::InitSDM   bgstypeditem.h:50
namespace f4m_1406beec0 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_23[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_14(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_23, rcx);
}
}   // namespace f4m_1406beec0

// @f4 0x1406beec0
// BGSTypedItem<BGSProcedureFollowExecState,IProcedureTreeExecState>::InitSDM   bgstypeditem.h:50
namespace f4m_1406beed0 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_24[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_15(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_24, rcx);
}
}   // namespace f4m_1406beed0

// @f4 0x1406beed0
// BGSTypedItem<BGSProcedureGuardExecState,IProcedureTreeExecState>::InitSDM   bgstypeditem.h:50
namespace f4m_1406beee0 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_25[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_16(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_25, rcx);
}
}   // namespace f4m_1406beee0

// @f4 0x1406beee0
// BGSTypedItem<BGSProcedureHeadtrackExecState,IProcedureTreeExecState>::InitSDM   bgstypeditem.h:50
namespace f4m_1406beef0 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_26[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_17(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_26, rcx);
}
}   // namespace f4m_1406beef0

// @f4 0x1406beef0
// BGSTypedItem<BGSProcedureHoldPositionExecState,IProcedureTreeExecState>::InitSDM   bgstypeditem.h:50
namespace f4m_1406bef00 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_27[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_18(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_27, rcx);
}
}   // namespace f4m_1406bef00

// @f4 0x1406bef00
// BGSTypedItem<BGSProcedureHoverExecState,IProcedureTreeExecState>::InitSDM   bgstypeditem.h:50
namespace f4m_1406bef10 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_28[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_19(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_28, rcx);
}
}   // namespace f4m_1406bef10

// @f4 0x1406bef10
// BGSTypedItem<BGSProcedureKeepAnEyeOnExecState,IProcedureTreeExecState>::InitSDM   bgstypeditem.h:50
namespace f4m_1406bef20 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_29[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_20(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_29, rcx);
}
}   // namespace f4m_1406bef20

// @f4 0x1406bef20
// BGSTypedItem<BGSProcedureLockUnlockExecState,IProcedureTreeExecState>::InitSDM   bgstypeditem.h:50
namespace f4m_1406bef30 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_30[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_21(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_30, rcx);
}
}   // namespace f4m_1406bef30

// @f4 0x1406bef30
// BGSTypedItem<BGSProcedureOrbitExecState,IProcedureTreeExecState>::InitSDM   bgstypeditem.h:50
namespace f4m_1406bef40 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_31[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_22(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_31, rcx);
}
}   // namespace f4m_1406bef40

// @f4 0x1406bef40
// BGSTypedItem<BGSProcedurePatrolExecState,IProcedureTreeExecState>::InitSDM   bgstypeditem.h:50
namespace f4m_1406bef50 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_32[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_23(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_32, rcx);
}
}   // namespace f4m_1406bef50

// @f4 0x1406bef50
// BGSTypedItem<BGSProcedurePlayIdleExecState,IProcedureTreeExecState>::InitSDM   bgstypeditem.h:50
namespace f4m_1406bef60 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_33[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_24(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_33, rcx);
}
}   // namespace f4m_1406bef60

// @f4 0x1406bef60
// BGSTypedItem<BGSProcedureRangeExecState,IProcedureTreeExecState>::InitSDM   bgstypeditem.h:50
namespace f4m_1406bef70 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_44[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_25(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_44, rcx);
}
}   // namespace f4m_1406bef70

// @f4 0x1406bef70
// BGSTypedItem<BGSProcedureSandboxExecState,IProcedureTreeExecState>::InitSDM   bgstypeditem.h:50
namespace f4m_1406bef80 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_34[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_26(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_34, rcx);
}
}   // namespace f4m_1406bef80

// @f4 0x1406bef80
// BGSTypedItem<BGSProcedureSayExecState,IProcedureTreeExecState>::InitSDM   bgstypeditem.h:50
namespace f4m_1406bef90 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_35[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_27(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_35, rcx);
}
}   // namespace f4m_1406bef90

// @f4 0x1406bef90
// BGSTypedItem<BGSProcedureSitSleepExecState,IProcedureTreeExecState>::InitSDM   bgstypeditem.h:50
namespace f4m_1406befa0 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_36[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_28(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_36, rcx);
}
}   // namespace f4m_1406befa0

// @f4 0x1406befa0
// BGSTypedItem<BGSProcedureStayAwayExecState,IProcedureTreeExecState>::InitSDM   bgstypeditem.h:50
namespace f4m_1406befb0 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_37[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_29(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_37, rcx);
}
}   // namespace f4m_1406befb0

// @f4 0x1406befb0
// BGSTypedItem<BGSProcedureTravelExecState,IProcedureTreeExecState>::InitSDM   bgstypeditem.h:50
namespace f4m_1406befc0 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_38[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_30(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_38, rcx);
}
}   // namespace f4m_1406befc0

// @f4 0x1406befc0
// BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::InitSDM   bgstypeditem.h:50
namespace f4m_1406befd0 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_5[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_31(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_5, rcx);
}
}   // namespace f4m_1406befd0

// @f4 0x1406befd0
// BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::InitSDM   bgstypeditem.h:50
namespace f4m_1406befe0 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_9[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_32(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_9, rcx);
}
}   // namespace f4m_1406befe0

// @f4 0x1406befe0
// BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::InitSDM   bgstypeditem.h:50
namespace f4m_1406beff0 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_13[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_33(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_13, rcx);
}
}   // namespace f4m_1406beff0

// @f4 0x1406beff0
// BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::InitSDM   bgstypeditem.h:50
namespace f4m_1406bf000 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_6[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_34(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_6, rcx);
}
}   // namespace f4m_1406bf000

// @f4 0x1406bf000
// BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::InitSDM   bgstypeditem.h:50
namespace f4m_1406bf010 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_10[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_35(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_10, rcx);
}
}   // namespace f4m_1406bf010

// @f4 0x1406bf010
// BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::InitSDM   bgstypeditem.h:50
namespace f4m_1406bf020 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_8[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_36(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_8, rcx);
}
}   // namespace f4m_1406bf020

// @f4 0x1406bf020
// BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::InitSDM   bgstypeditem.h:50
namespace f4m_1406bf030 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_12[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_37(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_12, rcx);
}
}   // namespace f4m_1406bf030

// @f4 0x1406bf030
// BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::InitSDM   bgstypeditem.h:50
namespace f4m_1406bf040 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_7[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_38(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_7, rcx);
}
}   // namespace f4m_1406bf040

// @f4 0x1406bf040
// BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::InitSDM   bgstypeditem.h:50
namespace f4m_1406bf050 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_11[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_39(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_11, rcx);
}
}   // namespace f4m_1406bf050

// @f4 0x1406bf050
// BGSTypedItem<BGSProcedureUseIdleMarkerExecState,IProcedureTreeExecState>::InitSDM   bgstypeditem.h:50
namespace f4m_1406bf060 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_39[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_40(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_39, rcx);
}
}   // namespace f4m_1406bf060

// @f4 0x1406bf060
// BGSTypedItem<BGSProcedureUseMagicExecState,IProcedureTreeExecState>::InitSDM   bgstypeditem.h:50
namespace f4m_1406bf070 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_40[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_41(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_40, rcx);
}
}   // namespace f4m_1406bf070

// @f4 0x1406bf070
// BGSTypedItem<BGSProcedureUseWeaponExecState,IProcedureTreeExecState>::InitSDM   bgstypeditem.h:50
namespace f4m_1406bf080 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_41[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_42(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_41, rcx);
}
}   // namespace f4m_1406bf080

// @f4 0x1406bf080
// BGSTypedItem<BGSProcedureWaitExecState,IProcedureTreeExecState>::InitSDM   bgstypeditem.h:50
namespace f4m_1406bf090 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_42[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_43(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_42, rcx);
}
}   // namespace f4m_1406bf090

// @f4 0x1406bf090
// BGSTypedItem<BGSProcedureWanderExecState,IProcedureTreeExecState>::InitSDM   bgstypeditem.h:50
namespace f4m_1406bf0a0 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_43[];
void* BSFixedString_op_assign(void*, void*);

void* BGSTypedItem_InitSDM_44(char* rcx)
{
    return BSFixedString_op_assign(BGSTypedItem_TypeName_43, rcx);
}
}   // namespace f4m_1406bf0a0

// @f4 0x1406bf0a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IAIWorldLocation> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSF   bstscattertable.h:701
namespace f4m_1406bf0b0 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void BSTScatterTableKernel_InitializeTable(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace f4m_1406bf0b0

// @f4 0x1406bf0c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedureTreeExecState> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapB   bstscattertable.h:701
namespace f4m_1406bf0d0 {
// BSTScatterTableKernel_InitializeTable_2: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry_1406bf0d0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table_1406bf0d0 {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void BSTScatterTableKernel_InitializeTable_2(Entry_1406bf0d0* a_entries);
};

void Table_1406bf0d0::BSTScatterTableKernel_InitializeTable_2(Entry_1406bf0d0* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace f4m_1406bf0d0

// @f4 0x1406bf0e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedureTreeItem> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<B   bstscattertable.h:701
namespace f4m_1406bf0f0 {
// BSTScatterTableKernel_InitializeTable_3: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry_1406bf0f0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table_1406bf0f0 {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void BSTScatterTableKernel_InitializeTable_3(Entry_1406bf0f0* a_entries);
};

void Table_1406bf0f0::BSTScatterTableKernel_InitializeTable_3(Entry_1406bf0f0* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace f4m_1406bf0f0

// @f4 0x1406bf100
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedureTreeExecState> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapB   bstscattertable.h:148
namespace f4m_1406bf110 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1406bf110

// @f4 0x1406bf110
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedureTreeItem> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<B   bstscattertable.h:148
namespace f4m_1406bf120 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_1406bf120

// @f4 0x1406bf120
// BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<IProcedureTreeExecState>,256,BSTSingletonImplicit> >::QInstance   bstsingleton.h:412
namespace f4m_1406bf130 {
// src: PC_PDB_2019 0x1406bf130
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<IProcedureTreeExecState>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class IProcedureTreeExecState;
class BSFixedString { const char* m_data; };

// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_1437367a0;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_1437367a0), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit> FactoryInstance;

extern unsigned int DAT_145a033c0;
extern uint32_t DAT_145a04bf8;
extern FactoryInstance DAT_145a033d0;
void QInstance_10_destroy_instance();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_145a033c0;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_145a033c0, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_145a033c0;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_145a04bf8 & 1))
    {
        DAT_145a04bf8 |= 1;
        new (&DAT_145a033d0) FactoryInstance;
        atexit(QInstance_10_destroy_instance);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_145a033c0 = 2;
    }
    return DAT_145a033d0;
}
}   // namespace f4m_1406bf130

// @f4 0x1406bf200
// BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<IProcedureTreeItem>,32,BSTSingletonImplicit> >::QInstance   bstsingleton.h:412
namespace f4m_1406bf210 {
// src: PC_PDB_2019 0x1406bf210
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<IProcedureTreeItem>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class IProcedureTreeItem;
class BSFixedString { const char* m_data; };

// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_1437367a4;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_1437367a4), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeItem>, 32, BSTSingletonImplicit> FactoryInstance;

extern unsigned int DAT_145a04bfc;
extern uint32_t DAT_145a04f28;
extern FactoryInstance DAT_145a04c00;
void QInstance_10_destroy_instance_2();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_145a04bfc;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_145a04bfc, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_145a04bfc;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_145a04f28 & 1))
    {
        DAT_145a04f28 |= 1;
        new (&DAT_145a04c00) FactoryInstance;
        atexit(QInstance_10_destroy_instance_2);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_145a04bfc = 2;
    }
    return DAT_145a04c00;
}
}   // namespace f4m_1406bf210

// @f4 0x1406bf320
// BGSProcedureTreeRandomExecState::QNodeIndex   bgsproceduretree.h:531
namespace f4m_1406bf330 {
// An indexable table: the current index and the element array.
// src: reasoned name
struct Lookup
{
    unsigned char pad00[0x10];
    uint32_t index;    // 0x10
    unsigned char pad14[4];
    uint32_t* items;   // 0x18
};

// Returns the element at the table's current index.
extern "C" uint32_t BGSProcedureTreeRandomExecState_QNodeIndex(Lookup* self)
{
    return self->items[self->index];
}
}   // namespace f4m_1406bf330

// @f4 0x1406bf330
// BGSProcedureTreeSequenceExecState::QNodeIndex   bgsproceduretree.h:295
namespace f4m_1406bf340 {
// Reads the dword the object keeps at offset 0x10; no other part of the type is visible here.
uint32_t BGSProcedureTreeSequenceExecState_QNodeIndex(uint32_t* object)
{
    return object[4];
}
}   // namespace f4m_1406bf340

// @f4 0x1406bf340
// BGSProcedureTreeStackedExecState::QNodeIndex   bgsproceduretree.h:326
namespace f4m_1406bf350 {
// An object whose word at 0x10 this getter reads; the words below it are not used here.
struct ValueHolder
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t value;   // 0x10
};

// Reads the object's value word.
uint32_t BGSProcedureTreeStackedExecState_QNodeIndex(const ValueHolder* object)
{
    return object->value;
}
}   // namespace f4m_1406bf350

// @f4 0x1406bf350
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedureTreeExecState> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapB   bstscattertable.h:163
namespace f4m_1406bf360 {
extern void* DAT_1437367a0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437367a0.
void* BSTScatterTableKernel_QTerminatorAddr()
{
    return &DAT_1437367a0;
}
}   // namespace f4m_1406bf360

// @f4 0x1406bf360
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedureTreeItem> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<B   bstscattertable.h:163
namespace f4m_1406bf370 {
extern void* DAT_1437367a4;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437367a4.
void* BSTScatterTableKernel_QTerminatorAddr_2()
{
    return &DAT_1437367a4;
}
}   // namespace f4m_1406bf370

// @f4 0x1406bf370
// BGSTypedItem<BGSProcedureDialogueExecState,IProcedureTreeExecState>::QType   bgstypeditem.h:46
namespace f4m_1406bf380 {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_17;

class BGSProcedureDialogueExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureDialogueExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& BGSTypedItem_QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureDialogueExecState, IProcedureTreeExecState>::BGSTypedItem_QType() const
{
    return BGSTypedItem_TypeName_17;
}
}   // namespace f4m_1406bf380

// @f4 0x1406bf380
// BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::QType   bgstypeditem.h:46
namespace f4m_1406bf390 {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_18;

class BGSProcedureDoneExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureDoneExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& BGSTypedItem_QType_2() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureDoneExecState, IProcedureTreeExecState>::BGSTypedItem_QType_2() const
{
    return BGSTypedItem_TypeName_18;
}
}   // namespace f4m_1406bf390

// @f4 0x1406bf390
// BGSTypedItem<BGSProcedureEatExecState,IProcedureTreeExecState>::QType   bgstypeditem.h:46
namespace f4m_1406bf3a0 {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_19;

class BGSProcedureEatExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureEatExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& BGSTypedItem_QType_3() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureEatExecState, IProcedureTreeExecState>::BGSTypedItem_QType_3() const
{
    return BGSTypedItem_TypeName_19;
}
}   // namespace f4m_1406bf3a0

// @f4 0x1406bf3a0
// BGSTypedItem<BGSProcedureFindExecState,IProcedureTreeExecState>::QType   bgstypeditem.h:46
namespace f4m_1406bf3b0 {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_21;

class BGSProcedureFindExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureFindExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& BGSTypedItem_QType_4() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureFindExecState, IProcedureTreeExecState>::BGSTypedItem_QType_4() const
{
    return BGSTypedItem_TypeName_21;
}
}   // namespace f4m_1406bf3b0

// @f4 0x1406bf3b0
// BGSTypedItem<BGSProcedureHoldPositionExecState,IProcedureTreeExecState>::QType   bgstypeditem.h:46
namespace f4m_1406bf3c0 {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_27;

class BGSProcedureHoldPositionExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureHoldPositionExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& BGSTypedItem_QType_5() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureHoldPositionExecState, IProcedureTreeExecState>::BGSTypedItem_QType_5() const
{
    return BGSTypedItem_TypeName_27;
}
}   // namespace f4m_1406bf3c0

// @f4 0x1406bf3c0
// BGSTypedItem<BGSProcedureKeepAnEyeOnExecState,IProcedureTreeExecState>::QType   bgstypeditem.h:46
namespace f4m_1406bf3d0 {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_29;

class BGSProcedureKeepAnEyeOnExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureKeepAnEyeOnExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& BGSTypedItem_QType_6() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureKeepAnEyeOnExecState, IProcedureTreeExecState>::BGSTypedItem_QType_6() const
{
    return BGSTypedItem_TypeName_29;
}
}   // namespace f4m_1406bf3d0

// @f4 0x1406bf3d0
// BGSTypedItem<BGSProcedureSayExecState,IProcedureTreeExecState>::QType   bgstypeditem.h:46
namespace f4m_1406bf3e0 {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_35;

class BGSProcedureSayExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureSayExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& BGSTypedItem_QType_7() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureSayExecState, IProcedureTreeExecState>::BGSTypedItem_QType_7() const
{
    return BGSTypedItem_TypeName_35;
}
}   // namespace f4m_1406bf3e0

// @f4 0x1406bf3e0
// BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::QType   bgstypeditem.h:46
namespace f4m_1406bf3f0 {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_9;

class BGSProcedureTreeRandom;
class BGSProcedureTreeBranch;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureTreeRandom, BGSProcedureTreeBranch> {
public:
    virtual const BSFixedString& BGSTypedItem_QType_8() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureTreeRandom, BGSProcedureTreeBranch>::BGSTypedItem_QType_8() const
{
    return BGSTypedItem_TypeName_9;
}
}   // namespace f4m_1406bf3f0

// @f4 0x1406bf3f0
// BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::QType   bgstypeditem.h:46
namespace f4m_1406bf400 {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_13;

class BGSProcedureTreeRandomExecState;
class BGSProcedureTreeOneChildExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureTreeRandomExecState, BGSProcedureTreeOneChildExecState> {
public:
    virtual const BSFixedString& BGSTypedItem_QType_9() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureTreeRandomExecState, BGSProcedureTreeOneChildExecState>::BGSTypedItem_QType_9() const
{
    return BGSTypedItem_TypeName_13;
}
}   // namespace f4m_1406bf400

// @f4 0x1406bf400
// BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::QType   bgstypeditem.h:46
namespace f4m_1406bf410 {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_6;

class BGSProcedureTreeSequence;
class BGSProcedureTreeBranch;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureTreeSequence, BGSProcedureTreeBranch> {
public:
    virtual const BSFixedString& BGSTypedItem_QType_10() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureTreeSequence, BGSProcedureTreeBranch>::BGSTypedItem_QType_10() const
{
    return BGSTypedItem_TypeName_6;
}
}   // namespace f4m_1406bf410

// @f4 0x1406bf410
// BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::QType   bgstypeditem.h:46
namespace f4m_1406bf420 {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_10;

class BGSProcedureTreeSequenceExecState;
class BGSProcedureTreeOneChildExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureTreeSequenceExecState, BGSProcedureTreeOneChildExecState> {
public:
    virtual const BSFixedString& BGSTypedItem_QType_11() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureTreeSequenceExecState, BGSProcedureTreeOneChildExecState>::BGSTypedItem_QType_11() const
{
    return BGSTypedItem_TypeName_10;
}
}   // namespace f4m_1406bf420

// @f4 0x1406bf420
// BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::QType   bgstypeditem.h:46
namespace f4m_1406bf430 {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_8;

class BGSProcedureTreeSimultaneous;
class BGSProcedureTreeBranch;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureTreeSimultaneous, BGSProcedureTreeBranch> {
public:
    virtual const BSFixedString& BGSTypedItem_QType_12() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureTreeSimultaneous, BGSProcedureTreeBranch>::BGSTypedItem_QType_12() const
{
    return BGSTypedItem_TypeName_8;
}
}   // namespace f4m_1406bf430

// @f4 0x1406bf430
// BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::QType   bgstypeditem.h:46
namespace f4m_1406bf440 {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_12;

class BGSProcedureTreeSimultaneousExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureTreeSimultaneousExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& BGSTypedItem_QType_13() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureTreeSimultaneousExecState, IProcedureTreeExecState>::BGSTypedItem_QType_13() const
{
    return BGSTypedItem_TypeName_12;
}
}   // namespace f4m_1406bf440

// @f4 0x1406bf440
// BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::QType   bgstypeditem.h:46
namespace f4m_1406bf450 {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_7;

class BGSProcedureTreeStacked;
class BGSProcedureTreeBranch;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureTreeStacked, BGSProcedureTreeBranch> {
public:
    virtual const BSFixedString& BGSTypedItem_QType_14() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureTreeStacked, BGSProcedureTreeBranch>::BGSTypedItem_QType_14() const
{
    return BGSTypedItem_TypeName_7;
}
}   // namespace f4m_1406bf450

// @f4 0x1406bf450
// BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::QType   bgstypeditem.h:46
namespace f4m_1406bf460 {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_11;

class BGSProcedureTreeStackedExecState;
class BGSProcedureTreeOneChildExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureTreeStackedExecState, BGSProcedureTreeOneChildExecState> {
public:
    virtual const BSFixedString& BGSTypedItem_QType_15() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureTreeStackedExecState, BGSProcedureTreeOneChildExecState>::BGSTypedItem_QType_15() const
{
    return BGSTypedItem_TypeName_11;
}
}   // namespace f4m_1406bf460

// @f4 0x1406bf460
// BGSTypedItem<BGSProcedureWaitExecState,IProcedureTreeExecState>::QType   bgstypeditem.h:46
namespace f4m_1406bf470 {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_42;

class BGSProcedureWaitExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureWaitExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& BGSTypedItem_QType_16() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureWaitExecState, IProcedureTreeExecState>::BGSTypedItem_QType_16() const
{
    return BGSTypedItem_TypeName_42;
}
}   // namespace f4m_1406bf470

// @f4 0x1406bf470
// BGSTypedItem<BGSAIWorldLocationInteriorCell,BGSAIWorldLocation>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf480 {
extern void* BGSTypedItem_TypeName_3;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1438ccff0.
void* BGSTypedItem_QTypeS()
{
    return &BGSTypedItem_TypeName_3;
}
}   // namespace f4m_1406bf480

// @f4 0x1406bf480
// BGSTypedItem<BGSAIWorldLocationPointRadius,BGSAIWorldLocation>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf490 {
extern void* BGSTypedItem_TypeName_2;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1438cd008.
void* BGSTypedItem_QTypeS_2()
{
    return &BGSTypedItem_TypeName_2;
}
}   // namespace f4m_1406bf490

// @f4 0x1406bf490
// BGSTypedItem<BGSAIWorldLocationPrimitive,BGSAIWorldLocation>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf4a0 {
extern void* BGSTypedItem_TypeName_4;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1458cd030.
void* BGSTypedItem_QTypeS_3()
{
    return &BGSTypedItem_TypeName_4;
}
}   // namespace f4m_1406bf4a0

// @f4 0x1406bf4a0
// BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf4b0 {
extern void* BGSTypedItem_TypeName;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1458cd050.
void* BGSTypedItem_QTypeS_4()
{
    return &BGSTypedItem_TypeName;
}
}   // namespace f4m_1406bf4b0

// @f4 0x1406bf4b0
// BGSTypedItem<BGSProcedureAcquireExecState,IProcedureTreeExecState>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf4c0 {
extern void* BGSTypedItem_TypeName_14;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a030a8.
void* BGSTypedItem_QTypeS_5()
{
    return &BGSTypedItem_TypeName_14;
}
}   // namespace f4m_1406bf4c0

// @f4 0x1406bf4c0
// BGSTypedItem<BGSProcedureActivateExecState,IProcedureTreeExecState>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf4d0 {
extern void* BGSTypedItem_TypeName_15;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a030b8.
void* BGSTypedItem_QTypeS_6()
{
    return &BGSTypedItem_TypeName_15;
}
}   // namespace f4m_1406bf4d0

// @f4 0x1406bf4d0
// BGSTypedItem<BGSProcedureDialogueActivateExecState,IProcedureTreeExecState>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf4e0 {
extern void* BGSTypedItem_TypeName_16;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a030d8.
void* BGSTypedItem_QTypeS_7()
{
    return &BGSTypedItem_TypeName_16;
}
}   // namespace f4m_1406bf4e0

// @f4 0x1406bf4e0
// BGSTypedItem<BGSProcedureDialogueExecState,IProcedureTreeExecState>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf4f0 {
extern void* BGSTypedItem_TypeName_17;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a030c8.
void* BGSTypedItem_QTypeS_8()
{
    return &BGSTypedItem_TypeName_17;
}
}   // namespace f4m_1406bf4f0

// @f4 0x1406bf4f0
// BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf500 {
extern void* BGSTypedItem_TypeName_18;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1458cd120.
void* BGSTypedItem_QTypeS_9()
{
    return &BGSTypedItem_TypeName_18;
}
}   // namespace f4m_1406bf500

// @f4 0x1406bf500
// BGSTypedItem<BGSProcedureEatExecState,IProcedureTreeExecState>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf510 {
extern void* BGSTypedItem_TypeName_19;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a030e8.
void* BGSTypedItem_QTypeS_10()
{
    return &BGSTypedItem_TypeName_19;
}
}   // namespace f4m_1406bf510

// @f4 0x1406bf510
// BGSTypedItem<BGSProcedureEscortExecState,IProcedureTreeExecState>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf520 {
extern void* BGSTypedItem_TypeName_20;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a030f8.
void* BGSTypedItem_QTypeS_11()
{
    return &BGSTypedItem_TypeName_20;
}
}   // namespace f4m_1406bf520

// @f4 0x1406bf520
// BGSTypedItem<BGSProcedureFindExecState,IProcedureTreeExecState>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf530 {
extern void* BGSTypedItem_TypeName_21;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a03108.
void* BGSTypedItem_QTypeS_12()
{
    return &BGSTypedItem_TypeName_21;
}
}   // namespace f4m_1406bf530

// @f4 0x1406bf530
// BGSTypedItem<BGSProcedureFleeExecState,IProcedureTreeExecState>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf540 {
extern void* BGSTypedItem_TypeName_22;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a03118.
void* BGSTypedItem_QTypeS_13()
{
    return &BGSTypedItem_TypeName_22;
}
}   // namespace f4m_1406bf540

// @f4 0x1406bf540
// BGSTypedItem<BGSProcedureFlightGrabExecState,IProcedureTreeExecState>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf550 {
extern void* BGSTypedItem_TypeName_23;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a03128.
void* BGSTypedItem_QTypeS_14()
{
    return &BGSTypedItem_TypeName_23;
}
}   // namespace f4m_1406bf550

// @f4 0x1406bf550
// BGSTypedItem<BGSProcedureFollowExecState,IProcedureTreeExecState>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf560 {
extern void* BGSTypedItem_TypeName_24;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a03140.
void* BGSTypedItem_QTypeS_15()
{
    return &BGSTypedItem_TypeName_24;
}
}   // namespace f4m_1406bf560

// @f4 0x1406bf560
// BGSTypedItem<BGSProcedureGuardExecState,IProcedureTreeExecState>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf570 {
extern void* BGSTypedItem_TypeName_25;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a03160.
void* BGSTypedItem_QTypeS_16()
{
    return &BGSTypedItem_TypeName_25;
}
}   // namespace f4m_1406bf570

// @f4 0x1406bf570
// BGSTypedItem<BGSProcedureHeadtrackExecState,IProcedureTreeExecState>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf580 {
extern void* BGSTypedItem_TypeName_26;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1458cd180.
void* BGSTypedItem_QTypeS_17()
{
    return &BGSTypedItem_TypeName_26;
}
}   // namespace f4m_1406bf580

// @f4 0x1406bf580
// BGSTypedItem<BGSProcedureHoldPositionExecState,IProcedureTreeExecState>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf590 {
extern void* BGSTypedItem_TypeName_27;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a03170.
void* BGSTypedItem_QTypeS_18()
{
    return &BGSTypedItem_TypeName_27;
}
}   // namespace f4m_1406bf590

// @f4 0x1406bf590
// BGSTypedItem<BGSProcedureHoverExecState,IProcedureTreeExecState>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf5a0 {
extern void* BGSTypedItem_TypeName_28;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a03180.
void* BGSTypedItem_QTypeS_19()
{
    return &BGSTypedItem_TypeName_28;
}
}   // namespace f4m_1406bf5a0

// @f4 0x1406bf5a0
// BGSTypedItem<BGSProcedureKeepAnEyeOnExecState,IProcedureTreeExecState>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf5b0 {
extern void* BGSTypedItem_TypeName_29;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a03190.
void* BGSTypedItem_QTypeS_20()
{
    return &BGSTypedItem_TypeName_29;
}
}   // namespace f4m_1406bf5b0

// @f4 0x1406bf5b0
// BGSTypedItem<BGSProcedureLockUnlockExecState,IProcedureTreeExecState>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf5c0 {
extern void* BGSTypedItem_TypeName_30;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a031a8.
void* BGSTypedItem_QTypeS_21()
{
    return &BGSTypedItem_TypeName_30;
}
}   // namespace f4m_1406bf5c0

// @f4 0x1406bf5c0
// BGSTypedItem<BGSProcedureOrbitExecState,IProcedureTreeExecState>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf5d0 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_31[];

void* BGSTypedItem_QTypeS_22()
{
    return BGSTypedItem_TypeName_31;
}
}   // namespace f4m_1406bf5d0

// @f4 0x1406bf5d0
// BGSTypedItem<BGSProcedurePatrolExecState,IProcedureTreeExecState>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf5e0 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_32[];

void* BGSTypedItem_QTypeS_23()
{
    return BGSTypedItem_TypeName_32;
}
}   // namespace f4m_1406bf5e0

// @f4 0x1406bf5e0
// BGSTypedItem<BGSProcedurePlayIdleExecState,IProcedureTreeExecState>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf5f0 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_33[];

void* BGSTypedItem_QTypeS_24()
{
    return BGSTypedItem_TypeName_33;
}
}   // namespace f4m_1406bf5f0

// @f4 0x1406bf5f0
// BGSTypedItem<BGSProcedureRangeExecState,IProcedureTreeExecState>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf600 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_44[];

void* BGSTypedItem_QTypeS_25()
{
    return BGSTypedItem_TypeName_44;
}
}   // namespace f4m_1406bf600

// @f4 0x1406bf600
// BGSTypedItem<BGSProcedureSandboxExecState,IProcedureTreeExecState>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf610 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_34[];

void* BGSTypedItem_QTypeS_26()
{
    return BGSTypedItem_TypeName_34;
}
}   // namespace f4m_1406bf610

// @f4 0x1406bf610
// BGSTypedItem<BGSProcedureSayExecState,IProcedureTreeExecState>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf620 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_35[];

void* BGSTypedItem_QTypeS_27()
{
    return BGSTypedItem_TypeName_35;
}
}   // namespace f4m_1406bf620

// @f4 0x1406bf620
// BGSTypedItem<BGSProcedureSitSleepExecState,IProcedureTreeExecState>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf630 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_36[];

void* BGSTypedItem_QTypeS_28()
{
    return BGSTypedItem_TypeName_36;
}
}   // namespace f4m_1406bf630

// @f4 0x1406bf630
// BGSTypedItem<BGSProcedureStayAwayExecState,IProcedureTreeExecState>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf640 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_37[];

void* BGSTypedItem_QTypeS_29()
{
    return BGSTypedItem_TypeName_37;
}
}   // namespace f4m_1406bf640

// @f4 0x1406bf640
// BGSTypedItem<BGSProcedureTravelExecState,IProcedureTreeExecState>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf650 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_38[];

void* BGSTypedItem_QTypeS_30()
{
    return BGSTypedItem_TypeName_38;
}
}   // namespace f4m_1406bf650

// @f4 0x1406bf650
// BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf660 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_5[];

void* BGSTypedItem_QTypeS_31()
{
    return BGSTypedItem_TypeName_5;
}
}   // namespace f4m_1406bf660

// @f4 0x1406bf660
// BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf670 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_9[];

void* BGSTypedItem_QTypeS_32()
{
    return BGSTypedItem_TypeName_9;
}
}   // namespace f4m_1406bf670

// @f4 0x1406bf670
// BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf680 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_13[];

void* BGSTypedItem_QTypeS_33()
{
    return BGSTypedItem_TypeName_13;
}
}   // namespace f4m_1406bf680

// @f4 0x1406bf680
// BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf690 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_6[];

void* BGSTypedItem_QTypeS_34()
{
    return BGSTypedItem_TypeName_6;
}
}   // namespace f4m_1406bf690

// @f4 0x1406bf690
// BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf6a0 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_10[];

void* BGSTypedItem_QTypeS_35()
{
    return BGSTypedItem_TypeName_10;
}
}   // namespace f4m_1406bf6a0

// @f4 0x1406bf6a0
// BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf6b0 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_8[];

void* BGSTypedItem_QTypeS_36()
{
    return BGSTypedItem_TypeName_8;
}
}   // namespace f4m_1406bf6b0

// @f4 0x1406bf6b0
// BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf6c0 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_12[];

void* BGSTypedItem_QTypeS_37()
{
    return BGSTypedItem_TypeName_12;
}
}   // namespace f4m_1406bf6c0

// @f4 0x1406bf6c0
// BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf6d0 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_7[];

void* BGSTypedItem_QTypeS_38()
{
    return BGSTypedItem_TypeName_7;
}
}   // namespace f4m_1406bf6d0

// @f4 0x1406bf6d0
// BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf6e0 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_11[];

void* BGSTypedItem_QTypeS_39()
{
    return BGSTypedItem_TypeName_11;
}
}   // namespace f4m_1406bf6e0

// @f4 0x1406bf6e0
// BGSTypedItem<BGSProcedureUseIdleMarkerExecState,IProcedureTreeExecState>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf6f0 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_39[];

void* BGSTypedItem_QTypeS_40()
{
    return BGSTypedItem_TypeName_39;
}
}   // namespace f4m_1406bf6f0

// @f4 0x1406bf6f0
// BGSTypedItem<BGSProcedureUseMagicExecState,IProcedureTreeExecState>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf700 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_40[];

void* BGSTypedItem_QTypeS_41()
{
    return BGSTypedItem_TypeName_40;
}
}   // namespace f4m_1406bf700

// @f4 0x1406bf700
// BGSTypedItem<BGSProcedureUseWeaponExecState,IProcedureTreeExecState>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf710 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_41[];

void* BGSTypedItem_QTypeS_42()
{
    return BGSTypedItem_TypeName_41;
}
}   // namespace f4m_1406bf710

// @f4 0x1406bf710
// BGSTypedItem<BGSProcedureWaitExecState,IProcedureTreeExecState>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf720 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_42[];

void* BGSTypedItem_QTypeS_43()
{
    return BGSTypedItem_TypeName_42;
}
}   // namespace f4m_1406bf720

// @f4 0x1406bf720
// BGSTypedItem<BGSProcedureWanderExecState,IProcedureTreeExecState>::QTypeS   bgstypeditem.h:47
namespace f4m_1406bf730 {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_43[];

void* BGSTypedItem_QTypeS_44()
{
    return BGSTypedItem_TypeName_43;
}
}   // namespace f4m_1406bf730

// @f4 0x1406bf730
// BSTScatterTableDefaultKVStorage<BSFixedString,IBSTCreator<IProcedureTreeExecState> const *>::QValue   bstscattertable.h:1616
namespace f4m_1406bf740 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1406bf740

// @f4 0x1406bf740
// BSTScatterTableDefaultKVStorage<BSFixedString,IBSTCreator<IProcedureTreeItem> const *>::QValue   bstscattertable.h:1616
namespace f4m_1406bf750 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1406bf750

// @f4 0x1406bf750
// BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedureTreeExecState> const *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1406bf760 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1406bf760

// @f4 0x1406bf760
// BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedureTreeItem> const *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1406bf770 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1406bf770

// @f4 0x1406bf770
// BGSProcedureDoneExecState::RecycleChildren   bgsprocedure.h:377
namespace f4m_1406bf780 {
// src: RTTI .?AVBGSProcedureDoneExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureDoneExecState {
public:
    virtual void BGSProcedureDoneExecState_CleanUp();  // vtable slot 1
    virtual void BGSProcedureDoneExecState_RecycleChildren();  // vtable slot 2
};

// Does nothing in this class.
void BGSProcedureDoneExecState::BGSProcedureDoneExecState_RecycleChildren()
{
}
}   // namespace f4m_1406bf780

// @f4 0x1406bf780
// BGSProcedureTreeOneChildExecState::RecycleChildren   bgsproceduretree.h:244
namespace f4m_1406bf790 {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
uint64_t BSTSingletonImplicit_QInstance_3();
uint64_t BSTFactoryManager_GetFactory(uint64_t, uint64_t);

void BGSProcedureTreeOneChildExecState_RecycleChildren(int64_t argument1)



{

  int64_t *value1;

  uint64_t value2;

  uint64_t value3;

  int64_t *value4;

  

  value1 = *(int64_t **)(argument1 + 8);

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x28)))((uint64_t)(value1));

    value3 = BSTSingletonImplicit_QInstance_3();

    value4 = (int64_t *)BSTFactoryManager_GetFactory((uint64_t)(value3),(uint64_t)(value2));

    if (value4 != (int64_t *)0x0) {

      (*reinterpret_cast<const StoredCallback2*>((*value4 + 0x10)))((uint64_t)(value4), (uint64_t)(value1));

    }

    *(uint64_t *)(argument1 + 8) = 0;

    return;

  }

  *(uint64_t *)(argument1 + 8) = 0;

  return;

}
}   // namespace f4m_1406bf790

// @f4 0x1406bf800
// BGSProcedureTreeSimultaneousExecState::RecycleChildren   bgsproceduretree.h:446
namespace f4m_1406bf810 {
class BSFixedString {
public:
    const char* data;
};

class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
    virtual void CopyFrom(const IProcedureTreeExecState* other);
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Clear();
    virtual const BSFixedString& GetName() const;
};

struct IBSTCreator_IProcedureTreeExecState {
    virtual ~IBSTCreator_IProcedureTreeExecState();
    virtual IProcedureTreeExecState* Create() const;
    virtual void Destroy(const IProcedureTreeExecState* object) const;
};

struct FactoryManager;

extern FactoryManager& BSTSingletonImplicit_QInstance_3();
extern IBSTCreator_IProcedureTreeExecState* BSTFactoryManager_GetFactory(FactoryManager* manager, const BSFixedString& key);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* ptr) : ptr(ptr) {}
        T& operator*() const { return *ptr; }
        iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const iterator& rhs) const { return ptr != rhs.ptr; }
        T* ptr;
    };

    iterator begin() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data) + this->size); }
    void Release() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
};

class BGSProcedureTreeSimultaneousExecState : public IProcedureTreeExecState {
public:
    struct ChildInfo {
        uint64_t unk00;
        IProcedureTreeExecState* execState;
    };

    // src: PC_PDB_2019 0x1406bf810
    virtual void RecycleChildren();

    BSTArray<ChildInfo, BSTArrayHeapAllocator> ChildInfoA;
};

// src: PC_PDB_2019 0x1406bf810
void BGSProcedureTreeSimultaneousExecState::RecycleChildren()
{
    for (ChildInfo& child : ChildInfoA) {
        IProcedureTreeExecState* state = child.execState;
        if (state) {
            const BSFixedString& name = state->GetName();
            IBSTCreator_IProcedureTreeExecState* creator = BSTFactoryManager_GetFactory(&BSTSingletonImplicit_QInstance_3(), name);
            if (creator) {
                creator->Destroy(state);
            }
        }
        child.execState = 0;
    }
    ChildInfoA.Release();
}
}   // namespace f4m_1406bf810

// @f4 0x1406bf8d0
// BSTFactoryManager<BSFixedString,IBSTCreator<IAIWorldLocation>,16,BSTSingletonImplicit>::RegisterFactory   bstfactory.h:100
namespace f4m_1406bf8e0 {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool BSTFactoryManager_RegisterFactory(Arg* first, Arg* second);
};

void BSTScatterTableBase_SetAtImpl_3(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::BSTFactoryManager_RegisterFactory(Arg* first, Arg* second)
{
    BSTScatterTableBase_SetAtImpl_3(&member, first, &second);
    return true;
}
}   // namespace f4m_1406bf8e0

// @f4 0x1406bf8f0
// BSTFactoryManager<BSFixedString,IBSTCreator<IProcedureTreeExecState>,256,BSTSingletonImplicit>::RegisterFactory   bstfactory.h:100
namespace f4m_1406bf900 {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool BSTFactoryManager_RegisterFactory_2(Arg* first, Arg* second);
};

void BSTScatterTableBase_SetAtImpl(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::BSTFactoryManager_RegisterFactory_2(Arg* first, Arg* second)
{
    BSTScatterTableBase_SetAtImpl(&member, first, &second);
    return true;
}
}   // namespace f4m_1406bf900

// @f4 0x1406bf910
// BSTFactoryManager<BSFixedString,IBSTCreator<IProcedureTreeItem>,32,BSTSingletonImplicit>::RegisterFactory   bstfactory.h:100
namespace f4m_1406bf920 {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool BSTFactoryManager_RegisterFactory_3(Arg* first, Arg* second);
};

void BSTScatterTableBase_SetAtImpl_4(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::BSTFactoryManager_RegisterFactory_3(Arg* first, Arg* second)
{
    BSTScatterTableBase_SetAtImpl_4(&member, first, &second);
    return true;
}
}   // namespace f4m_1406bf920

// @f4 0x1406bf970
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<IAIWorldLocation> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFix   bstscattertable.h:916
namespace f4m_1406bf980 {
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_4(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x198);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x10;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x198) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, *reinterpret_cast<uint64_t*>(oldEntries), 0);
                BSTScatterTableKernel_SetAt_4(self, *reinterpret_cast<void**>(base + 0x198), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace f4m_1406bf980

// @f4 0x1406bfa20
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedureTreeExecState> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBas   bstscattertable.h:916
namespace f4m_1406bfa30 {
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_5(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash_3(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x1818);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x100;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x1818) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, *reinterpret_cast<uint64_t*>(oldEntries), 0);
                BSTScatterTableKernel_SetAt_5(self, *reinterpret_cast<void**>(base + 0x1818), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace f4m_1406bfa30

// @f4 0x1406bfad0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedureTreeItem> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSF   bstscattertable.h:916
namespace f4m_1406bfae0 {
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_6(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash_2(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x318);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x20;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x318) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, *reinterpret_cast<uint64_t*>(oldEntries), 0);
                BSTScatterTableKernel_SetAt_6(self, *reinterpret_cast<void**>(base + 0x318), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace f4m_1406bfae0

// @f4 0x1406bfbb0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IAIWorldLocation> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSF   bstscattertable.h:370
namespace f4m_1406bfbc0 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_4(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1406bfbc0

// @f4 0x1406bfd00
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedureTreeExecState> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapB   bstscattertable.h:370
namespace f4m_1406bfd10 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_5(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1406bfd10

// @f4 0x1406bfe50
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedureTreeItem> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<B   bstscattertable.h:370
namespace f4m_1406bfe60 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_3(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_6(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_3(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1406bfe60

// @f4 0x1406bffa0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<IAIWorldLocation> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFix   bstscattertable.h:1077
namespace f4m_1406bffb0 {
extern "C" {
void __fastcall BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t val, uint32_t seed);
bool __fastcall BSTScatterTableKernel_SetAt(void* self, void* entries, uint32_t hash, const void* key, const void* val, void* functor);
void __fastcall BSTScatterTableBase_Rehash(void* self);
}

struct ScatterBaseNode {
    uint8_t pad00[0x198];
    void* entries;

    // src: PC_PDB_2019 0x1406bffb0
    bool BSTScatterTableBase_SetAtImpl_3(const uint64_t* key, const void* val);
};

bool ScatterBaseNode::BSTScatterTableBase_SetAtImpl_3(const uint64_t* key, const void* val) {
    uint32_t hash;
    uint8_t functor;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    uint32_t h = hash;
    bool ok = BSTScatterTableKernel_SetAt(this, entries, h, key, val, &functor);
    while (!ok) {
        BSTScatterTableBase_Rehash(this);
        ok = BSTScatterTableKernel_SetAt(this, entries, h, key, val, &functor);
    }
    return ok;
}
}   // namespace f4m_1406bffb0

// @f4 0x1406c0030
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedureTreeExecState> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBas   bstscattertable.h:1077
namespace f4m_1406c0040 {
// Hash table with 256 entries of inline storage; each entry is key, value, next.
struct ScatterEntry
{
    void* key;
    void* value;
    ScatterEntry* next;
};

struct FixedScatterTable_1406c0040
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    void* sentinel;
    ScatterEntry storage[256];
    ScatterEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(FixedScatterTable_1406c0040* table, ScatterEntry* entries, uint32_t hash, void** key, void* value, bool* result);
void BSTScatterTableBase_Rehash_3(FixedScatterTable_1406c0040* table);

// Inserts key/value, growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(FixedScatterTable_1406c0040* table, void** key, void* value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(table, table->entries, keyHash, key, value, &result))
    {
        BSTScatterTableBase_Rehash_3(table);
    }
}
}   // namespace f4m_1406c0040

// @f4 0x1406c00c0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedureTreeItem> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSF   bstscattertable.h:1077
namespace f4m_1406c00d0 {
// Engine helpers, bound by address.
extern void BSCRC32_GenerateCRC(void* result, void* key, bool flag);
extern bool BSTScatterTableKernel_SetAt_2(void* self, void* list, uint32_t value, void* arg2, void* arg3, uint8_t* out);
extern void BSTScatterTableBase_Rehash_2(void* self);

// The owning object: it keeps a list handle at 0x318.
struct Object {
    uint8_t unknown[0x318];
    void* list;
};

void BSTScatterTableBase_SetAtImpl_4(Object* self, void** arg2, void* arg3)
{
    uint32_t scratch;
    BSCRC32_GenerateCRC(&scratch, *arg2, false);
    uint32_t value = scratch;
    uint8_t out;
    while (!BSTScatterTableKernel_SetAt_2(self, self->list, value, arg2, arg3, &out))
        BSTScatterTableBase_Rehash_2(self);
}
}   // namespace f4m_1406c00d0

// @f4 0x1406c0150
// BGSProcedureTreeBranch::SetFlagOverrides   bgsproceduretree.h:178
namespace f4m_1406c0160 {
// src: RTTI .?AVBGSProcedureTreeBranch@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureTreeBranch {
public:
    virtual bool BGSProcedureTreeBranch_Validate();  // vtable slot 10
    virtual void BGSProcedureTreeBranch_SetFlagOverrides();  // vtable slot 15
    virtual bool BGSProcedureTreeBranch_CanHaveFlagOverrides();  // vtable slot 16
};

// Does nothing in this class.
void BGSProcedureTreeBranch::BGSProcedureTreeBranch_SetFlagOverrides()
{
}
}   // namespace f4m_1406c0160

// @f4 0x1406c0160
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IAIWorldLocation> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSF   bstscattertable.h:221
namespace f4m_1406c0170 {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void BSTScatterTableKernel_SetTableCounters(ThreeInts* ptr, int value)
{
    ptr->second = value;
    ptr->third = value;
    ptr->fourth = value;
}
}   // namespace f4m_1406c0170

// @f4 0x1406c0170
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedureTreeExecState> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapB   bstscattertable.h:221
namespace f4m_1406c0180 {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void BSTScatterTableKernel_SetTableCounters_2(ThreeInts* ptr, int value)
{
    ptr->second = value;
    ptr->third = value;
    ptr->fourth = value;
}
}   // namespace f4m_1406c0180

// @f4 0x1406c0180
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedureTreeItem> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<B   bstscattertable.h:221
namespace f4m_1406c0190 {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void BSTScatterTableKernel_SetTableCounters_3(ThreeInts* ptr, int value)
{
    ptr->second = value;
    ptr->third = value;
    ptr->fourth = value;
}
}   // namespace f4m_1406c0190

// @f4 0x1406c0190
// BSTScatterTableDefaultKVStorage<BSFixedString,IBSTCreator<IAIWorldLocation> const *>::SetValue   bstscattertable.h:1617
namespace f4m_1406c01a0 {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void BSTScatterTableDefaultKVStorage_SetValue(Object* obj, void** ptr)
{
    obj->ptr = *ptr;
}
}   // namespace f4m_1406c01a0

// @f4 0x1406c01a0
// BSTScatterTableDefaultKVStorage<BSFixedString,IBSTCreator<IProcedureTreeExecState> const *>::SetValue   bstscattertable.h:1617
namespace f4m_1406c01b0 {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void BSTScatterTableDefaultKVStorage_SetValue_2(Object* obj, void** ptr)
{
    obj->ptr = *ptr;
}
}   // namespace f4m_1406c01b0

// @f4 0x1406c01b0
// BSTScatterTableDefaultKVStorage<BSFixedString,IBSTCreator<IProcedureTreeItem> const *>::SetValue   bstscattertable.h:1617
namespace f4m_1406c01c0 {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void BSTScatterTableDefaultKVStorage_SetValue_3(Object* obj, void** ptr)
{
    obj->ptr = *ptr;
}
}   // namespace f4m_1406c01c0

// @f4 0x1406c01c0
// BSTScatterTableEntry<BSFixedString,IBSTCreator<IAIWorldLocation> const *,BSTScatterTableDefaultKVStorage>::SetValue   bstscattertable.h:79
namespace f4m_1406c01d0 {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void BSTScatterTableEntry_SetValue(Object* obj, void** ptr)
{
    obj->ptr = *ptr;
}
}   // namespace f4m_1406c01d0

// @f4 0x1406c01d0
// BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedureTreeExecState> const *,BSTScatterTableDefaultKVStorage>::SetValue   bstscattertable.h:79
namespace f4m_1406c01e0 {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void BSTScatterTableEntry_SetValue_2(Object* obj, void** ptr)
{
    obj->ptr = *ptr;
}
}   // namespace f4m_1406c01e0

// @f4 0x1406c01e0
// BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedureTreeItem> const *,BSTScatterTableDefaultKVStorage>::SetValue   bstscattertable.h:79
namespace f4m_1406c01f0 {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void BSTScatterTableEntry_SetValue_3(Object* obj, void** ptr)
{
    obj->ptr = *ptr;
}
}   // namespace f4m_1406c01f0

// @f4 0x1406c01f0
// BGSProcedureTreeBranch::Validate   bgsproceduretree.h:183
namespace f4m_1406c0200 {
class BGSProcedureTreeBranch;

bool BGSProcedureTreeBranch_Validate(const BGSProcedureTreeBranch*)
{
    return true;
}
}   // namespace f4m_1406c0200

// @f4 0x1406c0200
// BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo,BSTArrayHeapAllocator>::begin   bstarray.inl:286
namespace f4m_1406c0210 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_1406c0210 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin(Owner_1406c0210* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_1406c0210

// @f4 0x1406c0220
// BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo,BSTArrayHeapAllocator>::begin   bstarray.inl:276
namespace f4m_1406c0230 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_1406c0230 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin_2(Owner_1406c0230* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_1406c0230

// @f4 0x1406c0240
// BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo,BSTArrayHeapAllocator>::end   bstarray.inl:308
namespace f4m_1406c0250 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t offset = static_cast<uint64_t>(count) << 4;
        *dest = self->unk_0x00 + offset;
    }

    return dest;
}
}   // namespace f4m_1406c0250

// @f4 0x1406c0260
// BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo,BSTArrayHeapAllocator>::end   bstarray.inl:297
namespace f4m_1406c0270 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end_2(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t offset = static_cast<uint64_t>(count) << 4;
        *dest = self->unk_0x00 + offset;
    }

    return dest;
}
}   // namespace f4m_1406c0270

// @f4 0x142a56de0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a56df0 {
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
}   // namespace f4m_142a56df0

// @f4 0x142a56e10
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a56e20 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a56e20

// @f4 0x142a56e20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a56e30 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a56e30

// @f4 0x142a56e30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a56e40 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a56e40

// @f4 0x142a56e40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a56e50 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a56e50

// @f4 0x142a56e50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a56e60 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a56e60

// @f4 0x142a56e60
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureAcquireParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a56e70 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName();
extern uint64_t BGSProcedureTyped_ProcedureTypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName() {
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName);
    atexit_f(destroy_ProcedureTypeName);
}
}   // namespace f4m_142a56e70

// @f4 0x142a56e80
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureActivateParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a56e90 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_2();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_2;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_2() {
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName_2);
    atexit_f(destroy_ProcedureTypeName_2);
}
}   // namespace f4m_142a56e90

// @f4 0x142a56ea0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDialogueActivateParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a56eb0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_3();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_3;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_3() {
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName_3);
    atexit_f(destroy_ProcedureTypeName_3);
}
}   // namespace f4m_142a56eb0

// @f4 0x142a56ec0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDialogueParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a56ed0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_4();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_4;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_4() {
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName_4);
    atexit_f(destroy_ProcedureTypeName_4);
}
}   // namespace f4m_142a56ed0

// @f4 0x142a56ee0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a56ef0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_5();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_5;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_5() {
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName_5);
    atexit_f(destroy_ProcedureTypeName_5);
}
}   // namespace f4m_142a56ef0

// @f4 0x142a56f00
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureEatParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a56f10 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_6();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_6;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_6() {
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName_6);
    atexit_f(destroy_ProcedureTypeName_6);
}
}   // namespace f4m_142a56f10

// @f4 0x142a56f20
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureEscortParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a56f30 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_7();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_7;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_7() {
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName_7);
    atexit_f(destroy_ProcedureTypeName_7);
}
}   // namespace f4m_142a56f30

// @f4 0x142a56f40
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureFindParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a56f50 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_8();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_8;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_8() {
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName_8);
    atexit_f(destroy_ProcedureTypeName_8);
}
}   // namespace f4m_142a56f50

// @f4 0x142a56f60
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureFleeParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a56f70 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_9();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_9;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_9() {
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName_9);
    atexit_f(destroy_ProcedureTypeName_9);
}
}   // namespace f4m_142a56f70

// @f4 0x142a56f80
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureFlightGrabParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a56f90 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_10();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_10;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_10() {
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName_10);
    atexit_f(destroy_ProcedureTypeName_10);
}
}   // namespace f4m_142a56f90

// @f4 0x142a56fa0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureFollowParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a56fb0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_11();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_11;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_11() {
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName_11);
    atexit_f(destroy_ProcedureTypeName_11);
}
}   // namespace f4m_142a56fb0

// @f4 0x142a56fc0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureFollowToParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a56fd0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_12();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_12;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_12() {
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName_12);
    atexit_f(destroy_ProcedureTypeName_12);
}
}   // namespace f4m_142a56fd0

// @f4 0x142a56fe0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureForceGreetParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a56ff0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_13();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_13;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_13() {
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName_13);
    atexit_f(destroy_ProcedureTypeName_13);
}
}   // namespace f4m_142a56ff0

// @f4 0x142a57000
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureGuardAreaParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a57010 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_14();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_14;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_14() {
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName_14);
    atexit_f(destroy_ProcedureTypeName_14);
}
}   // namespace f4m_142a57010

// @f4 0x142a57020
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureGuardParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a57030 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_15();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_15;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_15() {
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName_15);
    atexit_f(destroy_ProcedureTypeName_15);
}
}   // namespace f4m_142a57030

// @f4 0x142a57040
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureHeadtrackParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a57050 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_16();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_16;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_16() {
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName_16);
    atexit_f(destroy_ProcedureTypeName_16);
}
}   // namespace f4m_142a57050

// @f4 0x142a57060
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureHoldPositionParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a57070 {
struct FixedString {
    const char* text;
};

extern FixedString BGSProcedureTyped_ProcedureTypeName_17;

void BSFixedString_ctor_3(FixedString*);
void destroy_ProcedureTypeName_17();
int atexit_f(void (*cleanup)());

int init_ProcedureTypeName_17()
{
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName_17);
    return atexit_f(destroy_ProcedureTypeName_17);
}
}   // namespace f4m_142a57070

// @f4 0x142a57080
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureHoverParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a57090 {
struct FixedString
{
    const void* entry;
};

extern FixedString BGSProcedureTyped_ProcedureTypeName_18;

FixedString* BSFixedString_ctor_3(FixedString* string);
void destroy_ProcedureTypeName_18();
int atexit_f(void (*cleanup)());

int init_ProcedureTypeName_18()
{
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName_18);
    return atexit_f(destroy_ProcedureTypeName_18);
}
}   // namespace f4m_142a57090

// @f4 0x142a570a0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureKeepAnEyeOnParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a570b0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_19();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_19;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_19() {
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName_19);
    atexit_f(destroy_ProcedureTypeName_19);
}
}   // namespace f4m_142a570b0

// @f4 0x142a570c0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureLockParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a570d0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_20();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_20;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_20() {
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName_20);
    atexit_f(destroy_ProcedureTypeName_20);
}
}   // namespace f4m_142a570d0

// @f4 0x142a570e0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureOrbitParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a570f0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_21();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_21;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_21() {
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName_21);
    atexit_f(destroy_ProcedureTypeName_21);
}
}   // namespace f4m_142a570f0

// @f4 0x142a57100
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedurePatrolParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a57110 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_22();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_22;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_22() {
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName_22);
    atexit_f(destroy_ProcedureTypeName_22);
}
}   // namespace f4m_142a57110

// @f4 0x142a57120
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedurePlayIdleParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a57130 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_23();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_23;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_23() {
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName_23);
    atexit_f(destroy_ProcedureTypeName_23);
}
}   // namespace f4m_142a57130

// @f4 0x142a57140
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedurePursueParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a57150 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_24();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_24;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_24() {
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName_24);
    atexit_f(destroy_ProcedureTypeName_24);
}
}   // namespace f4m_142a57150

// @f4 0x142a57160
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureRangeParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a57170 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_25();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_25;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_25() {
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName_25);
    atexit_f(destroy_ProcedureTypeName_25);
}
}   // namespace f4m_142a57170

// @f4 0x142a57180
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureSandboxParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a57190 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_26();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_26;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_26() {
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName_26);
    atexit_f(destroy_ProcedureTypeName_26);
}
}   // namespace f4m_142a57190

// @f4 0x142a571a0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureSayParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a571b0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_27();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_27;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_27() {
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName_27);
    atexit_f(destroy_ProcedureTypeName_27);
}
}   // namespace f4m_142a571b0

// @f4 0x142a571c0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureSitParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a571d0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_28();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_28;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_28() {
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName_28);
    atexit_f(destroy_ProcedureTypeName_28);
}
}   // namespace f4m_142a571d0

// @f4 0x142a571e0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureSleepParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a571f0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_29();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_29;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_29() {
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName_29);
    atexit_f(destroy_ProcedureTypeName_29);
}
}   // namespace f4m_142a571f0

// @f4 0x142a57200
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureStayAwayParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a57210 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_30();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_30;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_30() {
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName_30);
    atexit_f(destroy_ProcedureTypeName_30);
}
}   // namespace f4m_142a57210

// @f4 0x142a57220
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureTravelParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a57230 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_31();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_31;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_31() {
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName_31);
    atexit_f(destroy_ProcedureTypeName_31);
}
}   // namespace f4m_142a57230

// @f4 0x142a57240
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureUnlockParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a57250 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_32();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_32;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_32() {
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName_32);
    atexit_f(destroy_ProcedureTypeName_32);
}
}   // namespace f4m_142a57250

// @f4 0x142a57260
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureUseIdleMarkerParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a57270 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_33();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_33;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_33() {
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName_33);
    atexit_f(destroy_ProcedureTypeName_33);
}
}   // namespace f4m_142a57270

// @f4 0x142a57280
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureUseMagicParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a57290 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_34();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_34;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_34() {
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName_34);
    atexit_f(destroy_ProcedureTypeName_34);
}
}   // namespace f4m_142a57290

// @f4 0x142a572a0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureUseWeaponParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a572b0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_35();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_35;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_35() {
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName_35);
    atexit_f(destroy_ProcedureTypeName_35);
}
}   // namespace f4m_142a572b0

// @f4 0x142a572c0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureWaitParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a572d0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_36();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_36;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_36() {
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName_36);
    atexit_f(destroy_ProcedureTypeName_36);
}
}   // namespace f4m_142a572d0

// @f4 0x142a572e0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureWanderParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a572f0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_37();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_37;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_37() {
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName_37);
    atexit_f(destroy_ProcedureTypeName_37);
}
}   // namespace f4m_142a572f0

// @f4 0x142a57300
// `dynamic initializer for 'BGSTypedItem<BGSAIWorldLocationInteriorCell,BGSAIWorldLocation>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57310 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName();
extern uint64_t BGSTypedItem_TypeName_3;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_3);
    atexit_f(destroy_TypeName);
}
}   // namespace f4m_142a57310

// @f4 0x142a57320
// `dynamic initializer for 'BGSTypedItem<BGSAIWorldLocationPointRadius,BGSAIWorldLocation>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57330 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_2();
extern uint64_t BGSTypedItem_TypeName_2;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_2() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_2);
    atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_142a57330

// @f4 0x142a57340
// `dynamic initializer for 'BGSTypedItem<BGSAIWorldLocationPrimitive,BGSAIWorldLocation>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57350 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_3();
extern uint64_t BGSTypedItem_TypeName_4;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_3() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_4);
    atexit_f(destroy_TypeName_3);
}
}   // namespace f4m_142a57350

// @f4 0x142a57360
// `dynamic initializer for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57370 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_4();
extern uint64_t BGSTypedItem_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_4() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName);
    atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_142a57370

// @f4 0x142a57380
// `dynamic initializer for 'BGSTypedItem<BGSProcedureAcquireExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57390 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_5();
extern uint64_t BGSTypedItem_TypeName_14;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_5() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_14);
    atexit_f(destroy_TypeName_5);
}
}   // namespace f4m_142a57390

// @f4 0x142a573a0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureActivateExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a573b0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_6();
extern uint64_t BGSTypedItem_TypeName_15;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_6() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_15);
    atexit_f(destroy_TypeName_6);
}
}   // namespace f4m_142a573b0

// @f4 0x142a573c0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDialogueActivateExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a573d0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_7();
extern uint64_t BGSTypedItem_TypeName_16;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_7() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_16);
    atexit_f(destroy_TypeName_7);
}
}   // namespace f4m_142a573d0

// @f4 0x142a573e0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDialogueExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a573f0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_8();
extern uint64_t BGSTypedItem_TypeName_17;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_8() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_17);
    atexit_f(destroy_TypeName_8);
}
}   // namespace f4m_142a573f0

// @f4 0x142a57400
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57410 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_9();
extern uint64_t BGSTypedItem_TypeName_18;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_9() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_18);
    atexit_f(destroy_TypeName_9);
}
}   // namespace f4m_142a57410

// @f4 0x142a57420
// `dynamic initializer for 'BGSTypedItem<BGSProcedureEatExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57430 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_10();
extern uint64_t BGSTypedItem_TypeName_19;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_10() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_19);
    atexit_f(destroy_TypeName_10);
}
}   // namespace f4m_142a57430

// @f4 0x142a57440
// `dynamic initializer for 'BGSTypedItem<BGSProcedureEscortExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57450 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_11();
extern uint64_t BGSTypedItem_TypeName_20;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_11() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_20);
    atexit_f(destroy_TypeName_11);
}
}   // namespace f4m_142a57450

// @f4 0x142a57460
// `dynamic initializer for 'BGSTypedItem<BGSProcedureFindExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57470 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_12();
extern uint64_t BGSTypedItem_TypeName_21;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_12() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_21);
    atexit_f(destroy_TypeName_12);
}
}   // namespace f4m_142a57470

// @f4 0x142a57480
// `dynamic initializer for 'BGSTypedItem<BGSProcedureFleeExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57490 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_13();
extern uint64_t BGSTypedItem_TypeName_22;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_13() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_22);
    atexit_f(destroy_TypeName_13);
}
}   // namespace f4m_142a57490

// @f4 0x142a574a0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureFlightGrabExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a574b0 {
// Static initializer: constructs the global object at BGSTypedItem_TypeName_23 and registers its exit-time teardown.

struct StaticObject
{
	void BSFixedString_ctor_3();

	uint64_t unk00;  // 00
};

extern StaticObject BGSTypedItem_TypeName_23;

void destroy_TypeName_14();
int atexit_f(void (*a_func)());

void init_TypeName_14()
{
	BGSTypedItem_TypeName_23.BSFixedString_ctor_3();
	atexit_f(destroy_TypeName_14);
}
}   // namespace f4m_142a574b0

// @f4 0x142a574c0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureFollowExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a574d0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_15();
extern uint64_t BGSTypedItem_TypeName_24;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_15() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_24);
    atexit_f(destroy_TypeName_15);
}
}   // namespace f4m_142a574d0

// @f4 0x142a574e0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureGuardExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a574f0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_16();
extern uint64_t BGSTypedItem_TypeName_25;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_16() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_25);
    atexit_f(destroy_TypeName_16);
}
}   // namespace f4m_142a574f0

// @f4 0x142a57500
// `dynamic initializer for 'BGSTypedItem<BGSProcedureHeadtrackExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57510 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_17();
extern uint64_t BGSTypedItem_TypeName_26;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_17() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_26);
    atexit_f(destroy_TypeName_17);
}
}   // namespace f4m_142a57510

// @f4 0x142a57520
// `dynamic initializer for 'BGSTypedItem<BGSProcedureHoldPositionExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57530 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_18();
extern uint64_t BGSTypedItem_TypeName_27;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_18() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_27);
    atexit_f(destroy_TypeName_18);
}
}   // namespace f4m_142a57530

// @f4 0x142a57540
// `dynamic initializer for 'BGSTypedItem<BGSProcedureHoverExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57550 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_19();
extern uint64_t BGSTypedItem_TypeName_28;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_19() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_28);
    atexit_f(destroy_TypeName_19);
}
}   // namespace f4m_142a57550

// @f4 0x142a57560
// `dynamic initializer for 'BGSTypedItem<BGSProcedureKeepAnEyeOnExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57570 {
// dynamic initializer for 'BGSTypedItem<BGSProcedureKeepAnEyeOnExecState,IProcedureTreeExecState>::TypeName'  // src: PDB 1.10.155

extern unsigned char BGSTypedItem_TypeName_29[];   // TypeName fixed string

void BSFixedString_ctor_3(void* thisPtr);      // BSFixedString::BSFixedString  // src: PDB 1.10.155
__int64 atexit_f(__int64 callback);// atexit registration
void destroy_TypeName_20();                   // atexit destructor for TypeName

__int64 init_TypeName_20()
{
	BSFixedString_ctor_3(BGSTypedItem_TypeName_29);
	return atexit_f((__int64)destroy_TypeName_20);
}
}   // namespace f4m_142a57570

// @f4 0x142a57580
// `dynamic initializer for 'BGSTypedItem<BGSProcedureLockUnlockExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57590 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_21();
extern uint64_t BGSTypedItem_TypeName_30;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_21() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_30);
    atexit_f(destroy_TypeName_21);
}
}   // namespace f4m_142a57590

// @f4 0x142a575a0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureOrbitExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a575b0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_22();
extern uint64_t BGSTypedItem_TypeName_31;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_22() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_31);
    atexit_f(destroy_TypeName_22);
}
}   // namespace f4m_142a575b0

// @f4 0x142a575c0
// `dynamic initializer for 'BGSTypedItem<BGSProcedurePatrolExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a575d0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_23();
extern uint64_t BGSTypedItem_TypeName_32;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_23() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_32);
    atexit_f(destroy_TypeName_23);
}
}   // namespace f4m_142a575d0

// @f4 0x142a575e0
// `dynamic initializer for 'BGSTypedItem<BGSProcedurePlayIdleExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a575f0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_24();
extern uint64_t BGSTypedItem_TypeName_33;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_24() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_33);
    atexit_f(destroy_TypeName_24);
}
}   // namespace f4m_142a575f0

// @f4 0x142a57600
// `dynamic initializer for 'BGSTypedItem<BGSProcedureRangeExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57610 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_25();
extern uint64_t BGSTypedItem_TypeName_44;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_25() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_44);
    atexit_f(destroy_TypeName_25);
}
}   // namespace f4m_142a57610

// @f4 0x142a57620
// `dynamic initializer for 'BGSTypedItem<BGSProcedureSandboxExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57630 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_26();
extern uint64_t BGSTypedItem_TypeName_34;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_26() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_34);
    atexit_f(destroy_TypeName_26);
}
}   // namespace f4m_142a57630

// @f4 0x142a57640
// `dynamic initializer for 'BGSTypedItem<BGSProcedureSayExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57650 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_27();
extern uint64_t BGSTypedItem_TypeName_35;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_27() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_35);
    atexit_f(destroy_TypeName_27);
}
}   // namespace f4m_142a57650

// @f4 0x142a57660
// `dynamic initializer for 'BGSTypedItem<BGSProcedureSitSleepExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57670 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_28();
extern uint64_t BGSTypedItem_TypeName_36;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_28() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_36);
    atexit_f(destroy_TypeName_28);
}
}   // namespace f4m_142a57670

// @f4 0x142a57680
// `dynamic initializer for 'BGSTypedItem<BGSProcedureStayAwayExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57690 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_29();
extern uint64_t BGSTypedItem_TypeName_37;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_29() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_37);
    atexit_f(destroy_TypeName_29);
}
}   // namespace f4m_142a57690

// @f4 0x142a576a0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTravelExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a576b0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_30();
extern uint64_t BGSTypedItem_TypeName_38;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_30() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_38);
    atexit_f(destroy_TypeName_30);
}
}   // namespace f4m_142a576b0

// @f4 0x142a576c0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_142a576d0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_31();
extern uint64_t BGSTypedItem_TypeName_5;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_31() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_5);
    atexit_f(destroy_TypeName_31);
}
}   // namespace f4m_142a576d0

// @f4 0x142a576e0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a576f0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_32();
extern uint64_t BGSTypedItem_TypeName_9;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_32() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_9);
    atexit_f(destroy_TypeName_32);
}
}   // namespace f4m_142a576f0

// @f4 0x142a57700
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57710 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_33();
extern uint64_t BGSTypedItem_TypeName_13;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_33() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_13);
    atexit_f(destroy_TypeName_33);
}
}   // namespace f4m_142a57710

// @f4 0x142a57720
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57730 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_34();
extern uint64_t BGSTypedItem_TypeName_6;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_34() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_6);
    atexit_f(destroy_TypeName_34);
}
}   // namespace f4m_142a57730

// @f4 0x142a57740
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57750 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_35();
extern uint64_t BGSTypedItem_TypeName_10;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_35() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_10);
    atexit_f(destroy_TypeName_35);
}
}   // namespace f4m_142a57750

// @f4 0x142a57760
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57770 {
extern char BGSTypedItem_TypeName_8;
extern char destroy_TypeName_36;
extern void BSFixedString_ctor_3(void*);
extern void atexit_f(void*);

void init_TypeName_36()
{
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_8);
    atexit_f(&destroy_TypeName_36);
}
}   // namespace f4m_142a57770

// @f4 0x142a57780
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57790 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_37();
extern uint64_t BGSTypedItem_TypeName_12;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_37() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_12);
    atexit_f(destroy_TypeName_37);
}
}   // namespace f4m_142a57790

// @f4 0x142a577a0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a577b0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_38();
extern uint64_t BGSTypedItem_TypeName_7;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_38() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_7);
    atexit_f(destroy_TypeName_38);
}
}   // namespace f4m_142a577b0

// @f4 0x142a577c0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a577d0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_39();
extern uint64_t BGSTypedItem_TypeName_11;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_39() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_11);
    atexit_f(destroy_TypeName_39);
}
}   // namespace f4m_142a577d0

// @f4 0x142a577e0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureUseIdleMarkerExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a577f0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_40();
extern uint64_t BGSTypedItem_TypeName_39;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_40() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_39);
    atexit_f(destroy_TypeName_40);
}
}   // namespace f4m_142a577f0

// @f4 0x142a57800
// `dynamic initializer for 'BGSTypedItem<BGSProcedureUseMagicExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57810 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_41();
extern uint64_t BGSTypedItem_TypeName_40;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_41() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_40);
    atexit_f(destroy_TypeName_41);
}
}   // namespace f4m_142a57810

// @f4 0x142a57820
// `dynamic initializer for 'BGSTypedItem<BGSProcedureUseWeaponExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57830 {
// Global object built at startup; only its address is used here.
struct GlobalObject
{
    uint64_t objectData;
};

extern GlobalObject BGSTypedItem_TypeName_41;

void BSFixedString_ctor_3(GlobalObject* object);
int atexit_f(void (*function)());
void destroy_TypeName_42();

// Startup initializer: constructs the global object and registers its teardown to run at exit.
void init_TypeName_42()
{
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_41);
    atexit_f(destroy_TypeName_42);
}
}   // namespace f4m_142a57830

// @f4 0x142a57840
// `dynamic initializer for 'BGSTypedItem<BGSProcedureWaitExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57850 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_43();
extern uint64_t BGSTypedItem_TypeName_42;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_43() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_42);
    atexit_f(destroy_TypeName_43);
}
}   // namespace f4m_142a57850

// @f4 0x142a57860
// `dynamic initializer for 'BGSTypedItem<BGSProcedureWanderExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57870 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_44();
extern uint64_t BGSTypedItem_TypeName_43;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_44() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_43);
    atexit_f(destroy_TypeName_44);
}
}   // namespace f4m_142a57870

// @f4 0x142a57880
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a57890 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a57890

// @f4 0x142a578a0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a578b0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a578b0

// @f4 0x142a578c0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a578d0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a578d0

// @f4 0x142a578d0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a578e0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a578e0

// @f4 0x142a578f0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a57900 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a57900

// @f4 0x142a57910
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a57920 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a57920

// @f4 0x142a57930
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a57940 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a57940

// @f4 0x142a57950
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a57960 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a57960

// @f4 0x142a57970
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a57980 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a03094;
extern float DAT_145a03098;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a03094 = fBS2HkScaleSC_f;
	DAT_145a03098 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a57980

// @f4 0x142a579a0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a579b0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a03084;
extern float DAT_145a03088;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a03084 = fHk2BSScaleSC;
	DAT_145a03088 = fHk2BSScaleSC;
}
}   // namespace f4m_142a579b0

// @f4 0x142bb87e0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bb87f0 {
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
void DestroyNiPtrArray_142bb87f0() {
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
}   // namespace f4m_142bb87f0

// @f4 0x142bb8840
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bb8850 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bb8850

// @f4 0x142bb8850
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bb8860 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bb8860

// @f4 0x142bb8860
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bb8870 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bb8870

// @f4 0x142bb8870
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bb8880 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bb8880

// @f4 0x142bb8880
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureAcquireParamTypes>::ProcedureTypeName''
namespace f4m_142bb8890 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_38() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace f4m_142bb8890

// @f4 0x142bb8890
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureActivateParamTypes>::ProcedureTypeName''
namespace f4m_142bb88a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_39() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_2); }
}   // namespace f4m_142bb88a0

// @f4 0x142bb88a0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDialogueActivateParamTypes>::ProcedureTypeName''
namespace f4m_142bb88b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_3;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_40() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_3); }
}   // namespace f4m_142bb88b0

// @f4 0x142bb88b0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDialogueParamTypes>::ProcedureTypeName''
namespace f4m_142bb88c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_4;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_41() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_4); }
}   // namespace f4m_142bb88c0

// @f4 0x142bb88c0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''
namespace f4m_142bb88d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_5;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_42() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_5); }
}   // namespace f4m_142bb88d0

// @f4 0x142bb88d0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureEatParamTypes>::ProcedureTypeName''
namespace f4m_142bb88e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_6;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_43() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_6); }
}   // namespace f4m_142bb88e0

// @f4 0x142bb88e0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureEscortParamTypes>::ProcedureTypeName''
namespace f4m_142bb88f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_7;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_44() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_7); }
}   // namespace f4m_142bb88f0

// @f4 0x142bb88f0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureFindParamTypes>::ProcedureTypeName''
namespace f4m_142bb8900 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_8;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_45() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_8); }
}   // namespace f4m_142bb8900

// @f4 0x142bb8900
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureFleeParamTypes>::ProcedureTypeName''
namespace f4m_142bb8910 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_9;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_46() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_9); }
}   // namespace f4m_142bb8910

// @f4 0x142bb8910
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureFlightGrabParamTypes>::ProcedureTypeName''
namespace f4m_142bb8920 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_10;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_47() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_10); }
}   // namespace f4m_142bb8920

// @f4 0x142bb8920
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureFollowParamTypes>::ProcedureTypeName''
namespace f4m_142bb8930 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_11;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_48() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_11); }
}   // namespace f4m_142bb8930

// @f4 0x142bb8930
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureFollowToParamTypes>::ProcedureTypeName''
namespace f4m_142bb8940 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_12;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_49() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_12); }
}   // namespace f4m_142bb8940

// @f4 0x142bb8940
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureForceGreetParamTypes>::ProcedureTypeName''
namespace f4m_142bb8950 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_13;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_50() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_13); }
}   // namespace f4m_142bb8950

// @f4 0x142bb8950
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureGuardAreaParamTypes>::ProcedureTypeName''
namespace f4m_142bb8960 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_14;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_51() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_14); }
}   // namespace f4m_142bb8960

// @f4 0x142bb8960
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureGuardParamTypes>::ProcedureTypeName''
namespace f4m_142bb8970 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_15;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_52() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_15); }
}   // namespace f4m_142bb8970

// @f4 0x142bb8970
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureHeadtrackParamTypes>::ProcedureTypeName''
namespace f4m_142bb8980 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_16;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_53() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_16); }
}   // namespace f4m_142bb8980

// @f4 0x142bb8980
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureHoldPositionParamTypes>::ProcedureTypeName''
namespace f4m_142bb8990 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_17;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_54() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_17); }
}   // namespace f4m_142bb8990

// @f4 0x142bb8990
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureHoverParamTypes>::ProcedureTypeName''
namespace f4m_142bb89a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_18;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_18() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_18); }
}   // namespace f4m_142bb89a0

// @f4 0x142bb89a0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureKeepAnEyeOnParamTypes>::ProcedureTypeName''
namespace f4m_142bb89b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_19;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_55() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_19); }
}   // namespace f4m_142bb89b0

// @f4 0x142bb89b0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureLockParamTypes>::ProcedureTypeName''
namespace f4m_142bb89c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_20;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_56() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_20); }
}   // namespace f4m_142bb89c0

// @f4 0x142bb89c0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureOrbitParamTypes>::ProcedureTypeName''
namespace f4m_142bb89d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_21;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_57() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_21); }
}   // namespace f4m_142bb89d0

// @f4 0x142bb89d0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedurePatrolParamTypes>::ProcedureTypeName''
namespace f4m_142bb89e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_22;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_58() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_22); }
}   // namespace f4m_142bb89e0

// @f4 0x142bb89e0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedurePlayIdleParamTypes>::ProcedureTypeName''
namespace f4m_142bb89f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_23;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_59() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_23); }
}   // namespace f4m_142bb89f0

// @f4 0x142bb89f0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedurePursueParamTypes>::ProcedureTypeName''
namespace f4m_142bb8a00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_24;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_60() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_24); }
}   // namespace f4m_142bb8a00

// @f4 0x142bb8a00
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureRangeParamTypes>::ProcedureTypeName''
namespace f4m_142bb8a10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_25;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_61() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_25); }
}   // namespace f4m_142bb8a10

// @f4 0x142bb8a10
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureSandboxParamTypes>::ProcedureTypeName''
namespace f4m_142bb8a20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_26;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_62() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_26); }
}   // namespace f4m_142bb8a20

// @f4 0x142bb8a20
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureSayParamTypes>::ProcedureTypeName''
namespace f4m_142bb8a30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_27;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_63() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_27); }
}   // namespace f4m_142bb8a30

// @f4 0x142bb8a30
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureSitParamTypes>::ProcedureTypeName''
namespace f4m_142bb8a40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_28;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_64() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_28); }
}   // namespace f4m_142bb8a40

// @f4 0x142bb8a40
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureSleepParamTypes>::ProcedureTypeName''
namespace f4m_142bb8a50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_29;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_65() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_29); }
}   // namespace f4m_142bb8a50

// @f4 0x142bb8a50
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureStayAwayParamTypes>::ProcedureTypeName''
namespace f4m_142bb8a60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_30;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_66() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_30); }
}   // namespace f4m_142bb8a60

// @f4 0x142bb8a60
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureTravelParamTypes>::ProcedureTypeName''
namespace f4m_142bb8a70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_31;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_67() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_31); }
}   // namespace f4m_142bb8a70

// @f4 0x142bb8a70
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureUnlockParamTypes>::ProcedureTypeName''
namespace f4m_142bb8a80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_32;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_68() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_32); }
}   // namespace f4m_142bb8a80

// @f4 0x142bb8a80
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureUseIdleMarkerParamTypes>::ProcedureTypeName''
namespace f4m_142bb8a90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_33;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_69() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_33); }
}   // namespace f4m_142bb8a90

// @f4 0x142bb8a90
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureUseMagicParamTypes>::ProcedureTypeName''
namespace f4m_142bb8aa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_34;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_70() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_34); }
}   // namespace f4m_142bb8aa0

// @f4 0x142bb8aa0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureUseWeaponParamTypes>::ProcedureTypeName''
namespace f4m_142bb8ab0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_35;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_71() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_35); }
}   // namespace f4m_142bb8ab0

// @f4 0x142bb8ab0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureWaitParamTypes>::ProcedureTypeName''
namespace f4m_142bb8ac0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_36;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_72() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_36); }
}   // namespace f4m_142bb8ac0

// @f4 0x142bb8ac0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureWanderParamTypes>::ProcedureTypeName''
namespace f4m_142bb8ad0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_37;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_73() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_37); }
}   // namespace f4m_142bb8ad0

// @f4 0x142bb8ad0
// `dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationInteriorCell,BGSAIWorldLocation>::TypeName''
namespace f4m_142bb8ae0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName_45() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142bb8ae0

// @f4 0x142bb8ae0
// `dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationPointRadius,BGSAIWorldLocation>::TypeName''
namespace f4m_142bb8af0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName_46() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142bb8af0

// @f4 0x142bb8af0
// `dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationPrimitive,BGSAIWorldLocation>::TypeName''
namespace f4m_142bb8b00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_47() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142bb8b00

// @f4 0x142bb8b00
// `dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''
namespace f4m_142bb8b10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName_48() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142bb8b10

// @f4 0x142bb8b10
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureAcquireExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb8b20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_14;
void BSFixedString_dtor(void *object);

void destroy_TypeName_49() { BSFixedString_dtor(&BGSTypedItem_TypeName_14); }
}   // namespace f4m_142bb8b20

// @f4 0x142bb8b20
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureActivateExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb8b30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_15;
void BSFixedString_dtor(void *object);

void destroy_TypeName_50() { BSFixedString_dtor(&BGSTypedItem_TypeName_15); }
}   // namespace f4m_142bb8b30

// @f4 0x142bb8b30
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDialogueActivateExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb8b40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_16;
void BSFixedString_dtor(void *object);

void destroy_TypeName_51() { BSFixedString_dtor(&BGSTypedItem_TypeName_16); }
}   // namespace f4m_142bb8b40

// @f4 0x142bb8b40
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDialogueExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb8b50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_17;
void BSFixedString_dtor(void *object);

void destroy_TypeName_52() { BSFixedString_dtor(&BGSTypedItem_TypeName_17); }
}   // namespace f4m_142bb8b50

// @f4 0x142bb8b50
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb8b60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_18;
void BSFixedString_dtor(void *object);

void destroy_TypeName_53() { BSFixedString_dtor(&BGSTypedItem_TypeName_18); }
}   // namespace f4m_142bb8b60

// @f4 0x142bb8b60
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureEatExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb8b70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_19;
void BSFixedString_dtor(void *object);

void destroy_TypeName_54() { BSFixedString_dtor(&BGSTypedItem_TypeName_19); }
}   // namespace f4m_142bb8b70

// @f4 0x142bb8b70
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureEscortExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb8b80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_20;
void BSFixedString_dtor(void *object);

void destroy_TypeName_55() { BSFixedString_dtor(&BGSTypedItem_TypeName_20); }
}   // namespace f4m_142bb8b80

// @f4 0x142bb8b80
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureFindExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb8b90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_21;
void BSFixedString_dtor(void *object);

void destroy_TypeName_56() { BSFixedString_dtor(&BGSTypedItem_TypeName_21); }
}   // namespace f4m_142bb8b90

// @f4 0x142bb8b90
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureFleeExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb8ba0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_22;
void BSFixedString_dtor(void *object);

void destroy_TypeName_57() { BSFixedString_dtor(&BGSTypedItem_TypeName_22); }
}   // namespace f4m_142bb8ba0

// @f4 0x142bb8ba0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureFlightGrabExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb8bb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_23;
void BSFixedString_dtor(void *object);

void destroy_TypeName_14() { BSFixedString_dtor(&BGSTypedItem_TypeName_23); }
}   // namespace f4m_142bb8bb0

// @f4 0x142bb8bb0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureFollowExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb8bc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_24;
void BSFixedString_dtor(void *object);

void destroy_TypeName_58() { BSFixedString_dtor(&BGSTypedItem_TypeName_24); }
}   // namespace f4m_142bb8bc0

// @f4 0x142bb8bc0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureGuardExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb8bd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_25;
void BSFixedString_dtor(void *object);

void destroy_TypeName_59() { BSFixedString_dtor(&BGSTypedItem_TypeName_25); }
}   // namespace f4m_142bb8bd0

// @f4 0x142bb8bd0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureHeadtrackExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb8be0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_26;
void BSFixedString_dtor(void *object);

void destroy_TypeName_60() { BSFixedString_dtor(&BGSTypedItem_TypeName_26); }
}   // namespace f4m_142bb8be0

// @f4 0x142bb8be0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureHoldPositionExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb8bf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_27;
void BSFixedString_dtor(void *object);

void destroy_TypeName_61() { BSFixedString_dtor(&BGSTypedItem_TypeName_27); }
}   // namespace f4m_142bb8bf0

// @f4 0x142bb8bf0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureHoverExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb8c00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_28;
void BSFixedString_dtor(void *object);

void destroy_TypeName_62() { BSFixedString_dtor(&BGSTypedItem_TypeName_28); }
}   // namespace f4m_142bb8c00

// @f4 0x142bb8c00
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureKeepAnEyeOnExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb8c10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_29;
void BSFixedString_dtor(void *object);

void destroy_TypeName_20() { BSFixedString_dtor(&BGSTypedItem_TypeName_29); }
}   // namespace f4m_142bb8c10

// @f4 0x142bb8c10
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureLockUnlockExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb8c20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_30;
void BSFixedString_dtor(void *object);

void destroy_TypeName_63() { BSFixedString_dtor(&BGSTypedItem_TypeName_30); }
}   // namespace f4m_142bb8c20

// @f4 0x142bb8c20
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureOrbitExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb8c30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_31;
void BSFixedString_dtor(void *object);

void destroy_TypeName_64() { BSFixedString_dtor(&BGSTypedItem_TypeName_31); }
}   // namespace f4m_142bb8c30

// @f4 0x142bb8c30
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedurePatrolExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb8c40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_32;
void BSFixedString_dtor(void *object);

void destroy_TypeName_65() { BSFixedString_dtor(&BGSTypedItem_TypeName_32); }
}   // namespace f4m_142bb8c40

// @f4 0x142bb8c40
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedurePlayIdleExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb8c50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_33;
void BSFixedString_dtor(void *object);

void destroy_TypeName_66() { BSFixedString_dtor(&BGSTypedItem_TypeName_33); }
}   // namespace f4m_142bb8c50

// @f4 0x142bb8c50
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureRangeExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb8c60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_44;
void BSFixedString_dtor(void *object);

void destroy_TypeName_67() { BSFixedString_dtor(&BGSTypedItem_TypeName_44); }
}   // namespace f4m_142bb8c60

// @f4 0x142bb8c60
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureSandboxExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb8c70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_34;
void BSFixedString_dtor(void *object);

void destroy_TypeName_68() { BSFixedString_dtor(&BGSTypedItem_TypeName_34); }
}   // namespace f4m_142bb8c70

// @f4 0x142bb8c70
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureSayExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb8c80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_35;
void BSFixedString_dtor(void *object);

void destroy_TypeName_69() { BSFixedString_dtor(&BGSTypedItem_TypeName_35); }
}   // namespace f4m_142bb8c80

// @f4 0x142bb8c80
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureSitSleepExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb8c90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_36;
void BSFixedString_dtor(void *object);

void destroy_TypeName_70() { BSFixedString_dtor(&BGSTypedItem_TypeName_36); }
}   // namespace f4m_142bb8c90

// @f4 0x142bb8c90
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureStayAwayExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb8ca0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_37;
void BSFixedString_dtor(void *object);

void destroy_TypeName_71() { BSFixedString_dtor(&BGSTypedItem_TypeName_37); }
}   // namespace f4m_142bb8ca0

// @f4 0x142bb8ca0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTravelExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb8cb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_38;
void BSFixedString_dtor(void *object);

void destroy_TypeName_72() { BSFixedString_dtor(&BGSTypedItem_TypeName_38); }
}   // namespace f4m_142bb8cb0

// @f4 0x142bb8cb0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142bb8cc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_73() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142bb8cc0

// @f4 0x142bb8cc0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bb8cd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_74() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142bb8cd0

// @f4 0x142bb8cd0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bb8ce0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_13;
void BSFixedString_dtor(void *object);

void destroy_TypeName_75() { BSFixedString_dtor(&BGSTypedItem_TypeName_13); }
}   // namespace f4m_142bb8ce0

// @f4 0x142bb8ce0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bb8cf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_76() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142bb8cf0

// @f4 0x142bb8cf0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bb8d00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_77() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142bb8d00

// @f4 0x142bb8d00
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bb8d10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_78() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142bb8d10

// @f4 0x142bb8d10
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb8d20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_12;
void BSFixedString_dtor(void *object);

void destroy_TypeName_79() { BSFixedString_dtor(&BGSTypedItem_TypeName_12); }
}   // namespace f4m_142bb8d20

// @f4 0x142bb8d20
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bb8d30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_80() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142bb8d30

// @f4 0x142bb8d30
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bb8d40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void destroy_TypeName_81() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace f4m_142bb8d40

// @f4 0x142bb8d40
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureUseIdleMarkerExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb8d50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_39;
void BSFixedString_dtor(void *object);

void destroy_TypeName_82() { BSFixedString_dtor(&BGSTypedItem_TypeName_39); }
}   // namespace f4m_142bb8d50

// @f4 0x142bb8d50
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureUseMagicExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb8d60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_40;
void BSFixedString_dtor(void *object);

void destroy_TypeName_83() { BSFixedString_dtor(&BGSTypedItem_TypeName_40); }
}   // namespace f4m_142bb8d60

// @f4 0x142bb8d60
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureUseWeaponExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb8d70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_41;
void BSFixedString_dtor(void *object);

void destroy_TypeName_84() { BSFixedString_dtor(&BGSTypedItem_TypeName_41); }
}   // namespace f4m_142bb8d70

// @f4 0x142bb8d70
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureWaitExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb8d80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_42;
void BSFixedString_dtor(void *object);

void destroy_TypeName_85() { BSFixedString_dtor(&BGSTypedItem_TypeName_42); }
}   // namespace f4m_142bb8d80

// @f4 0x142bb8d80
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureWanderExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb8d90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_43;
void BSFixedString_dtor(void *object);

void destroy_TypeName_86() { BSFixedString_dtor(&BGSTypedItem_TypeName_43); }
}   // namespace f4m_142bb8d90

// @f4 0x142bb8d90
// `BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<IProcedureTreeExecState>,256,BSTSingletonImplicit> >::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142bb8da0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a033d8;
void BSTScatterTableBase_dtor(void *object);

void QInstance_10_destroy_instance() { BSTScatterTableBase_dtor(&DAT_145a033d8); }
}   // namespace f4m_142bb8da0

// @f4 0x142bb8da0
// `BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<IProcedureTreeItem>,32,BSTSingletonImplicit> >::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142bb8db0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a04c08;
void BSTScatterTableBase_dtor_2(void *object);

void QInstance_10_destroy_instance_2() { BSTScatterTableBase_dtor_2(&DAT_145a04c08); }
}   // namespace f4m_142bb8db0

// @f4 0x142bb8db0
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSAIWorldLocationInteriorCell''
namespace f4m_142bb8dc0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0570;
extern void* regBGSAIWorldLocationInteriorCell_f;

void InitSDM_5_destroy_regBGSAIWorldLocationInteriorCell_2()
{
    regBGSAIWorldLocationInteriorCell_f = &DAT_142cf0570;
}
}   // namespace f4m_142bb8dc0

// @f4 0x142bb8dc0
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSAIWorldLocationPointRadius''
namespace f4m_142bb8dd0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0570;
extern void* regBGSAIWorldLocationPointRadius_f;

void InitSDM_5_destroy_regBGSAIWorldLocationPointRadius_2()
{
    regBGSAIWorldLocationPointRadius_f = &DAT_142cf0570;
}
}   // namespace f4m_142bb8dd0

// @f4 0x142bb8dd0
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSAIWorldLocationPrimitive''
namespace f4m_142bb8de0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0570;
extern void* regBGSAIWorldLocationPrimitive_f;

void InitSDM_5_destroy_regBGSAIWorldLocationPrimitive_2()
{
    regBGSAIWorldLocationPrimitive_f = &DAT_142cf0570;
}
}   // namespace f4m_142bb8de0

// @f4 0x142bb8de0
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSAIWorldLocationRefRadius''
namespace f4m_142bb8df0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0570;
extern void* regBGSAIWorldLocationRefRadius_f;

void InitSDM_5_destroy_regBGSAIWorldLocationRefRadius_2()
{
    regBGSAIWorldLocationRefRadius_f = &DAT_142cf0570;
}
}   // namespace f4m_142bb8df0

// @f4 0x142bb8df0
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedureAcquireExecState''
namespace f4m_142bb8e00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* regBGSProcedureAcquireExecState_f;

void InitSDM_5_destroy_regBGSProcedureAcquireExecState_2()
{
    regBGSProcedureAcquireExecState_f = &DAT_142cf0968;
}
}   // namespace f4m_142bb8e00

// @f4 0x142bb8e00
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedureActivateExecState''
namespace f4m_142bb8e10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* regBGSProcedureActivateExecState_f;

void InitSDM_5_destroy_regBGSProcedureActivateExecState_2()
{
    regBGSProcedureActivateExecState_f = &DAT_142cf0968;
}
}   // namespace f4m_142bb8e10

// @f4 0x142bb8e10
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedureDialogueActivateExecState''
namespace f4m_142bb8e20 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* regBGSProcedureDialogueActivateExecState_f;

void InitSDM_5_destroy_regBGSProcedureDialogueActivateExecState_2()
{
    regBGSProcedureDialogueActivateExecState_f = &DAT_142cf0968;
}
}   // namespace f4m_142bb8e20

// @f4 0x142bb8e20
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedureDialogueExecState''
namespace f4m_142bb8e30 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* regBGSProcedureDialogueExecState_f;

void InitSDM_5_destroy_regBGSProcedureDialogueExecState_2()
{
    regBGSProcedureDialogueExecState_f = &DAT_142cf0968;
}
}   // namespace f4m_142bb8e30

// @f4 0x142bb8e30
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedureDoneExecState''
namespace f4m_142bb8e40 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* regBGSProcedureDoneExecState_f;

void InitSDM_5_destroy_regBGSProcedureDoneExecState_2()
{
    regBGSProcedureDoneExecState_f = &DAT_142cf0968;
}
}   // namespace f4m_142bb8e40

// @f4 0x142bb8e40
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedureEatExecState''
namespace f4m_142bb8e50 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* regBGSProcedureEatExecState_f;

void InitSDM_5_destroy_regBGSProcedureEatExecState_2()
{
    regBGSProcedureEatExecState_f = &DAT_142cf0968;
}
}   // namespace f4m_142bb8e50

// @f4 0x142bb8e50
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedureEscortExecState''
namespace f4m_142bb8e60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* regBGSProcedureEscortExecState_f;

void InitSDM_5_destroy_regBGSProcedureEscortExecState_2()
{
    regBGSProcedureEscortExecState_f = &DAT_142cf0968;
}
}   // namespace f4m_142bb8e60

// @f4 0x142bb8e60
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedureFindExecState''
namespace f4m_142bb8e70 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* regBGSProcedureFindExecState_f;

void InitSDM_5_destroy_regBGSProcedureFindExecState_2()
{
    regBGSProcedureFindExecState_f = &DAT_142cf0968;
}
}   // namespace f4m_142bb8e70

// @f4 0x142bb8e70
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedureFleeExecState''
namespace f4m_142bb8e80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* regBGSProcedureFleeExecState_f;

void InitSDM_5_destroy_regBGSProcedureFleeExecState_2()
{
    regBGSProcedureFleeExecState_f = &DAT_142cf0968;
}
}   // namespace f4m_142bb8e80

// @f4 0x142bb8e80
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedureFlightGrabExecState''
namespace f4m_142bb8e90 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* regBGSProcedureFlightGrabExecState_f;

void InitSDM_5_destroy_regBGSProcedureFlightGrabExecState_2()
{
    regBGSProcedureFlightGrabExecState_f = &DAT_142cf0968;
}
}   // namespace f4m_142bb8e90

// @f4 0x142bb8e90
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedureFollowExecState''
namespace f4m_142bb8ea0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* regBGSProcedureFollowExecState_f;

void InitSDM_5_destroy_regBGSProcedureFollowExecState_2()
{
    regBGSProcedureFollowExecState_f = &DAT_142cf0968;
}
}   // namespace f4m_142bb8ea0

// @f4 0x142bb8ea0
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedureGuardExecState''
namespace f4m_142bb8eb0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* regBGSProcedureGuardExecState_f;

void InitSDM_5_destroy_regBGSProcedureGuardExecState_2()
{
    regBGSProcedureGuardExecState_f = &DAT_142cf0968;
}
}   // namespace f4m_142bb8eb0

// @f4 0x142bb8eb0
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedureHeadtrackExecState''
namespace f4m_142bb8ec0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* regBGSProcedureHeadtrackExecState_f;

void InitSDM_5_destroy_regBGSProcedureHeadtrackExecState_2()
{
    regBGSProcedureHeadtrackExecState_f = &DAT_142cf0968;
}
}   // namespace f4m_142bb8ec0

// @f4 0x142bb8ec0
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedureHoldPositionExecState''
namespace f4m_142bb8ed0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* regBGSProcedureHoldPositionExecState_f;

void InitSDM_5_destroy_regBGSProcedureHoldPositionExecState_2()
{
    regBGSProcedureHoldPositionExecState_f = &DAT_142cf0968;
}
}   // namespace f4m_142bb8ed0

// @f4 0x142bb8ed0
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedureHoverExecState''
namespace f4m_142bb8ee0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* regBGSProcedureHoverExecState_f;

void InitSDM_5_destroy_regBGSProcedureHoverExecState_2()
{
    regBGSProcedureHoverExecState_f = &DAT_142cf0968;
}
}   // namespace f4m_142bb8ee0

// @f4 0x142bb8ee0
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedureKeepAnEyeOnExecState''
namespace f4m_142bb8ef0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* regBGSProcedureKeepAnEyeOnExecState_f;

void InitSDM_5_destroy_regBGSProcedureKeepAnEyeOnExecState_2()
{
    regBGSProcedureKeepAnEyeOnExecState_f = &DAT_142cf0968;
}
}   // namespace f4m_142bb8ef0

// @f4 0x142bb8ef0
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedureLockUnlockExecState''
namespace f4m_142bb8f00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* regBGSProcedureLockUnlockExecState_f;

void InitSDM_5_destroy_regBGSProcedureLockUnlockExecState_2()
{
    regBGSProcedureLockUnlockExecState_f = &DAT_142cf0968;
}
}   // namespace f4m_142bb8f00

// @f4 0x142bb8f00
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedureOrbitExecState''
namespace f4m_142bb8f10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* regBGSProcedureOrbitExecState_f;

void InitSDM_5_destroy_regBGSProcedureOrbitExecState_2()
{
    regBGSProcedureOrbitExecState_f = &DAT_142cf0968;
}
}   // namespace f4m_142bb8f10

// @f4 0x142bb8f10
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedurePatrolExecState''
namespace f4m_142bb8f20 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* regBGSProcedurePatrolExecState_f;

void InitSDM_5_destroy_regBGSProcedurePatrolExecState_2()
{
    regBGSProcedurePatrolExecState_f = &DAT_142cf0968;
}
}   // namespace f4m_142bb8f20

// @f4 0x142bb8f20
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedurePlayIdleExecState''
namespace f4m_142bb8f30 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* regBGSProcedurePlayIdleExecState_f;

void InitSDM_5_destroy_regBGSProcedurePlayIdleExecState_2()
{
    regBGSProcedurePlayIdleExecState_f = &DAT_142cf0968;
}
}   // namespace f4m_142bb8f30

// @f4 0x142bb8f30
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedureRangeExecState''
namespace f4m_142bb8f40 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* regBGSProcedureRangeExecState_f;

void InitSDM_5_destroy_regBGSProcedureRangeExecState_2()
{
    regBGSProcedureRangeExecState_f = &DAT_142cf0968;
}
}   // namespace f4m_142bb8f40

// @f4 0x142bb8f40
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedureSandboxExecState''
namespace f4m_142bb8f50 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* regBGSProcedureSandboxExecState_f;

void InitSDM_5_destroy_regBGSProcedureSandboxExecState_2()
{
    regBGSProcedureSandboxExecState_f = &DAT_142cf0968;
}
}   // namespace f4m_142bb8f50

// @f4 0x142bb8f50
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedureSayExecState''
namespace f4m_142bb8f60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* regBGSProcedureSayExecState_f;

void InitSDM_5_destroy_regBGSProcedureSayExecState_2()
{
    regBGSProcedureSayExecState_f = &DAT_142cf0968;
}
}   // namespace f4m_142bb8f60

// @f4 0x142bb8f60
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedureSitSleepExecState''
namespace f4m_142bb8f70 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* regBGSProcedureSitSleepExecState_f;

void InitSDM_5_destroy_regBGSProcedureSitSleepExecState_2()
{
    regBGSProcedureSitSleepExecState_f = &DAT_142cf0968;
}
}   // namespace f4m_142bb8f70

// @f4 0x142bb8f70
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedureStayAwayExecState''
namespace f4m_142bb8f80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* regBGSProcedureStayAwayExecState_f;

void InitSDM_5_destroy_regBGSProcedureStayAwayExecState_2()
{
    regBGSProcedureStayAwayExecState_f = &DAT_142cf0968;
}
}   // namespace f4m_142bb8f80

// @f4 0x142bb8f80
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedureTravelExecState''
namespace f4m_142bb8f90 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* regBGSProcedureTravelExecState_f;

void InitSDM_5_destroy_regBGSProcedureTravelExecState_2()
{
    regBGSProcedureTravelExecState_f = &DAT_142cf0968;
}
}   // namespace f4m_142bb8f90

// @f4 0x142bb8f90
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedureTreeProcedure''
namespace f4m_142bb8fa0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0738;
extern void* regBGSProcedureTreeProcedure_f;

void InitSDM_5_destroy_regBGSProcedureTreeProcedure_2()
{
    regBGSProcedureTreeProcedure_f = &DAT_142cf0738;
}
}   // namespace f4m_142bb8fa0

// @f4 0x142bb8fa0
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedureTreeRandom''
namespace f4m_142bb8fb0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0738;
extern void* regBGSProcedureTreeRandom_f;

void InitSDM_5_destroy_regBGSProcedureTreeRandom_2()
{
    regBGSProcedureTreeRandom_f = &DAT_142cf0738;
}
}   // namespace f4m_142bb8fb0

// @f4 0x142bb8fb0
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedureTreeRandomExecState''
namespace f4m_142bb8fc0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* regBGSProcedureTreeRandomExecState_f;

void InitSDM_5_destroy_regBGSProcedureTreeRandomExecState_2()
{
    regBGSProcedureTreeRandomExecState_f = &DAT_142cf0968;
}
}   // namespace f4m_142bb8fc0

// @f4 0x142bb8fc0
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedureTreeSequence''
namespace f4m_142bb8fd0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0738;
extern void* regBGSProcedureTreeSequence_f;

void InitSDM_5_destroy_regBGSProcedureTreeSequence_2()
{
    regBGSProcedureTreeSequence_f = &DAT_142cf0738;
}
}   // namespace f4m_142bb8fd0

// @f4 0x142bb8fd0
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedureTreeSequenceExecState''
namespace f4m_142bb8fe0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* regBGSProcedureTreeSequenceExecState_f;

void InitSDM_5_destroy_regBGSProcedureTreeSequenceExecState_2()
{
    regBGSProcedureTreeSequenceExecState_f = &DAT_142cf0968;
}
}   // namespace f4m_142bb8fe0

// @f4 0x142bb8fe0
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedureTreeSimultaneous''
namespace f4m_142bb8ff0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0738;
extern void* regBGSProcedureTreeSimultaneous_f;

void InitSDM_5_destroy_regBGSProcedureTreeSimultaneous_2()
{
    regBGSProcedureTreeSimultaneous_f = &DAT_142cf0738;
}
}   // namespace f4m_142bb8ff0

// @f4 0x142bb8ff0
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedureTreeSimultaneousExecState''
namespace f4m_142bb9000 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* regBGSProcedureTreeSimultaneousExecState_f;

void InitSDM_5_destroy_regBGSProcedureTreeSimultaneousExecState_2()
{
    regBGSProcedureTreeSimultaneousExecState_f = &DAT_142cf0968;
}
}   // namespace f4m_142bb9000

// @f4 0x142bb9000
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedureTreeStacked''
namespace f4m_142bb9010 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0738;
extern void* regBGSProcedureTreeStacked_f;

void InitSDM_5_destroy_regBGSProcedureTreeStacked_2()
{
    regBGSProcedureTreeStacked_f = &DAT_142cf0738;
}
}   // namespace f4m_142bb9010

// @f4 0x142bb9010
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedureTreeStackedExecState''
namespace f4m_142bb9020 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* regBGSProcedureTreeStackedExecState_f;

void InitSDM_5_destroy_regBGSProcedureTreeStackedExecState_2()
{
    regBGSProcedureTreeStackedExecState_f = &DAT_142cf0968;
}
}   // namespace f4m_142bb9020

// @f4 0x142bb9020
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedureUseIdleMarkerExecState''
namespace f4m_142bb9030 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* regBGSProcedureUseIdleMarkerExecState_f;

void InitSDM_5_destroy_regBGSProcedureUseIdleMarkerExecState_2()
{
    regBGSProcedureUseIdleMarkerExecState_f = &DAT_142cf0968;
}
}   // namespace f4m_142bb9030

// @f4 0x142bb9030
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedureUseMagicExecState''
namespace f4m_142bb9040 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* regBGSProcedureUseMagicExecState_f;

void InitSDM_5_destroy_regBGSProcedureUseMagicExecState_2()
{
    regBGSProcedureUseMagicExecState_f = &DAT_142cf0968;
}
}   // namespace f4m_142bb9040

// @f4 0x142bb9040
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedureUseWeaponExecState''
namespace f4m_142bb9050 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* regBGSProcedureUseWeaponExecState_f;

void InitSDM_5_destroy_regBGSProcedureUseWeaponExecState_2()
{
    regBGSProcedureUseWeaponExecState_f = &DAT_142cf0968;
}
}   // namespace f4m_142bb9050

// @f4 0x142bb9050
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedureWaitExecState''
namespace f4m_142bb9060 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* regBGSProcedureWaitExecState_f;

void InitSDM_5_destroy_regBGSProcedureWaitExecState_2()
{
    regBGSProcedureWaitExecState_f = &DAT_142cf0968;
}
}   // namespace f4m_142bb9060

// @f4 0x142bb9060
// `BGSPackageProcedureSDM::InitSDM'::`5'::`dynamic atexit destructor for 'regBGSProcedureWanderExecState''
namespace f4m_142bb9070 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* regBGSProcedureWanderExecState_f;

void InitSDM_5_destroy_regBGSProcedureWanderExecState_2()
{
    regBGSProcedureWanderExecState_f = &DAT_142cf0968;
}
}   // namespace f4m_142bb9070
