#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <time.h>
#include <xmmintrin.h>
#include "TESForm.h"
#include "BSSpinLock.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include <new>
#include <stddef.h>
#include <emmintrin.h>
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "BSTArray_inst.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "Setting.h"
#include "BSFixedString.h"
#include "Actor.h"
#include "BSReadWriteLock.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include <float.h>
#include <cstdint>
#include <atomic>
#include "BSScrapArray.h"
#include "BSTSmallArrayHeapAllocator_16.h"
#include "hkPlanarPrelude.h"
#include "BSSimpleList.h"
#include "BaseFormComponent.h"
#include "hkMultiMap.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140e95ac0
// CriticalHitEvent::RegisterSink   playercharacter.cpp:641
namespace f4m_140e95ad0 {
struct Object;
struct Owner;
Owner* CriticalHitEvent_QEventSource(Object* object);
void BSTEventSource_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void CriticalHitEvent_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink(CriticalHitEvent_QEventSource(object), object);
}
}   // namespace f4m_140e95ad0

// @f4 0x140e95af0
// CriticalHitEvent::UnregisterSink   playercharacter.cpp:646
namespace f4m_140e95b00 {
struct Object;
struct Owner;
Owner* CriticalHitEvent_QEventSource(Object* object);
void BSTEventSource_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void CriticalHitEvent_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink(CriticalHitEvent_QEventSource(object), object);
}
}   // namespace f4m_140e95b00

// @f4 0x140e95b20
// BobbleheadCollected::RegisterSink   playercharacter.cpp:676
namespace f4m_140e95b30 {
struct Object;
struct Owner;
Owner* BobbleheadCollected_QEventSource(Object* object);
void BSTEventSource_RegisterSink_2(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void BobbleheadCollected_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_2(BobbleheadCollected_QEventSource(object), object);
}
}   // namespace f4m_140e95b30

// @f4 0x140e95b50
// BobbleheadCollected::UnregisterSink   playercharacter.cpp:676
namespace f4m_140e95b60 {
struct Object;
struct Owner;
Owner* BobbleheadCollected_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_2(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void BobbleheadCollected_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_2(BobbleheadCollected_QEventSource(object), object);
}
}   // namespace f4m_140e95b60

// @f4 0x140e95b80
// BobbleheadCollected::NotifyOfBobbleheadCollected   playercharacter.cpp:676
namespace f4m_140e95b90 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* BobbleheadCollected_QEventSource();
void BSTEventSource_Notify(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void BobbleheadCollected_NotifyOfBobbleheadCollected()
{
    Scratch scratch;
    BSTEventSource_Notify(BobbleheadCollected_QEventSource(), &scratch);
}
}   // namespace f4m_140e95b90

// @f4 0x140e95bb0
// Bounty::RegisterSink   playercharacter.cpp:677
namespace f4m_140e95bc0 {
struct Object;
struct Owner;
Owner* Bounty_QEventSource(Object* object);
void BSTEventSource_RegisterSink_3(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Bounty_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_3(Bounty_QEventSource(object), object);
}
}   // namespace f4m_140e95bc0

// @f4 0x140e95be0
// Bounty::UnregisterSink   playercharacter.cpp:677
namespace f4m_140e95bf0 {
struct Object;
struct Owner;
Owner* Bounty_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_3(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Bounty_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_3(Bounty_QEventSource(object), object);
}
}   // namespace f4m_140e95bf0

// @f4 0x140e95c40
// ChestLooted::RegisterSink   playercharacter.cpp:678
namespace f4m_140e95c50 {
struct Object;
struct Owner;
Owner* ChestLooted_QEventSource(Object* object);
void BSTEventSource_RegisterSink_4(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void ChestLooted_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_4(ChestLooted_QEventSource(object), object);
}
}   // namespace f4m_140e95c50

// @f4 0x140e95c70
// ChestLooted::UnregisterSink   playercharacter.cpp:678
namespace f4m_140e95c80 {
struct Object;
struct Owner;
Owner* ChestLooted_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_4(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void ChestLooted_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_4(ChestLooted_QEventSource(object), object);
}
}   // namespace f4m_140e95c80

// @f4 0x140e95cd0
// CorpseEaten::RegisterSink   playercharacter.cpp:679
namespace f4m_140e95ce0 {
struct Object;
struct Owner;
Owner* CorpseEaten_QEventSource(Object* object);
void BSTEventSource_RegisterSink_5(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void CorpseEaten_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_5(CorpseEaten_QEventSource(object), object);
}
}   // namespace f4m_140e95ce0

// @f4 0x140e95d00
// CorpseEaten::UnregisterSink   playercharacter.cpp:679
namespace f4m_140e95d10 {
struct Object;
struct Owner;
Owner* CorpseEaten_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_5(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void CorpseEaten_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_5(CorpseEaten_QEventSource(object), object);
}
}   // namespace f4m_140e95d10

// @f4 0x140e95d30
// CorpseEaten::NotifyOfCorpseEaten   playercharacter.cpp:679
namespace f4m_140e95d40 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* CorpseEaten_QEventSource();
void BSTEventSource_Notify_4(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void CorpseEaten_NotifyOfCorpseEaten()
{
    Scratch scratch;
    BSTEventSource_Notify_4(CorpseEaten_QEventSource(), &scratch);
}
}   // namespace f4m_140e95d40

// @f4 0x140e95d60
// CustomMarkerUpdate::RegisterSink   playercharacter.cpp:680
namespace f4m_140e95d70 {
struct Object;
struct Owner;
Owner* CustomMarkerUpdate_QEventSource(Object* object);
void BSTEventSource_RegisterSink_6(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void CustomMarkerUpdate_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_6(CustomMarkerUpdate_QEventSource(object), object);
}
}   // namespace f4m_140e95d70

// @f4 0x140e95d90
// CustomMarkerUpdate::UnregisterSink   playercharacter.cpp:680
namespace f4m_140e95da0 {
struct Object;
struct Owner;
Owner* CustomMarkerUpdate_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_6(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void CustomMarkerUpdate_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_6(CustomMarkerUpdate_QEventSource(object), object);
}
}   // namespace f4m_140e95da0

// @f4 0x140e95dc0
// CustomMarkerUpdate::NotifyOfCustomMarkerUpdate   playercharacter.cpp:680
namespace f4m_140e95dd0 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* CustomMarkerUpdate_QEventSource();
void BSTEventSource_Notify_5(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void CustomMarkerUpdate_NotifyOfCustomMarkerUpdate()
{
    Scratch scratch;
    BSTEventSource_Notify_5(CustomMarkerUpdate_QEventSource(), &scratch);
}
}   // namespace f4m_140e95dd0

// @f4 0x140e95df0
// DaysJailed::RegisterSink   playercharacter.cpp:681
namespace f4m_140e95e00 {
struct Object;
struct Owner;
Owner* DaysJailed_QEventSource(Object* object);
void BSTEventSource_RegisterSink_7(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void DaysJailed_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_7(DaysJailed_QEventSource(object), object);
}
}   // namespace f4m_140e95e00

// @f4 0x140e95e20
// DaysJailed::UnregisterSink   playercharacter.cpp:681
namespace f4m_140e95e30 {
struct Object;
struct Owner;
Owner* DaysJailed_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_7(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void DaysJailed_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_7(DaysJailed_QEventSource(object), object);
}
}   // namespace f4m_140e95e30

// @f4 0x140e95e50
// DaysJailed::NotifyOfDaysJailed   playercharacter.cpp:681
namespace f4m_140e95e60 {
void* DaysJailed_QEventSource();
void BSTEventSource_Notify_6(void* apThis, int* apValue);

void DaysJailed_NotifyOfDaysJailed(int aiValue)
{
	int iValue = aiValue;
	BSTEventSource_Notify_6(DaysJailed_QEventSource(), &iValue);
}
}   // namespace f4m_140e95e60

// @f4 0x140e95e80
// FatmanDeaths::RegisterSink   playercharacter.cpp:682
namespace f4m_140e95e90 {
struct Object;
struct Owner;
Owner* FatmanDeaths_QEventSource(Object* object);
void BSTEventSource_RegisterSink_8(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FatmanDeaths_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_8(FatmanDeaths_QEventSource(object), object);
}
}   // namespace f4m_140e95e90

// @f4 0x140e95eb0
// FatmanDeaths::UnregisterSink   playercharacter.cpp:682
namespace f4m_140e95ec0 {
struct Object;
struct Owner;
Owner* FatmanDeaths_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_8(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FatmanDeaths_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_8(FatmanDeaths_QEventSource(object), object);
}
}   // namespace f4m_140e95ec0

// @f4 0x140e95ee0
// FatmanDeaths::NotifyOfFatmanDeaths   playercharacter.cpp:682
namespace f4m_140e95ef0 {
void* FatmanDeaths_QEventSource();
void BSTEventSource_Notify_7(void* apThis, void** apValue);

void FatmanDeaths_NotifyOfFatmanDeaths(void* apValue)
{
	void* pValue = apValue;
	BSTEventSource_Notify_7(FatmanDeaths_QEventSource(), &pValue);
}
}   // namespace f4m_140e95ef0

// @f4 0x140e95f10
// FinePaid::RegisterSink   playercharacter.cpp:683
namespace f4m_140e95f20 {
struct Object;
struct Owner;
Owner* FinePaid_QEventSource(Object* object);
void BSTEventSource_RegisterSink_9(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FinePaid_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_9(FinePaid_QEventSource(object), object);
}
}   // namespace f4m_140e95f20

// @f4 0x140e95f40
// FinePaid::UnregisterSink   playercharacter.cpp:683
namespace f4m_140e95f50 {
struct Object;
struct Owner;
Owner* FinePaid_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_9(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FinePaid_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_9(FinePaid_QEventSource(object), object);
}
}   // namespace f4m_140e95f50

// @f4 0x140e95f70
// FinePaid::NotifyOfFinePaid   playercharacter.cpp:683
namespace f4m_140e95f80 {
void* FinePaid_QEventSource();
void BSTEventSource_Notify_8(void* apThis, int* apValue);

void FinePaid_NotifyOfFinePaid(int aiValue)
{
	int iValue = aiValue;
	BSTEventSource_Notify_8(FinePaid_QEventSource(), &iValue);
}
}   // namespace f4m_140e95f80

// @f4 0x140e95fa0
// FusionCoreConsumed::RegisterSink   playercharacter.cpp:684
namespace f4m_140e95fb0 {
struct Object;
struct Owner;
Owner* FusionCoreConsumed_QEventSource(Object* object);
void BSTEventSource_RegisterSink_10(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FusionCoreConsumed_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_10(FusionCoreConsumed_QEventSource(object), object);
}
}   // namespace f4m_140e95fb0

// @f4 0x140e95fd0
// FusionCoreConsumed::UnregisterSink   playercharacter.cpp:684
namespace f4m_140e95fe0 {
struct Object;
struct Owner;
Owner* FusionCoreConsumed_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_10(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FusionCoreConsumed_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_10(FusionCoreConsumed_QEventSource(object), object);
}
}   // namespace f4m_140e95fe0

// @f4 0x140e96000
// FusionCoreConsumed::NotifyOfFusionCoreConsumed   playercharacter.cpp:684
namespace f4m_140e96010 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* FusionCoreConsumed_QEventSource();
void BSTEventSource_Notify_9(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void FusionCoreConsumed_NotifyOfFusionCoreConsumed()
{
    Scratch scratch;
    BSTEventSource_Notify_9(FusionCoreConsumed_QEventSource(), &scratch);
}
}   // namespace f4m_140e96010

// @f4 0x140e96030
// FusionCoreEjected::RegisterSink   playercharacter.cpp:685
namespace f4m_140e96040 {
struct Object;
struct Owner;
Owner* FusionCoreEjected_QEventSource(Object* object);
void BSTEventSource_RegisterSink_11(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FusionCoreEjected_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_11(FusionCoreEjected_QEventSource(object), object);
}
}   // namespace f4m_140e96040

// @f4 0x140e96060
// FusionCoreEjected::UnregisterSink   playercharacter.cpp:685
namespace f4m_140e96070 {
// Resolves the object through its source helper and forwards both the result and the
// original argument to the sink.
void* FusionCoreEjected_QEventSource(void* a1);
void* BSTEventSource_UnregisterSink_11(void* a1, void* a2);

void* FusionCoreEjected_UnregisterSink(void* a1) {
    return BSTEventSource_UnregisterSink_11(FusionCoreEjected_QEventSource(a1), a1);
}
}   // namespace f4m_140e96070

// @f4 0x140e96090
// FusionCoreEjected::NotifyOfFusionCoreEjected   playercharacter.cpp:685
namespace f4m_140e960a0 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* FusionCoreEjected_QEventSource();
void BSTEventSource_Notify_10(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void FusionCoreEjected_NotifyOfFusionCoreEjected()
{
    Scratch scratch;
    BSTEventSource_Notify_10(FusionCoreEjected_QEventSource(), &scratch);
}
}   // namespace f4m_140e960a0

// @f4 0x140e960c0
// HolotapeStateChanged::RegisterSink   playercharacter.cpp:686
namespace f4m_140e960d0 {
struct Object;
struct Owner;
Owner* HolotapeStateChanged_QEventSource(Object* object);
void BSTEventSource_RegisterSink_12(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void HolotapeStateChanged_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_12(HolotapeStateChanged_QEventSource(object), object);
}
}   // namespace f4m_140e960d0

// @f4 0x140e960f0
// HolotapeStateChanged::UnregisterSink   playercharacter.cpp:686
namespace f4m_140e96100 {
struct Object;
struct Owner;
Owner* HolotapeStateChanged_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_12(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void HolotapeStateChanged_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_12(HolotapeStateChanged_QEventSource(object), object);
}
}   // namespace f4m_140e96100

// @f4 0x140e96120
// HolotapeStateChanged::NotifyOfHolotapeStateChanged   playercharacter.cpp:686
namespace f4m_140e96130 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* HolotapeStateChanged_QEventSource();
void BSTEventSource_Notify_11(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void HolotapeStateChanged_NotifyOfHolotapeStateChanged()
{
    Scratch scratch;
    BSTEventSource_Notify_11(HolotapeStateChanged_QEventSource(), &scratch);
}
}   // namespace f4m_140e96130

// @f4 0x140e96150
// InvestmentMade::RegisterSink   playercharacter.cpp:687
namespace f4m_140e96160 {
struct Object;
struct Owner;
Owner* InvestmentMade_QEventSource(Object* object);
void BSTEventSource_RegisterSink_13(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void InvestmentMade_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_13(InvestmentMade_QEventSource(object), object);
}
}   // namespace f4m_140e96160

// @f4 0x140e96180
// InvestmentMade::UnregisterSink   playercharacter.cpp:687
namespace f4m_140e96190 {
struct Object;
struct Owner;
Owner* InvestmentMade_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_13(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void InvestmentMade_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_13(InvestmentMade_QEventSource(object), object);
}
}   // namespace f4m_140e96190

// @f4 0x140e961b0
// InvestmentMade::NotifyOfInvestmentMade   playercharacter.cpp:687
namespace f4m_140e961c0 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* InvestmentMade_QEventSource();
void BSTEventSource_Notify_12(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void InvestmentMade_NotifyOfInvestmentMade()
{
    Scratch scratch;
    BSTEventSource_Notify_12(InvestmentMade_QEventSource(), &scratch);
}
}   // namespace f4m_140e961c0

// @f4 0x140e961e0
// ItemCrafted::RegisterSink   playercharacter.cpp:688
namespace f4m_140e961f0 {
struct Object;
struct Owner;
Owner* ItemCrafted_QEventSource(Object* object);
void BSTEventSource_RegisterSink_14(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void ItemCrafted_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_14(ItemCrafted_QEventSource(object), object);
}
}   // namespace f4m_140e961f0

// @f4 0x140e96210
// ItemCrafted::UnregisterSink   playercharacter.cpp:688
namespace f4m_140e96220 {
struct Object;
struct Owner;
Owner* ItemCrafted_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_14(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void ItemCrafted_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_14(ItemCrafted_QEventSource(object), object);
}
}   // namespace f4m_140e96220

// @f4 0x140e96270
// ItemPickpocketed::RegisterSink   playercharacter.cpp:689
namespace f4m_140e96280 {
struct Object;
struct Owner;
Owner* ItemPickpocketed_QEventSource(Object* object);
void BSTEventSource_RegisterSink_15(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void ItemPickpocketed_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_15(ItemPickpocketed_QEventSource(object), object);
}
}   // namespace f4m_140e96280

// @f4 0x140e962a0
// ItemPickpocketed::UnregisterSink   playercharacter.cpp:689
namespace f4m_140e962b0 {
struct Object;
struct Owner;
Owner* ItemPickpocketed_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_15(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void ItemPickpocketed_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_15(ItemPickpocketed_QEventSource(object), object);
}
}   // namespace f4m_140e962b0

// @f4 0x140e96300
// ItemSteal::RegisterSink   playercharacter.cpp:690
namespace f4m_140e96310 {
struct Object;
struct Owner;
Owner* ItemSteal_QEventSource(Object* object);
void BSTEventSource_RegisterSink_16(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void ItemSteal_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_16(ItemSteal_QEventSource(object), object);
}
}   // namespace f4m_140e96310

// @f4 0x140e96330
// ItemSteal::UnregisterSink   playercharacter.cpp:690
namespace f4m_140e96340 {
struct Object;
struct Owner;
Owner* ItemSteal_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_16(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void ItemSteal_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_16(ItemSteal_QEventSource(object), object);
}
}   // namespace f4m_140e96340

// @f4 0x140e96360
// ItemSteal::NotifyOfItemSteal   playercharacter.cpp:690
namespace f4m_140e96370 {
void* ItemSteal_QEventSource();
void BSTEventSource_Notify_15(void* apThis, int* apValue);

void ItemSteal_NotifyOfItemSteal(int aiValue)
{
	int iValue = aiValue;
	BSTEventSource_Notify_15(ItemSteal_QEventSource(), &iValue);
}
}   // namespace f4m_140e96370

// @f4 0x140e96390
// JailEscape::RegisterSink   playercharacter.cpp:691
namespace f4m_140e963a0 {
struct Object;
struct Owner;
Owner* JailEscape_QEventSource(Object* object);
void BSTEventSource_RegisterSink_17(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void JailEscape_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_17(JailEscape_QEventSource(object), object);
}
}   // namespace f4m_140e963a0

// @f4 0x140e963c0
// JailEscape::UnregisterSink   playercharacter.cpp:691
namespace f4m_140e963d0 {
struct Object;
struct Owner;
Owner* JailEscape_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_17(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void JailEscape_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_17(JailEscape_QEventSource(object), object);
}
}   // namespace f4m_140e963d0

// @f4 0x140e963f0
// JailEscape::NotifyOfJailEscape   playercharacter.cpp:691
namespace f4m_140e96400 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* JailEscape_QEventSource();
void BSTEventSource_Notify_16(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void JailEscape_NotifyOfJailEscape()
{
    Scratch scratch;
    BSTEventSource_Notify_16(JailEscape_QEventSource(), &scratch);
}
}   // namespace f4m_140e96400

// @f4 0x140e96420
// Jailing::RegisterSink   playercharacter.cpp:692
namespace f4m_140e96430 {
struct Object;
struct Owner;
Owner* Jailing_QEventSource(Object* object);
void BSTEventSource_RegisterSink_18(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Jailing_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_18(Jailing_QEventSource(object), object);
}
}   // namespace f4m_140e96430

// @f4 0x140e96450
// Jailing::UnregisterSink   playercharacter.cpp:692
namespace f4m_140e96460 {
struct Object;
struct Owner;
Owner* Jailing_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_18(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Jailing_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_18(Jailing_QEventSource(object), object);
}
}   // namespace f4m_140e96460

// @f4 0x140e96480
// Jailing::NotifyOfJailing   playercharacter.cpp:692
namespace f4m_140e96490 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* Jailing_QEventSource();
void BSTEventSource_Notify_17(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void Jailing_NotifyOfJailing()
{
    Scratch scratch;
    BSTEventSource_Notify_17(Jailing_QEventSource(), &scratch);
}
}   // namespace f4m_140e96490

// @f4 0x140e964b0
// JunkItemFound::RegisterSink   playercharacter.cpp:693
namespace f4m_140e964c0 {
struct Object;
struct Owner;
Owner* JunkItemFound_QEventSource(Object* object);
void BSTEventSource_RegisterSink_19(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void JunkItemFound_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_19(JunkItemFound_QEventSource(object), object);
}
}   // namespace f4m_140e964c0

// @f4 0x140e964e0
// JunkItemFound::UnregisterSink   playercharacter.cpp:693
namespace f4m_140e964f0 {
struct Object;
struct Owner;
Owner* JunkItemFound_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_19(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void JunkItemFound_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_19(JunkItemFound_QEventSource(object), object);
}
}   // namespace f4m_140e964f0

// @f4 0x140e96510
// JunkItemFound::NotifyOfJunkItemFound   playercharacter.cpp:693
namespace f4m_140e96520 {
void* JunkItemFound_QEventSource();
void BSTEventSource_Notify_18(void* apThis, int* apValue);

void JunkItemFound_NotifyOfJunkItemFound(int aiValue)
{
	int iValue = aiValue;
	BSTEventSource_Notify_18(JunkItemFound_QEventSource(), &iValue);
}
}   // namespace f4m_140e96520

// @f4 0x140e96540
// LevelIncrease::RegisterSink   playercharacter.cpp:694
namespace f4m_140e96550 {
struct Object;
struct Owner;
Owner* LevelIncrease_QEventSource(Object* object);
void BSTEventSource_RegisterSink_20(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void LevelIncrease_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_20(LevelIncrease_QEventSource(object), object);
}
}   // namespace f4m_140e96550

// @f4 0x140e96570
// LevelIncrease::UnregisterSink   playercharacter.cpp:694
namespace f4m_140e96580 {
struct Object;
struct Owner;
Owner* LevelIncrease_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_20(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void LevelIncrease_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_20(LevelIncrease_QEventSource(object), object);
}
}   // namespace f4m_140e96580

// @f4 0x140e965a0
// LevelIncrease::NotifyOfLevelIncrease   playercharacter.cpp:694
namespace f4m_140e965b0 {
void* LevelIncrease_QEventSource();
void BSTEventSource_Notify_19(void* apThis, int* apValue);

void LevelIncrease_NotifyOfLevelIncrease(int aiValue)
{
	int iValue = aiValue;
	BSTEventSource_Notify_19(LevelIncrease_QEventSource(), &iValue);
}
}   // namespace f4m_140e965b0

// @f4 0x140e965d0
// LocationMarkerArrayUpdate::RegisterSink   playercharacter.cpp:695
namespace f4m_140e965e0 {
struct Object;
struct Owner;
Owner* LocationMarkerArrayUpdate_QEventSource(Object* object);
void BSTEventSource_RegisterSink_21(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void LocationMarkerArrayUpdate_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_21(LocationMarkerArrayUpdate_QEventSource(object), object);
}
}   // namespace f4m_140e965e0

// @f4 0x140e96600
// LocationMarkerArrayUpdate::UnregisterSink   playercharacter.cpp:695
namespace f4m_140e96610 {
struct Object;
struct Owner;
Owner* LocationMarkerArrayUpdate_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_21(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void LocationMarkerArrayUpdate_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_21(LocationMarkerArrayUpdate_QEventSource(object), object);
}
}   // namespace f4m_140e96610

// @f4 0x140e96630
// LocationMarkerArrayUpdate::NotifyOfLocationMarkerArrayUpdate   playercharacter.cpp:695
namespace f4m_140e96640 {
class ByteHandler;
ByteHandler* LocationMarkerArrayUpdate_QEventSource();                                 // the handler
void* BSTEventSource_Notify_20(ByteHandler* handler, uint8_t* value);    // passes it the byte

// src: the function's name is not known. Passes the byte argument (by address) to the handler from LocationMarkerArrayUpdate_QEventSource.
void* LocationMarkerArrayUpdate_NotifyOfLocationMarkerArrayUpdate(uint8_t value)
{
    uint8_t copy = value;
    return BSTEventSource_Notify_20(LocationMarkerArrayUpdate_QEventSource(), &copy);
}
}   // namespace f4m_140e96640

// @f4 0x140e96660
// MineDisarmed::RegisterSink   playercharacter.cpp:696
namespace f4m_140e96670 {
struct Object;
struct Owner;
Owner* MineDisarmed_QEventSource(Object* object);
void BSTEventSource_RegisterSink_22(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void MineDisarmed_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_22(MineDisarmed_QEventSource(object), object);
}
}   // namespace f4m_140e96670

// @f4 0x140e96690
// MineDisarmed::UnregisterSink   playercharacter.cpp:696
namespace f4m_140e966a0 {
struct Object;
struct Owner;
Owner* MineDisarmed_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_22(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void MineDisarmed_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_22(MineDisarmed_QEventSource(object), object);
}
}   // namespace f4m_140e966a0

