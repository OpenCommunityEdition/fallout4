#include "f4_common.h"
#include <math.h>
#include <new>
#include <string.h>
#include <float.h>
#include <xmmintrin.h>

// @f4 0x1421e45c0
// Scaleform::Render::Matrix2x4<float>::AppendRotation   render_matrix2x4.h:689
namespace f4m_1421e45d0 {
namespace Scaleform {
namespace Render {

template <class T>
struct Matrix2x4Data
{
    T M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    Matrix2x4& AppendRotation(T radians);
    Matrix2x4& Append(const Matrix2x4& m);
};

// src: PC_PDB_2019 0x1421e45d0
template <>
Matrix2x4<float>& Matrix2x4<float>::AppendRotation(float radians)
{
    float c = cosf(radians);
    float s = sinf(radians);
    Matrix2x4<float> m;
    m.M[0][0] = c;
    m.M[0][1] = -s;
    m.M[0][2] = 0;
    m.M[0][3] = 0;
    m.M[1][0] = s;
    m.M[1][1] = c;
    m.M[1][2] = 0;
    m.M[1][3] = 0;
    return Append(m);
}
}
}
}   // namespace f4m_1421e45d0
