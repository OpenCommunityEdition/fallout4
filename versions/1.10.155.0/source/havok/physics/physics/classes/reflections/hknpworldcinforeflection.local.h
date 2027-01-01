#pragma once
#include "havok/physics/physics/hknptypes.h"

namespace {

struct hknpWorldCinfo_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[37];
    int m_bodyBufferCapacity;
    int m_motionBufferCapacity;
    int m_constraintBufferCapacity;
    unsigned char m_simulationType;
    int m_numSplitterCells;
    float m_gravity[4];
    signed char m_enableContactCaching;
    signed char m_mergeEventsBeforeDispatch;
    unsigned char m_leavingBroadPhaseBehavior;
    float m_collisionTolerance;
    float m_relativeCollisionAccuracy;
    float m_solverTau;
    float m_solverDamp;
    int m_solverIterations;
    int m_solverMicrosteps;
    float m_defaultSolverTimestep;
    float m_maxApproachSpeedForHighQualitySolver;
    signed char m_enableDeactivation;
    int m_largeIslandSize;
    hknpContactSolverType::Enum m_contactSolverType;
    float m_unitScale;
    signed char m_applyUnitScaleToStaticConstants;
};

}  // namespace
