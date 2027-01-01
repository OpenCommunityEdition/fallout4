// The inline functions and templates of headers that the original's compiler wrote out for ActorMagicCaster.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSAttachTechniques { struct __declspec(dllexport) AttachTechniqueInput; }
class __declspec(dllexport) BSAnimationGraphChannel;
struct __declspec(dllexport) RefAttachTechniqueInput;
class __declspec(dllexport) MagicItemDataCollector;
class __declspec(dllexport) BSTempEffect;
class __declspec(dllexport) EffectSetting;
class __declspec(dllexport) MagicItem;

#include "bsanimation/bsanimationgraphchannel.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/bsattachtechniques.h"
#include "bsshader/bslight.h"
#include "bssystem/bstsmartpointer.h"
#include "game/magic/magicutilities.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/misc/bgsattachtechniques.h"
#include "shared/tempeffects/bstempeffect.h"
#include "shared/tesforms/objects/bgsartobject.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>::ConstructItems<MagicSystem::CastingSource const &>(unsigned int, unsigned int, MagicSystem::CastingSource const &);
template unsigned int Find<MagicSystem::CastingSource, ArrayEqualFunctor<MagicSystem::CastingSource, MagicSystem::CastingSource>, BSTSmallArrayHeapAllocator<4>, MagicSystem::CastingSource>(BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>> const &, MagicSystem::CastingSource const &, unsigned int, ArrayEqualFunctor<MagicSystem::CastingSource, MagicSystem::CastingSource> const &);
template unsigned int Find<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>, MagicSystem::CastingSource>(BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>> const &, MagicSystem::CastingSource const &);
template bool BGSLoadGameBuffer::LoadFormID<BGSArtObject>(BGSArtObject *&);
template void BSAnimationGraphChannel::SetValue<float>(float const &);
template BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>::BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>();
template BSTSmallArray<MagicSystem::CastingSource, 1>::BSTSmallArray();
template NiPointer<BGSArtObjectCloneTask>::NiPointer(BGSArtObjectCloneTask *);
template NiPointer<BSLight>::NiPointer(BSLight *);
template BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>::~BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>();
template NiPointer<BGSArtObjectCloneTask>::~NiPointer();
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
template struct Emit<const NiPointer<NiNode> & (BGSArtObjectCloneTask::*)() const, &BGSArtObjectCloneTask::QClone>;
template void BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>::Remove(unsigned int, unsigned int);
template bool BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>::SetSize(unsigned int);
