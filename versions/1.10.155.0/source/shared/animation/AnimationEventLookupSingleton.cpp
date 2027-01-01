#include "bssystem/bsfixedstring.h"
#include "shared/animation/animationeventlookupsingleton.h"
#include "shared/animation/animationeventlookupsingleton.local.h"

extern const char AnimationEventDataRootPathSC[35];

namespace BehaviorDataUtils {

bool SetEventDataFindEventFunctorFunction(const ImportantEventData &arSetData, const BSFixedString &arEventName) {
    return arSetData.EventName == arEventName;
}

}  // namespace BehaviorDataUtils

namespace AnimationEventLookupSingleton {

bool GetClipGeneratorForEvent(const BSFixedString &arRootBehaviorName, const BSFixedString &arEvent, BSFixedString &arClipGenerator) {
    return BehaviorGraphSpecificDataLookupSingleton::QInstance().GetClipGeneratorForEvent(arRootBehaviorName, arEvent, arClipGenerator);
}

bool ForEachImportantEventData(const BSFixedString &arRootBehaviorName, IAnimationEventDataForEachFunctor &arFunctor) {
    return BehaviorGraphSpecificDataLookupSingleton::QInstance().ForEachImportantEventData(arRootBehaviorName, arFunctor);
}

const char *GetDataRelativePathForFiles() {
    return AnimationEventDataRootPathSC;
}

}  // namespace AnimationEventLookupSingleton
