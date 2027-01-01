#include "bsanimation/animationstancedata.h"
#include "bsanimation/animationstancedatasingleton.local.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

extern BSFixedString AnimationStanceDBDataNameSC;
extern const char AnimationStanceDataRelativePathSC[40];

namespace {

BSFixedString AnimationStanceDBDataNameSC("AnimationStanceDBData");

}  // namespace

AnimationStanceDataHelperSingleton::~AnimationStanceDataHelperSingleton() {}

AnimationStanceDataSingletonDBData::~AnimationStanceDataSingletonDBData() {
    if (&AnimationStanceDataHelperSingleton::QInstance() && IdentifierForData != 0)
        AnimationStanceDataHelperSingleton::QInstance().RemoveStanceDataForSubgraph(IdentifierForData);
}



namespace AnimationStanceDataSingleton {



const char *GetAnimationStanceDataRelativePath() {
    return AnimationStanceDataRelativePathSC;
}

bool GetStanceDataForSubgraph(const SubgraphIdentifier &arIdentifierC,
                              BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount> &arspStanceData) {
    return AnimationStanceDataHelperSingleton::QInstance().GetStanceDataForSubgraph(arIdentifierC, arspStanceData);
}

}  // namespace AnimationStanceDataSingleton
