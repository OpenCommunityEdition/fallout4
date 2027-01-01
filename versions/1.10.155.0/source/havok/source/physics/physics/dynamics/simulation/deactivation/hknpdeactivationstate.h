#pragma once

class hkVector4f;
class hknpMotion;
class hknpMotionProperties;

struct hknpDeactivationState {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void initDeactivationState(int, bool);
    void resetCounters(int);
    int checkMotionForDeactivation(hknpMotion &, const hknpMotionProperties *, const hkVector4f &);
    int getNumInactiveFrames() const;
    unsigned int isOkToDeactivateAsMask(const hknpMotionProperties &) const;
    unsigned int isDeactivationEnabled() const;
    unsigned int m_referencePosition;  // 0x0
    unsigned int m_referenceOrientation;  // 0x4
    short m_accumVelocityDiff;  // 0x8
    unsigned char m_frameCounter;  // 0xa
    unsigned char m_numDeactivationChecks;  // 0xb
    unsigned char m_velocityScaleSquared[2];  // 0xc
};
