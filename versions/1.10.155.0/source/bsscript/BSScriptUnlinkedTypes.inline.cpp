// The inline functions and templates of headers that the original's compiler wrote out for BSScriptUnlinkedTypes.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSScript { namespace Internal { class __declspec(dllexport) NativeFunctionStub; } }
namespace BSScript { namespace UnlinkedTypes { struct __declspec(dllexport) DebugInfo; } }
namespace BSScript { namespace UnlinkedTypes { struct __declspec(dllexport) Property; } }
namespace BSScript { namespace UnlinkedTypes { class __declspec(dllexport) Function; } }
namespace BSScript { namespace Internal { class __declspec(dllexport) ScriptFunction; } }
namespace BSScript { namespace UnlinkedTypes { class __declspec(dllexport) InstructionBuilder; } }

#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bsthashmaputils.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscraphashmap.h"
#include "bsscript/bsscriptinternalscriptfunction.h"
#include "bsscript/bsscriptpropertytypeinfo.h"
#include "bsscript/bsscriptunlinkedtypes.h"
#include "bsscript/bsscriptutilities.h"
#include "bssystem/bsfixedstring.h"
#ifdef BETAVERSION
#include <functional>
#include <xtr1common>
#include "bsscript/bsscripttypeinfo.h"
#endif

