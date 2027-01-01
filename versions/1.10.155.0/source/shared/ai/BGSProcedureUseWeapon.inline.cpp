// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureUseWeapon.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) EquippedItem;
class __declspec(dllexport) BGSEquipIndex;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bsttuple.h"
#include "game/ai/aiprocess.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/bgsattackdata.h"
#include "shared/misc/bgsinteractionutils.h"
#include "shared/tesforms/character/bgsequipindex.h"
#include "shared/tesforms/objects/tesobjectweap.h"

template unsigned int BSTArray<BSTTuple<NiPointer<BGSAttackData>, float>, BSScrapArrayAllocator>::Add<NiPointer<BGSAttackData>, float>(NiPointer<BGSAttackData>, float);
template void BSTArray<BSTTuple<NiPointer<BGSAttackData>, float>, BSScrapArrayAllocator>::ConstructItems<NiPointer<BGSAttackData>, float>(unsigned int, unsigned int, NiPointer<BGSAttackData>, float);
template BSScrapArray<BSTTuple<NiPointer<BGSAttackData>, float>>::BSScrapArray(unsigned int);
template BSTArray<BSTTuple<NiPointer<BGSAttackData>, float>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTTuple<NiPointer<BGSAttackData>, float>::BSTTuple(NiPointer<BGSAttackData> const &, float const &);
template NiPointer<EquippedItemData>::NiPointer();
template BSTArray<BSTTuple<NiPointer<BGSAttackData>, float>, BSScrapArrayAllocator>::~BSTArray();
template BSTEventSink<WeaponFiredEvent>::~BSTEventSink();
template BSTTuple<NiPointer<BGSAttackData>, float>::~BSTTuple();
template NiPointer<EquippedItemData> & NiPointer<EquippedItemData>::operator=(NiPointer<EquippedItemData> const &);
template BSTTuple<NiPointer<BGSAttackData>, float> & BSTArray<BSTTuple<NiPointer<BGSAttackData>, float>, BSScrapArrayAllocator>::operator[](unsigned int);
template InteractionUtils::InteractionCombatData const & BSTArray<InteractionUtils::InteractionCombatData, BSScrapArrayAllocator>::operator[](unsigned int) const;
template unsigned int BSTArray<BSTTuple<NiPointer<BGSAttackData>, float>, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<BSTTuple<NiPointer<BGSAttackData>, float>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<NiPointer<BGSAttackData>, float>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BSTTuple<NiPointer<BGSAttackData>, float>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTArray<BSTTuple<NiPointer<BGSAttackData>, float>, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTTuple<NiPointer<BGSAttackData>, float>, BSScrapArrayAllocator>::RemoveFast(unsigned int, unsigned int);
