#include "bscore/bstarray.h"
#include "bsshader/bsshaderdismembermentdata.h"
#include "gamebryo/corelibs/nimain/ninode.h"

namespace BSDismember {

BSShaderDismembermentExtraData::BSShaderDismembermentExtraData(bool abSeveredLimb) : bSeveredLimb(abSeveredLimb) {
    SetName(sTag);
}

void BSShaderDismembermentExtraData::ChangeHitBone(unsigned int auiIndex, NiNode *apBone) {
    kHitData[auiIndex].pHitBone = apBone;
}

}  // namespace BSDismember
