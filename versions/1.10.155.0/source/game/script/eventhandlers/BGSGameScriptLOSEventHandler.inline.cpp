// The inline functions and templates of headers that the original's compiler wrote out for BGSGameScriptLOSEventHandler.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <functional>
#include <xtr1common>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/bstscrapstlallocator.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscripttypetraitsobject.inl"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamescriptutils.h"
#include "game/script/eventhandlers/bgsgamescriptloseventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptloseventhandler.local.h"
#include "shared/tesforms/world/tesobjectrefr.h"

// A constructor that is a template, used for an object of the same type, cannot be named in an explicit instantiation.
template <class Object>
Object EmitCopy(const Object &aOther) {
    return aOther;
}

BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESObjectREFR)(const TESObjectREFR *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESObjectREFR>;
void (*pBSScript_Internal_BindCObject_TESObjectREFR)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESObjectREFR *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESObjectREFR>;
template BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::Internal::LOSDetectionEventData *);
template BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::Internal::LOSDirectEventData *);
template BSTSmartPointer<GameScript::Internal::LOSEventData, BSTSmartPointerIntrusiveRefCount> EmitCopy<BSTSmartPointer<GameScript::Internal::LOSEventData, BSTSmartPointerIntrusiveRefCount>>(const BSTSmartPointer<GameScript::Internal::LOSEventData, BSTSmartPointerIntrusiveRefCount> &);
template void BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConstructItems<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount> const &>(unsigned int, unsigned int, BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[19]>(char const (&)[19], BSScript::ErrorLogger::Severity) const;
template BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount> const *);
template BSTArrayConstIterator<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTArrayConstIterator<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>> const &);
template BSTArrayIterator<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount> *);
template BSTArrayIterator<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTArrayIterator<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>> const &);
template BSTSingletonSDM<GameScript::LOSEventHandler, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<GameScript::LOSEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::LOSEventHandler>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<GameScript::LOSEventHandler>::BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayIterator();
template BSTSingletonSDM<GameScript::LOSEventHandler, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<GameScript::LOSEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::LOSEventHandler>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<GameScript::LOSEventHandler>::~BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTThreadScrapFunction<void (BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> const &, bool, TESObjectREFR *, TESObjectREFR *)>::~BSTThreadScrapFunction();
template std::_Func_base<void, BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> const &, bool, TESObjectREFR *, TESObjectREFR *, std::_Nil, std::_Nil, std::_Nil>::~_Func_base();
template std::_Func_class<void, BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> const &, bool, TESObjectREFR *, TESObjectREFR *, std::_Nil, std::_Nil, std::_Nil>::~_Func_class();
template std::function<void (BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> const &, bool, TESObjectREFR *, TESObjectREFR *)>::~function();
template BSTArrayIterator<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>> const & BSTArrayIterator<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>>::operator=(BSTArrayIterator<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>> const &);
template BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>::operator=(GameScript::Internal::LOSEventData *);
template BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSScript::Object *);
template bool BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>::operator==(GameScript::Internal::LOSEventData const *) const;
template bool BSTArrayConstIterator<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>>::operator!=(BSTArrayConstIterator<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>> const &) const;
template bool BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>::operator!=(GameScript::Internal::LOSEventData const *) const;
template BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount> & BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int);
template GameScript::Internal::LOSEventData * BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount> const & BSTArrayConstIterator<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>>::operator*() const;
template BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount> & BSTArrayIterator<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>>::operator*() const;
template BSTArrayConstIterator<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>> & BSTArrayConstIterator<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>>::operator++();
template BSTArrayIterator<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>> & BSTArrayIterator<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>>::operator++();
template void std::_Func_class<void, BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> const &, bool, TESObjectREFR *, TESObjectREFR *, std::_Nil, std::_Nil, std::_Nil>::operator()(BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> const &, bool, TESObjectREFR *, TESObjectREFR *) const;
template GameScript::Internal::LOSDetectionEventData * BSTSmartPointerIntrusiveRefCount<GameScript::Internal::LOSDetectionEventData>::Acquire(GameScript::Internal::LOSDetectionEventData *);
template GameScript::Internal::LOSDirectEventData * BSTSmartPointerIntrusiveRefCount<GameScript::Internal::LOSDirectEventData>::Acquire(GameScript::Internal::LOSDirectEventData *);
template GameScript::Internal::LOSEventData * BSTSmartPointerIntrusiveRefCount<GameScript::Internal::LOSEventData>::Acquire(GameScript::Internal::LOSEventData *);
template unsigned int BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Add(BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Clear(bool);
template BSScript::Variable BSScript::TypeTraits<TESObjectREFR *>::CreateVarFromValue(TESObjectREFR *, BSScript::IVirtualMachine &);
template void BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>>);
template GameScript::Internal::LOSEventData * BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template void BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTSmartPointerIntrusiveRefCount<GameScript::Internal::LOSEventData>::Release(GameScript::Internal::LOSEventData *);
template void BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>>);
template BSTArrayIterator<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>>);
template void BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool std::_Func_class<void, BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> const &, bool, TESObjectREFR *, TESObjectREFR *, std::_Nil, std::_Nil, std::_Nil>::_Local() const;
template void std::_Func_class<void, BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> const &, bool, TESObjectREFR *, TESObjectREFR *, std::_Nil, std::_Nil, std::_Nil>::_Set(std::_Func_base<void, BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> const &, bool, TESObjectREFR *, TESObjectREFR *, std::_Nil, std::_Nil, std::_Nil> *);
template void std::_Func_class<void, BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> const &, bool, TESObjectREFR *, TESObjectREFR *, std::_Nil, std::_Nil, std::_Nil>::_Tidy();
template BSTArrayIterator<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::end() const;
