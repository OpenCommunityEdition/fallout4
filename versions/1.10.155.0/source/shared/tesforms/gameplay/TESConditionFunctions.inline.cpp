// The inline functions and templates of headers that the original's compiler wrote out for TESConditionFunctions.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <functional>
#include <xtr1common>
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptobjecttypeinfo.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/combatmanager.h"
#include "game/ai/custompackages/alarmpackage.h"
#include "shared/ai/iaitarget.h"
#include "shared/ai/ipackagedata.h"
#include "shared/camera/tescamerastate.h"
#include "shared/tesforms/gameplay/tesscript.h"
#include "shared/tesforms/gameplay/tesscriptshared.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template IPackageDataAIWorldLocationHandle * BSBetaDyncast<IPackageDataAIWorldLocationHandle *, IPackageData *>(IPackageData *);
template unsigned int Find<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, TESCameraState *>, BSTSmallArrayHeapAllocator<104>, TESCameraState *>(BSTArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>> const &, TESCameraState *const &, unsigned int, ArrayEqualFunctor<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, TESCameraState *> const &);
template bool IsInArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, TESCameraState *>, BSTSmallArrayHeapAllocator<104>, TESCameraState *>(BSTArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>> const &, TESCameraState *const &, ArrayEqualFunctor<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, TESCameraState *> const &);
template bool IsInArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>, TESCameraState *>(BSTArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>> const &, TESCameraState *const &);
template BSScript::Object *&& std::forward<BSScript::Object *>(BSScript::Object *&);
template BSScrapArray<EquippedItem>::BSScrapArray();
template BSTArray<EquippedItem, BSScrapArrayAllocator>::BSTArray();
template BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<BSScript::ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSScript::ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSScript::ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTArray<EquippedItem, BSScrapArrayAllocator>::~BSTArray();
template BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<BSScript::ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template std::_Func_base<BSContainer::ForEachResult, BSScript::Object *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_base();
template std::_Func_class<BSContainer::ForEachResult, BSScript::Object *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_class();
template std::function<BSContainer::ForEachResult (BSScript::Object *)>::~function();
template BSTSmartPointer<BSScript::ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSScript::ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSScript::ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTSmartPointer<BSScript::ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount>::operator==(BSScript::ObjectTypeInfo const *) const;
template bool BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>::operator==(TESCameraState const *) const;
template bool BSTSmartPointer<BSScript::ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount>::operator!=(BSScript::ObjectTypeInfo const *) const;
template BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount> const & BSTArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, TESCameraState *>::operator()(BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount> const &, TESCameraState *const &) const;
template BSScript::ObjectTypeInfo * BSTSmartPointerIntrusiveRefCount<BSScript::ObjectTypeInfo>::Acquire(BSScript::ObjectTypeInfo *);
template void BSTArray<EquippedItem, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<EquippedItem, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template struct Emit<SCRIPT_HEADER * (Script::*)(), &Script::GetHeader>;
template TESCameraState * BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template bool BSSimpleList<Crime *>::IsEmpty() const;
template void const * BSTSmallArrayHeapAllocator<104>::QBuffer() const;
template CombatManager & BSTSingletonSDM<CombatManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template CombatManager & BSTSingletonSDMBase<BSTSDMTraits<CombatManager, BSTSingletonSDMOpStaticBuffer<CombatManager>>>::QInstance();
template CombatManager *& BSTSingletonSDMBase<BSTSDMTraits<CombatManager, BSTSingletonSDMOpStaticBuffer<CombatManager>>>::QInstancePtr();
template void BSTSmartPointerIntrusiveRefCount<BSScript::Object>::Release(BSScript::Object *);
template void BSTSmartPointerIntrusiveRefCount<BSScript::ObjectTypeInfo>::Release(BSScript::ObjectTypeInfo *);
template bool std::_Func_class<BSContainer::ForEachResult, BSScript::Object *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Local() const;
template void std::_Func_class<BSContainer::ForEachResult, BSScript::Object *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Set(std::_Func_base<BSContainer::ForEachResult, BSScript::Object *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> *);
template void std::_Func_class<BSContainer::ForEachResult, BSScript::Object *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Tidy();
