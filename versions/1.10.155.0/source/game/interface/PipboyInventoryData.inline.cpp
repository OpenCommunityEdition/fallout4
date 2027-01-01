// The inline functions and templates of headers that the original's compiler wrote out for PipboyInventoryData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Json { class __declspec(dllexport) StaticString; }
class __declspec(dllexport) ActorValue;
class __declspec(dllexport) BGSInventoryEquipSlots;

#include "bscompanion/bsbinaryserializer.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstset.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actorequipmanager.h"
#include "game/interface/pipboyarray.h"
#include "game/interface/pipboyobject.h"
#include "game/interface/pipboyprimitivevalue.h"
#include "game/interface/pipboyvalue.h"
#include "sdk/jsoncpp/include/json/json.h"
#include "shared/ai/actorvalue.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/misc/bgsinventoryequipslots.h"
#include "shared/tesforms/gameplay/bgscomponent.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/objects/tesobjectweap.h"

template unsigned int BSCRC32::CRC<BGSComponent const *>(BGSComponent const *const &, unsigned int);
template unsigned int BSCRC32::CRC<BGSComponent const *>(BGSComponent const *const &, unsigned int, BSIntToType<8>);
template unsigned int BSCRC32::CRC<ENUM_FORM_ID>(ENUM_FORM_ID const &, unsigned int);
template unsigned int BSCRC32::CRC<ENUM_FORM_ID>(ENUM_FORM_ID const &, unsigned int, BSIntToType<4>);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSComponent const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSComponent const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage> *, unsigned int, BGSComponent const *const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSComponent const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
template void BSTArray<BSTEventSink<ActorEquipManagerEvent::Event> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<ActorEquipManagerEvent::Event> *const &>(unsigned int, unsigned int, BSTEventSink<ActorEquipManagerEvent::Event> *const &);
template void BSTArray<PipboyObject *, BSTArrayHeapAllocator>::ConstructItems<PipboyObject *const &>(unsigned int, unsigned int, PipboyObject *const &);
template PipboyPrimitiveValue<unsigned int> & PipboyArray::CreateElement<unsigned int>(unsigned int);
template PipboyObject & PipboyArray::CreateElement<PipboyObject>();
template PipboyPrimitiveValue<bool> & PipboyArray::CreateElement<bool>(bool);
template PipboyPrimitiveValue<unsigned int> & PipboyArray::CreateElementAt<unsigned int>(unsigned int, unsigned int, bool);
template PipboyPrimitiveValue<int> & PipboyObject::CreateMember<int>(BSFixedString const &, int const &);
template PipboyPrimitiveValue<unsigned int> & PipboyObject::CreateMember<unsigned int>(BSFixedString const &, unsigned int const &);
template PipboyPrimitiveValue<float> & PipboyObject::CreateMember<float>(BSFixedString const &, float const &);
template PipboyPrimitiveValue<BSFixedStringCS> & PipboyObject::CreateMember<BSFixedStringCS>(BSFixedString const &, BSFixedStringCS const &);
template PipboyPrimitiveValue<bool> & PipboyObject::CreateMember<bool>(BSFixedString const &, bool const &);
template unsigned int Find<BSTEventSink<ActorEquipManagerEvent::Event> *, ArrayEqualFunctor<BSTEventSink<ActorEquipManagerEvent::Event> *, BSTEventSink<ActorEquipManagerEvent::Event> *>, BSTArrayHeapAllocator, BSTEventSink<ActorEquipManagerEvent::Event> *>(BSTArray<BSTEventSink<ActorEquipManagerEvent::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<ActorEquipManagerEvent::Event> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<ActorEquipManagerEvent::Event> *, BSTEventSink<ActorEquipManagerEvent::Event> *> const &);
template unsigned int Find<BSTEventSink<ActorEquipManagerEvent::Event> *, BSTArrayHeapAllocator, BSTEventSink<ActorEquipManagerEvent::Event> *>(BSTArray<BSTEventSink<ActorEquipManagerEvent::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<ActorEquipManagerEvent::Event> *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSComponent const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<PipboyObject *>(BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSComponent const *const &, PipboyObject *&) const;
template PipboyPrimitiveValue<unsigned int> * PipboyArray::GetElement<PipboyPrimitiveValue<unsigned int>>(unsigned int);
template PipboyPrimitiveValue<int> * PipboyObject::GetMember<PipboyPrimitiveValue<int>>(BSFixedString const &);
template PipboyPrimitiveValue<unsigned int> * PipboyObject::GetMember<PipboyPrimitiveValue<unsigned int>>(BSFixedString const &);
template PipboyPrimitiveValue<BSFixedStringCS> * PipboyObject::GetMember<PipboyPrimitiveValue<BSFixedStringCS>>(BSFixedString const &);
template PipboyPrimitiveValue<bool> * PipboyObject::GetMember<PipboyPrimitiveValue<bool>>(BSFixedString const &);
template bool IsInArray<BSTEventSink<ActorEquipManagerEvent::Event> *, ArrayEqualFunctor<BSTEventSink<ActorEquipManagerEvent::Event> *, BSTEventSink<ActorEquipManagerEvent::Event> *>, BSTArrayHeapAllocator, BSTEventSink<ActorEquipManagerEvent::Event> *>(BSTArray<BSTEventSink<ActorEquipManagerEvent::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<ActorEquipManagerEvent::Event> *const &, ArrayEqualFunctor<BSTEventSink<ActorEquipManagerEvent::Event> *, BSTEventSink<ActorEquipManagerEvent::Event> *> const &);
template bool IsInArray<BSTEventSink<ActorEquipManagerEvent::Event> *, BSTArrayHeapAllocator, BSTEventSink<ActorEquipManagerEvent::Event> *>(BSTArray<BSTEventSink<ActorEquipManagerEvent::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<ActorEquipManagerEvent::Event> *const &);
template TESObjectWEAP * BGSDefaultObject::QFormT<TESObjectWEAP>() const;
template unsigned __int64 BSBinarySerializer::Serialize<int>(int const &);
template unsigned __int64 BSBinarySerializer::Serialize<float>(float const &);
template unsigned __int64 BSBinarySerializer::Serialize<bool>(bool const &);
template BSTArray<PipboyObject *, BSTArrayHeapAllocator>::BSTArray<PipboyObject *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<PipboyObject *>::BSTArrayConstIterator(BSTArrayConstIterator<PipboyObject *> const &);
template BSTArrayIterator<PipboyObject *>::BSTArrayIterator(PipboyObject **);
template BSTArrayIterator<PipboyObject *>::BSTArrayIterator(BSTArrayIterator<PipboyObject *> const &);
template BSTDefaultScatterTable<BGSComponent const *, PipboyObject *>::BSTDefaultScatterTable<BGSComponent const *, PipboyObject *>();
template BSTHashMap<BGSComponent const *, PipboyObject *, BSTDefaultScatterTable>::BSTHashMap<BGSComponent const *, PipboyObject *, BSTDefaultScatterTable>();
template BSTHashMapBase<BSTHashMapTraits<BGSComponent const *, PipboyObject *, BSTDefaultScatterTable<BGSComponent const *, PipboyObject *>>>::BSTHashMapBase<BSTHashMapTraits<BGSComponent const *, PipboyObject *, BSTDefaultScatterTable<BGSComponent const *, PipboyObject *>>>();
template BSTScatterTable<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTable<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTableBase<BSTScatterTableTraits<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSComponent const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSComponent const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableBase<BSTScatterTableTraits<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ENUM_FORM_ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ENUM_FORM_ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy>>, 8>>();
template BSTScatterTableDefaultHashPolicy<BGSComponent const *>::BSTScatterTableDefaultHashPolicy<BGSComponent const *>();
template BSTScatterTableDefaultHashPolicy<ENUM_FORM_ID>::BSTScatterTableDefaultHashPolicy<ENUM_FORM_ID>();
template BSTScatterTableDefaultKVStorage<BGSComponent const *, PipboyObject *>::BSTScatterTableDefaultKVStorage(BGSComponent const *const &, PipboyObject *const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy>>::BSTScatterTableHeapAllocator<BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy>>();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSComponent const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSComponent const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableKernel<BSTScatterTableTraits<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ENUM_FORM_ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ENUM_FORM_ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy>>, 8>>();
template BSTSet<ENUM_FORM_ID, BSTScatterTableDefaultHashPolicy>::BSTSet<ENUM_FORM_ID, BSTScatterTableDefaultHashPolicy>();
template BSTSetBase<BSTSetTraits<ENUM_FORM_ID, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator>>::BSTSetBase<BSTSetTraits<ENUM_FORM_ID, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator>>();
template BSTSetKeyValuePolicy<ENUM_FORM_ID, ENUM_FORM_ID>::BSTSetKeyValuePolicy(ENUM_FORM_ID const &, ENUM_FORM_ID const &);
template PipboyPrimitiveValue<int>::PipboyPrimitiveValue(int, PipboyValue *);
template PipboyPrimitiveValue<unsigned int>::PipboyPrimitiveValue(unsigned int, PipboyValue *);
template PipboyPrimitiveValue<float>::PipboyPrimitiveValue(float, PipboyValue *);
template PipboyPrimitiveValue<BSFixedStringCS>::PipboyPrimitiveValue(BSFixedStringCS, PipboyValue *);
template PipboyPrimitiveValue<bool>::PipboyPrimitiveValue(bool, PipboyValue *);
template BSTScatterTableBase<BSTScatterTableTraits<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ENUM_FORM_ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy> *, BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy> const *);
template BSTArrayIterator<PipboyObject *>::~BSTArrayIterator<PipboyObject *>();
template PipboyPrimitiveValue<int>::~PipboyPrimitiveValue<int>();
template PipboyPrimitiveValue<unsigned int>::~PipboyPrimitiveValue<unsigned int>();
template PipboyPrimitiveValue<float>::~PipboyPrimitiveValue<float>();
template PipboyPrimitiveValue<BSFixedStringCS>::~PipboyPrimitiveValue<BSFixedStringCS>();
template PipboyPrimitiveValue<bool>::~PipboyPrimitiveValue<bool>();
template BSTScatterTableBase<BSTScatterTableTraits<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ENUM_FORM_ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy>>, 8>>::ConstIterator::~ConstIterator();
template PipboyPrimitiveValue<int> & PipboyPrimitiveValue<int>::operator=(int);
template PipboyPrimitiveValue<unsigned int> & PipboyPrimitiveValue<unsigned int>::operator=(unsigned int);
template PipboyPrimitiveValue<float> & PipboyPrimitiveValue<float>::operator=(float);
template PipboyPrimitiveValue<BSFixedStringCS> & PipboyPrimitiveValue<BSFixedStringCS>::operator=(BSFixedStringCS);
template PipboyPrimitiveValue<bool> & PipboyPrimitiveValue<bool>::operator=(bool);
template bool BSTScatterTableBase<BSTScatterTableTraits<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ENUM_FORM_ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ENUM_FORM_ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy>>, 8>>::ConstIterator const &) const;
template BSTEventSink<ActorEquipManagerEvent::Event> *const & BSTArray<BSTEventSink<ActorEquipManagerEvent::Event> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template PipboyObject *& BSTArray<PipboyObject *, BSTArrayHeapAllocator>::operator[](unsigned int);
template PipboyObject *const & BSTArray<PipboyObject *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template PipboyObject *& BSTArrayIterator<PipboyObject *>::operator*() const;
template BSTArrayIterator<PipboyObject *> & BSTArrayIterator<PipboyObject *>::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ENUM_FORM_ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ENUM_FORM_ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy>>, 8>>::ConstIterator::operator++();
template bool ArrayEqualFunctor<BSTEventSink<ActorEquipManagerEvent::Event> *, BSTEventSink<ActorEquipManagerEvent::Event> *>::operator()(BSTEventSink<ActorEquipManagerEvent::Event> *const &, BSTEventSink<ActorEquipManagerEvent::Event> *const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSComponent const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor::operator()(BGSComponent const *const &, PipboyObject *const &) const;
template unsigned int BSTArray<BSTEventSink<ActorEquipManagerEvent::Event> *, BSTArrayHeapAllocator>::Add(BSTEventSink<ActorEquipManagerEvent::Event> *const &);
template bool BSTSetBase<BSTSetTraits<ENUM_FORM_ID, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator>>::AddElementUnique(ENUM_FORM_ID const &);
template unsigned int BSTArray<BSTEventSink<ActorEquipManagerEvent::Event> *, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy>>::Allocate(unsigned int) const;
template BSTScatterTableBase<BSTScatterTableTraits<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ENUM_FORM_ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ENUM_FORM_ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy>>, 8>>::BeginImpl() const;
template void BSTHashMapBase<BSTHashMapTraits<BGSComponent const *, PipboyObject *, BSTDefaultScatterTable<BGSComponent const *, PipboyObject *>>>::Clear(bool);
template void BSTSetBase<BSTSetTraits<ENUM_FORM_ID, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSComponent const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ENUM_FORM_ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy>>, 8>>::ClearImpl(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSComponent const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage> *, BGSComponent const *const &, PipboyObject *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ENUM_FORM_ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy>>, 8>>::ConstructEntry(BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy> *, BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy> *, ENUM_FORM_ID const &, ENUM_FORM_ID const &);
template void BSTArray<BSTEventSink<ActorEquipManagerEvent::Event> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ENUM_FORM_ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ENUM_FORM_ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy>>, 8>>::EndImpl() const;
template bool BSTHashMapBase<BSTHashMapTraits<BGSComponent const *, PipboyObject *, BSTDefaultScatterTable<BGSComponent const *, PipboyObject *>>>::GetAt(BGSComponent const *const &, PipboyObject *&) const;
template BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSComponent const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSComponent const *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSComponent const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BGSComponent const *const &, PipboyObject *&) const;
template unsigned int BSTArray<PipboyObject *, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<PipboyObject *>);
template BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSComponent const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ENUM_FORM_ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy>>, 8>>::GetNewEntry(BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy> *);
template BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ENUM_FORM_ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy>>, 8>>::GetOccupied(BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy> *, BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy> const *);
template unsigned int BSTScatterTableDefaultHashPolicy<BGSComponent const *>::Hash(BGSComponent const *const &) const;
template unsigned int BSTScatterTableDefaultHashPolicy<ENUM_FORM_ID>::Hash(ENUM_FORM_ID const &) const;
template BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSComponent const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSComponent const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ENUM_FORM_ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy> *, unsigned int);
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSComponent const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ENUM_FORM_ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSComponent const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ENUM_FORM_ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy>>, 8>>::InitializeTable(BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy> *);
template bool BSTArray<PipboyObject *, BSTArrayHeapAllocator>::Insert(unsigned int, PipboyObject *const &);
template bool BSTArray<PipboyObject *, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template void BSTArray<BSTEventSink<ActorEquipManagerEvent::Event> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<PipboyObject *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void PipboyPrimitiveValue<int>::OnValueChanged();
template void PipboyPrimitiveValue<unsigned int>::OnValueChanged();
template void PipboyPrimitiveValue<float>::OnValueChanged();
template void PipboyPrimitiveValue<BSFixedStringCS>::OnValueChanged();
template void PipboyPrimitiveValue<bool>::OnValueChanged();
template unsigned int BSTSetBase<BSTSetTraits<ENUM_FORM_ID, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ENUM_FORM_ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSComponent const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ENUM_FORM_ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy>>, 8>>::QTerminatorAddr();
template void BSTEventSource<ActorEquipManagerEvent::Event>::RegisterSink(BSTEventSink<ActorEquipManagerEvent::Event> *);
template void BSTScatterTableBase<BSTScatterTableTraits<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSComponent const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ENUM_FORM_ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy>>, 8>>::Rehash();
template void BSTArray<PipboyObject *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BGSComponent const *, PipboyObject *, BSTDefaultScatterTable<BGSComponent const *, PipboyObject *>>>::Remove(BGSComponent const *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSComponent const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage>>, 8>>::Remove(BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage> *, unsigned int, BGSComponent const *const &);
template BSTArrayIterator<PipboyObject *> BSTArray<PipboyObject *, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<PipboyObject *>);
template void BSTArray<BSTEventSink<ActorEquipManagerEvent::Event> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSComponent const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(BGSComponent const *const &);
template void PipboyPrimitiveValue<BSFixedStringCS>::SerialiseString(BSBinarySerializer &) const;
template void PipboyPrimitiveValue<BSFixedStringCS>::SerialiseString(Json::Value &) const;
template void PipboyPrimitiveValue<int>::Serialize(BSBinarySerializer &) const;
template void PipboyPrimitiveValue<int>::Serialize(Json::Value &) const;
template void PipboyPrimitiveValue<unsigned int>::Serialize(BSBinarySerializer &) const;
template void PipboyPrimitiveValue<unsigned int>::Serialize(Json::Value &) const;
template void PipboyPrimitiveValue<float>::Serialize(BSBinarySerializer &) const;
template void PipboyPrimitiveValue<float>::Serialize(Json::Value &) const;
template void PipboyPrimitiveValue<bool>::Serialize(BSBinarySerializer &) const;
template void PipboyPrimitiveValue<bool>::Serialize(Json::Value &) const;
template void PipboyPrimitiveValue<int>::SerializeChanges(BSBinarySerializer &, bool);
template void PipboyPrimitiveValue<unsigned int>::SerializeChanges(BSBinarySerializer &, bool);
template void PipboyPrimitiveValue<float>::SerializeChanges(BSBinarySerializer &, bool);
template void PipboyPrimitiveValue<BSFixedStringCS>::SerializeChanges(BSBinarySerializer &, bool);
template void PipboyPrimitiveValue<bool>::SerializeChanges(BSBinarySerializer &, bool);
template bool BSTHashMapBase<BSTHashMapTraits<BGSComponent const *, PipboyObject *, BSTDefaultScatterTable<BGSComponent const *, PipboyObject *>>>::SetAt(BGSComponent const *const &, PipboyObject *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSComponent const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ENUM_FORM_ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy>>, 8>>::SetAt(BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy> *, unsigned int, BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ENUM_FORM_ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy>>, 8>>::SetAtIfNotPresentImpl(ENUM_FORM_ID const &, ENUM_FORM_ID const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSComponent const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BGSComponent const *const &, PipboyObject *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSComponent const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ENUM_FORM_ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<ENUM_FORM_ID, ENUM_FORM_ID, BSTSetKeyValuePolicy>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BGSComponent const *, PipboyObject *>::SetValue(PipboyObject *const &);
template void BSTScatterTableEntry<BGSComponent const *, PipboyObject *, BSTScatterTableDefaultKVStorage>::SetValue(PipboyObject *const &);
template void BSTArray<PipboyObject *, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTEventSource<ActorEquipManagerEvent::Event>::UnregisterSink(BSTEventSink<ActorEquipManagerEvent::Event> *);
template BSTArrayIterator<PipboyObject *> BSTArray<PipboyObject *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<PipboyObject *> BSTArray<PipboyObject *, BSTArrayHeapAllocator>::end();
