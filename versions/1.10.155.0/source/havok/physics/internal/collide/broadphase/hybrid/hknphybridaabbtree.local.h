#pragma once

class hknpHybridAabbTreeUtil {
public:
    static void includePoint(unsigned int *, unsigned int *, unsigned int *);
    static int getMajorAxis(unsigned int * v);
};

template <class T, class U, class V>
struct OptimizeStruct {
    // TODO m_leafStartIdx: its type differs between instantiations, such as int
    // TODO m_numLeaves: its type differs between instantiations, such as int
    // TODO m_childIdx: its type differs between instantiations, such as int
    V m_centerSpace;
    T m_internalNodeIdx;
};
