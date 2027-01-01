// The inline functions and templates of headers that the original's compiler wrote out for Render_Hairliner.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) Hairliner; } }

#include <new>
#include "scaleform/kernel/sf_alg.h"
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_hairliner.h"
#include "scaleform/render/render_math2d.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned __int64 Scaleform::Alg::LowerBound<Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::FanEdgeType, 4, 16>, unsigned int, bool (*)(Scaleform::Render::Hairliner::FanEdgeType const &, unsigned int)>(Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::FanEdgeType, 4, 16> const &, unsigned int const &, bool (*)(Scaleform::Render::Hairliner::FanEdgeType const &, unsigned int));
template unsigned __int64 Scaleform::Alg::LowerBoundSliced<Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::FanEdgeType, 4, 16>, unsigned int, bool (*)(Scaleform::Render::Hairliner::FanEdgeType const &, unsigned int)>(Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::FanEdgeType, 4, 16> const &, unsigned __int64, unsigned __int64, unsigned int const &, bool (*)(Scaleform::Render::Hairliner::FanEdgeType const &, unsigned int));
template void Scaleform::Alg::QuickSort<Scaleform::Render::ArrayPaged<unsigned int, 4, 16>, Scaleform::Render::Hairliner::CmpScanbeams>(Scaleform::Render::ArrayPaged<unsigned int, 4, 16> &, Scaleform::Render::Hairliner::CmpScanbeams);
template void Scaleform::Alg::QuickSort<Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::MonoChainType *, 4, 8>, bool (*)(Scaleform::Render::Hairliner::MonoChainType const *, Scaleform::Render::Hairliner::MonoChainType const *)>(Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::MonoChainType *, 4, 8> &, bool (*)(Scaleform::Render::Hairliner::MonoChainType const *, Scaleform::Render::Hairliner::MonoChainType const *));
template void Scaleform::Alg::QuickSort<Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::FanEdgeType, 4, 16>, bool (*)(Scaleform::Render::Hairliner::FanEdgeType const &, Scaleform::Render::Hairliner::FanEdgeType const &)>(Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::FanEdgeType, 4, 16> &, bool (*)(Scaleform::Render::Hairliner::FanEdgeType const &, Scaleform::Render::Hairliner::FanEdgeType const &));
template void Scaleform::Alg::QuickSort<Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::HorizontalEdgeType, 2, 4>, bool (*)(Scaleform::Render::Hairliner::HorizontalEdgeType const &, Scaleform::Render::Hairliner::HorizontalEdgeType const &)>(Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::HorizontalEdgeType, 2, 4> &, bool (*)(Scaleform::Render::Hairliner::HorizontalEdgeType const &, Scaleform::Render::Hairliner::HorizontalEdgeType const &));
template void Scaleform::Alg::QuickSortSliced<Scaleform::Render::ArrayPaged<unsigned int, 4, 16>, Scaleform::Render::Hairliner::CmpScanbeams>(Scaleform::Render::ArrayPaged<unsigned int, 4, 16> &, unsigned __int64, unsigned __int64, Scaleform::Render::Hairliner::CmpScanbeams);
template void Scaleform::Alg::QuickSortSliced<Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::MonoChainType *, 4, 8>, bool (*)(Scaleform::Render::Hairliner::MonoChainType const *, Scaleform::Render::Hairliner::MonoChainType const *)>(Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::MonoChainType *, 4, 8> &, unsigned __int64, unsigned __int64, bool (*)(Scaleform::Render::Hairliner::MonoChainType const *, Scaleform::Render::Hairliner::MonoChainType const *));
template void Scaleform::Alg::QuickSortSliced<Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::FanEdgeType, 4, 16>, bool (*)(Scaleform::Render::Hairliner::FanEdgeType const &, Scaleform::Render::Hairliner::FanEdgeType const &)>(Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::FanEdgeType, 4, 16> &, unsigned __int64, unsigned __int64, bool (*)(Scaleform::Render::Hairliner::FanEdgeType const &, Scaleform::Render::Hairliner::FanEdgeType const &));
template void Scaleform::Alg::QuickSortSliced<Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::HorizontalEdgeType, 2, 4>, bool (*)(Scaleform::Render::Hairliner::HorizontalEdgeType const &, Scaleform::Render::Hairliner::HorizontalEdgeType const &)>(Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::HorizontalEdgeType, 2, 4> &, unsigned __int64, unsigned __int64, bool (*)(Scaleform::Render::Hairliner::HorizontalEdgeType const &, Scaleform::Render::Hairliner::HorizontalEdgeType const &));
template void Scaleform::Alg::Swap<Scaleform::Render::Hairliner::MonoChainType *>(Scaleform::Render::Hairliner::MonoChainType *&, Scaleform::Render::Hairliner::MonoChainType *&);
template void Scaleform::Alg::Swap<Scaleform::Render::Hairliner::FanEdgeType>(Scaleform::Render::Hairliner::FanEdgeType &, Scaleform::Render::Hairliner::FanEdgeType &);
template void Scaleform::Alg::Swap<Scaleform::Render::Hairliner::HorizontalEdgeType>(Scaleform::Render::Hairliner::HorizontalEdgeType &, Scaleform::Render::Hairliner::HorizontalEdgeType &);
template Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::MonoChainType *, 4, 8>::ArrayPaged(Scaleform::Render::LinearHeap *);
template Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::FanEdgeType, 4, 16>::ArrayPaged(Scaleform::Render::LinearHeap *);
template Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::HorizontalEdgeType, 2, 4>::ArrayPaged(Scaleform::Render::LinearHeap *);
template Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::IntersectionType, 4, 4>::ArrayPaged(Scaleform::Render::LinearHeap *);
template Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::MonoChainType, 4, 8>::ArrayPaged(Scaleform::Render::LinearHeap *);
template Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::OutVertexType, 4, 16>::ArrayPaged(Scaleform::Render::LinearHeap *);
template Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::PathType, 4, 4>::ArrayPaged(Scaleform::Render::LinearHeap *);
template Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::SrcEdgeType, 4, 16>::ArrayPaged(Scaleform::Render::LinearHeap *);
template Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::SrcVertexType, 4, 16>::ArrayPaged(Scaleform::Render::LinearHeap *);
template Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::TriangleType, 4, 16>::ArrayPaged(Scaleform::Render::LinearHeap *);
template Scaleform::Render::Hairliner::MonoChainType *& Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::MonoChainType *, 4, 8>::operator[](unsigned __int64);
template Scaleform::Render::Hairliner::MonoChainType *const & Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::MonoChainType *, 4, 8>::operator[](unsigned __int64) const;
template Scaleform::Render::Hairliner::FanEdgeType & Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::FanEdgeType, 4, 16>::operator[](unsigned __int64);
template Scaleform::Render::Hairliner::FanEdgeType const & Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::FanEdgeType, 4, 16>::operator[](unsigned __int64) const;
template Scaleform::Render::Hairliner::HorizontalEdgeType & Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::HorizontalEdgeType, 2, 4>::operator[](unsigned __int64);
template Scaleform::Render::Hairliner::IntersectionType & Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::IntersectionType, 4, 4>::operator[](unsigned __int64);
template Scaleform::Render::Hairliner::MonoChainType & Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::MonoChainType, 4, 8>::operator[](unsigned __int64);
template Scaleform::Render::Hairliner::OutVertexType & Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::OutVertexType, 4, 16>::operator[](unsigned __int64);
template Scaleform::Render::Hairliner::OutVertexType const & Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::OutVertexType, 4, 16>::operator[](unsigned __int64) const;
template Scaleform::Render::Hairliner::PathType & Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::PathType, 4, 4>::operator[](unsigned __int64);
template Scaleform::Render::Hairliner::SrcEdgeType & Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::SrcEdgeType, 4, 16>::operator[](unsigned __int64);
template Scaleform::Render::Hairliner::SrcVertexType & Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::SrcVertexType, 4, 16>::operator[](unsigned __int64);
template Scaleform::Render::Hairliner::SrcVertexType const & Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::SrcVertexType, 4, 16>::operator[](unsigned __int64) const;
template Scaleform::Render::Hairliner::TriangleType const & Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::TriangleType, 4, 16>::operator[](unsigned __int64) const;
template struct Emit<bool (Scaleform::Render::Hairliner::CmpScanbeams::*)(unsigned int, unsigned int) const, &Scaleform::Render::Hairliner::CmpScanbeams::operator()>;
template unsigned int & Scaleform::Render::ArrayPaged<unsigned int, 4, 16>::Back();
template Scaleform::Render::Hairliner::SrcEdgeType & Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::SrcEdgeType, 4, 16>::Back();
template Scaleform::Render::Hairliner::SrcVertexType const & Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::SrcVertexType, 4, 16>::Back() const;
template void Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::MonoChainType *, 4, 8>::Clear();
template void Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::IntersectionType, 4, 4>::Clear();
template void Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::TriangleType, 4, 16>::Clear();
template void Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::MonoChainType *, 4, 8>::ClearAndRelease();
template void Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::FanEdgeType, 4, 16>::ClearAndRelease();
template void Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::HorizontalEdgeType, 2, 4>::ClearAndRelease();
template void Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::IntersectionType, 4, 4>::ClearAndRelease();
template void Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::MonoChainType, 4, 8>::ClearAndRelease();
template void Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::OutVertexType, 4, 16>::ClearAndRelease();
template void Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::PathType, 4, 4>::ClearAndRelease();
template void Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::SrcEdgeType, 4, 16>::ClearAndRelease();
template void Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::SrcVertexType, 4, 16>::ClearAndRelease();
template void Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::TriangleType, 4, 16>::ClearAndRelease();
template void Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::MonoChainType *, 4, 8>::CutAt(unsigned __int64);
template void Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::FanEdgeType, 4, 16>::CutAt(unsigned __int64);
template void Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::SrcVertexType, 4, 16>::CutAt(unsigned __int64);
template unsigned __int64 Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::MonoChainType *, 4, 8>::GetSize() const;
template unsigned __int64 Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::FanEdgeType, 4, 16>::GetSize() const;
template unsigned __int64 Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::HorizontalEdgeType, 2, 4>::GetSize() const;
template unsigned __int64 Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::IntersectionType, 4, 4>::GetSize() const;
template unsigned __int64 Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::MonoChainType, 4, 8>::GetSize() const;
template unsigned __int64 Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::OutVertexType, 4, 16>::GetSize() const;
template unsigned __int64 Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::PathType, 4, 4>::GetSize() const;
template unsigned __int64 Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::SrcEdgeType, 4, 16>::GetSize() const;
template unsigned __int64 Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::SrcVertexType, 4, 16>::GetSize() const;
template unsigned __int64 Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::TriangleType, 4, 16>::GetSize() const;
template void Scaleform::Render::ArrayPaged<unsigned int, 4, 16>::PopBack();
template void Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::MonoChainType *, 4, 8>::PushBack(Scaleform::Render::Hairliner::MonoChainType *const &);
template void Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::FanEdgeType, 4, 16>::PushBack(Scaleform::Render::Hairliner::FanEdgeType const &);
template void Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::HorizontalEdgeType, 2, 4>::PushBack(Scaleform::Render::Hairliner::HorizontalEdgeType const &);
template void Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::IntersectionType, 4, 4>::PushBack(Scaleform::Render::Hairliner::IntersectionType const &);
template void Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::MonoChainType, 4, 8>::PushBack(Scaleform::Render::Hairliner::MonoChainType const &);
template void Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::OutVertexType, 4, 16>::PushBack(Scaleform::Render::Hairliner::OutVertexType const &);
template void Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::PathType, 4, 4>::PushBack(Scaleform::Render::Hairliner::PathType const &);
template void Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::SrcEdgeType, 4, 16>::PushBack(Scaleform::Render::Hairliner::SrcEdgeType const &);
template void Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::SrcVertexType, 4, 16>::PushBack(Scaleform::Render::Hairliner::SrcVertexType const &);
template void Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::TriangleType, 4, 16>::PushBack(Scaleform::Render::Hairliner::TriangleType const &);
template void Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::MonoChainType *, 4, 8>::allocPage(unsigned __int64);
template void Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::FanEdgeType, 4, 16>::allocPage(unsigned __int64);
template void Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::HorizontalEdgeType, 2, 4>::allocPage(unsigned __int64);
template void Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::IntersectionType, 4, 4>::allocPage(unsigned __int64);
template void Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::MonoChainType, 4, 8>::allocPage(unsigned __int64);
template void Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::OutVertexType, 4, 16>::allocPage(unsigned __int64);
template void Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::PathType, 4, 4>::allocPage(unsigned __int64);
template void Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::SrcEdgeType, 4, 16>::allocPage(unsigned __int64);
template void Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::SrcVertexType, 4, 16>::allocPage(unsigned __int64);
template void Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::TriangleType, 4, 16>::allocPage(unsigned __int64);
template Scaleform::Render::Hairliner::MonoChainType ** Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::MonoChainType *, 4, 8>::dataPtr();
template Scaleform::Render::Hairliner::FanEdgeType * Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::FanEdgeType, 4, 16>::dataPtr();
template Scaleform::Render::Hairliner::HorizontalEdgeType * Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::HorizontalEdgeType, 2, 4>::dataPtr();
template Scaleform::Render::Hairliner::IntersectionType * Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::IntersectionType, 4, 4>::dataPtr();
template Scaleform::Render::Hairliner::MonoChainType * Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::MonoChainType, 4, 8>::dataPtr();
template Scaleform::Render::Hairliner::OutVertexType * Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::OutVertexType, 4, 16>::dataPtr();
template Scaleform::Render::Hairliner::PathType * Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::PathType, 4, 4>::dataPtr();
template Scaleform::Render::Hairliner::SrcEdgeType * Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::SrcEdgeType, 4, 16>::dataPtr();
template Scaleform::Render::Hairliner::SrcVertexType * Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::SrcVertexType, 4, 16>::dataPtr();
template Scaleform::Render::Hairliner::TriangleType * Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::TriangleType, 4, 16>::dataPtr();

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, const Scaleform::Render::ArrayPaged<Scaleform::Render::Hairliner::SrcVertexType, 4, 16> & a0) { ::new (p) Scaleform::Render::Hairliner::CmpScanbeams(a0); }
#pragma inline_depth()
