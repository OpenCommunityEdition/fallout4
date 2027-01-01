#pragma once
#include "bscore/bscoretypes.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"

class BShkbAnimationGraph;

namespace FootIKUtils {

struct FootIKUtilFunctor {
    FootIKUtilFunctor(bool abOnStairs, bool abIsPlayer);
    BSContainer::ForEachResult operator()(BShkbAnimationGraph & arhkbGraph);
    NiPoint3A FootIKError;  // 0x0
    hkQuaternionf FootIKAlignment;  // 0x10
    bool bTranslError;  // 0x20
    bool bRotError;  // 0x21
    bool bHitSomething;  // 0x22
    bool bOnStairs;  // 0x23
    bool bHumanGraph;  // 0x24
    bool bIsPlayer;  // 0x25
};

}  // namespace FootIKUtils