// @f4 0x140e966c0
// MineDisarmed::NotifyOfMineDisarmed   playercharacter.cpp:696
namespace f4m_140e966d0 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* MineDisarmed_QEventSource();
void BSTEventSource_Notify_21(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void MineDisarmed_NotifyOfMineDisarmed()
{
    Scratch scratch;
    BSTEventSource_Notify_21(MineDisarmed_QEventSource(), &scratch);
}
}   // namespace f4m_140e966d0

// @f4 0x140e966f0
// MysteriousStrangerVisits::RegisterSink   playercharacter.cpp:697
namespace f4m_140e96700 {
struct Object;
struct Owner;
Owner* MysteriousStrangerVisits_QEventSource(Object* object);
void BSTEventSource_RegisterSink_23(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void MysteriousStrangerVisits_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_23(MysteriousStrangerVisits_QEventSource(object), object);
}
}   // namespace f4m_140e96700

// @f4 0x140e96720
// MysteriousStrangerVisits::UnregisterSink   playercharacter.cpp:697
namespace f4m_140e96730 {
struct Object;
struct Owner;
Owner* MysteriousStrangerVisits_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_23(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void MysteriousStrangerVisits_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_23(MysteriousStrangerVisits_QEventSource(object), object);
}
}   // namespace f4m_140e96730

// @f4 0x140e96750
// MysteriousStrangerVisits::NotifyOfMysteriousStrangerVisits   playercharacter.cpp:697
namespace f4m_140e96760 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* MysteriousStrangerVisits_QEventSource();
void BSTEventSource_Notify_22(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void MysteriousStrangerVisits_NotifyOfMysteriousStrangerVisits()
{
    Scratch scratch;
    BSTEventSource_Notify_22(MysteriousStrangerVisits_QEventSource(), &scratch);
}
}   // namespace f4m_140e96760

// @f4 0x140e96780
// PlayerAddicted::RegisterSink   playercharacter.cpp:698
namespace f4m_140e96790 {
struct Object;
struct Owner;
Owner* PlayerAddicted_QEventSource(Object* object);
void BSTEventSource_RegisterSink_24(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void PlayerAddicted_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_24(PlayerAddicted_QEventSource(object), object);
}
}   // namespace f4m_140e96790

// @f4 0x140e967b0
// PlayerAddicted::UnregisterSink   playercharacter.cpp:698
namespace f4m_140e967c0 {
struct Object;
struct Owner;
Owner* PlayerAddicted_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_24(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void PlayerAddicted_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_24(PlayerAddicted_QEventSource(object), object);
}
}   // namespace f4m_140e967c0

// @f4 0x140e967e0
// PlayerAddicted::NotifyOfPlayerAddicted   playercharacter.cpp:698
namespace f4m_140e967f0 {
void* PlayerAddicted_QEventSource();
void BSTEventSource_Notify_23(void* apThis, void** apValue);

void PlayerAddicted_NotifyOfPlayerAddicted(void* apValue)
{
	void* pValue = apValue;
	BSTEventSource_Notify_23(PlayerAddicted_QEventSource(), &pValue);
}
}   // namespace f4m_140e967f0

// @f4 0x140e96810
// PlayerDifficultySettingChanged::RegisterSink   playercharacter.cpp:699
namespace f4m_140e96820 {
struct Object;
struct Owner;
Owner* PlayerDifficultySettingChanged_QEventSource(Object* object);
void BSTEventSource_RegisterSink_25(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void PlayerDifficultySettingChanged_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_25(PlayerDifficultySettingChanged_QEventSource(object), object);
}
}   // namespace f4m_140e96820

// @f4 0x140e96840
// PlayerDifficultySettingChanged::UnregisterSink   playercharacter.cpp:699
namespace f4m_140e96850 {
struct Object;
struct Owner;
Owner* PlayerDifficultySettingChanged_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_25(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void PlayerDifficultySettingChanged_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_25(PlayerDifficultySettingChanged_QEventSource(object), object);
}
}   // namespace f4m_140e96850

// @f4 0x140e968a0
// PlayerInDialogueChanged::RegisterSink   playercharacter.cpp:700
namespace f4m_140e968b0 {
struct Object;
struct Owner;
Owner* PlayerInDialogueChanged_QEventSource(Object* object);
void BSTEventSource_RegisterSink_26(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void PlayerInDialogueChanged_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_26(PlayerInDialogueChanged_QEventSource(object), object);
}
}   // namespace f4m_140e968b0

// @f4 0x140e968d0
// PlayerInDialogueChanged::UnregisterSink   playercharacter.cpp:700
namespace f4m_140e968e0 {
struct Object;
struct Owner;
Owner* PlayerInDialogueChanged_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_26(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void PlayerInDialogueChanged_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_26(PlayerInDialogueChanged_QEventSource(object), object);
}
}   // namespace f4m_140e968e0

// @f4 0x140e96900
// PlayerInDialogueChanged::NotifyOfPlayerInDialogueChanged   playercharacter.cpp:700
namespace f4m_140e96910 {
class ByteHandler;
ByteHandler* PlayerInDialogueChanged_QEventSource();                                 // the handler
void* BSTEventSource_Notify_25(ByteHandler* handler, uint8_t* value);    // passes it the byte

// src: the function's name is not known. Passes the byte argument (by address) to the handler from PlayerInDialogueChanged_QEventSource.
void* PlayerInDialogueChanged_NotifyOfPlayerInDialogueChanged(uint8_t value)
{
    uint8_t copy = value;
    return BSTEventSource_Notify_25(PlayerInDialogueChanged_QEventSource(), &copy);
}
}   // namespace f4m_140e96910

// @f4 0x140e96930
// PlayerLifeStateChanged::RegisterSink   playercharacter.cpp:701
namespace f4m_140e96940 {
struct Object;
struct Owner;
Owner* PlayerLifeStateChanged_QEventSource(Object* object);
void BSTEventSource_RegisterSink_27(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void PlayerLifeStateChanged_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_27(PlayerLifeStateChanged_QEventSource(object), object);
}
}   // namespace f4m_140e96940

// @f4 0x140e96960
// PlayerLifeStateChanged::UnregisterSink   playercharacter.cpp:701
namespace f4m_140e96970 {
struct Object;
struct Owner;
Owner* PlayerLifeStateChanged_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_27(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void PlayerLifeStateChanged_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_27(PlayerLifeStateChanged_QEventSource(object), object);
}
}   // namespace f4m_140e96970

// @f4 0x140e96990
// PlayerLifeStateChanged::NotifyOfPlayerLifeStateChanged   playercharacter.cpp:701
namespace f4m_140e969a0 {
void* PlayerLifeStateChanged_QEventSource();
void BSTEventSource_Notify_26(void* apThis, int* apValue);

void PlayerLifeStateChanged_NotifyOfPlayerLifeStateChanged(int aiValue)
{
	int iValue = aiValue;
	BSTEventSource_Notify_26(PlayerLifeStateChanged_QEventSource(), &iValue);
}
}   // namespace f4m_140e969a0

// @f4 0x140e969c0
// PoisonedWeapon::RegisterSink   playercharacter.cpp:702
namespace f4m_140e969d0 {
struct Object;
struct Owner;
Owner* PoisonedWeapon_QEventSource(Object* object);
void BSTEventSource_RegisterSink_28(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void PoisonedWeapon_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_28(PoisonedWeapon_QEventSource(object), object);
}
}   // namespace f4m_140e969d0

// @f4 0x140e969f0
// PoisonedWeapon::UnregisterSink   playercharacter.cpp:702
namespace f4m_140e96a00 {
struct Object;
struct Owner;
Owner* PoisonedWeapon_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_28(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void PoisonedWeapon_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_28(PoisonedWeapon_QEventSource(object), object);
}
}   // namespace f4m_140e96a00

// @f4 0x140e96a20
// PoisonedWeapon::NotifyOfPoisonedWeapon   playercharacter.cpp:702
namespace f4m_140e96a30 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* PoisonedWeapon_QEventSource();
void BSTEventSource_Notify_27(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void PoisonedWeapon_NotifyOfPoisonedWeapon()
{
    Scratch scratch;
    BSTEventSource_Notify_27(PoisonedWeapon_QEventSource(), &scratch);
}
}   // namespace f4m_140e96a30

// @f4 0x140e96a50
// RelationshipChange::RegisterSink   playercharacter.cpp:703
namespace f4m_140e96a60 {
struct Object;
struct Owner;
Owner* RelationshipChange_QEventSource(Object* object);
void BSTEventSource_RegisterSink_29(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void RelationshipChange_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_29(RelationshipChange_QEventSource(object), object);
}
}   // namespace f4m_140e96a60

// @f4 0x140e96a80
// RelationshipChange::UnregisterSink   playercharacter.cpp:703
namespace f4m_140e96a90 {
struct Object;
struct Owner;
Owner* RelationshipChange_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_29(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void RelationshipChange_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_29(RelationshipChange_QEventSource(object), object);
}
}   // namespace f4m_140e96a90

// @f4 0x140e96ae0
// RicochetHit::RegisterSink   playercharacter.cpp:704
namespace f4m_140e96af0 {
struct Object;
struct Owner;
Owner* RicochetHit_QEventSource(Object* object);
void BSTEventSource_RegisterSink_30(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void RicochetHit_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_30(RicochetHit_QEventSource(object), object);
}
}   // namespace f4m_140e96af0

// @f4 0x140e96b10
// RicochetHit::UnregisterSink   playercharacter.cpp:704
namespace f4m_140e96b20 {
struct Object;
struct Owner;
Owner* RicochetHit_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_30(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void RicochetHit_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_30(RicochetHit_QEventSource(object), object);
}
}   // namespace f4m_140e96b20

// @f4 0x140e96b40
// RicochetHit::NotifyOfRicochetHit   playercharacter.cpp:704
namespace f4m_140e96b50 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* RicochetHit_QEventSource();
void BSTEventSource_Notify_29(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void RicochetHit_NotifyOfRicochetHit()
{
    Scratch scratch;
    BSTEventSource_Notify_29(RicochetHit_QEventSource(), &scratch);
}
}   // namespace f4m_140e96b50

// @f4 0x140e96b70
// SandmanKill::RegisterSink   playercharacter.cpp:705
namespace f4m_140e96b80 {
struct Object;
struct Owner;
Owner* SandmanKill_QEventSource(Object* object);
void BSTEventSource_RegisterSink_31(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void SandmanKill_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_31(SandmanKill_QEventSource(object), object);
}
}   // namespace f4m_140e96b80

// @f4 0x140e96ba0
// SandmanKill::UnregisterSink   playercharacter.cpp:705
namespace f4m_140e96bb0 {
struct Object;
struct Owner;
Owner* SandmanKill_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_31(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void SandmanKill_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_31(SandmanKill_QEventSource(object), object);
}
}   // namespace f4m_140e96bb0

// @f4 0x140e96bd0
// SandmanKill::NotifyOfSandmanKill   playercharacter.cpp:705
namespace f4m_140e96be0 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* SandmanKill_QEventSource();
void BSTEventSource_Notify_30(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void SandmanKill_NotifyOfSandmanKill()
{
    Scratch scratch;
    BSTEventSource_Notify_30(SandmanKill_QEventSource(), &scratch);
}
}   // namespace f4m_140e96be0

// @f4 0x140e96c00
// SpeechChallengeSucceeded::RegisterSink   playercharacter.cpp:706
namespace f4m_140e96c10 {
struct Object;
struct Owner;
Owner* SpeechChallengeSucceeded_QEventSource(Object* object);
void BSTEventSource_RegisterSink_32(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void SpeechChallengeSucceeded_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_32(SpeechChallengeSucceeded_QEventSource(object), object);
}
}   // namespace f4m_140e96c10

// @f4 0x140e96c30
// SpeechChallengeSucceeded::UnregisterSink   playercharacter.cpp:706
namespace f4m_140e96c40 {
struct Object;
struct Owner;
Owner* SpeechChallengeSucceeded_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_32(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void SpeechChallengeSucceeded_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_32(SpeechChallengeSucceeded_QEventSource(object), object);
}
}   // namespace f4m_140e96c40

// @f4 0x140e96c60
// SpeechChallengeSucceeded::NotifyOfSpeechChallengeSucceeded   playercharacter.cpp:706
namespace f4m_140e96c70 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* SpeechChallengeSucceeded_QEventSource();
void BSTEventSource_Notify_31(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void SpeechChallengeSucceeded_NotifyOfSpeechChallengeSucceeded()
{
    Scratch scratch;
    BSTEventSource_Notify_31(SpeechChallengeSucceeded_QEventSource(), &scratch);
}
}   // namespace f4m_140e96c70

// @f4 0x140e96c90
// TerminalHacked::RegisterSink   playercharacter.cpp:707
namespace f4m_140e96ca0 {
struct Object;
struct Owner;
Owner* TerminalHacked_QEventSource(Object* object);
void BSTEventSource_RegisterSink_33(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TerminalHacked_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_33(TerminalHacked_QEventSource(object), object);
}
}   // namespace f4m_140e96ca0

// @f4 0x140e96cc0
// TerminalHacked::UnregisterSink   playercharacter.cpp:707
namespace f4m_140e96cd0 {
struct Object;
struct Owner;
Owner* TerminalHacked_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_33(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TerminalHacked_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_33(TerminalHacked_QEventSource(object), object);
}
}   // namespace f4m_140e96cd0

// @f4 0x140e96d20
// WeaponAttack::RegisterSink   playercharacter.cpp:708
namespace f4m_140e96d30 {
struct Object;
struct Owner;
Owner* WeaponAttack_QEventSource(Object* object);
void BSTEventSource_RegisterSink_34(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void WeaponAttack_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_34(WeaponAttack_QEventSource(object), object);
}
}   // namespace f4m_140e96d30

// @f4 0x140e96d50
// WeaponAttack::UnregisterSink   playercharacter.cpp:708
namespace f4m_140e96d60 {
struct Object;
struct Owner;
Owner* WeaponAttack_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_34(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void WeaponAttack_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_34(WeaponAttack_QEventSource(object), object);
}
}   // namespace f4m_140e96d60

// @f4 0x140e96d80
// WeaponAttack::NotifyOfWeaponAttack   playercharacter.cpp:708
namespace f4m_140e96d90 {
void* WeaponAttack_QEventSource();
void BSTEventSource_Notify_33(void* apThis, void** apValue);

void WeaponAttack_NotifyOfWeaponAttack(void* apValue)
{
	void* pValue = apValue;
	BSTEventSource_Notify_33(WeaponAttack_QEventSource(), &pValue);
}
}   // namespace f4m_140e96d90

// @f4 0x140e96db0
// TravelMarkerStateChange::RegisterSink   playercharacter.cpp:721
namespace f4m_140e96dc0 {
struct Object;
struct Owner;
Owner* TravelMarkerStateChange_QEventSource(Object* object);
void BSTEventSource_RegisterSink_35(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TravelMarkerStateChange_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_35(TravelMarkerStateChange_QEventSource(object), object);
}
}   // namespace f4m_140e96dc0

// @f4 0x140e96de0
// TravelMarkerStateChange::UnregisterSink   playercharacter.cpp:726
namespace f4m_140e96df0 {
struct Object;
struct Owner;
Owner* TravelMarkerStateChange_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_35(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TravelMarkerStateChange_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_35(TravelMarkerStateChange_QEventSource(object), object);
}
}   // namespace f4m_140e96df0

// @f4 0x140e96e50
// FirstThirdPersonSwitch::RegisterForEvent   playercharacter.cpp:772
namespace f4m_140e96e60 {
struct Object;
struct Owner;
Owner* FirstThirdPersonSwitch_QEventSource(Object* object);
void BSTEventSource_RegisterSink_36(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FirstThirdPersonSwitch_RegisterForEvent(Object* object)
{
    BSTEventSource_RegisterSink_36(FirstThirdPersonSwitch_QEventSource(object), object);
}
}   // namespace f4m_140e96e60

// @f4 0x140e96e80
// FirstThirdPersonSwitch::UnregisterForEvent   playercharacter.cpp:777
namespace f4m_140e96e90 {
struct Object;
struct Owner;
Owner* FirstThirdPersonSwitch_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_36(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FirstThirdPersonSwitch_UnregisterForEvent(Object* object)
{
    BSTEventSource_UnregisterSink_36(FirstThirdPersonSwitch_QEventSource(object), object);
}
}   // namespace f4m_140e96e90

// @f4 0x140e96eb0
// PlayerActiveEffectChanged::RegisterSink   playercharacter.cpp:802
namespace f4m_140e96ec0 {
struct Object;
struct Owner;
Owner* PlayerActiveEffectChanged_QEventSource(Object* object);
void BSTEventSource_RegisterSink_37(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void PlayerActiveEffectChanged_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_37(PlayerActiveEffectChanged_QEventSource(object), object);
}
}   // namespace f4m_140e96ec0

// @f4 0x140e96ee0
// PlayerActiveEffectChanged::UnregisterSink   playercharacter.cpp:807
namespace f4m_140e96ef0 {
struct Manager_140e96ef0;
struct Object_140e96ef0;

Manager_140e96ef0* PlayerActiveEffectChanged_QEventSource();                                     // the manager singleton
void               BSTEventSource_UnregisterSink_37(Manager_140e96ef0* manager, Object_140e96ef0* object);

// Hands the object to the manager.
void PlayerActiveEffectChanged_UnregisterSink(Object_140e96ef0* object)
{
    BSTEventSource_UnregisterSink_37(PlayerActiveEffectChanged_QEventSource(), object);
}
}   // namespace f4m_140e96ef0

// @f4 0x140e971e0
// PLAYER_TARGET_LOC::LoadData   playercharacter.cpp:16787
namespace f4m_140e971f0 {
class TESWorldSpace:public TESForm{};TESForm* TESForm_GetFormByNumericID(unsigned);struct Point{float x,y,z;};struct Buffer{void BGSLoadGameBuffer_LoadDataEndian(void*,unsigned,unsigned);void BGSLoadGameBuffer_LoadFormID(unsigned*);void BGSLoadGameBuffer_LoadFormID_2(unsigned*);};
struct Object{TESWorldSpace* world;void* field8;void* field10;Point field18,field24;void* field30;void* field38;void* field40;unsigned field48,field4c,field50;unsigned char field54,field55,field56,field57;bool enabled;void PLAYER_TARGET_LOC_LoadData(Buffer*);};
void Object::PLAYER_TARGET_LOC_LoadData(Buffer* b){b->BGSLoadGameBuffer_LoadDataEndian(&enabled,1,1);if(enabled){unsigned id=0;b->BGSLoadGameBuffer_LoadFormID(&id);world=dynamic_cast<TESWorldSpace*>(TESForm_GetFormByNumericID(id));b->BGSLoadGameBuffer_LoadDataEndian(&field18,12,4);b->BGSLoadGameBuffer_LoadDataEndian(&field24,12,4);b->BGSLoadGameBuffer_LoadFormID_2(&field48);b->BGSLoadGameBuffer_LoadFormID_2(&field4c);b->BGSLoadGameBuffer_LoadDataEndian(&field54,1,1);b->BGSLoadGameBuffer_LoadDataEndian(&field55,1,1);b->BGSLoadGameBuffer_LoadDataEndian(&field56,1,1);b->BGSLoadGameBuffer_LoadDataEndian(&field57,1,1);}}
}   // namespace f4m_140e971f0

// @f4 0x140e97300
// PlayerCharacterQuestEvent::RegisterSink   playercharacter.cpp:747
namespace f4m_140e97310 {
struct Object;
struct Owner;
Owner* PlayerCharacterQuestEvent_QEventSource(Object* object);
void BSTEventSource_RegisterSink_38(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void PlayerCharacterQuestEvent_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink_38(PlayerCharacterQuestEvent_QEventSource(object), object);
}
}   // namespace f4m_140e97310

// @f4 0x140e97330
// PlayerCharacterQuestEvent::UnregisterSink   playercharacter.cpp:752
namespace f4m_140e97340 {
struct Object;
struct Owner;
Owner* PlayerCharacterQuestEvent_QEventSource(Object* object);
void BSTEventSource_UnregisterSink_38(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void PlayerCharacterQuestEvent_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink_38(PlayerCharacterQuestEvent_QEventSource(object), object);
}
}   // namespace f4m_140e97340

// @f4 0x140e99510
// PlayerCharacter::IsSleepingorResting   playercharacter.cpp:4934
namespace f4m_140e99520 {
struct Object_140e99520
{
    bool PlayerCharacter_IsSleepingorResting() const;

    uint8_t unk00[0xB6C];
    uint32_t value; // 0xB6C
};

// Whether the field is set.
bool Object_140e99520::PlayerCharacter_IsSleepingorResting() const
{
    return value ? true : false;
}
}   // namespace f4m_140e99520

// @f4 0x140e996c0
// PlayerCharacter::InterruptSleep   playercharacter.cpp:4990
namespace f4m_140e996d0 {
extern unsigned char bSleepInterruptedS;
void PlayerCharacter_WakeUp();

void PlayerCharacter_InterruptSleep()
{
    bSleepInterruptedS = 1;
    PlayerCharacter_WakeUp();
}
}   // namespace f4m_140e996d0

// @f4 0x140e9a4b0
// PlayerCharacter::GetInventoryEncumbrance   playercharacter.cpp:1284
namespace f4m_140e9a4c0 {
class TESObjectREFR {
public:
    float GetCarryWeight();
};

extern "C" {
float TESObjectREFR_GetWeightInContainer(TESObjectREFR* a);
}

void PlayerCharacter_GetInventoryEncumbrance(TESObjectREFR* a1, float* currentWeightOut, float* carryWeightOut)
{
    *carryWeightOut = a1->GetCarryWeight();
    *currentWeightOut = TESObjectREFR_GetWeightInContainer(a1);
}
}   // namespace f4m_140e9a4c0

// @f4 0x140e9c050
// PlayerCharacter::CreateInventoryList   playercharacter.cpp:1193
namespace f4m_140e9c060 {
extern void* DAT_145a5fc90;
void TESObjectREFR_CreateInventoryList();
void FavoritesManager_RegisterPlayer(void*);

void PlayerCharacter_CreateInventoryList()
{
    TESObjectREFR_CreateInventoryList();
    FavoritesManager_RegisterPlayer(DAT_145a5fc90);
}
}   // namespace f4m_140e9c060

// @f4 0x140e9c070
// PlayerCharacter::DestroyInventoryList   playercharacter.cpp:1200
namespace f4m_140e9c080 {
extern void* DAT_145a5fc90;
void TESObjectREFR_DestroyInventoryList(void*);
void FavoritesManager_UnregisterPlayer(void*);

void PlayerCharacter_DestroyInventoryList(void* apArg1)
{
    if (DAT_145a5fc90 != 0)
    {
        FavoritesManager_UnregisterPlayer(DAT_145a5fc90);
    }
    TESObjectREFR_DestroyInventoryList(apArg1);
}
}   // namespace f4m_140e9c080

// @f4 0x140e9c0a0
// PlayerCharacter::SetActorStartingPosition   playercharacter.cpp:1215
namespace f4m_140e9c0b0 {
// Does nothing (an empty override or callback).
void PlayerCharacter_SetActorStartingPosition()
{
}
}   // namespace f4m_140e9c0b0

// @f4 0x140e9c1c0
// PlayerCharacter::HasRequestedPositionPlayer   playercharacter.cpp:1381
namespace f4m_140e9c1d0 {
// src: reasoned - read byte at offset 0x940
unsigned char PlayerCharacter_HasRequestedPositionPlayer(void* self)
{
    return *(unsigned char*)((char*)self + 0x940);
}
}   // namespace f4m_140e9c1d0

// @f4 0x140e9e480
// PlayerCharacter::UpdateHeadingAndLooking   playercharacter.cpp:3845
namespace f4m_140e9e490 {
extern void* DAT_1458e2a30;
void PlayerCharacter_UpdateDialogueRotation(void*);
void PlayerCharacter_TryDialogueCamera(void*, int, int);
void VATS_Update(void*);

void PlayerCharacter_UpdateHeadingAndLooking(void* apArg1)
{
    VATS_Update(DAT_1458e2a30);
    PlayerCharacter_TryDialogueCamera(apArg1, 0, 0);
    PlayerCharacter_UpdateDialogueRotation(apArg1);
}
}   // namespace f4m_140e9e490

// @f4 0x140e9ec30
// PlayerCharacter::UpdateAlpha   playercharacter.cpp:3945
namespace f4m_140e9ec40 {
extern float DAT_14372d7d8; // the minimum value

void    Actor_UpdateAlpha(void* player);
int32_t AIProcess_GetFadeState(void* state);

// src: RTTI
class PlayerCharacter
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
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
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void Unk140();
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void Unk155();
    virtual void Unk156();
    virtual void Unk157();
    virtual void Unk158();
    virtual void Unk159();
    virtual void Unk160();
    virtual void Unk161();
    virtual void Unk162();
    virtual void Unk163();
    virtual void Unk164();
    virtual void Unk165();
    virtual void Unk166();
    virtual void Unk167();
    virtual void Unk168();
    virtual void Unk169();
    virtual void Unk170();
    virtual void Unk171();
    virtual void Unk172();
    virtual void Unk173();
    virtual void Unk174();
    virtual void Unk175();
    virtual void Unk176();
    virtual void Unk177();
    virtual void Unk178();
    virtual void Unk179();
    virtual void Unk180();
    virtual void Unk181();
    virtual void Unk182();
    virtual void Unk183();
    virtual void Unk184();
    virtual void Unk185();
    virtual void Unk186();
    virtual void Unk187();
    virtual void Unk188();
    virtual void Unk189();
    virtual void Unk190();
    virtual void Unk191();
    virtual void Unk192();
    virtual void Unk193();
    virtual void Unk194();
    virtual void Unk195();
    virtual void Unk196();
    virtual void Unk197();
    virtual void Unk198();
    virtual void Unk199();
    virtual void Unk200();
    virtual void Unk201();
    virtual void Unk202();
    virtual void Unk203();
    virtual void Unk204();
    virtual void Unk205();
    virtual void Unk206();
    virtual void Unk207();
    virtual void Unk208();
    virtual void Unk209();
    virtual void Unk210();
    virtual void Unk211();
    virtual void Unk212();
    virtual void Unk213();
    virtual void Unk214();
    virtual void Unk215();
    virtual void Unk216();
    virtual void Unk217();
    virtual void Unk218();
    virtual void Unk219();
    virtual void Unk220();
    virtual void Unk221();
    virtual void Unk222();
    virtual void Unk223();
    virtual void Unk224();
    virtual void Unk225();
    virtual void Unk226();
    virtual void Unk227();
    virtual void Unk228();
    virtual void Unk229();
    virtual void Unk230();
    virtual void Unk231();
    virtual void Unk232();
    virtual void Unk233();
    virtual void Unk234();
    virtual void Unk235();
    virtual void Unk236();
    virtual void Unk237();
    virtual void Unk238();
    virtual void Unk239();
    virtual void Unk240();
    virtual void Unk241();
    virtual void Unk242();
    virtual void Unk243();
    virtual void Unk244();
    virtual void Unk245();
    virtual void Unk246();
    virtual void Unk247();
    virtual void Unk248();
    virtual void Unk249();
    virtual void Unk250();
    virtual void  PlayerCharacter_UpdateAlpha();      // slot 251
    virtual void  SetValue(float value); // slot 252
    virtual float GetValue();            // slot 253

