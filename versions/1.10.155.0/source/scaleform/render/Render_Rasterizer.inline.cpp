// The inline functions and templates of headers that the original's compiler wrote out for Render_Rasterizer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) Rasterizer; } }

#include "scaleform/kernel/sf_alg.h"
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_rasterizer.h"

template void Scaleform::Alg::QuickSort<Scaleform::Alg::ArrayAdaptor<Scaleform::Render::Rasterizer::Cell *>, bool (*)(Scaleform::Render::Rasterizer::Cell const *, Scaleform::Render::Rasterizer::Cell const *)>(Scaleform::Alg::ArrayAdaptor<Scaleform::Render::Rasterizer::Cell *> &, bool (*)(Scaleform::Render::Rasterizer::Cell const *, Scaleform::Render::Rasterizer::Cell const *));
template void Scaleform::Alg::QuickSortSliced<Scaleform::Alg::ArrayAdaptor<Scaleform::Render::Rasterizer::Cell *>, bool (*)(Scaleform::Render::Rasterizer::Cell const *, Scaleform::Render::Rasterizer::Cell const *)>(Scaleform::Alg::ArrayAdaptor<Scaleform::Render::Rasterizer::Cell *> &, unsigned __int64, unsigned __int64, bool (*)(Scaleform::Render::Rasterizer::Cell const *, Scaleform::Render::Rasterizer::Cell const *));
template void Scaleform::Alg::Swap<Scaleform::Render::Rasterizer::Cell *>(Scaleform::Render::Rasterizer::Cell *&, Scaleform::Render::Rasterizer::Cell *&);
template Scaleform::Alg::ArrayAdaptor<Scaleform::Render::Rasterizer::Cell *>::ArrayAdaptor(Scaleform::Render::Rasterizer::Cell **, unsigned __int64);
template Scaleform::Render::ArrayPaged<Scaleform::Render::Rasterizer::Cell, 4, 16>::ArrayPaged(Scaleform::Render::LinearHeap *);
template Scaleform::Render::ArrayUnsafe<Scaleform::Render::Rasterizer::Cell *>::ArrayUnsafe(Scaleform::Render::LinearHeap *);
template Scaleform::Render::ArrayUnsafe<Scaleform::Render::Rasterizer::SortedY>::ArrayUnsafe(Scaleform::Render::LinearHeap *);
template Scaleform::Render::Rasterizer::Cell *& Scaleform::Alg::ArrayAdaptor<Scaleform::Render::Rasterizer::Cell *>::operator[](unsigned __int64);
template Scaleform::Render::Rasterizer::Cell & Scaleform::Render::ArrayPaged<Scaleform::Render::Rasterizer::Cell, 4, 16>::operator[](unsigned __int64);
template Scaleform::Render::Rasterizer::Cell *& Scaleform::Render::ArrayUnsafe<Scaleform::Render::Rasterizer::Cell *>::operator[](unsigned __int64);
template Scaleform::Render::Rasterizer::Cell *const & Scaleform::Render::ArrayUnsafe<Scaleform::Render::Rasterizer::Cell *>::operator[](unsigned __int64) const;
template Scaleform::Render::Rasterizer::SortedY & Scaleform::Render::ArrayUnsafe<Scaleform::Render::Rasterizer::SortedY>::operator[](unsigned __int64);
template Scaleform::Render::Rasterizer::SortedY const & Scaleform::Render::ArrayUnsafe<Scaleform::Render::Rasterizer::SortedY>::operator[](unsigned __int64) const;
template void Scaleform::Render::ArrayPaged<Scaleform::Render::Rasterizer::Cell, 4, 16>::ClearAndRelease();
template void Scaleform::Render::ArrayUnsafe<Scaleform::Render::Rasterizer::Cell *>::ClearAndRelease();
template void Scaleform::Render::ArrayUnsafe<Scaleform::Render::Rasterizer::SortedY>::ClearAndRelease();
template unsigned __int64 Scaleform::Alg::ArrayAdaptor<Scaleform::Render::Rasterizer::Cell *>::GetSize() const;
template unsigned __int64 Scaleform::Render::ArrayPaged<Scaleform::Render::Rasterizer::Cell, 4, 16>::GetSize() const;
template void Scaleform::Render::ArrayPaged<Scaleform::Render::Rasterizer::Cell, 4, 16>::PushBack(Scaleform::Render::Rasterizer::Cell const &);
template void Scaleform::Render::ArrayUnsafe<Scaleform::Render::Rasterizer::Cell *>::Resize(unsigned __int64);
template void Scaleform::Render::ArrayUnsafe<Scaleform::Render::Rasterizer::SortedY>::Resize(unsigned __int64);
template void Scaleform::Render::ArrayUnsafe<Scaleform::Render::Rasterizer::SortedY>::Zero();
template void Scaleform::Render::ArrayPaged<Scaleform::Render::Rasterizer::Cell, 4, 16>::allocPage(unsigned __int64);
template Scaleform::Render::Rasterizer::Cell * Scaleform::Render::ArrayPaged<Scaleform::Render::Rasterizer::Cell, 4, 16>::dataPtr();
