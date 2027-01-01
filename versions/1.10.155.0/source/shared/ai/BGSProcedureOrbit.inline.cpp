// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureOrbit.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureOrbit;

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
#include "shared/ai/bgsprocedureorbit.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/iprocedure.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/pathfinding/searches/pathingrequestfly.h"
#include "shared/pathfinding/searches/pathingrequestflyorbit.h"

template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<PathingRequestFly, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<PathingRequestFlyOrbit, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator=<PathingRequestFlyOrbit>(BSTSmartPointer<PathingRequestFlyOrbit, ::BSTSmartPointerIntrusiveRefCount> const &);
template AutoRegisterCreator<BGSProcedureOrbit, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureOrbit, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BGSProcedureTyped<BGSProcedureBase, kProcedureOrbitParamTypes>::BGSProcedureTyped();
template BSTDerivedCreator<BGSProcedureOrbit, IProcedure>::BSTDerivedCreator();
template BSTSmartPointer<PathingRequestFlyOrbit, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequestFlyOrbit *);
template AutoRegisterCreator<BGSProcedureOrbit, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureOrbit, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BGSProcedureTyped<BGSProcedureBase, kProcedureOrbitParamTypes>::~BGSProcedureTyped();
template BSTDerivedCreator<BGSProcedureOrbit, IProcedure>::~BSTDerivedCreator();
template BSTSmartPointer<PathingRequestFlyOrbit, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template PathingRequestFlyOrbit * BSTSmartPointer<PathingRequestFlyOrbit, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template PathingRequestFly & BSTSmartPointer<PathingRequestFly, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template PathingRequestFlyOrbit * BSTSmartPointerIntrusiveRefCount<PathingRequestFlyOrbit>::Acquire(PathingRequestFlyOrbit *);
template IProcedure * BSTDerivedCreator<BGSProcedureOrbit, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedureOrbit, IProcedure>::Destroy(IProcedure const *) const;
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureOrbitParamTypes>::GetParamRequired(unsigned int) const;
template char const * BGSProcedureTyped<BGSProcedureBase, kProcedureOrbitParamTypes>::QExpectedParamName(unsigned int) const;
template IPackageDataTypeCheck const & BGSProcedureTyped<BGSProcedureBase, kProcedureOrbitParamTypes>::QExpectedParamType(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureOrbitParamTypes>::QExpectedParamTypeName(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureOrbitParamTypes>::QType() const;
template BSFixedString const & BGSTypedItem<BGSProcedureOrbitExecState, IProcedureTreeExecState>::QType() const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureOrbitParamTypes>::QTypeS();
template void BSTSmartPointerIntrusiveRefCount<PathingRequestFlyOrbit>::Release(PathingRequestFlyOrbit *);