    uint8_t unk008[0x2F8];
    void*   state; // 0x300
};

// Virtual slot 251: refreshes, then (when the state allows) clamps the value to the minimum.
void PlayerCharacter::PlayerCharacter_UpdateAlpha()
{
    Actor_UpdateAlpha(this);
    if (AIProcess_GetFadeState(state) == 0)
    {
        float value = GetValue();
        if (!(value >= DAT_14372d7d8))
            value = DAT_14372d7d8;
        SetValue(value);
    }
}
}   // namespace f4m_140e9ec40

// @f4 0x140e9fd10
// PlayerCharacter::Setup3rdPerson3D   playercharacter.cpp:5882
namespace f4m_140e9fd20 {
extern "C" void PlayerCamera_Init3rdPersonCamera3D(void* a, void* b);
extern "C" void* DAT_1458ceb28;

struct Vtbl_140e9fd20 {
    uint8_t unk00[0x168];
    void* (__fastcall* fn168)(void* self, uint8_t flag);
};

struct Obj_140e9fd20 {
    Vtbl_140e9fd20* vtable;
};

extern "C" void PlayerCharacter_Setup3rdPerson3D(void* a, Obj_140e9fd20* obj, uint8_t flag)
{
    if (obj == nullptr) {
        return;
    }
    if (flag) {
        obj->vtable->fn168(obj, 1);
    }
    PlayerCamera_Init3rdPersonCamera3D(DAT_1458ceb28, obj);
}
}   // namespace f4m_140e9fd20

// @f4 0x140e9fe80
// PlayerCharacter::Get3D   playercharacter.cpp:6884
namespace f4m_140e9fe90 {
struct PlayerCharacter;

// src: reasoned name — the object's virtual table.
struct PlayerVtbl
{
    void* pad[0x8e];
    bool (*fn)(PlayerCharacter*);
};

// src: RTTI (PlayerCharacter)
struct PlayerCharacter
{
    PlayerVtbl* m_vtable;                // 0x00
    uint8_t pad[0xb78 - 0x08];
    void* m_b78;                         // 0xb78
};

// src: reasoned name — resolves an actor's current 3D data.
extern "C" void* TESObjectREFR_Get3D(void* self) throw();

void* PlayerCharacter_Get3D(PlayerCharacter* self)
{
    if (!self->m_vtable->fn(self))
    {
        if (self->m_b78 != NULL)
            return self->m_b78;
    }
    return TESObjectREFR_Get3D(self);
}
}   // namespace f4m_140e9fe90

// @f4 0x140e9fec0
// PlayerCharacter::GetCurrent3D   playercharacter.cpp:6904
namespace f4m_140e9fed0 {
// The part of the object's virtual table this routine reaches.  src: reasoned name
struct SelfVtbl
{
    char pad000[0x470];
    bool (*m_pfn470)(void* aSelf);  // 0x470
};

// The object.  src: reasoned name
struct Self
{
    SelfVtbl* m_pVtbl;  // 0x00
    char pad008[0xb70];
    void* m_pB78;       // 0xb78
};

// Returns the current input target.  src: reasoned name
extern "C" void* TESObjectREFR_Get3D(void* aSelf);

// Returns the current target when the object is ready, otherwise the stored one.
// src: reasoned name
void* PlayerCharacter_GetCurrent3D(Self* self)
{
    if (!self->m_pVtbl->m_pfn470(self))
        return self->m_pB78;

    return TESObjectREFR_Get3D(self);
}
}   // namespace f4m_140e9fed0

// @f4 0x140e9ff00
// PlayerCharacter::Get3D   playercharacter.cpp:6895
namespace f4m_140e9ff10 {
// Reasoned: the cached object at 0xb78, or the computed one.
struct FUN_140e9ff10_Object
{
    void* TESObjectREFR_Get3D();
    void* PlayerCharacter_Get3D_2(bool cached);

    uint8_t unk000[0xb78];
    void*   cache; // 0xb78
};

void* FUN_140e9ff10_Object::PlayerCharacter_Get3D_2(bool cached)
{
    if (cached)
        return cache;
    return TESObjectREFR_Get3D();
}
}   // namespace f4m_140e9ff10

// @f4 0x140ea0620
// PlayerCharacter::UpdatePlayer3d   playercharacter.cpp:6618
namespace f4m_140ea0630 {
struct Inner_140ea0630;
void AIProcess_Update3dModel(Inner_140ea0630* inner, void* owner, bool flag);

struct Owner_140ea0630 {
    char pad[0x300];
    Inner_140ea0630* inner;
};

void PlayerCharacter_UpdatePlayer3d(Owner_140ea0630* self) {
    AIProcess_Update3dModel(self->inner, self, true);
}
}   // namespace f4m_140ea0630

// @f4 0x140ea0640
// PlayerCharacter::SetRefraction   playercharacter.cpp:10291
namespace f4m_140ea0650 {
// addr: 0x140ea0650
// src: PC_PDB_2019 0x140ea0650
// src: public symbol name, PC_PDB_2019 0x140ea0650

class NiAVObject_140ea0650;

class ExtraDataList_140ea0650
{
public:
    // ExtraDataList::SetRefractionPropertyExtra
    void ExtraDataList_SetRefractionPropertyExtra(bool abEnable, float afPower);
};

class AIProcess_140ea0650
{
public:
    // AIProcess::GetScriptRefractionPower
    float AIProcess_GetScriptRefractionPower() const;
};

class PipboyManager_140ea0650
{
public:
    // PipboyManager::QPipboyActive
    bool PipboyManager_QPipboyActive() const;
    // PipboyManager::RefreshPipboyRenderSurface
    void PipboyManager_RefreshPipboyRenderSurface();
};

// BSLightingShaderProperty::SetRefractionRecurse
void BSLightingShaderProperty_SetRefractionRecurse(NiAVObject_140ea0650* apObject, bool abEnable, float afPower, bool abFirst);

extern PipboyManager_140ea0650* DAT_1459d9dd0;

// PlayerCharacter
class PlayerCharacter_140ea0650
{
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    // Get3D
    virtual NiAVObject_140ea0650* v139(bool abFirstPerson) const;

    char pad_0008[0xF8];
    ExtraDataList_140ea0650* extraList;      // 0x100
    char pad_0108[0x1F8];
    AIProcess_140ea0650* currentProcess;     // 0x300

    // PlayerCharacter::SetRefraction
    void PlayerCharacter_SetRefraction(bool abEnable, float afRefractionPower);
};

void PlayerCharacter_140ea0650::PlayerCharacter_SetRefraction(bool abEnable, float afRefractionPower)
{
    float fPower = afRefractionPower;
    if (abEnable && !(afRefractionPower > 0.0f) && currentProcess)
        fPower = currentProcess->AIProcess_GetScriptRefractionPower();
    bool bEnable = abEnable;
    if (abEnable && !(fPower > 0.0f))
        bEnable = false;
    BSLightingShaderProperty_SetRefractionRecurse(v139(true), bEnable, fPower, true);
    BSLightingShaderProperty_SetRefractionRecurse(v139(false), bEnable, fPower, true);
    extraList->ExtraDataList_SetRefractionPropertyExtra(bEnable, afRefractionPower);
    if (DAT_1459d9dd0->PipboyManager_QPipboyActive())
        DAT_1459d9dd0->PipboyManager_RefreshPipboyRenderSurface();
}
}   // namespace f4m_140ea0650

// @f4 0x140ea0b00
// PlayerCharacter::SetLastKnownGoodPosition   playercharacter.cpp:4029
namespace f4m_140ea0b10 {
// src: PC_PDB_2019 0x140ea0b10

class TESForm {
public:
};

class TESWorldSpace : public TESForm {
public:
};

class TESObjectCELL : public TESForm {
public:
    char pad_00[0x40];
    unsigned char cCellFlags;
    char pad_41[0xc8 - 0x41];
    TESWorldSpace* pWorldSpace;      // +0xc8

    bool IsInteriorCell() const throw() { return (cCellFlags & 1) != 0; }
    TESWorldSpace* GetWorldSpace() const throw() { return IsInteriorCell() ? 0 : pWorldSpace; }
};

struct __declspec(align(16)) NiPoint3A {
    union {
        struct { float x, y, z; };
        __m128 m;
    };
    NiPoint3A& operator=(const NiPoint3A& o) throw() { m = o.m; return *this; }
};

struct BSHandleRefObject {
    virtual ~BSHandleRefObject() throw();
    virtual void DeleteThis() throw();
    volatile long m_refCount;

