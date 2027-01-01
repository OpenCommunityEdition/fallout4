// The inline functions and templates of headers that the original's compiler wrote out for BGSTESObjectREFRBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace GameScript { class __declspec(dllexport) AnimCallbackMgr; }
class __declspec(dllexport) IOManager;

#include <functional>
#include <xtr1common>
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
#include "bsmain/iomanager.h"
#include "bsscript/bsscriptarraywrapper.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsstorage.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/eventhandlers/bgsgamescriptanimcallbackmgr.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/tesforms/gameplay/bgscomponent.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/bgslocationreftype.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int BSTArray<BGSComponent const *, BSScrapArrayAllocator>::Add<BGSComponent *>(BGSComponent *);
template unsigned int BSTArray<TESForm *, BSScrapArrayAllocator>::Add<TESBoundObject *>(TESBoundObject *);
template unsigned int BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>::Add<TESForm *, BGSTypedFormValuePair::SharedVal>(TESForm *, BGSTypedFormValuePair::SharedVal);
template unsigned int AddUnique<TESBoundObject *, BSScrapArrayAllocator>(BSTArray<TESBoundObject *, BSScrapArrayAllocator> &, TESBoundObject *const &);
template void BSTArray<BGSLocationRefType *, BSScrapArrayAllocator>::ConstructItems<BGSLocationRefType *const &>(unsigned int, unsigned int, BGSLocationRefType *const &);
template void BSTArray<BGSComponent const *, BSScrapArrayAllocator>::ConstructItems<BGSComponent *>(unsigned int, unsigned int, BGSComponent *);
template void BSTArray<TESForm *, BSScrapArrayAllocator>::ConstructItems<TESBoundObject *>(unsigned int, unsigned int, TESBoundObject *);
template void BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>::ConstructItems<TESForm *, BGSTypedFormValuePair::SharedVal>(unsigned int, unsigned int, TESForm *, BGSTypedFormValuePair::SharedVal);
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[17]>(char const (&)[17], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[23]>(char const (&)[23], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[23]>(char const (&)[23], BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[31]>(char const (&)[31], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[73]>(char const (&)[73], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[86]>(char const (&)[86], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[89]>(char const (&)[89], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[97]>(char const (&)[97], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[100]>(char const (&)[100], unsigned int, BSScript::ErrorLogger::Severity) const;
template BSStorageDefs::ErrorCode BSStorage::Read<float>(float &) const;
template BSStorageDefs::ErrorCode BSStorage::Write<float>(float);
template void BSStorageDefs::StreamBuffer::Write<float>(float);
template BSStorageDefs::ErrorCode BSStorage::Write<bool>(bool);
template void BSStorageDefs::StreamBuffer::Write<bool>(bool);
template ExtraDataList & std::forward<ExtraDataList &>(ExtraDataList &);
template std::function<void (ExtraDataList &)> && std::forward<std::function<void (ExtraDataList &)>>(std::function<void (ExtraDataList &)> &);
template GameScript::AnimCallbackMgr::AnimEvent && std::move<GameScript::AnimCallbackMgr::AnimEvent &>(GameScript::AnimCallbackMgr::AnimEvent &);
template BSScrapArray<BGSLocationRefType *>::BSScrapArray(unsigned int);
template BSScrapArray<BGSComponent const *>::BSScrapArray();
template BSTArray<BGSLocationRefType *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BGSComponent const *, BSScrapArrayAllocator>::BSTArray();
template BSTArrayConstIterator<BGSComponent const *>::BSTArrayConstIterator(BGSComponent const *const *);
template BSTArrayIterator<BGSComponent const *>::BSTArrayIterator(BGSComponent const **);
template BSTDefaultScatterTable<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>>::BSTDefaultScatterTable<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>>();
template BSTHashMap<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>::BSTHashMap<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>>>>::BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>>>>();
template BSTScatterTable<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTSingletonSDM<GameScript::AnimCallbackMgr, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<GameScript::AnimCallbackMgr, BSTSingletonSDMOpStaticBuffer<GameScript::AnimCallbackMgr>>>::BSTSingletonSDMBase<BSTSDMTraits<GameScript::AnimCallbackMgr, BSTSingletonSDMOpStaticBuffer<GameScript::AnimCallbackMgr>>>();
template BSTSingletonSDMOpStaticBuffer<GameScript::AnimCallbackMgr>::BSTSingletonSDMOpStaticBuffer();
template BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>::BSTTuple(TESForm *const &, BGSTypedFormValuePair::SharedVal const &);
template std::function<void (ExtraDataList &)>::function(std::function<void (ExtraDataList &)> &&);
template BSTArray<BGSLocationRefType *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BGSComponent const *, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<BGSComponent const *>::~BSTArrayConstIterator();
template BSTArrayIterator<BGSComponent const *>::~BSTArrayIterator();
template BSTDefaultScatterTable<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>>::~BSTDefaultScatterTable<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>>();
template BSTHashMap<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>::~BSTHashMap<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>>>>::~BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>>>>();
template BSTScatterTable<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTSingletonSDM<GameScript::AnimCallbackMgr, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<GameScript::AnimCallbackMgr, BSTSingletonSDMOpStaticBuffer<GameScript::AnimCallbackMgr>>>::~BSTSingletonSDMBase<BSTSDMTraits<GameScript::AnimCallbackMgr, BSTSingletonSDMOpStaticBuffer<GameScript::AnimCallbackMgr>>>();
template BSTSingletonSDMOpStaticBuffer<GameScript::AnimCallbackMgr>::~BSTSingletonSDMOpStaticBuffer();
template std::_Func_base<void, ExtraDataList &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_base();
template std::_Func_class<void, ExtraDataList &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_class();
template std::function<void (ExtraDataList &)>::~function();
template bool BSTArrayConstIterator<BGSComponent const *>::operator!=(BSTArrayConstIterator<BGSComponent const *> const &) const;
template float const & BSTArray<float, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BGSLocationRefType *const & BSTArray<BGSLocationRefType *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template void std::_Func_class<void, ExtraDataList &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::operator()(ExtraDataList &) const;
template unsigned int BSTArray<BGSLocationRefType *, BSScrapArrayAllocator>::Add(BGSLocationRefType *const &);
template unsigned int BSTArray<GameScript::AnimCallbackMgr::AnimEvent, BSTArrayHeapAllocator>::Add(GameScript::AnimCallbackMgr::AnimEvent &&);
template unsigned int BSTArray<BGSLocationRefType *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSComponent const *, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<BGSLocationRefType *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BGSComponent const *, BSScrapArrayAllocator>::Clear(bool);
template GameScript::AnimCallbackMgr * BSTSingletonSDMOpStaticBuffer<GameScript::AnimCallbackMgr>::Create();
template void BSTSingletonSDMOpStaticBuffer<GameScript::AnimCallbackMgr>::Destroy(GameScript::AnimCallbackMgr *);
template void BSTArray<BGSLocationRefType *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSComponent const *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template TESForm *const & BSTArray<TESForm *, BSScrapArrayAllocator>::GetAt(BSTArrayConstIterator<TESForm *>) const;
template unsigned int BSTArray<TESForm *, BSScrapArrayAllocator>::GetIndex(BSTArrayIterator<TESForm *>);
template void BSTSingletonSDM<GameScript::AnimCallbackMgr, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::AnimCallbackMgr, BSTSingletonSDMOpStaticBuffer<GameScript::AnimCallbackMgr>>>::InitSDM();
template bool BSTArray<BGSLocationRefType *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTSingletonSDM<GameScript::AnimCallbackMgr, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::AnimCallbackMgr, BSTSingletonSDMOpStaticBuffer<GameScript::AnimCallbackMgr>>>::KillSDM();
template void BSTArray<TESForm *, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void * BSTSingletonSDMOpStaticBuffer<GameScript::AnimCallbackMgr>::QBuffer();
template struct Emit<bool (BGSInventoryItem::ModifyModDataFunctor::*)() const, &BGSInventoryItem::ModifyModDataFunctor::QEquipLocked>;
template struct Emit<TESBoundObject * (BGSInventoryItem::ModifyModDataFunctor::*)() const, &BGSInventoryItem::ModifyModDataFunctor::QFoundObject>;
template BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSScript::Variable BSScript::ArrayWrapper<float>::QVariable() const;
template BSScript::Variable BSScript::ArrayWrapper<BGSLocationRefType *>::QVariable() const;
template void BSTArray<TESForm *, BSScrapArrayAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<TESForm *> BSTArray<TESForm *, BSScrapArrayAllocator>::RemoveAt(BSTArrayIterator<TESForm *>);
template bool std::_Func_class<void, ExtraDataList &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Local() const;
template void std::_Func_class<void, ExtraDataList &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Resetm(std::_Func_class<void, ExtraDataList &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> &&);
template void std::_Func_class<void, ExtraDataList &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Set(std::_Func_base<void, ExtraDataList &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> *);
template void std::_Func_class<void, ExtraDataList &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Tidy();
template BSTArrayIterator<BGSComponent const *> BSTArray<BGSComponent const *, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BGSComponent const *> BSTArray<BGSComponent const *, BSScrapArrayAllocator>::end();
