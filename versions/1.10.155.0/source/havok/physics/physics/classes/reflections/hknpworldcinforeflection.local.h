#pragma once
#include "havok/source/physics/physics/hknptypes.h"

namespace `anonymous-namespace' {

struct hknpWorldCinfo_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[37];  // 0x0
    int m_bodyBufferCapacity;  // 0x94
    int m_motionBufferCapacity;  // 0x98
    int m_constraintBufferCapacity;  // 0x9c
    unsigned char m_simulationType;  // 0xa0
    int m_numSplitterCells;  // 0xa4
    float m_gravity[4];  // 0xa8
    signed char m_enableContactCaching;  // 0xb8
    signed char m_mergeEventsBeforeDispatch;  // 0xb9
    unsigned char m_leavingBroadPhaseBehavior;  // 0xba
    float m_collisionTolerance;  // 0xbc
    float m_relativeCollisionAccuracy;  // 0xc0
    float m_solverTau;  // 0xc4
    float m_solverDamp;  // 0xc8
    int m_solverIterations;  // 0xcc
    int m_solverMicrosteps;  // 0xd0
    float m_defaultSolverTimestep;  // 0xd4
    float m_maxApproachSpeedForHighQualitySolver;  // 0xd8
    signed char m_enableDeactivation;  // 0xdc
    int m_largeIslandSize;  // 0xe0
    hknpContactSolverType::Enum m_contactSolverType;  // 0xe4
    float m_unitScale;  // 0xe8
    signed char m_applyUnitScaleToStaticConstants;  // 0xec
};

}  // namespace `anonymous-namespace'
