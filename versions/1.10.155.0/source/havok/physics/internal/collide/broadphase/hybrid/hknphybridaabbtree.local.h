#pragma once

class hknpHybridAabbTreeUtil {
public:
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
