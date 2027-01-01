// The inline functions and templates of headers that the original's compiler wrote out for ActiveEffect.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ActiveEffectReferenceEffectController;
class __declspec(dllexport) ActiveEffect;
class __declspec(dllexport) MagicItem;
class __declspec(dllexport) EffectSetting;
class __declspec(dllexport) ReferenceEffect;

#include <new>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bssimplelist.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsattachtechniques.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/magic/activeeffect.h"
#include "game/magic/activeeffect.local.h"
#include "game/magic/magictarget.h"
#include "game/magic/referenceeffect.h"
#include "game/magic/referenceeffectcontrollers.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/magicitem.h"
#include "shared/misc/globalfunc.h"
#include "shared/misc/lipsynchanimdb.h"

template void ActiveEffectList::ForEach<FindAppropriateDisplaceEffect>(FindAppropriateDisplaceEffect &);
template void ActiveEffectList::ForEach<CollectUsedUniqueIDsFunctor>(CollectUsedUniqueIDsFunctor &);
template void MagicTarget::ForEachActiveEffect<FindAppropriateDisplaceEffect>(FindAppropriateDisplaceEffect &);
template void MagicTarget::ForEachActiveEffect<CollectUsedUniqueIDsFunctor>(CollectUsedUniqueIDsFunctor &);
template void ReplaceTagsWithText<ActiveEffectReplaceTagsFunc>(BSStringT<char, -1, ::DynamicMemoryManagementPol> &, ActiveEffectReplaceTagsFunc &);
template BSScrapArray<unsigned short>::BSScrapArray(unsigned int);
template BSSimpleList<ReferenceEffect *>::BSSimpleList(ReferenceEffect *const &);
template BSTArray<unsigned short, BSScrapArrayAllocator>::BSTArray(unsigned int);
template unsigned int BSTArray<unsigned short, BSScrapArrayAllocator>::Add(unsigned short &&);
template void BSSimpleList<ReferenceEffect *>::AddHead(ReferenceEffect *const &, BSSimpleList<ReferenceEffect *> * (*)(ReferenceEffect *, void *), void *);
template BSSimpleList<ReferenceEffect *> * BSSimpleList<ReferenceEffect *>::GetNext() const;
template bool BSTArray<unsigned short, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSSimpleList<ReferenceEffect *>::IsEmpty() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, EffectItem * a0) { ::new (p) MagicItem::SkillUsageData(a0); }
void EmitCall2(ActiveEffect::ForEachHitEffectVisitor *p) { p->ActiveEffect::ForEachHitEffectVisitor::~ForEachHitEffectVisitor(); }
#pragma inline_depth()
