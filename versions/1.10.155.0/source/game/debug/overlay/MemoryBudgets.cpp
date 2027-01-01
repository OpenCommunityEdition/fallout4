#include "bscore/memorydefs.h"
#include "bscore/memoryusagetracker.h"
#include "bsmain/setting.h"
#include "game/debug/overlay/xdpagesetting.h"

namespace MemoryBudget { extern SettingT<DPageSettingCollection> iniBudgetAG[21]; }

namespace MemoryBudget {

const char *GetBudgetName(MEM_GROUP abcCategory) {
    return MemoryUsageTracker::GetMemGroupName(abcCategory);
}

unsigned int GetBudget(MEM_GROUP abcBudget) {
    return iniBudgetAG[abcBudget].UInt();
}

bool CheckMemoryBudgets() {
    return false;
}

}  // namespace MemoryBudget
