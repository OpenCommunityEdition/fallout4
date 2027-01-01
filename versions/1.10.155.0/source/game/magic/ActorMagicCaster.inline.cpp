// The inline functions and templates of headers that the original's compiler wrote out for ActorMagicCaster.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bsanimationgraphchannel.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsmallarray.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/magic/magicsystemdefs.h"

template void BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>::ConstructItems<MagicSystem::CastingSource const &>(unsigned int, unsigned int, MagicSystem::CastingSource const &);
template unsigned int Find<MagicSystem::CastingSource, ArrayEqualFunctor<MagicSystem::CastingSource, MagicSystem::CastingSource>, BSTSmallArrayHeapAllocator<4>, MagicSystem::CastingSource>(BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>> const &, MagicSystem::CastingSource const &, unsigned int, ArrayEqualFunctor<MagicSystem::CastingSource, MagicSystem::CastingSource> const &);
template unsigned int Find<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>, MagicSystem::CastingSource>(BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>> const &, MagicSystem::CastingSource const &);
template void BSAnimationGraphChannel::SetValue<float>(float const &);
template BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>::BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>();
template BSTSmallArray<MagicSystem::CastingSource, 1>::BSTSmallArray<MagicSystem::CastingSource, 1>();
template BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>::~BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>();
template MagicSystem::CastingSource & BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>::operator[](unsigned int);
template MagicSystem::CastingSource const & BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<MagicSystem::CastingSource, MagicSystem::CastingSource>::operator()(MagicSystem::CastingSource const &, MagicSystem::CastingSource const &) const;
template unsigned int BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>::Add(MagicSystem::CastingSource const &);
template unsigned int BSTArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>::AddUninitialized();
template void BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>::Clear(bool);
template void BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>::Remove(unsigned int, unsigned int);
template bool BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>::SetSize(unsigned int);
