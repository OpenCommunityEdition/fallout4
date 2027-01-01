#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#include "shared/misc/miscstats.h"
#include "shared/misc/miscstats.local.h"

namespace { extern bool bMiscStatsInitialized; }
namespace { bool AddStatPriv(MiscStatManager::MISC_STAT_TYPE, const BSFixedString &, const char *, int, bool, bool); }
namespace { extern BSTArray<MiscStat, BSTArrayHeapAllocator> MiscStatsA; }

namespace {

BSTArray<MiscStat, BSTArrayHeapAllocator> MiscStatsA;

}  // namespace

namespace MiscStatManager {

void InitSDM() {
    bMiscStatsInitialized = true;
}

bool AddStat(MISC_STAT_TYPE aeType, const BSFixedString &astrID, const char *apDisplayName, int aiInitial, bool abShowIfZero) {
    return AddStatPriv(aeType, astrID, apDisplayName, aiInitial, abShowIfZero, false);
}

void SetStat(MISC_STAT_TYPE aeType, const BSFixedString &astrID, const char *apDisplayName, int aiValue, bool abShowIfZero) {
    AddStatPriv(aeType, astrID, apDisplayName, aiValue, abShowIfZero, true);
}

}  // namespace MiscStatManager

namespace MiscStatManager { namespace {

IMiscStatVisitorWrapper::IMiscStatVisitorWrapper(IMiscStatVisitor &arVisitor) : rVisitor(arVisitor) {}

}}  // namespace MiscStatManager

namespace MiscStatManager {

unsigned int GetNumberOfStats() {
    return MiscStatsA.QSize();
}

}  // namespace MiscStatManager
