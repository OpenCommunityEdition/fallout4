#include "f4_common.h"
#include <cstdint>

// @f4 0x141e09b80
// finishLoadedObjecthknpVehicleLinearCastWheelCollide   hknpvehiclelinearcastwheelcollidereflection.cpp:124
namespace f4m_141e09b90 {
extern uint8_t DAT_142e957c8[];
extern uint8_t DAT_142e95828[];

void finishLoadedObjecthknpVehicleLinearCastWheelCollide_f(uint64_t *argument1,int argument2)
{
  if (argument1 != (uint64_t *)0x0) {
    *argument1 = reinterpret_cast<uint64_t>(DAT_142e957c8);
    if (argument2 != 0) {
      *(uint8_t *)((int64_t)argument1 + 0x11) = 0;
    }
    *argument1 = reinterpret_cast<uint64_t>(DAT_142e95828);
    if (argument2 != 0) {
      *(uint8_t *)((int64_t)argument1 + 0x11) = 2;
    }
  }
  return;
}
}   // namespace f4m_141e09b90

// @f4 0x141e09c20
// hknpVehicleLinearCastWheelCollide::hknpVehicleLinearCastWheelCollide   hknpvehiclelinearcastwheelcollide.h:51
namespace f4m_141e09c30 {
extern uint8_t DAT_142e957c8[];
extern uint8_t DAT_142e95828[];

uint64_t * hknpVehicleLinearCastWheelCollide_ctor(uint64_t *argument1,int argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142e957c8);
  if (argument2 != 0) {
    *(uint8_t *)((int64_t)argument1 + 0x11) = 0;
  }
  *argument1 = reinterpret_cast<uint64_t>(DAT_142e95828);
  if (argument2 != 0) {
    *(uint8_t *)((int64_t)argument1 + 0x11) = 2;
  }
  return argument1;
}
}   // namespace f4m_141e09c30

// @f4 0x141e09c50
// hknpVehicleWheelCollide::hknpVehicleWheelCollide   hknpvehiclewheelcollide.h:75
namespace f4m_141e09c60 {
extern uint8_t DAT_142e957c8[];

uint64_t * hknpVehicleWheelCollide_ctor(uint64_t *argument1,int argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142e957c8);
  if (argument2 != 0) {
    *(uint8_t *)((int64_t)argument1 + 0x11) = 0;
  }
  return argument1;
}
}   // namespace f4m_141e09c60
