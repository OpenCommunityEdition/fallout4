// The inline functions and templates of headers that the original's compiler wrote out for CustomOverlayPapyrusProviders.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
namespace BSScript { class __declspec(dllexport) Struct; }
namespace BSScript { class __declspec(dllexport) Array; }
namespace BSScript { class __declspec(dllexport) StructTypeInfo; }
namespace BSScript { class __declspec(dllexport) Variable; }
#endif

#ifdef BETAVERSION
#include "bscore/bsautolock.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/bstscrapstlallocator.h"
#include "bsscript/bsscriptarray.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptobjecttypeinfo.h"
#include "bsscript/bsscriptstruct.h"
#include "bsscript/bsscriptstructtypeinfo.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscripttypetraitsobject.inl"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A constructor that is a template, used for an object of the same type, cannot be named in an explicit instantiation.
template <class Object>
Object EmitCopy(const Object &aOther) {
    return aOther;
}

#ifdef BETAVERSION
template BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount> EmitCopy<BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount>>(const BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount> &);
template BSTSmartPointer<BSScript::Struct, BSTSmartPointerIntrusiveRefCount> EmitCopy<BSTSmartPointer<BSScript::Struct, BSTSmartPointerIntrusiveRefCount>>(const BSTSmartPointer<BSScript::Struct, BSTSmartPointerIntrusiveRefCount> &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<unsigned int>(BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, unsigned int &) const;
template BSAutoLock<BSScript::Array, ::BSAutoLockDefaultPolicy>::BSAutoLock(BSScript::Array &);
template BSAutoLock<BSScript::Struct, ::BSAutoLockDefaultPolicy>::BSAutoLock(BSScript::Struct &);
template BSAutoLockDefaultPolicy<BSScript::Array>::BSAutoLockDefaultPolicy();
template BSAutoLockDefaultPolicy<BSScript::Struct>::BSAutoLockDefaultPolicy();
template BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> &&);
template BSTSmartPointer<BSScript::StructTypeInfo, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSAutoLock<BSScript::Array, ::BSAutoLockDefaultPolicy>::~BSAutoLock();
template BSAutoLock<BSScript::Struct, ::BSAutoLockDefaultPolicy>::~BSAutoLock();
template BSAutoLockDefaultPolicy<BSScript::Array>::~BSAutoLockDefaultPolicy();
template BSAutoLockDefaultPolicy<BSScript::Struct>::~BSAutoLockDefaultPolicy();
template BSTSmartPointer<BSScript::Array, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<BSScript::Struct, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<BSScript::StructTypeInfo, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<BSScript::ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSScript::ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSScript::ObjectTypeInfo *);
template BSTSmartPointer<BSScript::StructTypeInfo, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSScript::StructTypeInfo, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSScript::StructTypeInfo, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTSmartPointer<BSScript::Array, ::BSTSmartPointerIntrusiveRefCount>::operator==(BSScript::Array const *) const;
template bool BSTSmartPointer<BSScript::Struct, ::BSTSmartPointerIntrusiveRefCount>::operator==(BSScript::Struct const *) const;
template bool BSTSmartPointer<BSScript::StructTypeInfo, ::BSTSmartPointerIntrusiveRefCount>::operator==(BSScript::StructTypeInfo const *) const;
template bool BSTSmartPointer<BSScript::Array, ::BSTSmartPointerIntrusiveRefCount>::operator!=(BSScript::Array const *) const;
template bool BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>::operator!=(BSScript::Object const *) const;
template bool BSTSmartPointer<BSScript::Struct, ::BSTSmartPointerIntrusiveRefCount>::operator!=(BSScript::Struct const *) const;
template bool BSTSmartPointer<BSScript::StructTypeInfo, ::BSTSmartPointerIntrusiveRefCount>::operator!=(BSScript::StructTypeInfo const *) const;
template BSScript::Variable & BSTArray<BSScript::Variable, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSScript::Array * BSTSmartPointer<BSScript::Array, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSScript::Struct * BSTSmartPointer<BSScript::Struct, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSScript::StructTypeInfo * BSTSmartPointer<BSScript::StructTypeInfo, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSScript::Array & BSTSmartPointer<BSScript::Array, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template BSScript::Object & BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template BSScript::Struct & BSTSmartPointer<BSScript::Struct, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template BSScript::Array * BSTSmartPointerIntrusiveRefCount<BSScript::Array>::Acquire(BSScript::Array *);
template BSScript::Struct * BSTSmartPointerIntrusiveRefCount<BSScript::Struct>::Acquire(BSScript::Struct *);
template BSScript::StructTypeInfo * BSTSmartPointerIntrusiveRefCount<BSScript::StructTypeInfo>::Acquire(BSScript::StructTypeInfo *);
template struct Emit<BSScript::Object * (*)(const BSScript::Variable &, BSScript::IVirtualMachine &), &BSScript::TypeTraits<BSScript::Object *>::ExtractFromVariable>;
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned int, BSTDefaultScatterTable<BSFixedString, unsigned int>>>::GetAt(BSFixedString const &, unsigned int &) const;
template BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSFixedString const &, unsigned int &) const;
template BSScript::Object * BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSAutoLockDefaultPolicy<BSScript::Array>::Lock(BSScript::Array &);
template void BSAutoLockDefaultPolicy<BSScript::Struct>::Lock(BSScript::Struct &);
template struct Emit<BSScript::TypeInfo (*)(BSScript::IVirtualMachine &), &BSScript::TypeTraits<BSScript::Object *>::QTypeInfo>;
template void BSTSmartPointerIntrusiveRefCount<BSScript::Array>::Release(BSScript::Array *);
template void BSTSmartPointerIntrusiveRefCount<BSScript::Struct>::Release(BSScript::Struct *);
template void BSTSmartPointerIntrusiveRefCount<BSScript::StructTypeInfo>::Release(BSScript::StructTypeInfo *);
template struct Emit<bool (*)(const BSScript::Variable &, BSScript::IVirtualMachine &), &BSScript::TypeTraits<BSScript::Object *>::TypeMatches>;
template void BSAutoLockDefaultPolicy<BSScript::Array>::Unlock(BSScript::Array &);
template void BSAutoLockDefaultPolicy<BSScript::Struct>::Unlock(BSScript::Struct &);
#endif
