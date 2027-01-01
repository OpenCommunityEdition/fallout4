#include "f4_common.h"
#include <cstring>
#include <stdint.h>
#include <math.h>
#include <xmmintrin.h>

// @f4 0x1428f7690
// ??DUmbra@@YA?AVMatrix2x2@0@AEBV10@0@Z
namespace f4m_1428f76a0 {
// src: reasoned name. Umbra 2x2 matrix product (neighbours are the Umbra Matrix4 helpers): returns b * a.

struct Matrix2
{
    float m[2][2];
};

Matrix2 MultiplyMatrix2(const Matrix2& a, const Matrix2& b)
{
    Matrix2 r = a;
    for (int j = 0; j < 2; j++) {
        float x = r.m[0][j];
        float y = r.m[1][j];
        r.m[0][j] = x * b.m[0][0] + y * b.m[0][1];
        r.m[1][j] = x * b.m[1][0] + y * b.m[1][1];
    }
    return r;
}
}   // namespace f4m_1428f76a0

// @f4 0x1428f7740
// ??DUmbra@@YA?AVMatrix3x3@0@AEBV10@0@Z
namespace f4m_1428f7750 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
};

void Umbra_Matrix3x3_op_multiply(Object*, unsigned __int64);

Object* Umbra_op_times(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = apArg1->u4;
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg1->uc;
	apThis->u10 = apArg1->u10;
	apThis->u14 = apArg1->u14;
	apThis->u18 = apArg1->u18;
	apThis->u1c = apArg1->u1c;
	apThis->u20 = apArg1->u20;
	Umbra_Matrix3x3_op_multiply(apThis, auiArg2);
	return apThis;
}
}   // namespace f4m_1428f7750

// @f4 0x1428f7790
// ??DUmbra@@YA?AVMatrix4x4@0@AEBV10@0@Z
namespace f4m_1428f77a0 {
struct Matrix4 { float m[4][4]; };

Matrix4& PremultiplyMatrix4(Matrix4& dst, const Matrix4& src);

Matrix4* Umbra_op_times_2(Matrix4* result, const Matrix4* a, const Matrix4* b)
{
    float* d = &result->m[0][0];
    const float* s = &a->m[0][0];
    for (int i = 0; i < 16; ++i)
        d[i] = s[i];
    PremultiplyMatrix4(*result, *b);
    return result;
}
}   // namespace f4m_1428f77a0

// @f4 0x1428f7820
// ??DUmbra@@YA?AVMatrix4x4@0@AEBV10@AEBVMatrix4x3@0@@Z
namespace f4m_1428f7830 {
namespace Umbra
{
class Matrix4x3;
class Matrix4x4;
void Umbra_Matrix4x4_op_multiply(Matrix4x4* m, const Matrix4x3& o);

class Matrix4x3
{
 public:
    float m[3][4];
};

class Matrix4x4
{
 public:
    Matrix4x4(const Matrix4x4& o)
    {
        for (int i = 0; i < 16; i++)
            (&m[0][0])[i] = (&o.m[0][0])[i];
    }

    Matrix4x4& operator*=(const Matrix4x3& o)
    {
        Umbra_Matrix4x4_op_multiply(this, o);
        return *this;
    }

    float m[4][4];
};

// src: PDB 1.10.155 0x1428f7830 (Umbra::operator*(const Matrix4x4&, const Matrix4x3&))
Matrix4x4 operator*(const Matrix4x4& a, const Matrix4x3& b)
{
    Matrix4x4 result(a);
    result *= b;
    return result;
}
}
}   // namespace f4m_1428f7830

// @f4 0x1428f78b0
// ??DUmbra@@YA?AVMatrix4x4@0@AEBVMatrix4x3@0@0@Z
namespace f4m_1428f78c0 {
struct Object;
struct Object2;

struct Object
{
    float m0;
    float m4;
    float m8;
    float mc;
    float m10;
    float m14;
    float m18;
    float m1c;
    float m20;
    float m24;
    float m28;
    float m2c;
};

struct Object2
{
    float m0;
    float m4;
    float m8;
    float mc;
    float m10;
    float m14;
    float m18;
    float m1c;
    float m20;
    float m24;
    float m28;
    float m2c;
    void* m30;
    int m38;
    int m3c;
};

struct StackObj20
{
    float m0;
    float m4;
    float m8;
    float mc;
    float m10;
    float m14;
    float m18;
    float m1c;
    float m20;
    float m24;
    float m28;
    float m2c;
};

void Umbra_Matrix4x3_op_multiply(void*, void*);

Object2 Umbra_op_times_3(Object* apArg1, void* apArg2)
{
    StackObj20 tmp;
    float value = apArg1->m4;
    tmp.m0 = apArg1->m0;
    float value2 = apArg1->m8;
    tmp.m4 = value;
    float value3 = apArg1->mc;
    tmp.m8 = value2;
    float value4 = apArg1->m10;
    tmp.mc = value3;
    float value5 = apArg1->m14;
    tmp.m10 = value4;
    float value6 = apArg1->m18;
    tmp.m14 = value5;
    float value7 = apArg1->m1c;
    tmp.m18 = value6;
    float value8 = apArg1->m20;
    tmp.m1c = value7;
    float value9 = apArg1->m24;
    tmp.m20 = value8;
    float value10 = apArg1->m28;
    tmp.m24 = value9;
    float value11 = apArg1->m2c;
    tmp.m28 = value10;
    tmp.m2c = value11;
    Umbra_Matrix4x3_op_multiply(&tmp, apArg2);
    Object2 result;
    result.m0 = tmp.m0;
    result.m4 = tmp.m4;
    result.m8 = tmp.m8;
    result.mc = tmp.mc;
    result.m10 = tmp.m10;
    result.m14 = tmp.m14;
    result.m18 = tmp.m18;
    result.m1c = tmp.m1c;
    result.m20 = tmp.m20;
    result.m24 = tmp.m24;
    result.m28 = tmp.m28;
    result.m2c = tmp.m2c;
    (&result.m30)[0] = 0;
    result.m38 = 0;
    ((float*)(&result.m3c))[0] = 1.0f;
    return result;
}
}   // namespace f4m_1428f78c0

// @f4 0x1428f79e0
// ??DUmbra@@YA?AVMatrix4x4@0@AEBVMatrix4x3@0@AEBV10@@Z
namespace f4m_1428f79f0 {
uint64_t Umbra_Matrix4x4_op_multiply_2(uint64_t, uint64_t);

uint64_t Umbra_op_times_4(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x4) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = value7;
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = value9;
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    *reinterpret_cast<uint32_t*>(arg1 + 0x14) = value11;
    const uint32_t value13 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value13;
    const uint32_t value15 = *reinterpret_cast<const uint32_t*>(arg2 + 0x1c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = value15;
    const uint32_t value17 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value17;
    const uint32_t value19 = *reinterpret_cast<const uint32_t*>(arg2 + 0x24);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = value19;
    const uint32_t value21 = *reinterpret_cast<const uint32_t*>(arg2 + 0x28);
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = value21;
    const uint32_t value23 = *reinterpret_cast<const uint32_t*>(arg2 + 0x2c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x2c) = value23;
    *reinterpret_cast<uint32_t*>(arg1 + 0x3c) = 0x3f800000;
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = 0;
    Umbra_Matrix4x4_op_multiply_2(arg1, arg3);
    return arg1;
}
}   // namespace f4m_1428f79f0

// @f4 0x1428f7a90
// ??DUmbra@@YA?AVVector3@0@AEBV10@AEBVMatrix3x3@0@@Z
namespace f4m_1428f7aa0 {
struct Point{float x,y,z;Point(){}};struct Matrix{float m[9];};Point Umbra_op_times_5(const Point& p,const Matrix& m){Point r;r.x=(p.y*m.m[1]+p.x*m.m[0])+p.z*m.m[2];r.y=(p.x*m.m[3]+p.y*m.m[4])+p.z*m.m[5];r.z=(p.x*m.m[6]+p.y*m.m[7])+p.z*m.m[8];return r;}
}   // namespace f4m_1428f7aa0

