#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkMotionState;
class hkStepInfo;

struct hkp4dGskVertexCollidePointsInput {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkp4dGskVertexCollidePointsInput);
    hkPadSpu<const hkMotionState *> m_motionA;
    hkPadSpu<const hkMotionState *> m_motionB;
    hkPadSpu<hkVector4f *> m_verticesA;
    hkPadSpu<int> m_numVertices;
    hkPadSpu<int> m_allocatedNumVertices;
    hkPadSpu<float> m_radiusSum;
    hkPadSpu<float> m_maxAccel;
    hkPadSpu<float> m_invMaxAccel;
    hkVector4f m_planeB;
    hkVector4f m_pointOnPlaneB;
    hkPadSpu<const hkStepInfo *> m_stepInfo;
    hkPadSpu<float> m_worstCaseApproachingDelta;
    hkVector4f m_linearTimInfo;
    hkVector4f m_deltaAngles[2];
    hkPadSpu<float> m_startRt;
};

struct hkp4dGskVertexCollidePointsOutput {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkp4dGskVertexCollidePointsOutput);
    hkp4dGskVertexCollidePointsOutput();
    hkPadSpu<float> m_Rtoi;
    hkVector4f m_collidingPoint;
};

struct hkp4dGskTolerances {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkp4dGskTolerances);
    hkPadSpu<float> m_toiSeparation;
    hkPadSpu<float> m_minSeparation;
    hkPadSpu<float> m_minSafeDeltaRt;
    hkPadSpu<float> m_minToiDeltaTime;
    hkPadSpu<float> m_toiAccuracy;
};
