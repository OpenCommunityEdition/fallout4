#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x142142310
// Scaleform::Render::Renderer2D::SetToleranceParams   renderer2d.cpp:62
namespace f4m_142142320 {
void Render_Renderer2D_SetToleranceParams(int64_t argument1,uint32_t *argument2)
{
  int64_t value1;

  value1 = *(int64_t *)(argument1 + 0x10);
  *(uint32_t *)(value1 + 0xcd8) = *argument2;
  *(uint32_t *)(value1 + 0xcdc) = argument2[1];
  *(uint32_t *)(value1 + 0xce0) = argument2[2];
  *(uint32_t *)(value1 + 0xce4) = argument2[3];
  *(uint32_t *)(value1 + 0xce8) = argument2[4];
  *(uint32_t *)(value1 + 0xcec) = argument2[5];
  *(uint32_t *)(value1 + 0xcf0) = argument2[6];
  *(uint32_t *)(value1 + 0xcf4) = argument2[7];
  *(uint32_t *)(value1 + 0xcf8) = argument2[8];
  *(uint32_t *)(value1 + 0xcfc) = argument2[9];
  *(uint32_t *)(value1 + 0xd00) = argument2[10];
  *(uint32_t *)(value1 + 0xd04) = argument2[0xb];
  *(uint32_t *)(value1 + 0xd08) = argument2[0xc];
  *(uint32_t *)(value1 + 0xd0c) = argument2[0xd];
  *(uint32_t *)(value1 + 0xd10) = argument2[0xe];
  *(uint32_t *)(value1 + 0xd14) = argument2[0xf];
  *(uint32_t *)(value1 + 0xd18) = argument2[0x10];
  *(uint32_t *)(value1 + 0xd1c) = argument2[0x11];
  return;
}
}   // namespace f4m_142142320

// @f4 0x142b16060
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:61
namespace f4m_142b16070 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Render_Matrix3x4_Identity;

// Sets the global matrix to identity.
void init_Identity()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.entry[0][0] = 1.0f;
    Render_Matrix3x4_Identity.entry[1][1] = 1.0f;
    Render_Matrix3x4_Identity.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b16070
