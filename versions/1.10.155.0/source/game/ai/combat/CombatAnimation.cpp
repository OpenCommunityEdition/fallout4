#include "bscore/bsscraparray.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combatanimation.h"
#include "game/ai/tesactiondata.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/bgsactiondata.h"
#include "shared/tesforms/character/tesidlemanager.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace AnimationSystemUtils { bool GetEventTimeFromClipData(const BSScrapArray<AnimationSystemUtils::UtilsClipData> &arClipData, const BSFixedString &arEventName, float &arfTime, bool abRelativeToCurrent); }
namespace AnimationSystemUtils { void GetTranslationFromClipData(const BSScrapArray<AnimationSystemUtils::UtilsClipData> &arClipData, float afTime, NiPoint3 &arOut); }
namespace AnimationSystemUtils { bool GetAnimationTranslation(const BSScrapArray<AnimationSystemUtils::UtilsClipData> &arClipData, NiPoint3 &arTranslate); }
namespace AnimationSystemUtils { bool GetAnimationTimeForDistance(const BSScrapArray<AnimationSystemUtils::UtilsClipData> &arClipData, float afDistance, float &arfTime); }
namespace AnimationSystemUtils { bool GetEventTimeFromClipData(const BSScrapArray<UtilsClipData> &, const BSFixedString &, float &, bool); }
namespace AnimationSystemUtils { float GetAnimationEndTime(const BSScrapArray<UtilsClipData> &); }

Actor &CombatAnimation::QActor() const {
    return static_cast<Actor &>(*ActionData.QRef());
}

bool CombatAnimation::CanExecute() const {
    return TESIdleManager::QInstance().HasAction(ActionData.QRef(), ActionData.QAction());
}

bool CombatAnimation::GetEventData(const BSFixedString &arEvent, float &arfTime) {
    if (LoadClipData())
        return AnimationSystemUtils::GetEventTimeFromClipData(ClipData, arEvent, arfTime, false);
    return false;
}

bool CombatAnimation::GetEventData(const BSFixedString &arEvent, float &arfTime, NiPoint3 &arTranslation) {
    bool bResult = false;
    if (LoadClipData()) {
        if (AnimationSystemUtils::GetEventTimeFromClipData(ClipData, arEvent, arfTime, false)) {
            AnimationSystemUtils::GetTranslationFromClipData(ClipData, arfTime, arTranslation);
            arTranslation *= ActionData.QRef()->GetScale();
            bResult = true;
        }
    }
    return bResult;
}

bool CombatAnimation::GetTranslation(NiPoint3 &arTranslation) {
    if (LoadClipData() && AnimationSystemUtils::GetAnimationTranslation(ClipData, arTranslation)) {
        float scale = ActionData.QRef()->GetScale();
        arTranslation *= scale;
        return true;
    }
    return false;
}

bool CombatAnimation::GetTranslationForDistance(float afDistance, float &arfTime, NiPoint3 &arTranslation) {
    bool bResult = false;
    if (LoadClipData()) {
        if (AnimationSystemUtils::GetAnimationTimeForDistance(ClipData, afDistance, arfTime)) {
            AnimationSystemUtils::GetTranslationFromClipData(ClipData, arfTime, arTranslation);
            float scale = ActionData.QRef()->GetScale();
            arTranslation *= scale;
            bResult = true;
        }
    }
    return bResult;
}

float CombatAnimation::GetEventTime(const BSFixedString &arEvent) {
    float ftime = 0.0f;
    if (LoadClipData())
        AnimationSystemUtils::GetEventTimeFromClipData(ClipData, arEvent, ftime, false);
    return ftime;
}

float CombatAnimation::GetLength() {
    if (LoadClipData())
        return AnimationSystemUtils::GetAnimationEndTime(ClipData);
    return 0.0f;
}

bool CombatMovementAnimation::Execute() {
    return ExecuteTween(fMovementDirection);
}
