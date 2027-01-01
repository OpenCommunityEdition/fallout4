#include "bssystem/bsfixedstring.h"
#include "game/interface/pipboylogdata.h"

namespace HeroStats {

void UpdateHeroStat(const BSFixedString &arId, int aiValue) {}

}  // namespace HeroStats

PipboyLogData::PopulateStatsVisitor::PopulateStatsVisitor(PipboyLogData &arLogData) : rLogData(arLogData) {}
