// The inline functions and templates of headers that the original's compiler wrote out for BGSGameScriptDistanceEventHandler.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <functional>
#include <xtr1common>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/bstscrapstlallocator.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamescriptutils.h"
#include "game/script/eventhandlers/bgsgamescriptdistanceeventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptdistanceeventhandler.local.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/world/tesobjectrefr.h"

BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESObjectREFR)(const TESObjectREFR *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESObjectREFR>;
void (*pBSScript_Internal_BindCObject_TESObjectREFR)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESObjectREFR *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESObjectREFR>;
template void BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConstructItems<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount> const &>(unsigned int, unsigned int, BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[24]>(char const (&)[24], BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[97]>(char const (&)[97], BSScript::ErrorLogger::Severity) const;
template GameScript::Internal::DistanceEventData::EventType && std::forward<GameScript::Internal::DistanceEventData::EventType>(GameScript::Internal::DistanceEventData::EventType &);
template BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount> const *);
template BSTArrayConstIterator<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTArrayConstIterator<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>> const &);
template BSTArrayIterator<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount> *);
template BSTArrayIterator<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTArrayIterator<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>> const &);
template BSTSingletonSDM<GameScript::DistanceEventHandler, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<GameScript::DistanceEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::DistanceEventHandler>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<GameScript::DistanceEventHandler>::BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::Internal::DistanceEventData *);
template BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayIterator();
template BSTSingletonSDM<GameScript::DistanceEventHandler, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<GameScript::DistanceEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::DistanceEventHandler>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<GameScript::DistanceEventHandler>::~BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTThreadScrapFunction<void (BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> const &, TESObjectREFR *, TESObjectREFR *, float, GameScript::Internal::DistanceEventData::EventType)>::~BSTThreadScrapFunction();
template std::_Func_base<void, BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> const &, TESObjectREFR *, TESObjectREFR *, float, GameScript::Internal::DistanceEventData::EventType, std::_Nil, std::_Nil>::~_Func_base();
template std::_Func_class<void, BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> const &, TESObjectREFR *, TESObjectREFR *, float, GameScript::Internal::DistanceEventData::EventType, std::_Nil, std::_Nil>::~_Func_class();
template std::function<void (BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> const &, TESObjectREFR *, TESObjectREFR *, float, GameScript::Internal::DistanceEventData::EventType)>::~function();
template BSTArrayIterator<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>> const & BSTArrayIterator<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>>::operator=(BSTArrayIterator<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>> const &);
template BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>::operator=(GameScript::Internal::DistanceEventData *);
template bool BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>::operator==(GameScript::Internal::DistanceEventData const *) const;
template bool BSTArrayConstIterator<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>>::operator!=(BSTArrayConstIterator<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>> const &) const;
template bool BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>::operator!=(GameScript::Internal::DistanceEventData const *) const;
template GameScript::Internal::DistanceEventData * BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount> const & BSTArrayConstIterator<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>>::operator*() const;
template BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount> & BSTArrayIterator<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>>::operator*() const;
template BSTArrayConstIterator<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>> & BSTArrayConstIterator<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>>::operator++();
template BSTArrayIterator<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>> & BSTArrayIterator<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>>::operator++();
template void std::_Func_class<void, BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> const &, TESObjectREFR *, TESObjectREFR *, float, GameScript::Internal::DistanceEventData::EventType, std::_Nil, std::_Nil>::operator()(BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> const &, TESObjectREFR *, TESObjectREFR *, float, GameScript::Internal::DistanceEventData::EventType) const;
template GameScript::Internal::DistanceEventData * BSTSmartPointerIntrusiveRefCount<GameScript::Internal::DistanceEventData>::Acquire(GameScript::Internal::DistanceEventData *);
template unsigned int BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Add(BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>>);
template void BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTSmartPointerIntrusiveRefCount<GameScript::Internal::DistanceEventData>::Release(GameScript::Internal::DistanceEventData *);
template void BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>>);
template BSTArrayIterator<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>>);
template void BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool std::_Func_class<void, BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> const &, TESObjectREFR *, TESObjectREFR *, float, GameScript::Internal::DistanceEventData::EventType, std::_Nil, std::_Nil>::_Local() const;
template void std::_Func_class<void, BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> const &, TESObjectREFR *, TESObjectREFR *, float, GameScript::Internal::DistanceEventData::EventType, std::_Nil, std::_Nil>::_Set(std::_Func_base<void, BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> const &, TESObjectREFR *, TESObjectREFR *, float, GameScript::Internal::DistanceEventData::EventType, std::_Nil, std::_Nil> *);
template void std::_Func_class<void, BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> const &, TESObjectREFR *, TESObjectREFR *, float, GameScript::Internal::DistanceEventData::EventType, std::_Nil, std::_Nil>::_Tidy();
template BSTArrayIterator<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::end() const;
