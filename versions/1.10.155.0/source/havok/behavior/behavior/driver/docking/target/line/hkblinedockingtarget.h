#pragma once
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/driver/docking/target/hkbdockingtarget.h"

class hkbLineDockingTarget : public hkbDockingTarget {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbLineDockingTarget();
    virtual void getDockedTransform(const hkQsTransformf &, float, float, hkQsTransformf &);
    hkBool m_active;  // 0x10
    hkBool m_constrainRotation;  // 0x11
    float m_lineParam;  // 0x14
    hkQsTransformf m_endPointA;  // 0x20
    hkQsTransformf m_endPointB;  // 0x50
};
