// The inline functions and templates of headers that the original's compiler wrote out for BSScriptObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSScript { class __declspec(dllexport) Object; }
namespace BSScript { class __declspec(dllexport) ObjectTypeInfo; }
namespace BSScript { class __declspec(dllexport) Stack; }

#include <functional>
#include <xtr1common>
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/bstscrapstlallocator.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptobjecttypeinfo.h"
#include "bsscript/bsscriptstack.h"
#include "bssystem/bstsmartpointer.h"

// A constructor that is a template, used for an object of the same type, cannot be named in an explicit instantiation.
template <class Object>
Object EmitCopy(const Object &aOther) {
    return aOther;
}

template BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> EmitCopy<BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>>(const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> &);
template void * BSAtomicCompareExchange<void *>(void *volatile *, void *, void *);
template void * BSAtomicCompareExchange<void *>(void *volatile *, void *, void *, BSIntToType<8>);
template BSScript::Object const & std::forward<BSScript::Object const &>(BSScript::Object const &);
template BSTSmartPointer<BSScript::Stack, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<BSScript::Stack, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTThreadScrapFunction<bool (BSScript::Object const &)>::~BSTThreadScrapFunction();
template std::_Func_base<bool, BSScript::Object const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_base();
template std::_Func_class<bool, BSScript::Object const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_class();
template std::function<bool (BSScript::Object const &)>::~function();
template bool BSTSmartPointer<BSScript::Stack, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template BSScript::Stack * BSTSmartPointer<BSScript::Stack, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSScript::Stack * BSTSmartPointer<BSScript::Stack, ::BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template void BSTSmartPointerIntrusiveRefCount<BSScript::Stack>::Release(BSScript::Stack *);
template bool std::_Func_class<bool, BSScript::Object const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Local() const;
template void std::_Func_class<bool, BSScript::Object const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Set(std::_Func_base<bool, BSScript::Object const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> *);
template void std::_Func_class<bool, BSScript::Object const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Tidy();
