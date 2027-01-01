#include "f4_common.h"


// @f4 0x140052fc0
// BGSModelMaterialSwap::SwapMaterials   bgsmodelmaterialswap.cpp:498
namespace f4m_140052fc0 {
extern float DAT_142c48d68;
extern void BGSModelMaterialSwap_Apply(void*, void*, float, float, uint64_t);

struct S {
    char pad[0x30];
    void* f30;
    float f38;
};

void BGSModelMaterialSwap_SwapMaterials(S* self, void* p)
{
    if (!p)
        return;
    float f = DAT_142c48d68;
    if (!self->f30 && f <= self->f38)
        return;
    BGSModelMaterialSwap_Apply(p, self->f30, self->f38, f, 0);
}
}   // namespace f4m_140052fc0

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
