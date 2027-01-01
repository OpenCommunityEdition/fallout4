// The inline functions and templates of headers that the original's compiler wrote out for BSScriptUnlinkedTypes.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSScript { namespace Internal { class __declspec(dllexport) NativeFunctionStub; } }
namespace BSScript { namespace UnlinkedTypes { struct __declspec(dllexport) DebugInfo; } }
namespace BSScript { namespace UnlinkedTypes { struct __declspec(dllexport) Property; } }
class __declspec(dllexport) BSBitReader;
class __declspec(dllexport) BSBitWriter;
namespace BSScript { namespace UnlinkedTypes { class __declspec(dllexport) Function; } }
namespace BSScript { namespace Internal { class __declspec(dllexport) ScriptFunction; } }
namespace BSScript { namespace UnlinkedTypes { class __declspec(dllexport) InstructionBuilder; } }

#include <functional>
#include <new>
#include <xtr1common>
#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bsthashmaputils.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscraphashmap.h"
#include "bsmain/bsbitstream.h"
#include "bsscript/bsscriptbytecode.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptinternalscriptfunction.h"
#include "bsscript/bsscriptpropertytypeinfo.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscriptunlinkedtypes.h"
#include "bsscript/bsscriptutilities.h"
#include "bssystem/bsfixedstring.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSSwap<BSScript::UnlinkedTypes::InstructionStream::ArgumentSeqElem **>(BSScript::UnlinkedTypes::InstructionStream::ArgumentSeqElem **&, BSScript::UnlinkedTypes::InstructionStream::ArgumentSeqElem **&);
template void BSSwap<BSScript::UnlinkedTypes::InstructionStream::ArgumentSeqElem *>(BSScript::UnlinkedTypes::InstructionStream::ArgumentSeqElem *&, BSScript::UnlinkedTypes::InstructionStream::ArgumentSeqElem *&);
template void BSSwap<BSScript::ByteCode::PackedInstructionStream::InstructionInfo *>(BSScript::ByteCode::PackedInstructionStream::InstructionInfo *&, BSScript::ByteCode::PackedInstructionStream::InstructionInfo *&);
template void BSSwap<BSScript::UnlinkedTypes::Function *>(BSScript::UnlinkedTypes::Function *&, BSScript::UnlinkedTypes::Function *&);
template void BSSwap<BSScript::PropertyTypeInfo::Permissions>(BSScript::PropertyTypeInfo::Permissions &, BSScript::PropertyTypeInfo::Permissions &);
template void ClearArray<BSScript::UnlinkedTypes::FunctionDebugInfo, BSScrapArrayAllocator>(BSTArray<BSScript::UnlinkedTypes::FunctionDebugInfo *, BSScrapArrayAllocator> &, bool);
template void ClearArray<BSScript::UnlinkedTypes::PropertyGroupInfo, BSScrapArrayAllocator>(BSTArray<BSScript::UnlinkedTypes::PropertyGroupInfo *, BSScrapArrayAllocator> &, bool);
template void ClearArray<BSScript::UnlinkedTypes::StructOrderInfo, BSScrapArrayAllocator>(BSTArray<BSScript::UnlinkedTypes::StructOrderInfo *, BSScrapArrayAllocator> &, bool);
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSScript::UnlinkedTypes::ObjStruct *, BSTDefaultScrapScatterTable<BSFixedString, BSScript::UnlinkedTypes::ObjStruct *>>>::ClearEach<BSContainer::HashMapDeleter<BSFixedString, BSScript::UnlinkedTypes::ObjStruct *>>(BSContainer::HashMapDeleter<BSFixedString, BSScript::UnlinkedTypes::ObjStruct *> &, bool);
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSScript::UnlinkedTypes::Property *, BSTDefaultScrapScatterTable<BSFixedString, BSScript::UnlinkedTypes::Property *>>>::ClearEach<BSContainer::HashMapDeleter<BSFixedString, BSScript::UnlinkedTypes::Property *>>(BSContainer::HashMapDeleter<BSFixedString, BSScript::UnlinkedTypes::Property *> &, bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::UnlinkedTypes::ObjStruct *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::UnlinkedTypes::ObjStruct *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearEachImpl<BSContainer::HashMapDeleter<BSFixedString, BSScript::UnlinkedTypes::ObjStruct *>>(BSContainer::HashMapDeleter<BSFixedString, BSScript::UnlinkedTypes::ObjStruct *> &, bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::UnlinkedTypes::Property *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::UnlinkedTypes::Property *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearEachImpl<BSContainer::HashMapDeleter<BSFixedString, BSScript::UnlinkedTypes::Property *>>(BSContainer::HashMapDeleter<BSFixedString, BSScript::UnlinkedTypes::Property *> &, bool);
template void BSContainer::ClearHashMap<BSTHashMapTraits<BSFixedString, BSScript::UnlinkedTypes::ObjStruct *, BSTDefaultScrapScatterTable<BSFixedString, BSScript::UnlinkedTypes::ObjStruct *>>>(BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSScript::UnlinkedTypes::ObjStruct *, BSTDefaultScrapScatterTable<BSFixedString, BSScript::UnlinkedTypes::ObjStruct *>>> &, bool);
template void BSContainer::ClearHashMap<BSTHashMapTraits<BSFixedString, BSScript::UnlinkedTypes::Property *, BSTDefaultScrapScatterTable<BSFixedString, BSScript::UnlinkedTypes::Property *>>>(BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSScript::UnlinkedTypes::Property *, BSTDefaultScrapScatterTable<BSFixedString, BSScript::UnlinkedTypes::Property *>>> &, bool);
template BSContainer::ForEachResult BSTArray<BSScript::UnlinkedTypes::FunctionDebugInfo *, BSScrapArrayAllocator>::ForEach<BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::FunctionDebugInfo>>(BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::FunctionDebugInfo> &);
template BSContainer::ForEachResult BSTArray<BSScript::UnlinkedTypes::PropertyGroupInfo *, BSScrapArrayAllocator>::ForEach<BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::PropertyGroupInfo>>(BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::PropertyGroupInfo> &);
template BSContainer::ForEachResult BSTArray<BSScript::UnlinkedTypes::StructOrderInfo *, BSScrapArrayAllocator>::ForEach<BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::StructOrderInfo>>(BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::StructOrderInfo> &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<unsigned int>(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, unsigned int &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, unsigned int const &)>(void (&)(unsigned int const &, unsigned int const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned char, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned char, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedString const &, unsigned char const &)>(void (&)(BSFixedString const &, unsigned char const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::UnlinkedTypes::ObjStruct *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::UnlinkedTypes::ObjStruct *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<BSContainer::HashMapDeleter<BSFixedString, BSScript::UnlinkedTypes::ObjStruct *>>(BSContainer::HashMapDeleter<BSFixedString, BSScript::UnlinkedTypes::ObjStruct *> &, bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::UnlinkedTypes::Property *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::UnlinkedTypes::Property *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<BSContainer::HashMapDeleter<BSFixedString, BSScript::UnlinkedTypes::Property *>>(BSContainer::HashMapDeleter<BSFixedString, BSScript::UnlinkedTypes::Property *> &, bool);
template void BSScript::ErrorLogger::PostError<char const[50]>(char const (&)[50], char const *, BSScript::ErrorLogger::Severity);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(unsigned int const &, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BSScript::UnlinkedTypes::InstructionStream::ArgumentSeqElem **&& std::move<BSScript::UnlinkedTypes::InstructionStream::ArgumentSeqElem **&>(BSScript::UnlinkedTypes::InstructionStream::ArgumentSeqElem **&);
template BSScript::UnlinkedTypes::InstructionStream::ArgumentSeqElem *&& std::move<BSScript::UnlinkedTypes::InstructionStream::ArgumentSeqElem *&>(BSScript::UnlinkedTypes::InstructionStream::ArgumentSeqElem *&);
template BSScript::ByteCode::PackedInstructionStream::InstructionInfo *&& std::move<BSScript::ByteCode::PackedInstructionStream::InstructionInfo *&>(BSScript::ByteCode::PackedInstructionStream::InstructionInfo *&);
template BSScript::UnlinkedTypes::Function *&& std::move<BSScript::UnlinkedTypes::Function *&>(BSScript::UnlinkedTypes::Function *&);
template BSScript::PropertyTypeInfo::Permissions && std::move<BSScript::PropertyTypeInfo::Permissions &>(BSScript::PropertyTypeInfo::Permissions &);
template BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::FunctionDebugInfo>::ArrayElementDeleter();
template BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::PropertyGroupInfo>::ArrayElementDeleter();
template BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::StructOrderInfo>::ArrayElementDeleter();
template BSTArray<BSScript::ByteCode::Argument, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSScript::UnlinkedTypes::FunctionDebugInfo *>::BSTArrayConstIterator(BSScript::UnlinkedTypes::FunctionDebugInfo *const *);
template BSTArrayConstIterator<BSScript::UnlinkedTypes::PropertyGroupInfo *>::BSTArrayConstIterator(BSScript::UnlinkedTypes::PropertyGroupInfo *const *);
template BSTArrayConstIterator<BSScript::UnlinkedTypes::StructOrderInfo *>::BSTArrayConstIterator(BSScript::UnlinkedTypes::StructOrderInfo *const *);
template BSTArrayIterator<BSScript::UnlinkedTypes::FunctionDebugInfo *>::BSTArrayIterator(BSScript::UnlinkedTypes::FunctionDebugInfo **);
template BSTArrayIterator<BSScript::UnlinkedTypes::PropertyGroupInfo *>::BSTArrayIterator(BSScript::UnlinkedTypes::PropertyGroupInfo **);
template BSTArrayIterator<BSScript::UnlinkedTypes::StructOrderInfo *>::BSTArrayIterator(BSScript::UnlinkedTypes::StructOrderInfo **);
template BSTDefaultScrapScatterTable<unsigned int, unsigned int>::BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScrapScatterTable<unsigned int, unsigned int>>>::BSTHashMapBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator();
template BSTScrapHashMap<unsigned int, unsigned int>::BSTScrapHashMap();
template BSScrapArray<BSScript::UnlinkedTypes::FunctionDebugInfo *>::~BSScrapArray();
template BSScrapArray<BSScript::UnlinkedTypes::PropertyGroupInfo *>::~BSScrapArray();
template BSScrapArray<BSScript::UnlinkedTypes::StructOrderInfo *>::~BSScrapArray();
template BSTArray<BSScript::UnlinkedTypes::FunctionDebugInfo *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSScript::UnlinkedTypes::PropertyGroupInfo *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSScript::UnlinkedTypes::StructOrderInfo *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSScript::ByteCode::Argument, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSScript::UnlinkedTypes::FunctionDebugInfo *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSScript::UnlinkedTypes::PropertyGroupInfo *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSScript::UnlinkedTypes::StructOrderInfo *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSScript::UnlinkedTypes::FunctionDebugInfo *>::~BSTArrayIterator();
template BSTArrayIterator<BSScript::UnlinkedTypes::PropertyGroupInfo *>::~BSTArrayIterator();
template BSTArrayIterator<BSScript::UnlinkedTypes::StructOrderInfo *>::~BSTArrayIterator();
template BSTDefaultScrapScatterTable<unsigned int, unsigned int>::~BSTDefaultScrapScatterTable();
template BSTDefaultScrapScatterTable<BSFixedString, unsigned char>::~BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScrapScatterTable<unsigned int, unsigned int>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned char, BSTDefaultScrapScatterTable<BSFixedString, unsigned char>>>::~BSTHashMapBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned char, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned char, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableEntry<BSFixedString, unsigned char, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned char, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned char, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned char, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScrapHashMap<unsigned int, unsigned int>::~BSTScrapHashMap();
template BSTScrapHashMap<BSFixedString, unsigned char>::~BSTScrapHashMap();
template void BSTScrapHashMap<BSFixedString, BSScript::UnlinkedTypes::Function *>::operator delete(void *);
template struct Emit<const BSScript::ByteCode::PackedInstructionStream::InstructionInfo & (BSScript::ByteCode::PackedInstructionStream::InstructionInfo::*)(const BSScript::ByteCode::PackedInstructionStream::InstructionInfo &), &BSScript::ByteCode::PackedInstructionStream::InstructionInfo::operator=>;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(unsigned int const &);
template bool BSTArrayConstIterator<BSScript::UnlinkedTypes::FunctionDebugInfo *>::operator!=(BSTArrayConstIterator<BSScript::UnlinkedTypes::FunctionDebugInfo *> const &) const;
template bool BSTArrayConstIterator<BSScript::UnlinkedTypes::PropertyGroupInfo *>::operator!=(BSTArrayConstIterator<BSScript::UnlinkedTypes::PropertyGroupInfo *> const &) const;
template bool BSTArrayConstIterator<BSScript::UnlinkedTypes::StructOrderInfo *>::operator!=(BSTArrayConstIterator<BSScript::UnlinkedTypes::StructOrderInfo *> const &) const;
template BSScript::ByteCode::PackedInstructionStream::InstructionInfo const & BSTArray<BSScript::ByteCode::PackedInstructionStream::InstructionInfo, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSScript::ByteCode::Argument const & BSTArray<BSScript::ByteCode::Argument, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSScript::UnlinkedTypes::FunctionDebugInfo *& BSTArrayIterator<BSScript::UnlinkedTypes::FunctionDebugInfo *>::operator*() const;
template BSScript::UnlinkedTypes::PropertyGroupInfo *& BSTArrayIterator<BSScript::UnlinkedTypes::PropertyGroupInfo *>::operator*() const;
template BSScript::UnlinkedTypes::StructOrderInfo *& BSTArrayIterator<BSScript::UnlinkedTypes::StructOrderInfo *>::operator*() const;
template BSTArrayIterator<BSScript::UnlinkedTypes::FunctionDebugInfo *> & BSTArrayIterator<BSScript::UnlinkedTypes::FunctionDebugInfo *>::operator++();
template BSTArrayIterator<BSScript::UnlinkedTypes::PropertyGroupInfo *> & BSTArrayIterator<BSScript::UnlinkedTypes::PropertyGroupInfo *>::operator++();
template BSTArrayIterator<BSScript::UnlinkedTypes::StructOrderInfo *> & BSTArrayIterator<BSScript::UnlinkedTypes::StructOrderInfo *>::operator++();
template BSContainer::ForEachResult BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::FunctionDebugInfo>::operator()(BSScript::UnlinkedTypes::FunctionDebugInfo *);
template BSContainer::ForEachResult BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::PropertyGroupInfo>::operator()(BSScript::UnlinkedTypes::PropertyGroupInfo *);
template BSContainer::ForEachResult BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::StructOrderInfo>::operator()(BSScript::UnlinkedTypes::StructOrderInfo *);
template BSContainer::ForEachResult BSContainer::HashMapDeleter<BSFixedString, BSScript::UnlinkedTypes::ObjStruct *>::operator()(BSFixedString const &, BSScript::UnlinkedTypes::ObjStruct *);
template BSContainer::ForEachResult BSContainer::HashMapDeleter<BSFixedString, BSScript::UnlinkedTypes::Property *>::operator()(BSFixedString const &, BSScript::UnlinkedTypes::Property *);
template bool std::_Func_class<bool, BSFixedString const &, BSScript::TypeInfo &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::operator()(BSFixedString const &, BSScript::TypeInfo &) const;
template BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTArray<BSScript::UnlinkedTypes::PropertyGroupInfo *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSScript::UnlinkedTypes::StructOrderInfo *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSScript::ByteCode::Argument, BSTArrayHeapAllocator>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSScript::UnlinkedTypes::ObjVariable, BSTDefaultScrapScatterTable<BSFixedString, BSScript::UnlinkedTypes::ObjVariable>>>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSScript::ByteCode::Argument, BSTDefaultScrapScatterTable<BSFixedString, BSScript::ByteCode::Argument>>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::UnlinkedTypes::ObjVariable, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::UnlinkedTypes::ObjVariable, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::ByteCode::Argument, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ByteCode::Argument, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, unsigned int const &);
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned char, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned char, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, unsigned char, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSScript::UnlinkedTypes::PropertyGroupInfo *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSScript::UnlinkedTypes::StructOrderInfo *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSScript::ByteCode::Argument, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScrapScatterTable<unsigned int, unsigned int>>>::GetAt(unsigned int const &, unsigned int &) const;
template BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(unsigned int const &, unsigned int &) const;
template BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, unsigned int const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned char, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned char, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedString const &, unsigned char const &);
template BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTArray<BSFixedString, BSScrapArrayAllocator>::SetAt(unsigned int, BSFixedString const &);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScrapScatterTable<unsigned int, unsigned int>>>::SetAt(unsigned int const &, unsigned int const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned int const &, unsigned int const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScrapScatterTable<unsigned int, unsigned int>>>::Swap(BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScrapScatterTable<unsigned int, unsigned int>>> &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Swap(BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>> &);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SwapImpl(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>> &);
template BSTArrayIterator<BSScript::UnlinkedTypes::FunctionDebugInfo *> BSTArray<BSScript::UnlinkedTypes::FunctionDebugInfo *, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BSScript::UnlinkedTypes::PropertyGroupInfo *> BSTArray<BSScript::UnlinkedTypes::PropertyGroupInfo *, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BSScript::UnlinkedTypes::StructOrderInfo *> BSTArray<BSScript::UnlinkedTypes::StructOrderInfo *, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BSScript::UnlinkedTypes::FunctionDebugInfo *> BSTArray<BSScript::UnlinkedTypes::FunctionDebugInfo *, BSScrapArrayAllocator>::end();
template BSTArrayIterator<BSScript::UnlinkedTypes::PropertyGroupInfo *> BSTArray<BSScript::UnlinkedTypes::PropertyGroupInfo *, BSScrapArrayAllocator>::end();
template BSTArrayIterator<BSScript::UnlinkedTypes::StructOrderInfo *> BSTArray<BSScript::UnlinkedTypes::StructOrderInfo *, BSScrapArrayAllocator>::end();

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) BSScript::Internal::NativeFunctionStub::CreationParameters(); }
#pragma inline_depth()