// @f4 0x1428f7b20
// ??DUmbra@@YA?AVVector3@0@AEBV10@AEBVMatrix4x3@0@@Z
namespace f4m_1428f7b30 {
struct Point{float x,y,z;Point(){}};struct Matrix{float m[12];};
Point Umbra_op_times_6(const Point& p,const Matrix& m){Point r;r.x=m.m[3]+(m.m[2]*p.z+(m.m[1]*p.y+m.m[0]*p.x));r.y=m.m[7]+(m.m[6]*p.z+(m.m[5]*p.y+m.m[4]*p.x));r.z=m.m[11]+(m.m[10]*p.z+(m.m[9]*p.y+m.m[8]*p.x));return r;}
}   // namespace f4m_1428f7b30

// @f4 0x1428f7bd0
// ??DUmbra@@YA?AVVector4@0@AEBV10@AEBVMatrix4x4@0@@Z
namespace f4m_1428f7be0 {
namespace Umbra
{
class Vector4
{
 public:
    Vector4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw)
    {
    }

    float x;
    float y;
    float z;
    float w;
};

class Matrix4x4
{
 public:
    float m[4][4];
};

// src: PDB 1.10.155 0x1428f7be0 (Umbra::operator*(const Vector4&, const Matrix4x4&))
Vector4 operator*(const Vector4& v, const Matrix4x4& m)
{
    return Vector4(m.m[0][0] * v.x + m.m[0][1] * v.y + m.m[0][2] * v.z + m.m[0][3] * v.w,
                   m.m[1][0] * v.x + m.m[1][1] * v.y + m.m[1][2] * v.z + m.m[1][3] * v.w,
                   m.m[2][0] * v.x + m.m[2][1] * v.y + m.m[2][2] * v.z + m.m[2][3] * v.w,
                   m.m[3][0] * v.x + m.m[3][1] * v.y + m.m[3][2] * v.z + m.m[3][3] * v.w);
}
}
}   // namespace f4m_1428f7be0

// @f4 0x1428f7d80
// ??XMatrix3x3@Umbra@@QEAAAEAV01@AEBV01@@Z
namespace f4m_1428f7d90 {
namespace Umbra {

// 3x3 matrix stored column-major: element (row, col) lives at m[col * 3 + row].
// src: PDB 1.10.155
struct Matrix3x3 {
    float m[9]; // src: reasoned
    Matrix3x3& operator*=(Matrix3x3& rhs);
};

// Multiplies this matrix by rhs in place and returns the result.
// src: PDB 1.10.155
Matrix3x3& Matrix3x3::operator*=(Matrix3x3& rhs)
{
    // Row 0: reads (m[0], m[3], m[6]) before the stores overwrite them.
    float a00 = m[0];
    float a01 = m[3];
    float a02 = m[6];

    m[0] = a00 * rhs.m[0] + a01 * rhs.m[1] + a02 * rhs.m[2];
    m[3] = a00 * rhs.m[3] + a01 * rhs.m[4] + a02 * rhs.m[5];
    m[6] = a00 * rhs.m[6] + a01 * rhs.m[7] + a02 * rhs.m[8];

    // Row 1: reads (m[1], m[4], m[7]) before the stores overwrite them.
    float a10 = m[1];
    float a11 = m[4];
    float a12 = m[7];

    m[1] = a10 * rhs.m[0] + a11 * rhs.m[1] + a12 * rhs.m[2];
    m[4] = a10 * rhs.m[3] + a11 * rhs.m[4] + a12 * rhs.m[5];
    m[7] = a10 * rhs.m[6] + a11 * rhs.m[7] + a12 * rhs.m[8];

    // Row 2: reads (m[2], m[5], m[8]) before the stores overwrite them.
    float a20 = m[2];
    float a21 = m[5];
    float a22 = m[8];

    m[2] = a20 * rhs.m[0] + a21 * rhs.m[1] + a22 * rhs.m[2];
    m[5] = a20 * rhs.m[3] + a21 * rhs.m[4] + a22 * rhs.m[5];
    m[8] = a20 * rhs.m[6] + a21 * rhs.m[7] + a22 * rhs.m[8];

    return *this;
}

} // namespace Umbra
}   // namespace f4m_1428f7d90

// @f4 0x1428f7f70
// ??XMatrix4x3@Umbra@@QEAAAEAV01@AEBV01@@Z
namespace f4m_1428f7f80 {
// Umbra math types.  // src: PDB 1.10.155
namespace Umbra {
struct Vector4 {
    float x;
    float y;
    float z;
    float w;
};

struct Matrix4x3 {
    Vector4 m[3];
};

// Umbra::Matrix4x3::operator*=  // src: PDB 1.10.155
Matrix4x3* Umbra_Matrix4x3_op_multiply(Matrix4x3* ptrThis, Matrix4x3* rhs)
{
    float x0 = ptrThis->m[0].x;
    float x1 = ptrThis->m[1].x;
    float x2 = ptrThis->m[2].x;

    ptrThis->m[0].x = x0 * rhs->m[0].x + x1 * rhs->m[0].y + x2 * rhs->m[0].z;
    ptrThis->m[1].x = x0 * rhs->m[1].x + x1 * rhs->m[1].y + x2 * rhs->m[1].z;
    ptrThis->m[2].x = x0 * rhs->m[2].x + x1 * rhs->m[2].y + x2 * rhs->m[2].z;

    float y0 = ptrThis->m[0].y;
    float y1 = ptrThis->m[1].y;
    float y2 = ptrThis->m[2].y;

    ptrThis->m[0].y = y0 * rhs->m[0].x + y1 * rhs->m[0].y + y2 * rhs->m[0].z;
    ptrThis->m[1].y = y0 * rhs->m[1].x + y1 * rhs->m[1].y + y2 * rhs->m[1].z;
    ptrThis->m[2].y = y0 * rhs->m[2].x + y1 * rhs->m[2].y + y2 * rhs->m[2].z;

    float z0 = ptrThis->m[0].z;
    float z1 = ptrThis->m[1].z;
    float z2 = ptrThis->m[2].z;

    ptrThis->m[0].z = z0 * rhs->m[0].x + z1 * rhs->m[0].y + z2 * rhs->m[0].z;
    ptrThis->m[1].z = z0 * rhs->m[1].x + z1 * rhs->m[1].y + z2 * rhs->m[1].z;
    ptrThis->m[2].z = z0 * rhs->m[2].x + z1 * rhs->m[2].y + z2 * rhs->m[2].z;

    float w0 = ptrThis->m[0].w;
    float w1 = ptrThis->m[1].w;
    float w2 = ptrThis->m[2].w;

    ptrThis->m[0].w = w0 * rhs->m[0].x + w1 * rhs->m[0].y + w2 * rhs->m[0].z + rhs->m[0].w;
    ptrThis->m[1].w = w0 * rhs->m[1].x + w1 * rhs->m[1].y + w2 * rhs->m[1].z + rhs->m[1].w;
    ptrThis->m[2].w = w0 * rhs->m[2].x + w1 * rhs->m[2].y + w2 * rhs->m[2].z + rhs->m[2].w;

    return ptrThis;
}
} // namespace Umbra
}   // namespace f4m_1428f7f80

