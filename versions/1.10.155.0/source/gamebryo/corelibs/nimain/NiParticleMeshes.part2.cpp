#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <emmintrin.h>
#include <new>
#include <string.h>
#include <intrin.h>

// @f4 0x141bd42e0
// NiParticleMeshes::UpdateDownwardPass   niparticlemeshes.cpp:68
namespace f4m_141bd42f0 {
extern "C" void BSGeometry_UpdateDownwardPass(void* rcx, void* rdx);

struct TargetData {
    uint8_t unk00[0x10];
    uint8_t flag;
};

void NiParticleMeshes_UpdateDownwardPass(void* rcx, void* rdx) {
    uint32_t* field_170 = (uint32_t*)((uint8_t*)rcx + 0x170);
    uint32_t val_rdx = *(uint32_t*)rdx;
    *field_170 = val_rdx;

    uint8_t* field_174 = (uint8_t*)((uint8_t*)rcx + 0x174);
    TargetData* data_rdx = (TargetData*)rdx;
    *field_174 = data_rdx->flag & 1;

    BSGeometry_UpdateDownwardPass(rcx, rdx);
}
}   // namespace f4m_141bd42f0
