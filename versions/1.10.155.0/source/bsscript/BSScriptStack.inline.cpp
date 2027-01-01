// The inline functions and templates of headers that the original's compiler wrote out for BSScriptStack.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSScript { namespace Internal { class __declspec(dllexport) ScriptFunction; } }
namespace BSScript { namespace Internal { class __declspec(dllexport) VDescTable; } }
namespace BSScript { namespace UnlinkedTypes { class __declspec(dllexport) Function; } }

#include <functional>
#include <xtr1common>
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/bsttuple.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptinternalcodetasklet.h"
#include "bsscript/bsscriptinternalscriptfunction.h"
#include "bsscript/bsscriptinternalvdesctable.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscriptunlinkedtypes.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedString const &, unsigned int const &)>(void (&)(BSFixedString const &, unsigned int const &), bool);
template void BSScript::ErrorLogger::PostError<char const[14]>(char const (&)[14], BSScript::ErrorLogger::Severity);
template BSScript::TypeInfo & std::forward<BSScript::TypeInfo &>(BSScript::TypeInfo &);
template BSFixedString const & std::forward<BSFixedString const &>(BSFixedString const &);
template BSTDefaultScrapScatterTable<BSFixedString, unsigned int>::BSTDefaultScrapScatterTable<BSFixedString, unsigned int>();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned int, BSTDefaultScrapScatterTable<BSFixedString, unsigned int>>>::BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned int, BSTDefaultScrapScatterTable<BSFixedString, unsigned int>>>();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage>>();
template BSTScrapHashMap<BSFixedString, unsigned int>::BSTScrapHashMap<BSFixedString, unsigned int>();
template BSTSmartPointer<BSScript::Internal::CodeTasklet, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSScript::Internal::CodeTasklet *);
template BSTTuple<BSFixedString, BSScript::TypeInfo>::BSTTuple<BSFixedString, BSScript::TypeInfo>();
template BSTDefaultScrapScatterTable<BSFixedString, unsigned int>::~BSTDefaultScrapScatterTable<BSFixedString, unsigned int>();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned int, BSTDefaultScrapScatterTable<BSFixedString, unsigned int>>>::~BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned int, BSTDefaultScrapScatterTable<BSFixedString, unsigned int>>>();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage>>();
template BSTScrapHashMap<BSFixedString, unsigned int>::~BSTScrapHashMap<BSFixedString, unsigned int>();
template BSTSmartPointer<BSScript::Internal::CodeTasklet, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BSScript::Internal::CodeTasklet, BSTSmartPointerIntrusiveRefCount>();
template BSTTuple<BSFixedString, BSScript::TypeInfo>::~BSTTuple<BSFixedString, BSScript::TypeInfo>();
template std::_Func_base<bool, BSFixedString const &, BSScript::TypeInfo &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_base<bool, BSFixedString const &, BSScript::TypeInfo &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>();
template std::_Func_class<bool, BSFixedString const &, BSScript::TypeInfo &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_class<bool, BSFixedString const &, BSScript::TypeInfo &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>();
template std::function<bool (BSFixedString const &, BSScript::TypeInfo &)>::~function<bool (BSFixedString const &, BSScript::TypeInfo &)>();
template bool BSTSmartPointer<BSScript::Internal::CodeTasklet, BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<BSScript::Internal::CodeTasklet, BSTSmartPointerIntrusiveRefCount>::operator==(BSScript::Internal::CodeTasklet const *) const;
template bool BSTSmartPointer<BSScript::Internal::CodeTasklet, BSTSmartPointerIntrusiveRefCount>::operator!=(BSScript::Internal::CodeTasklet const *) const;
template BSScript::Internal::CodeTasklet * BSTSmartPointer<BSScript::Internal::CodeTasklet, BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSScript::Internal::CodeTasklet * BSTSmartPointerIntrusiveRefCount<BSScript::Internal::CodeTasklet>::Acquire(BSScript::Internal::CodeTasklet *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedString const &, unsigned int const &);
template BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template void BSTSmartPointerIntrusiveRefCount<BSScript::Internal::CodeTasklet>::Release(BSScript::Internal::CodeTasklet *);
template bool std::_Func_class<bool, BSFixedString const &, BSScript::TypeInfo &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Local() const;
template void std::_Func_class<bool, BSFixedString const &, BSScript::TypeInfo &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Set(std::_Func_base<bool, BSFixedString const &, BSScript::TypeInfo &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> *);
template void std::_Func_class<bool, BSFixedString const &, BSScript::TypeInfo &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Tidy();
