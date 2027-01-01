#include "game/ai/nonmorphfacemanagement.local.h"
#include "shared/animation/animationsystemutils.h"

namespace {

EachGraphMgrFunctor::EachGraphMgrFunctor(AnimationSystemUtils::SetGraphVariableFunctor<float> &arFunctor) : rFunctor(arFunctor) {}

}  // namespace
