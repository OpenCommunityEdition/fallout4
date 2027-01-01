// The inline functions and templates of headers that the original's compiler wrote out for TESForm.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSMemStorage;
class __declspec(dllexport) BSStorage;
class __declspec(dllexport) TESFileContainer;
class __declspec(dllexport) TESFileArray;
namespace BGSMod { namespace Property { class __declspec(dllexport) Mod; } }
class __declspec(dllexport) BSFixedString;
class __declspec(dllexport) BGSBipedObjectForm;
class __declspec(dllexport) TESForm;
class __declspec(dllexport) TESHealthForm;
class __declspec(dllexport) TESWeightForm;

#include <memory>
#include "bscore/bscoretypes.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstset.h"
#include "bscore/bsttuple.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsmemstorage.h"
#include "bssystem/bsstorage.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/bgsbipedobjectform.h"
#include "shared/formcomponents/tesfilecontainer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesform.local.h"
#include "shared/formcomponents/teshealthform.h"
#include "shared/formcomponents/tesweightform.h"
#include "shared/tesforms/objects/bgsmod_property.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int BSCRC32::CRC<TESForm *>(TESForm *const &, unsigned int);
template unsigned int BSCRC32::CRC<TESForm *>(TESForm *const &, unsigned int, BSIntToType<8>);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor>(BSTScatterTableEntry<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTSetKeyValuePolicy>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTSetKeyValuePolicy>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<unsigned int, unsigned int, BSTSetKeyValuePolicy> *, unsigned int, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTSetKeyValuePolicy>>, 8>>::AlwaysMatchFunctor &);
template void BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>::ConstructItems<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal> const &>(unsigned int, unsigned int, BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal> const &);
template bool BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>::CopyTo<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>(BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTSetKeyValuePolicy>>, 8>>::GetAt<unsigned int>(BSTScatterTableEntry<unsigned int, unsigned int, BSTSetKeyValuePolicy> const *, unsigned int, unsigned int const &, unsigned int &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<TESForm *>(BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, TESForm *&) const;
template bool TESFile::GetChunkDataStructArray<BGSTypedFormValuePair::FILE_DATA>(BGSTypedFormValuePair::FILE_DATA *, unsigned int);
template bool TESFile::GetChunkDataStructArray<BGSTypedFormValuePair::OLD_FILE_DATA>(BGSTypedFormValuePair::OLD_FILE_DATA *, unsigned int);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedString const &, TESForm *const &)>(void (&)(BSFixedString const &, TESForm *const &), bool);
template BSStringT<char, -1, DynamicMemoryManagementPol>::BSStringT(char const *);
template BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>>::BSTArrayConstIterator(BSTArrayConstIterator<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>> const &);
template BSTArrayIterator<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>>::BSTArrayIterator(BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal> *);
template BSTArrayIterator<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>>::BSTArrayIterator(BSTArrayIterator<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>> const &);
template BSTDefaultScatterTable<unsigned int, TESForm *>::BSTDefaultScatterTable(unsigned int);
template BSTDefaultScatterTable<BSFixedString, TESForm *>::BSTDefaultScatterTable(unsigned int);
template BSTHashMap<unsigned int, TESForm *, BSTDefaultScatterTable>::BSTHashMap(unsigned int);
template BSTHashMap<BSFixedString, TESForm *, BSTDefaultScatterTable>::BSTHashMap(unsigned int);
template BSTHashMapBase<BSTHashMapTraits<unsigned int, TESForm *, BSTDefaultScatterTable<unsigned int, TESForm *>>>::BSTHashMapBase<BSTHashMapTraits<unsigned int, TESForm *, BSTDefaultScatterTable<unsigned int, TESForm *>>>(unsigned int);
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, TESForm *, BSTDefaultScatterTable<BSFixedString, TESForm *>>>::BSTHashMapBase<BSTHashMapTraits<BSFixedString, TESForm *, BSTDefaultScatterTable<BSFixedString, TESForm *>>>(unsigned int);
template BSTScatterTable<unsigned int, unsigned int, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable(unsigned int);
template BSTScatterTable<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable(unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTSetKeyValuePolicy>>, 8>>();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>(unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>(unsigned int);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTSetKeyValuePolicy>>, 8>>();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>(unsigned int);
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>(unsigned int);
template BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy>::BSTSet();
template BSTSetBase<BSTSetTraits<unsigned int, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator>>::BSTSetBase();
template BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>::BSTTuple();
template std::_Unique_ptr_base<BSStorageDefs::StreamBuffer, std::default_delete<BSStorageDefs::StreamBuffer>, 1>::_Unique_ptr_base(BSStorageDefs::StreamBuffer *);
template std::default_delete<BSStorageDefs::StreamBuffer>::default_delete();
template std::unique_ptr<BSStorageDefs::StreamBuffer, std::default_delete<BSStorageDefs::StreamBuffer>>::unique_ptr(std::nullptr_t);
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::AlwaysMatchExtractValueFunctor(TESForm **);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTSetKeyValuePolicy>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<unsigned int, unsigned int, BSTSetKeyValuePolicy> *, BSTScatterTableEntry<unsigned int, unsigned int, BSTSetKeyValuePolicy> const *);
template BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayIterator<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>>::~BSTArrayIterator();
template BSTDefaultScatterTable<unsigned int, TESForm *>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<BSFixedString, TESForm *>::~BSTDefaultScatterTable();
template BSTHashMap<unsigned int, TESForm *, BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<BSFixedString, TESForm *, BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, TESForm *, BSTDefaultScatterTable<unsigned int, TESForm *>>>::~BSTHashMapBase<BSTHashMapTraits<unsigned int, TESForm *, BSTDefaultScatterTable<unsigned int, TESForm *>>>();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, TESForm *, BSTDefaultScatterTable<BSFixedString, TESForm *>>>::~BSTHashMapBase<BSTHashMapTraits<BSFixedString, TESForm *, BSTDefaultScatterTable<BSFixedString, TESForm *>>>();
template BSTScatterTable<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>();
template std::unique_ptr<BSStorageDefs::StreamBuffer, std::default_delete<BSStorageDefs::StreamBuffer>>::~unique_ptr();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTSetKeyValuePolicy>>, 8>>::ConstIterator::~ConstIterator();
template BSTArrayIterator<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>> const & BSTArrayIterator<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>>::operator=(BSTArrayIterator<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>> const &);
template BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal> & BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>::operator=(BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal> const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTSetKeyValuePolicy>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTSetKeyValuePolicy>>, 8>>::ConstIterator const &) const;
template BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal> & BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>::operator[](unsigned int);
template void std::default_delete<BSStorageDefs::StreamBuffer>::operator()(BSStorageDefs::StreamBuffer *) const;
template unsigned int BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>::Add(BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal> const &);
template unsigned int BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<TESForm *, TESForm *, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESForm *, TESForm *, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTSetKeyValuePolicy>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTSetKeyValuePolicy>>, 8>>::BeginImpl() const;
template void BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, TESForm *, BSTDefaultScatterTable<BSFixedString, TESForm *>>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESForm *, TESForm *, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<TESForm *, TESForm *, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTSetKeyValuePolicy>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTSetKeyValuePolicy>>, 8>>::EndImpl() const;
template struct Emit<TESFile * (TESDataHandler::*)(), &TESDataHandler::GetActiveFile>;
template BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal> const & BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template unsigned int BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>>);
template bool BSTSetBase<BSTSetTraits<unsigned int, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator>>::GetIsElement(unsigned int const &) const;
template BSTScatterTableEntry<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<TESForm *, TESForm *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESForm *, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESForm *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESForm *, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<TESForm *, TESForm *, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<unsigned int, unsigned int, BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTSetKeyValuePolicy>>, 8>>::GetOccupied(BSTScatterTableEntry<unsigned int, unsigned int, BSTSetKeyValuePolicy> *, BSTScatterTableEntry<unsigned int, unsigned int, BSTSetKeyValuePolicy> const *);
template unsigned int BSTScatterTableDefaultHashPolicy<TESForm *>::Hash(TESForm *const &) const;
template BSTScatterTableEntry<unsigned int, unsigned int, BSTSetKeyValuePolicy> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, unsigned int, BSTSetKeyValuePolicy> const *, unsigned int) const;
template BSTScatterTableEntry<TESForm *, TESForm *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESForm *, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESForm *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESForm *, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<TESForm *, TESForm *, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<TESForm *, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESForm *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESForm *, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESForm *, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESForm *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESForm *, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<TESForm *, TESForm *, BSTScatterTableDefaultKVStorage> *);
template unsigned int BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>::QAllocSize() const;
template struct Emit<bool (TESDataHandler::*)() const, &TESDataHandler::QConstructingObject>;
template TESForm *const & BSTScatterTableDefaultKVStorage<TESForm *, TESForm *>::QKey() const;
template TESForm *const & BSTScatterTableEntry<TESForm *, TESForm *, BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int BSTSetBase<BSTSetTraits<unsigned int, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTSetKeyValuePolicy>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template TESForm *const & BSTScatterTableDefaultKVStorage<TESForm *, TESForm *>::QValue() const;
template TESForm *const & BSTScatterTableEntry<TESForm *, TESForm *, BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<TESForm *, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESForm *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESForm *, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>> BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>>);
template bool BSTSetBase<BSTSetTraits<unsigned int, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator>>::RemoveElement(unsigned int const &);
template BSTArrayIterator<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>> BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>>);
template void BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTSetKeyValuePolicy>>, 8>>::RemoveImpl(unsigned int const &);
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>::RoundUp(unsigned int);
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>::RoundUp(unsigned int);
template void BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>::Set(BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal> const &);
template bool BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESForm *, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESForm *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESForm *, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<unsigned int, TESForm *>::SetValue(TESForm *const &);
template void BSTScatterTableDefaultKVStorage<TESForm *, TESForm *>::SetValue(TESForm *const &);
template void BSTScatterTableEntry<unsigned int, TESForm *, BSTScatterTableDefaultKVStorage>::SetValue(TESForm *const &);
template void BSTScatterTableEntry<TESForm *, TESForm *, BSTScatterTableDefaultKVStorage>::SetValue(TESForm *const &);
template void std::unique_ptr<BSStorageDefs::StreamBuffer, std::default_delete<BSStorageDefs::StreamBuffer>>::_Delete();
template BSTArrayIterator<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>> BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>> BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>::end();
template std::default_delete<BSStorageDefs::StreamBuffer> & std::_Unique_ptr_base<BSStorageDefs::StreamBuffer, std::default_delete<BSStorageDefs::StreamBuffer>, 1>::get_deleter();

#ifdef BETAVERSION
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::AlwaysMatchExtractValueFunctor(TESForm **);
template BSTScatterTableDefaultKVStorage<BSFixedString, TESForm *>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage> *) const;
template BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage> *, unsigned int);
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage> *);
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, TESForm *>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage>::QKey() const;
template TESForm *const & BSTScatterTableDefaultKVStorage<BSFixedString, TESForm *>::QValue() const;
template TESForm *const & BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BSFixedString, TESForm *>::SetValue(TESForm *const &);
template void BSTScatterTableEntry<BSFixedString, TESForm *, BSTScatterTableDefaultKVStorage>::SetValue(TESForm *const &);
#endif
