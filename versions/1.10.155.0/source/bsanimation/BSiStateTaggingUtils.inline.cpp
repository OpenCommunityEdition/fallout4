// The inline functions and templates of headers that the original's compiler wrote out for BSiStateTaggingUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSiStateTaggingStateListener;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "havok/source/behavior/custom/generator/bsistatetagging/bsistatetagginggenerator.h"
#include "havok/source/common/base/types/hkrefptr.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template hkRefPtr<BSiStateTaggingStateListener>::hkRefPtr();
template hkRefPtr<BSiStateTaggingStateListener>::~hkRefPtr();
template struct EmitConversion<hkRefPtr<BSiStateTaggingStateListener>, BSiStateTaggingStateListener *>;
template void hkRefPtr<BSiStateTaggingStateListener>::setAndDontIncrementRefCount(BSiStateTaggingStateListener *);
template BSiStateTaggingStateListener * hkRefPtr<BSiStateTaggingStateListener>::val() const;
