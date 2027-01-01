#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <math.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include <stddef.h>

// @f4 0x141ba8b10
// NiQuaternion::operator+   niquaternion.cpp:36
namespace f4m_141ba8b20 {
struct Vector4
{
    float x;
    float y;
    float z;
    float w;

    Vector4 NiQuaternion_op_plus(const Vector4& right) const;
};

Vector4 Vector4::NiQuaternion_op_plus(const Vector4& right) const
{
    Vector4 sum = {
        right.x + x,
        right.y + y,
        right.z + z,
        right.w + w
    };
    return sum;
}
}   // namespace f4m_141ba8b20

// @f4 0x141ba8b60
// NiQuaternion::operator-   niquaternion.cpp:42
namespace f4m_141ba8b70 {
struct Float4_141ba8b70 { float x, y, z, w; Float4_141ba8b70(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {} Float4_141ba8b70 operator-(const Float4_141ba8b70& o) const; };
Float4_141ba8b70 Float4_141ba8b70::operator-(const Float4_141ba8b70& o) const { return Float4_141ba8b70(x - o.x, y - o.y, z - o.z, w - o.w); }
}   // namespace f4m_141ba8b70

// @f4 0x141ba9650
// NiQuaternion::Snap   niquaternion.cpp:174
namespace f4m_141ba9660 {
extern const float DAT_142e14260;
extern const float DAT_142c48f30;

struct Quaternion
{
    float real;
    float i;
    float j;
    float k;

    void NiQuaternion_Snap();
};

inline void ClearSmallComponent(float& component, __m128 mask, __m128 threshold, __m128 zero)
{
    const __m128 value = _mm_load_ss(&component);
    if (!_mm_comigt_ss(_mm_and_ps(value, mask), threshold) && _mm_ucomineq_ss(value, zero))
        component = 0.0f;
}

void Quaternion::NiQuaternion_Snap()
{
    const __m128 mask = _mm_load_ss(&DAT_142c48f30);
    const __m128 threshold = _mm_load_ss(&DAT_142e14260);
    const __m128 zero = _mm_setzero_ps();
    ClearSmallComponent(i, mask, threshold, zero);
    ClearSmallComponent(j, mask, threshold, zero);
    ClearSmallComponent(k, mask, threshold, zero);
    ClearSmallComponent(real, mask, threshold, zero);
}
}   // namespace f4m_141ba9660

// @f4 0x141ba96d0
// NiQuaternion::LoadBinary   niquaternion.cpp:202
namespace f4m_141ba96e0 {
class Stream_141ba96e0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual uint64_t Read(void* destination, uint32_t size);

    uint64_t position;
};

struct Loader_141ba96e0 {
    uint8_t unk00[0x398];
    Stream_141ba96e0* stream;
};

struct Values_141ba96e0 {
    uint32_t first;
    uint32_t second;
    uint32_t third;
    uint32_t fourth;
};

void NiQuaternion_LoadBinary(Values_141ba96e0* values, Loader_141ba96e0* loader)
{
    Stream_141ba96e0* stream = loader->stream;
    stream->position += stream->Read(&values->first, 4);
    stream = loader->stream;
    stream->position += stream->Read(&values->second, 4);
    stream = loader->stream;
    stream->position += stream->Read(&values->third, 4);
    stream = loader->stream;
    stream->position += stream->Read(&values->fourth, 4);
}
}   // namespace f4m_141ba96e0

// @f4 0x141ba9780
// NiQuaternion::SaveBinary   niquaternion.cpp:210
namespace f4m_141ba9790 {
// NiQuaternion // src: PDB 1.10.155
struct NiQuaternion
{
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// NiBinaryStream // src: PDB 1.10.155
struct NiBinaryStream
{
    void *vtbl;
    uint64_t m_uiAbsoluteCurrentPos; // offset 0x8
};

// NiStream // src: PDB 1.10.155
struct NiStream
{
    char pad[0x3a0];
    NiBinaryStream *m_pkOstr; // offset 0x3a0
};

// NiQuaternion::Snap // src: PDB 1.10.155
void __fastcall NiQuaternion_Snap(NiQuaternion *quaternion);

// NiQuaternion::SaveBinary // src: PDB 1.10.155
void __fastcall NiQuaternion_SaveBinary(NiQuaternion *quaternion, NiStream *stream)
{
    NiQuaternion_Snap(quaternion);
    NiBinaryStream *m_pkOstr = stream->m_pkOstr;
    m_pkOstr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream *, const void *, uint32_t))((void **)m_pkOstr->vtbl)[0x30 / 8])(m_pkOstr, quaternion, 4u);
    m_pkOstr = stream->m_pkOstr;
    m_pkOstr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream *, const void *, uint32_t))((void **)m_pkOstr->vtbl)[0x30 / 8])(m_pkOstr, &quaternion->m_fX, 4u);
    m_pkOstr = stream->m_pkOstr;
    m_pkOstr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream *, const void *, uint32_t))((void **)m_pkOstr->vtbl)[0x30 / 8])(m_pkOstr, &quaternion->m_fY, 4u);
    m_pkOstr = stream->m_pkOstr;
    m_pkOstr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream *, const void *, uint32_t))((void **)m_pkOstr->vtbl)[0x30 / 8])(m_pkOstr, &quaternion->m_fZ, 4u);
}
}   // namespace f4m_141ba9790