// @f4 0x1428f8210
// ??XMatrix4x4@Umbra@@QEAAAEAV01@AEBV01@@Z
namespace f4m_1428f8220 {
struct Matrix4 {
    float value[4][4];
};

// src: reasoned from the four column updates of an in-place matrix product
Matrix4 &PremultiplyMatrix4(Matrix4 &matrix, const Matrix4 &left) {
    {
        const float x = matrix.value[0][0];
        const float y = matrix.value[1][0];
        const float z = matrix.value[2][0];
        const float w = matrix.value[3][0];
        matrix.value[0][0] = left.value[0][0] * x + left.value[0][1] * y + left.value[0][2] * z +
                             left.value[0][3] * w;
        matrix.value[1][0] = left.value[1][0] * x + left.value[1][1] * y + left.value[1][2] * z +
                             left.value[1][3] * w;
        matrix.value[2][0] = left.value[2][0] * x + left.value[2][1] * y + left.value[2][2] * z +
                             left.value[2][3] * w;
        matrix.value[3][0] = left.value[3][0] * x + left.value[3][1] * y + left.value[3][2] * z +
                             left.value[3][3] * w;
    }
    {
        const float x = matrix.value[0][1];
        const float y = matrix.value[1][1];
        const float z = matrix.value[2][1];
        const float w = matrix.value[3][1];
        matrix.value[0][1] = left.value[0][0] * x + left.value[0][1] * y + left.value[0][2] * z +
                             left.value[0][3] * w;
        matrix.value[1][1] = left.value[1][0] * x + left.value[1][1] * y + left.value[1][2] * z +
                             left.value[1][3] * w;
        matrix.value[2][1] = left.value[2][0] * x + left.value[2][1] * y + left.value[2][2] * z +
                             left.value[2][3] * w;
        matrix.value[3][1] = left.value[3][0] * x + left.value[3][1] * y + left.value[3][2] * z +
                             left.value[3][3] * w;
    }
    {
        const float x = matrix.value[0][2];
        const float y = matrix.value[1][2];
        const float z = matrix.value[2][2];
        const float w = matrix.value[3][2];
        matrix.value[0][2] = left.value[0][0] * x + left.value[0][1] * y + left.value[0][2] * z +
                             left.value[0][3] * w;
        matrix.value[1][2] = left.value[1][0] * x + left.value[1][1] * y + left.value[1][2] * z +
                             left.value[1][3] * w;
        matrix.value[2][2] = left.value[2][0] * x + left.value[2][1] * y + left.value[2][2] * z +
                             left.value[2][3] * w;
        matrix.value[3][2] = left.value[3][0] * x + left.value[3][1] * y + left.value[3][2] * z +
                             left.value[3][3] * w;
    }
    {
        const float x = matrix.value[0][3];
        const float y = matrix.value[1][3];
        const float z = matrix.value[2][3];
        const float w = matrix.value[3][3];
        matrix.value[0][3] = left.value[0][0] * x + left.value[0][1] * y + left.value[0][2] * z +
                             left.value[0][3] * w;
        matrix.value[1][3] = left.value[1][0] * x + left.value[1][1] * y + left.value[1][2] * z +
                             left.value[1][3] * w;
        matrix.value[2][3] = left.value[2][0] * x + left.value[2][1] * y + left.value[2][2] * z +
                             left.value[2][3] * w;
        matrix.value[3][3] = left.value[3][0] * x + left.value[3][1] * y + left.value[3][2] * z +
                             left.value[3][3] * w;
    }
    return matrix;
}
}   // namespace f4m_1428f8220

// @f4 0x1428f8560
// ??XMatrix4x4@Umbra@@QEAAAEAV01@AEBVMatrix4x3@1@@Z
namespace f4m_1428f8570 {
struct Matrix4 {
    float row[4][4];
};

struct AffineMatrix {
    float row[3][4];
};

Matrix4& Umbra_Matrix4x4_op_multiply(Matrix4& matrix, const AffineMatrix& transform)
{
    {
        const float x = matrix.row[0][0];
        const float y = matrix.row[1][0];
        const float z = matrix.row[2][0];
        const float w = matrix.row[3][0];
        matrix.row[0][0] = x * transform.row[0][0] + y * transform.row[0][1]
                              + z * transform.row[0][2] + w * transform.row[0][3];
        matrix.row[1][0] = x * transform.row[1][0] + y * transform.row[1][1]
                              + z * transform.row[1][2] + w * transform.row[1][3];
        matrix.row[2][0] = x * transform.row[2][0] + y * transform.row[2][1]
                              + z * transform.row[2][2] + w * transform.row[2][3];
    }

    {
        const float x = matrix.row[0][1];
        const float y = matrix.row[1][1];
        const float z = matrix.row[2][1];
        const float w = matrix.row[3][1];
        matrix.row[0][1] = x * transform.row[0][0] + y * transform.row[0][1]
                              + z * transform.row[0][2] + w * transform.row[0][3];
        matrix.row[1][1] = x * transform.row[1][0] + y * transform.row[1][1]
                              + z * transform.row[1][2] + w * transform.row[1][3];
        matrix.row[2][1] = x * transform.row[2][0] + y * transform.row[2][1]
                              + z * transform.row[2][2] + w * transform.row[2][3];
    }

    {
        const float x = matrix.row[0][2];
        const float y = matrix.row[1][2];
        const float z = matrix.row[2][2];
        const float w = matrix.row[3][2];
        matrix.row[0][2] = x * transform.row[0][0] + y * transform.row[0][1]
                              + z * transform.row[0][2] + w * transform.row[0][3];
        matrix.row[1][2] = x * transform.row[1][0] + y * transform.row[1][1]
                              + z * transform.row[1][2] + w * transform.row[1][3];
        matrix.row[2][2] = x * transform.row[2][0] + y * transform.row[2][1]
                              + z * transform.row[2][2] + w * transform.row[2][3];
    }

    {
        const float x = matrix.row[0][3];
        const float y = matrix.row[1][3];
        const float z = matrix.row[2][3];
        const float w = matrix.row[3][3];
        matrix.row[0][3] = x * transform.row[0][0] + y * transform.row[0][1]
                              + z * transform.row[0][2] + w * transform.row[0][3];
        matrix.row[1][3] = x * transform.row[1][0] + y * transform.row[1][1]
                              + z * transform.row[1][2] + w * transform.row[1][3];
        matrix.row[2][3] = x * transform.row[2][0] + y * transform.row[2][1]
                              + z * transform.row[2][2] + w * transform.row[2][3];
    }
    return matrix;
}
}   // namespace f4m_1428f8570

// @f4 0x1428f8990
// ?det3x3@Matrix4x4@Umbra@@CAMMMMMMMMMM@Z
namespace f4m_1428f89a0 {
float Umbra_Matrix4x4_det3x3(float arg1, float arg2, float arg3, float arg4, float arg5, float arg6, float arg7, float arg8, float arg9)
{
    return (((((arg5 * arg9) - (arg6 * arg8)) * arg1) - (((arg2 * arg9) - (arg3 * arg8)) * arg4)) + (((arg2 * arg6) - (arg3 * arg5)) * arg7));
}
}   // namespace f4m_1428f89a0

// @f4 0x1428f8a40
// ?det@Matrix3x3@Umbra@@QEAAMXZ
namespace f4m_1428f8a50 {
float Umbra_Matrix3x3_det(float *argument1)



{

  return (argument1[5] * argument1[6] - argument1[3] * argument1[8]) * argument1[1] +

         (argument1[4] * argument1[8] - argument1[7] * argument1[5]) * *argument1 +

         (argument1[7] * argument1[3] - argument1[4] * argument1[6]) * argument1[2];

}
}   // namespace f4m_1428f8a50

// @f4 0x1428f8ad0
// ?det@Matrix4x4@Umbra@@QEBAMXZ
namespace f4m_1428f8ae0 {
struct Matrix4 { float row[4][4]; };

static inline float minor2(float a, float b, float c, float d)
{
    return a * d - b * c;
}

static inline float minor3(float a, float d, float g,
                           float b, float e, float h,
                           float c, float f, float i)
{
    return a * minor2(e, f, h, i) - b * minor2(d, f, g, i) + c * minor2(d, e, g, h);
}

float Umbra_Matrix4x4_det(const Matrix4& matrix)
{
    const float (&m)[4][4] = matrix.row;
    return m[0][0] * minor3(m[1][1], m[2][1], m[3][1],
                                m[1][2], m[2][2], m[3][2],
                                m[1][3], m[2][3], m[3][3])
         - m[0][1] * minor3(m[1][0], m[2][0], m[3][0],
                                m[1][2], m[2][2], m[3][2],
                                m[1][3], m[2][3], m[3][3])
         + m[0][2] * minor3(m[1][0], m[2][0], m[3][0],
                                m[1][1], m[2][1], m[3][1],
                                m[1][3], m[2][3], m[3][3])
         - m[0][3] * minor3(m[1][0], m[2][0], m[3][0],
                                m[1][1], m[2][1], m[3][1],
                                m[1][2], m[2][2], m[3][2]);
}
}   // namespace f4m_1428f8ae0

