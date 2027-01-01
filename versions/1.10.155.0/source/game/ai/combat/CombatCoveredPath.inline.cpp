// The inline functions and templates of headers that the original's compiler wrote out for CombatCoveredPath.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingnode.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatdelegate.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatptr.h"
#include "game/ai/combat/combattacticalutilities.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

template unsigned int BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::Add<CombatMathUtilities::Cone>(CombatMathUtilities::Cone);
template unsigned int BSTArray<BSTTuple<NiPoint3, float>, BSScrapArrayAllocator>::Add<NiPoint3, float>(NiPoint3, float);
template unsigned int BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::Add<CombatMathUtilities::Sphere>(CombatMathUtilities::Sphere);
template void CombatMathUtilities::ShapeCollection::AddShape<CombatMathUtilities::Cone>(CombatMathUtilities::Cone const &);
template void CombatMathUtilities::ShapeCollection::AddShape<CombatMathUtilities::Sphere>(CombatMathUtilities::Sphere const &, unsigned short, CombatFlagsT<char>);
template void BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::ConstructItems<CombatMathUtilities::GenericShape const &>(unsigned int, unsigned int, CombatMathUtilities::GenericShape const &);
template void BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::ConstructItems<CombatMathUtilities::Cone>(unsigned int, unsigned int, CombatMathUtilities::Cone);
template void BSTArray<BSTTuple<NiPoint3, float>, BSScrapArrayAllocator>::ConstructItems<NiPoint3, float>(unsigned int, unsigned int, NiPoint3, float);
template void BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::ConstructItems<CombatMathUtilities::Sphere>(unsigned int, unsigned int, CombatMathUtilities::Sphere);
template bool BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::PrependTo<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>(BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> &) const;
template BSScrapArray<BSTTuple<NiPoint3, float>>::BSScrapArray(unsigned int);
template BSTArray<BSTTuple<NiPoint3, float>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<320> *);
template BSTArrayConstIterator<BSFastNavmeshEdgeHandle>::BSTArrayConstIterator(BSFastNavmeshEdgeHandle const *);
template BSTSmallArray<CombatMathUtilities::GenericShape, 2>::BSTSmallArray<CombatMathUtilities::GenericShape, 2>();
template BSTSmallArrayHeapAllocator<320>::BSTSmallArrayHeapAllocator<320>();
template BSTTuple<NiPoint3, float>::BSTTuple(NiPoint3 const &, float const &);
template CombatDelegate<void (CombatSuppressiveFireRequest &)>::CombatDelegate<void (CombatSuppressiveFireRequest &)>(void const *, void (*)(CombatPtr const &, CombatSuppressiveFireRequest &));
template CombatMathUtilities::ShapeT<CombatMathUtilities::Cone>::ShapeT<CombatMathUtilities::Cone>();
template CombatMathUtilities::ShapeT<CombatMathUtilities::Point>::ShapeT<CombatMathUtilities::Point>();
template BSTArray<BSTTuple<float, CombatController *>, BSTArrayHeapAllocator>::~BSTArray<BSTTuple<float, CombatController *>, BSTArrayHeapAllocator>();
template BSTArray<BSTTuple<NiPoint3, float>, BSScrapArrayAllocator>::~BSTArray<BSTTuple<NiPoint3, float>, BSScrapArrayAllocator>();
template BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::~BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320>>::~BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320>>();
template BSTArrayConstIterator<BSFastNavmeshEdgeHandle>::~BSTArrayConstIterator<BSFastNavmeshEdgeHandle>();
template bool BSTArrayConstIterator<BSFastNavmeshEdgeHandle>::operator!=(BSTArrayConstIterator<BSFastNavmeshEdgeHandle> const &) const;
template BSTTuple<NiPoint3, float> & BSTArray<BSTTuple<NiPoint3, float>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSFastNavmeshEdgeHandle & BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::operator[](unsigned int);
template CombatMathUtilities::GenericShape & BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::operator[](unsigned int);
template BSFastNavmeshEdgeHandle const & BSTArrayConstIterator<BSFastNavmeshEdgeHandle>::operator*() const;
template BSTArrayConstIterator<BSFastNavmeshEdgeHandle> & BSTArrayConstIterator<BSFastNavmeshEdgeHandle>::operator++();
template unsigned int BSTArray<BSPathingNode, BSTArrayHeapAllocator>::Add(BSPathingNode const &);
template unsigned int BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::Add(CombatMathUtilities::GenericShape const &);
template unsigned int BSTArray<BSTTuple<NiPoint3, float>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::AddUninitialized();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320>>::Allocate(unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<320>::Allocate(unsigned int, unsigned int);
template void BSTArray<BSTTuple<float, CombatController *>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<NiPoint3, float>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::Clear(bool);
template void BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320>>::Deallocate() const;
template void BSTSmallArrayHeapAllocator<320>::Deallocate();
template void BSTArray<BSTTuple<float, CombatController *>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<NiPoint3, float>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::DestructItems(unsigned int, unsigned int);
template BSPathingLocation const & BSTArray<BSPathingLocation, BSScrapArrayAllocator>::GetAt(unsigned int) const;
template BSPathingLocation & BSTArray<BSPathingLocation, BSScrapArrayAllocator>::GetFirst();
template bool BSTArray<BSTTuple<NiPoint3, float>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template unsigned int BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::QAllocSize() const;
template unsigned int BSTSmallArrayHeapAllocator<320>::QAllocSize() const;
template void * BSTSmallArrayHeapAllocator<320>::QBuffer();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<320>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template bool BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::SetAllocSize(unsigned int);
template bool BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::SetSize(unsigned int);
template void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::SkipLoad(BGSLoadGameBuffer *);
template BSTArrayConstIterator<BSFastNavmeshEdgeHandle> BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::begin() const;
template BSTArrayConstIterator<BSFastNavmeshEdgeHandle> BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::end() const;

#ifdef BETAVERSION
template void CombatMathUtilities::ShapeCollection::AddShape<CombatMathUtilities::GenericShape>(CombatMathUtilities::GenericShape const &);
template bool BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::AppendTo<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>(BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator> &) const;
#endif