    void IncRef() throw() { _InterlockedIncrement(&m_refCount); }
    void DecRef() throw() {
        if (((_InterlockedExchangeAdd(&m_refCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw() {
        if (m_pObject)
            m_pObject->DecRef();
    }
    NiPointer& operator=(T* pNew) throw() {
        if (m_pObject != pNew) {
            T* pOld = m_pObject;
            if (pNew)
                pNew->IncRef();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }
    T* operator->() const throw() { return m_pObject; }
    operator T*() const throw() { return m_pObject; }
};

class Actor {
public:
    char pad_00[0x20];
    BSHandleRefObject m_refObj;      // +0x20
    char pad_30[0xb8 - 0x30];
    TESObjectCELL* pParentCell;      // +0xb8
    char pad_c0[0xd0 - 0xc0];
    NiPoint3A kLocation;             // +0xd0

    void IncRef() throw() { m_refObj.IncRef(); }
    void DecRef() throw() { m_refObj.DecRef(); }
    bool GetMount(NiPointer<Actor>& apMount) const throw();
};

class PlayerCharacter : public Actor {
public:
    char pad_e0[0x700 - 0xe0];
    NiPoint3A LastKnownGoodPosition; // +0x700
    char pad_710[0xc20 - 0x710];
    TESForm* pLastKnownGoodLocation; // +0xc20
    char pad_c28[3600 - 0xc28];

    void SetLastKnownGoodPosition();
};

// src: PC_PDB_2019 0x140ea0b10
void PlayerCharacter::SetLastKnownGoodPosition()
{
    NiPointer<Actor> spactorToMove;
    if (!GetMount(spactorToMove))
        spactorToMove = this;

    LastKnownGoodPosition = spactorToMove->kLocation;

    if (spactorToMove->pParentCell && spactorToMove->pParentCell->GetWorldSpace())
        pLastKnownGoodLocation = spactorToMove->pParentCell->GetWorldSpace();
    else
        pLastKnownGoodLocation = spactorToMove->pParentCell;
}
}   // namespace f4m_140ea0b10

// @f4 0x140ea0bf0
// PlayerCharacter::GetBiped   playercharacter.cpp:6850
namespace f4m_140ea0c00 {
// The player's biped: the first-person one when the player is not visible in third person and has one, otherwise the
// actor's own.
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.

// src: RTTI (BipedAnim)
class BipedAnim;

// src: CommonLibF4 BSTSmartPointer.h (one pointer)
template <class T>
class BSTSmartPointer
{
public:
    T* get() const { return _ptr; }

    T* _ptr;
};

// src: RTTI (TESObjectREFR); slots 00-8D named by their offset, Is3rdPersonVisible (8E) after CommonLibF4 TESObjectREFRs.h
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void unknown0D8();
    virtual void unknown0E0();
    virtual void unknown0E8();
    virtual void unknown0F0();
    virtual void unknown0F8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1A0();
    virtual void unknown1A8();
    virtual void unknown1B0();
    virtual void unknown1B8();
    virtual void unknown1C0();
    virtual void unknown1C8();
    virtual void unknown1D0();
    virtual void unknown1D8();
    virtual void unknown1E0();
    virtual void unknown1E8();
    virtual void unknown1F0();
    virtual void unknown1F8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2A0();
    virtual void unknown2A8();
    virtual void unknown2B0();
    virtual void unknown2B8();
    virtual void unknown2C0();
    virtual void unknown2C8();
    virtual void unknown2D0();
    virtual void unknown2D8();
    virtual void unknown2E0();
    virtual void unknown2E8();
    virtual void unknown2F0();
    virtual void unknown2F8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3A0();
    virtual void unknown3A8();
    virtual void unknown3B0();
    virtual void unknown3B8();
    virtual void unknown3C0();
    virtual void unknown3C8();
    virtual void unknown3D0();
    virtual void unknown3D8();
    virtual void unknown3E0();
    virtual void unknown3E8();
    virtual void unknown3F0();
    virtual void unknown3F8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual bool Is3rdPersonVisible() const;
};

// src: RTTI (Actor; TESObjectREFR first)
class Actor : public TESObjectREFR
{
public:
    const BSTSmartPointer<BipedAnim>& Actor_GetBiped() const;   // Actor::GetBiped() (src: CommonLibF4 TESObjectREFRs.h, slot A2)
};

// src: RTTI (PlayerCharacter; Actor first), firstPersonBipedAnim after CommonLibF4 PlayerCharacter.h
class PlayerCharacter : public Actor
{
public:
    const BSTSmartPointer<BipedAnim>& GetBiped() const;   // src: CommonLibF4 TESObjectREFRs.h (TESObjectREFR slot A2; vtable from the f4decomp symbol map)

    unsigned char unknown008[0xB68];
    BSTSmartPointer<BipedAnim> firstPersonBipedAnim;   // B70
};

const BSTSmartPointer<BipedAnim>& PlayerCharacter::GetBiped() const
{
    if (!Is3rdPersonVisible() && firstPersonBipedAnim.get())
        return firstPersonBipedAnim;
    return Actor_GetBiped();
}
}   // namespace f4m_140ea0c00

// @f4 0x140ea0c30
// PlayerCharacter::GetCurrentBiped   playercharacter.cpp:6862
namespace f4m_140ea0c40 {
extern "C" void PlayerCharacter_GetCurrentBiped(void* self)
{
    uint8_t* obj = reinterpret_cast<uint8_t*>(self);
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef bool (*Func470)(void*);
    bool result = reinterpret_cast<Func470>(vtable[0x470 / 8])(obj);
    typedef void (*Func508)(void*, uint8_t);
    reinterpret_cast<Func508>(vtable[0x508 / 8])(obj, result ? 0 : 1);
}
}   // namespace f4m_140ea0c40

// @f4 0x140ea0c70
// PlayerCharacter::GetBiped   playercharacter.cpp:6869
namespace f4m_140ea0c80 {
// The player's biped: the first-person one when asked for it, otherwise the actor's own (Actor's version of the slot without the flag).
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.

// src: RTTI (BipedAnim)
class BipedAnim;

// src: CommonLibF4 BSTSmartPointer.h (one pointer)
template <class T>
class BSTSmartPointer
{
public:
    T* _ptr;
};

// src: RTTI (Actor)
class Actor
{
public:
    virtual ~Actor();

    const BSTSmartPointer<BipedAnim>& Actor_GetBiped() const;   // Actor::GetBiped() (src: CommonLibF4 TESObjectREFRs.h, slot A2)
};

// src: RTTI (PlayerCharacter; Actor first), firstPersonBipedAnim after CommonLibF4 PlayerCharacter.h
class PlayerCharacter : public Actor
{
public:
    const BSTSmartPointer<BipedAnim>& GetBiped(bool firstPerson) const;   // src: CommonLibF4 TESObjectREFRs.h (TESObjectREFR slot A1; vtable from the f4decomp symbol map)

    unsigned char unknown008[0xB68];
    BSTSmartPointer<BipedAnim> firstPersonBipedAnim;   // B70
};

const BSTSmartPointer<BipedAnim>& PlayerCharacter::GetBiped(bool firstPerson) const
{
    if (firstPerson)
        return firstPersonBipedAnim;
    return Actor_GetBiped();
}
}   // namespace f4m_140ea0c80

// @f4 0x140ea0c90
// PlayerCharacter::Is1stPersonBiped   playercharacter.cpp:6878
namespace f4m_140ea0ca0 {
struct TargetStruct
{
    uint8_t unk00[0xb70];
    void* unk1b0;
};

extern "C" bool PlayerCharacter_Is1stPersonBiped(TargetStruct* self, void** other)
{
    void* val = self->unk1b0;
    if (val != nullptr)
    {
        if (val == other[0])
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_140ea0ca0

// @f4 0x140ea0cb0
// PlayerCharacter::Show1stPerson   playercharacter.cpp:6937
namespace f4m_140ea0cc0 {
extern void* TaskQueueInterface_pInstance;
void TaskQueueInterface_QueueShow1stPerson(void*);

void PlayerCharacter_Show1stPerson()
{
    TaskQueueInterface_QueueShow1stPerson(TaskQueueInterface_pInstance);
}
}   // namespace f4m_140ea0cc0

// @f4 0x140ea0cd0
// PlayerCharacter::GetCurrentEyeLevel   playercharacter.cpp:16650
namespace f4m_140ea0ce0 {
struct Object_140ea0ce0
{
    void* vtable;
    uint8_t unk08[0xa8 - 0x08];
    float unka8;
    uint8_t unkac[0xd8 - 0xac];
    float unkd8;
};

extern "C" float Actor_GetCurrentEyeLevel(Object_140ea0ce0* actor);
extern "C" Object_140ea0ce0* Main_WorldRootCamera();

struct Vtable_140ea0ce0
{
    void* unk00[0x470 / sizeof(void*)];
    bool (*unk470)(Object_140ea0ce0* actor);
};

float PlayerCharacter_GetCurrentEyeLevel(Object_140ea0ce0* actor)
{
    Vtable_140ea0ce0* vtable = (Vtable_140ea0ce0*)actor->vtable;
    if (vtable->unk470(actor))
        return Actor_GetCurrentEyeLevel(actor);

    Object_140ea0ce0* other = Main_WorldRootCamera();
    return other->unka8 - actor->unkd8;
}
}   // namespace f4m_140ea0ce0

// @f4 0x140ea1230
// PlayerCharacter::PlayerSleep   playercharacter.cpp:5036
namespace f4m_140ea1240 {
class Actor;
class Calendar;
class MagicTarget;
class Main;
class PlayerCharacter;
class ProcessLists;
class Sky;
class Actor {
public:
    void RestoreHealth(float);
    void RestoreCondition(float);
    void InterruptCast(bool);
    void UpdateMagic(float);
};
class Calendar {
public:
    void Update(float);
    float GetTimeScale() const;
};
class MagicTarget {
public:
    void UpdateTarget(float);
};
class Main {
public:
    void HandlePlayerWaitSleep(float);
};
class PlayerCharacter {
public:
    void WakeUp();
    void PlayerSleep();
};
class ProcessLists {
public:
    enum LevelFlags {};
public:
    void UpdateNonHighActors(float, bool, ProcessLists::LevelFlags);
    void UpdateActorsMovementPlayerSleepWait(float) const;
    void UpdateLowProcessStaticGameTimeValues();
    float GetSystemTimeClock();
    void SetSystemTimeClock(float);
    void UpdateTheCrimeList();
    void RunActorUpdates(float, bool);
};
class Sky {
public:
    void Update(float);
};

extern uint32_t DAT_14371c398;
extern uint8_t * DAT_1458cee98;
extern uint8_t * DAT_1458d0ac0;
extern uint8_t * appMain;
extern int64_t tes_f;
extern uint32_t isecondsToSleepLow;
extern float DAT_145b5b6d0;

// src: PC_PDB_2019 0x140ea1240
void PlayerCharacter::PlayerSleep()
{
    uint8_t *self = (uint8_t *)this;
    uint32_t v1;
    uint8_t *v2;
    float v3;
    float v4;
    float v5;

    ((Actor *)((uint8_t *)self))->InterruptCast(false);
    v1 = DAT_14371c398;
    v5 = (float)DAT_14371c398;
    v3 = ((Calendar *)(DAT_1458d0ac0))->GetTimeScale();
    v2 = DAT_1458cee98;
    v3 = v5 / v3;
    v4 = ((ProcessLists *)(DAT_1458cee98))->GetSystemTimeClock();
    ((ProcessLists *)(v2))->SetSystemTimeClock(v4 + v3);
    ((ProcessLists *)(DAT_1458cee98))->UpdateLowProcessStaticGameTimeValues();
    ((Calendar *)(DAT_1458d0ac0))->Update(v3);
    if (((uint8_t)self[0xdff] & 0x10) == 0) {
        if (((uint8_t)self[0xcf2] & 2) == 0) {
            v2 = DAT_1458cee98;
            if (v2[0x214] != (uint8_t)0x0) {
                ((ProcessLists *)(DAT_1458cee98))->UpdateLowProcessStaticGameTimeValues();
                ((ProcessLists *)(v2))->RunActorUpdates(v5, true);
                ((ProcessLists *)(v2))->UpdateActorsMovementPlayerSleepWait(v5);
                ((ProcessLists *)(v2))->UpdateNonHighActors(v5, true, (ProcessLists::LevelFlags)(6));
                isecondsToSleepLow = isecondsToSleepLow + v1;
                if (0xe10 <= isecondsToSleepLow) {
                    ((ProcessLists *)(v2))->UpdateNonHighActors((float)isecondsToSleepLow, true, (ProcessLists::LevelFlags)(1));
                    isecondsToSleepLow = 0;
                }
            }
        }
        else {
            ((MagicTarget *)((uint8_t *)(self + 0x110)))->UpdateTarget(v3);
        }
        ((Actor *)((uint8_t *)self))->RestoreHealth(v3);
        ((Actor *)((uint8_t *)self))->RestoreCondition(v3);
    }
    ((Sky *)(*(uint8_t **)(tes_f + 0x98)))->Update(DAT_145b5b6d0);
    ((ProcessLists *)(DAT_1458cee98))->UpdateTheCrimeList();
    ((Actor *)((uint8_t *)self))->UpdateMagic(v3);
    ((Main *)(appMain))->HandlePlayerWaitSleep(v3);
    if (*(uint32_t *)(self + 0xb6c) > v1) {
        *(uint32_t *)(self + 0xb6c) = *(uint32_t *)(self + 0xb6c) - v1;
    }
    else {
        ((PlayerCharacter *)(self))->WakeUp();
    }
    return;
}
}   // namespace f4m_140ea1240

// @f4 0x140ea1880
// PlayerCharacter::UseSkill   playercharacter.cpp:6348
namespace f4m_140ea1890 {
// Does nothing (an empty override or callback).
void PlayerCharacter_UseSkill()
{
}
}   // namespace f4m_140ea1890

// @f4 0x140ea1890
// PlayerCharacter::IncrementSkill   playercharacter.cpp:6356
namespace f4m_140ea18a0 {
// Does nothing (an empty override or callback).
void PlayerCharacter_IncrementSkill()
{
}
}   // namespace f4m_140ea18a0

// @f4 0x140ea19c0
// PlayerCharacter::GetLevelThreshold   playercharacter.cpp:6440
namespace f4m_140ea19d0 {
extern "C" uint16_t Actor_GetLevel();
extern "C" float GamePlayFormulas_GetRequiredExperiencePoints(uint32_t index);

extern "C" float PlayerCharacter_GetLevelThreshold()
{
    uint16_t v = Actor_GetLevel();
    float a = GamePlayFormulas_GetRequiredExperiencePoints(static_cast<uint32_t>(v) + 1);
    float b = GamePlayFormulas_GetRequiredExperiencePoints(v);
    return a - b;
}
}   // namespace f4m_140ea19d0

// @f4 0x140ea2310
// PlayerCharacter::ModAwarePlayerTimer   playercharacter.cpp:13690
namespace f4m_140ea2320 {
// PlayerCharacter_ModAwarePlayerTimer: passes the call on to the object held at +0x300.
// src: reasoned (name unknown)
struct Inner_140ea2320 {
    uint64_t unk00;  // 00

    void AIProcess_ModAwarePlayerTimer();
};

struct Object_140ea2320 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    Inner_140ea2320* inner;  // 300

    void PlayerCharacter_ModAwarePlayerTimer();
};

void Object_140ea2320::PlayerCharacter_ModAwarePlayerTimer()
{
    inner->AIProcess_ModAwarePlayerTimer();
}
}   // namespace f4m_140ea2320

// @f4 0x140ea2330
// PlayerCharacter::GetPlayerAwareTimer   playercharacter.cpp:13697
namespace f4m_140ea2340 {
// PlayerCharacter_GetPlayerAwareTimer: passes the call on to the object held at +0x300.
// src: reasoned (name unknown)
struct Inner_140ea2340 {
    uint64_t unk00;  // 00

    void AIProcess_GetAwarePlayerTimer();
};

struct Object_140ea2340 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    Inner_140ea2340* inner;  // 300

    void PlayerCharacter_GetPlayerAwareTimer();
};

void Object_140ea2340::PlayerCharacter_GetPlayerAwareTimer()
{
    inner->AIProcess_GetAwarePlayerTimer();
}
}   // namespace f4m_140ea2340

// @f4 0x140ea3ab0
// PlayerCharacter::QUpdatingDialogueRotation   playercharacter.cpp:3860
namespace f4m_140ea3ac0 {
extern uint8_t DAT_1437960cc;

bool PlayerCharacter_QUpdatingDialogueRotation()
{
    return DAT_1437960cc == 0;
}
}   // namespace f4m_140ea3ac0

// @f4 0x140ea3d00
// PlayerCharacter::GetEyeAngles   playercharacter.cpp:13713
namespace f4m_140ea3d10 {
class PlayerCharacter230View;
void Actor_GetEyeAngles(PlayerCharacter230View* actor, float* first, float* second);  // the other way of getting both values
float Actor_GetLooking(PlayerCharacter230View* actor);                              // the second value

// src: RTTI (.?AVPlayerCharacter@@, an Actor); slots 142 and 199 used here
class PlayerCharacter230View {
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual bool Slot142();   // slot 142
    virtual void Slot143();
    virtual void Slot144();
    virtual void Slot145();
    virtual void Slot146();
    virtual void Slot147();
    virtual void Slot148();
    virtual void Slot149();
    virtual void Slot150();
    virtual void Slot151();
    virtual void Slot152();
    virtual void Slot153();
    virtual void Slot154();
    virtual void Slot155();
    virtual void Slot156();
    virtual void Slot157();
    virtual void Slot158();
    virtual void Slot159();
    virtual void Slot160();
    virtual void Slot161();
    virtual void Slot162();
    virtual void Slot163();
    virtual void Slot164();
    virtual void Slot165();
    virtual void Slot166();
    virtual void Slot167();
    virtual void Slot168();
    virtual void Slot169();
    virtual void Slot170();
    virtual void Slot171();
    virtual void Slot172();
    virtual void Slot173();
    virtual void Slot174();
    virtual void Slot175();
    virtual void Slot176();
    virtual void Slot177();
    virtual void Slot178();
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void Slot183();
    virtual void Slot184();
    virtual void Slot185();
    virtual void Slot186();
    virtual void Slot187();
    virtual void Slot188();
    virtual void Slot189();
    virtual void Slot190();
    virtual void Slot191();
    virtual void Slot192();
    virtual void Slot193();
    virtual void Slot194();
    virtual void Slot195();
    virtual void Slot196();
    virtual void Slot197();
    virtual void Slot198();
    virtual float Slot199();  // slot 199
};

// src: RTTI (slot 230 of PlayerCharacter's vtable); the function's name is not known. Fills the two values either
// through Actor_GetEyeAngles (when slot 142 says so) or from slot 199 and Actor_GetLooking.
void PlayerCharacter_GetEyeAngles(PlayerCharacter230View* player, float* first, float* second)
{
    if (player->Slot142()) {
        Actor_GetEyeAngles(player, first, second);
    } else {
        *first = player->Slot199();
        *second = Actor_GetLooking(player);
    }
}
}   // namespace f4m_140ea3d10

// @f4 0x140ea6580
// PlayerCharacter::UpdateMainThread   playercharacter.cpp:6795
namespace f4m_140ea6590 {
void PerkUtilities_UpdateGrenadeTrajectory();

void PlayerCharacter_UpdateMainThread(void)
{
    PerkUtilities_UpdateGrenadeTrajectory();
    return;
}
}   // namespace f4m_140ea6590

// @f4 0x140ea6930
// PlayerCharacter::Get1stPersonGraphName   playercharacter.cpp:5727
namespace f4m_140ea6940 {
void AnimationSystemUtils_GetPotentialFirstPersonProject(void*, void*);
void* BGSAnimationSystemUtils_GetProjectForActor(void*, void*);

void PlayerCharacter_Get1stPersonGraphName(void* apArg1, void* apArg2)
{
    void* result = BGSAnimationSystemUtils_GetProjectForActor(apArg1, apArg2);
    AnimationSystemUtils_GetPotentialFirstPersonProject(result, apArg2);
}
}   // namespace f4m_140ea6940

// @f4 0x140ea69c0
// PlayerCharacter::ModPlayerGreetTimer   playercharacter.cpp:7750
namespace f4m_140ea69d0 {
extern float DAT_145b5b6d0;

void PlayerCharacter_ModPlayerGreetTimer(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0xdfd);
    if (!((value1 & 16) == 0)) {
        const float value2 = DAT_145b5b6d0;
        const float value3 = *reinterpret_cast<const float*>(arg1 + 0xb94);
        *reinterpret_cast<float*>(arg1 + 0xb94) = (value2 + value3);
    }
}
}   // namespace f4m_140ea69d0

// @f4 0x140ea6b20
// PlayerCharacter::IsAMurderer   playercharacter.cpp:7875
namespace f4m_140ea6b30 {
// Answers whether the flag at offset 0xcf0 is set.
bool PlayerCharacter_IsAMurderer(const char* object)
{
    return object[0xcf0] != 0;
}
}   // namespace f4m_140ea6b30

// @f4 0x140ea6b40
// PlayerCharacter::SetIsAMurderer   playercharacter.cpp:7879
namespace f4m_140ea6b50 {
// The object whose counter and flag are updated.
struct Self
{
    unsigned char pad[0xbf0];
    volatile uint32_t count;  // 0xbf0
    unsigned char pad2[0xfc];
    volatile uint8_t flag;    // 0xcf0
};

// Marks the flag and counts one more.
extern "C" void PlayerCharacter_SetIsAMurderer(Self* self)
{
    self->flag = 1;
    ++self->count;
}
}   // namespace f4m_140ea6b50

// @f4 0x140ea6b60
// PlayerCharacter::HasBeenAttacked   playercharacter.cpp:7888
namespace f4m_140ea6b70 {
struct Flags
{
	char pad00[0xdfd];
	unsigned char ucLow : 5;
	unsigned char ucField : 1;
};

bool PlayerCharacter_HasBeenAttacked(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_140ea6b70

// @f4 0x140ea7210
// PlayerCharacter::SetPlayerMapMarker   playercharacter.cpp:7583
namespace f4m_140ea7220 {
struct Object;

struct Memberbc4_Object
{
	char data[0x4];
};

struct Memberbc8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xbc4];
	Memberbc4_Object kbc4;
	Memberbc8_Object kbc8;
};

void SetMapMarkerHelper_f(unsigned __int64, unsigned __int64, void*, void*);

void PlayerCharacter_SetPlayerMapMarker(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	SetMapMarkerHelper_f(auiArg1, auiArg2, &apThis->kbc4, &apThis->kbc8);
}
}   // namespace f4m_140ea7220

// @f4 0x140ea7400
// PlayerCharacter::EnablePowerArmorInteriorSounds   playercharacter.cpp:7627
namespace f4m_140ea7410 {
class BGSSoundCategorySnapshot;
class BSSoundHandle;
class PlayerCharacter;
namespace PowerArmor { BGSSoundCategorySnapshot * GetInteriorSoundCategorySnapshot(); }
namespace TESAudio { void PushCategorySnapshot(BGSSoundCategorySnapshot const *, float); }
class BSSoundHandle {
public:
    bool Play();
};
class PlayerCharacter {
public:
    void EnablePowerArmorInteriorSounds();
};

int64_t PowerArmor_GetInteriorHumSound();

uint64_t BSAudioManager_QInstance();
bool BSAudioManager_GetSoundHandle(uint8_t *, uint8_t *, uint8_t *, float, uint32_t, uint8_t *);

// src: PC_PDB_2019 0x140ea7410
void PlayerCharacter::EnablePowerArmorInteriorSounds()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v1;
    int64_t v2;

    v1 = ((uint8_t *)(PowerArmor::GetInteriorSoundCategorySnapshot()));
    if (v1 != (uint8_t *)0x0) {
        TESAudio::PushCategorySnapshot((BGSSoundCategorySnapshot const *)(v1), 2.0f);
    }
    v2 = PowerArmor_GetInteriorHumSound();
    if (v2 != 0) {
        BSAudioManager_GetSoundHandle(((uint8_t *)BSAudioManager_QInstance()),(uint8_t *)(self + 0xda8),(uint8_t *)(v2 + 0x20),0.0f, 0x10,(uint8_t *)0x0);
        ((BSSoundHandle *)((uint8_t *)(self + 0xda8)))->Play();
    }
    return;
}
}   // namespace f4m_140ea7410

// @f4 0x140ea7480
// PlayerCharacter::DisablePowerArmorInteriorSounds   playercharacter.cpp:7644
namespace f4m_140ea7490 {
struct Object;

struct Memberda8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xda8];
	Memberda8_Object kda8;
};

unsigned __int64 PowerArmor_GetInteriorSoundCategorySnapshot();
void TESAudio_RemoveCategorySnapshot(unsigned __int64);
void BSSoundHandle_Stop(void*);

void PlayerCharacter_DisablePowerArmorInteriorSounds(Object* apThis)
{
	unsigned __int64 r0 = PowerArmor_GetInteriorSoundCategorySnapshot();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	TESAudio_RemoveCategorySnapshot(v0);
	}
	BSSoundHandle_Stop(&apThis->kda8);
}
}   // namespace f4m_140ea7490

// @f4 0x140eabf10
// PlayerCharacter::SynchronizePlayerLevelAndExperience   playercharacter.cpp:9170
namespace f4m_140eabf20 {
class ActorValueInfo;

// The set of standard actor values; the one at +0xD0 is experience.
struct ActorValueList {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    ActorValueInfo* experience;
};

ActorValueList* BSTSingletonImplicit_QInstance_3() throw();
// The experience needed to reach a level.
float GamePlayFormulas_GetRequiredExperiencePoints(uint32_t level) throw();

// The interface an actor's values are read and changed through.
class ActorValueOwner {
public:
    virtual void Slot00() throw();
    virtual float GetValue(ActorValueInfo* info) throw();
    virtual void Slot02() throw();
    virtual void Slot03() throw();
    virtual void Slot04() throw();
    virtual void ModValue(ActorValueInfo* info, float amount) throw();
};

struct Actor;
uint16_t Actor_GetLevel(Actor* actor) throw();

struct Actor {
    void PlayerCharacter_SynchronizePlayerLevelAndExperience() throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    ActorValueOwner valueOwner;
};

// Keeps the actor's experience inside the range of its level: raised to just past the level's threshold when it
// is below, and bumped by one when it has reached the next level's.
void Actor::PlayerCharacter_SynchronizePlayerLevelAndExperience() throw()
{
    uint16_t level = Actor_GetLevel(this);
    float needed = GamePlayFormulas_GetRequiredExperiencePoints(level);
    float next = GamePlayFormulas_GetRequiredExperiencePoints(level + 1);
    ActorValueInfo* experienceInfo = BSTSingletonImplicit_QInstance_3()->experience;
    float experience = valueOwner.GetValue(experienceInfo);
    if (!(experience >= needed)) {
        ActorValueInfo* info = BSTSingletonImplicit_QInstance_3()->experience;
        valueOwner.ModValue(info, needed - experience + 1.0f);
    } else if (experience >= next) {
        ActorValueInfo* info = BSTSingletonImplicit_QInstance_3()->experience;
        valueOwner.ModValue(info, 1.0f);
    }
}
}   // namespace f4m_140eabf20

// @f4 0x140ead9b0
// PlayerCharacter::CalculateClassCharGen   playercharacter.cpp:9418
namespace f4m_140ead9c0 {
// src: reasoned - read qword at offset 0xbd8
long long PlayerCharacter_CalculateClassCharGen(void* self)
{
    return *(long long*)((char*)self + 0xbd8);
}
}   // namespace f4m_140ead9c0

// @f4 0x140ead9e0
// PlayerCharacter::GetUnderAIControl   playercharacter.cpp:1275
namespace f4m_140ead9f0 {
struct FUN_140ead9f0_Param
{
    uint8_t unk00[0xdfd];
    uint8_t unkdfd;
    uint8_t unkdfe;
    uint8_t unkdff;
    uint8_t unkdf0[0x1];
};

extern "C" bool PlayerCharacter_GetUnderAIControl(FUN_140ead9f0_Param* self)
{
    uint8_t val = self->unkdfe;

    if ((val & 1) != 0 || (self->unkdfd & 0x80) != 0 || (val & 2) != 0)
    {
        return true;
    }

    return false;
}
}   // namespace f4m_140ead9f0

// @f4 0x140eada10
// PlayerCharacter::ForceRestart   playercharacter.cpp:9491
namespace f4m_140eada20 {
struct FlaggedObject_140eada20 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t unk0f;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t unk1a;
    uint8_t unk1b;
    uint8_t unk1c;
    uint8_t unk1d;
    uint8_t unk1e;
    uint8_t unk1f;
    uint8_t unk20;
    uint8_t unk21;
    uint8_t unk22;
    uint8_t unk23;
    uint8_t unk24;
    uint8_t flag; 
};

extern FlaggedObject_140eada20* appMain;

void PlayerCharacter_ForceRestart()
{
    appMain->flag = 1;
}
}   // namespace f4m_140eada20

// @f4 0x140eada30
// PlayerCharacter::SetTelekinesis   playercharacter.cpp:14431
namespace f4m_140eada40 {
extern const float DAT_14372da18;
extern const float DAT_14372d328;

struct Actor
{
    uint8_t unk000[0xcd4];
    float timer;  // 0xcd4

    void PlayerCharacter_SetTelekinesis(float elapsed);
};

void BGSEntryPoint_HandleEntryPoint(uint32_t entryPoint, Actor* actor, float* value);

// Restarts the timer from its base value adjusted by the perk entry point, or clears it when no time passed.
void Actor::PlayerCharacter_SetTelekinesis(float elapsed)
{
    if (elapsed > 0.0f)
    {
        timer = DAT_14372da18;
        BGSEntryPoint_HandleEntryPoint(0x17, this, &timer);
        timer = DAT_14372d328 * timer;
    }
    else
    {
        timer = 0.0f;
    }
}
}   // namespace f4m_140eada40

// @f4 0x140eadca0
// PlayerCharacter::EndGrabObject   playercharacter.cpp:9553
namespace f4m_140eadcb0 {
// Reasoned: runs the update only while the count at 0xce8 is nonzero.
struct FUN_140eadcb0_Object
{
    void PlayerCharacter_DestroyMouseSprings();
    void PlayerCharacter_EndGrabObject();

    uint8_t  unk000[0xce8];
    uint32_t count; // 0xce8
};

void FUN_140eadcb0_Object::PlayerCharacter_EndGrabObject()
{
    if (count != 0)
        PlayerCharacter_DestroyMouseSprings();
}
}   // namespace f4m_140eadcb0

// @f4 0x140eb0390
// PlayerCharacter::DeathMenu   playercharacter.cpp:10321
namespace f4m_140eb03a0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_140eb03a0;

struct Object_140eb03a0
{
    uint8_t pad0[0x25];
    unsigned char m25; // +0x25
};

extern Object_140eb03a0* appMain;
extern unsigned char bShowDeathMessage;
extern void* pSaveLoadManager;
void BGSSaveLoadManager_LoadMostRecentSaveGame(void*);

void PlayerCharacter_DeathMenu(unsigned char apArg1)
{
    bShowDeathMessage = 0;
    if (apArg1 == 1)
    {
        BGSSaveLoadManager_LoadMostRecentSaveGame(pSaveLoadManager);
        return;
    }
    if (apArg1 == 2)
    {
        appMain->m25 = 1;
    }
}
}   // namespace f4m_140eb03a0

// @f4 0x140eb07e0
// PlayerCharacter::OnMiscStatsLoaded   playercharacter.cpp:17372
namespace f4m_140eb07f0 {
void PlayerCharacter_LoadGameDifficultyLevel();

void PlayerCharacter_OnMiscStatsLoaded(void)
{
    PlayerCharacter_LoadGameDifficultyLevel();
    return;
}
}   // namespace f4m_140eb07f0

// @f4 0x140eb07f0
// PlayerCharacter::OnLoadGameCompleted   playercharacter.cpp:17379
namespace f4m_140eb0800 {
void PlayerCharacter_UpdateHardcoreSettingsFormList();

void PlayerCharacter_OnLoadGameCompleted(void)
{
    PlayerCharacter_UpdateHardcoreSettingsFormList();
    return;
}
}   // namespace f4m_140eb0800

// @f4 0x140eb0aa0
// PlayerCharacter::PlayMagicFailureSound   playercharacter.cpp:10338
namespace f4m_140eb0ab0 {
extern "C" bool BSSoundHandle_IsValid(void* self);
extern "C" void BSSoundHandle_Stop(void* self);
extern "C" void BSSoundHandle_SetObjectToFollow(void* self, void* form);
extern "C" void BSSoundHandle_Play(void* self);
extern "C" void* MagicSystem_GetMagicFailureSound(uint32_t formId);
extern "C" void* Actor_PlayASound(void* self, void** out, void* form, uint32_t a);

struct Cls_140eb0ab0 {
    uint8_t unk00[0x9d0];
    void* unk_9d0;
};

extern "C" void PlayerCharacter_PlayMagicFailureSound(Cls_140eb0ab0* self, uint32_t formId)
{
    if (BSSoundHandle_IsValid(&self->unk_9d0)) {
        BSSoundHandle_Stop(&self->unk_9d0);
        void** vtbl = *reinterpret_cast<void***>(self);
        void* form = reinterpret_cast<void*(*)(void*)>(vtbl[0x8c])(self);
        BSSoundHandle_SetObjectToFollow(&self->unk_9d0, form);
        BSSoundHandle_Play(&self->unk_9d0);
        return;
    }
    void* form = MagicSystem_GetMagicFailureSound(formId);
    if (form != nullptr) {
        void* out;
        void* result = Actor_PlayASound(self, &out, form, 0);
        self->unk_9d0 = *reinterpret_cast<void**>(result);
    }
}
}   // namespace f4m_140eb0ab0

// @f4 0x140eb1990
// PlayerCharacter::ResetInsufficientChargeMessage   playercharacter.cpp:10530
namespace f4m_140eb19a0 {
extern "C" void PlayerCharacter_ResetInsufficientChargeMessage(void* rcx, uint8_t r8)
{
    uint8_t* target = (uint8_t*)((uint8_t*)rcx + 0xdfe);

    if ((r8 & 1) != 0)
    {
        *target &= 0xbf;
    }

    if ((r8 & 2) != 0)
    {
        *target &= 0x7f;
    }
}
}   // namespace f4m_140eb19a0

// @f4 0x140eb1c00
// PlayerCharacter::GetLastSpaceForDoor   playercharacter.cpp:10541
namespace f4m_140eb1c10 {
class TESObjectDOOR
{
public:
    uint8_t pad00[0x14];
    uint32_t formID;
};

struct RandomDoorSpaceNode
{
    RandomDoorSpaceNode* next;
    uint32_t key;
    uint8_t value;
};

class NiTMapBase
{
public:
    virtual void slot0();
    virtual uint32_t getBucket(uint32_t key) const;
    virtual bool compare(uint32_t key, uint32_t nodeKey) const;
    uint64_t unk08;
    RandomDoorSpaceNode** buckets;
};

class PlayerCharacter
{
    uint8_t pad00[0x890];
public:
    NiTMapBase RandomDoorSpaceMap;
    unsigned char GetLastSpaceForDoor(TESObjectDOOR* apDoor);
};

// src: PC_PDB_2019 0x140eb1c10
unsigned char PlayerCharacter::GetLastSpaceForDoor(TESObjectDOOR* apDoor)
{
    unsigned char result = 0xff;

    if (apDoor != nullptr)
    {
        uint32_t key = apDoor->formID;
        NiTMapBase* map = &this->RandomDoorSpaceMap;
        uint32_t bucket = map->getBucket(key);
        RandomDoorSpaceNode* node = map->buckets[bucket];

        while (node != nullptr)
        {
            if (map->compare(key, node->key))
            {
                result = node->value;
                break;
            }
            node = node->next;
        }
    }
    return result;
}
}   // namespace f4m_140eb1c10

// @f4 0x140eb1ca0
// PlayerCharacter::SetLastSpaceForDoor   playercharacter.cpp:10554
namespace f4m_140eb1cb0 {
extern "C" {
    extern void NiTMapBase_SetAt(void* rcx, uint32_t rdx);
}

struct FUN_140eb1cb0_Param
{
    uint8_t unk00[0x14];
    uint32_t val;
};

extern "C" void PlayerCharacter_SetLastSpaceForDoor(void* rcx, FUN_140eb1cb0_Param* rdx)
{
    if (rdx != nullptr)
    {
        uint32_t val = rdx->val;
        void* adjusted_rcx = (uint8_t*)rcx + 0x890;
        NiTMapBase_SetAt(adjusted_rcx, val);
    }
}
}   // namespace f4m_140eb1cb0

// @f4 0x140eb1d70
// PlayerCharacter::QIsBusyActivatingTeleportDoor   playercharacter.cpp:10919
namespace f4m_140eb1d80 {
extern "C" {
    extern float AITimer_fTimer;
}

struct Target_140eb1d80 {
    uint8_t unk00[0xa1c];
    float value;
};

extern "C" bool PlayerCharacter_QIsBusyActivatingTeleportDoor(Target_140eb1d80* self)
{
    float val = self->value;
    float sub = AITimer_fTimer;
    val -= sub;
    if (val > 0.0f)
    {
        return true;
    }
    else
    {
        return false;
    }
}
}   // namespace f4m_140eb1d80

// @f4 0x140eb1d90
// PlayerCharacter::SetBusyActivatingTeleportDoor   playercharacter.cpp:10925
namespace f4m_140eb1da0 {
extern float DAT_14371b708; // the delay
extern float AITimer_fTimer; // the running game time, in seconds

// Reasoned: schedules the next update (0xa1c) one delay from now.
struct FUN_140eb1da0_Object
{
    void PlayerCharacter_SetBusyActivatingTeleportDoor();

    uint8_t unk000[0xa1c];
    float   nextTime; // 0xa1c
};

void FUN_140eb1da0_Object::PlayerCharacter_SetBusyActivatingTeleportDoor()
{
    nextTime = AITimer_fTimer + DAT_14371b708;
}
}   // namespace f4m_140eb1da0

// @f4 0x140eb1ef0
// PlayerCharacter::GetBumpedRef   playercharacter.cpp:10990
namespace f4m_140eb1f00 {
class NiAVObject;

struct RefCount_140eb1f00
{
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long count;
};

class TESObjectREFR
{
public:
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* apObject);

