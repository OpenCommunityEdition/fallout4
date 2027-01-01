// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureTravel.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureTravel;
class __declspec(dllexport) TESPackage;
class __declspec(dllexport) PathingRequestFly;
class __declspec(dllexport) BGSVisitProceduresInitActorLocation;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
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
#include "shared/ai/bgsproceduretravel.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/iprocedure.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/ai/package.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/pathfinding/searches/pathingrequestfly.h"
#include "shared/pathfinding/searches/pathingrequestflyland.h"
#include "shared/tesforms/character/bgsequipslot.h"

template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<PathingRequestFlyLand, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator=<PathingRequestFlyLand>(BSTSmartPointer<PathingRequestFlyLand, ::BSTSmartPointerIntrusiveRefCount> const &);
template AutoRegisterCreator<BGSProcedureTravel, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTravel, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>::BGSProcedureTyped();
template BSTDerivedCreator<BGSProcedureTravel, IProcedure>::BSTDerivedCreator();
template AutoRegisterCreator<BGSProcedureTravel, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTravel, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>::~BGSProcedureTyped();
template BSTDerivedCreator<BGSProcedureTravel, IProcedure>::~BSTDerivedCreator();
template IProcedure * BSTDerivedCreator<BGSProcedureTravel, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedureTravel, IProcedure>::Destroy(IProcedure const *) const;
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>::GetParamRequired(unsigned int) const;
template char const * BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>::QExpectedParamName(unsigned int) const;
template IPackageDataTypeCheck const & BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>::QExpectedParamType(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>::QExpectedParamTypeName(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>::QType() const;
template BSFixedString const & BGSTypedItem<BGSProcedureTravelExecState, IProcedureTreeExecState>::QType() const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>::QTypeS();
