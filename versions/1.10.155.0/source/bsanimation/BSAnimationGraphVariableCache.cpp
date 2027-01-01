#include "bsanimation/bsanimationgraphvariablecache.local.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalue.h"

extern const BSFixedString *AnimationVariableIDNames;
extern unsigned int NumVarIds;

namespace BSAnimationGraphVariableCacheNS {

void InitSDM(const BSFixedString *aAnimationVariableIDNames, unsigned int aNumVarIds) {
    AnimationVariableIDNames = aAnimationVariableIDNames;
    NumVarIds = aNumVarIds;
}

void KillSDM() {
    AnimationVariableIDNames = 0;
    NumVarIds = 0;
}

}  // namespace BSAnimationGraphVariableCacheNS

AnimVariableCacheInfo::AnimVariableCacheInfo(const BSFixedString &arVariableName, hkbVariableValue *apVariable) :
                                             VariableName(arVariableName), pVariable(apVariable) {}

namespace {

SettingT<INISettingCollection> bUseVariableCacheS("bUseVariableCache:Animation", true);

bool AnimVariableCacheInfoFindFunctor(const AnimVariableCacheInfo &arCacheInfo, const char *apVariableToFind) {
    return apVariableToFind == arCacheInfo.VariableName.QString();
}

}  // namespace
