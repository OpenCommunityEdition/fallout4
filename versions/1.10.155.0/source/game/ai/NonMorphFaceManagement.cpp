#include "game/ai/nonmorphfacemanagement.h"
#include "game/ai/nonmorphfacemanagement.local.h"
#include "shared/animation/animationsystemutils.h"

namespace {

EachGraphMgrFunctor::EachGraphMgrFunctor(AnimationSystemUtils::SetGraphVariableFunctor<float> &arFunctor) : rFunctor(arFunctor) {}

}  // namespace

NonMorphFaceManagement::InstanceData::InstanceData(NonMorphFaceManagement::InstanceData &arData) {
    pInstanceData = arData.pInstanceData;
    arData.pInstanceData = 0;
}
