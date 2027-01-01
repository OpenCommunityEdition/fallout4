// The inline functions and templates of headers that the original's compiler wrote out for Hazard.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) Hazard;
class __declspec(dllexport) BGSHazard;

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "game/ai/combat/hazard.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/objects/bgshazard.h"
#ifdef BETAVERSION
#include "game/ai/combat/hazard.local.h"
#include "game/ai/processlists.h"
#endif

template void BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::ConstructItems<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> const &>(unsigned int, unsigned int, BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> const &);
template unsigned int Find<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, ArrayEqualFunctor<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator, BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>>(BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> const &, BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> const &, unsigned int, ArrayEqualFunctor<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>> const &);
template bool IsInArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, ArrayEqualFunctor<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator, BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>>(BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> const &, BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> const &, ArrayEqualFunctor<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>> const &);
template bool IsInArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator, BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>>(BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> const &, BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> const &);
template bool BGSLoadGameBuffer::LoadFormID<BGSHazard>(BGSHazard *&);
template BSTArrayConstIterator<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>>::BSTArrayConstIterator(BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> const *);
template BSTArrayIterator<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>>::BSTArrayIterator(BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> *);
template BSTArrayConstIterator<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>>::~BSTArrayIterator();
template bool BSTArrayConstIterator<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>>::operator!=(BSTArrayConstIterator<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>> const &) const;
template bool ArrayEqualFunctor<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>>::operator()(BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> const &, BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> const &) const;
template unsigned int BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::Add(BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> const &);
template void BSPointerHandleManagerInterface<Hazard, HandleManager>::Destroy(BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> &);
template void BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>> BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>> BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template void ProcessLists::ForHighProcessArray<FindTargetsHighProcessVisitor>(FindTargetsHighProcessVisitor &) const;
#endif
