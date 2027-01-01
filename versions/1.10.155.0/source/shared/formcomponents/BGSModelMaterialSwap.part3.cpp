#include "f4_common.h"


// @f4 0x1400531b0
// BGSModelMaterialSwap::Apply   bgsmodelmaterialswap.cpp:344
namespace f4m_1400531b0 {
struct Caps { float* d; void** b; int* e; void** a; float* c; };
extern float DAT_142c48d68;
void BSVisit_TraverseScenegraphGeometries(void*, const Caps&);
void BGSModelMaterialSwap_Apply(void* a, void* b, float c, float d, int e) {
    if (a) {
        if (b || c != DAT_142c48d68 || d != DAT_142c48d68) {
            Caps caps = { &d, &b, &e, &a, &c };
            BSVisit_TraverseScenegraphGeometries(a, caps);
        }
    }
}
}   // namespace f4m_1400531b0
