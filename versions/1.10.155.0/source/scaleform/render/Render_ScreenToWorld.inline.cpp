// The inline functions and templates of headers that the original's compiler wrote out for Render_ScreenToWorld.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "scaleform/render/render_matrix3x4.h"
#include "scaleform/render/render_matrix4x4.h"

template Scaleform::Render::Matrix4x4<float>::Matrix4x4(Scaleform::Render::Matrix3x4<float> const &);
template Scaleform::Render::Matrix4x4<float>::Matrix4x4(float, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float);
template float & Scaleform::Render::Matrix4x4<float>::Tx();
template float const & Scaleform::Render::Matrix4x4<float>::Tx() const;
template float & Scaleform::Render::Matrix4x4<float>::Ty();
template float const & Scaleform::Render::Matrix4x4<float>::Ty() const;
template float & Scaleform::Render::Matrix4x4<float>::Tz();
template float const & Scaleform::Render::Matrix4x4<float>::Tz() const;
