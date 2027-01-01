// The inline functions and templates of headers that the original's compiler wrote out for PathingSpace.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSPathingSpace;

#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/bspathingspace.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/pathfinding/pathing/pathingspace.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSTSmartPointer<PathingSpace, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingSpace *);
template BSPathingSpace * BSTSmartPointer<BSPathingSpace, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template PathingSpace * BSTSmartPointer<PathingSpace, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template struct Emit<BSPathingSpace * (*)(const BSTSmartPointer<BSPathingSpace, BSTSmartPointerIntrusiveRefCount> &), &GetPtr>;
