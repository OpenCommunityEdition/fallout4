// The inline functions and templates of headers that the original's compiler wrote out for ContainerItemExtra.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/extradata/extradatalist.h"

template BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template bool BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount>::operator==(ExtraDataList const *) const;
template bool BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount>::operator!=(ExtraDataList const *) const;
template ExtraDataList * BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template void BSTSmartPointerIntrusiveRefCount<ExtraDataList>::Release(ExtraDataList *);
