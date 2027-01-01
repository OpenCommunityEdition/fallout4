#pragma once

namespace {

struct hkpWorldCinfo_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[54];
    float m_gravity[4];
    int m_broadPhaseQuerySize;
    float m_collisionTolerance;
    float m_expectedMaxLinearVelocity;
    int m_sizeOfToiEventQueue;
    float m_expectedMinPsiDeltaTime;
    float m_solverDamp;
    int m_solverIterations;
    int m_solverMicrosteps;
    float m_maxConstraintViolation;
    float m_snapCollisionToConvexEdgeThreshold;
    float m_snapCollisionToConcaveEdgeThreshold;
    float m_iterativeLinearCastEarlyOutDistance;
    int m_iterativeLinearCastMaxIterations;
    signed char m_shouldActivateOnRigidBodyTransformChange;
    float m_deactivationReferenceDistance;
    float m_toiCollisionResponseRotateNormal;
    int m_maxSectorsPerMidphaseCollideTask;
    int m_maxSectorsPerNarrowphaseCollideTask;
    signed char m_processToisMultithreaded;
    int m_maxEntriesPerToiMidphaseCollideTask;
    int m_maxEntriesPerToiNarrowphaseCollideTask;
    float m_numToisTillAllowedPenetrationSimplifiedToi;
    float m_numToisTillAllowedPenetrationToi;
    float m_numToisTillAllowedPenetrationToiHigher;
    float m_numToisTillAllowedPenetrationToiForced;
    signed char m_enableDeactivation;
    signed char m_enableSimulationIslands;
    unsigned int m_minDesiredIslandSize;
    signed char m_processActionsInSingleThread;
    float m_frameMarkerPsiSnap;
};

}  // namespace `anonymous-namespace'