// @f4 0x1428f8e90
// ?frustum@MatrixFactory@Umbra@@SA?AVMatrix4x4@2@MMM@Z
namespace f4m_1428f8ea0 {
extern float DAT_142c48d60;
void Umbra_MatrixFactory_frustum(void* result, float a, float b, float c, float d);

// Builds the result through Umbra_MatrixFactory_frustum with 1 as the third value.
void* Umbra_MatrixFactory_frustum_2(void* result, float a, float b, float d)
{
    Umbra_MatrixFactory_frustum(result, a, DAT_142c48d60, b, d);
    return result;
}
}   // namespace f4m_1428f8ea0

// @f4 0x1428f8ec0
// ?frustum@MatrixFactory@Umbra@@SA?AVMatrix4x4@2@MMMM@Z
namespace f4m_1428f8ed0 {
// A 4x4 matrix.  src: reasoned
struct Matrix4 {
    float entry[4][4];
};

// Builds a perspective projection from a vertical field of view in degrees.  src: reasoned
Matrix4* Umbra_MatrixFactory_frustum(Matrix4* matrix, float fieldOfView, float aspect, float nearDistance, float farDistance)
{
    float angle = fieldOfView * 3.14159265f / 360.0f;
    float depth = 1.0f / (farDistance - nearDistance);
    matrix->entry[0][1] = 0.0f;
    matrix->entry[0][2] = 0.0f;
    matrix->entry[0][3] = 0.0f;
    matrix->entry[1][0] = 0.0f;
    matrix->entry[1][2] = 0.0f;
    matrix->entry[1][3] = 0.0f;
    matrix->entry[2][0] = 0.0f;
    matrix->entry[2][1] = 0.0f;
    matrix->entry[3][0] = 0.0f;
    matrix->entry[3][1] = 0.0f;
    float scale = 1.0f / tanf(angle);
    matrix->entry[0][0] = scale;
    matrix->entry[2][2] = (nearDistance + farDistance) * -1.0f * depth;
    matrix->entry[1][1] = scale / aspect;
    matrix->entry[2][3] = nearDistance * farDistance * -2.0f * depth;
    matrix->entry[3][2] = -1.0f;
    matrix->entry[3][3] = 0.0f;
    return matrix;
}
}   // namespace f4m_1428f8ed0

// @f4 0x1428f8fc0
// ?frustum@MatrixFactory@Umbra@@SA?AVMatrix4x4@2@MMMMMM@Z
namespace f4m_1428f8fd0 {
namespace Umbra
{

class Vector4
{
public:
    float x;
    float y;
    float z;
    float w;

    Vector4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
};

class Matrix4x4
{
public:
    float m[4][4];

    void setColumn(int c, const Vector4& v)
    {
        m[0][c] = v.x;
        m[1][c] = v.y;
        m[2][c] = v.z;
        m[3][c] = v.w;
    }
};

class MatrixFactory
{
public:
    static Matrix4x4 frustum(float left, float right, float bottom, float top, float nearPlane, float farPlane);
};

// Perspective projection frustum matrix (OpenGL clip space [-1, 1]).
// src: reasoned from adjacent Umbra::MatrixFactory::frustumInf (0x1428f90c0) and Umbra::MatrixFactory::frustumLH (0x1428f9170)
Matrix4x4 MatrixFactory::frustum(float left, float right, float bottom, float top, float nearPlane, float farPlane)
{
    Matrix4x4 mat;
    mat.setColumn(0, Vector4(2.0f * nearPlane / (right - left), 0.0f, 0.0f, 0.0f));
    mat.setColumn(1, Vector4(0.0f, 2.0f * nearPlane / (top - bottom), 0.0f, 0.0f));
    mat.setColumn(2, Vector4((left + right) / (right - left), (bottom + top) / (top - bottom), -(nearPlane + farPlane) / (farPlane - nearPlane), -1.0f));
    mat.setColumn(3, Vector4(0.0f, 0.0f, -(2.0f * farPlane * nearPlane) / (farPlane - nearPlane), 0.0f));
    return mat;
}

} // namespace Umbra
}   // namespace f4m_1428f8fd0

// @f4 0x1428f90b0
// ?frustumInf@MatrixFactory@Umbra@@SA?AVMatrix4x4@2@MMM@Z
namespace f4m_1428f90c0 {
namespace Umbra
{
class Matrix4x4
{
 public:
    Matrix4x4()
    {
        m[0][0] = 1.0f;
        m[0][1] = 0.0f;
        m[0][2] = 0.0f;
        m[0][3] = 0.0f;
        m[1][0] = 0.0f;
        m[1][1] = 1.0f;
        m[1][2] = 0.0f;
        m[1][3] = 0.0f;
        m[2][0] = 0.0f;
        m[2][1] = 0.0f;
        m[2][2] = 1.0f;
        m[2][3] = 0.0f;
        m[3][0] = 0.0f;
        m[3][1] = 0.0f;
        m[3][2] = 0.0f;
        m[3][3] = 1.0f;
    }

    float m[4][4];
};

class MatrixFactory
{
 public:
    static Matrix4x4 frustumInf(float fovY, float zNear, float epsilon);
};

// src: PDB 1.10.155 0x1428f90c0 (Umbra::MatrixFactory::frustumInf)
Matrix4x4 MatrixFactory::frustumInf(float fovY, float zNear, float epsilon)
{
    Matrix4x4 r;
    float f = 1.0f / tanf(fovY * 3.1415927f / 360.0f);
    r.m[0][0] = f;
    r.m[1][1] = f;
    r.m[2][2] = epsilon - 1.0f;
    r.m[2][3] = (epsilon - 2.0f) * zNear;
    r.m[3][2] = -1.0f;
    r.m[3][3] = 0.0f;
    return r;
}
}
}   // namespace f4m_1428f90c0

// @f4 0x1428f9160
// ?frustumLH@MatrixFactory@Umbra@@SA?AVMatrix4x4@2@MMMMMM@Z
namespace f4m_1428f9170 {
namespace Umbra
{
class Matrix4x4
{
 public:
    Matrix4x4(float m00, float m01, float m02, float m03, float m10, float m11, float m12, float m13, float m20,
              float m21, float m22, float m23, float m30, float m31, float m32, float m33)
    {
        m[0][0] = m00;
        m[1][0] = m10;
        m[2][0] = m20;
        m[3][0] = m30;
        m[0][1] = m01;
        m[1][1] = m11;
        m[2][1] = m21;
        m[3][1] = m31;
        m[0][2] = m02;
        m[1][2] = m12;
        m[2][2] = m22;
        m[3][2] = m32;
        m[0][3] = m03;
        m[1][3] = m13;
        m[2][3] = m23;
        m[3][3] = m33;
    }

    float m[4][4];
};

class MatrixFactory
{
 public:
    static Matrix4x4 frustumLH(float left, float right, float bottom, float top, float zNear, float zFar);
};

// src: PDB 1.10.155 0x1428f9170 (Umbra::MatrixFactory::frustumLH)
Matrix4x4 MatrixFactory::frustumLH(float left, float right, float bottom, float top, float zNear, float zFar)
{
    return Matrix4x4(2.0f * zNear / (right - left), 0.0f, (left + right) / (right - left), 0.0f,
                     0.0f, 2.0f * zNear / (top - bottom), (bottom + top) / (top - bottom), 0.0f,
                     0.0f, 0.0f, zFar / (zNear - zFar), zNear * zFar / (zNear - zFar),
                     0.0f, 0.0f, -1.0f, 0.0f);
}
}
}   // namespace f4m_1428f9170

// @f4 0x1428f9490
// ?getScale@Matrix2x2@Umbra@@QEBA?AVVector2@2@XZ
namespace f4m_1428f94a0 {
// Computes the two 2D lengths of the two halves of a 4-float vector.  src: reasoned name
float* Umbra_Matrix2x2_getScale(const float* values, float* result)
{
    float x = values[0];
    float z = values[2];
    float y = values[1];
    float w = values[3];
    result[0] = sqrtf(z * z + x * x);
    result[1] = sqrtf(w * w + y * y);
    return result;
}
}   // namespace f4m_1428f94a0

// @f4 0x1428f9500
// ?getScale@Matrix3x3@Umbra@@QEBA?AVVector3@2@XZ
namespace f4m_1428f9510 {
namespace Umbra
{
class Vector3
{
 public:
    Vector3()
    {
    }

    Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az)
    {
    }

