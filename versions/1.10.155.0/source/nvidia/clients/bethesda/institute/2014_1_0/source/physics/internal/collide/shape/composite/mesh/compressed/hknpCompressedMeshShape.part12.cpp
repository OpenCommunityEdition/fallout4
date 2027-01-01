#include "f4_common.h"


// @f4 0x1415bcfa0
// hkAlgorithm::quickSortRecursive<hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::Quad,hkAlgorithm::less<hkcdStaticMeshTree<hk   hksort.inl:92
namespace f4m_1415bcfb0 {
// src: PDB 1.10.155

struct Quad_1415bcfb0 {
    float a;
    float b;
    float score;
};
struct LessQuad_1415bcfb0 {
    __forceinline bool operator()(const Quad_1415bcfb0& a, const Quad_1415bcfb0& b) const {
        return a.score < b.score;
    }
};

void quickSortRecursive_1415bcfb0(Quad_1415bcfb0* pArr, int d, int h, LessQuad_1415bcfb0 cmpLess) {
    int i, j;
    __declspec(align(16)) Quad_1415bcfb0 str;
begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];
    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;
        if (i >= j) {
            if (i != j) {
                Quad_1415bcfb0& a = pArr[i];
                Quad_1415bcfb0& b = pArr[j];
                __declspec(align(16)) Quad_1415bcfb0 t = a;
                a = b;
                b = t;
            }
            i--;
            j++;
        }
    } while (j <= i);
    if (d < i) quickSortRecursive_1415bcfb0(pArr, d, i, cmpLess);
    if (j < h) { d = j; goto begin; }
}
}   // namespace f4m_1415bcfb0
