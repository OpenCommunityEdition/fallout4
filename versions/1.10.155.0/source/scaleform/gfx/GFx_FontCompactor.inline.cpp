// The inline functions and templates of headers that the original's compiler wrote out for GFx_FontCompactor.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_arraypaged.h"
#include "scaleform/kernel/sf_hash.h"

template void Scaleform::HashSet<unsigned short, Scaleform::FixedSizeHash<unsigned short>, Scaleform::FixedSizeHash<unsigned short>, Scaleform::AllocatorGH<unsigned short, 2>, Scaleform::HashsetCachedEntry<unsigned short, Scaleform::FixedSizeHash<unsigned short>>>::Add<unsigned short>(unsigned short const &);
template void Scaleform::HashSetBase<unsigned short, Scaleform::FixedSizeHash<unsigned short>, Scaleform::FixedSizeHash<unsigned short>, Scaleform::AllocatorGH<unsigned short, 2>, Scaleform::HashsetCachedEntry<unsigned short, Scaleform::FixedSizeHash<unsigned short>>>::Add<unsigned short>(void *, unsigned short const &);
template unsigned short * Scaleform::HashSetBase<unsigned short, Scaleform::FixedSizeHash<unsigned short>, Scaleform::FixedSizeHash<unsigned short>, Scaleform::AllocatorGH<unsigned short, 2>, Scaleform::HashsetCachedEntry<unsigned short, Scaleform::FixedSizeHash<unsigned short>>>::Get<unsigned short>(unsigned short const &);
template void Scaleform::HashSetBase<unsigned short, Scaleform::FixedSizeHash<unsigned short>, Scaleform::FixedSizeHash<unsigned short>, Scaleform::AllocatorGH<unsigned short, 2>, Scaleform::HashsetCachedEntry<unsigned short, Scaleform::FixedSizeHash<unsigned short>>>::add<unsigned short>(void *, unsigned short const &, unsigned __int64);
template __int64 Scaleform::HashSetBase<unsigned short, Scaleform::FixedSizeHash<unsigned short>, Scaleform::FixedSizeHash<unsigned short>, Scaleform::AllocatorGH<unsigned short, 2>, Scaleform::HashsetCachedEntry<unsigned short, Scaleform::FixedSizeHash<unsigned short>>>::findIndex<unsigned short>(unsigned short const &) const;
template __int64 Scaleform::HashSetBase<unsigned short, Scaleform::FixedSizeHash<unsigned short>, Scaleform::FixedSizeHash<unsigned short>, Scaleform::AllocatorGH<unsigned short, 2>, Scaleform::HashsetCachedEntry<unsigned short, Scaleform::FixedSizeHash<unsigned short>>>::findIndexCore<unsigned short>(unsigned short const &, unsigned __int64) const;
template Scaleform::HashSet<unsigned short, Scaleform::FixedSizeHash<unsigned short>, Scaleform::FixedSizeHash<unsigned short>, Scaleform::AllocatorGH<unsigned short, 2>, Scaleform::HashsetCachedEntry<unsigned short, Scaleform::FixedSizeHash<unsigned short>>>::HashSet();
template Scaleform::HashSetBase<unsigned short, Scaleform::FixedSizeHash<unsigned short>, Scaleform::FixedSizeHash<unsigned short>, Scaleform::AllocatorGH<unsigned short, 2>, Scaleform::HashsetCachedEntry<unsigned short, Scaleform::FixedSizeHash<unsigned short>>>::HashSetBase();
template Scaleform::HashsetCachedEntry<unsigned short, Scaleform::FixedSizeHash<unsigned short>>::HashsetCachedEntry(unsigned short const &, __int64);
template Scaleform::HashsetCachedEntry<unsigned short, Scaleform::FixedSizeHash<unsigned short>>::HashsetCachedEntry(Scaleform::HashsetCachedEntry<unsigned short, Scaleform::FixedSizeHash<unsigned short>> const &);
template Scaleform::HashSet<unsigned short, Scaleform::FixedSizeHash<unsigned short>, Scaleform::FixedSizeHash<unsigned short>, Scaleform::AllocatorGH<unsigned short, 2>, Scaleform::HashsetCachedEntry<unsigned short, Scaleform::FixedSizeHash<unsigned short>>>::~HashSet();
template Scaleform::HashSetBase<unsigned short, Scaleform::FixedSizeHash<unsigned short>, Scaleform::FixedSizeHash<unsigned short>, Scaleform::AllocatorGH<unsigned short, 2>, Scaleform::HashsetCachedEntry<unsigned short, Scaleform::FixedSizeHash<unsigned short>>>::~HashSetBase();
template unsigned __int64 Scaleform::FixedSizeHash<unsigned short>::operator()(unsigned short const &) const;
template void * Scaleform::AllocatorBaseGH<261>::Alloc(void const *, unsigned __int64, char const *, unsigned int);
template unsigned char & Scaleform::ArrayPagedBase<unsigned char, 12, 256, Scaleform::AllocatorPagedLH_POD<unsigned char, 261>>::At(unsigned __int64);
template void Scaleform::HashSetBase<unsigned short, Scaleform::FixedSizeHash<unsigned short>, Scaleform::FixedSizeHash<unsigned short>, Scaleform::AllocatorGH<unsigned short, 2>, Scaleform::HashsetCachedEntry<unsigned short, Scaleform::FixedSizeHash<unsigned short>>>::CheckExpand(void *);
template void Scaleform::ArrayPagedBase<unsigned char, 12, 256, Scaleform::AllocatorPagedLH_POD<unsigned char, 261>>::Clear();
template void Scaleform::HashSetBase<unsigned short, Scaleform::FixedSizeHash<unsigned short>, Scaleform::FixedSizeHash<unsigned short>, Scaleform::AllocatorGH<unsigned short, 2>, Scaleform::HashsetCachedEntry<unsigned short, Scaleform::FixedSizeHash<unsigned short>>>::Clear();
template void Scaleform::HashsetCachedEntry<unsigned short, Scaleform::FixedSizeHash<unsigned short>>::Clear();
template void Scaleform::ArrayPagedBase<unsigned char, 12, 256, Scaleform::AllocatorPagedLH_POD<unsigned char, 261>>::CutAt(unsigned __int64);
template void Scaleform::ConstructorPagedPOD<unsigned char>::DestructArrayPaged(unsigned char **, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);
template Scaleform::HashsetCachedEntry<unsigned short, Scaleform::FixedSizeHash<unsigned short>> & Scaleform::HashSetBase<unsigned short, Scaleform::FixedSizeHash<unsigned short>, Scaleform::FixedSizeHash<unsigned short>, Scaleform::AllocatorGH<unsigned short, 2>, Scaleform::HashsetCachedEntry<unsigned short, Scaleform::FixedSizeHash<unsigned short>>>::E(unsigned __int64);
template Scaleform::HashsetCachedEntry<unsigned short, Scaleform::FixedSizeHash<unsigned short>> const & Scaleform::HashSetBase<unsigned short, Scaleform::FixedSizeHash<unsigned short>, Scaleform::FixedSizeHash<unsigned short>, Scaleform::AllocatorGH<unsigned short, 2>, Scaleform::HashsetCachedEntry<unsigned short, Scaleform::FixedSizeHash<unsigned short>>>::E(unsigned __int64) const;
template void Scaleform::AllocatorBaseGH<261>::Free(void *);
template void Scaleform::HashsetCachedEntry<unsigned short, Scaleform::FixedSizeHash<unsigned short>>::Free();
template unsigned __int64 Scaleform::HashsetCachedEntry<unsigned short, Scaleform::FixedSizeHash<unsigned short>>::GetCachedHash(unsigned __int64) const;
template bool Scaleform::HashsetCachedEntry<unsigned short, Scaleform::FixedSizeHash<unsigned short>>::IsEmpty() const;
template void Scaleform::ArrayPagedBase<unsigned char, 12, 256, Scaleform::AllocatorPagedLH_POD<unsigned char, 261>>::PushBack(unsigned char const &);
template void * Scaleform::AllocatorBaseGH<261>::Realloc(void *, unsigned __int64, char const *, unsigned int);
template unsigned __int64 Scaleform::FixedSizeHash<unsigned short>::SDBM_Hash(void const *, unsigned __int64, unsigned __int64);
template void Scaleform::HashsetCachedEntry<unsigned short, Scaleform::FixedSizeHash<unsigned short>>::SetCachedHash(unsigned __int64);
template unsigned char * Scaleform::ArrayPagedBase<unsigned char, 12, 256, Scaleform::AllocatorPagedLH_POD<unsigned char, 261>>::acquireDataPtr();
template void Scaleform::ArrayPagedBase<unsigned char, 12, 256, Scaleform::AllocatorPagedLH_POD<unsigned char, 261>>::allocatePage(unsigned __int64);
