#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkBool;
class hkQsTransformf;

class hkaLookAtIkSolver : public hkReferencedObject {
public:
    struct Setup {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        Setup();
        hkVector4f m_fwdLS;  // 0x0
        hkVector4f m_eyePositionLS;  // 0x10
        hkVector4f m_limitAxisMS;  // 0x20
        float m_limitAngle;  // 0x30
    };
    struct RangeLimits {
        float m_limitAngleUp;  // 0x0
        float m_limitAngleDown;  // 0x4
        float m_limitAngleLeft;  // 0x8
        float m_limitAngleRight;  // 0xc
        hkVector4f m_upAxisMS;  // 0x10
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static hkBool solve(const hkaLookAtIkSolver::Setup &, const hkVector4f &, float, hkQsTransformf &, const hkaLookAtIkSolver::RangeLimits *);
    static void cartesianFromSpherical(hkVector4f &);
    static void sphericalFromCartesian(hkVector4f &);
    static float lookAtAtan2(float, float);
};