template void BSSwap<BSScript::UnlinkedTypes::InstructionStream::ArgumentSeqElem **>(BSScript::UnlinkedTypes::InstructionStream::ArgumentSeqElem **&, BSScript::UnlinkedTypes::InstructionStream::ArgumentSeqElem **&);
template void BSSwap<BSScript::UnlinkedTypes::InstructionStream::ArgumentSeqElem *>(BSScript::UnlinkedTypes::InstructionStream::ArgumentSeqElem *&, BSScript::UnlinkedTypes::InstructionStream::ArgumentSeqElem *&);
template void BSSwap<BSScript::UnlinkedTypes::Function *>(BSScript::UnlinkedTypes::Function *&, BSScript::UnlinkedTypes::Function *&);
template void BSSwap<BSScript::PropertyTypeInfo::Permissions>(BSScript::PropertyTypeInfo::Permissions &, BSScript::PropertyTypeInfo::Permissions &);
template void ClearArray<BSScript::UnlinkedTypes::FunctionDebugInfo, BSScrapArrayAllocator>(BSTArray<BSScript::UnlinkedTypes::FunctionDebugInfo *, BSScrapArrayAllocator> &, bool);
template void ClearArray<BSScript::UnlinkedTypes::PropertyGroupInfo, BSScrapArrayAllocator>(BSTArray<BSScript::UnlinkedTypes::PropertyGroupInfo *, BSScrapArrayAllocator> &, bool);
template void ClearArray<BSScript::UnlinkedTypes::StructOrderInfo, BSScrapArrayAllocator>(BSTArray<BSScript::UnlinkedTypes::StructOrderInfo *, BSScrapArrayAllocator> &, bool);
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSScript::UnlinkedTypes::ObjStruct *, BSTDefaultScrapScatterTable<BSFixedString, BSScript::UnlinkedTypes::ObjStruct *>>>::ClearEach<BSContainer::HashMapDeleter<BSFixedString, BSScript::UnlinkedTypes::ObjStruct *>>(BSContainer::HashMapDeleter<BSFixedString, BSScript::UnlinkedTypes::ObjStruct *> &, bool);
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSScript::UnlinkedTypes::Property *, BSTDefaultScrapScatterTable<BSFixedString, BSScript::UnlinkedTypes::Property *>>>::ClearEach<BSContainer::HashMapDeleter<BSFixedString, BSScript::UnlinkedTypes::Property *>>(BSContainer::HashMapDeleter<BSFixedString, BSScript::UnlinkedTypes::Property *> &, bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::UnlinkedTypes::ObjStruct *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::UnlinkedTypes::ObjStruct *, BSTScatterTableDefaultKVStorage>>, 8>>::ClearEachImpl<BSContainer::HashMapDeleter<BSFixedString, BSScript::UnlinkedTypes::ObjStruct *>>(BSContainer::HashMapDeleter<BSFixedString, BSScript::UnlinkedTypes::ObjStruct *> &, bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::UnlinkedTypes::Property *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::UnlinkedTypes::Property *, BSTScatterTableDefaultKVStorage>>, 8>>::ClearEachImpl<BSContainer::HashMapDeleter<BSFixedString, BSScript::UnlinkedTypes::Property *>>(BSContainer::HashMapDeleter<BSFixedString, BSScript::UnlinkedTypes::Property *> &, bool);
template void BSContainer::ClearHashMap<BSTHashMapTraits<BSFixedString, BSScript::UnlinkedTypes::ObjStruct *, BSTDefaultScrapScatterTable<BSFixedString, BSScript::UnlinkedTypes::ObjStruct *>>>(BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSScript::UnlinkedTypes::ObjStruct *, BSTDefaultScrapScatterTable<BSFixedString, BSScript::UnlinkedTypes::ObjStruct *>>> &, bool);
template void BSContainer::ClearHashMap<BSTHashMapTraits<BSFixedString, BSScript::UnlinkedTypes::Property *, BSTDefaultScrapScatterTable<BSFixedString, BSScript::UnlinkedTypes::Property *>>>(BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSScript::UnlinkedTypes::Property *, BSTDefaultScrapScatterTable<BSFixedString, BSScript::UnlinkedTypes::Property *>>> &, bool);
template BSContainer::ForEachResult BSTArray<BSScript::UnlinkedTypes::FunctionDebugInfo *, BSScrapArrayAllocator>::ForEach<BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::FunctionDebugInfo>>(BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::FunctionDebugInfo> &);
template BSContainer::ForEachResult BSTArray<BSScript::UnlinkedTypes::PropertyGroupInfo *, BSScrapArrayAllocator>::ForEach<BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::PropertyGroupInfo>>(BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::PropertyGroupInfo> &);
template BSContainer::ForEachResult BSTArray<BSScript::UnlinkedTypes::StructOrderInfo *, BSScrapArrayAllocator>::ForEach<BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::StructOrderInfo>>(BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::StructOrderInfo> &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<unsigned int>(BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, unsigned int &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, unsigned int const &)>(void (&)(unsigned int const &, unsigned int const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedString const &, unsigned char const &)>(void (&)(BSFixedString const &, unsigned char const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::UnlinkedTypes::ObjStruct *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::UnlinkedTypes::ObjStruct *, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<BSContainer::HashMapDeleter<BSFixedString, BSScript::UnlinkedTypes::ObjStruct *>>(BSContainer::HashMapDeleter<BSFixedString, BSScript::UnlinkedTypes::ObjStruct *> &, bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::UnlinkedTypes::Property *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::UnlinkedTypes::Property *, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<BSContainer::HashMapDeleter<BSFixedString, BSScript::UnlinkedTypes::Property *>>(BSContainer::HashMapDeleter<BSFixedString, BSScript::UnlinkedTypes::Property *> &, bool);
template BSScript::UnlinkedTypes::InstructionStream::ArgumentSeqElem **&& std::move<BSScript::UnlinkedTypes::InstructionStream::ArgumentSeqElem **&>(BSScript::UnlinkedTypes::InstructionStream::ArgumentSeqElem **&);
template BSScript::UnlinkedTypes::InstructionStream::ArgumentSeqElem *&& std::move<BSScript::UnlinkedTypes::InstructionStream::ArgumentSeqElem *&>(BSScript::UnlinkedTypes::InstructionStream::ArgumentSeqElem *&);
template BSScript::UnlinkedTypes::Function *&& std::move<BSScript::UnlinkedTypes::Function *&>(BSScript::UnlinkedTypes::Function *&);
template BSScript::PropertyTypeInfo::Permissions && std::move<BSScript::PropertyTypeInfo::Permissions &>(BSScript::PropertyTypeInfo::Permissions &);
template BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::FunctionDebugInfo>::ArrayElementDeleter();
template BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::PropertyGroupInfo>::ArrayElementDeleter();
template BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::StructOrderInfo>::ArrayElementDeleter();
template BSTArrayConstIterator<BSScript::UnlinkedTypes::FunctionDebugInfo *>::BSTArrayConstIterator(BSScript::UnlinkedTypes::FunctionDebugInfo *const *);
template BSTArrayConstIterator<BSScript::UnlinkedTypes::PropertyGroupInfo *>::BSTArrayConstIterator(BSScript::UnlinkedTypes::PropertyGroupInfo *const *);
template BSTArrayConstIterator<BSScript::UnlinkedTypes::StructOrderInfo *>::BSTArrayConstIterator(BSScript::UnlinkedTypes::StructOrderInfo *const *);
template BSTArrayIterator<BSScript::UnlinkedTypes::FunctionDebugInfo *>::BSTArrayIterator(BSScript::UnlinkedTypes::FunctionDebugInfo **);
template BSTArrayIterator<BSScript::UnlinkedTypes::PropertyGroupInfo *>::BSTArrayIterator(BSScript::UnlinkedTypes::PropertyGroupInfo **);
template BSTArrayIterator<BSScript::UnlinkedTypes::StructOrderInfo *>::BSTArrayIterator(BSScript::UnlinkedTypes::StructOrderInfo **);
template BSTDefaultScrapScatterTable<unsigned int, unsigned int>::BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScrapScatterTable<unsigned int, unsigned int>>>::BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScrapScatterTable<unsigned int, unsigned int>>>();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator();
template BSTScrapHashMap<unsigned int, unsigned int>::BSTScrapHashMap();
template BSScrapArray<BSScript::UnlinkedTypes::FunctionDebugInfo *>::~BSScrapArray();
template BSScrapArray<BSScript::UnlinkedTypes::PropertyGroupInfo *>::~BSScrapArray();
template BSScrapArray<BSScript::UnlinkedTypes::StructOrderInfo *>::~BSScrapArray();
template BSTArray<BSScript::UnlinkedTypes::FunctionDebugInfo *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSScript::UnlinkedTypes::PropertyGroupInfo *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSScript::UnlinkedTypes::StructOrderInfo *, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<BSScript::UnlinkedTypes::FunctionDebugInfo *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSScript::UnlinkedTypes::PropertyGroupInfo *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSScript::UnlinkedTypes::StructOrderInfo *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSScript::UnlinkedTypes::FunctionDebugInfo *>::~BSTArrayIterator();
template BSTArrayIterator<BSScript::UnlinkedTypes::PropertyGroupInfo *>::~BSTArrayIterator();
template BSTArrayIterator<BSScript::UnlinkedTypes::StructOrderInfo *>::~BSTArrayIterator();
template BSTDefaultScrapScatterTable<unsigned int, unsigned int>::~BSTDefaultScrapScatterTable();
template BSTDefaultScrapScatterTable<BSFixedString, unsigned char>::~BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScrapScatterTable<unsigned int, unsigned int>>>::~BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScrapScatterTable<unsigned int, unsigned int>>>();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned char, BSTDefaultScrapScatterTable<BSFixedString, unsigned char>>>::~BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned char, BSTDefaultScrapScatterTable<BSFixedString, unsigned char>>>();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableEntry<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScrapHashMap<unsigned int, unsigned int>::~BSTScrapHashMap();
template BSTScrapHashMap<BSFixedString, unsigned char>::~BSTScrapHashMap();
template void BSTScrapHashMap<BSFixedString, BSScript::UnlinkedTypes::Function *>::operator delete(void *);
template bool BSTArrayConstIterator<BSScript::UnlinkedTypes::FunctionDebugInfo *>::operator!=(BSTArrayConstIterator<BSScript::UnlinkedTypes::FunctionDebugInfo *> const &) const;
template bool BSTArrayConstIterator<BSScript::UnlinkedTypes::PropertyGroupInfo *>::operator!=(BSTArrayConstIterator<BSScript::UnlinkedTypes::PropertyGroupInfo *> const &) const;
template bool BSTArrayConstIterator<BSScript::UnlinkedTypes::StructOrderInfo *>::operator!=(BSTArrayConstIterator<BSScript::UnlinkedTypes::StructOrderInfo *> const &) const;
template BSContainer::ForEachResult BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::FunctionDebugInfo>::operator()(BSScript::UnlinkedTypes::FunctionDebugInfo *);
template BSContainer::ForEachResult BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::PropertyGroupInfo>::operator()(BSScript::UnlinkedTypes::PropertyGroupInfo *);
template BSContainer::ForEachResult BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::StructOrderInfo>::operator()(BSScript::UnlinkedTypes::StructOrderInfo *);
template BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTArray<BSScript::UnlinkedTypes::PropertyGroupInfo *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSScript::UnlinkedTypes::StructOrderInfo *, BSScrapArrayAllocator>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSScript::UnlinkedTypes::ObjVariable, BSTDefaultScrapScatterTable<BSFixedString, BSScript::UnlinkedTypes::ObjVariable>>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::UnlinkedTypes::ObjVariable, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::UnlinkedTypes::ObjVariable, BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSScript::UnlinkedTypes::PropertyGroupInfo *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSScript::UnlinkedTypes::StructOrderInfo *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTArray<BSFixedString, BSScrapArrayAllocator>::SetAt(unsigned int, BSFixedString const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScrapScatterTable<unsigned int, unsigned int>>>::Swap(BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScrapScatterTable<unsigned int, unsigned int>>> &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::Swap(BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>> &);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::SwapImpl(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>> &);
template BSTArrayIterator<BSScript::UnlinkedTypes::FunctionDebugInfo *> BSTArray<BSScript::UnlinkedTypes::FunctionDebugInfo *, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BSScript::UnlinkedTypes::PropertyGroupInfo *> BSTArray<BSScript::UnlinkedTypes::PropertyGroupInfo *, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BSScript::UnlinkedTypes::StructOrderInfo *> BSTArray<BSScript::UnlinkedTypes::StructOrderInfo *, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BSScript::UnlinkedTypes::FunctionDebugInfo *> BSTArray<BSScript::UnlinkedTypes::FunctionDebugInfo *, BSScrapArrayAllocator>::end();
template BSTArrayIterator<BSScript::UnlinkedTypes::PropertyGroupInfo *> BSTArray<BSScript::UnlinkedTypes::PropertyGroupInfo *, BSScrapArrayAllocator>::end();
template BSTArrayIterator<BSScript::UnlinkedTypes::StructOrderInfo *> BSTArray<BSScript::UnlinkedTypes::StructOrderInfo *, BSScrapArrayAllocator>::end();

#ifdef BETAVERSION
template BSContainer::ForEachResult BSContainer::HashMapDeleter<BSFixedString, BSScript::UnlinkedTypes::Property *>::operator()(BSFixedString const &, BSScript::UnlinkedTypes::Property *);
template bool std::_Func_class<bool, BSFixedString const &, BSScript::TypeInfo &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::operator()(BSFixedString const &, BSScript::TypeInfo &) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedString const &, unsigned char const &);
#endif
