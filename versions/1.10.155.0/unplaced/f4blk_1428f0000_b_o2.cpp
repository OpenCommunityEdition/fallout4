#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>


// 1.10.163: 0x1428fbb50
namespace f4m_1428fbb50 {
// src: reasoned name (Umbra visibility library): transposes a row-major 4x4 float matrix in place.
void UmbraMatrix4x4Transpose(float (*rows)[4])
{
    float t;
    t = rows[0][1]; rows[0][1] = rows[1][0]; rows[1][0] = t;
    t = rows[0][2]; rows[0][2] = rows[2][0]; rows[2][0] = t;
    t = rows[0][3]; rows[0][3] = rows[3][0]; rows[3][0] = t;
    t = rows[1][2]; rows[1][2] = rows[2][1]; rows[2][1] = t;
    t = rows[1][3]; rows[1][3] = rows[3][1]; rows[3][1] = t;
    t = rows[2][3]; rows[2][3] = rows[3][2]; rows[3][2] = t;
}
}   // namespace f4m_1428fbb50

// 1.10.163: 0x1428fbbc0
namespace f4m_1428fbbc0 {
// Returns the one of the two with the larger value (the first on a tie).
const float* FUN_1428fbbc0(const float* a, const float* b)
{
    return *a >= *b ? a : b;
}
}   // namespace f4m_1428fbbc0

// 1.10.163: 0x1428fbbd0
namespace f4m_1428fbbd0 {
// Returns the one of the two with the smaller value (the first on a tie).
const int32_t* FUN_1428fbbd0(const int32_t* a, const int32_t* b)
{
    return *a <= *b ? a : b;
}
}   // namespace f4m_1428fbbd0

// 1.10.163: 0x1428fbbe0
namespace f4m_1428fbbe0 {
// Returns the one of the two with the smaller value (the first on a tie).
const float* FUN_1428fbbe0(const float* a, const float* b)
{
    return *b >= *a ? a : b;
}
}   // namespace f4m_1428fbbe0

// 1.10.163: 0x1428fbbf0
namespace f4m_1428fbbf0 {
struct FUN_1428fbbf0_Struct {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
};

extern "C" FUN_1428fbbf0_Struct* FUN_1428fbbf0(FUN_1428fbbf0_Struct* self, const FUN_1428fbbf0_Struct* src)
{
    self->unk00 = src->unk00;
    self->unk04 = src->unk04;
    self->unk08 = src->unk08;
    self->unk0c = src->unk0c;
    self->unk10 = src->unk10;
    self->unk14 = src->unk14;
    self->unk18 = src->unk18;
    self->unk1c = src->unk1c;
    self->unk20 = src->unk20;
    self->unk24 = src->unk24;
    self->unk28 = src->unk28;
    self->unk2c = src->unk2c;
    return self;
}
}   // namespace f4m_1428fbbf0

// 1.10.163: 0x1428fbc40
namespace f4m_1428fbc40 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

extern "C" TargetStruct* FUN_1428fbc40(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk18 = 0;
    self->unk20 = 0;
    self->unk28 = 0;

    return self;
}
}   // namespace f4m_1428fbc40

// 1.10.163: 0x1428fbc60
namespace f4m_1428fbc60 {
struct Object;

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
};



Object* FUN_1428fbc60(Object* apThis, unsigned int auiArg1, unsigned int auiArg2, unsigned int auiArg3, unsigned int auiArg4)
{
	apThis->u0 = (unsigned int)auiArg1;
	apThis->u4 = (unsigned int)auiArg2;
	apThis->uc = (unsigned int)auiArg4;
	apThis->u8 = (unsigned int)auiArg3;
	return apThis;
}
}   // namespace f4m_1428fbc60

// 1.10.163: 0x1428fbc80
namespace f4m_1428fbc80 {
struct Vector4 {
    float x;
    float y;
    float z;
    float w;
};

// a - b.
Vector4 FUN_1428fbc80(const Vector4& a, const Vector4& b) {
    Vector4 result;
    result.x = a.x - b.x;
    result.y = a.y - b.y;
    result.z = a.z - b.z;
    result.w = a.w - b.w;
    return result;
}
}   // namespace f4m_1428fbc80

// 1.10.163: 0x1428fbcd0
namespace f4m_1428fbcd0 {
struct Vector4
{
    float x;
    float y;
    float z;
    float w;
};

Vector4 FUN_1428fbcd0(const Vector4& left, const Vector4& right)
{
    Vector4 sum = {
        left.x + right.x,
        left.y + right.y,
        left.z + right.z,
        left.w + right.w
    };
    return sum;
}
}   // namespace f4m_1428fbcd0

// 1.10.163: 0x1428fbd20
namespace f4m_1428fbd20 {
extern float DAT_142c48d60;
struct Vector_1428fbd20 {
    float x;
    float y;
    float z;
};

// The vector divided by divisor.
Vector_1428fbd20 FUN_1428fbd20(const Vector_1428fbd20& vector, float divisor)
{
    float scale = DAT_142c48d60 / divisor;
    Vector_1428fbd20 result;
    result.x = vector.x * scale;
    result.y = vector.y * scale;
    result.z = vector.z * scale;
    return result;
}
}   // namespace f4m_1428fbd20

// 1.10.163: 0x1428fbd60
namespace f4m_1428fbd60 {
struct Vector4
{
    float x;
    float y;
    float z;
    float w;

    Vector4& FUN_1428fbd60(float factor);
};

Vector4& Vector4::FUN_1428fbd60(float factor)
{
    x *= factor;
    y *= factor;
    z *= factor;
    w *= factor;
    return *this;
}
}   // namespace f4m_1428fbd60
