// The inline functions and templates of headers that the original's compiler wrote out for ActiveEffect.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ActiveEffectReferenceEffectController;
class __declspec(dllexport) ActiveEffect;
class __declspec(dllexport) MagicItem;
class __declspec(dllexport) EffectSetting;
class __declspec(dllexport) ReferenceEffect;

#include "bscore/bsscraparray.h"
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/magic/activeeffect.h"
#include "game/magic/referenceeffect.h"
#include "game/magic/referenceeffectcontrollers.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/magicitem.h"

template BSScrapArray<unsigned short>::BSScrapArray(unsigned int);
template BSSimpleList<ReferenceEffect *>::BSSimpleList(ReferenceEffect *const &);
template BSTArray<unsigned short, BSScrapArrayAllocator>::BSTArray(unsigned int);
template unsigned int BSTArray<unsigned short, BSScrapArrayAllocator>::Add(unsigned short &&);
template void BSSimpleList<ReferenceEffect *>::AddHead(ReferenceEffect *const &, BSSimpleList<ReferenceEffect *> * (*)(ReferenceEffect *, void *), void *);
template BSSimpleList<ReferenceEffect *> * BSSimpleList<ReferenceEffect *>::GetNext() const;
template bool BSTArray<unsigned short, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSSimpleList<ReferenceEffect *>::IsEmpty() const;
