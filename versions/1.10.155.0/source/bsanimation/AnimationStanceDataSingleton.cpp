#include "bsanimation/animationstancedata.h"
#include "bsanimation/animationstancedatasingleton.local.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

extern BSFixedString AnimationStanceDBDataNameSC;
extern const char AnimationStanceDataRelativePathSC[40];

AnimationStanceDataHelperSingleton::~AnimationStanceDataHelperSingleton() {}

AnimationStanceDataSingletonDBData::~AnimationStanceDataSingletonDBData() {
    if (&AnimationStanceDataHelperSingleton::QInstance() && IdentifierForData != 0)
        AnimationStanceDataHelperSingleton::QInstance().RemoveStanceDataForSubgraph(IdentifierForData);
}

const BSFixedString &AnimationStanceDataSingletonDBData::GetDBDataTypeImpl() const {
    return AnimationStanceDBDataNameSC;
}

namespace AnimationStanceDataSingleton {

const BSFixedString &GetStanceDataTypeName() {
    return AnimationStanceDBDataNameSC;
}

const char *GetAnimationStanceDataRelativePath() {
    return AnimationStanceDataRelativePathSC;
}

bool GetStanceDataForSubgraph(const SubgraphIdentifier &arIdentifierC,
                              BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount> &arspStanceData) {
    return AnimationStanceDataHelperSingleton::QInstance().GetStanceDataForSubgraph(arIdentifierC, arspStanceData);
}

}  // namespace AnimationStanceDataSingleton
