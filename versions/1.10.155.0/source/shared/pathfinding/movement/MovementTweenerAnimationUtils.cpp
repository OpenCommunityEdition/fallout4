#include "bscore/bsscraparray.h"
#include "bspathfinding/idleselectionmovementdata.h"
#include "bspathfinding/movementhandleroutputdata.h"
#include "bssystem/bsfixedstring.h"
#include "shared/animation/animationsystemutils.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace MovementTweenerAnimationUtils { bool GetAnimationMovementData(const TESObjectREFR &, const BSScrapArray<AnimationSystemUtils::UtilsClipData> &, IdleMovementData &, bool); }

namespace MovementTweenerAnimationUtils {

bool GetAnimationMovementData(const TESObjectREFR &arObjectToCheckC, unsigned int aIdleFormIDC,
                              const BSFixedString &arDynamicAnimationFilenameC,
                              const BSScrapArray<AnimationSystemUtils::UtilsClipData> &arClipDataC,
                              IdleResultMovementData &arOutMovementData, bool abRequireTweenability) {
    arOutMovementData.IdleFormID = aIdleFormIDC;
    arOutMovementData.DynamicAnimationFilename = arDynamicAnimationFilenameC;
    return GetAnimationMovementData(arObjectToCheckC, arClipDataC, arOutMovementData.MovementData, abRequireTweenability);
}

}  // namespace MovementTweenerAnimationUtils
