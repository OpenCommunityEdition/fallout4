#include "bscore/bscoretypes.h"
#include "bssystem/bsfixedstring.h"
#include "game/misc/miscstatssl.local.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"

namespace MiscStatManager { void SetStat(MISC_STAT_TYPE, const BSFixedString &, const char *, int, bool); }

namespace MiscStatManager { namespace {

SaveStatVisitor::SaveStatVisitor(BGSSaveGameBuffer &arBuffer) : rBuffer(arBuffer) {}

BSContainer::ForEachResult RevertStatVisitor::Visit(const BSFixedString &arFixedString, const BSFixedString &arFixedString2,
                                                    MISC_STAT_TYPE aeMISC_STAT_TYPE, int aiValue, bool abValue) {
    SetStat(aeMISC_STAT_TYPE, arFixedString, arFixedString2.QString(), 0, true);
    return BSContainer::Continue;
}

}}  // namespace MiscStatManager
