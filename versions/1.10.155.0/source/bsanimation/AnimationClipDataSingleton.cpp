#include <stdlib.h>
#include <windows.h>
#include "bsanimation/animationclipdatasingleton.h"
#include "bsanimation/animationclipdatasingleton.local.h"
#include "bsanimation/bsanimationloadorderevent.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsstring.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bssystemdir.h"
#include "gamebryo/corelibs/nimain/bsresourcenibinarystream.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

static BSFixedString SubgraphClipDataDBDataNameSC;
namespace BSStringUtilities { char *Rstrip(char *apString); }
namespace SaveLoadBinaryHelpers { void LoadFixedString(NiBinaryStream &arStream, BSFixedString &arFixedString); }
namespace { void ReadClipGeneratorDataIntoHashBinary(unsigned int aVersion, BSResourceNiBinaryStream &arGeneratorDataFile, BSTHashMap<BSFixedString, const ClipGeneratorData *, BSTDefaultScatterTable> &arClipGeneratorData); }
namespace { void ReadClipGeneratorDataIntoHashPlainText(unsigned int aVersion, BSResourceNiBinaryStream &arGeneratorDataFile, BSTHashMap<BSFixedString, const ClipGeneratorData *, BSTDefaultScatterTable> &arClipGeneratorData); }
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

BSFixedString SingleAnimationFilenameSC("Meshes/AnimTextData/BehaviorClipInformationAndSubgraphAnimationOffsetsSingleFile.txt");
BSFixedString SubgraphClipDataDBDataNameSC("SubgraphClipDataDBDataName");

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



}  // namespace AnimationClipDataSingletonUtils

BSEventNotifyControl AnimationClipDataSingleton::ProcessEvent(const AnimationDataCleanupEvent &arAnimationDataCleanupEvent,
                                                              BSTEventSource<AnimationDataCleanupEvent> *apTEventSource) {
    return Continue;
}

bool AnimationClipDataSingleton::GetClipInformation(const SubgraphIdentifier &arIdentifierC, const BSFixedString &arClipNameC,
    AnimationClipDataSingleton::AnimationClipData &arAnimClipData) const {
    return const_cast<AnimationClipDataSingleton *>(this)->GetClipInformation(arIdentifierC, arClipNameC, BSFixedString::QEmptyString(),
        arAnimClipData);
}



bool AnimationClipDataSingleton::ReadSubgraphAndOffsetData(BSResourceNiBinaryStream &arFileToReadFrom,
                                                           const SubgraphIdentifier &arIdentifierC, bool abShouldBoundAnimationsLinkC) {
    _FILETIME k_FILETIME;
    return ReadSubgraphDataHelper(arFileToReadFrom, arIdentifierC, k_FILETIME, true, false, abShouldBoundAnimationsLinkC);
}

namespace {

bool ReadClipGeneratorDataIntoHash(BSResourceNiBinaryStream &arGeneratorDataFile, BSFixedString &arBehaviorName,
    BSTHashMap<BSFixedString, const ClipGeneratorData *, BSTDefaultScatterTable> &arClipGeneratorData, const BSTHashMap<BSFixedString,
    const LoadedGraphData *, BSTDefaultScatterTable> *apDataToCheck) {
    bool bResult = false;
    if (arGeneratorDataFile) {
        char readData[1024];
        arGeneratorDataFile.GetLine(readData, 1024, 10);
        BSStringUtilities::Rstrip(readData);
        unsigned int version = atoi(&readData[1]);
        if (version >= 4)
            SaveLoadBinaryHelpers::LoadFixedString(arGeneratorDataFile, arBehaviorName);
        if (!apDataToCheck || !apDataToCheck->QContainsKey(arBehaviorName)) {
            if (version >= 3)
                ReadClipGeneratorDataIntoHashBinary(version, arGeneratorDataFile, arClipGeneratorData);
            else
                ReadClipGeneratorDataIntoHashPlainText(version, arGeneratorDataFile, arClipGeneratorData);
            bResult = true;
        }
    }
    return bResult;
}

}  // namespace

#ifdef BETAVERSION
AnimationClipDataSingleton::IClipGeneratorForEachFunctor::~IClipGeneratorForEachFunctor() {}

AnimationClipDataSingleton::ISubgraphClipDataForEachFunctor::~ISubgraphClipDataForEachFunctor() {}
#endif


