// The inline functions and templates of headers that the original's compiler wrote out for Render_HitTest.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) VertexPath; } }

#include "scaleform/kernel/sf_alg.h"
#include "scaleform/kernel/sf_arraystaticbuff.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_hittest.h"
#include "scaleform/render/render_hittest.local.h"
#include "scaleform/render/render_tessdefs.h"

template void Scaleform::Alg::Swap<Scaleform::Render::VertexBasic>(Scaleform::Render::VertexBasic &, Scaleform::Render::VertexBasic &);
template Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Math2D::QuadCoord, 32, 2>::ArrayStaticBuffPOD(Scaleform::MemoryHeap *);
template Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Math2D::QuadCoord, 32, 2>::~ArrayStaticBuffPOD();
template Scaleform::Render::PathBasic const & Scaleform::Render::ArrayPaged<Scaleform::Render::PathBasic, 2, 4>::operator[](unsigned __int64) const;
template Scaleform::Render::Math2D::QuadCoord const & Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Math2D::QuadCoord, 32, 2>::operator[](unsigned __int64) const;
template void Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Math2D::QuadCoord, 32, 2>::Clear();
template unsigned __int64 Scaleform::Render::ArrayPaged<Scaleform::Render::PathBasic, 2, 4>::GetSize() const;
template unsigned __int64 Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Math2D::QuadCoord, 32, 2>::GetSize() const;
