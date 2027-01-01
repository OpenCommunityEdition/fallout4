// The inline functions and templates of headers that the original's compiler wrote out for TESConditionFunctions.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <functional>
#include <xtr1common>
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bsscript/bsscriptobject.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/combatgroup.h"
#include "game/ai/combat/combatmanager.h"
#include "game/ai/custompackages/alarmpackage.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/bgsattackdata.h"
#include "shared/ai/iaitarget.h"
#include "shared/ai/ipackagedata.h"

template IPackageDataAIWorldLocationHandle * BSBetaDyncast<IPackageDataAIWorldLocationHandle *, IPackageData *>(IPackageData *);
template BSScript::Object *&& std::forward<BSScript::Object *>(BSScript::Object *&);
template BSScrapArray<EquippedItem>::BSScrapArray<EquippedItem>();
template BSTArray<EquippedItem, BSScrapArrayAllocator>::BSTArray<EquippedItem, BSScrapArrayAllocator>();
template BSTArray<EquippedItem, BSScrapArrayAllocator>::~BSTArray<EquippedItem, BSScrapArrayAllocator>();
template std::_Func_base<BSContainer::ForEachResult, BSScript::Object *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_base<BSContainer::ForEachResult, BSScript::Object *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>();
template std::_Func_class<BSContainer::ForEachResult, BSScript::Object *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_class<BSContainer::ForEachResult, BSScript::Object *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>();
template std::function<BSContainer::ForEachResult (BSScript::Object *)>::~function<BSContainer::ForEachResult (BSScript::Object *)>();
template BGSAttackData * NiPointer<BGSAttackData>::operator->() const;
template void BSTArray<EquippedItem, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<EquippedItem, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template CombatTarget const & BSTArray<CombatTarget, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool BSSimpleList<Crime *>::IsEmpty() const;
template void const * BSTSmallArrayHeapAllocator<104>::QBuffer() const;
template CombatManager & BSTSingletonSDM<CombatManager, BSTSingletonSDMOpStaticBuffer>::QInstance();
template CombatManager & BSTSingletonSDMBase<BSTSDMTraits<CombatManager, BSTSingletonSDMOpStaticBuffer<CombatManager>>>::QInstance();
template CombatManager *& BSTSingletonSDMBase<BSTSDMTraits<CombatManager, BSTSingletonSDMOpStaticBuffer<CombatManager>>>::QInstancePtr();
template bool std::_Func_class<BSContainer::ForEachResult, BSScript::Object *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Local() const;
template void std::_Func_class<BSContainer::ForEachResult, BSScript::Object *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Set(std::_Func_base<BSContainer::ForEachResult, BSScript::Object *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> *);
template void std::_Func_class<BSContainer::ForEachResult, BSScript::Object *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Tidy();
