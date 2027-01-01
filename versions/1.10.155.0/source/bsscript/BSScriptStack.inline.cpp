// The inline functions and templates of headers that the original's compiler wrote out for BSScriptStack.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSScript { class __declspec(dllexport) MemoryPage; }
namespace BSScript { namespace Internal { class __declspec(dllexport) ScriptFunction; } }
namespace BSScript { namespace Internal { class __declspec(dllexport) VDescTable; } }
namespace BSScript { class __declspec(dllexport) StackFrame; }
namespace BSScript { class __declspec(dllexport) Stack; }
namespace BSScript { namespace UnlinkedTypes { class __declspec(dllexport) Function; } }

#include <functional>
#include <xtr1common>
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptinternalcodetasklet.h"
#include "bsscript/bsscriptinternalscriptfunction.h"
#include "bsscript/bsscriptinternalvdesctable.h"
#include "bsscript/bsscriptmemorypagepolicy.h"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscriptunlinkedtypes.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedString const &, unsigned int const &)>(void (&)(BSFixedString const &, unsigned int const &), bool);
template void BSScript::ErrorLogger::PostError<char const[14]>(char const (&)[14], BSScript::ErrorLogger::Severity);
template BSScript::TypeInfo & std::forward<BSScript::TypeInfo &>(BSScript::TypeInfo &);
template BSFixedString const & std::forward<BSFixedString const &>(BSFixedString const &);
template BSScript::Stack::MemoryPageData && std::move<BSScript::Stack::MemoryPageData &>(BSScript::Stack::MemoryPageData &);
template BSTSmartPointer<BSScript::MemoryPage, BSTSmartPointerAutoPtr> && std::move<BSTSmartPointer<BSScript::MemoryPage, BSTSmartPointerAutoPtr> &>(BSTSmartPointer<BSScript::MemoryPage, BSTSmartPointerAutoPtr> &);
template BSScrapArray<BSScript::StackFrame const *>::BSScrapArray(unsigned int, unsigned int);
template BSTArray<BSScript::StackFrame const *, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArray<BSScript::Stack::MemoryPageData, BSTSmallArrayHeapAllocator<48>>::BSTArray<BSScript::Stack::MemoryPageData, BSTSmallArrayHeapAllocator<48>>();
template BSTDefaultScrapScatterTable<BSFixedString, unsigned int>::BSTDefaultScrapScatterTable<BSFixedString, unsigned int>();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned int, BSTDefaultScrapScatterTable<BSFixedString, unsigned int>>>::BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned int, BSTDefaultScrapScatterTable<BSFixedString, unsigned int>>>();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage>>();
template BSTScrapHashMap<BSFixedString, unsigned int>::BSTScrapHashMap<BSFixedString, unsigned int>();
template BSTSmallArray<BSScript::Stack::MemoryPageData, 3>::BSTSmallArray<BSScript::Stack::MemoryPageData, 3>();
template BSTSmartPointer<BSScript::Internal::CodeTasklet, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSScript::Internal::CodeTasklet *);
template BSTSmartPointer<BSScript::MemoryPage, BSTSmartPointerAutoPtr>::BSTSmartPointer(BSTSmartPointer<BSScript::MemoryPage, BSTSmartPointerAutoPtr> &&);
template BSTSmartPointer<BSScript::MemoryPage, BSTSmartPointerAutoPtr>::BSTSmartPointer<BSScript::MemoryPage, BSTSmartPointerAutoPtr>();
template BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSScript::Stack *);
template BSTTuple<BSFixedString, BSScript::TypeInfo>::BSTTuple<BSFixedString, BSScript::TypeInfo>();
template BSTArray<BSScript::StackFrame const *, BSScrapArrayAllocator>::~BSTArray<BSScript::StackFrame const *, BSScrapArrayAllocator>();
template BSTDefaultScrapScatterTable<BSFixedString, unsigned int>::~BSTDefaultScrapScatterTable<BSFixedString, unsigned int>();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned int, BSTDefaultScrapScatterTable<BSFixedString, unsigned int>>>::~BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned int, BSTDefaultScrapScatterTable<BSFixedString, unsigned int>>>();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage>>();
template BSTScrapHashMap<BSFixedString, unsigned int>::~BSTScrapHashMap<BSFixedString, unsigned int>();
template BSTSmartPointer<BSScript::Internal::CodeTasklet, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BSScript::Internal::CodeTasklet, BSTSmartPointerIntrusiveRefCount>();
template BSTSmartPointer<BSScript::MemoryPage, BSTSmartPointerAutoPtr>::~BSTSmartPointer<BSScript::MemoryPage, BSTSmartPointerAutoPtr>();
template BSTTuple<BSFixedString, BSScript::TypeInfo>::~BSTTuple<BSFixedString, BSScript::TypeInfo>();
template std::_Func_base<bool, BSFixedString const &, BSScript::TypeInfo &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_base<bool, BSFixedString const &, BSScript::TypeInfo &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>();
template std::_Func_class<bool, BSFixedString const &, BSScript::TypeInfo &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_class<bool, BSFixedString const &, BSScript::TypeInfo &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>();
template std::function<bool (BSFixedString const &, BSScript::TypeInfo &)>::~function<bool (BSFixedString const &, BSScript::TypeInfo &)>();
template BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount> &&);
template bool BSTSmartPointer<BSScript::Internal::CodeTasklet, BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<BSScript::Internal::CodeTasklet, BSTSmartPointerIntrusiveRefCount>::operator==(BSScript::Internal::CodeTasklet const *) const;
template bool BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount>::operator==(BSScript::Stack const *) const;
template bool BSTSmartPointer<BSScript::Internal::CodeTasklet, BSTSmartPointerIntrusiveRefCount>::operator!=(BSScript::Internal::CodeTasklet const *) const;
template bool BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount>::operator!=(BSScript::Stack const *) const;
template BSScript::StackFrame const *& BSTArray<BSScript::StackFrame const *, BSScrapArrayAllocator>::operator[](unsigned int);
template BSScript::Stack::MemoryPageData & BSTArray<BSScript::Stack::MemoryPageData, BSTSmallArrayHeapAllocator<48>>::operator[](unsigned int);
template BSScript::Stack::MemoryPageData const & BSTArray<BSScript::Stack::MemoryPageData, BSTSmallArrayHeapAllocator<48>>::operator[](unsigned int) const;
template BSScript::Internal::CodeTasklet * BSTSmartPointer<BSScript::Internal::CodeTasklet, BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSScript::MemoryPage * BSTSmartPointer<BSScript::MemoryPage, BSTSmartPointerAutoPtr>::operator->() const;
template BSScript::Internal::CodeTasklet * BSTSmartPointerIntrusiveRefCount<BSScript::Internal::CodeTasklet>::Acquire(BSScript::Internal::CodeTasklet *);
template BSScript::Stack * BSTSmartPointerIntrusiveRefCount<BSScript::Stack>::Acquire(BSScript::Stack *);
template unsigned int BSTArray<BSScript::Stack::MemoryPageData, BSTSmallArrayHeapAllocator<48>>::AddUninitialized();
template void BSTArray<BSScript::StackFrame const *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSScript::StackFrame const *, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSScript::StackFrame const *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BSScript::StackFrame const *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSScript::StackFrame const *, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedString const &, unsigned int const &);
template BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template void BSTSmartPointerAutoPtr<BSScript::MemoryPage>::Release(BSScript::MemoryPage *);
template void BSTSmartPointerIntrusiveRefCount<BSScript::Internal::CodeTasklet>::Release(BSScript::Internal::CodeTasklet *);
template bool std::_Func_class<bool, BSFixedString const &, BSScript::TypeInfo &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Local() const;
template void std::_Func_class<bool, BSFixedString const &, BSScript::TypeInfo &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Set(std::_Func_base<bool, BSFixedString const &, BSScript::TypeInfo &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> *);
template void std::_Func_class<bool, BSFixedString const &, BSScript::TypeInfo &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Tidy();

#ifdef BETAVERSION
template BSTArray<BSScript::Stack::MemoryPageData, BSTSmallArrayHeapAllocator<48>>::~BSTArray<BSScript::Stack::MemoryPageData, BSTSmallArrayHeapAllocator<48>>();
#endif
