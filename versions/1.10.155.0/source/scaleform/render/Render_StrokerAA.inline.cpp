// The inline functions and templates of headers that the original's compiler wrote out for Render_StrokerAA.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { struct __declspec(dllexport) StrokeVertex; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) StrokerAA; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) StrokePath; } }

#include <new>
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_stroker.h"
#include "scaleform/render/render_strokeraa.h"

template Scaleform::Render::ArrayPaged<Scaleform::Render::StrokerAA::TriangleType, 4, 16>::ArrayPaged(Scaleform::Render::LinearHeap *);
template Scaleform::Render::ArrayPaged<Scaleform::Render::StrokerAA::VertexType, 4, 16>::ArrayPaged(Scaleform::Render::LinearHeap *);
template Scaleform::Render::StrokerAA::TriangleType & Scaleform::Render::ArrayPaged<Scaleform::Render::StrokerAA::TriangleType, 4, 16>::operator[](unsigned __int64);
template Scaleform::Render::StrokerAA::TriangleType const & Scaleform::Render::ArrayPaged<Scaleform::Render::StrokerAA::TriangleType, 4, 16>::operator[](unsigned __int64) const;
template Scaleform::Render::StrokerAA::VertexType & Scaleform::Render::ArrayPaged<Scaleform::Render::StrokerAA::VertexType, 4, 16>::operator[](unsigned __int64);
template Scaleform::Render::StrokerAA::VertexType const & Scaleform::Render::ArrayPaged<Scaleform::Render::StrokerAA::VertexType, 4, 16>::operator[](unsigned __int64) const;
template void Scaleform::Render::ArrayPaged<Scaleform::Render::StrokerAA::TriangleType, 4, 16>::ClearAndRelease();
template void Scaleform::Render::ArrayPaged<Scaleform::Render::StrokerAA::VertexType, 4, 16>::ClearAndRelease();
template unsigned __int64 Scaleform::Render::ArrayPaged<Scaleform::Render::StrokerAA::TriangleType, 4, 16>::GetSize() const;
template unsigned __int64 Scaleform::Render::ArrayPaged<Scaleform::Render::StrokerAA::VertexType, 4, 16>::GetSize() const;
template void Scaleform::Render::ArrayPaged<Scaleform::Render::StrokerAA::TriangleType, 4, 16>::PushBack(Scaleform::Render::StrokerAA::TriangleType const &);
template void Scaleform::Render::ArrayPaged<Scaleform::Render::StrokerAA::VertexType, 4, 16>::PushBack(Scaleform::Render::StrokerAA::VertexType const &);
template void Scaleform::Render::ArrayPaged<Scaleform::Render::StrokerAA::TriangleType, 4, 16>::allocPage(unsigned __int64);
template void Scaleform::Render::ArrayPaged<Scaleform::Render::StrokerAA::VertexType, 4, 16>::allocPage(unsigned __int64);
template Scaleform::Render::StrokerAA::TriangleType * Scaleform::Render::ArrayPaged<Scaleform::Render::StrokerAA::TriangleType, 4, 16>::dataPtr();
template Scaleform::Render::StrokerAA::VertexType * Scaleform::Render::ArrayPaged<Scaleform::Render::StrokerAA::VertexType, 4, 16>::dataPtr();

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) Scaleform::Render::StrokerAA::JoinParamType(); }
void EmitCall2(void *p, float a0, float a1, unsigned int a2, unsigned int a3) { ::new (p) Scaleform::Render::StrokerAA::VertexType(a0, a1, a2, a3); }
void EmitCall3(void *p) { ::new (p) Scaleform::Render::StrokerAA::WidthsType(); }
#pragma inline_depth()
