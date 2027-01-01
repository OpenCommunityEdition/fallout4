// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureFlee.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bspathfinding/bspathingrequest.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/ai/bgsprocedureflee.h"
#include "shared/ai/iprocedure.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/pathfinding/searches/pathingrequestflee.h"

template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator=<PathingRequest>(BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator=<PathingRequestFlee>(BSTSmartPointer<PathingRequestFlee, ::BSTSmartPointerIntrusiveRefCount> const &);
template AutoRegisterCreator<BGSProcedureFlee, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFlee, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);

#ifdef BETAVERSION
template BSTDerivedCreator<BGSProcedureFlee, IProcedure>::BSTDerivedCreator();
template BSTSmartPointer<PathingRequestFlee, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequestFlee *);
template AutoRegisterCreator<BGSProcedureFlee, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFlee, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
#endif
