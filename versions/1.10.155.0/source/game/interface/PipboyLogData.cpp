#include "bscore/bsassert.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/pipboyarray.h"
#include "game/interface/pipboydatagroup.h"
#include "game/interface/pipboylogdata.h"
#include "game/interface/pipboythrottlemanager.h"
#include "shared/misc/miscstats.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

#undef BS_FILE
#define BS_FILE "Interface\\PipboyLogData.cpp"
namespace TESObjectREFR_Events { void UnregisterForTrackedStatsEvent(BSTEventSink<TESTrackedStatsEvent> *); }

const BSFixedString PipboyLogData::StatTypeNameKeySC("text");
const BSFixedString PipboyLogData::StatArrayKeySC("statArray");
const BSFixedString PipboyLogData::StatNameKeySC("text");
const BSFixedString PipboyLogData::StatShowIfZeroKeySC("showIfZero");
const BSFixedString PipboyLogData::StatValueKeySC("value");

namespace HeroStats {

void UpdateHeroStat(const BSFixedString &arId, int aiValue) {}

}  // namespace HeroStats

PipboyLogData::PipboyLogData(PipboyThrottleManager &arThrottleManager, PipboyArray &arStatTypeList) : PipboyDataGroup(arThrottleManager,
                             arStatTypeList), rStatTypeArray(arStatTypeList) {}

void PipboyLogData::DoClearSink() {
    if (this)
        TESObjectREFR_Events::UnregisterForTrackedStatsEvent(this);
    else
        TESObjectREFR_Events::UnregisterForTrackedStatsEvent(this);
}

BSEventNotifyControl PipboyLogData::ProcessEvent(const TESTrackedStatsEvent &arTrackedStatsEvent,
                                                 BSTEventSource<TESTrackedStatsEvent> *apTEventSource) {
    UpdateStat(arTrackedStatsEvent.sStat, arTrackedStatsEvent.iValue);
    return Continue;
}

PipboyLogData::PopulateStatsVisitor::PopulateStatsVisitor(PipboyLogData &arLogData) : rLogData(arLogData) {}

unsigned int PipboyLogData::GetStatTypeIndex(MiscStatManager::MISC_STAT_TYPE aeStatType) {
    for (unsigned int i = 0; i < 5; ++i) {
        if (VisibleStatTypes[i] == aeStatType)
            return i;
    }
    BSASSERT(214, false, "Stat type not found!");
    return 0xFFFFFFFF;
}

bool PipboyLogData::IsVisibleStatType(MiscStatManager::MISC_STAT_TYPE aeType) {
    for (unsigned int i = 0; i < 5; ++i) {
        if (VisibleStatTypes[i] == aeType)
            return true;
    }
    return false;
}
