// The inline functions and templates of headers that the original's compiler wrote out for BGSGameScriptObjectBindPolicy.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSScript { class __declspec(dllexport) MergedBoundScript; }
namespace BSScript { class __declspec(dllexport) Struct; }
namespace BSScript { class __declspec(dllexport) StructTypeInfo; }
namespace BSScript { class __declspec(dllexport) BoundScript; }

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscraphashmap.h"
#include "bsscript/bsscriptboundscript.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptstruct.h"
#include "bsscript/bsscriptstructtypeinfo.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSSwap<BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage> *>(BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage> *&, BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage> *&);
template void BSTArray<unsigned __int64, BSTArrayHeapAllocator>::ConstructItems<unsigned __int64 const &>(unsigned int, unsigned int, unsigned __int64 const &);
template unsigned int Find<unsigned __int64, ArrayEqualFunctor<unsigned __int64, unsigned __int64>, BSTArrayHeapAllocator, unsigned __int64>(BSTArray<unsigned __int64, BSTArrayHeapAllocator> const &, unsigned __int64 const &, unsigned int, ArrayEqualFunctor<unsigned __int64, unsigned __int64> const &);
template unsigned int Find<unsigned __int64, BSTArrayHeapAllocator, unsigned __int64>(BSTArray<unsigned __int64, BSTArrayHeapAllocator> const &, unsigned __int64 const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<unsigned int>(BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, unsigned int &) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char[512]>(char const (&)[512], BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[60]>(char const (&)[60], BSScript::ErrorLogger::Severity) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSFixedString const &, BSScript::Variable const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSFixedString const &, BSScript::Variable const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage> *&& std::move<BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage> *&>(BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage> *&);
template BSScript::MergedBoundScript && std::move<BSScript::MergedBoundScript &>(BSScript::MergedBoundScript &);
template BSScrapArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>::BSScrapArray();
template BSScrapArray<BSScript::MergedBoundScript>::BSScrapArray(unsigned int);
template BSScrapArray<BSScript::BoundScript::SimpleValue>::BSScrapArray();
template BSTArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSScript::MergedBoundScript, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSScript::BoundScript::SimpleValue, BSScrapArrayAllocator>::BSTArray();
template BSTArrayConstIterator<BSScript::MergedBoundScript>::BSTArrayConstIterator(BSScript::MergedBoundScript const *);
template BSTArrayConstIterator<BSScript::BoundScript::SimpleValue>::BSTArrayConstIterator(BSScript::BoundScript::SimpleValue const *);
template BSTArrayConstIterator<unsigned __int64>::BSTArrayConstIterator(unsigned __int64 const *);
template BSTArrayIterator<BSScript::BoundScript::SimpleValue>::BSTArrayIterator(BSScript::BoundScript::SimpleValue *);
template BSTArrayIterator<unsigned __int64>::BSTArrayIterator(unsigned __int64 *);
template BSTDefaultScrapScatterTable<BSFixedString, BSScript::BoundScript::SimpleValue>::BSTDefaultScrapScatterTable();
template BSTDefaultScrapScatterTable<BSFixedString, BSScript::Variable>::BSTDefaultScrapScatterTable(unsigned int);
template BSTDefaultScrapScatterTable<BSFixedString, BSScript::Variable>::BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSScript::BoundScript::SimpleValue, BSTDefaultScrapScatterTable<BSFixedString, BSScript::BoundScript::SimpleValue>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSScript::Variable, BSTDefaultScrapScatterTable<BSFixedString, BSScript::Variable>>>::BSTHashMapBase(unsigned int);
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSScript::Variable, BSTDefaultScrapScatterTable<BSFixedString, BSScript::Variable>>>::BSTHashMapBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase(unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<BSFixedString, BSScript::Variable>::BSTScatterTableDefaultKVStorage(BSFixedString const &, BSScript::Variable const &);
template BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, BSScript::Variable const &);
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel(unsigned int);
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator();
template BSTScrapHashMap<BSFixedString, BSScript::BoundScript::SimpleValue>::BSTScrapHashMap();
template BSTScrapHashMap<BSFixedString, BSScript::Variable>::BSTScrapHashMap(unsigned int);
template BSTScrapHashMap<BSFixedString, BSScript::Variable>::BSTScrapHashMap();
template BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<BSScript::Struct, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<BSScript::StructTypeInfo, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSScript::StructTypeInfo *);
template BSTSmartPointer<BSScript::StructTypeInfo, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage> const *);
template BSTArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSScript::BoundScript::SimpleValue, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<BSScript::MergedBoundScript>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSScript::BoundScript::SimpleValue>::~BSTArrayConstIterator();
template BSTArrayConstIterator<unsigned __int64>::~BSTArrayConstIterator();
template BSTArrayIterator<BSScript::BoundScript::SimpleValue>::~BSTArrayIterator();
template BSTArrayIterator<unsigned __int64>::~BSTArrayIterator();
template BSTDefaultScrapScatterTable<BSFixedString, BSScript::BoundScript::SimpleValue>::~BSTDefaultScrapScatterTable();
template BSTDefaultScrapScatterTable<BSFixedString, BSScript::Variable>::~BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSScript::BoundScript::SimpleValue, BSTDefaultScrapScatterTable<BSFixedString, BSScript::BoundScript::SimpleValue>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSScript::Variable, BSTDefaultScrapScatterTable<BSFixedString, BSScript::Variable>>>::~BSTHashMapBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<BSFixedString, BSScript::BoundScript::SimpleValue>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableDefaultKVStorage<BSFixedString, BSScript::Variable>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScrapHashMap<BSFixedString, BSScript::BoundScript::SimpleValue>::~BSTScrapHashMap();
template BSTScrapHashMap<BSFixedString, BSScript::Variable>::~BSTScrapHashMap();
template BSTSmartPointer<BSScript::Struct, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<BSScript::StructTypeInfo, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template BSTSmartPointer<BSScript::StructTypeInfo, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSScript::StructTypeInfo, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSScript::StructTypeInfo, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BSScript::Variable const &);
template bool BSTSmartPointer<BSScript::Struct, ::BSTSmartPointerIntrusiveRefCount>::operator==(BSScript::Struct const *) const;
template bool BSTArrayConstIterator<BSScript::MergedBoundScript>::operator!=(BSTArrayConstIterator<BSScript::MergedBoundScript> const &) const;
template bool BSTArrayConstIterator<BSScript::BoundScript::SimpleValue>::operator!=(BSTArrayConstIterator<BSScript::BoundScript::SimpleValue> const &) const;
template bool BSTArrayConstIterator<unsigned __int64>::operator!=(BSTArrayConstIterator<unsigned __int64> const &) const;
template bool BSTSmartPointer<BSScript::Struct, ::BSTSmartPointerIntrusiveRefCount>::operator!=(BSScript::Struct const *) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template unsigned __int64 const & BSTArray<unsigned __int64, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<unsigned __int64, unsigned __int64>::operator()(unsigned __int64 const &, unsigned __int64 const &) const;
template BSScript::StructTypeInfo * BSTSmartPointerIntrusiveRefCount<BSScript::StructTypeInfo>::Acquire(BSScript::StructTypeInfo *);
template unsigned int BSTArray<BSScript::MergedBoundScript, BSScrapArrayAllocator>::Add(BSScript::MergedBoundScript &&);
template unsigned int BSTArray<unsigned __int64, BSTArrayHeapAllocator>::Add(unsigned __int64 const &);
template unsigned int BSTArray<BSScript::MergedBoundScript, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<unsigned __int64, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template void BSTArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSScript::BoundScript::SimpleValue, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<unsigned __int64, BSTArrayHeapAllocator>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSScript::Variable, BSTDefaultScrapScatterTable<BSFixedString, BSScript::Variable>>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, BSScript::Variable const &);
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSScript::BoundScript::SimpleValue, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<unsigned __int64, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned int, BSTDefaultScatterTable<BSFixedString, unsigned int>>>::GetAt(BSFixedString const &, unsigned int &) const;
template BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSFixedString const &, unsigned int &) const;
template BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage> const *);
template BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template bool BSTArray<BSScript::MergedBoundScript, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<unsigned __int64, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedString const &, BSScript::BoundScript::SimpleValue const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedString const &, BSScript::Variable const &);
template struct Emit<BSScript::BoundScript::DiffType (BSScript::BoundScript::SimpleValue::*)() const, &BSScript::BoundScript::SimpleValue::QDiffType>;
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, unsigned int>::QKey() const;
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, BSScript::BoundScript::SimpleValue>::QKey() const;
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, BSScript::Variable>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template struct Emit<BSScript::TypeInfo::RawType (BSScript::BoundScript::SimpleValue::*)() const, &BSScript::BoundScript::SimpleValue::QType>;
template unsigned int const & BSTScatterTableDefaultKVStorage<BSFixedString, unsigned int>::QValue() const;
template BSScript::BoundScript::SimpleValue const & BSTScatterTableDefaultKVStorage<BSFixedString, BSScript::BoundScript::SimpleValue>::QValue() const;
template BSScript::Variable const & BSTScatterTableDefaultKVStorage<BSFixedString, BSScript::Variable>::QValue() const;
template unsigned int const & BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template BSScript::BoundScript::SimpleValue const & BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template BSScript::Variable const & BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTSmartPointerIntrusiveRefCount<BSScript::Struct>::Release(BSScript::Struct *);
template void BSTSmartPointerIntrusiveRefCount<BSScript::StructTypeInfo>::Release(BSScript::StructTypeInfo *);
template void BSTArray<unsigned __int64, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>>, 8>>::RoundUp(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSScript::Variable, BSTDefaultScrapScatterTable<BSFixedString, BSScript::Variable>>>::SetAt(BSFixedString const &, BSScript::Variable const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSFixedString const &, BSScript::Variable const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BSFixedString, BSScript::Variable>::SetValue(BSScript::Variable const &);
template void BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>::SetValue(BSScript::Variable const &);
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSScript::Variable, BSTDefaultScrapScatterTable<BSFixedString, BSScript::Variable>>>::Swap(BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSScript::Variable, BSTDefaultScrapScatterTable<BSFixedString, BSScript::Variable>>> &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>>, 8>>::Swap(BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>>, 8>> &);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>>, 8>>::SwapImpl(BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, ::BSTScatterTableDefaultKVStorage>>, 8>> &);
template BSTArrayConstIterator<BSScript::MergedBoundScript> BSTArray<BSScript::MergedBoundScript, BSScrapArrayAllocator>::begin() const;
template BSTArrayIterator<BSScript::BoundScript::SimpleValue> BSTArray<BSScript::BoundScript::SimpleValue, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<unsigned __int64> BSTArray<unsigned __int64, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BSScript::MergedBoundScript> BSTArray<BSScript::MergedBoundScript, BSScrapArrayAllocator>::end() const;
template BSTArrayIterator<BSScript::BoundScript::SimpleValue> BSTArray<BSScript::BoundScript::SimpleValue, BSScrapArrayAllocator>::end();
template BSTArrayIterator<unsigned __int64> BSTArray<unsigned __int64, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, BSScript::BoundScript::SimpleValue, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
#endif