    char pad[0x20];
    RefCount_140eb1f00 handle;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* p) throw() : m_pObject(p)
    {
        if (p)
            _InterlockedIncrement(&p->handle.count);
    }
    ~NiPointer() throw()
    {
        if (m_pObject)
        {
            RefCount_140eb1f00* c = &m_pObject->handle;
            if (((_InterlockedExchangeAdd(&c->count, -1) - 1) & 0x3ff) == 0)
                c->DeleteThis();
        }
    }
    T* m_pObject;
};

class bhkNPCollisionObject
{
public:
    NiAVObject* GetSceneObject() const { return m_pkSceneObject; }
    char pad[0x10];
    NiAVObject* m_pkSceneObject;      // 0x10
};

class bhkCharacterController
{
public:
    bhkNPCollisionObject* GetSupportBody() const;
    bhkNPCollisionObject* GetBumpedBody() const;
};

class Actor
{
public:
    bhkCharacterController* GetCharController() const;
};

class PlayerCharacter : public Actor
{
public:
    TESObjectREFR* GetBumpedRef();
};

// src: PC_PDB_2019 0x140eb1f00
TESObjectREFR* PlayerCharacter::GetBumpedRef()
{
    TESObjectREFR* result = 0;
    bhkCharacterController* controller = GetCharController();
    if (controller)
    {
        if (controller->GetSupportBody() != controller->GetBumpedBody())
        {
            bhkNPCollisionObject* body = controller->GetBumpedBody();
            NiAVObject* node = body ? body->GetSceneObject() : 0;
            if (node)
            {
                TESObjectREFR* found = TESObjectREFR::FindReferenceFor3D(node);
                if (found)
                {
                    NiPointer<TESObjectREFR> ref(found);
                    result = found;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140eb1f00

// @f4 0x140eb2000
// PlayerCharacter::StartPivotToFaceCamera   playercharacter.cpp:3866
namespace f4m_140eb2010 {
// src: REASONED sets the field to the observed constant.
void SetDwordAtBA4To3F000000(uint32_t* fields) {
    fields[745] = 0x3f000000;
}
}   // namespace f4m_140eb2010

// @f4 0x140eb2e70
// PlayerCharacter::IsImportantConversationRunning   playercharacter.cpp:11942
namespace f4m_140eb2e80 {
// Reasoned: whether the object at 0xa00 is set.
struct FUN_140eb2e80_Object
{
    bool PlayerCharacter_IsImportantConversationRunning() const;

    uint8_t unk000[0xa00];
    void*   object; // 0xa00
};

bool FUN_140eb2e80_Object::PlayerCharacter_IsImportantConversationRunning() const
{
    bool result = false;
    if (object)
        result = true;
    return result;
}
}   // namespace f4m_140eb2e80

// @f4 0x140eb3170
// PlayerCharacter::PlayPickUpSound   playercharacter.cpp:8195
namespace f4m_140eb3180 {
// src: modding community (BSSoundHandle: the sound ID, -1 when none, then two state bytes)
struct PlayerSoundHandle {
    uint32_t soundID;      // 00
    bool assumeSuccess;    // 04
    uint8_t state;         // 05

    PlayerSoundHandle() throw() : soundID(0xFFFFFFFF), assumeSuccess(false), state(0) {}
};

class BSAudioManager;
class NiAVObject;
BSAudioManager* BSAudioManager_QInstance() throw();  // BSAudioManager::GetSingleton (modding-community name)
bool BSAudioManager_GetSoundHandle(BSAudioManager* manager, PlayerSoundHandle* handle, void* descriptor, float delay, uint32_t flags,
                   void* extra) throw();  // builds the sound from its descriptor (modding community: BuildSoundDataFromDescriptor)
bool BSSoundHandle_SetObjectToFollow(PlayerSoundHandle* handle, NiAVObject* node) throw();  // BSSoundHandle::SetObjectToFollow (modding-community name)
bool BSSoundHandle_Play(PlayerSoundHandle* handle) throw();                    // BSSoundHandle::Play (modding-community name)

// src: reasoned layout from this function: the sound descriptor's holder (the descriptor at +0x20)
struct PlayerSoundSource {
    uint8_t unk00[0x20];
    uint8_t descriptor[8];   // 20
};
PlayerSoundSource* Actor_GetPickUpSound() throw();  // the sound to play

// src: RTTI (.?AVPlayerCharacter@@); slot 140 gives the node the sound follows
class PlayerCharacterSoundView {
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual NiAVObject* v140();

    uint8_t unk008[0xa28];
    uint32_t unkA30;   // A30 (0 lets the sound play)
};

// src: RTTI (slot 198 of PlayerCharacter's vtable); the function's name is not known. With an argument and +0xA30
// clear, plays Actor_GetPickUpSound's sound following the player's slot-140 node.
void PlayerCharacter_PlayPickUpSound(PlayerCharacterSoundView* player, void* argument)
{
    if (argument && !player->unkA30) {
        PlayerSoundSource* source = Actor_GetPickUpSound();
        if (source) {
            PlayerSoundHandle handle;
            BSAudioManager_GetSoundHandle(BSAudioManager_QInstance(), &handle, source->descriptor, 0.0f, 0x10, 0);
            BSSoundHandle_SetObjectToFollow(&handle, player->v140());
            BSSoundHandle_Play(&handle);
        }
    }
}
}   // namespace f4m_140eb3180

// @f4 0x140eb3210
// PlayerCharacter::GetAIControlledToPosition   playercharacter.cpp:1209
namespace f4m_140eb3220 {
// Reasoned: the top bit of the flag byte at 0xdfd.
struct FUN_140eb3220_Object
{
    uint8_t PlayerCharacter_GetAIControlledToPosition() const;

    uint8_t unk000[0xdfd];
    uint8_t unkLow : 7; // 0xdfd
    uint8_t top : 1;    // bit 7
};

uint8_t FUN_140eb3220_Object::PlayerCharacter_GetAIControlledToPosition() const
{
    return top;
}
}   // namespace f4m_140eb3220

// @f4 0x140eb32a0
// PlayerCharacter::GetAIControlledFromPosition   playercharacter.cpp:1250
namespace f4m_140eb32b0 {
struct Object_140eb32b0
{
    bool PlayerCharacter_GetAIControlledFromPosition() const;

    uint8_t unk00[0xDFE];
    bool flag : 1; // 0xDFE, bit 0
};

// Whether flag bit 0 is set.
bool Object_140eb32b0::PlayerCharacter_GetAIControlledFromPosition() const
{
    return flag;
}
}   // namespace f4m_140eb32b0

// @f4 0x140eb3330
// PlayerCharacter::IsActionInList   playercharacter.cpp:10695
namespace f4m_140eb3340 {
// One of the owner's 15 slots.
struct Slot {
    uint32_t type;
    uint32_t unk04;
    uint32_t unk08;
};

class SlotOwner {
public:
    bool PlayerCharacter_IsActionInList(int32_t index) const;
};

// True when slot index exists and is not of type 0x10.
bool SlotOwner::PlayerCharacter_IsActionInList(int32_t index) const {
    const Slot* slots = reinterpret_cast<const Slot*>(reinterpret_cast<const char*>(this) + 0xA6C);
    if (index < 15 && slots[index].type != 0x10) {
        return true;
    }
    return false;
}
}   // namespace f4m_140eb3340

// @f4 0x140eb3360
// PlayerCharacter::GetRecentAction   playercharacter.cpp:10801
namespace f4m_140eb3370 {
// Reasoned: the level at 0xb18 when below 15, else 0.
struct FUN_140eb3370_Object
{
    int32_t PlayerCharacter_GetRecentAction() const;

    uint8_t unk000[0xb18];
    int32_t level; // 0xb18
};

int32_t FUN_140eb3370_Object::PlayerCharacter_GetRecentAction() const
{
    int32_t v = level;
    return v < 15 ? v : 0;
}
}   // namespace f4m_140eb3370

// @f4 0x140eb3380
// PlayerCharacter::GetRecentActionObject   playercharacter.cpp:10808
namespace f4m_140eb3390 {
struct Entry
{
    int32_t m_uField0;
    int32_t m_uField4;
    int32_t m_uField8;
};

struct Self
{
    union
    {
        Entry m_auEntries[0xed];
        struct
        {
            uint8_t m_auGap00[0xb18];
            int32_t m_iFieldB18;
        };
    };
};
extern "C" int BSUntypedPointerHandle_hNull;
int* PlayerCharacter_GetRecentActionObject(Self* self, int* out)
{
    int idx = self->m_iFieldB18;
    int* p = (idx < 15) ? &self->m_auEntries[(int64_t)idx + 0xde].m_uField0 : &BSUntypedPointerHandle_hNull;
    *out = *p;
    return out;
}
}   // namespace f4m_140eb3390

// @f4 0x140eb3890
// PlayerCharacter::StopLowHealthIMod   playercharacter.cpp:12048
namespace f4m_140eb38a0 {
extern unsigned char DAT_145ac7bb7;
extern void* DAT_145ac7bc8;
void ImageSpaceModifierInstanceForm_Stop(void*);

void PlayerCharacter_StopLowHealthIMod()
{
    DAT_145ac7bb7 = 0;
    ImageSpaceModifierInstanceForm_Stop(DAT_145ac7bc8);
}
}   // namespace f4m_140eb38a0

// @f4 0x140eb38b0
// PlayerCharacter::UpdateConcussionIMod   playercharacter.cpp:12056
namespace f4m_140eb38c0 {
extern float DAT_143795a04;
extern uint8_t DAT_145ac7bc0;

void ImageSpaceModifierInstanceForm_Stop(void*);
void* TESImageSpaceModifier_GetConcussion();

void PlayerCharacter_UpdateConcussionIMod(void*, uint8_t value2)
{
    DAT_145ac7bc0 = value2;
    if (value2 == 0) {
        DAT_143795a04 = -1.0f;
        ImageSpaceModifierInstanceForm_Stop(TESImageSpaceModifier_GetConcussion());
    }
}
}   // namespace f4m_140eb38c0

// @f4 0x140eb38f0
// PlayerCharacter::ClearLowHealthIMod   playercharacter.cpp:12014
namespace f4m_140eb3900 {
extern void* DAT_145ac7bc8;

void PlayerCharacter_ClearLowHealthIMod()
{
    DAT_145ac7bc8 = 0;
}
}   // namespace f4m_140eb3900

// @f4 0x140eb3c70
// PlayerCharacter::GetRelationshipValue   playercharacter.cpp:12608
namespace f4m_140eb3c80 {
extern "C" void* Actor_GetActorBase(void* object);
extern "C" bool Actor_GetIntimidatedbyPlayer(void* object);
extern "C" uint32_t BGSRelationship_GetRelationshipValue(int type);
extern "C" uint32_t BGSRelationship_GetRelationshipLevelValue(void* owner, void* data);

// An object with a payload pointer at 0xe0.  src: reasoned name
struct PayloadOwner
{
    uint8_t m_auGap00[0xe0];  // 0x000
    void* m_pPayload;         // 0x0e0
};

// The payload's state word.  src: reasoned name
struct Payload
{
    uint8_t m_auGap00[0x70];  // 0x00
    uint32_t m_uiFlags;       // 0x70
};

// src: reasoned name — resolves the payload's category, or the default one.
uint32_t ResolvePayloadCategory(PayloadOwner* owner, PayloadOwner* source)
{
    Payload* payload = (Payload*)Actor_GetActorBase(source);

    if (Actor_GetIntimidatedbyPlayer(source))
        return BGSRelationship_GetRelationshipValue(3);

    if (payload != NULL && (uint8_t)((payload->m_uiFlags >> 5) & 1) != 0)
        return BGSRelationship_GetRelationshipLevelValue(Actor_GetActorBase(owner), payload);

    return 0;
}
}   // namespace f4m_140eb3c80

// @f4 0x140eb3d00
// PlayerCharacter::CalculateRelationshipShouldIgnoreCrime   playercharacter.cpp:12584
namespace f4m_140eb3d10 {
class TESNPC;

class Actor
{
public:
    TESNPC* GetNPC() const throw();
};

enum RELATIONSHIP_LEVEL : int;

int BGSRelationship_GetRelationshipLevel(const TESNPC* npc1, const TESNPC* npc2) throw();
TESNPC* Actor_GetNPC(const Actor* actor) throw();

class PlayerCharacter : public Actor
{
public:
    bool CalculateRelationshipShouldIgnoreCrime(Actor const* apActor, unsigned int aiCrimeGold);
};

extern int DAT_14371a2e0;
extern float DAT_14371a2f8;
extern int BGSRelationship_iNumericValueForRelationShip[];

// src: PC_PDB_2019 0x140eb3d10
bool PlayerCharacter::CalculateRelationshipShouldIgnoreCrime(Actor const* apActor, unsigned int aiCrimeGold)
{
    bool result = true;
    if (apActor) {
        TESNPC* npc = Actor_GetNPC(apActor);
        if (npc) {
            int threshold = (int)((float)aiCrimeGold * DAT_14371a2f8 + (float)DAT_14371a2e0);
            int level = BGSRelationship_GetRelationshipLevel(Actor_GetNPC(this), npc);
            if (threshold <= BGSRelationship_iNumericValueForRelationShip[level]) {
                result = false;
            }
        }
    }
    return result;
}
}   // namespace f4m_140eb3d10

// @f4 0x140eb3dc0
// PlayerCharacter::SetLightTarget   playercharacter.cpp:15144
namespace f4m_140eb3dd0 {
struct Local8;
struct Result0;
struct Object;

struct Local8
{
	char pad00[0x8];
};

struct Result0
{
	unsigned int u0;
};

struct Object
{
	char pad00[0xbb8];
	unsigned int ubb8;
};

Result0* BSPointerHandleManagerInterface_CreateHandle(void*);

void PlayerCharacter_SetLightTarget(Object* apThis)
{
	Local8 kLocal8;
	Result0* r0 = BSPointerHandleManagerInterface_CreateHandle(&kLocal8);
	apThis->ubb8 = r0->u0;
}
}   // namespace f4m_140eb3dd0

// @f4 0x140eb3fc0
// PlayerCharacter::ModCrimeGoldValue   playercharacter.cpp:12823
namespace f4m_140eb3fd0 {
// src: RTTI
class TESFaction;
struct Player_140eb3fd0;

struct PlayerVtbl_140eb3fd0
{
    void* slots0[214];
    void (*unk6b0)(Player_140eb3fd0* self, TESFaction* apFaction, bool abViolent, unsigned int auiValue);
    void* slots215[93];
    int (*unk9a0)(Player_140eb3fd0* self, TESFaction* apFaction);
    int (*unk9a8)(Player_140eb3fd0* self, TESFaction* apFaction);
};

struct Player_140eb3fd0
{
    PlayerVtbl_140eb3fd0* vtbl;
};

// src: PC_PDB_2019 0x140eb3fd0
unsigned int PlayerCharacter_ModCrimeGoldValue(Player_140eb3fd0* self, TESFaction* apFaction, bool abViolent, int aiValue)
{
    unsigned int uiNewValue = 0;
    if (apFaction)
    {
        int iSum = (abViolent ? self->vtbl->unk9a0(self, apFaction)
                              : self->vtbl->unk9a8(self, apFaction)) + aiValue;
        uiNewValue = iSum > 0 ? iSum : 0;
        self->vtbl->unk6b0(self, apFaction, abViolent, uiNewValue);
    }
    return uiNewValue;
}
}   // namespace f4m_140eb3fd0

// @f4 0x140eb4a00
// PlayerCharacter::ModStolenItemValueNoCrime   playercharacter.cpp:13044
namespace f4m_140eb4a10 {
extern "C" uint32_t PlayerCharacter_GetStolenItemValueNoCrime(void* self, void* ptr);
extern "C" void PlayerCharacter_SetStolenItemValueNoCrime(void* self, void* ptr, uint32_t value);

extern "C" void PlayerCharacter_ModStolenItemValueNoCrime(void* self, void* ptr, uint32_t value)
{
    if (ptr == nullptr)
        return;
    uint32_t base = PlayerCharacter_GetStolenItemValueNoCrime(self, ptr);
    uint32_t sum = value + base;
    PlayerCharacter_SetStolenItemValueNoCrime(self, ptr, sum);
}
}   // namespace f4m_140eb4a10

// @f4 0x140eb4b70
// PlayerCharacter::ModStolenItemValueCrime   playercharacter.cpp:13073
namespace f4m_140eb4b80 {
struct QueueItem;

struct ItemQueue {
    void PlayerCharacter_ModStolenItemValueCrime(QueueItem* item, uint32_t extra);
    uint32_t PlayerCharacter_GetStolenItemValueCrime(QueueItem* item);
    void PlayerCharacter_SetStolenItemValueCrime(QueueItem* item, uint32_t total);
};

// Re-queues item with extra added to its current count.
void ItemQueue::PlayerCharacter_ModStolenItemValueCrime(QueueItem* item, uint32_t extra) {
    if (item) {
        PlayerCharacter_SetStolenItemValueCrime(item, extra + PlayerCharacter_GetStolenItemValueCrime(item));
    }
}
}   // namespace f4m_140eb4b80

// @f4 0x140eb5ab0
// PlayerCharacter::CalculateDaysInJail   playercharacter.cpp:13923
namespace f4m_140eb5ac0 {
extern "C" uint32_t DAT_14372af08;
extern "C" uint32_t DAT_14372af20;

struct VTable_140eb5ac0 {
    uint64_t unk_field_1[217];
    uint32_t (*func_6c8)(void*);
};

struct Object_140eb5ac0 {
    VTable_140eb5ac0* vtable;
};

extern "C" uint32_t PlayerCharacter_CalculateDaysInJail(Object_140eb5ac0* self)
{
    uint32_t divisor = DAT_14372af08;
    uint32_t result = self->vtable->func_6c8(self);
    uint32_t limit = DAT_14372af20;
    uint32_t quotient = result / divisor;
    if ((int32_t)quotient > (int32_t)limit) {
        return limit;
    }
    if ((int32_t)quotient < 1) {
        quotient = 1;
    }
    return quotient;
}
}   // namespace f4m_140eb5ac0

// @f4 0x140eb5c20
// PlayerCharacter::GetLookingAtLocation   playercharacter.cpp:10265
namespace f4m_140eb5c30 {
// PlayerCharacter, virtual function slot 123 (src: RTTI). Only the part this
// function reads is modelled here.
struct Float3
{
    float x;
    float y;
    float z;
};

class PlayerCharacter
{
public:
    virtual void engineSlot0() = 0;
    virtual void engineSlot1() = 0;
    virtual void engineSlot2() = 0;
    virtual void engineSlot3() = 0;
    virtual void engineSlot4() = 0;
    virtual void engineSlot5() = 0;
    virtual void engineSlot6() = 0;
    virtual void engineSlot7() = 0;
    virtual void engineSlot8() = 0;
    virtual void engineSlot9() = 0;
    virtual void engineSlot10() = 0;
    virtual void engineSlot11() = 0;
    virtual void engineSlot12() = 0;
    virtual void engineSlot13() = 0;
    virtual void engineSlot14() = 0;
    virtual void engineSlot15() = 0;
    virtual void engineSlot16() = 0;
    virtual void engineSlot17() = 0;
    virtual void engineSlot18() = 0;
    virtual void engineSlot19() = 0;
    virtual void engineSlot20() = 0;
    virtual void engineSlot21() = 0;
    virtual void engineSlot22() = 0;
    virtual void engineSlot23() = 0;
    virtual void engineSlot24() = 0;
    virtual void engineSlot25() = 0;
    virtual void engineSlot26() = 0;
    virtual void engineSlot27() = 0;
    virtual void engineSlot28() = 0;
    virtual void engineSlot29() = 0;
    virtual void engineSlot30() = 0;
    virtual void engineSlot31() = 0;
    virtual void engineSlot32() = 0;
    virtual void engineSlot33() = 0;
    virtual void engineSlot34() = 0;
    virtual void engineSlot35() = 0;
    virtual void engineSlot36() = 0;
    virtual void engineSlot37() = 0;
    virtual void engineSlot38() = 0;
    virtual void engineSlot39() = 0;
    virtual void engineSlot40() = 0;
    virtual void engineSlot41() = 0;
    virtual void engineSlot42() = 0;
    virtual void engineSlot43() = 0;
    virtual void engineSlot44() = 0;
    virtual void engineSlot45() = 0;
    virtual void engineSlot46() = 0;
    virtual void engineSlot47() = 0;
    virtual void engineSlot48() = 0;
    virtual void engineSlot49() = 0;
    virtual void engineSlot50() = 0;
    virtual void engineSlot51() = 0;
    virtual void engineSlot52() = 0;
    virtual void engineSlot53() = 0;
    virtual void engineSlot54() = 0;
    virtual void engineSlot55() = 0;
    virtual void engineSlot56() = 0;
    virtual void engineSlot57() = 0;
    virtual void engineSlot58() = 0;
    virtual void engineSlot59() = 0;
    virtual void engineSlot60() = 0;
    virtual void engineSlot61() = 0;
    virtual void engineSlot62() = 0;
    virtual void engineSlot63() = 0;
    virtual void engineSlot64() = 0;
    virtual void engineSlot65() = 0;
    virtual void engineSlot66() = 0;
    virtual void engineSlot67() = 0;
    virtual void engineSlot68() = 0;
    virtual void engineSlot69() = 0;
    virtual void engineSlot70() = 0;
    virtual void engineSlot71() = 0;
    virtual void engineSlot72() = 0;
    virtual void engineSlot73() = 0;
    virtual void engineSlot74() = 0;
    virtual void engineSlot75() = 0;
    virtual void engineSlot76() = 0;
    virtual void engineSlot77() = 0;
    virtual void engineSlot78() = 0;
    virtual void engineSlot79() = 0;
    virtual void engineSlot80() = 0;
    virtual void engineSlot81() = 0;
    virtual void engineSlot82() = 0;
    virtual void engineSlot83() = 0;
    virtual void engineSlot84() = 0;
    virtual void engineSlot85() = 0;
    virtual void engineSlot86() = 0;
    virtual void engineSlot87() = 0;
    virtual void engineSlot88() = 0;
    virtual void engineSlot89() = 0;
    virtual void engineSlot90() = 0;
    virtual void engineSlot91() = 0;
    virtual void engineSlot92() = 0;
    virtual void engineSlot93() = 0;
    virtual void engineSlot94() = 0;
    virtual void engineSlot95() = 0;
    virtual void engineSlot96() = 0;
    virtual void engineSlot97() = 0;
    virtual void engineSlot98() = 0;
    virtual void engineSlot99() = 0;
    virtual void engineSlot100() = 0;
    virtual void engineSlot101() = 0;
    virtual void engineSlot102() = 0;
    virtual void engineSlot103() = 0;
    virtual void engineSlot104() = 0;
    virtual void engineSlot105() = 0;
    virtual void engineSlot106() = 0;
    virtual void engineSlot107() = 0;
    virtual void engineSlot108() = 0;
    virtual void engineSlot109() = 0;
    virtual void engineSlot110() = 0;
    virtual void engineSlot111() = 0;
    virtual void engineSlot112() = 0;
    virtual void engineSlot113() = 0;
    virtual void engineSlot114() = 0;
    virtual void engineSlot115() = 0;
    virtual void engineSlot116() = 0;
    virtual void engineSlot117() = 0;
    virtual void engineSlot118() = 0;
    virtual void engineSlot119() = 0;
    virtual void engineSlot120() = 0;
    virtual void engineSlot121() = 0;
    virtual void engineSlot122() = 0;
    virtual void engineSlot123() = 0;
    virtual void engineSlot124() = 0;
    virtual void engineSlot125() = 0;
    virtual void engineSlot126() = 0;
    virtual void engineSlot127() = 0;
    virtual void engineSlot128() = 0;
    virtual void engineSlot129() = 0;
    virtual void engineSlot130() = 0;
    virtual void engineSlot131() = 0;
    virtual void engineSlot132() = 0;
    virtual void engineSlot133() = 0;
    virtual void engineSlot134() = 0;
    virtual void engineSlot135() = 0;
    virtual void engineSlot136() = 0;
    virtual void engineSlot137() = 0;
    virtual void engineSlot138() = 0;
    virtual void engineSlot139() = 0;
    virtual void engineSlot140() = 0;
    virtual void engineSlot141() = 0;
    // Query that decides whether the fallback offset is used.
    virtual bool useFallbackOffset() = 0;

    Float3* ComputeAttachmentOffset(Float3* aResult);
};

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_1437960a0;
extern void* DAT_1458ceb28;

extern bool PlayerCamera_GetCameraPosition(void* aManager, Float3* aOut, bool aFlag);
extern Float3* Actor_GetLookingAtLocation(void* aSelf, Float3* aBuf);

// src: reasoned - PlayerCharacter virtual slot 123; fills a 3-float offset with
// defaults, then resolves it through the character or a manager.
Float3* PlayerCharacter::ComputeAttachmentOffset(Float3* aResult)
{
    aResult->x = NiPoint3_ZERO;
    aResult->y = DAT_145c08da4;
    aResult->z = DAT_145c08da8;

    if (!useFallbackOffset())
    {
        if (PlayerCamera_GetCameraPosition(DAT_1458ceb28, aResult, true))
        {
            aResult->z += DAT_1437960a0;
            return aResult;
        }
    }

    Float3 buffered;
    Float3* source = Actor_GetLookingAtLocation(this, &buffered);
    *aResult = *source;
    return aResult;
}
}   // namespace f4m_140eb5c30

// @f4 0x140eb7610
// PlayerCharacter::IsFriendAnOwner   playercharacter.cpp:15103
namespace f4m_140eb7620 {
struct TESNPC;

struct TESForm
{
    uint8_t pad0[0x1a];
    uint8_t formType;
};

struct PlayerCharacter
{
    bool IsFriendAnOwner(TESForm* apOwner, int aiValue) const; // src: PC_PDB_2019 0x140eb7620
};

struct PlayerCharacterVTable
{
    uint8_t pad0[0x850];
    bool (*IsInFaction)(PlayerCharacter* apSelf, TESFaction* apFaction);
};

extern Actor* pPlayer_f;
TESNPC* Actor_GetNPC(Actor* apActor);
int PlayerCharacter_GetOwnerFactionFriendshipValue(const PlayerCharacter* apSelf, TESFaction* apFaction);
int BGSRelationship_GetRelationshipFavorPointsValue(const TESNPC* apFirst, const TESNPC* apSecond);

// src: PC_PDB_2019 0x140eb7620
bool PlayerCharacter::IsFriendAnOwner(TESForm* apOwner, int aiValue) const
{
    bool result = false;
    if (apOwner != nullptr)
    {
        if (apOwner == reinterpret_cast<TESForm*>(Actor_GetNPC(pPlayer_f)))
        {
            result = true;
        }
        else if (apOwner->formType == 14)
        {
            int value = PlayerCharacter_GetOwnerFactionFriendshipValue(this, reinterpret_cast<TESFaction*>(apOwner));
            if (value > 1 && aiValue <= value)
                result = true;
            else
                result = reinterpret_cast<PlayerCharacterVTable*>(*reinterpret_cast<void**>(const_cast<PlayerCharacter*>(this)))
                    ->IsInFaction(const_cast<PlayerCharacter*>(this), reinterpret_cast<TESFaction*>(apOwner));
        }
        else
        {
            int value = BGSRelationship_GetRelationshipFavorPointsValue(Actor_GetNPC(pPlayer_f), reinterpret_cast<TESNPC*>(apOwner));
            int cmpValue = value;
            if (value > 1)
            {
                if (aiValue <= cmpValue)
                    result = true;
            }
        }
    }
    return result;
}
}   // namespace f4m_140eb7620

// @f4 0x140eb78a0
// PlayerCharacter::GetMapMarkerArray   playercharacter.cpp:14182
namespace f4m_140eb78b0 {
extern "C" {
extern BSSpinLock DAT_145ac7c28;
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
void BSTArray_CopyTo(void* sub, void* arg);
}

struct _140eb78b0_AutoLock {
    BSSpinLock* lock;
    _140eb78b0_AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(l, 0); }
    ~_140eb78b0_AutoLock() {
        uint32_t old = lock->lockCount;
        uint32_t next = old - 1;
        if (next == 0) {
            lock->owningThread = next;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
};

struct _LockedUpdater_140eb78b0 {
    uint8_t pad00[0x738];
    uint8_t sub[8];

    void UpdateLocked_140eb78b0(void* arg);
};

// Acquires global spin-lock and updates member subobject via BSTArray_CopyTo.
// src: reasoned name
void _LockedUpdater_140eb78b0::UpdateLocked_140eb78b0(void* arg) {
    _140eb78b0_AutoLock guard(&DAT_145ac7c28);
    BSTArray_CopyTo(sub, arg);
}
}   // namespace f4m_140eb78b0

// @f4 0x140eb7be0
// PlayerCharacter::GetAssumedIdentity   playercharacter.cpp:14488
namespace f4m_140eb7bf0 {
void BSPointerHandleManagerInterface_GetSmartPointer_3(void* self, void** out);

struct RefCountedSubobject_140eb7bf0 {
    virtual void unk00();
    virtual void unk08();

    long refCount;
};

struct RefCountedNode_140eb7bf0 {
    unsigned char unk00[0x20];
    RefCountedSubobject_140eb7bf0 subobject;
};

RefCountedNode_140eb7bf0* PlayerCharacter_GetAssumedIdentity(void* self)
{
    RefCountedNode_140eb7bf0* result = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_3((char*)self + 0xcec, (void**)&result);
    if (result != 0) {
        RefCountedSubobject_140eb7bf0* subobject = &result->subobject;
        int remaining = _InterlockedDecrement(&subobject->refCount);
        if ((remaining & 0x3ff) == 0)
            subobject->unk08();
    }
    return result;
}
}   // namespace f4m_140eb7bf0

// @f4 0x140eb7f60
// PlayerCharacter::GetIsPlayerOwner   playercharacter.cpp:14609
namespace f4m_140eb7f70 {
class PlayerCharacter;

// src: RTTI (slot 10 of PlayerCharacter's vtable); the function's name is not known. It returns true.
bool PlayerCharacter_GetIsPlayerOwner(PlayerCharacter* object)
{
    return true;
}
}   // namespace f4m_140eb7f70

// @f4 0x140eb8a70
// PlayerCharacter::CopyTintingDataFrom   playercharacter.cpp:16710
namespace f4m_140eb8a80 {
struct Member_140eb8a80;

void BGSCharacterTint_Entries_CopyFrom(Member_140eb8a80* member);

struct Object_140eb8a80
{
    void PlayerCharacter_CopyTintingDataFrom();

    uint8_t unk00[0xD00];
    Member_140eb8a80* member; // 0xD00
};

// Forwards to the member.
void Object_140eb8a80::PlayerCharacter_CopyTintingDataFrom()
{
    BGSCharacterTint_Entries_CopyFrom(member);
}
}   // namespace f4m_140eb8a80

// @f4 0x140eb8ab0
// PlayerCharacter::SetTintingData   playercharacter.cpp:16725
namespace f4m_140eb8ac0 {
// src: PC_PDB_2019 0x140d74610
enum SEX
{
    SEX_NONE = -1
};

namespace BGSCharacterTint
{
namespace Template
{
// src: PC_PDB_2019 0x1402a4980
class Groups;
}

// src: PC_PDB_2019 0x1402a4980
class Entries
{
public:
    // src: PC_PDB_2019 0x1402a4980
    void SetEntryData(const Template::Groups& arGroups, unsigned short ausID, float afValue,
        unsigned int auiColor);
};
}

struct FaceData_140eb8ac0
{
    BGSCharacterTint::Template::Groups* tintGroups;
};

struct Race_140eb8ac0
{
    char unk00[0x698];
    FaceData_140eb8ac0* faceData[2];

    BGSCharacterTint::Template::Groups* GetTintGroups(SEX aeSex) const
    {
        return faceData[aeSex] ? faceData[aeSex]->tintGroups : 0;
    }
};

// src: PC_PDB_2019 0x140d74610
class Actor
{
public:
    SEX GetSex() const;  // src: PC_PDB_2019 0x140d74610
};

// src: PC_PDB_2019 0x140eb8ac0
class PlayerCharacter : public Actor
{
public:
    void SetTintingData(unsigned short ausID, float afValue, unsigned int auiColor);

    char unk00[0xd00];
    BGSCharacterTint::Entries* pTintingData;
    char unkd08[8];
    Race_140eb8ac0* pCharGenRace;
};

// src: PC_PDB_2019 0x140eb8ac0
void PlayerCharacter::SetTintingData(unsigned short ausID, float afValue, unsigned int auiColor)
{
    if (pCharGenRace)
    {
        BGSCharacterTint::Template::Groups* groups = pCharGenRace->GetTintGroups(GetSex());
        if (groups)
            pTintingData->SetEntryData(*groups, ausID, afValue, auiColor);
    }
}
}   // namespace f4m_140eb8ac0

// @f4 0x140eb8b30
// PlayerCharacter::RefreshMagicForUI   playercharacter.cpp:15023
namespace f4m_140eb8b40 {
// The process-wide manager pointer.  src: reasoned name
extern "C" void* DAT_1458d0898;

// Returns the current console object.  src: traced callee
extern "C" void* InterfaceStrings_QConsole();
// Tests the manager against the console object.  src: traced callee
extern "C" bool UI_GetMenuOpen(void* manager, void* object);
// Applies a float value to the sub-object.  src: traced callee
extern "C" void MagicTarget_UpdateTarget(void* object, float value);

// The manager layout; only the count at +0x1e0 is read.  src: reasoned name
struct Manager {
    uint8_t m_pad00[0x1e0];
    uint32_t m_count1e0;  // +0x1e0
};

// The owner object; only the flag at +0xb6c is read.  src: reasoned name
struct Owner {
    uint8_t m_pad00[0xb6c];
    uint32_t m_fieldB6C;  // +0xb6c
};

// src: reasoned name — refreshes the owner's sub-object when the manager allows.
void PlayerCharacter_RefreshMagicForUI(Owner* self)
{
    Manager* manager = (Manager*)DAT_1458d0898;

    if (manager->m_count1e0 > 0)
    {
        if (self->m_fieldB6C != 0)
            return;

        if (UI_GetMenuOpen(manager, InterfaceStrings_QConsole()))
            return;

        MagicTarget_UpdateTarget((char*)self + 0x110, 0.0f);
    }
}
}   // namespace f4m_140eb8b40

// @f4 0x140eb8bf0
// PlayerCharacter::GetChallengeTestInfo   playercharacter.cpp:16736
namespace f4m_140eb8c00 {
struct Form;
Form* TESForm_GetFormByNumericID(uint32_t formId);

struct FormReferenceOwner {
    uint8_t objectState[0x9f0];
    uint32_t linkedFormId;

    Form* PlayerCharacter_GetChallengeTestInfo() const;
};

Form* FormReferenceOwner::PlayerCharacter_GetChallengeTestInfo() const
{
    const uint32_t formId = linkedFormId;
    return formId ? TESForm_GetFormByNumericID(formId) : nullptr;
}
}   // namespace f4m_140eb8c00

// @f4 0x140eb8de0
// PlayerCharacter::CanSaveOnPause   playercharacter.cpp:15243
namespace f4m_140eb8df0 {
// The float getter.  src: traced callee
extern "C" float Actor_GetHealthPercentage(void* p);

// The comparison threshold.  src: reasoned name
extern "C" float DAT_143795d20;

// The object's virtual table; slot 254 is the predicate.  src: reasoned name
struct SelfVTable {
    void* m_pad000[254];
    bool (*m_pMethod254)(void* self);   // +0x7f0
};

// The object.  src: reasoned name
struct Self {
    SelfVTable* m_pVTable;   // +0x00
};

// Returns true when the object is active and its value exceeds the threshold.
bool PlayerCharacter_CanSaveOnPause(Self* self)
{
    if (!self->m_pVTable->m_pMethod254(self))
    {
        float threshold = DAT_143795d20;
        float value = Actor_GetHealthPercentage(self);
        if (value > threshold)
            return true;
    }

    return false;
}
}   // namespace f4m_140eb8df0

// @f4 0x140eb8e30
// PlayerCharacter::StartPowerAttackCoolDown   playercharacter.cpp:15335
namespace f4m_140eb8e40 {
// Starts the power attack cooldown: the timer takes the cooldown setting's value.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

extern float DAT_143726768;   // the cooldown setting's value

// src: RTTI (PlayerCharacter); powerAttackTimer after CommonLibF4 PlayerCharacter.h
class PlayerCharacter
{
public:
    virtual ~PlayerCharacter();
    void PlayerCharacter_StartPowerAttackCoolDown();

    unsigned char unknown008[0xB94];
    float powerAttackTimer;   // B9C
};

void PlayerCharacter::PlayerCharacter_StartPowerAttackCoolDown()
{
    powerAttackTimer = DAT_143726768;
}
}   // namespace f4m_140eb8e40

// @f4 0x140eb8e50
// PlayerCharacter::IsPowerAttackCoolingDown   playercharacter.cpp:15342
namespace f4m_140eb8e60 {
// Whether the power attack is cooling down: its timer is above zero.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (PlayerCharacter); powerAttackTimer after CommonLibF4 PlayerCharacter.h
class PlayerCharacter
{
public:
    virtual ~PlayerCharacter();
    bool PlayerCharacter_IsPowerAttackCoolingDown() const;

    unsigned char unknown008[0xB94];
    float powerAttackTimer;   // B9C
};

bool PlayerCharacter::PlayerCharacter_IsPowerAttackCoolingDown() const
{
    return !(powerAttackTimer <= 0.0f);
}
}   // namespace f4m_140eb8e60

// @f4 0x140eb8f30
// PlayerCharacter::WornArmorChanged   playercharacter.cpp:15365
namespace f4m_140eb8f40 {
// Worn armor changed: when the player has an inventory list, its cached weight is marked for recount and the change is handled as on any reference.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSInventoryList)
class BGSInventoryList
{
public:
    void BGSInventoryList_SetCachedWeightDirty();   // marks the cached weight for recount
};

// src: RTTI (TESObjectREFR); inventoryList after CommonLibF4 TESObjectREFRs.h
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    void TESObjectREFR_GetWeightInContainer();   // the reference's own handling

    unsigned char unknown008[0xF0];
    BGSInventoryList* inventoryList;   // 0F8
};

// src: RTTI (PlayerCharacter; bases Actor, TESObjectREFR)
class PlayerCharacter : public TESObjectREFR
{
public:
    void PlayerCharacter_WornArmorChanged();
};

void PlayerCharacter::PlayerCharacter_WornArmorChanged()
{
    if (inventoryList)
    {
        inventoryList->BGSInventoryList_SetCachedWeightDirty();
        TESObjectREFR::TESObjectREFR_GetWeightInContainer();
    }
}
}   // namespace f4m_140eb8f40

// @f4 0x140eb8fe0
// PlayerCharacter::GetAllowPromoteToPersistent   playercharacter.cpp:15433
namespace f4m_140eb8ff0 {
class PlayerCharacter;

// src: RTTI (slot 89 of PlayerCharacter's vtable); the function's name is not known. It returns false.
bool PlayerCharacter_GetAllowPromoteToPersistent(PlayerCharacter* object)
{
    return false;
}
}   // namespace f4m_140eb8ff0

// @f4 0x140eb9370
// PlayerCharacter::TogglePipboyLight   playercharacter.cpp:15917
namespace f4m_140eb9380 {
uint64_t UIUtils_PlayMenuSound(uint64_t);
uint64_t PlayerCharacter_ShowPipboyLight(uint64_t, bool, uint32_t);
uint64_t BSInputDeviceManager_SetInputDeviceLightState(uint64_t, uint32_t, bool);

extern unsigned char DAT_142d45798[];
extern unsigned char DAT_142d457b0[];
extern uint64_t DAT_145a5f668;

uint64_t PlayerCharacter_TogglePipboyLight(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xc38);
    UIUtils_PlayMenuSound((value1 != 0) ? reinterpret_cast<uintptr_t>(DAT_142d45798) : reinterpret_cast<uintptr_t>(DAT_142d457b0));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0xc38);
    PlayerCharacter_ShowPipboyLight(arg1, value3 == 0, 0);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0xc38);
    const uint64_t value6 = DAT_145a5f668;
    return BSInputDeviceManager_SetInputDeviceLightState(value6, 2, value5 != 0);
}
}   // namespace f4m_140eb9380

// @f4 0x140eb93e0
// PlayerCharacter::IsPipboyLightOn   playercharacter.cpp:15926
namespace f4m_140eb93f0 {
struct Obj {
    char m_pad_0x0[0xc38];
    void* m_value;
};

bool PlayerCharacter_IsPipboyLightOn(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_140eb93f0

// @f4 0x140eb99a0
// PlayerCharacter::QHoloTapeScene   playercharacter.cpp:10853
namespace f4m_140eb99b0 {
struct FUN_140eb99b0_Object;
uint32_t BGSNote_GetNoteScene(FUN_140eb99b0_Object* object);

// Reasoned: BGSNote_GetNoteScene of the object at 0xa40, or 0.
struct FUN_140eb99b0_Owner
{
    uint32_t PlayerCharacter_QHoloTapeScene() const;

    uint8_t               unk000[0xa40];
    FUN_140eb99b0_Object* object; // 0xa40
};

uint32_t FUN_140eb99b0_Owner::PlayerCharacter_QHoloTapeScene() const
{
    return object ? BGSNote_GetNoteScene(object) : 0;
}
}   // namespace f4m_140eb99b0

// @f4 0x140eb9f00
// PlayerCharacter::StartHolotapeSoundfile   playercharacter.cpp:16279
namespace f4m_140eb9f10 {
// src: reasoned (the parts of the three inputs the effect uses)
struct PartA_140eb9f10 { uint8_t unk00[0x20]; uint8_t data[0x10]; }; // data at 0x20
struct PartB_140eb9f10 { uint8_t unk00[0x20]; uint8_t data[0x10]; }; // data at 0x20
struct PartC_140eb9f10 { uint8_t unk00[0x30]; uint8_t data[0x10]; }; // data at 0x30

void* BSAudioManager_QInstance();
void  BSAudioManager_GetSoundHandle(void* device, void* effect, void* a, float start, uint32_t flags, void* extra);
void  BSSoundHandle_SetOutputModel(void* effect, void* b);
void  BSSoundHandle_SetSoundCategory(void* effect, void* c, uint32_t durationMs);
void  BSSoundHandle_Play(void* effect);

// src: reasoned
struct Owner_140eb9f10
{
    void PlayerCharacter_StartHolotapeSoundfile(PartA_140eb9f10* a, PartB_140eb9f10* b, PartC_140eb9f10* c);

    uint8_t unk000[0xA48];
    uint8_t effect[0x40]; // 0xA48
};

// Sets the owner's effect up from the three inputs (each optional) and starts it.
void Owner_140eb9f10::PlayerCharacter_StartHolotapeSoundfile(PartA_140eb9f10* a, PartB_140eb9f10* b, PartC_140eb9f10* c)
{
    BSAudioManager_GetSoundHandle(BSAudioManager_QInstance(), effect, a ? a->data : NULL, 0.0f, 0x10, NULL);
    BSSoundHandle_SetOutputModel(effect, b ? b->data : NULL);
    BSSoundHandle_SetSoundCategory(effect, c ? c->data : NULL, 1000);
    BSSoundHandle_Play(effect);
}
}   // namespace f4m_140eb9f10

// @f4 0x140eb9fb0
// PlayerCharacter::SetStimpakTarget   playercharacter.cpp:16366
namespace f4m_140eb9fc0 {
struct TargetStruct
{
    uint8_t unk00[0xd40];
    void* unk_d40;
};

struct SourceStruct
{
    uint8_t unk00[0x170];
    uint32_t type;
};

extern "C" void PlayerCharacter_SetStimpakTarget(TargetStruct* self, SourceStruct* source)
{
    if (source != nullptr)
    {
        if (source->type == 5)
        {
            self->unk_d40 = source;
            return;
        }
    }

    self->unk_d40 = nullptr;
}
}   // namespace f4m_140eb9fc0

// @f4 0x140eba2b0
// PlayerCharacter::IsReadyForAttach   playercharacter.cpp:16444
namespace f4m_140eba2c0 {
// Whether the player is ready to attach: the actor's version says so and BGSAnimationSystemUtils_IsAnimationSubGraphLoaded agrees for the Pip-Boy
// animation subgraphs.
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.

class IO_TASK_PRIORITY;

// src: CommonLibF4 BSTSmallArray.h (two subgraph handles kept inline)
struct PipboyAnimSubGraphs
{
    unsigned char unknown000[0x20];
};

// src: RTTI (Actor)
class Actor
{
public:
    virtual ~Actor();

    bool Actor_IsReadyForAttach(const IO_TASK_PRIORITY& priority) const;   // Actor::IsReadyForAttach (src: CommonLibF4 TESObjectREFRs.h, slot 8A)
    bool BGSAnimationSystemUtils_IsAnimationSubGraphLoaded(const PipboyAnimSubGraphs& subGraphs, const IO_TASK_PRIORITY& priority) const;
};

// src: RTTI (PlayerCharacter; Actor first), pipboyAnimSubGraph after CommonLibF4 PlayerCharacter.h
class PlayerCharacter : public Actor
{
public:
    bool IsReadyForAttach(const IO_TASK_PRIORITY& priority) const;   // src: CommonLibF4 TESObjectREFRs.h (TESObjectREFR slot 8A; vtable from the f4decomp symbol map)

    unsigned char unknown008[0x8C0];
    PipboyAnimSubGraphs pipboyAnimSubGraph;   // 8C8 (BSTSmallArray<SubgraphHandle, 2>)
};

bool PlayerCharacter::IsReadyForAttach(const IO_TASK_PRIORITY& priority) const
{
    if (Actor_IsReadyForAttach(priority) && BGSAnimationSystemUtils_IsAnimationSubGraphLoaded(pipboyAnimSubGraph, priority))
        return true;
    return false;
}
}   // namespace f4m_140eba2c0

// @f4 0x140eba330
// PlayerCharacter::SetVATSCriticalCount   playercharacter.cpp:16456
namespace f4m_140eba340 {
struct Obj {
    char m_pad[0xd4c];
    int m_value;
};

void PlayerCharacter_SetVATSCriticalCount(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_140eba340

// @f4 0x140ebae80
// PlayerCharacter::RequestSpellExpiredFeedback   playercharacter.cpp:17485
namespace f4m_140ebae90 {
void SpellExpiredFeedback_Request();

void PlayerCharacter_RequestSpellExpiredFeedback(void)
{
    SpellExpiredFeedback_Request();
    return;
}
}   // namespace f4m_140ebae90

// @f4 0x140ebb810
// PlayerCharacter::UpdateMotionDrivenState   playercharacter.cpp:10832
namespace f4m_140ebb820 {
struct Object_140ebb820;

struct Owner_140ebb820 {
    uint8_t unk00[0xdf4];
    uint8_t state;
};

struct Holder_140ebb820 {
    void* unk00;
};

Holder_140ebb820* Actor_QMovementControllerNPC(Object_140ebb820* actor);
void MovementControllerNPC_SetControlsDriven(void* object);
void MovementControllerNPC_SetAIDriven(void* object);
void Actor_ClearLookAtTarget(Object_140ebb820* actor);
void Actor_UpdateMotionDrivenState(Object_140ebb820* actor);

void PlayerCharacter_UpdateMotionDrivenState(Object_140ebb820* actor)
{
    Owner_140ebb820* owner = reinterpret_cast<Owner_140ebb820*>(actor);
    uint8_t state = owner->state;

    if (state != 0)
    {
        switch (state)
        {
        case 1:
            MovementControllerNPC_SetAIDriven(Actor_QMovementControllerNPC(actor)->unk00);
            Actor_ClearLookAtTarget(actor);
            break;
        case 2:
            MovementControllerNPC_SetControlsDriven(Actor_QMovementControllerNPC(actor)->unk00);
            break;
        }
        owner->state = 0;
    }

    Actor_UpdateMotionDrivenState(actor);
}
}   // namespace f4m_140ebb820

// @f4 0x140ebc120
// PlayerCharacter::ProcessEvent   playercharacter.cpp:15263
namespace f4m_140ebc130 {
extern "C" void Actor_ClearCachedActorValues(void* self, uint32_t value);
extern "C" uint32_t DAT_1437959c4;

struct Param_140ebc130 {
    uint64_t unk00;
    uint8_t unk08;
};

extern "C" int32_t PlayerCharacter_ProcessEvent_2(void* self, Param_140ebc130* param)
{
    if (param->unk08 != 0) {
        DAT_1437959c4 = 0;
        Actor_ClearCachedActorValues(reinterpret_cast<uint8_t*>(self) - 0x498, 0);
    } else {
        DAT_1437959c4 = 0xFFFFFFFF;
    }
    return 0;
}
}   // namespace f4m_140ebc130

// @f4 0x140ebc570
// PlayerCharacter::ProcessEvent   playercharacter.cpp:15282
namespace f4m_140ebc580 {
extern "C" void* pPlayer_f;
extern "C" void BGSEntryPoint_HandleEntryPoint(uint32_t id, void* param, float* out);
extern "C" void PerkUtilities_PreloadGrenadeTrajectory();

extern "C" int32_t PlayerCharacter_ProcessEvent_4(uint8_t* self)
{
    float value = 0.0f;
    BGSEntryPoint_HandleEntryPoint(0x6E, pPlayer_f, &value);
    *reinterpret_cast<int32_t*>(self + 0x898) = static_cast<int32_t>(value);
    PerkUtilities_PreloadGrenadeTrajectory();
    return 0;
}
}   // namespace f4m_140ebc580

// @f4 0x140ec04e0
// PlayerCharacter::GetAnimationCanBeInterpolated   playercharacter.cpp:5818
namespace f4m_140ec04f0 {
class PlayerCharacter;

bool PlayerCharacter_GetAnimationCanBeInterpolated(const PlayerCharacter*)
{
    return false;
}
}   // namespace f4m_140ec04f0

// @f4 0x140ec0520
// PlayerCharacter::GetBehaviorRootNameOverrides   playercharacter.cpp:5833
namespace f4m_140ec0530 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual unsigned char V142();
	char pad08[0x2f8];
	unsigned __int64 u300;
};

unsigned char AIProcess_GetSubGraphIdleManagerRoots(unsigned __int64, unsigned char, unsigned __int64);

unsigned char PlayerCharacter_GetBehaviorRootNameOverrides(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 v0 = apThis->u300;
	if (v0)
	{
	unsigned char r0 = apThis->V142();
	unsigned char r1 = AIProcess_GetSubGraphIdleManagerRoots(v0, !(unsigned char)r0, auiArg1);
	if ((unsigned char)r1)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140ec0530

// @f4 0x140ec07a0
// PlayerCharacter::GetResponseString   playercharacter.cpp:13754
namespace f4m_140ec07b0 {
extern char FixedStrings_strPlayerResponse;

class BGSProcedureRangeExecState
{
public:
    const void* PlayerCharacter_GetResponseString() const;
};

const void* BGSProcedureRangeExecState::PlayerCharacter_GetResponseString() const
{
    return &FixedStrings_strPlayerResponse;
}
}   // namespace f4m_140ec07b0

// @f4 0x140ec0a80
// PlayerCharacter::ComputeMotionFeedbackSpeedAndDirection   playercharacter.cpp:3830
namespace f4m_140ec0a90 {
extern bool DAT_143795e30;

extern bool AIProcess_ComputeMotionFeedbackSpeedAndDirection(void* object);

struct Object
{
    uint8_t unknown000[0x300];
    void* unknown300;
};

bool PlayerCharacter_ComputeMotionFeedbackSpeedAndDirection(Object* object)
{
    void* field = object->unknown300;
    if (field == nullptr)
        return false;
    if (DAT_143795e30)
        return AIProcess_ComputeMotionFeedbackSpeedAndDirection(field);
    return false;
}
}   // namespace f4m_140ec0a90

// @f4 0x140ec1a60
// PlayerCharacter::ShouldPlayLargeDeltas   playercharacter.cpp:15807
namespace f4m_140ec1a70 {
// The character-state enum and the Havok character context.  src: RTTI (PDB types)
namespace hknpCharacterState {
    enum hknpCharacterStateType { kInvalid = 0 };
}

class hknpCharacterContext {
public:
    hknpCharacterState::hknpCharacterStateType getState() const;
};

// The character controller; its context sits at +0x2a0.  src: reasoned name
class bhkCharacterController {
public:
    uint8_t m_pad000[0x2a0];
    hknpCharacterContext m_context;
};

// The actor.  src: PC_PDB_2019 0x140ec1a70
class Actor {
public:
    virtual void a0();  virtual void a1();  virtual void a2();  virtual void a3();
    virtual void a4();  virtual void a5();  virtual void a6();  virtual void a7();
    virtual void a8();  virtual void a9();  virtual void a10(); virtual void a11();
    virtual void a12(); virtual void a13(); virtual void a14(); virtual void a15();
    virtual void a16(); virtual void a17(); virtual void a18(); virtual void a19();
    virtual void a20(); virtual void a21(); virtual void a22(); virtual void a23();
    virtual void a24(); virtual void a25(); virtual void a26(); virtual void a27();
    virtual void a28(); virtual void a29(); virtual void a30(); virtual void a31();
    virtual void a32(); virtual void a33(); virtual void a34(); virtual void a35();
    virtual void a36(); virtual void a37(); virtual void a38(); virtual void a39();
    virtual void a40(); virtual void a41(); virtual void a42(); virtual void a43();
    virtual void a44(); virtual void a45(); virtual void a46(); virtual void a47();
    virtual void a48(); virtual void a49(); virtual void a50(); virtual void a51();
    virtual void a52(); virtual void a53(); virtual void a54(); virtual void a55();
    virtual void a56(); virtual void a57(); virtual void a58(); virtual void a59();
    virtual void a60(); virtual void a61(); virtual void a62(); virtual void a63();
    virtual void a64(); virtual void a65(); virtual void a66(); virtual void a67();
    virtual void a68(); virtual void a69(); virtual void a70(); virtual void a71();
    virtual void a72(); virtual void a73(); virtual void a74(); virtual void a75();
    virtual void a76(); virtual void a77(); virtual void a78(); virtual void a79();
    virtual void a80(); virtual void a81(); virtual void a82(); virtual void a83();
    virtual void a84(); virtual void a85(); virtual void a86(); virtual void a87();
    virtual void a88(); virtual void a89(); virtual void a90(); virtual void a91();
    virtual void a92(); virtual void a93(); virtual void a94(); virtual void a95();
    virtual void a96(); virtual void a97(); virtual void a98(); virtual void a99();
    virtual void a100(); virtual void a101(); virtual void a102(); virtual void a103();
    virtual void a104(); virtual void a105(); virtual void a106(); virtual void a107();
    virtual void a108(); virtual void a109(); virtual void a110(); virtual void a111();
    virtual void a112(); virtual void a113(); virtual void a114(); virtual void a115();
    virtual void a116(); virtual void a117(); virtual void a118(); virtual void a119();
    virtual void a120(); virtual void a121(); virtual void a122(); virtual void a123();
    virtual void a124(); virtual void a125(); virtual void a126(); virtual void a127();
    virtual void a128(); virtual void a129(); virtual void a130(); virtual void a131();
    virtual void a132(); virtual void a133(); virtual void a134(); virtual void a135();
    virtual void a136(); virtual void a137(); virtual void a138(); virtual void a139();
    virtual void a140(); virtual void a141();

    virtual bool Target() const;   // slot 0x8e

    bhkCharacterController* GetCharController() const;
};

// The player character; the movement filter's v-table sub-object is at +0x4c0.
class PlayerCharacter : public Actor {
public:
    virtual bool ShouldPlayLargeDeltas() const;
};

// Large movement deltas are played while the controller is idle.
bool PlayerCharacter::ShouldPlayLargeDeltas() const
{
    const Actor* pActor = (const Actor*)((const char*)this - 0x4c0);
    if (pActor->Target() && pActor->GetCharController() &&
        pActor->GetCharController()->m_context.getState() == 0)
        return true;
    return false;
}
}   // namespace f4m_140ec1a70

// @f4 0x140ec1ac0
// PlayerCharacter::IsInCombatStance   playercharacter.cpp:15813
namespace f4m_140ec1ad0 {
// The interface this routine is a slot of. The character implements it past its own data, so the
// pointer the call hands over is not a pointer to the character.  // src: RTTI
struct IMovementPlayerControlsFilter;

// Stands in for the character: only the flag this routine reads.
struct PlayerCharacter {
    unsigned char pad_000[0x134];  // +0x000
    unsigned int flags;            // +0x134
};

// Whether the three bits of the character's own flag that sit one bit in have reached the third of
// them. The routine is reached through the character's controls-filter interface, which sits 0x4c0
// into the character, so the character itself lies that far below the pointer the call hands over.
bool PlayerCharacter_IsInCombatStance(const IMovementPlayerControlsFilter* controlsFilter)
{
    const PlayerCharacter* character = reinterpret_cast<const PlayerCharacter*>(
        reinterpret_cast<const unsigned char*>(controlsFilter) - 0x4c0);

    int state = (character->flags >> 1) & 7;

    return state >= 3;
}
}   // namespace f4m_140ec1ad0

// @f4 0x140ec1ae0
// PlayerCharacter::DampenRotationInput   playercharacter.cpp:15819
namespace f4m_140ec1af0 {
// src: PC_PDB_2019 0x140ec1af0

class Actor;

struct ActorVTable
{
    char padFirst[0x470];
    bool (__fastcall *const fnFirst)(const Actor* self);
    char padSecond[0x8a8 - 0x470 - 8];
    bool (__fastcall *const fnSecond)(const Actor* self);
};

class Actor
{
public:
    bool UseScreenSpaceMovement() const;
};

class PlayerCharacter
{
protected:
    virtual bool DampenRotationInput() const;
};

bool PlayerCharacter::DampenRotationInput() const
{
    const Actor* actor = reinterpret_cast<const Actor*>(reinterpret_cast<const char*>(this) - 0x4c0);
    if ((*reinterpret_cast<const ActorVTable* const*>(actor))->fnFirst(actor) &&
        actor->UseScreenSpaceMovement() &&
        !(*reinterpret_cast<const ActorVTable* const*>(actor))->fnSecond(actor))
        return true;
    return false;
}
}   // namespace f4m_140ec1af0

// @f4 0x140ec1d20
// PlayerCharacter::IsInThirdPerson   playercharacter.cpp:15911
namespace f4m_140ec1d30 {
// The record that holds this part at 0x4c0 (virtual 0x470).
class FUN_140ec1d30_Outer
{
public:
    virtual void Unk000();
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
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07A();
    virtual void Unk07B();
    virtual void Unk07C();
    virtual void Unk07D();
    virtual void Unk07E();
    virtual void Unk07F();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk08A();
    virtual void Unk08B();
    virtual void Unk08C();
    virtual void Unk08D();    virtual void Run();
};

struct FUN_140ec1d30_Inner
{
    void PlayerCharacter_IsInThirdPerson();
};

void FUN_140ec1d30_Inner::PlayerCharacter_IsInThirdPerson()
{
    reinterpret_cast<FUN_140ec1d30_Outer*>(reinterpret_cast<char*>(this) - 0x4c0)->Run();
}
}   // namespace f4m_140ec1d30

// @f4 0x140ec1d40
// PlayerCharacter::FilterDampenedOutput   playercharacter.cpp:15875
namespace f4m_140ec1d50 {
// src: PC_PDB_2019 0x140ec1d50
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

// src: PC_PDB_2019 0x140ec1d50
struct MovementData
{
    NiPoint3A MovementRotation;
    NiPoint3A RotationSpeed;
    float fMovementSpeed;
};

// src: PC_PDB_2019 0x140ec1d50
class PlayerCharacter
{
protected:
    virtual void FilterDampenedOutput(const MovementData&, MovementData& arInOutData) const;
};

// src: PC_PDB_2019 for the class name; reasoned names for the dialogue movement guards.
class MenuTopicManager
{
    // The leading state is outside the movement filter.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint32_t : 32;

public:
    bool dialogueActive;
    uint8_t : 8;
    uint8_t : 8;
    uint8_t : 8;
    bool dampenMovement;
};

extern const float DAT_143792ac0;
extern const float DAT_143792aa8;
extern const float DEG_TO_RAD;
extern const float DAT_142c4b194;
extern const float DAT_14372c0a8;
extern MenuTopicManager* DAT_1458ceb30;

// src: PC_PDB_2019 0x140ec1d50
void PlayerCharacter::FilterDampenedOutput(const MovementData&, MovementData& arInOutData) const
{
    const float lowestPitchDegrees = DAT_143792ac0;
    const float radiansPerDegree = 0.01745329252f;
    const float pitch = arInOutData.MovementRotation.x;
    const float lowerPitch = lowestPitchDegrees * radiansPerDegree;
    const float angleTolerance = DAT_142c4b194;
    const bool atLowerLimit = pitch > lowerPitch
        ? !(pitch - lowerPitch >= angleTolerance)
        : !(lowerPitch - pitch >= angleTolerance);

    if (atLowerLimit && arInOutData.RotationSpeed.x < 0.0f) {
        arInOutData.RotationSpeed.x = 0.0f;
    } else {
        const float upperPitch = DAT_143792aa8 * radiansPerDegree;
        const bool atUpperLimit = pitch > upperPitch
            ? !(pitch - upperPitch >= angleTolerance)
            : !(upperPitch - pitch >= angleTolerance);
        if (atUpperLimit && !(0.0f >= arInOutData.RotationSpeed.x)) {
            arInOutData.RotationSpeed.x = 0.0f;
        }
    }

    const MenuTopicManager* topicManager = DAT_1458ceb30;
    if (topicManager->dialogueActive && topicManager->dampenMovement
        && arInOutData.fMovementSpeed > 0.0f) {
        arInOutData.fMovementSpeed *= DAT_14372c0a8;
    }
}
}   // namespace f4m_140ec1d50

// @f4 0x140ec1e00
// PlayerCharacter::ForceWalkBeforeRun   playercharacter.cpp:15889
namespace f4m_140ec1e10 {
extern "C" bool Actor_UseScreenSpaceMovement(void* self);

struct Cls_140ec1e10 {
    void* vtable;
    uint8_t unk08[0x468];
};

struct Vtbl_140ec1e10 {
    void* unk00[0x8e];
    bool (__fastcall* fn470)(void* self);
};

extern "C" bool PlayerCharacter_ForceWalkBeforeRun(Cls_140ec1e10* self)
{
    Cls_140ec1e10* obj = reinterpret_cast<Cls_140ec1e10*>(reinterpret_cast<uint8_t*>(self) - 0x4c0);
    if (Actor_UseScreenSpaceMovement(obj)) {
        Vtbl_140ec1e10* vt = *reinterpret_cast<Vtbl_140ec1e10**>(obj);
        if (vt->fn470(obj)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140ec1e10

// @f4 0x140ec4e40
// `anonymous namespace'::SetZoneAttachDetachTimes   playercharacter.cpp:2017
namespace f4m_140ec4e50 {
class BGSEncounterZone;
class Calendar;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
void SetZoneAttachDetachTimes_f(uint8_t *a1);
class BGSEncounterZone {
public:
    void SetDetachTime(unsigned int);
    void SetAttachTime(unsigned int);
};
class Calendar {
public:
    unsigned int GetHoursPassed() const;
};
class TESObjectCELL {
public:
    BGSEncounterZone * GetEncounterZone();
};
class TESObjectREFR {
public:
    TESWorldSpace * GetWorldSpace() const;
};
class TESWorldSpace {
public:
    BGSEncounterZone * GetEncounterZone() const;
};

extern uint8_t * DAT_1458d0ac0;
extern uint8_t * pPlayer_f;

inline uint8_t * acc_0xb8_0(uint8_t *r) { return *(uint8_t * *)(r + 0xb8); }

void SetZoneAttachDetachTimes_f(uint8_t *a1)
{
    uint32_t v1;
    uint8_t *self;
    uint8_t *v2;

    self = (uint8_t *)0x0;
    if (*(uint8_t **)(pPlayer_f + 0xb8) != (uint8_t *)0x0) {
        self = ((uint8_t *)(((TESObjectCELL *)(acc_0xb8_0((uint8_t *)(pPlayer_f))))->GetEncounterZone()));
    }
    else {
        v2 = ((uint8_t *)(((TESObjectREFR *)(pPlayer_f))->GetWorldSpace()));
        if (v2 != (uint8_t *)0x0) {
            v2 = ((uint8_t *)(((TESObjectREFR *)(pPlayer_f))->GetWorldSpace()));
            self = ((uint8_t *)(((TESWorldSpace *)(v2))->GetEncounterZone()));
        }
    }
    if (self != a1) {
        v1 = ((Calendar *)(DAT_1458d0ac0))->GetHoursPassed();
        if (self != (uint8_t *)0x0) {
            ((BGSEncounterZone *)(self))->SetDetachTime(v1);
        }
        if (a1 != (uint8_t *)0x0) {
            ((BGSEncounterZone *)(a1))->SetAttachTime(v1);
        }
    }
    return;
}
}   // namespace f4m_140ec4e50

// @f4 0x140ec69a0
// `anonymous namespace'::FireConcussionIMod   playercharacter.cpp:11973
namespace f4m_140ec69b0 {
void ImageSpaceModifierInstanceForm_Trigger(void*, float, int);
void* TESImageSpaceModifier_GetConcussion();

void FireConcussionIMod_f()
{
    ImageSpaceModifierInstanceForm_Trigger(TESImageSpaceModifier_GetConcussion(), 1.5f, 0);
}
}   // namespace f4m_140ec69b0

// @f4 0x140ec79e0
// PerkUtilities::CanHighlightObjects   playercharacter.cpp:16932
namespace f4m_140ec79f0 {
extern unsigned __int64 DAT_1458d0898;
unsigned __int64 InterfaceStrings_QVATSMenu();
unsigned char UI_GetMenuOpen(unsigned __int64, unsigned __int64);
unsigned __int64 InterfaceStrings_QExamineMenu();
unsigned __int64 InterfaceStrings_QCookingMenu();
unsigned __int64 InterfaceStrings_QPowerArmorModMenu();
unsigned char Workshop_QEnabled();

unsigned char PerkUtilities_CanHighlightObjects()
{
	unsigned __int64 v0 = DAT_1458d0898;
	unsigned __int64 r0 = InterfaceStrings_QVATSMenu();
	unsigned char r1 = UI_GetMenuOpen(v0, r0);
	if (!(unsigned char)r1)
	{
	unsigned __int64 v1 = DAT_1458d0898;
	unsigned __int64 r2 = InterfaceStrings_QExamineMenu();
	unsigned char r3 = UI_GetMenuOpen(v1, r2);
	if (!(unsigned char)r3)
	{
	unsigned __int64 v2 = DAT_1458d0898;
	unsigned __int64 r4 = InterfaceStrings_QCookingMenu();
	unsigned char r5 = UI_GetMenuOpen(v2, r4);
	if (!(unsigned char)r5)
	{
	unsigned __int64 v3 = DAT_1458d0898;
	unsigned __int64 r6 = InterfaceStrings_QPowerArmorModMenu();
	unsigned char r7 = UI_GetMenuOpen(v3, r6);
	if (!(unsigned char)r7)
	{
	unsigned char r8 = Workshop_QEnabled();
	if (!(unsigned char)r8)
	{
	return 1;
	}
	}
	}
	}
	}
	return 0;
}
}   // namespace f4m_140ec79f0

// @f4 0x140ec8980
// <lambda_9e2a24c8c5dc66201128e6d6c27f4753>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ec8990 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_9e2a24c8_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ec8990

// @f4 0x140ec8c50
// <lambda_4310a0a23feb042d8bbdbfb5de11b6ac>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ec8c60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4310a0a2_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140ec8c60

// @f4 0x140ed47b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStor   bstscattertable.h:438
namespace f4m_140ed47c0 {
struct RefCounted_140ed47c0 {
    volatile long refCount;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void VatsEffectTarget_dtor(RefCounted_140ed47c0* obj);
}

struct SmartPtr_140ed47c0 {
    RefCounted_140ed47c0* ptr;

    __forceinline SmartPtr_140ed47c0& operator=(const SmartPtr_140ed47c0& other) {
        RefCounted_140ed47c0* old = ptr;
        RefCounted_140ed47c0* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                VatsEffectTarget_dtor(old);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_140ed47c0(const SmartPtr_140ed47c0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr_140ed47c0 value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* next;

    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr_140ed47c0& newValue, BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_140ed47c0* value);
};

bool BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_140ed47c0* value) {
    bool result = false;
    if (entries) {
        BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140ed47c0

// @f4 0x140ed4990
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStor   bstscattertable.h:438
namespace f4m_140ed49a0 {
struct RefCounted_140ed49a0 {
    volatile long refCount;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void VatsEffectTarget_dtor(RefCounted_140ed49a0* obj);
}

struct SmartPtr_140ed49a0 {
    RefCounted_140ed49a0* ptr;

    __forceinline SmartPtr_140ed49a0& operator=(const SmartPtr_140ed49a0& other) {
        RefCounted_140ed49a0* old = ptr;
        RefCounted_140ed49a0* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                VatsEffectTarget_dtor(old);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_140ed49a0(const SmartPtr_140ed49a0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_140ed49a0 {
    uint32_t key;
    SmartPtr_140ed49a0 value;
    ScatterEntry_140ed49a0* next;

    ScatterEntry_140ed49a0(const uint32_t& newKey, const SmartPtr_140ed49a0& newValue, ScatterEntry_140ed49a0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140ed49a0;
extern ScatterEntry_140ed49a0* BSTScatterTableKernel_GetNewEntry_3(ScatterTable_140ed49a0* table, ScatterEntry_140ed49a0* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140ed49a0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140ed49a0* sentinel;

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_140ed49a0* entries, uint32_t hash, const uint32_t* key, const SmartPtr_140ed49a0* value);
};

bool ScatterTable_140ed49a0::InsertEntry(ScatterEntry_140ed49a0* entries, uint32_t hash, const uint32_t* key, const SmartPtr_140ed49a0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140ed49a0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140ed49a0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140ed49a0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_140ed49a0* freeEntry = BSTScatterTableKernel_GetNewEntry_3(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_140ed49a0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140ed49a0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140ed49a0), entry, sizeof(ScatterEntry_140ed49a0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140ed49a0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140ed49a0

// @f4 0x140ed8d50
// BSScrapArray<BSTEventSource<BSMovementDataChangedEvent> *>::~BSScrapArray<BSTEventSource<BSMovementDataChangedEvent> *>
namespace f4m_140ed8d60 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140ed8d60

// @f4 0x140ed8d80
// BSScrapArray<BSTEventSource<BSTransformDeltaEvent> *>::~BSScrapArray<BSTEventSource<BSTransformDeltaEvent> *>
namespace f4m_140ed8d90 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140ed8d90

// @f4 0x140eddf30
// AdjustFirstPersonLightMagicCasterVisitor::operator()   playercharacter.cpp:13524
namespace f4m_140eddf40 {
void ActorMagicCaster_AdjustLight(void*, void*);

bool AdjustFirstPersonLightMagicCasterVisitor_op_call(void* object, void* object2)
{
    if (object2 != 0) {
        ActorMagicCaster_AdjustLight(object2, object);
    }
    return true;
}
}   // namespace f4m_140eddf40

// @f4 0x140ede240
// Show1stPersonMagicCasterVisitor::operator()   playercharacter.cpp:6922
namespace f4m_140ede250 {
void ActorMagicCaster_SwitchCastingNode(void*);

bool Show1stPersonMagicCasterVisitor_op_call(void*, void* object)
{
    if (object != 0) {
        ActorMagicCaster_SwitchCastingNode(object);
    }
    return true;
}
}   // namespace f4m_140ede250

// @f4 0x140edef70
// `anonymous namespace'::ResetJigglerWSModifiersFunctor::`scalar deleting destructor'
namespace f4m_140edef80 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVGraphInspectionFunctor@BShkbUtils@@)
namespace BShkbUtils {
    class GraphInspectionFunctor {
    public:
        virtual ~GraphInspectionFunctor() {}
    };
}

// src: RTTI (.?AVResetJigglerWSModifiersFunctor@?A0x29092335@@; in an anonymous namespace in the original)
class ResetJigglerWSModifiersFunctor : public BShkbUtils::GraphInspectionFunctor {
public:
    virtual ~ResetJigglerWSModifiersFunctor() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of ResetJigglerWSModifiersFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ResetJigglerWSModifiersFunctor::ScalarDeletingDestructor(unsigned int flags)
{
    this->ResetJigglerWSModifiersFunctor::~ResetJigglerWSModifiersFunctor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140edef80

// @f4 0x140eeda60
// FindReplacementSlotFunctor::QReplacementIndex   playercharacter.cpp:14300
namespace f4m_140eeda70 {
// Reads the leading 32-bit field of the object.
int FindReplacementSlotFunctor_QReplacementIndex(const int* value)
{
    return *value;
}
}   // namespace f4m_140eeda70

// @f4 0x142aa9d80
// PerkUtilities::`dynamic initializer for 'GrenadeTrajectoryNameC''   playercharacter.cpp:17001
namespace f4m_142aa9d90 {
class BSFixedString;

extern BSFixedString GrenadeTrajectoryNameC_f;
extern BSFixedString* BSFixedString_ctor_2(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void PerkUtilities_destroy_GrenadeTrajectoryNameC();

// src: The initializer's string literal supplies the name.
void InitializeGrenadeTrajectoryFixedString()
{
    BSFixedString_ctor_2(&GrenadeTrajectoryNameC_f, "GrenadeTrajectory");
    atexit_f(PerkUtilities_destroy_GrenadeTrajectoryNameC);
}
}   // namespace f4m_142aa9d90

// @f4 0x142aa9dd0
// `anonymous namespace'::`dynamic initializer for 'NeckBoneNameG''   playercharacter.cpp:673
namespace f4m_142aa9de0 {
class BSFixedString;

extern BSFixedString NeckBoneNameG_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void destroy_NeckBoneNameG();
extern int atexit_f(void (*cleanup)());

void init_NeckBoneNameG()
{
    BSFixedString_ctor_2(&NeckBoneNameG_f, "Neck");
    atexit_f(destroy_NeckBoneNameG);
}
}   // namespace f4m_142aa9de0

// @f4 0x142aa9f90
// `dynamic initializer for 'bDialogueCameraDrawDebug''   playercharacter.cpp:508
namespace f4m_142aa9fa0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting bDialogueCameraDrawDebug_f;   // INISetting "bDialogueCameraDrawDebug:Interface"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bDialogueCameraDrawDebug();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDialogueCameraDrawDebug:Interface": registers it with the INISettingCollection.
// src: STRING "bDialogueCameraDrawDebug:Interface" (the key of the setting at bDialogueCameraDrawDebug_f)
void InitINISetting_bDialogueCameraDrawDebug_Interface()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&bDialogueCameraDrawDebug_f);
    etMemContextS = uiSaved;
    atexit_f(destroy_bDialogueCameraDrawDebug);
}
}   // namespace f4m_142aa9fa0

// @f4 0x142aaa290
// `anonymous namespace'::`dynamic initializer for 'bLowHealthIModEnabled''   playercharacter.cpp:11960
namespace f4m_142aaa2a0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_143796160;   // INISetting "bLowHealthIModEnabled:Display"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bLowHealthIModEnabled();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bLowHealthIModEnabled:Display": registers it with the INISettingCollection.
// src: STRING "bLowHealthIModEnabled:Display" (the key of the setting at DAT_143796160)
void InitINISetting_bLowHealthIModEnabled_Display()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_143796160);
    etMemContextS = uiSaved;
    atexit_f(destroy_bLowHealthIModEnabled);
}
}   // namespace f4m_142aaa2a0

// @f4 0x142aaa350
// `anonymous namespace'::`dynamic initializer for 'bPlayDialogueRotationsS''   playercharacter.cpp:500
namespace f4m_142aaa360 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_143795f00;   // INISetting "bPlayDialogueRotations:Dialogue"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bPlayDialogueRotationsS();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bPlayDialogueRotations:Dialogue": registers it with the INISettingCollection.
// src: STRING "bPlayDialogueRotations:Dialogue" (the key of the setting at DAT_143795f00)
void InitINISetting_bPlayDialogueRotations_Dialogue()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_143795f00);
    etMemContextS = uiSaved;
    atexit_f(destroy_bPlayDialogueRotationsS);
}
}   // namespace f4m_142aaa360

// @f4 0x142aaa3b0
// `anonymous namespace'::`dynamic initializer for 'bPlayerGrabThrowEnable''   playercharacter.cpp:9560
namespace f4m_142aaa3c0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_1437960d0;   // INISetting "bPlayerGrabThrowEnable:Gameplay"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bPlayerGrabThrowEnable();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bPlayerGrabThrowEnable:Gameplay": registers it with the INISettingCollection.
// src: STRING "bPlayerGrabThrowEnable:Gameplay" (the key of the setting at DAT_1437960d0)
void InitINISetting_bPlayerGrabThrowEnable_Gameplay()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_1437960d0);
    etMemContextS = uiSaved;
    atexit_f(destroy_bPlayerGrabThrowEnable);
}
}   // namespace f4m_142aaa3c0

// @f4 0x142aaaad0
// `anonymous namespace'::`dynamic initializer for 'fLowHealthIModInterval''   playercharacter.cpp:11976
namespace f4m_142aaaae0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting DAT_143796178;
void DestroyINISetting_fLowHealthIModInterval_Display();
int atexit_f(void (*apFunc)());

// src: STRING "fLowHealthIModInterval:Display"
void InitINISetting_fLowHealthIModInterval_Display()
{
    INISettingCollection::Register(&DAT_143796178, 2.0f);
    atexit_f(DestroyINISetting_fLowHealthIModInterval_Display);
}
}   // namespace f4m_142aaaae0

// @f4 0x142aab210
// `anonymous namespace'::`dynamic initializer for 'fPlayerFirstPowerArmorDecelerationDampenTimeS''   playercharacter.cpp:497
namespace f4m_142aab220 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting DAT_143795ee8;
void DestroyINISetting_fPlayerFirstPowerArmorDecelerationDampenTime_Controls();
int atexit_f(void (*apFunc)());

// src: STRING "fPlayerFirstPowerArmorDecelerationDampenTime:Controls"
void InitINISetting_fPlayerFirstPowerArmorDecelerationDampenTime_Controls()
{
    INISettingCollection::Register(&DAT_143795ee8, 0.1f);
    atexit_f(DestroyINISetting_fPlayerFirstPowerArmorDecelerationDampenTime_Controls);
}
}   // namespace f4m_142aab220

// @f4 0x142aab280
// `anonymous namespace'::`dynamic initializer for 'fPlayerGrabThrowImpulseBase''   playercharacter.cpp:9561
namespace f4m_142aab290 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting DAT_1437960e8;
void DestroyINISetting_fPlayerGrabThrowImpulseBase_Gameplay();
int atexit_f(void (*apFunc)());

// src: STRING "fPlayerGrabThrowImpulseBase:Gameplay"
void InitINISetting_fPlayerGrabThrowImpulseBase_Gameplay()
{
    INISettingCollection::Register(&DAT_1437960e8, 250.0f);
    atexit_f(DestroyINISetting_fPlayerGrabThrowImpulseBase_Gameplay);
}
}   // namespace f4m_142aab290

// @f4 0x142aab2f0
// `anonymous namespace'::`dynamic initializer for 'fPlayerGrabThrowImpulseMax''   playercharacter.cpp:9563
namespace f4m_142aab300 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting DAT_143796118;
void DestroyINISetting_fPlayerGrabThrowImpulseMax_Gameplay();
int atexit_f(void (*apFunc)());

// src: STRING "fPlayerGrabThrowImpulseMax:Gameplay"
void InitINISetting_fPlayerGrabThrowImpulseMax_Gameplay()
{
    INISettingCollection::Register(&DAT_143796118, 1000.0f);
    atexit_f(DestroyINISetting_fPlayerGrabThrowImpulseMax_Gameplay);
}
}   // namespace f4m_142aab300

// @f4 0x142aab3d0
// `dynamic initializer for 'fPlayerHealthSaveOnPauseLimit''   playercharacter.cpp:371
namespace f4m_142aab3e0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fPlayerHealthSaveOnPauseLimit_f;
void DestroyINISetting_fPlayerHealthSaveOnPauseLimit_GamePlay();
int atexit_f(void (*apFunc)());

// src: STRING "fPlayerHealthSaveOnPauseLimit:GamePlay"
void InitINISetting_fPlayerHealthSaveOnPauseLimit_GamePlay()
{
    INISettingCollection::Register(&fPlayerHealthSaveOnPauseLimit_f, 0.25f);
    atexit_f(DestroyINISetting_fPlayerHealthSaveOnPauseLimit_GamePlay);
}
}   // namespace f4m_142aab3e0

// @f4 0x142aab440
// `anonymous namespace'::`dynamic initializer for 'fPlayerThirdAccelerationDampenTimeS''   playercharacter.cpp:490
namespace f4m_142aab450 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting DAT_143795e40;
void DestroyINISetting_fPlayerThirdAccelerationDampenTime_Controls();
int atexit_f(void (*apFunc)());

// src: STRING "fPlayerThirdAccelerationDampenTime:Controls"
void InitINISetting_fPlayerThirdAccelerationDampenTime_Controls()
{
    INISettingCollection::Register(&DAT_143795e40, 0.25f);
    atexit_f(DestroyINISetting_fPlayerThirdAccelerationDampenTime_Controls);
}
}   // namespace f4m_142aab450

// @f4 0x142aab9e0
// `dynamic initializer for 'iActorsDismemberedPerFrame''   playercharacter.cpp:355
namespace f4m_142aab9f0 {
class Setting;

// INISettingCollection (src: RTTI): the registry the game's INI settings add themselves to.
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void AddSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;   // the collection singleton
extern Setting iActorsDismemberedPerFrame_f;                 // a statically initialised INI setting
extern __declspec(thread) int etMemContextS;  // the thread's current memory context

void SettingT_InitCollection();                 // creates the collection singleton on first use
void destroy_iActorsDismemberedPerFrame();                 // removes the setting again at exit
int atexit_f(void (*func)());    // registers an exit callback

// Registers the setting with the INI collection under memory context 99 and schedules its removal at exit.
void init_iActorsDismemberedPerFrame()
{
    int savedContext = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->AddSetting(&iActorsDismemberedPerFrame_f);
    etMemContextS = savedContext;
    atexit_f(destroy_iActorsDismemberedPerFrame);
}
}   // namespace f4m_142aab9f0

// @f4 0x142be0350
// PerkUtilities::`dynamic atexit destructor for 'GrenadeTrajectoryNameC''
namespace f4m_142be0360 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char GrenadeTrajectoryNameC_f;
void BSFixedString_dtor(void *object);

void PerkUtilities_destroy_GrenadeTrajectoryNameC() { BSFixedString_dtor(&GrenadeTrajectoryNameC_f); }
}   // namespace f4m_142be0360

// @f4 0x142be0390
// `anonymous namespace'::`dynamic atexit destructor for 'NeckBoneNameG''
namespace f4m_142be03a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NeckBoneNameG_f;
void BSFixedString_dtor(void *object);

void destroy_NeckBoneNameG() { BSFixedString_dtor(&NeckBoneNameG_f); }
}   // namespace f4m_142be03a0

// @f4 0x142be04b0
// `dynamic atexit destructor for 'bDialogueCameraDrawDebug''
namespace f4m_142be04c0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bDialogueCameraDrawDebug:Interface".
extern SettingT<INISettingCollection> bDialogueCameraDrawDebug_f;

// Exit-time destructor of the INI setting "bDialogueCameraDrawDebug:Interface".  src: STRING "bDialogueCameraDrawDebug:Interface" (the setting's key)
void DestroyINISetting_bDialogueCameraDrawDebug_Interface()
{
    bDialogueCameraDrawDebug_f.~SettingT();
}
}   // namespace f4m_142be04c0

// @f4 0x142be06b0
// `anonymous namespace'::`dynamic atexit destructor for 'bLowHealthIModEnabled''
namespace f4m_142be06c0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bLowHealthIModEnabled:Display".
extern SettingT<INISettingCollection> DAT_143796160;

// Exit-time destructor of the INI setting "bLowHealthIModEnabled:Display".  src: STRING "bLowHealthIModEnabled:Display" (the setting's key)
void DestroyINISetting_bLowHealthIModEnabled_Display()
{
    DAT_143796160.~SettingT();
}
}   // namespace f4m_142be06c0

// @f4 0x142be0730
// `anonymous namespace'::`dynamic atexit destructor for 'bPlayDialogueRotationsS''
namespace f4m_142be0740 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bPlayDialogueRotations:Dialogue".
extern SettingT<INISettingCollection> DAT_143795f00;

// Exit-time destructor of the INI setting "bPlayDialogueRotations:Dialogue".  src: STRING "bPlayDialogueRotations:Dialogue" (the setting's key)
void DestroyINISetting_bPlayDialogueRotations_Dialogue()
{
    DAT_143795f00.~SettingT();
}
}   // namespace f4m_142be0740