    float length() const
    {
        return sqrtf(lengthSqr());
    }

    float lengthSqr() const
    {
        return x * x + y * y + z * z;
    }

    float x;
    float y;
    float z;
};

class Matrix3x3
{
 public:
    Vector3 getColumn(int i) const
    {
        return Vector3(m[0][i], m[1][i], m[2][i]);
    }

    Vector3 getScale() const;

    float m[3][3];
};

// src: PDB 1.10.155 0x1428f9510 (Umbra::Matrix3x3::getScale)
Vector3 Matrix3x3::getScale() const
{
    return Vector3(getColumn(0).length(), getColumn(1).length(), getColumn(2).length());
}
}
}   // namespace f4m_1428f9510

// @f4 0x1428f9600
// ?getScale@Matrix4x3@Umbra@@QEBA?AVVector3@2@XZ
namespace f4m_1428f9610 {
namespace Umbra
{
class Vector3
{
 public:
    Vector3()
    {
    }

    Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az)
    {
    }

    float length() const
    {
        return sqrtf(lengthSqr());
    }

    float lengthSqr() const
    {
        return x * x + y * y + z * z;
    }

    float x;
    float y;
    float z;
};

class Matrix4x3
{
 public:
    Vector3 getColumn(int i) const
    {
        return Vector3(m[0][i], m[1][i], m[2][i]);
    }

    Vector3 getScale() const;

    float m[3][4];
};

// src: PDB 1.10.155 0x1428f9610 (Umbra::Matrix4x3::getScale)
Vector3 Matrix4x3::getScale() const
{
    return Vector3(getColumn(0).length(), getColumn(1).length(), getColumn(2).length());
}
}
}   // namespace f4m_1428f9610

// @f4 0x1428f9700
// ?getScale@Matrix4x4@Umbra@@QEBA?AVVector3@2@XZ
namespace f4m_1428f9710 {
namespace Umbra
{
class Vector3
{
 public:
    Vector3()
    {
    }

    Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az)
    {
    }

    float length() const
    {
        return sqrtf(lengthSqr());
    }

    float lengthSqr() const
    {
        return x * x + y * y + z * z;
    }

    float x;
    float y;
    float z;
};

class Vector4
{
 public:
    Vector4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw)
    {
    }

    float length() const
    {
        return sqrtf(lengthSqr());
    }

    float lengthSqr() const
    {
        return x * x + y * y + z * z + w * w;
    }

    float x;
    float y;
    float z;
    float w;
};

class Matrix4x4
{
 public:
    Vector4 getColumn(int i) const
    {
        return Vector4(m[0][i], m[1][i], m[2][i], m[3][i]);
    }

    Vector3 getScale() const;

    float m[4][4];
};

// src: PDB 1.10.155 0x1428f9710 (Umbra::Matrix4x4::getScale)
Vector3 Matrix4x4::getScale() const
{
    return Vector3(getColumn(0).length(), getColumn(1).length(), getColumn(2).length());
}
}
}   // namespace f4m_1428f9710

// @f4 0x1428f9920
// ?invert@Matrix2x2@Umbra@@QEAAAEAV12@AEBV12@@Z
namespace f4m_1428f9930 {
namespace Umbra
{
    // src: PDB 1.10.155 (class Matrix2x2 and the member invert with its parameter and return types, from the function's public symbol;
    // the PDB has no type record for the class)
    class Matrix2x2
    {
    public:
        Matrix2x2& invert(const Matrix2x2& other);

        float elements[4];
    };

    Matrix2x2& Matrix2x2::invert(const Matrix2x2& other)
    {
        Matrix2x2 source = other; // Q14: a copy of the argument matrix, kept for the bytes (the PDB lists no such local; reading the argument directly makes the target DIFFER)
        float determinant = source.elements[0] * source.elements[3] - source.elements[1] * source.elements[2]; // Q14: the determinant, kept for the bytes (the PDB lists no such local; folded into the reciprocal it makes the target DIFFER)
        float scale = 1.0f / determinant; // Q14: the reciprocal determinant, kept for the bytes (the PDB lists no such local; inlined into each assignment it makes the target DIFFER)
        elements[0] = source.elements[3] * scale;
        elements[1] = -(source.elements[1] * scale);
        elements[2] = -(source.elements[2] * scale);
        elements[3] = source.elements[0] * scale;
        return *this;
    }
}
}   // namespace f4m_1428f9930

// @f4 0x1428f99a0
// ?invert@Matrix3x3@Umbra@@QEAAAEAV12@AEBV12@@Z
namespace f4m_1428f99b0 {
extern float DAT_142c48d60; // DAT_142c48d60

namespace Umbra
{
    // Private stand-in until include/ has the class; layout unproven.
    struct Vector3
    {
        float x;
        float y;
        float z;
    };

    class Matrix3x3
    {
    public:
        Matrix3x3& invert(const Matrix3x3& other); // src: PDB 1.10.155

        Vector3 m[3];
    };

    Matrix3x3& Matrix3x3::invert(const Matrix3x3& other)
    {
        Vector3 row0 = other.m[0]; // first row of the source matrix, held because the stores below may overwrite the source
        Vector3 row1 = other.m[1]; // second row of the source matrix, held for the same reason
        Vector3 row2 = other.m[2]; // third row of the source matrix, held for the same reason

        float c0 = row2.z * row1.y - row1.z * row2.y; // first component of the cross product of the second and third rows (read again for the determinant and the first store)
        float c1 = row1.z * row2.x - row1.x * row2.z; // second component of that cross product (read twice)
        float c2 = row1.x * row2.y - row1.y * row2.x; // third component of that cross product (read twice)

        float invDet = DAT_142c48d60 / (row0.x * c0 + row0.y * c1 + row0.z * c2); // reciprocal of the determinant (scales all nine stores)

        m[0].x = c0 * invDet;
        m[1].x = c1 * invDet;
        m[2].x = c2 * invDet;

        m[0].y = (row0.z * row2.y - row0.y * row2.z) * invDet;
        m[1].y = (row0.x * row2.z - row0.z * row2.x) * invDet;
        m[2].y = (row0.y * row2.x - row0.x * row2.y) * invDet;

        m[0].z = (row0.y * row1.z - row0.z * row1.y) * invDet;
        m[1].z = (row0.z * row1.x - row0.x * row1.z) * invDet;
        m[2].z = (row0.x * row1.y - row0.y * row1.x) * invDet;

        return *this;
    }
}
}   // namespace f4m_1428f99b0

// @f4 0x1428f9ba0
// ?invert@Matrix4x3@Umbra@@QEAAAEAV12@AEBV12@@Z
namespace f4m_1428f9bb0 {
struct AffineMatrix
{
    float row[3][4];
};

AffineMatrix& Umbra_Matrix4x3_invert(AffineMatrix& inverse, const AffineMatrix& matrix)
{
    float a = matrix.row[0][0];
    float b = matrix.row[0][1];
    float c = matrix.row[0][2];
    const float translateX = matrix.row[0][3];
    const float d = matrix.row[1][0];
    const float e = matrix.row[1][1];
    const float f = matrix.row[1][2];
    const float translateY = matrix.row[1][3];
    const float g = matrix.row[2][0];
    const float h = matrix.row[2][1];
    const float i = matrix.row[2][2];
    const float translateZ = matrix.row[2][3];

    float firstColumn[3];
    firstColumn[0] = e * i - f * h;
    firstColumn[1] = f * g - d * i;
    firstColumn[2] = d * h - e * g;

    const float scale = 1.0f / (firstColumn[0] * a + firstColumn[1] * b + firstColumn[2] * c);
    a *= scale;
    b *= scale;
    c *= scale;
    firstColumn[0] *= scale;
    firstColumn[1] *= scale;
    firstColumn[2] *= scale;

    const float r00 = firstColumn[0];
    const float r01 = c * h - b * i;
    const float r02 = b * f - c * e;
    inverse.row[0][0] = r00;
    inverse.row[0][1] = r01;
    inverse.row[0][2] = r02;
    inverse.row[0][3] = -(r00 * translateX + r01 * translateY + r02 * translateZ);

    const float r10 = firstColumn[1];
    const float r12 = c * d - a * f;
    const float r11 = a * i - c * g;
    inverse.row[1][0] = r10;
    inverse.row[1][2] = r12;
    inverse.row[1][1] = r11;
    inverse.row[1][3] = -(r10 * translateX + r11 * translateY + r12 * translateZ);

    const float r20 = firstColumn[2];
    const float r21 = b * g - a * h;
    const float r22 = a * e - b * d;
    inverse.row[2][0] = r20;
    inverse.row[2][1] = r21;
    inverse.row[2][2] = r22;
    inverse.row[2][3] = -(r20 * translateX + r21 * translateY + r22 * translateZ);
    return inverse;
}
}   // namespace f4m_1428f9bb0

