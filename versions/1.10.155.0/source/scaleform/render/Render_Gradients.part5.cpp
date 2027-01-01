#include "f4_common.h"
#include <math.h>
#include <stdint.h>
#include <windows.h>
#include <string.h>

// @f4 0x142366950
// Scaleform::Render::GradientRamp::GradientRamp   render_gradients.cpp:264
namespace f4m_142366960 {
namespace Scaleform {
namespace Render {

union Color {
  unsigned Raw;
  struct {
    unsigned char Blue, Green, Red, Alpha;
  } Channels;
};

class GradientRecord {
public:
  unsigned char Ratio;
  Color ColorV;
};

class GradientRamp {
  unsigned char Ramp[1024];

public:
  GradientRamp(const GradientRecord *records, unsigned recordCount,
               float gamma);
};

struct RampColor {
  unsigned char red, green, blue, alpha;
};

struct LinearColor {
  unsigned short red, green, blue, alpha;

  static inline unsigned short linear(unsigned char channel, float gamma) {
    return (unsigned short)floorf(powf(channel / 255.0f, gamma) * 65535.0f +
                                  0.5f);
  }
  inline void set(const Color &color, float gamma) {
    unsigned short a = color.Channels.Alpha;
    red = linear(color.Channels.Red, gamma);
    green = linear(color.Channels.Green, gamma);
    blue = linear(color.Channels.Blue, gamma);
    alpha = (a << 8) | a;
  }
  static __forceinline int interpolate(unsigned short low, unsigned short high,
                                       int step, unsigned range,
                                       bool eightBit) {
    const int divisor = int(eightBit ? (range << 8) | range : range);
    return low + (high - low) * step / divisor;
  }
  static inline unsigned char encode(unsigned short channel,
                                     float inverseGamma) {
    return (unsigned char)floorf(
        powf(channel / 65535.0f, inverseGamma) * 255.0f + 0.5f);
  }
};

// src: PC_PDB_2019 0x142366960
GradientRamp::GradientRamp(const GradientRecord *records, unsigned recordCount,
                           float gamma) {
  GradientRecord fakeColor;
  if (!recordCount || !records) {
    fakeColor.Ratio = 0;
    fakeColor.ColorV.Raw = 0xff000000;
    recordCount = 1;
    records = &fakeColor;
  }
  RampColor c;
  c.red = records->ColorV.Channels.Red;
  c.green = records->ColorV.Channels.Green;
  c.blue = records->ColorV.Channels.Blue;
  c.alpha = records->ColorV.Channels.Alpha;
  if (recordCount > 1) {
    float inverseGamma = 1.0f / gamma;
    unsigned start = records->Ratio;
    unsigned end = 0;
    {
      RampColor *dst = reinterpret_cast<RampColor *>(&Ramp[0]);
      for (unsigned n = start; n; --n)
        *dst++ = c;
    }
    for (unsigned record = 1; record < recordCount; ++record) {
      const GradientRecord &from = records[record - 1];
      const GradientRecord &to = records[record];
      end = to.Ratio;
      if (end < start)
        end = start;
      LinearColor c1, c2;
      c1.set(from.ColorV, gamma);
      c2.set(to.ColorV, gamma);
      unsigned span = end - start;
      if (gamma == 1.0f) {
        for (unsigned firstPixel = start; start < end; ++start) {
          c.red = LinearColor::interpolate(
              c1.red, c2.red, int(start - firstPixel + 1), span, true);
          c.green = LinearColor::interpolate(
              c1.green, c2.green, int(start - firstPixel + 1), span, true);
          c.blue = LinearColor::interpolate(
              c1.blue, c2.blue, int(start - firstPixel + 1), span, true);
          c.alpha = LinearColor::interpolate(
              c1.alpha, c2.alpha, int(start - firstPixel + 1), span, true);
          *reinterpret_cast<RampColor *>(&Ramp[start * 4]) = c;
        }
      } else {
        for (unsigned firstPixel = start; start < end; ++start) {
          c.red = LinearColor::encode(
              LinearColor::interpolate(
                  c1.red, c2.red, int(start - firstPixel + 1), span, false),
              inverseGamma);
          c.green = LinearColor::encode(
              LinearColor::interpolate(
                  c1.green, c2.green, int(start - firstPixel + 1), span, false),
              inverseGamma);
          c.blue = LinearColor::encode(
              LinearColor::interpolate(
                  c1.blue, c2.blue, int(start - firstPixel + 1), span, false),
              inverseGamma);
          c.alpha = LinearColor::interpolate(
              c1.alpha, c2.alpha, int(start - firstPixel + 1), span, true);
          *reinterpret_cast<RampColor *>(&Ramp[start * 4]) = c;
        }
      }
      c.red = c2.red >> 8;
      c.green = c2.green >> 8;
      c.blue = c2.blue >> 8;
      c.alpha = c2.alpha >> 8;
    }
    if (end < 256) {
      RampColor *dst = reinterpret_cast<RampColor *>(&Ramp[end * 4]);
      for (; end < 256; ++end)
        *dst++ = c;
    }
  } else {
    RampColor *dst = reinterpret_cast<RampColor *>(&Ramp[0]);
    for (unsigned n = 256; n; --n)
      *dst++ = c;
  }
}
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142366960

// @f4 0x142366fb0
// Scaleform::Render::GradientImage::~GradientImage   render_gradients.cpp:430
namespace f4m_142366fc0 {
struct Object;

struct Object
{
	char* p0;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
};

extern char DAT_142f00340[];
void Render_PrimitiveFillManager_removeGradient(unsigned __int64, Object*);
void Scaleform_RefCountImpl_Release(unsigned __int64);
void Render_Image_dtor(Object*);

void Render_GradientImage_dtor(Object* apThis)
{
	apThis->p0 = DAT_142f00340;
	unsigned __int64 v0 = apThis->u28;
	if (v0)
	{
	Render_PrimitiveFillManager_removeGradient(v0, apThis);
	}
	unsigned __int64 v1 = apThis->u30;
	if (v1)
	{
	Scaleform_RefCountImpl_Release(v1);
	}
	Render_Image_dtor(apThis);
}
}   // namespace f4m_142366fc0

// @f4 0x142367020
// Scaleform::Render::GradientData::operator==   render_gradients.cpp:112
namespace f4m_142367030 {
struct FilterStage
{
    uint8_t operation;
    uint32_t operand;