// @f4 0x142be0770
// `anonymous namespace'::`dynamic atexit destructor for 'bPlayerGrabThrowEnable''
namespace f4m_142be0780 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bPlayerGrabThrowEnable:Gameplay".
extern SettingT<INISettingCollection> DAT_1437960d0;

// Exit-time destructor of the INI setting "bPlayerGrabThrowEnable:Gameplay".  src: STRING "bPlayerGrabThrowEnable:Gameplay" (the setting's key)
void DestroyINISetting_bPlayerGrabThrowEnable_Gameplay()
{
    DAT_1437960d0.~SettingT();
}
}   // namespace f4m_142be0780

// @f4 0x142be2e50
// `anonymous namespace'::`dynamic atexit destructor for 'fFirstPersonLookAtVertOffset''
namespace f4m_142be2e60 {
class Setting;

void SettingT_InitCollection_2();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection_2;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection_2();
        SettingT_pCollection_2->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fFirstPersonLookAtVertOffset".
extern SettingT<GameSettingCollection> DAT_143796098;

// Exit-time destructor of the game setting "fFirstPersonLookAtVertOffset".  src: STRING "fFirstPersonLookAtVertOffset" (the setting's key)
void DestroyGameSetting_fFirstPersonLookAtVertOffset()
{
    DAT_143796098.~SettingT();
}
}   // namespace f4m_142be2e60

