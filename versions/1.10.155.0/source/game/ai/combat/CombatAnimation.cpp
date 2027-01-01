#include "bscore/bsscraparray.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/combat/combatanimation.h"
#include "game/ai/tesactiondata.h"
#include "shared/misc/bgsactiondata.h"
#include "shared/tesforms/character/tesidlemanager.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace AnimationSystemUtils { bool GetEventTimeFromClipData(const BSScrapArray<UtilsClipData> &, const BSFixedString &, float &, bool); }
namespace AnimationSystemUtils { float GetAnimationEndTime(const BSScrapArray<UtilsClipData> &); }

bool CombatAnimation::CanExecute() const {
    return TESIdleManager::QInstance().HasAction(ActionData.QRef(), ActionData.QAction());
}

bool CombatAnimation::GetEventData(const BSFixedString &arEvent, float &arfTime) {
    if (LoadClipData())
        return AnimationSystemUtils::GetEventTimeFromClipData(ClipData, arEvent, arfTime, false);
    return false;
}

float CombatAnimation::GetLength() {
    if (LoadClipData())
        return AnimationSystemUtils::GetAnimationEndTime(ClipData);
    return 0.0f;
}

bool CombatMovementAnimation::Execute() {
    return ExecuteTween(fMovementDirection);
}
