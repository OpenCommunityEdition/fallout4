#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSTEventSink.h"
#include "Scaleform_GFx_Value.h"
#include <memory>
#include "MemoryManager.h"
#include <string.h>
#include <stdarg.h>
#include <stdio.h>
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140a22d30
// HUDComponentBase::SetWidgetDisplayEnabled   hudcomponentbase.cpp:148
namespace f4m_140a22d40 {
void HUDComponentBase_SetWidgetDisplayEnabled(int64_t argument1,char argument2)
{
  if (argument2 != '\0') {
    *(uint8_t *)(argument1 + 0xc0) = 0;
    *(uint8_t *)(argument1 + 0xf1) = 1;
    return;
  }
  *(uint8_t *)(argument1 + 0xc0) = 0;
  *(uint8_t *)(argument1 + 0xf1) = 0;
  return;
}
}   // namespace f4m_140a22d40

// @f4 0x142a78e50
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a78e60 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a78e60()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a78e60
