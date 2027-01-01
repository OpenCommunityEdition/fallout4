#include "bscore/bsspinlock.h"
#include "game/ai/nonmorphfacemanagement.h"
#include "game/ai/nonmorphfacemanagement.local.h"
#include "shared/animation/animationsystemutils.h"

namespace {

BSSpinLock ProtectInternalDataLock;

EachGraphMgrFunctor::EachGraphMgrFunctor(AnimationSystemUtils::SetGraphVariableFunctor<float> &arFunctor) : rFunctor(arFunctor) {}

}  // namespace

NonMorphFaceManagement::InstanceData::InstanceData(NonMorphFaceManagement::InstanceData &arData) {
    pInstanceData = arData.pInstanceData;
    arData.pInstanceData = 0;
}

NMFM_InternalInstanceData *NonMorphFaceManagement::InternalManagement::GetRawData(const InstanceData &arData) {
    return static_cast<NMFM_InternalInstanceData *>(arData.pInstanceData);
}

void NonMorphFaceManagement::InternalManagement::SetRawData(InstanceData &arData, NMFM_InternalInstanceData *apData) {
    arData.pInstanceData = apData;
}
