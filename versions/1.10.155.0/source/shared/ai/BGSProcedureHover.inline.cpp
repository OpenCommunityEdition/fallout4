// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureHover.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureHover;
struct __declspec(dllexport) BSPathingFaceTarget;
struct __declspec(dllexport) IMovementState;
class __declspec(dllexport) BSPathingRequest;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/bspathingfacetarget.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/imovementstate.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aiprocess.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgsprocedurehover.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/iprocedure.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/pathfinding/searches/pathingrequestflyhover.h"

template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<PathingRequestFlyHover, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator=<PathingRequestFlyHover>(BSTSmartPointer<PathingRequestFlyHover, ::BSTSmartPointerIntrusiveRefCount> const &);
template AutoRegisterCreator<BGSProcedureHover, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHover, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BGSProcedureTyped<BGSProcedureBase, kProcedureHoverParamTypes>::BGSProcedureTyped();
template BSTDerivedCreator<BGSProcedureHover, IProcedure>::BSTDerivedCreator();
template BSTSmartPointer<PathingRequestFlyHover, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequestFlyHover *);
template AutoRegisterCreator<BGSProcedureHover, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHover, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BGSProcedureTyped<BGSProcedureBase, kProcedureHoverParamTypes>::~BGSProcedureTyped();
template BSTDerivedCreator<BGSProcedureHover, IProcedure>::~BSTDerivedCreator();
template BSTSmartPointer<PathingRequestFlyHover, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template PathingRequestFlyHover * BSTSmartPointer<PathingRequestFlyHover, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template PathingRequestFlyHover & BSTSmartPointer<PathingRequestFlyHover, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template PathingRequestFlyHover * BSTSmartPointerIntrusiveRefCount<PathingRequestFlyHover>::Acquire(PathingRequestFlyHover *);
template IProcedure * BSTDerivedCreator<BGSProcedureHover, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedureHover, IProcedure>::Destroy(IProcedure const *) const;
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureHoverParamTypes>::GetParamRequired(unsigned int) const;
template char const * BGSProcedureTyped<BGSProcedureBase, kProcedureHoverParamTypes>::QExpectedParamName(unsigned int) const;
template IPackageDataTypeCheck const & BGSProcedureTyped<BGSProcedureBase, kProcedureHoverParamTypes>::QExpectedParamType(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureHoverParamTypes>::QExpectedParamTypeName(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureHoverParamTypes>::QType() const;
template BSFixedString const & BGSTypedItem<BGSProcedureHoverExecState, IProcedureTreeExecState>::QType() const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureHoverParamTypes>::QTypeS();
template void BSTSmartPointerIntrusiveRefCount<PathingRequestFlyHover>::Release(PathingRequestFlyHover *);
