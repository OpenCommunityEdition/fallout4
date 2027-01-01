// The inline functions and templates of headers that the original's compiler wrote out for BSTempEffectDebris.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSTempEffectDebris;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bslist.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/tempeffects/bstempeffectdebris.h"

template BSListBase<BSTempEffectDebris *>::~BSListBase();
template BSPointerListBase<BSTempEffectDebris *>::~BSPointerListBase();
template void BSPointerListBase<BSTempEffectDebris *>::AddHead(BSTempEffectDebris *const &);
template void BSListBase<BSTempEffectDebris *>::AddNodeHead(BSListItem<BSTempEffectDebris *> *);
template void BSPointerListBase<BSTempEffectDebris *>::DeleteItem(BSListItem<BSTempEffectDebris *> *);
template BSTempEffectDebris *const & BSPointerListBase<BSTempEffectDebris *>::Get(void *) const;
template BSTempEffectDebris *const & BSPointerListBase<BSTempEffectDebris *>::GetPrev(void *&) const;
template void * BSListBase<BSTempEffectDebris *>::GetPrevPos(void *) const;
template unsigned int BSListBase<BSTempEffectDebris *>::GetSize() const;
template void * BSListBase<BSTempEffectDebris *>::GetTailPos() const;
template bool BSListBase<BSTempEffectDebris *>::IsEmpty() const;
template BSListItem<BSTempEffectDebris *> * BSPointerListBase<BSTempEffectDebris *>::NewItem();
template void BSListBase<BSTempEffectDebris *>::RemoveAll();
template BSTempEffectDebris * BSPointerListBase<BSTempEffectDebris *>::RemoveHead();
template BSTempEffectDebris * BSPointerListBase<BSTempEffectDebris *>::RemovePos(void *&);
template BSTempEffectDebris * BSPointerListBase<BSTempEffectDebris *>::RemoveTail();
