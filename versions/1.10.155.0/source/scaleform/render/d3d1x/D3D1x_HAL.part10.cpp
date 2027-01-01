#include "f4_common.h"
#include <d3d11.h>
#include <string.h>
#include <new>

// @f4 0x142145c60
// Scaleform::Render::Matrix3x4<float>::Matrix3x4<float>   render_matrix3x4.h:123
namespace f4m_142145c70 {
void Render_Matrix3x4_MultiplyMatrix(void*);

void* Render_Matrix3x4_ctor(void* apArg1)
{
    Render_Matrix3x4_MultiplyMatrix(apArg1);
    return apArg1;
}
}   // namespace f4m_142145c70

// @f4 0x142145cf0
// Scaleform::Render::Matrix4x4<float>::Matrix4x4<float>   render_matrix4x4.h:133
namespace f4m_142145d00 {
void Render_Matrix4x4_MultiplyMatrix(void*);

void* Render_Matrix4x4_ctor(void* apArg1)
{
    Render_Matrix4x4_MultiplyMatrix(apArg1);
    return apArg1;
}
}   // namespace f4m_142145d00
