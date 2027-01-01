#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/animationspeedinformationsingleton.local.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bssystem/bsfixedstring.h"

extern const char AnimationSpeedInformationRelativePathSC[39];
extern BSFixedString AnimationSpeedInformationDBDataNameSC;

AnimationSpeedInformationHelperSingleton::~AnimationSpeedInformationHelperSingleton() {}

AnimationSpeedInformationDBData::~AnimationSpeedInformationDBData() {
    if (&AnimationSpeedInformationHelperSingleton::QInstance() && IdentifierForData != 0)
        AnimationSpeedInformationHelperSingleton::QInstance().RemoveSpeedInformationForSubgraph(IdentifierForData);
}

const BSFixedString &AnimationSpeedInformationDBData::GetDBDataTypeImpl() const {
    return AnimationSpeedInformationDBDataNameSC;
}

namespace AnimationSpeedInformationSingleton {

const char *GetAnimationSpeedInformationDataRelativePath() {
    return AnimationSpeedInformationRelativePathSC;
}

const BSFixedString &AnimationSpeedInformationDBDataType() {
    return AnimationSpeedInformationDBDataNameSC;
}

const AnimationSpeedInformation *GetSpeedInformationForSubgraph(const SubgraphIdentifier &arIdentifierC) {
    if (&AnimationSpeedInformationHelperSingleton::QInstance())
        return AnimationSpeedInformationHelperSingleton::QInstance().GetSpeedInformationForSubgraph(arIdentifierC);
    return 0;
}

}  // namespace AnimationSpeedInformationSingleton
