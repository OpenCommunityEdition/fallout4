#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x1419b9fc0
// hkbBlenderGenerator::getInternalState   hkbblendergeneratorinternalstate.cpp:21
namespace f4m_1419b9fd0 {
typedef uint64_t code_t(...);


extern uint64_t PTR_PTR_14382a4d0;

void hkbBlenderGenerator_getInternalState(int64_t a1,int64_t a2)
{
  int i1;
  uint16_t *pu2;
  int64_t l3;
  uint64_t u4;
  int64_t l5;
  uint16_t *pu6;
  uint32_t u7;
  int h8 [2];
  
  u7 = *(uint32_t *)(a2 + 0x1c) & 0x3fffffff;
  if ((int)u7 < *(int *)(a1 + 0xb8)) {
    if ((int)*(uint32_t *)(a2 + 0x1c) >= 0) {
      (**(code_t **)(PTR_PTR_14382a4d0 + 0x20)) (&PTR_PTR_14382a4d0,*(uint64_t *)(a2 + 0x10),u7 * 2);
    }
    h8[0] = *(int *)(a1 + 0xb8) * 2;
    u4 = (**(code_t **)(PTR_PTR_14382a4d0 + 0x18))(&PTR_PTR_14382a4d0,h8);
    *(uint64_t *)(a2 + 0x10) = u4;
    *(int *)(a2 + 0x1c) = h8[0] / 2;
  }
  i1 = *(int *)(a1 + 0xb8);
  l5 = (int64_t)i1;
  pu2 = *(uint16_t **)(a2 + 0x10);
  *(int *)(a2 + 0x18) = i1;
  l3 = *(int64_t *)(a1 + 0xb0);
  if (i1 > 0) {
    pu6 = pu2;
    do {
      *pu6 = *(uint16_t *)((l3 - (int64_t)pu2) + (int64_t)pu6);
      l5 = l5 + -1;
      pu6 = pu6 + 1;
    } while (l5 != 0);
  }
  u7 = *(uint32_t *)(a2 + 0x2c) & 0x3fffffff;
  if ((int)u7 < *(int *)(a1 + 200)) {
    if ((int)*(uint32_t *)(a2 + 0x2c) >= 0) {
      (**(code_t **)(PTR_PTR_14382a4d0 + 0x20)) (&PTR_PTR_14382a4d0,*(uint64_t *)(a2 + 0x20),u7 * 2);
    }
    h8[0] = *(int *)(a1 + 200) * 2;
    u4 = (**(code_t **)(PTR_PTR_14382a4d0 + 0x18))(&PTR_PTR_14382a4d0,h8);
    *(uint64_t *)(a2 + 0x20) = u4;
    *(int *)(a2 + 0x2c) = h8[0] / 2;
  }
  i1 = *(int *)(a1 + 200);
  l5 = (int64_t)i1;
  pu2 = *(uint16_t **)(a2 + 0x20);
  *(int *)(a2 + 0x28) = i1;
  l3 = *(int64_t *)(a1 + 0xc0);
  if (i1 > 0) {
    pu6 = pu2;
    do {
      *pu6 = *(uint16_t *)((l3 - (int64_t)pu2) + (int64_t)pu6);
      l5 = l5 + -1;
      pu6 = pu6 + 1;
    } while (l5 != 0);
  }
  *(uint32_t *)(a2 + 0x30) = *(uint32_t *)(a1 + 0xd0);
  *(uint32_t *)(a2 + 0x34) = *(uint32_t *)(a1 + 0xd4);
  *(uint16_t *)(a2 + 0x38) = *(uint16_t *)(a1 + 0xd8);
  *(uint16_t *)(a2 + 0x3a) = *(uint16_t *)(a1 + 0xda);
  *(uint8_t *)(a2 + 0x3c) = *(uint8_t *)(a1 + 0xdc);
  *(uint8_t *)(a2 + 0x3d) = *(uint8_t *)(a1 + 0xdd);
  return;
}
}   // namespace f4m_1419b9fd0

// @f4 0x1419ba160
// hkbBlenderGenerator::setInternalState   hkbblendergeneratorinternalstate.cpp:35
namespace f4m_1419ba170 {
class hkbGenerator : public hkReferencedObject
{
    hkUint8 m_generatorState[0x70];
};

class hkbBlenderGeneratorInternalState : public hkReferencedObject
{
public:
    hkArray<hkInt16> m_sortedChildren;
    hkArray<hkInt16> m_activeChildren;
    hkReal m_endIntervalWeight;
    int m_numActiveChildren;
    hkInt16 m_beginIntervalIndex;
    hkInt16 m_endIntervalIndex;
    hkBool m_initSync;
    hkBool m_doSubtractiveBlend;
};

class hkbBlenderGenerator : public hkbGenerator
{
public:
    virtual void setInternalState(const hkReferencedObject& state);

private:
    hkUint8 m_blenderConfiguration[0x30];
    hkArray<hkInt16> m_sortedChildren;
    hkArray<hkInt16> m_activeChildren;
    hkReal m_endIntervalWeight;
    int m_numActiveChildren;
    hkInt16 m_beginIntervalIndex;
    hkInt16 m_endIntervalIndex;
    hkBool m_initSync;
    hkBool m_doSubtractiveBlend;
};

// src: PDB 1.10.155
void hkbBlenderGenerator::setInternalState(const hkReferencedObject& state)
{
    const hkbBlenderGeneratorInternalState& blenderState = static_cast<const hkbBlenderGeneratorInternalState&>(state);
    m_sortedChildren = blenderState.m_sortedChildren;
    m_activeChildren = blenderState.m_activeChildren;
    m_endIntervalWeight = blenderState.m_endIntervalWeight;
    m_numActiveChildren = blenderState.m_numActiveChildren;
    m_beginIntervalIndex = blenderState.m_beginIntervalIndex;
    m_endIntervalIndex = blenderState.m_endIntervalIndex;
    m_initSync = blenderState.m_initSync;
    m_doSubtractiveBlend = blenderState.m_doSubtractiveBlend;
}
}   // namespace f4m_1419ba170
