// The inline functions and templates of headers that the original's compiler wrote out for Render_RectPacker.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) RectPacker; } }

#include "scaleform/kernel/sf_alg.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_arraypaged.h"
#include "scaleform/render/render_rectpacker.h"

template void Scaleform::Alg::QuickSort<Scaleform::ArrayPagedLH_POD<Scaleform::Render::RectPacker::RectType, 8, 64, 2>, bool (*)(Scaleform::Render::RectPacker::RectType const &, Scaleform::Render::RectPacker::RectType const &)>(Scaleform::ArrayPagedLH_POD<Scaleform::Render::RectPacker::RectType, 8, 64, 2> &, bool (*)(Scaleform::Render::RectPacker::RectType const &, Scaleform::Render::RectPacker::RectType const &));
template void Scaleform::Alg::QuickSortSliced<Scaleform::ArrayPagedLH_POD<Scaleform::Render::RectPacker::RectType, 8, 64, 2>, bool (*)(Scaleform::Render::RectPacker::RectType const &, Scaleform::Render::RectPacker::RectType const &)>(Scaleform::ArrayPagedLH_POD<Scaleform::Render::RectPacker::RectType, 8, 64, 2> &, unsigned __int64, unsigned __int64, bool (*)(Scaleform::Render::RectPacker::RectType const &, Scaleform::Render::RectPacker::RectType const &));
template void Scaleform::Alg::Swap<Scaleform::Render::RectPacker::RectType>(Scaleform::Render::RectPacker::RectType &, Scaleform::Render::RectPacker::RectType &);
template Scaleform::ArrayPagedBase<unsigned int, 6, 64, Scaleform::AllocatorPagedLH_POD<unsigned int, 2>>::ArrayPagedBase();
template Scaleform::ArrayPagedBase<Scaleform::Render::RectPacker::NodeType, 8, 64, Scaleform::AllocatorPagedLH_POD<Scaleform::Render::RectPacker::NodeType, 2>>::ArrayPagedBase();
template Scaleform::ArrayPagedBase<Scaleform::Render::RectPacker::PackType, 4, 16, Scaleform::AllocatorPagedLH_POD<Scaleform::Render::RectPacker::PackType, 2>>::ArrayPagedBase();
template Scaleform::ArrayPagedBase<Scaleform::Render::RectPacker::RectType, 8, 64, Scaleform::AllocatorPagedLH_POD<Scaleform::Render::RectPacker::RectType, 2>>::ArrayPagedBase();
template Scaleform::Render::RectPacker::NodeType & Scaleform::ArrayPagedBase<Scaleform::Render::RectPacker::NodeType, 8, 64, Scaleform::AllocatorPagedLH_POD<Scaleform::Render::RectPacker::NodeType, 2>>::operator[](unsigned __int64);
template Scaleform::Render::RectPacker::RectType & Scaleform::ArrayPagedBase<Scaleform::Render::RectPacker::RectType, 8, 64, Scaleform::AllocatorPagedLH_POD<Scaleform::Render::RectPacker::RectType, 2>>::operator[](unsigned __int64);
template void Scaleform::ConstructorPOD<Scaleform::Render::RectPacker::NodeType>::Construct(void *, Scaleform::Render::RectPacker::NodeType const &);
template void Scaleform::ConstructorPOD<Scaleform::Render::RectPacker::PackType>::Construct(void *, Scaleform::Render::RectPacker::PackType const &);
template unsigned __int64 Scaleform::ArrayPagedBase<unsigned int, 6, 64, Scaleform::AllocatorPagedLH_POD<unsigned int, 2>>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayPagedBase<Scaleform::Render::RectPacker::NodeType, 8, 64, Scaleform::AllocatorPagedLH_POD<Scaleform::Render::RectPacker::NodeType, 2>>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayPagedBase<Scaleform::Render::RectPacker::PackType, 4, 16, Scaleform::AllocatorPagedLH_POD<Scaleform::Render::RectPacker::PackType, 2>>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayPagedBase<Scaleform::Render::RectPacker::RectType, 8, 64, Scaleform::AllocatorPagedLH_POD<Scaleform::Render::RectPacker::RectType, 2>>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayPagedBase<unsigned int, 6, 64, Scaleform::AllocatorPagedLH_POD<unsigned int, 2>>::GetNumBytes() const;
template unsigned __int64 Scaleform::ArrayPagedBase<Scaleform::Render::RectPacker::NodeType, 8, 64, Scaleform::AllocatorPagedLH_POD<Scaleform::Render::RectPacker::NodeType, 2>>::GetNumBytes() const;
template unsigned __int64 Scaleform::ArrayPagedBase<Scaleform::Render::RectPacker::PackType, 4, 16, Scaleform::AllocatorPagedLH_POD<Scaleform::Render::RectPacker::PackType, 2>>::GetNumBytes() const;
template unsigned __int64 Scaleform::ArrayPagedBase<Scaleform::Render::RectPacker::RectType, 8, 64, Scaleform::AllocatorPagedLH_POD<Scaleform::Render::RectPacker::RectType, 2>>::GetNumBytes() const;
template unsigned __int64 Scaleform::ArrayPagedBase<Scaleform::Render::RectPacker::NodeType, 8, 64, Scaleform::AllocatorPagedLH_POD<Scaleform::Render::RectPacker::NodeType, 2>>::GetSize() const;
template unsigned __int64 Scaleform::ArrayPagedBase<Scaleform::Render::RectPacker::RectType, 8, 64, Scaleform::AllocatorPagedLH_POD<Scaleform::Render::RectPacker::RectType, 2>>::GetSize() const;
template void Scaleform::ArrayPagedBase<Scaleform::Render::RectPacker::NodeType, 8, 64, Scaleform::AllocatorPagedLH_POD<Scaleform::Render::RectPacker::NodeType, 2>>::PushBack(Scaleform::Render::RectPacker::NodeType const &);
template void Scaleform::ArrayPagedBase<Scaleform::Render::RectPacker::PackType, 4, 16, Scaleform::AllocatorPagedLH_POD<Scaleform::Render::RectPacker::PackType, 2>>::PushBack(Scaleform::Render::RectPacker::PackType const &);
template Scaleform::Render::RectPacker::NodeType * Scaleform::ArrayPagedBase<Scaleform::Render::RectPacker::NodeType, 8, 64, Scaleform::AllocatorPagedLH_POD<Scaleform::Render::RectPacker::NodeType, 2>>::acquireDataPtr();
template Scaleform::Render::RectPacker::PackType * Scaleform::ArrayPagedBase<Scaleform::Render::RectPacker::PackType, 4, 16, Scaleform::AllocatorPagedLH_POD<Scaleform::Render::RectPacker::PackType, 2>>::acquireDataPtr();
template void Scaleform::ArrayPagedBase<Scaleform::Render::RectPacker::NodeType, 8, 64, Scaleform::AllocatorPagedLH_POD<Scaleform::Render::RectPacker::NodeType, 2>>::allocatePage(unsigned __int64);
template void Scaleform::ArrayPagedBase<Scaleform::Render::RectPacker::PackType, 4, 16, Scaleform::AllocatorPagedLH_POD<Scaleform::Render::RectPacker::PackType, 2>>::allocatePage(unsigned __int64);