// @f4 0x1428f9e10
// ?invert@Matrix4x4@Umbra@@QEAAAEAV12@AEBV12@@Z
namespace f4m_1428f9e20 {
struct Matrix4 {
    float row[4][4];
};

extern const float DAT_142c48d60;
// The affine inverse takes the first three rows of each matrix at the same address.
extern Matrix4& Umbra_Matrix4x3_invert(Matrix4& inverse, const Matrix4& matrix);

Matrix4& Umbra_Matrix4x4_invert(Matrix4& inverse, const Matrix4& matrix)
{
    if (matrix.row[3][0] == 0.0f && matrix.row[3][1] == 0.0f &&
        matrix.row[3][2] == 0.0f && matrix.row[3][3] == DAT_142c48d60) {
        Umbra_Matrix4x3_invert(inverse, matrix);
        inverse.row[3][0] = 0.0f;
        inverse.row[3][1] = 0.0f;
        inverse.row[3][2] = 0.0f;
        inverse.row[3][3] = 1.0f;
        return inverse;
    }

    // Snapshot the input before writing cofactors so inversion can run in place.
    float row2[4];
    const float m30 = matrix.row[3][0];
    const float m31 = matrix.row[3][1];
    const float m32 = matrix.row[3][2];
    const float m33 = matrix.row[3][3];
    const float m00 = matrix.row[0][0];
    const float m01 = matrix.row[0][1];
    const float m02 = matrix.row[0][2];
    const float m03 = matrix.row[0][3];
    const float m10 = matrix.row[1][0];
    const float m11 = matrix.row[1][1];
    const float m12 = matrix.row[1][2];
    const float m13 = matrix.row[1][3];
    row2[0] = matrix.row[2][0];
    row2[1] = matrix.row[2][1];
    row2[2] = matrix.row[2][2];
    row2[3] = matrix.row[2][3];

    // Each minor is named by its pair of rows and pair of columns.
    const float det23_01 = row2[0] * m31 - row2[1] * m30;
    const float det23_02 = row2[0] * m32 - row2[2] * m30;
    const float det23_03 = row2[0] * m33 - row2[3] * m30;
    const float det23_12 = row2[1] * m32 - row2[2] * m31;
    const float det23_13 = row2[1] * m33 - row2[3] * m31;
    const float det23_23 = row2[2] * m33 - row2[3] * m32;

    inverse.row[0][0] = m11 * det23_23 - m12 * det23_13 + m13 * det23_12;
    inverse.row[1][0] = -(m10 * det23_23 - m12 * det23_03 + m13 * det23_02);
    inverse.row[2][0] = m10 * det23_13 - m11 * det23_03 + m13 * det23_01;
    inverse.row[3][0] = -(m10 * det23_12 - m11 * det23_02 + m12 * det23_01);

    inverse.row[0][1] = -(m01 * det23_23 - m02 * det23_13 + m03 * det23_12);
    inverse.row[1][1] = m00 * det23_23 - m02 * det23_03 + m03 * det23_02;
    inverse.row[2][1] = -(m00 * det23_13 - m01 * det23_03 + m03 * det23_01);
    inverse.row[3][1] = m00 * det23_12 - m01 * det23_02 + m02 * det23_01;

    const float det13_03 = m10 * m33 - m13 * m30;
    const float det13_01 = m10 * m31 - m11 * m30;
    const float det13_02 = m10 * m32 - m12 * m30;
    const float det13_12 = m11 * m32 - m12 * m31;
    const float det13_13 = m11 * m33 - m13 * m31;
    const float det13_23 = m12 * m33 - m13 * m32;

    inverse.row[0][2] = m01 * det13_23 - m02 * det13_13 + m03 * det13_12;
    inverse.row[1][2] = -(m00 * det13_23 - m02 * det13_03 + m03 * det13_02);
    inverse.row[2][2] = m00 * det13_13 - m01 * det13_03 + m03 * det13_01;
    inverse.row[3][2] = -(m00 * det13_12 - m01 * det13_02 + m02 * det13_01);

    const float det12_01 = m10 * row2[1] - m11 * row2[0];
    const float det12_02 = m10 * row2[2] - m12 * row2[0];
    const float det12_03 = m10 * row2[3] - m13 * row2[0];
    const float det12_12 = m11 * row2[2] - m12 * row2[1];
    const float det12_13 = m11 * row2[3] - m13 * row2[1];
    const float det12_23 = m12 * row2[3] - m13 * row2[2];

    inverse.row[0][3] = -(m01 * det12_23 - m02 * det12_13 + m03 * det12_12);
    inverse.row[1][3] = m00 * det12_23 - m02 * det12_03 + m03 * det12_02;
    inverse.row[2][3] = -(m00 * det12_13 - m01 * det12_03 + m03 * det12_01);
    inverse.row[3][3] = m00 * det12_12 - m01 * det12_02 + m02 * det12_01;

    const float det = m00 * inverse.row[0][0] + m01 * inverse.row[1][0]
                    + m02 * inverse.row[2][0] + m03 * inverse.row[3][0];
    if (det != 1.0f) {
        const float scale = 1.0f / det;
        inverse.row[0][0] *= scale;
        inverse.row[0][1] *= scale;
        inverse.row[0][2] *= scale;
        inverse.row[0][3] *= scale;
        inverse.row[1][0] *= scale;
        inverse.row[1][1] *= scale;
        inverse.row[1][2] *= scale;
        inverse.row[1][3] *= scale;
        inverse.row[2][0] *= scale;
        inverse.row[2][1] *= scale;
        inverse.row[2][2] *= scale;
        inverse.row[2][3] *= scale;
        inverse.row[3][0] *= scale;
        inverse.row[3][1] *= scale;
        inverse.row[3][2] *= scale;
        inverse.row[3][3] *= scale;
    }
    return inverse;
}
}   // namespace f4m_1428f9e20

// @f4 0x1428fa650
// ?invert@Matrix4x4@Umbra@@QEAAAEAV12@AEBVMatrix4x3@2@@Z
namespace f4m_1428fa660 {
struct Object_1428fa660 {
    char pad00[0x30];
    void* data;      // 30
    uint32_t count;  // 38
    float scale;     // 3C
};
void Umbra_Matrix4x3_invert(Object_1428fa660* object);

// Initializes through Umbra_Matrix4x3_invert, then clears the data with a scale of 1.
Object_1428fa660* Umbra_Matrix4x4_invert_2(Object_1428fa660* object)
{
    Umbra_Matrix4x3_invert(object);
    object->data = 0;
    object->count = 0;
    object->scale = 1.0f;
    return object;
}
}   // namespace f4m_1428fa660

// @f4 0x1428fa770
// ?isUniform@Matrix2x2@Umbra@@QEBA_NXZ
namespace f4m_1428fa780 {
namespace Umbra
{
class Vector2
{
 public:
    Vector2(float ax, float ay)
    {
        y = ay;
        x = ax;
    }

    float length() const
    {
        return sqrtf(lengthSqr());
    }

    float lengthSqr() const
    {
        return x * x + y * y;
    }

    float x;
    float y;
};

class Matrix2x2
{
 public:
    Vector2 getColumn(int i) const
    {
        return Vector2(m[0][i], m[1][i]);
    }

    bool isUniform() const;

    float m[2][2];
};

// src: PDB 1.10.155 0x1428fa780 (Umbra::Matrix2x2::isUniform)
bool Matrix2x2::isUniform() const
{
    double sx = getColumn(0).length();
    double sy = getColumn(1).length();
    return fabs(sx - sy) <= sx * 0.0001;
}
}
}   // namespace f4m_1428fa780

