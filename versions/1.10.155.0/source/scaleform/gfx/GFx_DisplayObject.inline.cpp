// The inline functions and templates of headers that the original's compiler wrote out for GFx_DisplayObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_point3.h"
#include "scaleform/render/render_types2d.h"

template double const Scaleform::Alg::Abs<double>(double);
template void * Scaleform::NewOverrideBase<322>::operator new(unsigned __int64, Scaleform::MemAddressStub *);
template void * Scaleform::NewOverrideBase<322>::operator new(unsigned __int64, Scaleform::MemoryHeap *);
template Scaleform::Render::Rect<double> const & Scaleform::Render::Rect<double>::operator=(Scaleform::Render::Rect<double> const &);
template Scaleform::Render::Point<float> const & Scaleform::Render::Point<float>::operator+=(Scaleform::Render::Point<float> const &);
template Scaleform::Render::Point3<float> & Scaleform::Render::Point3<float>::Div(float, float, float);
template double Scaleform::Render::Rect<double>::Height() const;
template Scaleform::Render::Point<float> & Scaleform::Render::Point<float>::Offset(Scaleform::Render::Point<float> const &);
template Scaleform::Render::Point<float> & Scaleform::Render::Point<float>::Offset(float, float);
template Scaleform::Render::Matrix2x4<float> Scaleform::Render::Matrix2x4<float>::Rotation(float);
template float & Scaleform::Render::Matrix2x4<float>::Shx();
template float & Scaleform::Render::Matrix2x4<float>::Shy();
template float & Scaleform::Render::Matrix2x4<float>::Sx();
template float & Scaleform::Render::Matrix2x4<float>::Sy();
template double Scaleform::Render::Rect<double>::Width() const;
template float Scaleform::Render::Matrix2x4<float>::_cos(float);
template float Scaleform::Render::Matrix2x4<float>::_sin(float);
