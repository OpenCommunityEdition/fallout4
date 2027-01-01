// The inline functions and templates of headers that the original's compiler wrote out for PipboyMapData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSInstancedQuestObjective;
class __declspec(dllexport) PlayerCamera;

#include <functional>
#include <xmemory0>
#include <xtr1common>
#include "bscompanion/bsbinaryserializer.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/bgsactorevents.h"
#include "game/ai/camera/playercamera.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/pipboyarray.h"
#include "game/interface/pipboyobject.h"
#include "game/interface/pipboyprimitivethrottledvalue.h"
#include "game/interface/pipboyprimitivevalue.h"
#include "game/interface/pipboythrottlemanager.h"
#include "game/interface/pipboyvalue.h"
#include "sdk/jsoncpp/include/json/json.h"
#include "shared/extradata/mapmarkerdata.h"
#include "shared/misc/bgslocalizedstring.h"
#include "shared/tesforms/character/bgsinstancedquestobjective.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool std::operator==<bool (unsigned char, unsigned char)>(std::function<bool (unsigned char, unsigned char)> const &, std::nullptr_t);
template bool std::operator==<bool (float, float)>(std::function<bool (float, float)> const &, std::nullptr_t);
template bool std::operator==<bool (bool, bool)>(std::function<bool (bool, bool)> const &, std::nullptr_t);
template bool std::operator!=<bool (unsigned char, unsigned char)>(std::function<bool (unsigned char, unsigned char)> const &, std::nullptr_t);
template bool std::operator!=<bool (float, float)>(std::function<bool (float, float)> const &, std::nullptr_t);
template bool std::operator!=<bool (bool, bool)>(std::function<bool (bool, bool)> const &, std::nullptr_t);
template unsigned int BSCRC32::CRC<MapMarkerData const *>(MapMarkerData const *const &, unsigned int);
template unsigned int BSCRC32::CRC<MapMarkerData const *>(MapMarkerData const *const &, unsigned int, BSIntToType<8>);
template void BSTArray<BSTEventSink<BGSActorCellEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BGSActorCellEvent> *const &>(unsigned int, unsigned int, BSTEventSink<BGSActorCellEvent> *const &);
template void BSTArray<BSTEventSink<PlayerUpdateEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<PlayerUpdateEvent> *const &>(unsigned int, unsigned int, BSTEventSink<PlayerUpdateEvent> *const &);
template BSTGlobalEvent::EventSource<PlayerUpdateEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerUpdateEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template PipboyPrimitiveValue<unsigned char> & PipboyObject::CreateMember<unsigned char>(BSFixedString const &, unsigned char const &);
template PipboyPrimitiveValue<BSStringT<char, -1, ::DynamicMemoryManagementPol>> & PipboyObject::CreateMember<BSStringT<char, -1, ::DynamicMemoryManagementPol>>(BSFixedString const &, BSStringT<char, -1, ::DynamicMemoryManagementPol> const &);
template PipboyPrimitiveValue<BGSLocalizedString> & PipboyObject::CreateMember<BGSLocalizedString>(BSFixedString const &, BGSLocalizedString const &);
template unsigned int Find<BSTEventSink<BGSActorCellEvent> *, ArrayEqualFunctor<BSTEventSink<BGSActorCellEvent> *, BSTEventSink<BGSActorCellEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BGSActorCellEvent> *>(BSTArray<BSTEventSink<BGSActorCellEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSActorCellEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BGSActorCellEvent> *, BSTEventSink<BGSActorCellEvent> *> const &);
template unsigned int Find<BSTEventSink<BGSActorCellEvent> *, BSTArrayHeapAllocator, BSTEventSink<BGSActorCellEvent> *>(BSTArray<BSTEventSink<BGSActorCellEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSActorCellEvent> *const &);
template unsigned int Find<BSTEventSink<PlayerUpdateEvent> *, ArrayEqualFunctor<BSTEventSink<PlayerUpdateEvent> *, BSTEventSink<PlayerUpdateEvent> *>, BSTArrayHeapAllocator, BSTEventSink<PlayerUpdateEvent> *>(BSTArray<BSTEventSink<PlayerUpdateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PlayerUpdateEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<PlayerUpdateEvent> *, BSTEventSink<PlayerUpdateEvent> *> const &);
template unsigned int Find<BSTEventSink<PlayerUpdateEvent> *, BSTArrayHeapAllocator, BSTEventSink<PlayerUpdateEvent> *>(BSTArray<BSTEventSink<PlayerUpdateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PlayerUpdateEvent> *const &);
template unsigned int PipboyArray::FindElement<PipboyObject>(PipboyObject const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<PipboyObject *>(BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, MapMarkerData const *const &, PipboyObject *&) const;
template PipboyPrimitiveValue<float> * PipboyObject::GetMember<PipboyPrimitiveValue<float>>(BSFixedString const &);
template PipboyPrimitiveValue<BSStringT<char, -1, ::DynamicMemoryManagementPol>> * PipboyObject::GetMember<PipboyPrimitiveValue<BSStringT<char, -1, ::DynamicMemoryManagementPol>>>(BSFixedString const &);
template PipboyObject * PipboyObject::GetMember<PipboyObject>(BSFixedString const &);
template PipboyPrimitiveValue<unsigned char> * PipboyObject::GetPrimitiveMember<unsigned char>(BSFixedString const &);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerUpdateEvent>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerUpdateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerUpdateEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template bool IsInArray<BSTEventSink<BGSActorCellEvent> *, ArrayEqualFunctor<BSTEventSink<BGSActorCellEvent> *, BSTEventSink<BGSActorCellEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BGSActorCellEvent> *>(BSTArray<BSTEventSink<BGSActorCellEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSActorCellEvent> *const &, ArrayEqualFunctor<BSTEventSink<BGSActorCellEvent> *, BSTEventSink<BGSActorCellEvent> *> const &);
template bool IsInArray<BSTEventSink<BGSActorCellEvent> *, BSTArrayHeapAllocator, BSTEventSink<BGSActorCellEvent> *>(BSTArray<BSTEventSink<BGSActorCellEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSActorCellEvent> *const &);
template bool IsInArray<BSTEventSink<PlayerUpdateEvent> *, ArrayEqualFunctor<BSTEventSink<PlayerUpdateEvent> *, BSTEventSink<PlayerUpdateEvent> *>, BSTArrayHeapAllocator, BSTEventSink<PlayerUpdateEvent> *>(BSTArray<BSTEventSink<PlayerUpdateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PlayerUpdateEvent> *const &, ArrayEqualFunctor<BSTEventSink<PlayerUpdateEvent> *, BSTEventSink<PlayerUpdateEvent> *> const &);
template bool IsInArray<BSTEventSink<PlayerUpdateEvent> *, BSTArrayHeapAllocator, BSTEventSink<PlayerUpdateEvent> *>(BSTArray<BSTEventSink<PlayerUpdateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PlayerUpdateEvent> *const &);
template void BSTGlobalEvent::RegisterSink<PlayerUpdateEvent>(BSTEventSink<PlayerUpdateEvent> *);
template unsigned __int64 BSBinarySerializer::Serialize<unsigned char>(unsigned char const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, MapMarkerData const *const &, PipboyObject *const &, BSTScatterTableKernel<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(MapMarkerData const *const &, PipboyObject *const &, BSTScatterTableKernel<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template void BSTGlobalEvent::UnregisterSink<PlayerUpdateEvent>(BSTEventSink<PlayerUpdateEvent> *);
template unsigned char && std::forward<unsigned char>(unsigned char &);
template PipboyObject *&& std::move<PipboyObject *&>(PipboyObject *&);
template BSTArray<BSTEventSink<PlayerUpdateEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTDefaultScatterTable<MapMarkerData const *, PipboyObject *>::BSTDefaultScatterTable();
template BSTEventSource<PlayerUpdateEvent>::BSTEventSource();
template BSTHashMap<MapMarkerData const *, PipboyObject *, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<MapMarkerData const *, PipboyObject *, BSTDefaultScatterTable<MapMarkerData const *, PipboyObject *>>>::BSTHashMapBase();
template BSTScatterTable<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<MapMarkerData const *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<MapMarkerData const *, PipboyObject *>::BSTScatterTableDefaultKVStorage(MapMarkerData const *const &, PipboyObject *const &);
template BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage> *, MapMarkerData const *const &, PipboyObject *const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerUpdateEvent>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerUpdateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerUpdateEvent>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerUpdateEvent>>::BSTSingletonSDMOpStaticBuffer();
template BSTGlobalEvent::EventSource<PlayerUpdateEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template PipboyPrimitiveThrottledValue<unsigned char>::PipboyPrimitiveThrottledValue(PipboyThrottleManager &, unsigned char, PipboyValue *, PipboyThrottleSettings<unsigned char> const &);
template PipboyPrimitiveThrottledValue<float>::PipboyPrimitiveThrottledValue(PipboyThrottleManager &, float, PipboyValue *, PipboyThrottleSettings<float> const &);
template PipboyPrimitiveThrottledValue<bool>::PipboyPrimitiveThrottledValue(PipboyThrottleManager &, bool, PipboyValue *, PipboyThrottleSettings<bool> const &);
template PipboyPrimitiveValue<unsigned char>::PipboyPrimitiveValue(unsigned char, PipboyValue *);
template PipboyPrimitiveValue<BSStringT<char, -1, ::DynamicMemoryManagementPol>>::PipboyPrimitiveValue(BSStringT<char, -1, ::DynamicMemoryManagementPol>, PipboyValue *);
template PipboyPrimitiveValue<BGSLocalizedString>::PipboyPrimitiveValue(BGSLocalizedString, PipboyValue *);
template std::allocator<std::_Func_class<bool, float, float, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator(std::allocator<std::_Func_class<bool, float, float, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>> const &);
template std::allocator<std::_Func_class<bool, float, float, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator();
template std::allocator<std::_Func_class<bool, bool, bool, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator(std::allocator<std::_Func_class<bool, bool, bool, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>> const &);
template std::allocator<std::_Func_class<bool, bool, bool, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator();
template std::function<bool (unsigned char, unsigned char)>::function(std::function<bool (unsigned char, unsigned char)> const &);
template std::function<bool (unsigned char, unsigned char)>::function();
template std::function<bool (float, float)>::function(std::function<bool (float, float)> const &);
template std::function<bool (float, float)>::function();
template std::function<bool (bool, bool)>::function(std::function<bool (bool, bool)> const &);
template std::function<bool (bool, bool)>::function();
template BSTArray<BSTEventSink<PlayerUpdateEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTEventSource<PlayerUpdateEvent>::~BSTEventSource();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerUpdateEvent>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerUpdateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerUpdateEvent>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerUpdateEvent>>::~BSTSingletonSDMOpStaticBuffer();
template BSTGlobalEvent::EventSource<PlayerUpdateEvent>::~EventSource();
template PipboyPrimitiveThrottledValue<unsigned char>::~PipboyPrimitiveThrottledValue();
template PipboyPrimitiveThrottledValue<float>::~PipboyPrimitiveThrottledValue();
template PipboyPrimitiveThrottledValue<bool>::~PipboyPrimitiveThrottledValue();
template PipboyPrimitiveValue<unsigned char>::~PipboyPrimitiveValue();
template PipboyPrimitiveValue<BSStringT<char, -1, ::DynamicMemoryManagementPol>>::~PipboyPrimitiveValue();
template PipboyPrimitiveValue<BGSLocalizedString>::~PipboyPrimitiveValue();
template std::_Func_base<bool, float, float, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_base();
template std::_Func_base<bool, bool, bool, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_base();
template std::_Func_class<bool, unsigned char, unsigned char, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_class();
template std::_Func_class<bool, float, float, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_class();
template std::_Func_class<bool, bool, bool, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_class();
template std::function<bool (unsigned char, unsigned char)>::~function();
template std::function<bool (float, float)>::~function();
template std::function<bool (bool, bool)>::~function();
template PipboyPrimitiveValue<unsigned char> & PipboyPrimitiveValue<unsigned char>::operator=(unsigned char);
template std::function<bool (unsigned char, unsigned char)> & std::function<bool (unsigned char, unsigned char)>::operator=(std::nullptr_t);
template std::function<bool (float, float)> & std::function<bool (float, float)>::operator=(std::nullptr_t);
template std::function<bool (bool, bool)> & std::function<bool (bool, bool)>::operator=(std::nullptr_t);
template void BSTScatterTableKernel<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(PipboyObject *const &);
template BSTEventSink<BGSActorCellEvent> *const & BSTArray<BSTEventSink<BGSActorCellEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<PlayerUpdateEvent> *const & BSTArray<BSTEventSink<PlayerUpdateEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSInstancedQuestObjective & BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>::operator[](unsigned int);
template bool ArrayEqualFunctor<BSTEventSink<BGSActorCellEvent> *, BSTEventSink<BGSActorCellEvent> *>::operator()(BSTEventSink<BGSActorCellEvent> *const &, BSTEventSink<BGSActorCellEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<PlayerUpdateEvent> *, BSTEventSink<PlayerUpdateEvent> *>::operator()(BSTEventSink<PlayerUpdateEvent> *const &, BSTEventSink<PlayerUpdateEvent> *const &) const;
template bool std::_Func_class<bool, unsigned char, unsigned char, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::operator()(unsigned char, unsigned char) const;
template bool std::_Func_class<bool, float, float, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::operator()(float, float) const;
template bool std::_Func_class<bool, bool, bool, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::operator()(bool, bool) const;
template unsigned int BSTArray<BSTEventSink<BGSActorCellEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BGSActorCellEvent> *const &);
template unsigned int BSTArray<BSTEventSink<PlayerUpdateEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<PlayerUpdateEvent> *const &);
template unsigned int BSTArray<PipboyObject *, BSTArrayHeapAllocator>::Add(PipboyObject *&&);
template unsigned int BSTArray<BSTEventSink<BGSActorCellEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<PlayerUpdateEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<PipboyObject *, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTArray<BSTEventSink<PlayerUpdateEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<MapMarkerData const *, PipboyObject *, BSTDefaultScatterTable<MapMarkerData const *, PipboyObject *>>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage> *, MapMarkerData const *const &, PipboyObject *const &);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerUpdateEvent>>::Destroy(BSTGlobalEvent::EventSource<PlayerUpdateEvent> *);
template void BSTArray<BSTEventSink<BGSActorCellEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<PlayerUpdateEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<MapMarkerData const *, PipboyObject *, BSTDefaultScatterTable<MapMarkerData const *, PipboyObject *>>>::GetAt(MapMarkerData const *const &, PipboyObject *&) const;
template BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, MapMarkerData const *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(MapMarkerData const *const &, PipboyObject *&) const;
template BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage> *);
template unsigned int BSTScatterTableDefaultHashPolicy<MapMarkerData const *>::Hash(MapMarkerData const *const &) const;
template BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerUpdateEvent>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerUpdateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerUpdateEvent>>>>::KillSDM();
template void BSTArray<BSTEventSink<BGSActorCellEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<PlayerUpdateEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void PipboyPrimitiveThrottledValue<unsigned char>::OnValueChanged();
template void PipboyPrimitiveThrottledValue<float>::OnValueChanged();
template void PipboyPrimitiveThrottledValue<bool>::OnValueChanged();
template void PipboyPrimitiveValue<unsigned char>::OnValueChanged();
template void PipboyPrimitiveValue<BSStringT<char, -1, ::DynamicMemoryManagementPol>>::OnValueChanged();
template void PipboyPrimitiveValue<BGSLocalizedString>::OnValueChanged();
template BSEventNotifyControl BSTGlobalEvent::EventSource<PlayerUpdateEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerUpdateEvent>>::QBuffer();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerUpdateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerUpdateEvent>>>>::QInitialized();
template BSTGlobalEvent::EventSource<PlayerUpdateEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerUpdateEvent>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<PlayerUpdateEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerUpdateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerUpdateEvent>>>>::QInstance();
template BSTGlobalEvent::EventSource<PlayerUpdateEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerUpdateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerUpdateEvent>>>>::QInstancePtr();
template unsigned int BSTHashMapBase<BSTHashMapTraits<MapMarkerData const *, PipboyObject *, BSTDefaultScatterTable<MapMarkerData const *, PipboyObject *>>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template void BSTEventSource<BGSActorCellEvent>::RegisterSink(BSTEventSink<BGSActorCellEvent> *);
template void BSTEventSource<PlayerUpdateEvent>::RegisterSink(BSTEventSink<PlayerUpdateEvent> *);
template void BSTScatterTableBase<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTArray<BSTEventSink<BGSActorCellEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<PlayerUpdateEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void PipboyPrimitiveValue<BSStringT<char, -1, ::DynamicMemoryManagementPol>>::SerialiseString(BSBinarySerializer &) const;
template void PipboyPrimitiveValue<BSStringT<char, -1, ::DynamicMemoryManagementPol>>::SerialiseString(Json::Value &) const;
template void PipboyPrimitiveValue<BGSLocalizedString>::SerialiseString(BSBinarySerializer &) const;
template void PipboyPrimitiveValue<BGSLocalizedString>::SerialiseString(Json::Value &) const;
template void PipboyPrimitiveValue<unsigned char>::Serialize(BSBinarySerializer &) const;
template void PipboyPrimitiveValue<unsigned char>::Serialize(Json::Value &) const;
template struct Emit<void (PipboyPrimitiveValue<BSStringT<char, -1, DynamicMemoryManagementPol> >::*)(BSBinarySerializer &) const, &PipboyPrimitiveValue<BSStringT<char, -1, DynamicMemoryManagementPol> >::Serialize>;
template struct Emit<void (PipboyPrimitiveValue<BGSLocalizedString>::*)(BSBinarySerializer &) const, &PipboyPrimitiveValue<BGSLocalizedString>::Serialize>;
template void PipboyPrimitiveValue<unsigned char>::SerializeChanges(BSBinarySerializer &, bool);
template void PipboyPrimitiveValue<BSStringT<char, -1, ::DynamicMemoryManagementPol>>::SerializeChanges(BSBinarySerializer &, bool);
template void PipboyPrimitiveValue<BGSLocalizedString>::SerializeChanges(BSBinarySerializer &, bool);
template bool BSTHashMapBase<BSTHashMapTraits<MapMarkerData const *, PipboyObject *, BSTDefaultScatterTable<MapMarkerData const *, PipboyObject *>>>::SetAt(MapMarkerData const *const &, PipboyObject *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(MapMarkerData const *const &, PipboyObject *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<MapMarkerData const *, PipboyObject *>::SetValue(PipboyObject *const &);
template void BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>::SetValue(PipboyObject *const &);
template void BSTEventSource<BGSActorCellEvent>::UnregisterSink(BSTEventSink<BGSActorCellEvent> *);
template void BSTEventSource<PlayerUpdateEvent>::UnregisterSink(BSTEventSink<PlayerUpdateEvent> *);
template bool std::_Func_class<bool, unsigned char, unsigned char, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Empty() const;
template bool std::_Func_class<bool, float, float, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Empty() const;
template bool std::_Func_class<bool, bool, bool, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Empty() const;
template bool std::_Func_class<bool, unsigned char, unsigned char, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Local() const;
template bool std::_Func_class<bool, float, float, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Local() const;
template bool std::_Func_class<bool, bool, bool, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Local() const;
template void std::_Func_class<bool, unsigned char, unsigned char, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Reset(std::_Func_class<bool, unsigned char, unsigned char, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> const &);
template void std::_Func_class<bool, unsigned char, unsigned char, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Reset();
template void std::_Func_class<bool, float, float, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Reset(std::_Func_class<bool, float, float, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> const &);
template void std::_Func_class<bool, float, float, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Reset();
template void std::_Func_class<bool, bool, bool, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Reset(std::_Func_class<bool, bool, bool, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> const &);
template void std::_Func_class<bool, bool, bool, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Reset();
template void std::_Func_class<bool, unsigned char, unsigned char, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Set(std::_Func_base<bool, unsigned char, unsigned char, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> *);
template void std::_Func_class<bool, float, float, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Set(std::_Func_base<bool, float, float, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> *);
template void std::_Func_class<bool, bool, bool, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Set(std::_Func_base<bool, bool, bool, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> *);
template void std::_Func_class<bool, unsigned char, unsigned char, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Tidy();
template void std::_Func_class<bool, float, float, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Tidy();
template void std::_Func_class<bool, bool, bool, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Tidy();
