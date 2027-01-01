#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"

class hkVector4fComparison;
struct hkcdInterval4;

struct hkcdInterval4 {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkcdInterval4(const hkVector4f & d0, const hkVector4f & d1, const hkVector4f & d2, const hkVector4f & d3, const hkVector4f * verts);
    hkVector4fComparison intersect(const hkcdInterval4 & span);
    hkVector4f m_min;  // 0x0
    hkVector4f m_max;  // 0x10
};
