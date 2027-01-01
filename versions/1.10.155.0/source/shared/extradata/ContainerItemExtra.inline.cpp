// The inline functions and templates of headers that the original's compiler wrote out for ContainerItemExtra.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bsutilities.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/extradata/extradatalist.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template bool BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount>::operator==(ExtraDataList const *) const;
template bool BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount>::operator!=(ExtraDataList const *) const;
template ExtraDataList * BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template struct Emit<bool (*)(float, float, float), &FloatEQ>;
template void BSTSmartPointerIntrusiveRefCount<ExtraDataList>::Release(ExtraDataList *);