// @f4 0x1428fa7f0
// ?isUniform@Matrix3x3@Umbra@@QEBA_NXZ
namespace f4m_1428fa800 {
class NiMatrix3 {
public:
    float m_pEntry[3][3];
};

// Whether the three columns of the matrix have the same length within a relative tolerance (uniform scale).
bool Umbra_Matrix3x3_isUniform(const NiMatrix3& arMatrix) {
    double dLength0 = sqrtf(arMatrix.m_pEntry[0][0] * arMatrix.m_pEntry[0][0] + arMatrix.m_pEntry[1][0] * arMatrix.m_pEntry[1][0] + arMatrix.m_pEntry[2][0] * arMatrix.m_pEntry[2][0]);
    double dTolerance = dLength0 * 1.0e-4;
    double dLength1 = sqrtf(arMatrix.m_pEntry[0][1] * arMatrix.m_pEntry[0][1] + arMatrix.m_pEntry[1][1] * arMatrix.m_pEntry[1][1] + arMatrix.m_pEntry[2][1] * arMatrix.m_pEntry[2][1]);
    if (dTolerance >= fabs(dLength0 - dLength1)) {
        double dLength2 = sqrtf(arMatrix.m_pEntry[0][2] * arMatrix.m_pEntry[0][2] + arMatrix.m_pEntry[1][2] * arMatrix.m_pEntry[1][2] + arMatrix.m_pEntry[2][2] * arMatrix.m_pEntry[2][2]);
        if (dTolerance >= fabs(dLength0 - dLength2))
            return true;
    }
    return false;
}
}   // namespace f4m_1428fa800

// @f4 0x1428fa8f0
// ?isUniform@Matrix4x3@Umbra@@QEBA_NXZ
namespace f4m_1428fa900 {
namespace Umbra
{
class Vector3
{
 public:
    Vector3()
    {
    }

    Vector3(float ax, float ay, float az)
    {
        z = az;
        y = ay;
        x = ax;
    }

    float length() const
    {
        return sqrtf(lengthSqr());
    }

    float lengthSqr() const
    {
        return x * x + y * y + z * z;
    }

    float x;
    float y;
    float z;
};

class Matrix4x3
{
 public:
    Vector3 getColumn(int i) const
    {
        return Vector3(m[0][i], m[1][i], m[2][i]);
    }

    bool isUniform() const;

    float m[3][4];
};

// src: PDB 1.10.155 0x1428fa900 (Umbra::Matrix4x3::isUniform)
bool Matrix4x3::isUniform() const
{
    double sx = getColumn(0).length();
    double sy = getColumn(1).length();
    return fabs(sx - sy) <= sx * 0.0001 && fabs(sx - getColumn(2).length()) <= sx * 0.0001;
}
}
}   // namespace f4m_1428fa900

// @f4 0x1428fac90
// ?ortho@MatrixFactory@Umbra@@SA?AVMatrix4x4@2@MMMMMM@Z
namespace f4m_1428faca0 {
namespace Umbra
{
    class Vector4
    {
    public:
        float x;
        float y;
        float z;
        float w;

        Vector4(float inX, float inY, float inZ, float inW)
            : x(inX), y(inY), z(inZ), w(inW)
        {
        }
    };

    class Matrix4x4
    {
    public:
        float m[4][4];

        void setColumn(int col, const Vector4& v)
        {
            m[0][col] = v.x;
            m[1][col] = v.y;
            m[2][col] = v.z;
            m[3][col] = v.w;
        }
    };

    class MatrixFactory
    {
    public:
        static Matrix4x4 ortho(float left, float right, float bottom, float top, float zNear, float zFar);
    };

    // src: reasoned name (Umbra::MatrixFactory sibling of frustumLH at 0x1428f9170 and rotateX at 0x1428fb2d0)
    Matrix4x4 MatrixFactory::ortho(float left, float right, float bottom, float top, float zNear, float zFar)
    {
        Matrix4x4 result;
        result.setColumn(0, Vector4(2.0f / (right - left), 0.0f, 0.0f, 0.0f));
        result.setColumn(1, Vector4(0.0f, 2.0f / (top - bottom), 0.0f, 0.0f));
        result.setColumn(2, Vector4(0.0f, 0.0f, -2.0f / (zFar - zNear), 0.0f));
        result.setColumn(3, Vector4(-(left + right) / (right - left), -(bottom + top) / (top - bottom), -(zNear + zFar) / (zFar - zNear), -1.0f));
        return result;
    }
}
}   // namespace f4m_1428faca0

// @f4 0x1428fad90
// ?orthonormalBasis@MatrixFactory@Umbra@@SA?AVMatrix4x4@2@AEBVVector3@2@@Z
namespace f4m_1428fada0 {
struct Point3 {
  float x, y, z;
  Point3() {}
  Point3(float px, float py, float pz) : x(px), y(py), z(pz) {}
  float squaredLength() const { return x * x + y * y + z * z; }
  Point3 normalized() const {
    float inverse = 1.0f / sqrtf(squaredLength());
    return Point3(x * inverse, y * inverse, z * inverse);
  }
  Point3 cross(const Point3 &rhs) const {
    return Point3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                  x * rhs.y - y * rhs.x);
  }
};
struct Matrix4 {
  float elements[4][4];
};

Matrix4 Umbra_MatrixFactory_orthonormalBasis(const Point3 &direction) {
  Point3 forward = direction.normalized();
  float ax = fabsf(forward.x), ay = fabsf(forward.y), az = fabsf(forward.z);
  Point3 up;
  if (ax <= ay && ax <= az)
    up = Point3(0.0f, -forward.z, forward.y);
  else if (ay <= ax && ay <= az)
    up = Point3(-forward.z, 0.0f, forward.x);
  else
    up = Point3(-forward.y, forward.x, 0.0f);
  double square = up.y * up.y + up.x * up.x + up.z * up.z;
  if (square != 0.0) {
    double inverse = 1.0 / sqrt(square);
    up.x = static_cast<float>(up.x * inverse);
    up.y = static_cast<float>(up.y * inverse);
    up.z = static_cast<float>(up.z * inverse);
  }
  Point3 right = forward.cross(up).normalized();
  Matrix4 frame;
  frame.elements[0][0] = right.x;
  frame.elements[1][0] = right.y;
  frame.elements[2][0] = right.z;
  frame.elements[3][0] = 0.0f;
  frame.elements[0][1] = up.x;
  frame.elements[1][1] = up.y;
  frame.elements[2][1] = up.z;
  frame.elements[3][1] = 0.0f;
  frame.elements[0][2] = forward.x;
  frame.elements[1][2] = forward.y;
  frame.elements[2][2] = forward.z;
  frame.elements[3][2] = 0.0f;
  frame.elements[0][3] = 0.0f;
  frame.elements[1][3] = 0.0f;
  frame.elements[2][3] = 0.0f;
  frame.elements[3][3] = 1.0f;
  return frame;
}
}   // namespace f4m_1428fada0

// @f4 0x1428fb030
// ?rotate@MatrixFactory@Umbra@@SA?AVMatrix4x4@2@MMMM@Z
namespace f4m_1428fb040 {
struct Vector {
    float x, y, z;
    Vector(float x, float y, float z) : x(x), y(y), z(z) {}
};

struct Matrix4 {
    float m[4][4];
    void setAxis(unsigned column, const Vector& axis) {
        m[0][column] = axis.x;
        m[1][column] = axis.y;
        m[2][column] = axis.z;
    }

