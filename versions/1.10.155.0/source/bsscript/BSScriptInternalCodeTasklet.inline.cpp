// The inline functions and templates of headers that the original's compiler wrote out for BSScriptInternalCodeTasklet.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSScript { class __declspec(dllexport) Array; }
class __declspec(dllexport) BSBitReader;
namespace BSScript { class __declspec(dllexport) Object; }
namespace BSScript { class __declspec(dllexport) Struct; }
namespace BSScript { class __declspec(dllexport) Stack; }
namespace BSScript { namespace ByteCode { class __declspec(dllexport) PackedInstructionStream; } }
namespace BSScript { class __declspec(dllexport) StackFrame; }

#include <functional>
#include <xtr1common>
#include <xutility>
#include "bscore/bsautolock.h"
#include "bscore/bstarray.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/bstscrapstlallocator.h"
#include "bsmain/bsbitstream.h"
#include "bsscript/bsscriptarray.h"
#include "bsscript/bsscriptbytecode.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptinternalcodetasklet.h"
#include "bsscript/bsscriptinternalifunccallquery.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscriptstruct.h"
#include "bsscript/bsscriptstructtypeinfo.h"
#include "bsscript/bsscripttypetraitsobject.inl"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSTThreadScrapFunction<BSScript::Variable * (BSScript::Variable &)>::BSTThreadScrapFunction(std::nullptr_t &&);
template BSTThreadScrapFunction<void (BSScript::Variable &)>::BSTThreadScrapFunction(std::nullptr_t &&);
template std::function<BSScript::Variable * (BSScript::Variable &)>::function(std::allocator_arg_t, BSTThreadScrapSTLAllocator<void> const &, std::nullptr_t);
template std::function<void (BSScript::Variable &)>::function(std::allocator_arg_t, BSTThreadScrapSTLAllocator<void> const &, std::nullptr_t);
template BSTSmartPointer<BSScript::Internal::IFuncCallQuery, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSScript::Internal::CodeTasklet *);
template bool BSTSmartPointer<BSScript::Struct, ::BSTSmartPointerIntrusiveRefCount>::operator==<BSScript::Struct, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BSScript::Struct, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template bool BSTSmartPointer<BSScript::StructTypeInfo, ::BSTSmartPointerIntrusiveRefCount>::operator==<BSScript::StructTypeInfo, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BSScript::StructTypeInfo, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template std::function<BSScript::Variable * (BSScript::Variable &)> BSCore::CreateThreadScrapFunction<BSScript::Variable * (BSScript::Variable &), std::nullptr_t>(std::nullptr_t &&);
template std::function<void (BSScript::Variable &)> BSCore::CreateThreadScrapFunction<void (BSScript::Variable &), std::nullptr_t>(std::nullptr_t &&);
template BSScript::Variable & std::forward<BSScript::Variable &>(BSScript::Variable &);
template BSScript::Variable const & std::forward<BSScript::Variable const &>(BSScript::Variable const &);
template BSAutoLock<BSScript::Struct, ::BSAutoLockDefaultPolicy>::BSAutoLock(BSScript::Struct &);
template BSAutoLockDefaultPolicy<BSScript::Struct>::BSAutoLockDefaultPolicy();
template BSAutoLock<BSScript::Struct, ::BSAutoLockDefaultPolicy>::~BSAutoLock();
template BSAutoLockDefaultPolicy<BSScript::Struct>::~BSAutoLockDefaultPolicy();
template BSTThreadScrapFunction<BSScript::Variable * (BSScript::Variable &)>::~BSTThreadScrapFunction();
template BSTThreadScrapFunction<void (BSScript::Variable &)>::~BSTThreadScrapFunction();
template BSTThreadScrapFunction<bool (BSScript::Variable const &)>::~BSTThreadScrapFunction();
template std::_Func_base<BSScript::Variable *, BSScript::Variable &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_base();
template std::_Func_base<void, BSScript::Variable &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_base();
template std::_Func_base<bool, BSScript::Variable const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_base();
template std::_Func_class<BSScript::Variable *, BSScript::Variable &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_class();
template std::_Func_class<void, BSScript::Variable &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_class();
template std::_Func_class<bool, BSScript::Variable const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_class();
template std::function<BSScript::Variable * (BSScript::Variable &)>::~function();
template std::function<void (BSScript::Variable &)>::~function();
template std::function<bool (BSScript::Variable const &)>::~function();
template BSScript::Struct & BSTSmartPointer<BSScript::Struct, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template BSScript::Variable * std::_Func_class<BSScript::Variable *, BSScript::Variable &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::operator()(BSScript::Variable &) const;
template void std::_Func_class<void, BSScript::Variable &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::operator()(BSScript::Variable &) const;
template bool std::_Func_class<bool, BSScript::Variable const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::operator()(BSScript::Variable const &) const;
template unsigned int BSTArray<BSScript::Variable, BSTArrayHeapAllocator>::AddN(BSScript::Variable const &, unsigned int);
template struct Emit<const BSTSmartPointer<BSScript::Struct, BSTSmartPointerIntrusiveRefCount> & (*)(const BSScript::Variable &, BSScript::IVirtualMachine &), &BSScript::TypeTraits<const BSTSmartPointer<BSScript::Struct, BSTSmartPointerIntrusiveRefCount> &>::ExtractFromVariable>;
template bool BSTArray<BSScript::Variable, BSTArrayHeapAllocator>::Insert(unsigned int, BSScript::Variable &&);
template bool BSTArray<BSScript::Variable, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template void BSAutoLockDefaultPolicy<BSScript::Struct>::Lock(BSScript::Struct &);
template void BSTArray<BSScript::Variable, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSScript::Variable, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BSScript::Variable, BSTArrayHeapAllocator>::RemoveLast();
template bool BSTArray<BSScript::Variable, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template struct Emit<bool (*)(const BSScript::Variable &, BSScript::IVirtualMachine &), &BSScript::TypeTraits<const BSFixedString &>::TypeMatches>;
template struct Emit<bool (*)(const BSScript::Variable &, BSScript::IVirtualMachine &), &BSScript::TypeTraits<int>::TypeMatches>;
template struct Emit<bool (*)(const BSScript::Variable &, BSScript::IVirtualMachine &), &BSScript::TypeTraits<float>::TypeMatches>;
template struct Emit<bool (*)(const BSScript::Variable &, BSScript::IVirtualMachine &), &BSScript::TypeTraits<BSFixedString>::TypeMatches>;
template struct Emit<bool (*)(const BSScript::Variable &, BSScript::IVirtualMachine &), &BSScript::TypeTraits<void>::TypeMatches>;
template void BSAutoLockDefaultPolicy<BSScript::Struct>::Unlock(BSScript::Struct &);
template bool std::_Func_class<BSScript::Variable *, BSScript::Variable &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Empty() const;
template bool std::_Func_class<void, BSScript::Variable &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Empty() const;
template bool std::_Func_class<BSScript::Variable *, BSScript::Variable &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Local() const;
template bool std::_Func_class<void, BSScript::Variable &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Local() const;
template bool std::_Func_class<bool, BSScript::Variable const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Local() const;
template void std::_Func_class<BSScript::Variable *, BSScript::Variable &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Reset();
template void std::_Func_class<void, BSScript::Variable &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Reset();
template void std::_Func_class<BSScript::Variable *, BSScript::Variable &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Set(std::_Func_base<BSScript::Variable *, BSScript::Variable &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> *);
template void std::_Func_class<void, BSScript::Variable &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Set(std::_Func_base<void, BSScript::Variable &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> *);
template void std::_Func_class<bool, BSScript::Variable const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Set(std::_Func_base<bool, BSScript::Variable const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> *);
template void std::_Func_class<BSScript::Variable *, BSScript::Variable &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Tidy();
template void std::_Func_class<void, BSScript::Variable &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Tidy();
template void std::_Func_class<bool, BSScript::Variable const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Tidy();
