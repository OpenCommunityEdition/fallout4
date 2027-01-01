// The inline functions and templates of headers that the original's compiler wrote out for BSiStateTaggingUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSiStateTaggingStateListener;

#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "havok/source/behavior/custom/generator/bsistatetagging/bsistatetagginggenerator.h"
#include "havok/source/common/base/types/hkrefptr.h"

template hkRefPtr<BSiStateTaggingStateListener>::hkRefPtr();
template hkRefPtr<BSiStateTaggingStateListener>::~hkRefPtr();
template void hkRefPtr<BSiStateTaggingStateListener>::setAndDontIncrementRefCount(BSiStateTaggingStateListener *);
template BSiStateTaggingStateListener * hkRefPtr<BSiStateTaggingStateListener>::val() const;
