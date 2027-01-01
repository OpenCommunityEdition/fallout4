#include "game/ai/animation/bsdirectatmodifierinterface.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"

namespace BGSAnimationSystemUtils { void TransformTargetLocationToCharacterWorldSpaceHelper(const hkbContext &, hkVector4f &); }

BSDirectAtModifierInterface::~BSDirectAtModifierInterface() {}

void BSDirectAtModifierInterface::TransformTargetLocationToCharacterWorldSpaceImpl(const hkbContext &arContext, hkVector4f &arLocation) {
    BGSAnimationSystemUtils::TransformTargetLocationToCharacterWorldSpaceHelper(arContext, arLocation);
}