// @f4 0x142be2f50
// `anonymous namespace'::`dynamic atexit destructor for 'fLowHealthIModInterval''
namespace f4m_142be2f60 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fLowHealthIModInterval:Display".
extern SettingT<INISettingCollection> DAT_143796178;

// Exit-time destructor of the INI setting "fLowHealthIModInterval:Display".  src: STRING "fLowHealthIModInterval:Display" (the setting's key)
void DestroyINISetting_fLowHealthIModInterval_Display()
{
    DAT_143796178.~SettingT();
}
}   // namespace f4m_142be2f60

// @f4 0x142be2f90
// `anonymous namespace'::`dynamic atexit destructor for 'fLowHealthIModStrengthMax''
namespace f4m_142be2fa0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fLowHealthIModStrengthMax:Display".
extern SettingT<INISettingCollection> DAT_1437961a8;

// Exit-time destructor of the INI setting "fLowHealthIModStrengthMax:Display".  src: STRING "fLowHealthIModStrengthMax:Display" (the setting's key)
void DestroyINISetting_fLowHealthIModStrengthMax_Display()
{
    DAT_1437961a8.~SettingT();
}
}   // namespace f4m_142be2fa0

// @f4 0x142be2fd0
// `anonymous namespace'::`dynamic atexit destructor for 'fLowHealthIModStrengthMin''
namespace f4m_142be2fe0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fLowHealthIModStrengthMin:Display".
extern SettingT<INISettingCollection> DAT_143796190;

