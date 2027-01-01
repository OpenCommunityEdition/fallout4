// The inline functions and templates of headers that the original's compiler wrote out for Actor_Magic.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESSpellList;
class __declspec(dllexport) SpellItem;
class __declspec(dllexport) ActorValue;
class __declspec(dllexport) EffectSetting;
class __declspec(dllexport) BGSCureEvent;
class __declspec(dllexport) BGSInfectionEvent;
class __declspec(dllexport) BGSNewVoicePowerEvent;
class __declspec(dllexport) IngredientItem;

#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsmallarray.h"
#include "shared/ai/actorvalue.h"
#include "shared/events/bgsmiscevents.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/formcomponents/tesspelllist.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/enchantmentitem.h"
#include "shared/magic/ingredientitem.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/spellitem.h"
#include "shared/tesforms/character/bgsrefalias.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobject.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool BGSObjectInstance::operator==<TESBoundObject>(TESBoundObject *) const;
template unsigned int BGSStoryEventManager::AddEvent<BGSCureEvent>(BGSCureEvent const &);
template unsigned int BGSStoryEventManager::AddEvent<BGSInfectionEvent>(BGSInfectionEvent const &);
template unsigned int BGSStoryEventManager::AddEvent<BGSNewVoicePowerEvent>(BGSNewVoicePowerEvent const &);
template EnchantmentItem * BSBetaDyncast<EnchantmentItem *, MagicItem *>(MagicItem *);
template unsigned int Find<SpellItem *, ArrayEqualFunctor<SpellItem *, SpellItem *>, BSTSmallArrayHeapAllocator<8>, SpellItem *>(BSTArray<SpellItem *, BSTSmallArrayHeapAllocator<8>> const &, SpellItem *const &, unsigned int, ArrayEqualFunctor<SpellItem *, SpellItem *> const &);
template unsigned int Find<SpellItem *, BSTSmallArrayHeapAllocator<8>, SpellItem *>(BSTArray<SpellItem *, BSTSmallArrayHeapAllocator<8>> const &, SpellItem *const &);
template BSTArrayConstIterator<SpellItem *>::BSTArrayConstIterator(SpellItem *const *);
template BSTArrayIterator<SpellItem *>::BSTArrayIterator(SpellItem **);
template BSTArrayConstIterator<SpellItem *>::~BSTArrayConstIterator();
template BSTArrayIterator<SpellItem *>::~BSTArrayIterator();
template bool BSTArrayConstIterator<SpellItem *>::operator!=(BSTArrayConstIterator<SpellItem *> const &) const;
template SpellItem *const & BSTArray<SpellItem *, BSTSmallArrayHeapAllocator<8>>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<SpellItem *, SpellItem *>::operator()(SpellItem *const &, SpellItem *const &) const;
template bool BSSimpleList<SpellItem *>::IsEmpty() const;
template void BSTArray<SpellItem *, BSTSmallArrayHeapAllocator<8>>::MoveItems(unsigned int, unsigned int, unsigned int);
template struct Emit<const BSTArray<SpellItem *, BSTArrayHeapAllocator> * (BGSRefAlias::*)() const, &BGSRefAlias::QAliasSpellArray>;
template void BSTArray<SpellItem *, BSTSmallArrayHeapAllocator<8>>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<SpellItem *> BSTArray<SpellItem *, BSTSmallArrayHeapAllocator<8>>::begin();
template BSTArrayConstIterator<SpellItem *> BSTArray<SpellItem *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<SpellItem *> BSTArray<SpellItem *, BSTSmallArrayHeapAllocator<8>>::end();
template BSTArrayConstIterator<SpellItem *> BSTArray<SpellItem *, BSTArrayHeapAllocator>::end() const;
