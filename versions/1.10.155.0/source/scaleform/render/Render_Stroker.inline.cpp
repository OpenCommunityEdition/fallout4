// The inline functions and templates of headers that the original's compiler wrote out for Render_Stroker.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) StrokePath; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) StrokeVertex; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Stroker; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) StrokeSorter; } }

#include "scaleform/kernel/sf_alg.h"
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_math2d.h"
#include "scaleform/render/render_stroker.h"

template unsigned __int64 Scaleform::Alg::LowerBound<Scaleform::Render::ArrayUnsafe<Scaleform::Render::StrokeSorter::SortedPathType>, Scaleform::Render::StrokeSorter::SortedPathType, bool (*)(Scaleform::Render::StrokeSorter::SortedPathType const &, Scaleform::Render::StrokeSorter::SortedPathType const &)>(Scaleform::Render::ArrayUnsafe<Scaleform::Render::StrokeSorter::SortedPathType> const &, Scaleform::Render::StrokeSorter::SortedPathType const &, bool (*)(Scaleform::Render::StrokeSorter::SortedPathType const &, Scaleform::Render::StrokeSorter::SortedPathType const &));
template unsigned __int64 Scaleform::Alg::LowerBoundSliced<Scaleform::Render::ArrayUnsafe<Scaleform::Render::StrokeSorter::SortedPathType>, Scaleform::Render::StrokeSorter::SortedPathType, bool (*)(Scaleform::Render::StrokeSorter::SortedPathType const &, Scaleform::Render::StrokeSorter::SortedPathType const &)>(Scaleform::Render::ArrayUnsafe<Scaleform::Render::StrokeSorter::SortedPathType> const &, unsigned __int64, unsigned __int64, Scaleform::Render::StrokeSorter::SortedPathType const &, bool (*)(Scaleform::Render::StrokeSorter::SortedPathType const &, Scaleform::Render::StrokeSorter::SortedPathType const &));
template void Scaleform::Alg::QuickSort<Scaleform::Render::ArrayUnsafe<Scaleform::Render::StrokeSorter::SortedPathType>, bool (*)(Scaleform::Render::StrokeSorter::SortedPathType const &, Scaleform::Render::StrokeSorter::SortedPathType const &)>(Scaleform::Render::ArrayUnsafe<Scaleform::Render::StrokeSorter::SortedPathType> &, bool (*)(Scaleform::Render::StrokeSorter::SortedPathType const &, Scaleform::Render::StrokeSorter::SortedPathType const &));
template void Scaleform::Alg::QuickSortSliced<Scaleform::Render::ArrayUnsafe<Scaleform::Render::StrokeSorter::SortedPathType>, bool (*)(Scaleform::Render::StrokeSorter::SortedPathType const &, Scaleform::Render::StrokeSorter::SortedPathType const &)>(Scaleform::Render::ArrayUnsafe<Scaleform::Render::StrokeSorter::SortedPathType> &, unsigned __int64, unsigned __int64, bool (*)(Scaleform::Render::StrokeSorter::SortedPathType const &, Scaleform::Render::StrokeSorter::SortedPathType const &));
template void Scaleform::Alg::Swap<Scaleform::Render::StrokeSorter::SortedPathType>(Scaleform::Render::StrokeSorter::SortedPathType &, Scaleform::Render::StrokeSorter::SortedPathType &);
template Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::PathType, 4, 16>::ArrayPaged(Scaleform::Render::LinearHeap *);
template Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeVertex, 4, 16>::ArrayPaged(Scaleform::Render::LinearHeap *);
template Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::VertexType, 4, 16>::ArrayPaged(Scaleform::Render::LinearHeap *);
template Scaleform::Render::ArrayUnsafe<Scaleform::Render::StrokeSorter::SortedPathType>::ArrayUnsafe(Scaleform::Render::LinearHeap *);
template Scaleform::Render::StrokeSorter::PathType & Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::PathType, 4, 16>::operator[](unsigned __int64);
template Scaleform::Render::StrokeVertex & Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeVertex, 4, 16>::operator[](unsigned __int64);
template Scaleform::Render::StrokeVertex const & Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeVertex, 4, 16>::operator[](unsigned __int64) const;
template Scaleform::Render::StrokeSorter::VertexType & Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::VertexType, 4, 16>::operator[](unsigned __int64);
template Scaleform::Render::StrokeSorter::SortedPathType & Scaleform::Render::ArrayUnsafe<Scaleform::Render::StrokeSorter::SortedPathType>::operator[](unsigned __int64);
template Scaleform::Render::StrokeSorter::SortedPathType const & Scaleform::Render::ArrayUnsafe<Scaleform::Render::StrokeSorter::SortedPathType>::operator[](unsigned __int64) const;
template Scaleform::Render::StrokeSorter::PathType & Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::PathType, 4, 16>::Back();
template Scaleform::Render::StrokeVertex & Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeVertex, 4, 16>::Back();
template Scaleform::Render::StrokeVertex const & Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeVertex, 4, 16>::Back() const;
template Scaleform::Render::StrokeSorter::VertexType & Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::VertexType, 4, 16>::Back();
template Scaleform::Render::StrokeSorter::VertexType const & Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::VertexType, 4, 16>::Back() const;
template void Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeVertex, 4, 16>::Clear();
template void Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::PathType, 4, 16>::ClearAndRelease();
template void Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeVertex, 4, 16>::ClearAndRelease();
template void Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::VertexType, 4, 16>::ClearAndRelease();
template void Scaleform::Render::ArrayUnsafe<Scaleform::Render::StrokeSorter::SortedPathType>::ClearAndRelease();
template void Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::VertexType, 4, 16>::CutAt(unsigned __int64);
template unsigned __int64 Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeVertex, 4, 16>::GetSize() const;
template unsigned __int64 Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::VertexType, 4, 16>::GetSize() const;
template unsigned __int64 Scaleform::Render::ArrayUnsafe<Scaleform::Render::StrokeSorter::SortedPathType>::GetSize() const;
template void Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::PathType, 4, 16>::PopBack();
template void Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeVertex, 4, 16>::PopBack();
template void Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::PathType, 4, 16>::PushBack(Scaleform::Render::StrokeSorter::PathType const &);
template void Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeVertex, 4, 16>::PushBack(Scaleform::Render::StrokeVertex const &);
template void Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::VertexType, 4, 16>::PushBack(Scaleform::Render::StrokeSorter::VertexType const &);
template void Scaleform::Render::ArrayUnsafe<Scaleform::Render::StrokeSorter::SortedPathType>::Resize(unsigned __int64);
template void Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::PathType, 4, 16>::allocPage(unsigned __int64);
template void Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeVertex, 4, 16>::allocPage(unsigned __int64);
template void Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::VertexType, 4, 16>::allocPage(unsigned __int64);
template Scaleform::Render::StrokeSorter::PathType * Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::PathType, 4, 16>::dataPtr();
template Scaleform::Render::StrokeVertex * Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeVertex, 4, 16>::dataPtr();
template Scaleform::Render::StrokeSorter::VertexType * Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::VertexType, 4, 16>::dataPtr();