// Exit-time destructor of the INI setting "fLowHealthIModStrengthMin:Display".  src: STRING "fLowHealthIModStrengthMin:Display" (the setting's key)
void DestroyINISetting_fLowHealthIModStrengthMin_Display()
{
    DAT_143796190.~SettingT();
}
}   // namespace f4m_142be2fe0

// @f4 0x142be3050
// `dynamic atexit destructor for 'fMaxCommandTravelShiftMult''
namespace f4m_142be3060 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fMaxCommandTravelShiftMult:Pathing".
extern SettingT<INISettingCollection> fMaxCommandTravelShiftMult_f;

// Exit-time destructor of the INI setting "fMaxCommandTravelShiftMult:Pathing".  src: STRING "fMaxCommandTravelShiftMult:Pathing" (the setting's key)
void DestroyINISetting_fMaxCommandTravelShiftMult_Pathing()
{
    fMaxCommandTravelShiftMult_f.~SettingT();
}
}   // namespace f4m_142be3060

// @f4 0x142be3090
// `anonymous namespace'::`dynamic atexit destructor for 'fMaxDistanceToPathToFurnitureS''
namespace f4m_142be30a0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fMaxDistanceToPathToFurniture:Pathing".
extern SettingT<INISettingCollection> DAT_143795f18;

// Exit-time destructor of the INI setting "fMaxDistanceToPathToFurniture:Pathing".  src: STRING "fMaxDistanceToPathToFurniture:Pathing" (the setting's key)
void DestroyINISetting_fMaxDistanceToPathToFurniture_Pathing()
{
    DAT_143795f18.~SettingT();
}
}   // namespace f4m_142be30a0

// @f4 0x142be3250
// `dynamic atexit destructor for 'fPlayerDisableSprintingLoadingCellDistance''
namespace f4m_142be3260 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPlayerDisableSprintingLoadingCellDistance:GamePlay".
extern SettingT<INISettingCollection> fPlayerDisableSprintingLoadingCellDistance_f;

// Exit-time destructor of the INI setting "fPlayerDisableSprintingLoadingCellDistance:GamePlay".  src: STRING "fPlayerDisableSprintingLoadingCellDistance:GamePlay" (the setting's key)
void DestroyINISetting_fPlayerDisableSprintingLoadingCellDistance_GamePlay()
{
    fPlayerDisableSprintingLoadingCellDistance_f.~SettingT();
}
}   // namespace f4m_142be3260

// @f4 0x142be3290
// `anonymous namespace'::`dynamic atexit destructor for 'fPlayerFirstAccelerationDampenTimeS''
namespace f4m_142be32a0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPlayerFirstAccelerationDampenTime:Controls".
extern SettingT<INISettingCollection> DAT_143795ea0;

// Exit-time destructor of the INI setting "fPlayerFirstAccelerationDampenTime:Controls".  src: STRING "fPlayerFirstAccelerationDampenTime:Controls" (the setting's key)
void DestroyINISetting_fPlayerFirstAccelerationDampenTime_Controls()
{
    DAT_143795ea0.~SettingT();
}
}   // namespace f4m_142be32a0

// @f4 0x142be32d0
// `anonymous namespace'::`dynamic atexit destructor for 'fPlayerFirstDecelerationDampenTimeS''
namespace f4m_142be32e0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPlayerFirstDecelerationDampenTime:Controls".
extern SettingT<INISettingCollection> DAT_143795eb8;

// Exit-time destructor of the INI setting "fPlayerFirstDecelerationDampenTime:Controls".  src: STRING "fPlayerFirstDecelerationDampenTime:Controls" (the setting's key)
void DestroyINISetting_fPlayerFirstDecelerationDampenTime_Controls()
{
    DAT_143795eb8.~SettingT();
}
}   // namespace f4m_142be32e0

// @f4 0x142be3310
// `anonymous namespace'::`dynamic atexit destructor for 'fPlayerFirstPowerArmorAccelerationDampenTimeS''
namespace f4m_142be3320 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPlayerFirstPowerArmorAccelerationDampenTime:Controls".
extern SettingT<INISettingCollection> DAT_143795ed0;

// Exit-time destructor of the INI setting "fPlayerFirstPowerArmorAccelerationDampenTime:Controls".  src: STRING "fPlayerFirstPowerArmorAccelerationDampenTime:Controls" (the setting's key)
void DestroyINISetting_fPlayerFirstPowerArmorAccelerationDampenTime_Controls()
{
    DAT_143795ed0.~SettingT();
}
}   // namespace f4m_142be3320

// @f4 0x142be3350
// `anonymous namespace'::`dynamic atexit destructor for 'fPlayerFirstPowerArmorDecelerationDampenTimeS''
namespace f4m_142be3360 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPlayerFirstPowerArmorDecelerationDampenTime:Controls".
extern SettingT<INISettingCollection> DAT_143795ee8;

// Exit-time destructor of the INI setting "fPlayerFirstPowerArmorDecelerationDampenTime:Controls".  src: STRING "fPlayerFirstPowerArmorDecelerationDampenTime:Controls" (the setting's key)
void DestroyINISetting_fPlayerFirstPowerArmorDecelerationDampenTime_Controls()
{
    DAT_143795ee8.~SettingT();
}
}   // namespace f4m_142be3360

// @f4 0x142be3390
// `anonymous namespace'::`dynamic atexit destructor for 'fPlayerGrabThrowImpulseBase''
namespace f4m_142be33a0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPlayerGrabThrowImpulseBase:Gameplay".
extern SettingT<INISettingCollection> DAT_1437960e8;

// Exit-time destructor of the INI setting "fPlayerGrabThrowImpulseBase:Gameplay".  src: STRING "fPlayerGrabThrowImpulseBase:Gameplay" (the setting's key)
void DestroyINISetting_fPlayerGrabThrowImpulseBase_Gameplay()
{
    DAT_1437960e8.~SettingT();
}
}   // namespace f4m_142be33a0

// @f4 0x142be33d0
// `anonymous namespace'::`dynamic atexit destructor for 'fPlayerGrabThrowImpulseMax''
namespace f4m_142be33e0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPlayerGrabThrowImpulseMax:Gameplay".
extern SettingT<INISettingCollection> DAT_143796118;

// Exit-time destructor of the INI setting "fPlayerGrabThrowImpulseMax:Gameplay".  src: STRING "fPlayerGrabThrowImpulseMax:Gameplay" (the setting's key)
void DestroyINISetting_fPlayerGrabThrowImpulseMax_Gameplay()
{
    DAT_143796118.~SettingT();
}
}   // namespace f4m_142be33e0

// @f4 0x142be3410
// `anonymous namespace'::`dynamic atexit destructor for 'fPlayerGrabThrowStrengthMult''
namespace f4m_142be3420 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPlayerGrabThrowStrengthMult:Gameplay".
extern SettingT<INISettingCollection> DAT_143796100;

// Exit-time destructor of the INI setting "fPlayerGrabThrowStrengthMult:Gameplay".  src: STRING "fPlayerGrabThrowStrengthMult:Gameplay" (the setting's key)
void DestroyINISetting_fPlayerGrabThrowStrengthMult_Gameplay()
{
    DAT_143796100.~SettingT();
}
}   // namespace f4m_142be3420

// @f4 0x142be3450
// `dynamic atexit destructor for 'fPlayerHealthSaveOnPauseLimit''
namespace f4m_142be3460 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPlayerHealthSaveOnPauseLimit:GamePlay".
extern SettingT<INISettingCollection> fPlayerHealthSaveOnPauseLimit_f;

// Exit-time destructor of the INI setting "fPlayerHealthSaveOnPauseLimit:GamePlay".  src: STRING "fPlayerHealthSaveOnPauseLimit:GamePlay" (the setting's key)
void DestroyINISetting_fPlayerHealthSaveOnPauseLimit_GamePlay()
{
    fPlayerHealthSaveOnPauseLimit_f.~SettingT();
}
}   // namespace f4m_142be3460

// @f4 0x142be3490
// `anonymous namespace'::`dynamic atexit destructor for 'fPlayerThirdAccelerationDampenTimeS''
namespace f4m_142be34a0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPlayerThirdAccelerationDampenTime:Controls".
extern SettingT<INISettingCollection> DAT_143795e40;

// Exit-time destructor of the INI setting "fPlayerThirdAccelerationDampenTime:Controls".  src: STRING "fPlayerThirdAccelerationDampenTime:Controls" (the setting's key)
void DestroyINISetting_fPlayerThirdAccelerationDampenTime_Controls()
{
    DAT_143795e40.~SettingT();
}
}   // namespace f4m_142be34a0

// @f4 0x142be34d0
// `anonymous namespace'::`dynamic atexit destructor for 'fPlayerThirdDecelerationDampenTimeS''
namespace f4m_142be34e0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPlayerThirdDecelerationDampenTime:Controls".
extern SettingT<INISettingCollection> DAT_143795e58;

// Exit-time destructor of the INI setting "fPlayerThirdDecelerationDampenTime:Controls".  src: STRING "fPlayerThirdDecelerationDampenTime:Controls" (the setting's key)
void DestroyINISetting_fPlayerThirdDecelerationDampenTime_Controls()
{
    DAT_143795e58.~SettingT();
}
}   // namespace f4m_142be34e0

// @f4 0x142be3510
// `anonymous namespace'::`dynamic atexit destructor for 'fPlayerThirdPowerArmorAccelerationDampenTimeS''
namespace f4m_142be3520 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPlayerThirdPowerArmorAccelerationDampenTime:Controls".
extern SettingT<INISettingCollection> DAT_143795e70;

// Exit-time destructor of the INI setting "fPlayerThirdPowerArmorAccelerationDampenTime:Controls".  src: STRING "fPlayerThirdPowerArmorAccelerationDampenTime:Controls" (the setting's key)
void DestroyINISetting_fPlayerThirdPowerArmorAccelerationDampenTime_Controls()
{
    DAT_143795e70.~SettingT();
}
}   // namespace f4m_142be3520

// @f4 0x142be3550
// `anonymous namespace'::`dynamic atexit destructor for 'fPlayerThirdPowerArmorDecelerationDampenTimeS''
namespace f4m_142be3560 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPlayerThirdPowerArmorDecelerationDampenTime:Controls".
extern SettingT<INISettingCollection> DAT_143795e88;

// Exit-time destructor of the INI setting "fPlayerThirdPowerArmorDecelerationDampenTime:Controls".  src: STRING "fPlayerThirdPowerArmorDecelerationDampenTime:Controls" (the setting's key)
void DestroyINISetting_fPlayerThirdPowerArmorDecelerationDampenTime_Controls()
{
    DAT_143795e88.~SettingT();
}
}   // namespace f4m_142be3560

// @f4 0x142be37f0
// `dynamic atexit destructor for 'iActorsDismemberedPerFrame''
namespace f4m_142be3800 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "iActorsDismemberedPerFrame:GamePlay".
extern SettingT<INISettingCollection> iActorsDismemberedPerFrame_f;

// Exit-time destructor of the INI setting "iActorsDismemberedPerFrame:GamePlay".  src: STRING "iActorsDismemberedPerFrame:GamePlay" (the setting's key)
void DestroyINISetting_iActorsDismemberedPerFrame_GamePlay()
{
    iActorsDismemberedPerFrame_f.~SettingT();
}
}   // namespace f4m_142be3800
