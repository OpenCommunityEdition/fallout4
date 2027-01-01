// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureWander.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureWander;
class __declspec(dllexport) PathingRequestClosePoint;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aiprocess.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgsprocedurewander.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/iprocedure.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/pathfinding/searches/pathingrequestclosepoint.h"

template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<PathingRequestClosePoint, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator=<PathingRequestClosePoint>(BSTSmartPointer<PathingRequestClosePoint, ::BSTSmartPointerIntrusiveRefCount> const &);
template AutoRegisterCreator<BGSProcedureWander, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWander, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BGSProcedureTyped<BGSProcedureBase, kProcedureWanderParamTypes>::BGSProcedureTyped();
template BSTDerivedCreator<BGSProcedureWander, IProcedure>::BSTDerivedCreator();
template BSTSmartPointer<PathingRequestClosePoint, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequestClosePoint *);
template AutoRegisterCreator<BGSProcedureWander, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWander, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BGSProcedureTyped<BGSProcedureBase, kProcedureWanderParamTypes>::~BGSProcedureTyped();
template BSTDerivedCreator<BGSProcedureWander, IProcedure>::~BSTDerivedCreator();
template BSTSmartPointer<PathingRequestClosePoint, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template PathingRequestClosePoint * BSTSmartPointer<PathingRequestClosePoint, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template PathingRequestClosePoint * BSTSmartPointerIntrusiveRefCount<PathingRequestClosePoint>::Acquire(PathingRequestClosePoint *);
template IProcedure * BSTDerivedCreator<BGSProcedureWander, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedureWander, IProcedure>::Destroy(IProcedure const *) const;
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureWanderParamTypes>::GetParamRequired(unsigned int) const;
template char const * BGSProcedureTyped<BGSProcedureBase, kProcedureWanderParamTypes>::QExpectedParamName(unsigned int) const;
template IPackageDataTypeCheck const & BGSProcedureTyped<BGSProcedureBase, kProcedureWanderParamTypes>::QExpectedParamType(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureWanderParamTypes>::QExpectedParamTypeName(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureWanderParamTypes>::QType() const;
template BSFixedString const & BGSTypedItem<BGSProcedureWanderExecState, IProcedureTreeExecState>::QType() const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureWanderParamTypes>::QTypeS();
template void BSTSmartPointerIntrusiveRefCount<PathingRequestClosePoint>::Release(PathingRequestClosePoint *);
