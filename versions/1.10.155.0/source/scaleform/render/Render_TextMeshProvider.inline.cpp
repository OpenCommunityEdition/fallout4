// The inline functions and templates of headers that the original's compiler wrote out for Render_TextMeshProvider.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) TextMeshProvider; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) GlyphCache; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) GlyphParam; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Font; } }

#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_arraystaticbuff.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_font.h"
#include "scaleform/render/render_glyphcache.h"
#include "scaleform/render/render_glyphparam.h"
#include "scaleform/render/render_glyphqueue.h"
#include "scaleform/render/render_meshkey.h"
#include "scaleform/render/render_primitive.h"
#include "scaleform/render/render_sync.h"
#include "scaleform/render/render_textmeshprovider.h"

template void Scaleform::Alg::QuickSort<Scaleform::Render::ArrayPaged<Scaleform::Render::TmpTextMeshEntry, 6, 4>, Scaleform::Render::TextMeshProvider::CmpEntries>(Scaleform::Render::ArrayPaged<Scaleform::Render::TmpTextMeshEntry, 6, 4> &, Scaleform::Render::TextMeshProvider::CmpEntries);
template void Scaleform::Alg::Swap<Scaleform::Render::TmpTextMeshEntry>(Scaleform::Render::TmpTextMeshEntry &, Scaleform::Render::TmpTextMeshEntry &);
template Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::TextNotifier *, Scaleform::AllocatorDH_POD<Scaleform::Render::TextNotifier *, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase(Scaleform::MemoryHeap *);
template Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::TextMeshEntry, Scaleform::AllocatorDH<Scaleform::Render::TextMeshEntry, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase(Scaleform::MemoryHeap *);
template Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::TextMeshLayer, Scaleform::AllocatorDH<Scaleform::Render::TextMeshLayer, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase(Scaleform::MemoryHeap *);
template Scaleform::ArrayDH<Scaleform::Render::TextMeshEntry, 2, Scaleform::ArrayDefaultPolicy>::ArrayDH(Scaleform::MemoryHeap *);
template Scaleform::ArrayDH<Scaleform::Render::TextMeshLayer, 2, Scaleform::ArrayDefaultPolicy>::ArrayDH(Scaleform::MemoryHeap *);
template Scaleform::ArrayDH_POD<Scaleform::Render::TextNotifier *, 2, Scaleform::ArrayDefaultPolicy>::ArrayDH_POD(Scaleform::MemoryHeap *);
template Scaleform::ArrayDataBase<Scaleform::Render::TextNotifier *, Scaleform::AllocatorDH_POD<Scaleform::Render::TextNotifier *, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase<Scaleform::Render::TextNotifier *, Scaleform::AllocatorDH_POD<Scaleform::Render::TextNotifier *, 2>, Scaleform::ArrayDefaultPolicy>();
template Scaleform::ArrayDataBase<Scaleform::Render::TextMeshEntry, Scaleform::AllocatorDH<Scaleform::Render::TextMeshEntry, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase<Scaleform::Render::TextMeshEntry, Scaleform::AllocatorDH<Scaleform::Render::TextMeshEntry, 2>, Scaleform::ArrayDefaultPolicy>();
template Scaleform::ArrayDataBase<Scaleform::Render::TextMeshLayer, Scaleform::AllocatorDH<Scaleform::Render::TextMeshLayer, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase<Scaleform::Render::TextMeshLayer, Scaleform::AllocatorDH<Scaleform::Render::TextMeshLayer, 2>, Scaleform::ArrayDefaultPolicy>();
template Scaleform::ArrayDataDH<Scaleform::Render::TextNotifier *, Scaleform::AllocatorDH_POD<Scaleform::Render::TextNotifier *, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataDH(Scaleform::MemoryHeap *);
template Scaleform::ArrayDataDH<Scaleform::Render::TextMeshEntry, Scaleform::AllocatorDH<Scaleform::Render::TextMeshEntry, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataDH(Scaleform::MemoryHeap *);
template Scaleform::ArrayDataDH<Scaleform::Render::TextMeshLayer, Scaleform::AllocatorDH<Scaleform::Render::TextMeshLayer, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataDH(Scaleform::MemoryHeap *);
template Scaleform::Render::ArrayPaged<Scaleform::Render::TmpTextMeshEntry, 6, 4>::ArrayPaged(Scaleform::Render::LinearHeap *);
template Scaleform::Render::ArrayPaged<Scaleform::Render::TmpTextMeshLayer, 4, 4>::ArrayPaged(Scaleform::Render::LinearHeap *);
template Scaleform::ArrayStaticBuffPOD<unsigned long, 16, 2>::ArrayStaticBuffPOD(Scaleform::MemoryHeap *);
template Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>::Ptr(Scaleform::Render::VectorGlyphShape &);
template Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>::Ptr<Scaleform::Render::VectorGlyphShape>();
template Scaleform::Ptr<Scaleform::Render::MeshKey>::Ptr(Scaleform::Ptr<Scaleform::Render::MeshKey> const &);
template Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::TextNotifier *, Scaleform::AllocatorDH_POD<Scaleform::Render::TextNotifier *, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::TextNotifier *, Scaleform::AllocatorDH_POD<Scaleform::Render::TextNotifier *, 2>, Scaleform::ArrayDefaultPolicy>>();
template Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::TextMeshEntry, Scaleform::AllocatorDH<Scaleform::Render::TextMeshEntry, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::TextMeshEntry, Scaleform::AllocatorDH<Scaleform::Render::TextMeshEntry, 2>, Scaleform::ArrayDefaultPolicy>>();
template Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::TextMeshLayer, Scaleform::AllocatorDH<Scaleform::Render::TextMeshLayer, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::TextMeshLayer, Scaleform::AllocatorDH<Scaleform::Render::TextMeshLayer, 2>, Scaleform::ArrayDefaultPolicy>>();
template Scaleform::ArrayDH<Scaleform::Render::TextMeshEntry, 2, Scaleform::ArrayDefaultPolicy>::~ArrayDH<Scaleform::Render::TextMeshEntry, 2, Scaleform::ArrayDefaultPolicy>();
template Scaleform::ArrayDH<Scaleform::Render::TextMeshLayer, 2, Scaleform::ArrayDefaultPolicy>::~ArrayDH<Scaleform::Render::TextMeshLayer, 2, Scaleform::ArrayDefaultPolicy>();
template Scaleform::ArrayDH_POD<Scaleform::Render::TextNotifier *, 2, Scaleform::ArrayDefaultPolicy>::~ArrayDH_POD<Scaleform::Render::TextNotifier *, 2, Scaleform::ArrayDefaultPolicy>();
template Scaleform::ArrayDataBase<Scaleform::Render::TextNotifier *, Scaleform::AllocatorDH_POD<Scaleform::Render::TextNotifier *, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Scaleform::Render::TextNotifier *, Scaleform::AllocatorDH_POD<Scaleform::Render::TextNotifier *, 2>, Scaleform::ArrayDefaultPolicy>();
template Scaleform::ArrayDataBase<Scaleform::Render::TextMeshEntry, Scaleform::AllocatorDH<Scaleform::Render::TextMeshEntry, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Scaleform::Render::TextMeshEntry, Scaleform::AllocatorDH<Scaleform::Render::TextMeshEntry, 2>, Scaleform::ArrayDefaultPolicy>();
template Scaleform::ArrayDataBase<Scaleform::Render::TextMeshLayer, Scaleform::AllocatorDH<Scaleform::Render::TextMeshLayer, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Scaleform::Render::TextMeshLayer, Scaleform::AllocatorDH<Scaleform::Render::TextMeshLayer, 2>, Scaleform::ArrayDefaultPolicy>();
template Scaleform::ArrayDataDH<Scaleform::Render::TextNotifier *, Scaleform::AllocatorDH_POD<Scaleform::Render::TextNotifier *, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataDH<Scaleform::Render::TextNotifier *, Scaleform::AllocatorDH_POD<Scaleform::Render::TextNotifier *, 2>, Scaleform::ArrayDefaultPolicy>();
template Scaleform::ArrayDataDH<Scaleform::Render::TextMeshEntry, Scaleform::AllocatorDH<Scaleform::Render::TextMeshEntry, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataDH<Scaleform::Render::TextMeshEntry, Scaleform::AllocatorDH<Scaleform::Render::TextMeshEntry, 2>, Scaleform::ArrayDefaultPolicy>();
template Scaleform::ArrayDataDH<Scaleform::Render::TextMeshLayer, Scaleform::AllocatorDH<Scaleform::Render::TextMeshLayer, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataDH<Scaleform::Render::TextMeshLayer, Scaleform::AllocatorDH<Scaleform::Render::TextMeshLayer, 2>, Scaleform::ArrayDefaultPolicy>();
template Scaleform::ArrayStaticBuffPOD<unsigned long, 16, 2>::~ArrayStaticBuffPOD<unsigned long, 16, 2>();
template Scaleform::Ptr<Scaleform::Render::Fence> const & Scaleform::Ptr<Scaleform::Render::Fence>::operator=(Scaleform::Ptr<Scaleform::Render::Fence> const &);
template Scaleform::Ptr<Scaleform::Render::Mesh> const & Scaleform::Ptr<Scaleform::Render::Mesh>::operator=(Scaleform::Render::Mesh &);
template Scaleform::Ptr<Scaleform::Render::PrimitiveFill> const & Scaleform::Ptr<Scaleform::Render::PrimitiveFill>::operator=(Scaleform::Render::PrimitiveFill *);
template Scaleform::Render::TextNotifier *& Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::TextNotifier *, Scaleform::AllocatorDH_POD<Scaleform::Render::TextNotifier *, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::Render::TextMeshEntry & Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::TextMeshEntry, Scaleform::AllocatorDH<Scaleform::Render::TextMeshEntry, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::Render::TextMeshLayer const & Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::TextMeshLayer, Scaleform::AllocatorDH<Scaleform::Render::TextMeshLayer, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64) const;
template Scaleform::Render::TmpTextMeshEntry & Scaleform::Render::ArrayPaged<Scaleform::Render::TmpTextMeshEntry, 6, 4>::operator[](unsigned __int64);
template Scaleform::Render::TmpTextMeshLayer & Scaleform::Render::ArrayPaged<Scaleform::Render::TmpTextMeshLayer, 4, 4>::operator[](unsigned __int64);
template unsigned long & Scaleform::ArrayStaticBuffPOD<unsigned long, 16, 2>::operator[](unsigned __int64);
template Scaleform::Render::Fence & Scaleform::Ptr<Scaleform::Render::Fence>::operator*() const;
template Scaleform::Render::TextMeshLayer & Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::TextMeshLayer, Scaleform::AllocatorDH<Scaleform::Render::TextMeshLayer, 2>, Scaleform::ArrayDefaultPolicy>>::At(unsigned __int64);
template Scaleform::Render::TextMeshLayer & Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::TextMeshLayer, Scaleform::AllocatorDH<Scaleform::Render::TextMeshLayer, 2>, Scaleform::ArrayDefaultPolicy>>::Back();
template void Scaleform::Render::ArrayPaged<Scaleform::Render::TmpTextMeshLayer, 4, 4>::Clear();
template void Scaleform::ArrayStaticBuffPOD<unsigned long, 16, 2>::Clear();
template void Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::TextNotifier *, Scaleform::AllocatorDH_POD<Scaleform::Render::TextNotifier *, 2>, Scaleform::ArrayDefaultPolicy>>::ClearAndRelease();
template void Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::TextMeshEntry, Scaleform::AllocatorDH<Scaleform::Render::TextMeshEntry, 2>, Scaleform::ArrayDefaultPolicy>>::ClearAndRelease();
template void Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::TextMeshLayer, Scaleform::AllocatorDH<Scaleform::Render::TextMeshLayer, 2>, Scaleform::ArrayDefaultPolicy>>::ClearAndRelease();
template void Scaleform::ArrayDataBase<Scaleform::Render::TextNotifier *, Scaleform::AllocatorDH_POD<Scaleform::Render::TextNotifier *, 2>, Scaleform::ArrayDefaultPolicy>::ClearAndRelease();
template void Scaleform::ArrayDataBase<Scaleform::Render::TextMeshEntry, Scaleform::AllocatorDH<Scaleform::Render::TextMeshEntry, 2>, Scaleform::ArrayDefaultPolicy>::ClearAndRelease();
template void Scaleform::ArrayDataBase<Scaleform::Render::TextMeshLayer, Scaleform::AllocatorDH<Scaleform::Render::TextMeshLayer, 2>, Scaleform::ArrayDefaultPolicy>::ClearAndRelease();
template void Scaleform::ConstructorMov<Scaleform::Render::TextMeshEntry>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::Render::TextMeshEntry>::Construct(void *, Scaleform::Render::TextMeshEntry const &);
template void Scaleform::ConstructorMov<Scaleform::Render::TextMeshLayer>::Construct(void *, Scaleform::Render::TextMeshLayer const &);
template void Scaleform::ConstructorPOD<Scaleform::Render::TextNotifier *>::Construct(void *, Scaleform::Render::TextNotifier *const &);
template void Scaleform::ConstructorMov<Scaleform::Render::TextMeshEntry>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::TextMeshEntry>::Destruct(Scaleform::Render::TextMeshEntry *);
template void Scaleform::ConstructorPOD<Scaleform::Render::TextNotifier *>::Destruct(Scaleform::Render::TextNotifier **);
template void Scaleform::ConstructorMov<Scaleform::Render::TextMeshEntry>::DestructArray(Scaleform::Render::TextMeshEntry *, unsigned __int64);
template void Scaleform::ConstructorPOD<Scaleform::Render::TextNotifier *>::DestructArray(Scaleform::Render::TextNotifier **, unsigned __int64);
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::TextNotifier *, Scaleform::AllocatorDH_POD<Scaleform::Render::TextNotifier *, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::TextMeshEntry, Scaleform::AllocatorDH<Scaleform::Render::TextMeshEntry, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::TextMeshLayer, Scaleform::AllocatorDH<Scaleform::Render::TextMeshLayer, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::TextNotifier *, Scaleform::AllocatorDH_POD<Scaleform::Render::TextNotifier *, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::TextMeshEntry, Scaleform::AllocatorDH<Scaleform::Render::TextMeshEntry, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::TextMeshLayer, Scaleform::AllocatorDH<Scaleform::Render::TextMeshLayer, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template unsigned __int64 Scaleform::Render::ArrayPaged<Scaleform::Render::TmpTextMeshEntry, 6, 4>::GetSize() const;
template unsigned __int64 Scaleform::Render::ArrayPaged<Scaleform::Render::TmpTextMeshLayer, 4, 4>::GetSize() const;
template bool Scaleform::ConstructorMov<Scaleform::Render::TextMeshEntry>::IsMovable();
template bool Scaleform::ConstructorMov<Scaleform::Render::TextMeshLayer>::IsMovable();
template bool Scaleform::ConstructorPOD<Scaleform::Render::TextNotifier *>::IsMovable();
template void Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::TextNotifier *, Scaleform::AllocatorDH_POD<Scaleform::Render::TextNotifier *, 2>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::Render::TextNotifier *const &);
template void Scaleform::ArrayDataDH<Scaleform::Render::TextNotifier *, Scaleform::AllocatorDH_POD<Scaleform::Render::TextNotifier *, 2>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::Render::TextNotifier *const &);
template void Scaleform::Render::ArrayPaged<Scaleform::Render::TmpTextMeshEntry, 6, 4>::PushBack(Scaleform::Render::TmpTextMeshEntry const &);
template void Scaleform::Render::ArrayPaged<Scaleform::Render::TmpTextMeshLayer, 4, 4>::PushBack(Scaleform::Render::TmpTextMeshLayer const &);
template void Scaleform::ArrayDataBase<Scaleform::Render::TextNotifier *, Scaleform::AllocatorDH_POD<Scaleform::Render::TextNotifier *, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::TextMeshEntry, Scaleform::AllocatorDH<Scaleform::Render::TextMeshEntry, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::TextMeshLayer, Scaleform::AllocatorDH<Scaleform::Render::TextMeshLayer, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::TextMeshEntry, Scaleform::AllocatorDH<Scaleform::Render::TextMeshEntry, 2>, Scaleform::ArrayDefaultPolicy>>::Resize(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::TextMeshLayer, Scaleform::AllocatorDH<Scaleform::Render::TextMeshLayer, 2>, Scaleform::ArrayDefaultPolicy>>::Resize(unsigned __int64);
template void Scaleform::ArrayDataDH<Scaleform::Render::TextMeshEntry, Scaleform::AllocatorDH<Scaleform::Render::TextMeshEntry, 2>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::TextNotifier *, Scaleform::AllocatorDH_POD<Scaleform::Render::TextNotifier *, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::TextMeshEntry, Scaleform::AllocatorDH<Scaleform::Render::TextMeshEntry, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::TextMeshLayer, Scaleform::AllocatorDH<Scaleform::Render::TextMeshLayer, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::Render::ArrayPaged<Scaleform::Render::TmpTextMeshEntry, 6, 4>::allocPage(unsigned __int64);
template void Scaleform::Render::ArrayPaged<Scaleform::Render::TmpTextMeshLayer, 4, 4>::allocPage(unsigned __int64);
template Scaleform::Render::TmpTextMeshEntry * Scaleform::Render::ArrayPaged<Scaleform::Render::TmpTextMeshEntry, 6, 4>::dataPtr();
template Scaleform::Render::TmpTextMeshLayer * Scaleform::Render::ArrayPaged<Scaleform::Render::TmpTextMeshLayer, 4, 4>::dataPtr();
