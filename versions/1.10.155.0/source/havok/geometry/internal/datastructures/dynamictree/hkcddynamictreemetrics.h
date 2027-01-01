#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkVector4f;
struct hkInternalClassMember;

namespace hkcdDynamicTree {

struct CentroidMetric {
    typedef hkVector4f MetricData;
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64 n, void * p);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    CentroidMetric(hkFinishLoadedObjectFlag f);
    CentroidMetric();
    static const hkInternalClassMember Members[0];
};

struct BalanceMetric {
    typedef hkVector4f MetricData;
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64 n, void * p);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    BalanceMetric(hkFinishLoadedObjectFlag f);
    BalanceMetric();
    static const hkInternalClassMember Members[0];
};

struct AnisotropicMetric {
    struct MetricData {
        hkVector4f m_center;  // 0x0
        hkVector4f m_extent;  // 0x10
    };
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64 n, void * p);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    AnisotropicMetric(hkFinishLoadedObjectFlag f);
    AnisotropicMetric();
    static const hkInternalClassMember Members[0];
};

}  // namespace hkcdDynamicTree
