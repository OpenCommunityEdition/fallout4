// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureTravel.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESPackage;
class __declspec(dllexport) PathingRequestFly;
class __declspec(dllexport) BGSVisitProceduresInitActorLocation;

#include "bspathfinding/bspathingrequest.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/package.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/pathfinding/searches/pathingrequestfly.h"
#include "shared/pathfinding/searches/pathingrequestflyland.h"

template BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<PathingRequestFlyLand, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount>::operator=<PathingRequestFlyLand>(BSTSmartPointer<PathingRequestFlyLand, BSTSmartPointerIntrusiveRefCount> const &);
