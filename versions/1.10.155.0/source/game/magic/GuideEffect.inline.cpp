// The inline functions and templates of headers that the original's compiler wrote out for GuideEffect.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/combat/hazard.h"
#include "game/ai/playercharacter.h"
#include "game/magic/guideeffect.local.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsquestobjective.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/tesquesttarget.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template void BSTHashMapBase<BSTHashMapTraits<TESQuest *, QuestTargetArray *, BSTDefaultScatterTable<TESQuest *, QuestTargetArray *>>>::ForEach<FindNearestObjectiveFunctor>(FindNearestObjectiveFunctor &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESQuest *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *, QuestTargetArray *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ForEachImpl<FindNearestObjectiveFunctor>(FindNearestObjectiveFunctor &) const;
template void PlayerCharacter::ForEachQuestTarget<FindNearestObjectiveFunctor>(FindNearestObjectiveFunctor &);
template bool BGSLoadGameBuffer::LoadFormID<Hazard>(Hazard *&);
template bool BGSLoadGameBuffer::LoadFormID<Hazard, BSUntypedPointerHandle<21, 5>>(BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> &);
template void BGSSaveGameBuffer::SaveFormID<Hazard, BSUntypedPointerHandle<21, 5>>(BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, unsigned int);
template BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> && std::move<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> &>(BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> &);
template BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>::BSPointerHandle(BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> const &);
template BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>::BSPointerHandle(BSUntypedPointerHandle<21, 5> const &);
template BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>::BSPointerHandle();
template BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Hazard, HandleManager>>::BSPointerHandleSmartPointer(BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> &);
template BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::BSTArray();
template NiPointer<Hazard>::NiPointer();
template BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Hazard, HandleManager>>::~BSPointerHandleSmartPointer();
template BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::~BSTArray();
template NiPointer<Hazard>::~NiPointer();
template BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> const & BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>::operator=(BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> const &);
template NiPointer<Hazard> & NiPointer<Hazard>::operator=(Hazard *);
template bool NiPointer<Hazard>::operator!=(Hazard *) const;
template BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> & BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> const & BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template struct EmitConversion<NiPointer<Hazard>, Hazard *>;
template Hazard * NiPointer<Hazard>::operator->() const;
template Hazard * NiPointer<Hazard>::Acquire(Hazard *);
template unsigned int BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::Add(BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> &&);
template unsigned int BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> BSPointerHandleManagerInterface<Hazard, HandleManager>::CreateHandle(Hazard *);
template void BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> BSPointerHandleManagerInterface<Hazard, HandleManager>::GetCurrentHandle(Hazard const *);
template BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> BSPointerHandleManagerInterface<Hazard, HandleManager>::GetHandle(Hazard *);
template bool BSPointerHandleManagerInterface<Hazard, HandleManager>::GetSmartPointer(BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> &, NiPointer<Hazard> &);
template void NiPointer<Hazard>::Release(Hazard *);
template bool BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::SetSize(unsigned int);
