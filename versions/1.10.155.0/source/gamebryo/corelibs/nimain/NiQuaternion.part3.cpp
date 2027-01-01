#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <math.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include <stddef.h>

// @f4 0x141ba8a60
// NiQuaternion::NiQuaternion   niquaternion.cpp:27
namespace f4m_141ba8a70 {
struct Type_141ba8a70 { float x,y,z,w; Type_141ba8a70(float a,float b,float c,float d); }; Type_141ba8a70::Type_141ba8a70(float a,float b,float c,float d):x(a),y(b),z(c),w(d){}
}   // namespace f4m_141ba8a70

// @f4 0x141ba8a90
// NiQuaternion::NiQuaternion   niquaternion.cpp:31
namespace f4m_141ba8aa0 {
class NiQuaternion
{
public:
    NiQuaternion(float fAngle, const NiPoint3& axis);

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// src: PC_PDB_2019 0x141ba8aa0
NiQuaternion::NiQuaternion(float fAngle, const NiPoint3& axis)
{
    float halfAngle = fAngle * 0.5f;
    float s = sinf(halfAngle);
    m_fW = cosf(halfAngle);
    m_fX = s * axis.x;
    m_fY = s * axis.y;
    m_fZ = s * axis.z;
}
}   // namespace f4m_141ba8aa0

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

// @f4 0x141ba8bb0
// NiQuaternion::operator-   niquaternion.cpp:48
namespace f4m_141ba8bc0 {
class NiQuaternion
{
public:
    NiQuaternion() {}
    NiQuaternion(float w, float x, float y, float z) : w(w), x(x), y(y), z(z) {}

    NiQuaternion NiQuaternion_op_minus() const;

    float w;  // 00
    float x;  // 04
    float y;  // 08
    float z;  // 0C
};

// Returns the quaternion with every component negated.
NiQuaternion NiQuaternion::NiQuaternion_op_minus() const
{
    return NiQuaternion(-w, -x, -y, -z);
}
}   // namespace f4m_141ba8bc0

// @f4 0x141ba8dc0
// NiQuaternion::FromAngleAxis   niquaternion.cpp:98
namespace f4m_141ba8dd0 {
struct Quaternion_141ba8dd0 {
    float w;                      
    float x;                      
    float y;                      
    float z;                      
};

struct Axis_141ba8dd0 {
    float x;                      
    float y;                      
    float z;                      
};

void NiQuaternion_FromAngleAxis(Quaternion_141ba8dd0* out, float angle, const Axis_141ba8dd0* axis)
{
    float half = angle * 0.5f;
    float sinHalf = sinf(half);
    float cosHalf = cosf(half);
    out->w = cosHalf;
    out->x = sinHalf * axis->x;
    out->y = sinHalf * axis->y;
    out->z = sinHalf * axis->z;
}
}   // namespace f4m_141ba8dd0

// @f4 0x141ba8e40
// NiQuaternion::UnitInverse   niquaternion.cpp:54
namespace f4m_141ba8e50 {
struct Quaternion { float w,x,y,z; };
// Preserves the scalar component and negates the vector part.
Quaternion NiQuaternion_UnitInverse(const Quaternion& value) {
 Quaternion result; result.w=value.w; result.x=-value.x; result.y=-value.y; result.z=-value.z; return result;
}
}   // namespace f4m_141ba8e50

// @f4 0x141ba91f0
// NiQuaternion::Squad   niquaternion.cpp:88
namespace f4m_141ba9200 {
void NiQuaternion_Slerp(void*, float, void*, void*);

void NiQuaternion_Squad(void* apArg1, float apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6)
{
    unsigned char tmp[16];
    unsigned char tmp2[16];
    NiQuaternion_Slerp(tmp, apArg2, apArg3, apArg6);
    NiQuaternion_Slerp(tmp2, apArg2, apArg4, apArg5);
    NiQuaternion_Slerp(apArg1, (1.0f - apArg2) * (apArg2 * 2.0f), tmp, tmp2);
}
}   // namespace f4m_141ba9200

// @f4 0x141ba9360
// NiQuaternion::FromEulerAnglesXYZ   niquaternion.cpp:239
namespace f4m_141ba9370 {
struct Quaternion{float x,y,z,w;void NiQuaternion_FromEulerAnglesXYZ(float,float,float);};void Quaternion::NiQuaternion_FromEulerAnglesXYZ(float a,float b,float c){a=a*-0.5f;float cx=cosf(a);b=b*0.5f;float cy=cosf(b);c=c*-0.5f;float cz=cosf(c);float sx=sinf(a);float sy=sinf(b);float sz=sinf(c);float cycz=cy*cz;float sysz=sy*sz;x=cx*cycz+sx*sysz;y=sx*cycz-cx*sysz;z=cx*sy*cz+sx*cy*sz;w=cx*cy*sz-sx*sy*cz;}
}   // namespace f4m_141ba9370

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
