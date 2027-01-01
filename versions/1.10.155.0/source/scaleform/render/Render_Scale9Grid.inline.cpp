// The inline functions and templates of headers that the original's compiler wrote out for Render_Scale9Grid.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { struct __declspec(dllexport) Image9GridVertex; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) Scale9GridTess; } }

#include "scaleform/kernel/sf_alg.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_arraystaticbuff.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_scale9grid.h"

template void Scaleform::Alg::QuickSort<Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Scale9GridTess::TmpVertexType, 72, 2>, bool (*)(Scaleform::Render::Scale9GridTess::TmpVertexType const &, Scaleform::Render::Scale9GridTess::TmpVertexType const &)>(Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Scale9GridTess::TmpVertexType, 72, 2> &, bool (*)(Scaleform::Render::Scale9GridTess::TmpVertexType const &, Scaleform::Render::Scale9GridTess::TmpVertexType const &));
template void Scaleform::Alg::QuickSortSliced<Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Scale9GridTess::TmpVertexType, 72, 2>, bool (*)(Scaleform::Render::Scale9GridTess::TmpVertexType const &, Scaleform::Render::Scale9GridTess::TmpVertexType const &)>(Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Scale9GridTess::TmpVertexType, 72, 2> &, unsigned __int64, unsigned __int64, bool (*)(Scaleform::Render::Scale9GridTess::TmpVertexType const &, Scaleform::Render::Scale9GridTess::TmpVertexType const &));
template void Scaleform::Alg::Swap<Scaleform::Render::Scale9GridTess::TmpVertexType>(Scaleform::Render::Scale9GridTess::TmpVertexType &, Scaleform::Render::Scale9GridTess::TmpVertexType &);
template Scaleform::ArrayStaticBuffPOD<unsigned short, 72, 2>::ArrayStaticBuffPOD(Scaleform::MemoryHeap *);
template Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Scale9GridTess::TmpVertexType, 72, 2>::ArrayStaticBuffPOD(Scaleform::MemoryHeap *);
template Scaleform::RefCountBase<Scaleform::Render::Scale9GridInfo, 71>::RefCountBase();
template Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Scale9GridTess::TmpVertexType, 72, 2>::~ArrayStaticBuffPOD();
template Scaleform::Render::Scale9GridTess::TmpVertexType & Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Scale9GridTess::TmpVertexType, 72, 2>::operator[](unsigned __int64);
template void Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Scale9GridTess::TmpVertexType, 72, 2>::Clear();
template unsigned __int64 Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Scale9GridTess::TmpVertexType, 72, 2>::GetSize() const;
