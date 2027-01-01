// The inline functions and templates of headers that the original's compiler wrote out for DebugTextMagic.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) ShaderReferenceEffect;
class __declspec(dllexport) ReferenceEffect;
class __declspec(dllexport) TESSpellList;
class __declspec(dllexport) ActiveEffect;
class __declspec(dllexport) ModelReferenceEffect;
class __declspec(dllexport) MagicCaster;
class __declspec(dllexport) MagicItem;
#endif

#ifdef BETAVERSION
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsautolock.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsattachtechniques.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/debug/debugtextpages/debugtextmagic.local.h"
#include "game/magic/activeeffect.h"
#include "game/magic/magiccaster.h"
#include "game/magic/magictarget.h"
#include "game/magic/modelreferenceeffect.h"
#include "game/magic/referenceeffect.h"
#include "game/magic/shaderreferenceeffect.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesspelllist.h"
#include "shared/magic/magicitem.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tempeffects/bstempeffect.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
template void BSSwap<BSSpinLock *>(BSSpinLock *&, BSSpinLock *&);
template BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach<DebugEffectVisitor>(DebugEffectVisitor &);
template void ActiveEffectList::ForEach<DebugEffectVisitor>(DebugEffectVisitor &);
template BSContainer::ForEachResult BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::ForEach<RenderEffectsVisitor>(RenderEffectsVisitor &) const;
template void MagicTarget::ForEachActiveEffect<DebugEffectVisitor>(DebugEffectVisitor &);
template void TESDataHandler::ForEachFormOfType<RenderMagicItemVisitor>(ENUM_FORM_ID, RenderMagicItemVisitor &);
template BSSpinLock *&& std::move<BSSpinLock *&>(BSSpinLock *&);
template BSAutoLock<BSSpinLock, ::BSAutoLockDefaultPolicy> & BSAutoLock<BSSpinLock, ::BSAutoLockDefaultPolicy>::operator=(BSAutoLock<BSSpinLock, ::BSAutoLockDefaultPolicy> &&);
template struct Emit<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > (ReferenceEffect::*)() const, &ReferenceEffect::QTarget>;
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
#ifdef BETAVERSION
void EmitCall1(Actor::ForEachSpellVisitor *p) { p->Actor::ForEachSpellVisitor::~ForEachSpellVisitor(); }
#endif
#pragma inline_depth()
