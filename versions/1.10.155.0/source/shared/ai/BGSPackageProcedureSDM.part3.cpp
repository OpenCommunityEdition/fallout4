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

// @f4 0x142bb8940
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureForceGreetParamTypes>::ProcedureTypeName''
namespace f4m_142bb8950 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_13;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_50() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_13); }
}   // namespace f4m_142bb8950

// @f4 0x142bb89f0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedurePursueParamTypes>::ProcedureTypeName''
namespace f4m_142bb8a00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_24;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_60() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_24); }
}   // namespace f4m_142bb8a00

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
