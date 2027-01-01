#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141e09f70
// finishLoadedObjecthknpVehicleRayCastWheelCollide   hknpvehicleraycastwheelcollidereflection.cpp:63
namespace f4m_141e09f80 {
extern uint8_t DAT_142e957c8[];
extern uint8_t DAT_142e95958[];

void finishLoadedObjecthknpVehicleRayCastWheelCollide_f(uint64_t *argument1,int argument2)
{
  if (argument1 != (uint64_t *)0x0) {
    *argument1 = reinterpret_cast<uint64_t>(DAT_142e957c8);
    if (argument2 != 0) {
      *(uint8_t *)((int64_t)argument1 + 0x11) = 0;
    }
    *argument1 = reinterpret_cast<uint64_t>(DAT_142e95958);
    if (argument2 != 0) {
      *(uint8_t *)((int64_t)argument1 + 0x11) = 1;
    }
  }
  return;
}
}   // namespace f4m_141e09f80

// @f4 0x141e09fd0
// hknpVehicleRayCastWheelCollide::hknpVehicleRayCastWheelCollide   hknpvehicleraycastwheelcollide.h:38
namespace f4m_141e09fe0 {
extern uint8_t DAT_142e957c8[];
extern uint8_t DAT_142e95958[];

uint64_t * hknpVehicleRayCastWheelCollide_ctor(uint64_t *argument1,int argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142e957c8);
  if (argument2 != 0) {
    *(uint8_t *)((int64_t)argument1 + 0x11) = 0;
  }
  *argument1 = reinterpret_cast<uint64_t>(DAT_142e95958);
  if (argument2 != 0) {
    *(uint8_t *)((int64_t)argument1 + 0x11) = 1;
  }
  return argument1;
}
}   // namespace f4m_141e09fe0
