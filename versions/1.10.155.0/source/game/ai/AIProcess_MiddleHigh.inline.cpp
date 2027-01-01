// The inline functions and templates of headers that the original's compiler wrote out for AIProcess_MiddleHigh.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace RagdollSystemUtils { struct __declspec(dllexport) ResetRagdollFunctor; }
namespace RagdollSystemUtils { struct __declspec(dllexport) RestoreOriginalMassInRagdollFunctor; }
class __declspec(dllexport) EquippedWeaponData;
class __declspec(dllexport) TrespassPackage;
class __declspec(dllexport) TESRace;
class __declspec(dllexport) MuzzleFlash;
class __declspec(dllexport) BGSLoadGameBuffer;
class __declspec(dllexport) TESFurniture;
class __declspec(dllexport) AIProcess;
class __declspec(dllexport) AlarmPackage;
class __declspec(dllexport) BGSArrestEvent;
class __declspec(dllexport) PlayerCamera;
class __declspec(dllexport) BGSSaveGameBuffer;
class __declspec(dllexport) DialoguePackage;

#include "bsanimation/animationstancedata.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsbitfield.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bsshader/shaders/bslightingshaderproperty.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aiprocess.h"
#include "game/ai/aiprocess_middlehigh.local.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/combat/muzzleflash.h"
#include "game/ai/custompackages/alarmpackage.h"
#include "game/ai/custompackages/dialoguepackage.h"
#include "game/ai/custompackages/trespasspackage.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/animation/bgsanimationsubgraphdatasingleton.h"
#include "shared/animation/bgsbehaviorrootdata.h"
#include "shared/animation/ragdollsystemutils.h"
#include "shared/events/bgsmiscevents.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/bsclonepool.h"
#include "shared/tesforms/character/bgsperk.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/objects/tesammo.h"
#include "shared/tesforms/objects/tesfurniture.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount>::operator==<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount> const &) const;
template bool BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount>::operator!=<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount> const &) const;
template unsigned int BSTArray<BSFixedString, BSScrapArrayAllocator>::Add<BSFixedString const &>(BSFixedString const &);
template unsigned int BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>::Add<BSFixedString const &, BSFixedString const &, SubgraphIdentifier const &, bool const>(BSFixedString const &, BSFixedString const &, SubgraphIdentifier const &, bool);
template unsigned int BGSStoryEventManager::AddEvent<BGSArrestEvent>(BGSArrestEvent const &);
template void AllocateSufficient<IKeywordFormBase const *, BSScrapArrayAllocator>(BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator> &, unsigned int);
template unsigned int Find<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, TupleUtils::FirstObjectComparisonFunctor<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator, unsigned int>(BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator> const &, unsigned int const &, unsigned int, TupleUtils::FirstObjectComparisonFunctor<unsigned int, AnimationStanceFireLocationData<NiPoint3>> const &);
template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<BGSInventoryList::CanUnequipObjectFunctor>(BGSInventoryList::CanUnequipObjectFunctor &) const;
template void BGSInventoryList::ForEach<BGSInventoryList::CanUnequipObjectFunctor>(BGSInventoryList::CanUnequipObjectFunctor &) const;
template BSContainer::ForEachResult BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator>::ForEach<PerkEntryVisitor>(PerkEntryVisitor &);
template void BGSInventoryList::ForEach<SetAmmoItemInfoFunctor>(SetAmmoItemInfoFunctor &) const;
template bool IsInObjectArena<SubgraphIdentifier, ArrayEqualFunctor<SubgraphIdentifier, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, SubgraphIdentifier, 32>(BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32> const &, SubgraphIdentifier const &, ArrayEqualFunctor<SubgraphIdentifier, SubgraphIdentifier> const &);
template bool IsInObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, SubgraphIdentifier, 32>(BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32> const &, SubgraphIdentifier const &);
template bool BGSLoadGameBuffer::LoadFormID<TESAmmo>(TESAmmo *&);
template BSBitField<BSBitFieldHeapAllocator>::BSBitField(unsigned int, bool);
template BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator>::BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator>();
template BSTArray<CommandedActorData, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<EquippedItem, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<CommandedActorData>::BSTArrayConstIterator(CommandedActorData const *);
template BSTArrayIterator<CommandedActorData>::BSTArrayIterator(CommandedActorData *);
template BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template TupleUtils::FirstObjectComparisonFunctor<unsigned int, AnimationStanceFireLocationData<NiPoint3>>::FirstObjectComparisonFunctor();
template NiPointer<BSLightingShaderProperty>::NiPointer(NiPointer<BSLightingShaderProperty> const &);
template NiPointer<EquippedWeaponData>::NiPointer();
template BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(SubgraphIdentifier *, BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator>::~BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator>();
template BSTArray<CommandedActorData, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<EquippedItem, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<CommandedActorData>::~BSTArrayConstIterator();
template BSTArrayIterator<CommandedActorData>::~BSTArrayIterator();
template BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>::~BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>();
template NiPointer<EquippedWeaponData>::~NiPointer();
template BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount> &&);
template BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount>::operator=(IAnimationStanceData *);
template NiPointer<BSCloneReserver> & NiPointer<BSCloneReserver>::operator=(BSCloneReserver *);
template NiPointer<EquippedWeaponData> & NiPointer<EquippedWeaponData>::operator=(EquippedWeaponData *);
template bool BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount>::operator==(IAnimationStanceData const *) const;
template bool BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTArrayConstIterator<CommandedActorData>::operator!=(BSTArrayConstIterator<CommandedActorData> const &) const;
template bool BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount>::operator!=(IAnimationStanceData const *) const;
template bool NiPointer<EquippedWeaponData>::operator!=(EquippedWeaponData *) const;
template bool BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>> const & BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>> & BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>>, BSTArrayHeapAllocator>::operator[](unsigned int);
template CommandedActorData const & BSTArray<CommandedActorData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool TupleUtils::FirstObjectComparisonFunctor<unsigned int, AnimationStanceFireLocationData<NiPoint3>>::operator()(BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>> const &, unsigned int const &) const;
template IAnimationStanceData * BSTSmartPointerIntrusiveRefCount<IAnimationStanceData>::Acquire(IAnimationStanceData *);
template EquippedWeaponData * NiPointer<EquippedWeaponData>::Acquire(EquippedWeaponData *);
template unsigned int BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Add(SubgraphIdentifier const &);
template unsigned int BSTArray<CommandedActorData, BSTArrayHeapAllocator>::AddUninitialized();
template BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<CommandedActorData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CommandedActorData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::End() const;
template void BSTArray<CommandedActorData, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template char const * BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Page const *);
template SubgraphIdentifier const * BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Page const *);
template unsigned int BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator>::QAllocSize() const;
template bool BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template struct Emit<const NiPointer<NiLight> & (MuzzleFlash::*)() const, &MuzzleFlash::QNiLight>;
template unsigned int BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template void NiPointer<EquippedWeaponData>::Release(EquippedWeaponData *);
template void BSTArray<CommandedActorData, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void * BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void BSBitField<BSBitFieldHeapAllocator>::Set(unsigned int);
template bool BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template BSTArrayIterator<CommandedActorData> BSTArray<CommandedActorData, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<SubgraphIdentifier> BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16>>::begin();
template BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTArrayIterator<CommandedActorData> BSTArray<CommandedActorData, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<SubgraphIdentifier> BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16>>::end();
template BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::end() const;

#ifdef BETAVERSION
template void BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
#endif
