// The inline functions and templates of headers that the original's compiler wrote out for PipboyQuestData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSInstancedQuestObjective;

#include "bscompanion/bsbinaryserializer.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstobjectarena.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/pipboyarray.h"
#include "game/interface/pipboyobject.h"
#include "game/interface/pipboyprimitivevalue.h"
#include "game/interface/pipboyvalue.h"
#include "sdk/jsoncpp/include/json/json.h"
#include "shared/tesforms/character/bgsinstancedquestobjective.h"
#include "shared/tesforms/character/bgsquestobjective.h"

template void BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>::ConstructItems<BGSInstancedQuestObjective const &>(unsigned int, unsigned int, BGSInstancedQuestObjective const &);
template PipboyObject & PipboyArray::CreateElementAt<PipboyObject>(unsigned int, bool);
template PipboyPrimitiveValue<BSFixedString> & PipboyObject::CreateMember<BSFixedString>(BSFixedString const &, BSFixedString const &);
template bool IsInObjectArena<BGSQuestObjective *, ArrayEqualFunctor<BGSQuestObjective *, BGSQuestObjective *>, BSTObjectArenaScrapAlloc, BGSQuestObjective *, 32>(BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32> const &, BGSQuestObjective *const &, ArrayEqualFunctor<BGSQuestObjective *, BGSQuestObjective *> const &);
template bool IsInObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, BGSQuestObjective *, 32>(BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32> const &, BGSQuestObjective *const &);
template BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>::BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BGSInstancedQuestObjective>::BSTArrayConstIterator(BSTArrayConstIterator<BGSInstancedQuestObjective> const &);
template BSTObjectArena<PipboyObject *, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena<PipboyObject *, BSTObjectArenaScrapAlloc, 32>();
template PipboyPrimitiveValue<BSFixedString>::PipboyPrimitiveValue(BSFixedString, PipboyValue *);
template BSTObjectArena<PipboyObject *, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<PipboyObject *, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<PipboyObject *, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena<PipboyObject *, BSTObjectArenaScrapAlloc, 32>();
template PipboyPrimitiveValue<BSFixedString>::~PipboyPrimitiveValue<BSFixedString>();
template BGSInstancedQuestObjective const & BSTArrayConstIterator<BGSInstancedQuestObjective>::operator*() const;
template BSTArrayConstIterator<BGSInstancedQuestObjective> & BSTArrayConstIterator<BGSInstancedQuestObjective>::operator++();
template bool ArrayEqualFunctor<BGSQuestObjective *, BGSQuestObjective *>::operator()(BGSQuestObjective *const &, BGSQuestObjective *const &) const;
template unsigned int BSTObjectArena<PipboyObject *, BSTObjectArenaScrapAlloc, 32>::Add(PipboyObject *const &);
template void BSTObjectArena<PipboyObject *, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template bool BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>::Insert(unsigned int, BGSInstancedQuestObjective const &);
template bool BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template void BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void PipboyPrimitiveValue<BSFixedString>::OnValueChanged();
template char const * BSTObjectArena<PipboyObject *, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<PipboyObject *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template PipboyObject *const * BSTObjectArena<PipboyObject *, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<PipboyObject *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template bool BSTObjectArena<PipboyObject *, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template unsigned int BSTObjectArena<PipboyObject *, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template void BSTObjectArena<PipboyObject *, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void * BSTObjectArena<PipboyObject *, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void PipboyPrimitiveValue<BSFixedString>::SerialiseString(BSBinarySerializer &) const;
template void PipboyPrimitiveValue<BSFixedString>::SerialiseString(Json::Value &) const;
template void PipboyPrimitiveValue<BSFixedString>::SerializeChanges(BSBinarySerializer &, bool);

#ifdef BETAVERSION
template void BSTObjectArena<PipboyObject *, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
#endif
