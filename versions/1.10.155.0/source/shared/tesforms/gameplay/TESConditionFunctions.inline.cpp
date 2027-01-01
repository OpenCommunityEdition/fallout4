// The inline functions and templates of headers that the original's compiler wrote out for TESConditionFunctions.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <functional>
#include <xtr1common>
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsmallarray.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptobjecttypeinfo.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/ai/iaitarget.h"
#include "shared/ai/ipackagedata.h"
#include "shared/camera/tescamerastate.h"

template IPackageDataAIWorldLocationHandle * BSBetaDyncast<IPackageDataAIWorldLocationHandle *, IPackageData *>(IPackageData *);
template unsigned int Find<BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>, TESCameraState *>, BSTSmallArrayHeapAllocator<104>, TESCameraState *>(BSTArray<BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>> const &, TESCameraState *const &, unsigned int, ArrayEqualFunctor<BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>, TESCameraState *> const &);
template bool IsInArray<BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>, TESCameraState *>, BSTSmallArrayHeapAllocator<104>, TESCameraState *>(BSTArray<BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>> const &, TESCameraState *const &, ArrayEqualFunctor<BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>, TESCameraState *> const &);
template bool IsInArray<BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>, TESCameraState *>(BSTArray<BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>> const &, TESCameraState *const &);
template BSScript::Object *&& std::forward<BSScript::Object *>(BSScript::Object *&);
template BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>();
template BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>();
template BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>();
template BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>();
template BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>();
template std::_Func_base<BSContainer::ForEachResult, BSScript::Object *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_base<BSContainer::ForEachResult, BSScript::Object *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>();
template std::_Func_class<BSContainer::ForEachResult, BSScript::Object *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_class<BSContainer::ForEachResult, BSScript::Object *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>();
template std::function<BSContainer::ForEachResult (BSScript::Object *)>::~function<BSContainer::ForEachResult (BSScript::Object *)>();
template BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>::operator==(BSScript::ObjectTypeInfo const *) const;
