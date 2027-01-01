#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/physics2012/collide/agent/collidable/hkpcdbody.h"

struct hkAgentNnMachineBodyTemp {
    hkpCdBody m_bodyA;
    hkpCdBody m_bodyB;
    hkTransformf m_transA;
    hkTransformf m_transB;
};
