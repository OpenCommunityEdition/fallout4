#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bssystem/bsfixedstring.h"
#include "shared/animation/animationeventlookupsingleton.h"
#include "shared/animation/animationeventlookupsingleton.local.h"

extern const char AnimationEventDataRootPathSC[35];

namespace {

BehaviorGraphSpecificData::BehaviorGraphSpecificData() {}

}  // namespace

ImportantEventData::ImportantEventData() : bMotionDriven(false) {}

ImportantEventData::ImportantEventData(const char *apEventName) : EventName(apEventName), bMotionDriven(false) {}

ImportantEventData::ImportantEventData(const ImportantEventData &arCopy) : EventName(arCopy.EventName),
    ClipGeneratorNameA(arCopy.ClipGeneratorNameA) {
    bMotionDriven = arCopy.bMotionDriven;
}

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

IAnimationEventDataForEachFunctor::~IAnimationEventDataForEachFunctor() {
}
