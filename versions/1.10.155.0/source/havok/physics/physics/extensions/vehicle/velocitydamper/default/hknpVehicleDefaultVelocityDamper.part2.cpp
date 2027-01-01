#include "f4_common.h"
#include "hknpSolverInfo.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141f96f10
// hknpVehicleDefaultVelocityDamper::hknpVehicleDefaultVelocityDamper   hknpvehicledefaultvelocitydamper.cpp:14
namespace f4m_141f96f20 {
// src: PC_PDB_2019 0x141f96f20 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hknpVehicleVelocityDamper
{
public:
    hknpVehicleVelocityDamper() : unk08((uint32_t)0xffff0001) {}
    virtual ~hknpVehicleVelocityDamper();

    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

class hknpVehicleDefaultVelocityDamper : public hknpVehicleVelocityDamper
{
public:
    hknpVehicleDefaultVelocityDamper();

    float m_normalSpinDamping;   // 10
    float m_collisionSpinDamping;   // 14
    float m_collisionThreshold;   // 18
};

hknpVehicleDefaultVelocityDamper::hknpVehicleDefaultVelocityDamper()
    : m_normalSpinDamping(0.0f), m_collisionSpinDamping(0.0f), m_collisionThreshold(1.0f)
{
}
}   // namespace f4m_141f96f20

// @f4 0x141f96f40
// hknpVehicleDefaultVelocityDamper::applyVelocityDamping   hknpvehicledefaultvelocitydamper.cpp:22
namespace f4m_141f96f50 {
// Empty stub: returns immediately without touching any state.
void hknpVehicleDefaultVelocityDamper_applyVelocityDamping() {
}
}   // namespace f4m_141f96f50

// @f4 0x141f96f50
// hknpVehicleVelocityDamper::hknpVehicleVelocityDamper   hknpvehiclevelocitydamper.h:32
namespace f4m_141f96f60 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142e94a78[];

Object* hknpVehicleVelocityDamper_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e94a78;
    return apArg1;
}
}   // namespace f4m_141f96f60
