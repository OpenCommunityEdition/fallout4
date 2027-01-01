#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkVector4f;
class hknpMotion;
class hknpMotionProperties;

struct hknpDeactivationState {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpDeactivationState);
    void initDeactivationState(int, bool);
    void resetCounters(int random);
    int checkMotionForDeactivation(hknpMotion &, const hknpMotionProperties *, const hkVector4f &);
    int getNumInactiveFrames() const;
    unsigned int isOkToDeactivateAsMask(const hknpMotionProperties &motionProperties) const;
    unsigned int isDeactivationEnabled() const { return m_numDeactivationChecks != 255; }
    unsigned int m_referencePosition;
    unsigned int m_referenceOrientation;
    short m_accumVelocityDiff;
    unsigned char m_frameCounter;
    unsigned char m_numDeactivationChecks;
    unsigned char m_velocityScaleSquared[2];
};

#include "havok/physics/physics/dynamics/simulation/deactivation/hknpdeactivationstate.inl"
