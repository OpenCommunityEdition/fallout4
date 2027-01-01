#include "f4_common.h"


// @f4 0x14192d5e0
// hkpBallAndSocketConstraintData::getRuntimeInfo   hkpballandsocketconstraintdata.cpp:77
namespace f4m_14192d5f0 {
extern float DAT_142cbf224;

struct ConstraintData {
    unsigned char pad00[0x68];  // +0x00 .. +0x67
    float m_sentinel;           // +0x68
};

struct RuntimeInfo {
    unsigned int size;     // +0x00
    unsigned int padding;  // +0x04
};

// src: PC_PDB_2019 0x14192d5f0
void hkpBallAndSocketConstraintData_getRuntimeInfo(const ConstraintData* self, bool wantRuntime, RuntimeInfo* infoOut)
{
    if (wantRuntime || DAT_142cbf224 != self->m_sentinel) {
        infoOut->padding = 3;
        infoOut->size = 0x18;
    } else {
        infoOut->size = 0;
        infoOut->padding = 0;
    }
}
}   // namespace f4m_14192d5f0
