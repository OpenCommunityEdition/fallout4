#include "f4_common.h"
#include "hknpSolverInfo.h"
#include "hkPlanarPrelude.h"
#include <type_traits>

// @f4 0x14177f8c0
// hknpSurfaceVelocityModifier::hknpSurfaceVelocityModifier   hknpsurfacevelocitymodifier.cpp:67
namespace f4m_14177f8d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dc5928[];

Object* hknpSurfaceVelocityModifier_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142dc5928;
    return apArg1;
}
}   // namespace f4m_14177f8d0

// @f4 0x14177f8e0
// hknpSurfaceVelocityModifier::postContactJacobianSetup   hknpsurfacevelocitymodifier.cpp:113
namespace f4m_14177f8f0 {
extern void computeSurfaceVelocity(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void hknpContactJacobianUtil_setSurfaceVelocity(uint32_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hknpSurfaceVelocityModifier_postContactJacobianSetup(uint64_t argument1,int64_t argument2,uint64_t argument3,uint64_t argument4, uint64_t argument5,uint64_t argument6,uint64_t argument7,uint64_t argument8)
{
  uint8_t buffer28 [16];
  uint8_t buffer18 [16];

  computeSurfaceVelocity((uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument4), (uint64_t)(argument5), (uint64_t)(argument7), (uint64_t)(buffer18), (uint64_t)(buffer28));
  hknpContactJacobianUtil_setSurfaceVelocity((uint32_t)(*(uint32_t *)(argument2 + 0x40)), (uint64_t)(argument8), (uint64_t)(argument3), (uint64_t)(buffer18), (uint64_t)(buffer28));
  return;
}
}   // namespace f4m_14177f8f0

// @f4 0x14177f960
// hknpSurfaceVelocityModifier::postContactJacobianReused   hknpsurfacevelocitymodifier.cpp:125
namespace f4m_14177f970 {
extern void hknpStreamContactJacobianUtil_setSurfaceVelocity(uint64_t, uint64_t, uint64_t, uint64_t);
extern void hknpStreamContactJacobianUtil_calculateContactPointsPosition(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void computeSurfaceVelocity(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hknpSurfaceVelocityModifier_postContactJacobianReused(uint64_t argument1,uint64_t argument2,uint64_t argument3,int64_t argument4, int64_t argument5,uint64_t argument6,uint64_t argument7)
{
  uint8_t buffer128 [16];
  uint8_t buffer118 [16];
  uint8_t buffer108 [256];

  hknpStreamContactJacobianUtil_calculateContactPointsPosition((uint64_t)(argument3), (uint64_t)(argument7), (uint64_t)(*(uint64_t *)(argument4 + 0x10)), (uint64_t)(*(uint64_t *)(argument5 + 0x10)), (uint64_t)(buffer108));
  computeSurfaceVelocity((uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument4), (uint64_t)(argument5), (uint64_t)(buffer108), (uint64_t)(buffer128), (uint64_t)(buffer118));
  hknpStreamContactJacobianUtil_setSurfaceVelocity((uint64_t)(argument3), (uint64_t)(argument7), (uint64_t)(buffer128), (uint64_t)(buffer118));
  return;
}
}   // namespace f4m_14177f970
