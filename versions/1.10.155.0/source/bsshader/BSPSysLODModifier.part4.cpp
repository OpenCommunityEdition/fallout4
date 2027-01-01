#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <d3d11.h>
#include <type_traits>

// @f4 0x1428c8110
// NiParticleSystem::SetLODEmitScale   niparticlesystem.h:100
namespace f4m_1428c8120 {
// A float kept in a one-member struct.
struct FUN_1428c8120_Value
{
    float value;
};

// Reasoned: sets the value at 0x188, keeping the old one at 0x18c.
struct FUN_1428c8120_Object
{
    void NiParticleSystem_SetLODEmitScale(float value);

    uint8_t unk000[0x188];
    FUN_1428c8120_Value current;  // 0x188
    FUN_1428c8120_Value previous; // 0x18c
};

void FUN_1428c8120_Object::NiParticleSystem_SetLODEmitScale(float value)
{
    FUN_1428c8120_Value old = current;
    current.value = value;
    previous = old;
}
}   // namespace f4m_1428c8120

// @f4 0x1428c8130
// NiParticleSystem::SetLODSizeScale   niparticlesystem.h:106
namespace f4m_1428c8140 {
void NiParticleSystem_SetLODSizeScale(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x190) = value;
}
}   // namespace f4m_1428c8140
