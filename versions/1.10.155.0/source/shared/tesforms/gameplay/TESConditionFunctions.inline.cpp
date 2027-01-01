// The inline functions and templates of headers that the original's compiler wrote out for TESConditionFunctions.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstsmallarray.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobjecttypeinfo.h"
#include "bssystem/bstsmartpointer.h"

template BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>();
template BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>();
template BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>::operator==(BSScript::ObjectTypeInfo const *) const;
template bool BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>::operator!=(BSScript::ObjectTypeInfo const *) const;
template BSScript::ObjectTypeInfo * BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSScript::IVirtualMachine & BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>::operator*() const;
template BSScript::ObjectTypeInfo * BSTSmartPointerIntrusiveRefCount<BSScript::ObjectTypeInfo>::Acquire(BSScript::ObjectTypeInfo *);
template void const * BSTSmallArrayHeapAllocator<104>::QBuffer() const;
template void BSTSmartPointerIntrusiveRefCount<BSScript::ObjectTypeInfo>::Release(BSScript::ObjectTypeInfo *);
