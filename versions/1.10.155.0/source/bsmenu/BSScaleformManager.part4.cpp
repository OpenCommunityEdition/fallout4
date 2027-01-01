#include "f4_common.h"
#include "Setting.h"
#include <math.h>
#include <cmath>

// @f4 0x142111200
// BSScaleformManager::InitMovieViewport   bsscaleformmanager.cpp:441
namespace f4m_142111210 {
namespace Scaleform {
template <class T> struct Rect {
  T Left, Top, Right, Bottom;
};
namespace GFx {
struct Viewport {
  int BufferWidth, BufferHeight;
  int Left, Top, Width, Height;
  int ScissorLeft, ScissorTop, ScissorWidth, ScissorHeight;
  unsigned Flags;
  float Scale, AspectRatio;
  Viewport(int bw, int bh, int left, int top, int w, int h)
      : BufferWidth(bw), BufferHeight(bh), Left(left), Top(top), Width(w),
        Height(h) {
    // Q14: assignment order chosen to match the game's store order
    Flags = 0;
    ScissorHeight = 0;
    ScissorWidth = 0;
    ScissorTop = 0;
    ScissorLeft = 0;
    AspectRatio = 1.0f;
    Scale = 1.0f;
  }
};
class Movie {
public:
  virtual void Slot00();
  virtual void Slot01();
  virtual void Slot02();
  virtual void Slot03();
  virtual void Slot04();
  virtual void Slot05();
  virtual void Slot06();
  virtual void Slot07();
  virtual void Slot08();
  virtual void Slot09();
  virtual void Slot10();
  virtual void Slot11();
  virtual void SetViewport(const Viewport &viewDesc);
  virtual void Slot13();
  virtual void Slot14();
  virtual void Slot15();
  virtual void Slot16();
  virtual void Slot17();
  virtual void Slot18();
  virtual void Slot19();
  virtual void SetSafeRect(const Rect<float> &rect);
};
} // namespace GFx
} // namespace Scaleform

struct NiRect {
  float left, right, top, bottom;
};

extern unsigned DAT_146541f68, DAT_146541f6c;
extern unsigned char DAT_146541f91;
extern NiRect BSShaderManager_kFramebufferViewport;
extern SettingT<INISettingCollection> DAT_143866bd8, DAT_143866bf0, DAT_143866c08,
    DAT_143866c20, DAT_143866c38, DAT_143866c50;

static const float fTolerance = 0.0001f;
static __forceinline float SafeZone(float fAspect,
                                    const SettingT<INISettingCollection> &narrow,
                                    const SettingT<INISettingCollection> &wide,
                                    const SettingT<INISettingCollection> &ratio16x10) {
  if (fAspect > 1.3333334f) {
    if (fTolerance >= fabsf(1.6f - fAspect))
      return ratio16x10.uValue.f;
    return wide.uValue.f;
  }
  return narrow.uValue.f;
}

class BSScaleformManager {
public:
  void InitMovieViewport(Scaleform::GFx::Movie &arMovie, float afDynamicWidthRatio,
                         float afDynamicHeightRatio);
};

// src: PC_PDB_2019 0x142111210
void BSScaleformManager::InitMovieViewport(Scaleform::GFx::Movie &arMovie,
                                           float afDynamicWidthRatio,
                                           float afDynamicHeightRatio) {
  unsigned uiHeight = DAT_146541f6c;
  float fWidth = (float)DAT_146541f68;
  int iWidth = (int)(fWidth * afDynamicWidthRatio);
  float fHeight = (float)uiHeight;
  int iHeight = (int)(fHeight * afDynamicHeightRatio);
  unsigned uiTop = 0;
  if (DAT_146541f91) {
    iHeight = (int)((BSShaderManager_kFramebufferViewport.top - BSShaderManager_kFramebufferViewport.bottom) * (float)iHeight);
    uiTop = (uiHeight - iHeight) >> 1;
  }
  float fRight = (float)iWidth;
  float fBottom = (float)iHeight;
  float fAspect = fWidth / fHeight;
  float fLeft = SafeZone(fAspect, DAT_143866bd8, DAT_143866c08, DAT_143866c38);
  float fTop = SafeZone(fAspect, DAT_143866bf0, DAT_143866c20, DAT_143866c50);
  Scaleform::Rect<float> safeRect = {fLeft, fTop, fRight - fLeft,
                                     fBottom - fTop};
  arMovie.SetSafeRect(safeRect);
  Scaleform::GFx::Viewport viewDesc(iWidth, iHeight, 0, uiTop, iWidth, iHeight);
  arMovie.SetViewport(viewDesc);
}
}   // namespace f4m_142111210

// @f4 0x142113470
// Scaleform::Render::Matrix2x4<float>::GetXScale   render_matrix2x4.h:984
namespace f4m_142113480 {
// Reasoned: the length of the (x, z) part of a vector (x at 0x00, z at 0x10).
struct FUN_142113480_Vector
{
    float Render_Matrix2x4_GetXScale() const;

    float x;        // 0x00
    float unk04[3];
    float z;        // 0x10
};

float FUN_142113480_Vector::Render_Matrix2x4_GetXScale() const
{
    return sqrtf(x * x + z * z);
}
}   // namespace f4m_142113480

// @f4 0x142113490
// Scaleform::Render::Matrix2x4<float>::GetYScale   render_matrix2x4.h:990
namespace f4m_1421134a0 {
struct FUN_1421134a0_Struct {
    float val0;
    float val1;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    float val2;
};

float Render_Matrix2x4_GetYScale(FUN_1421134a0_Struct* self)
{
    float a = self->val1 * self->val1;
    float b = self->val2 * self->val2;
    return sqrtf(a + b);
}
}   // namespace f4m_1421134a0

// @f4 0x142b154e0
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142b154f0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float ISQRT_ADDITIVE_CONSTANT_f;

void init_ISQRT_ADDITIVE_CONSTANT()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_f = result;
}
}   // namespace f4m_142b154f0

// @f4 0x142b15500
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142b15510 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float ISQRT_FACTOR_f;

void init_ISQRT_FACTOR()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_f = result;
}
}   // namespace f4m_142b15510
