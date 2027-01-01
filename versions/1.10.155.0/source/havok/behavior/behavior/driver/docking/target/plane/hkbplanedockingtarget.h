#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/driver/docking/target/hkbdockingtarget.h"

class hkQsTransformf;

class hkbPlaneDockingTarget : public hkbDockingTarget {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbPlaneDockingTarget(const hkVector4f &);
    virtual void getDockedTransform(const hkQsTransformf &, float, float, hkQsTransformf &);
    hkBool m_active;  // 0x10
    hkVector4f m_plane;  // 0x20
};