    Matrix4() {
        m[0][0] = 1.0f;
        m[0][1] = 0.0f;
        m[0][2] = 0.0f;
        m[0][3] = 0.0f;
        m[1][0] = 0.0f;
        m[1][1] = 1.0f;
        m[1][2] = 0.0f;
        m[1][3] = 0.0f;
        m[2][0] = 0.0f;
        m[2][1] = 0.0f;
        m[2][2] = 1.0f;
        m[2][3] = 0.0f;
        m[3][0] = 0.0f;
        m[3][1] = 0.0f;
        m[3][2] = 0.0f;
        m[3][3] = 1.0f;
    }
};

Matrix4 Umbra_MatrixFactory_rotate(float angle, float x, float y, float z) {
    Matrix4 result;
    if (angle == 0.0f || (x == 0.0f && y == 0.0f && z == 0.0f))
        return result;
    Vector axis(x, y, z);
    double squaredLength = x * x + y * y + z * z;
    if (squaredLength != 0.0) {
        double inverse = 1.0 / sqrt(squaredLength);
        axis.x = static_cast<float>(x * inverse);
        axis.y = static_cast<float>(y * inverse);
        axis.z = static_cast<float>(z * inverse);
    }
    float xy = axis.x * axis.y;
    float xz = axis.x * axis.z;
    float yz = axis.y * axis.z;
    const float c = cosf(angle);
    const float s = sinf(angle);
    const float t = 1.0f - c;
    float xx = axis.x * axis.x;
    float yy = axis.y * axis.y;
    float zz = axis.z * axis.z;
    result.setAxis(0, Vector(xx * t + c, t * xy + s * axis.z, t * xz - s * axis.y));
    result.setAxis(1, Vector(t * xy - s * axis.z, yy * t + c, t * yz + s * axis.x));
    result.setAxis(2, Vector(t * xz + s * axis.y, t * yz - s * axis.x, zz * t + c));
    result.m[0][3] = 0.0f;
    result.m[1][3] = 0.0f;
    result.m[2][3] = 0.0f;
    result.m[3][3] = 1.0f;
    return result;
}
}   // namespace f4m_1428fb040

// @f4 0x1428fb2c0
// ?rotateX@MatrixFactory@Umbra@@SA?AVMatrix4x3@2@M@Z
namespace f4m_1428fb2d0 {
namespace Umbra
{
class Matrix4x3
{
 public:
    Matrix4x3(float m00, float m01, float m02, float m03, float m10, float m11, float m12, float m13, float m20,
              float m21, float m22, float m23)
    {
        m[0][0] = m00;
        m[1][0] = m10;
        m[2][0] = m20;
        m[0][1] = m01;
        m[1][1] = m11;
        m[2][1] = m21;
        m[0][3] = m03;
        m[1][3] = m13;
        m[2][3] = m23;
        m[0][2] = m02;
        m[1][2] = m12;
        m[2][2] = m22;
    }

    float m[3][4];
};

class MatrixFactory
{
 public:
    static Matrix4x3 rotateX(float angle);
};

// src: PDB 1.10.155 0x1428fb2d0 (Umbra::MatrixFactory::rotateX)
Matrix4x3 MatrixFactory::rotateX(float angle)
{
    float s = sinf(angle);
    float c = cosf(angle);
    return Matrix4x3(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, c, s, 0.0f, 0.0f, -s, c, 0.0f);
}
}
}   // namespace f4m_1428fb2d0

// @f4 0x1428fb340
// ?rotateY@MatrixFactory@Umbra@@SA?AVMatrix4x3@2@M@Z
namespace f4m_1428fb350 {
// Umbra_MatrixFactory_rotateY: sets this 3x3 matrix (rows padded to four floats) to a rotation of a_angle
// radians about the Y axis. Returns the matrix.

struct PaddedMatrix3
{
    PaddedMatrix3* Umbra_MatrixFactory_rotateY(float a_angle);

    float m[3][4];
};

PaddedMatrix3* PaddedMatrix3::Umbra_MatrixFactory_rotateY(float a_angle)
{
    float s = sinf(a_angle);
    float c = cosf(a_angle);
    m[2][0] = s;
    m[0][3] = 0.0f;
    m[1][0] = 0.0f;
    m[2][3] = 0.0f;
    m[0][1] = 0.0f;
    m[2][1] = 0.0f;
    m[0][0] = c;
    m[2][2] = c;
    m[0][2] = -s;
    m[1][2] = 0.0f;
    m[1][3] = 0.0f;
    m[1][1] = 1.0f;
    return this;
}
}   // namespace f4m_1428fb350

// @f4 0x1428fb3b0
// ?rotateZ@MatrixFactory@Umbra@@SA?AVMatrix4x3@2@M@Z
namespace f4m_1428fb3c0 {
struct Rotation_1428fb3c0
{
    float m[12];
};

Rotation_1428fb3c0* Umbra_MatrixFactory_rotateZ(Rotation_1428fb3c0* r, float angle)
{
    float s = sinf(angle);
    float c = cosf(angle);
    r->m[4] = -s;
    r->m[1] = s;
    r->m[2] = r->m[3] = 0.0f;
    r->m[7] = r->m[8] = 0.0f;
    r->m[0] = c;
    r->m[5] = c;
    r->m[9] = 0.0f;
    r->m[6] = 0.0f;
    r->m[10] = 1.0f;
    r->m[11] = 0.0f;
    return r;
}
}   // namespace f4m_1428fb3c0

// @f4 0x1428fb670
// ?transform@Matrix3x3@Umbra@@QEBA?AVVector3@2@AEBV32@@Z
namespace f4m_1428fb680 {
struct Vector3
{
    float x, y, z;

    Vector3(float xValue, float yValue, float zValue)
        : x(xValue), y(yValue), z(zValue) {}
};

struct Matrix3
{
    Vector3 row0, row1, row2;
    Vector3 Umbra_Matrix3x3_transform(const Vector3& v) const;
};

Vector3 Matrix3::Umbra_Matrix3x3_transform(const Vector3& v) const
{
    return Vector3(
        row0.x * v.x + row0.y * v.y + row0.z * v.z,
        row1.x * v.x + row1.y * v.y + row1.z * v.z,
        row2.x * v.x + row2.y * v.y + row2.z * v.z);
}
}   // namespace f4m_1428fb680

// @f4 0x1428fb700
// ?transform@Matrix4x3@Umbra@@QEBA?AVVector3@2@AEBV32@@Z
namespace f4m_1428fb710 {
// Umbra math types.  // src: PDB 1.10.155
namespace Umbra {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Vector4 {
    float x;
    float y;
    float z;
    float w;
};

struct Matrix4x3 {
    Vector4 m[3];

    // Umbra::Matrix4x3::transform  // src: PDB 1.10.155
    Vector3 Umbra_Matrix4x3_transform(const Vector3& v) const;
};

// Transforms a point by the affine 4x3 matrix.  // src: PDB 1.10.155
Vector3 Matrix4x3::Umbra_Matrix4x3_transform(const Vector3& v) const
{
    Vector3 res;
    res.x = v.x * m[0].x + v.y * m[0].y + v.z * m[0].z + m[0].w;
    res.y = v.x * m[1].x + v.y * m[1].y + v.z * m[1].z + m[1].w;
    res.z = v.x * m[2].x + v.y * m[2].y + v.z * m[2].z + m[2].w;
    return res;
}
} // namespace Umbra
}   // namespace f4m_1428fb710

// @f4 0x1428fb7a0
// ?transform@Matrix4x4@Umbra@@QEBA?AVVector4@2@AEBV32@@Z
namespace f4m_1428fb7b0 {
struct Vector4
{
	Vector4() {}
	Vector4(float afX, float afY, float afZ, float afW) : x(afX), y(afY), z(afZ), w(afW) {}

	float x;
	float y;
	float z;
	float w;
};

struct Matrix4x4
{
	Vector4 Umbra_Matrix4x4_transform(const Vector4& arVector) const;

	float m[4][4];
};

// Transforms a 4-component vector by the matrix rows.
Vector4 Matrix4x4::Umbra_Matrix4x4_transform(const Vector4& arVector) const
{
	return Vector4(m[0][0] * arVector.x + m[0][1] * arVector.y + m[0][2] * arVector.z + m[0][3] * arVector.w,
		m[1][0] * arVector.x + m[1][1] * arVector.y + m[1][2] * arVector.z + m[1][3] * arVector.w,
		m[2][0] * arVector.x + m[2][1] * arVector.y + m[2][2] * arVector.z + m[2][3] * arVector.w,
		m[3][0] * arVector.x + m[3][1] * arVector.y + m[3][2] * arVector.z + m[3][3] * arVector.w);
}
}   // namespace f4m_1428fb7b0
