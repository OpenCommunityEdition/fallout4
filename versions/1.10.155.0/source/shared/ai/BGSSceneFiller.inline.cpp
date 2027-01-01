// The inline functions and templates of headers that the original's compiler wrote out for BGSSceneFiller.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSSceneFillerData;
class __declspec(dllexport) AITimeStamp;
class __declspec(dllexport) Actor;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/actor.h"
#include "game/ai/aitimer.h"
#include "shared/ai/bgsscenefiller.h"

template BSTArrayConstIterator<BGSSceneFillerData>::BSTArrayConstIterator(BGSSceneFillerData const *);
template BSTArrayConstIterator<BGSSceneFillerData>::BSTArrayConstIterator(BSTArrayConstIterator<BGSSceneFillerData> const &);
template BSTArrayIterator<BGSSceneFillerData>::BSTArrayIterator(BGSSceneFillerData *);
template BSTArrayIterator<BGSSceneFillerData>::BSTArrayIterator(BSTArrayIterator<BGSSceneFillerData> const &);
template BSTArrayConstIterator<BGSSceneFillerData>::~BSTArrayConstIterator();
template BSTArrayIterator<BGSSceneFillerData>::~BSTArrayIterator();
template BSTArrayIterator<BGSSceneFillerData> const & BSTArrayIterator<BGSSceneFillerData>::operator=(BSTArrayIterator<BGSSceneFillerData> const &);
template bool BSTArrayConstIterator<BGSSceneFillerData>::operator!=(BSTArrayConstIterator<BGSSceneFillerData> const &) const;
template BGSSceneFillerData & BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSSceneFillerData const & BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSSceneFillerData & BSTArrayIterator<BGSSceneFillerData>::operator*() const;
template BSTArrayIterator<BGSSceneFillerData> & BSTArrayIterator<BGSSceneFillerData>::operator++();
template void BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BGSSceneFillerData>);
template void BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<BGSSceneFillerData> BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BGSSceneFillerData>);
template bool BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator>::SetSize(unsigned int);
template BSTArrayIterator<BGSSceneFillerData> BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BGSSceneFillerData> BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator>::end();
