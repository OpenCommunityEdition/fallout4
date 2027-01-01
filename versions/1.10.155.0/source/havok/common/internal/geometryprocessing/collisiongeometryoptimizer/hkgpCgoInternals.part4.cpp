#include "f4_common.h"


// @f4 0x1419f5070
// hkAlgorithm::quickSortRecursive<hkgpCgo::ClusterData,hkAlgorithm::less<hkgpCgo::ClusterData> >   hksort.inl:92
namespace f4m_1419f5080 {
namespace hkgpCgo {
struct ClusterData {
    float m_errorRange[2];
    int m_numVertices;
};
}
namespace hkAlgorithm {
template<class T> class less {};
template<class T, class L> void quickSortRecursive(T*, int, int, L);
// src: PC_PDB_2019 0x1419f5080
// src: Havok 2014.1.0 SDK
template<> void quickSortRecursive<hkgpCgo::ClusterData, less<hkgpCgo::ClusterData> >(hkgpCgo::ClusterData* pArr, int d, int h, less<hkgpCgo::ClusterData> cmpLess)
{
    int i, j;
    __declspec(align(16)) hkgpCgo::ClusterData str;
begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];
    do {
        while (pArr[j].m_errorRange[0] < str.m_errorRange[0]) { j++; }
        while (str.m_errorRange[0] < pArr[i].m_errorRange[0]) { i--; }
        if (i >= j) {
            if (i != j) {
                __declspec(align(16)) hkgpCgo::ClusterData zal;
                hkgpCgo::ClusterData& pi = pArr[i];
                hkgpCgo::ClusterData& pj = pArr[j];
                zal = pi; pi = pj; pj = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);
    if (d < i) quickSortRecursive(pArr, d, i, cmpLess);
    if (j < h) { d = j; goto begin; }
}
}
}   // namespace f4m_1419f5080
