#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1417a90e0
// hkPadSpu<hknpSolverVelocity *>::val   hkbasetypes.h:868
namespace f4m_1417a90f0 {
// src: PC_PDB_2019 0x1417a90f0  hkPadSpu<hknpSolverSumVelocity const*>::hkPadSpu_val
struct hkPadSpu
{
    void* ptr;                // 0x00
    void* hkPadSpu_val() const;
};

void* hkPadSpu::hkPadSpu_val() const
{
    return ptr;
}
}   // namespace f4m_1417a90f0

// @f4 0x1417a90f0
// hkPadSpu<hknpSolverSumVelocity const *>::val   hkbasetypes.h:868
namespace f4m_1417a9100 {
// src: PC_PDB_2019 0x1417a9100  hkPadSpu<hknpSolverSumVelocity const*>::hkPadSpu_val_2
struct hkPadSpu
{
    void* ptr;                // 0x00
    void* hkPadSpu_val_2() const;
};

void* hkPadSpu::hkPadSpu_val_2() const
{
    return ptr;
}
}   // namespace f4m_1417a9100
