#include "bscore/bstarray.h"
#include "bsshader/bsshaderdismembermentdata.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/ninode.h"

namespace BSDismember {

const BSFixedString BSShaderDismembermentExtraData::sTag("DIS");

BSShaderDismembermentExtraData::BSShaderDismembermentExtraData(bool abSeveredLimb) : bSeveredLimb(abSeveredLimb) {
    SetName(sTag);
}

void BSShaderDismembermentExtraData::ChangeHitBone(unsigned int auiIndex, NiNode *apBone) {
    kHitData[auiIndex].pHitBone = apBone;
}

}  // namespace BSDismember
