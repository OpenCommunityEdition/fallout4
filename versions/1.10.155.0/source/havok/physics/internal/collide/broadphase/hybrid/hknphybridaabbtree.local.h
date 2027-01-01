#pragma once

#define HKNP_HYBRID_AABB_TREE_OPTIMIZE_STRUCT

class hknpHybridAabbTreeUtil {
public:
    template <class T>
    static unsigned int distanceSquared2(const T &, unsigned int *const);
    template <class T>
    static void combine(const T &, const T &, T *__restrict);
    static void includePoint(unsigned int *, unsigned int *, unsigned int *);
    static int getMajorAxis(unsigned int *v);
};

template <class T, class U, class V>
struct OptimizeStruct {
    V m_centerSpace;
    int m_leafStartIdx;
    int m_numLeaves;
    T m_internalNodeIdx;
    int m_childIdx;
};