    bool Equals(const FilterStage& other) const
    {
        return operation == other.operation && operand == other.operand;
    }
};

struct FilterDescription
{
    void* vtable;
    uint32_t referenceCount;
    uint32_t filterType;
    uint8_t mode;
    uint8_t quality;
    uint16_t stageCount;
    const FilterStage* stages;
    float strength;
};

bool Render_GradientData_op_equals(const FilterDescription* filter, const FilterDescription* other)
{
    const uint16_t count = filter->stageCount;
    if (count != other->stageCount || filter->quality != other->quality ||
        filter->strength != other->strength || filter->mode != other->mode)
    {
        return false;
    }

    for (uint32_t index = 0; index < count; ++index)
    {
        if (!filter->stages[index].Equals(other->stages[index]))
        {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_142367030

// @f4 0x1423670c0
// Scaleform::Render::GradientRecord::operator!=   render_gradients.h:55
namespace f4m_1423670d0 {
struct ActionKey {
    bool operator==(const ActionKey& other) const { return type == other.type && id == other.id; }
    bool operator!=(const ActionKey& other) const;

    uint8_t type;
    uint32_t id;
};

bool ActionKey::operator!=(const ActionKey& other) const {
    return !(*this == other);
}
}   // namespace f4m_1423670d0

// @f4 0x1423671c0
// Scaleform::Render::GradientImage::`scalar deleting destructor'
namespace f4m_1423671d0 {
struct Object;
class Type_146577eb0;

struct Object
{
	char* p0;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
};

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(Object*);
};

extern char DAT_142f00340[];
extern Type_146577eb0* Scaleform_Memory_pGlobalHeap;
void Render_PrimitiveFillManager_removeGradient(unsigned __int64, Object*);
void Scaleform_RefCountImpl_Release(unsigned __int64);
void Render_Image_dtor(Object*);

Object* Render_GradientImage_scalar_deleting_destructor(Object* apThis, unsigned int auiArg1)
{
	apThis->p0 = DAT_142f00340;
	unsigned __int64 v0 = apThis->u28;
	if (v0)
	{
	Render_PrimitiveFillManager_removeGradient(v0, apThis);
	}
	unsigned __int64 v1 = apThis->u30;
	if (v1)
	{
	Scaleform_RefCountImpl_Release(v1);
	}
	Render_Image_dtor(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	Scaleform_Memory_pGlobalHeap->V12(apThis);
	}
	return apThis;
}
}   // namespace f4m_1423671d0

// @f4 0x142367730
// Scaleform::Render::FocalRadialGradient::Calculate   render_gradients.cpp:393
namespace f4m_142367740 {
// src: PC_PDB_2019 0x142367740
namespace Scaleform
{
namespace Render
{

struct FocalRadialGradient
{
    float Radius;
    float FocusX;
    float FocusY;
    float Radius2;
    float Multiplier;

    float Calculate(float x, float y) const;
};

float FocalRadialGradient::Calculate(float x, float y) const
{
    float dx = x - FocusX;
    float dy = y - FocusY;
    float cross = FocusY * dx - FocusX * dy;
    float disc = Radius2 * (dx * dx + dy * dy) - cross * cross;
    return Multiplier * (sqrtf(fabs(disc)) + (FocusY * dy + FocusX * dx));
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142367740

// @f4 0x142367db0
// Scaleform::Render::GradientRamp::GetRampBytes   render_gradients.cpp:209
namespace f4m_142367dc0 {
void* Render_GradientRamp_GetRampBytes(void* value)
{
    return value;
}
}   // namespace f4m_142367dc0

// @f4 0x142367eb0
// Scaleform::Render::FocalRadialGradient::Init   render_gradients.cpp:365
namespace f4m_142367ec0 {
namespace Scaleform {
namespace Render {

class FocalRadialGradient {
public:
    float Radius;
    float FocusX;
    float FocusY;
    float Radius2;
    float Multiplier;

    void Init(float r, float fx, float fy);
};

// src: PC_PDB_2019 0x142367ec0
void FocalRadialGradient::Init(float r, float fx, float fy) {
    Radius = r;
    FocusX = fx;
    FocusY = fy;
    Radius2 = r * r;

    float d = Radius2 - (FocusX * FocusX + FocusY * FocusY);
    if (d == 0.0f) {
        if (FocusX != 0.0f) {
            if (FocusX < 0.0f) {
                FocusX += 1.0f;
            } else {
                FocusX -= 1.0f;
            }
        }
        if (FocusY != 0.0f) {
            if (FocusY < 0.0f) {
                FocusY += 1.0f;
            } else {
                FocusY -= 1.0f;
            }
        }
        d = Radius2 - (FocusX * FocusX + FocusY * FocusY);
    }
    Multiplier = Radius / d;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142367ec0

// @f4 0x142367f80
// Scaleform::Render::GradientRecord::LerpTo   render_gradients.h:41
namespace f4m_142367f90 {
namespace Scaleform {

typedef unsigned char UByte;
typedef unsigned int UInt32;

namespace Alg {
template <class T>
inline T Lerp(T a, T b, T f) { return (b - a) * f + a; }
}  // namespace Alg

namespace Render {

class Color {
public:
    Color() {}
    Color(const Color& c) : Raw(c.Raw) {}

    static Color Blend(Color c1, Color c2, float f);

    UInt32 Raw;
};

class GradientRecord {
public:
    GradientRecord() {}
    GradientRecord(UByte ratio, Color c) : Ratio(ratio), ColorV(c) {}

    GradientRecord LerpTo(const GradientRecord& r2, float ratio) const;

    UByte Ratio;
    Color ColorV;
};

// src: PC_PDB_2019 0x142367f90
GradientRecord GradientRecord::LerpTo(const GradientRecord& r2, float ratio) const {
    return GradientRecord((UByte)Alg::Lerp<float>(Ratio, r2.Ratio, ratio), Color::Blend(ColorV, r2.ColorV, ratio));
}

}  // namespace Render
}  // namespace Scaleform
}   // namespace f4m_142367f90

// @f4 0x142367ff0
// Scaleform::Render::LineToMatrix2D   render_gradients.cpp:562
namespace f4m_142368000 {
namespace Scaleform {
namespace Render {

template <typename T>
class Matrix2x4Data {
public:
    T M[2][4];
};

template <typename T>
class Matrix2x4 : public Matrix2x4Data<T> {
public:
    Matrix2x4() {
        this->M[0][0] = 1.0f;
        this->M[0][1] = 0.0f;
        this->M[0][2] = 0.0f;
        this->M[0][3] = 0.0f;
        this->M[1][0] = 0.0f;
        this->M[1][1] = 1.0f;
        this->M[1][2] = 0.0f;
        this->M[1][3] = 0.0f;
    }

    Matrix2x4<T>& SetParlToParl(const T* src, const T* dst);
};

// src: PC_PDB_2019 0x142368000
Matrix2x4<float> LineToMatrix2D(float x1, float y1, float x2, float y2) {
    Matrix2x4<float> m;
    float dx = (x2 - x1) * 0.5f;
    float dy = (y2 - y1) * 0.5f;
    float parl[6];
    parl[0] = x1 - dy;
    parl[1] = y1 + dx;
    parl[2] = x1 + dy;
    parl[3] = y1 - dx;
    parl[4] = x2 + dy;
    parl[5] = y2 - dx;
    float dst[6] = { 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f };
    m.SetParlToParl(parl, dst);
    return m;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142368000

// @f4 0x1423680e0
// Scaleform::Render::ParlToMatrix2D   render_gradients.cpp:576
namespace f4m_1423680f0 {
struct Localm38;
struct Object;

struct Localm38
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
	float f18;
	float f1c;
	float f20;
	float f24;
	float f28;
	float f2c;
};

#pragma pack(push, 1)
struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned __int64 u14;
	unsigned int u1c;
};
#pragma pack(pop)

void Render_Matrix2x4_SetParlToParl(float, void*, void*);

Object* Scaleform_Render_ParlToMatrix2D(Object* apThis, float afArg1, float afArg2, float afArg3, float afArg4, float afArg5, float afArg6)
{
	Localm38 kLocalm38;
	kLocalm38.f18 = afArg1;
	kLocalm38.f24 = afArg4;
	apThis->u0 = 0x3f800000;
	apThis->u8 = 0;
	apThis->u10 = 0;
	kLocalm38.f2c = afArg6;
	kLocalm38.f1c = afArg2;
	kLocalm38.f20 = afArg3;
	apThis->u14 = 0x3f800000;
	apThis->u1c = 0;
	kLocalm38.u0 = 0;
	kLocalm38.f28 = afArg5;
	kLocalm38.u8 = 0x3f800000;
	kLocalm38.u10 = 0x3f800000;
	kLocalm38.u14 = 0x3f800000;
	Render_Matrix2x4_SetParlToParl(afArg6, &kLocalm38.f18, &kLocalm38);
	return apThis;
}
}   // namespace f4m_1423680f0

// @f4 0x1423682c0
// Scaleform::Render::GradientData::SetRecordCount   render_gradients.cpp:53
namespace f4m_1423682d0 {
class MemoryRouter
{
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void* Alloc(unsigned __int64 size, const int* pAlignment);
    virtual void V11();
    virtual void Free(void* p);
    virtual void V13();
    virtual void* AllocAutoHeap(const void* p, unsigned __int64 size, const int* pAlignment);
};

extern MemoryRouter* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
template <class T, int StatType>
class RefCountBase
{
public:
    virtual ~RefCountBase();

    volatile int RefCount;
    int pad0C;
};

namespace Render
{

struct GradientRecord
{
    uint8_t Byte0;
    uint8_t pad1[3];
    uint32_t Dword4;
};

class GradientData : public RefCountBase<GradientData, 257>
{
public:
    bool LinearRGB;               // 10
    uint8_t Type;                 // 11
    uint16_t RecordCount;         // 12
    uint32_t pad14;               // 14
    GradientRecord* pRecords;     // 18
    float FocalRatio;             // 20
    uint32_t pad24;               // 24
    const GradientData* pMorphTo; // 28

    bool SetRecordCount(unsigned short count, bool tmpHeap);
};

// src: PC_PDB_2019 0x1423682d0
bool GradientData::SetRecordCount(unsigned short count, bool tmpHeap)
{
    if (count == RecordCount)
        return true;

    GradientRecord* pNewRecords;
    if (tmpHeap)
    {
        pNewRecords = (GradientRecord*)Scaleform_Memory_pGlobalHeap->Alloc((unsigned __int64)count << 3, 0);
    }
    else
    {
        pNewRecords = (GradientRecord*)Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, (unsigned __int64)count << 3, 0);
    }

    if (!pNewRecords)
        return false;

    if (pRecords)
    {
        unsigned short oldCount = RecordCount;
        unsigned short copyCount = (count < oldCount) ? count : oldCount;
        unsigned int copyCount32 = copyCount;
        if (copyCount32)
        {
            GradientRecord* pDst = pNewRecords;
            __int64 negBase = -(__int64)pNewRecords;
            unsigned __int64 n = copyCount32;
            do
            {
                GradientRecord* pSrc = (GradientRecord*)((__int64)pRecords + (__int64)pDst + negBase);
                pDst->Byte0 = pSrc->Byte0;
                pDst->Dword4 = pSrc->Dword4;
                ++pDst;
            }
            while (--n);
        }

        Scaleform_Memory_pGlobalHeap->Free(pRecords);
    }

    pRecords = pNewRecords;
    RecordCount = count;
    return true;
}

}  // namespace Render
}  // namespace Scaleform
}   // namespace f4m_1423682d0

// @f4 0x1423683c0
// Scaleform::Render::GradientRamp::applyGammaDir   render_gradients.cpp:221
namespace f4m_1423683d0 {
extern "C" float powf_f(float base, float exponent);
extern "C" float floorf_f(float value);

static inline int64_t convertChannel_1423683d0(uint8_t value, float gamma)
{
    float normalized = (float)value / 255.0f;
    float corrected = powf_f(normalized, gamma) * 65535.0f + 0.5f;
    return (int64_t)floorf_f(corrected);
}

uint16_t* Render_GradientRamp_applyGammaDir(uint16_t* dst, const uint8_t* src, float gamma)
{
    uint8_t first = src[2];
    uint16_t alpha = src[3];
    dst[0] = (uint16_t)convertChannel_1423683d0(first, gamma);
    dst[1] = (uint16_t)convertChannel_1423683d0(src[1], gamma);
    dst[2] = (uint16_t)convertChannel_1423683d0(src[0], gamma);
    dst[3] = (alpha << 8) | alpha;
    return dst;
}
}   // namespace f4m_1423683d0

// @f4 0x142368540
// Scaleform::Render::GradientRamp::blendColors   render_gradients.cpp:250
namespace f4m_142368550 {
void Render_GradientRamp_blendColors(char *argument1,uint16_t *argument2,uint16_t *argument3,int argument4,uint32_t argument5)



{

  argument5 = argument5 | argument5 << 8;

  *argument1 = (char)((int)(((uint32_t)*argument3 - (uint32_t)*argument2) * argument4) / (int)argument5) +

             (char)*argument2;

  argument1[1] = (char)((int)(((uint32_t)argument3[1] - (uint32_t)argument2[1]) * argument4) / (int)argument5) +

               (char)argument2[1];

  argument1[2] = (char)((int)(((uint32_t)argument3[2] - (uint32_t)argument2[2]) * argument4) / (int)argument5) +

               (char)argument2[2];

  argument1[3] = (char)((int)(((uint32_t)argument3[3] - (uint32_t)argument2[3]) * argument4) / (int)argument5) +

               (char)argument2[3];

  return;

}
}   // namespace f4m_142368550

// @f4 0x142b317b0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:61
namespace f4m_142b317c0 {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Render_Matrix3x4_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix142b317c0()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.rows[0][0] = 1.0f;
    Render_Matrix3x4_Identity.rows[1][1] = 1.0f;
    Render_Matrix3x4_Identity.rows[2][2] = 1.0f;
}
}   // namespace f4m_142b317c0
