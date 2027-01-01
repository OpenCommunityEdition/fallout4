// The inline functions and templates of headers that the original's compiler wrote out for ActorMagicCaster.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSAttachTechniques { struct __declspec(dllexport) AttachTechniqueInput; }
class __declspec(dllexport) BSAnimationGraphChannel;
struct __declspec(dllexport) RefAttachTechniqueInput;
class __declspec(dllexport) MagicItemDataCollector;
class __declspec(dllexport) BSLight;
class __declspec(dllexport) ActorMagicCaster;
class __declspec(dllexport) BSTempEffect;
class __declspec(dllexport) MagicCaster;
class __declspec(dllexport) ReferenceEffect;
class __declspec(dllexport) EffectSetting;
class __declspec(dllexport) MagicItem;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bsanimationgraphchannel.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsattachtechniques.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bslight.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/animation/actoranimationchannels.h"
#include "game/ai/processlists.h"
#include "game/magic/actormagiccaster.h"
#include "game/magic/actormagiccaster.local.h"
#include "game/magic/magiccaster.h"
#include "game/magic/magicutilities.h"
#include "game/magic/referenceeffect.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/misc/bgsattachtechniques.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tempeffects/bstempeffect.h"
#include "shared/tesforms/objects/bgsartobject.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTAnimationGraphDataChannel<Actor, float, ::ActorWardHealthChannel> *);
template unsigned int BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::Add<BSTAnimationGraphDataChannel<Actor, float, ::ActorWardHealthChannel> *>(BSTAnimationGraphDataChannel<Actor, float, ::ActorWardHealthChannel> *);
template void BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>::ConstructItems<MagicSystem::CastingSource const &>(unsigned int, unsigned int, MagicSystem::CastingSource const &);
template void BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::ConstructItems<BSTAnimationGraphDataChannel<Actor, float, ::ActorWardHealthChannel> *>(unsigned int, unsigned int, BSTAnimationGraphDataChannel<Actor, float, ::ActorWardHealthChannel> *);
template unsigned int Find<MagicSystem::CastingSource, ArrayEqualFunctor<MagicSystem::CastingSource, MagicSystem::CastingSource>, BSTSmallArrayHeapAllocator<4>, MagicSystem::CastingSource>(BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>> const &, MagicSystem::CastingSource const &, unsigned int, ArrayEqualFunctor<MagicSystem::CastingSource, MagicSystem::CastingSource> const &);
template unsigned int Find<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>, MagicSystem::CastingSource>(BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>> const &, MagicSystem::CastingSource const &);
template void ProcessLists::ForEachMagicTempEffect<ClearControllerEnchantmentEffectsVisitor>(ClearControllerEnchantmentEffectsVisitor &) const;
template bool BGSLoadGameBuffer::LoadFormID<BGSArtObject>(BGSArtObject *&);
template void BSAnimationGraphChannel::SetValue<float>(float const &);
template BSTAnimationGraphDataChannel<Actor, float, ::ActorWardHealthChannel>::BSTAnimationGraphDataChannel(BSFixedString const &, Actor const &, float const &);
template BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>::BSTArray();
template BSTSmallArray<MagicSystem::CastingSource, 1>::BSTSmallArray();
template NiPointer<BGSArtObjectCloneTask>::NiPointer(BGSArtObjectCloneTask *);
template NiPointer<BSLight>::NiPointer(BSLight *);
template BSTAnimationGraphDataChannel<Actor, float, ::ActorWardHealthChannel>::~BSTAnimationGraphDataChannel();
template BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>::~BSTArray();
template NiPointer<BGSArtObjectCloneTask>::~NiPointer();
template MagicSystem::CastingSource & BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>::operator[](unsigned int);
template MagicSystem::CastingSource const & BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>::operator[](unsigned int) const;
template struct EmitConversion<NiPointer<BGSArtObjectCloneTask>, BGSArtObjectCloneTask *>;
template BSLight * NiPointer<BSLight>::operator->() const;
template bool ArrayEqualFunctor<MagicSystem::CastingSource, MagicSystem::CastingSource>::operator()(MagicSystem::CastingSource const &, MagicSystem::CastingSource const &) const;
template BSTAnimationGraphDataChannel<Actor, float, ::ActorWardHealthChannel> * BSTSmartPointerIntrusiveRefCount<BSTAnimationGraphDataChannel<Actor, float, ::ActorWardHealthChannel>>::Acquire(BSTAnimationGraphDataChannel<Actor, float, ::ActorWardHealthChannel> *);
template unsigned int BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>::Add(MagicSystem::CastingSource const &);
template unsigned int BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>::AddUninitialized();
template void BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>::Clear(bool);
template void BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTAnimationGraphDataChannel<Actor, float, ::ActorWardHealthChannel>::PollChannelUpdateImpl(bool);
template struct Emit<const NiPointer<NiNode> & (BGSArtObjectCloneTask::*)() const, &BGSArtObjectCloneTask::QClone>;
template void BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>::Remove(unsigned int, unsigned int);
template void ActorWardHealthChannel<Actor, float>::Reset(Actor const &);
template void BSTAnimationGraphDataChannel<Actor, float, ::ActorWardHealthChannel>::ResetImpl();
template bool BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>::SetSize(unsigned int);
