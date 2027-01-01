// The inline functions and templates of headers that the original's compiler wrote out for BGSObjectInstance.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/tesforms/objects/tesobject.h"

template BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount> &&);
