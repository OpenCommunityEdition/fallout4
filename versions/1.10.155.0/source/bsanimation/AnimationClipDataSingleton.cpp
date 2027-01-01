#include <windows.h>
#include "bsanimation/animationclipdatasingleton.h"
#include "bsanimation/animationclipdatasingleton.local.h"
#include "bsanimation/bsanimationloadorderevent.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstevent.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/bsresourcenibinarystream.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"

extern const char ClipGeneratorDataRelativePathSC[39];
extern const char AnimationOffsetDataRelativePathSC[37];
extern const char PersistantSubgraphInfoAndOffsetDataFilenameSC[40];
extern BSFixedString SubgraphClipDataDBDataNameSC;

namespace {

SlerpCalculationPolicy::~SlerpCalculationPolicy() {}

void SlerpCalculationPolicy::operator()(const NiQuaternion &arFirstVal, const NiQuaternion &arSecondVal, float afPercent,
                                      NiQuaternion &arOutData) const {
    arOutData.Slerp(afPercent, arFirstVal, arSecondVal);
}

}  // namespace

namespace AnimationClipDataSingletonUtils {

const char *GetClipGeneratorDataRelativePath() {
    return ClipGeneratorDataRelativePathSC;
}

const char *GetAnimationOffsetDataRelativePath() {
    return AnimationOffsetDataRelativePathSC;
}

const char *GetPersistantSubgraphInfoAndOffsetDataFilename() {
    return PersistantSubgraphInfoAndOffsetDataFilenameSC;
}

const BSFixedString &GetSubgraphClipDataDBDataName() {
    return SubgraphClipDataDBDataNameSC;
}

}  // namespace AnimationClipDataSingletonUtils

BSEventNotifyControl AnimationClipDataSingleton::ProcessEvent(const AnimationDataCleanupEvent &arAnimationDataCleanupEvent,
                                                              BSTEventSource<AnimationDataCleanupEvent> *apTEventSource) {
    return Continue;
}

bool AnimationClipDataSingleton::ReadSubgraphAndOffsetData(BSResourceNiBinaryStream &arFileToReadFrom,
                                                           const SubgraphIdentifier &arIdentifierC, bool abShouldBoundAnimationsLinkC) {
    _FILETIME k_FILETIME;
    return ReadSubgraphDataHelper(arFileToReadFrom, arIdentifierC, k_FILETIME, true, false, abShouldBoundAnimationsLinkC);
}

#ifdef BETAVERSION
AnimationClipDataSingleton::IClipGeneratorForEachFunctor::~IClipGeneratorForEachFunctor() {}

AnimationClipDataSingleton::ISubgraphClipDataForEachFunctor::~ISubgraphClipDataForEachFunctor() {}
#endif

const BSFixedString &SubgraphAndOffsetDBData::GetDBDataTypeImpl() const {
    return SubgraphClipDataDBDataNameSC;
}
