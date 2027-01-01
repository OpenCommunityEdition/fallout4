// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureSleep.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureSit;
class __declspec(dllexport) BGSProcedureSleep;
class __declspec(dllexport) PathingRequestFlyLand;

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
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aiprocess.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgsproceduresleep.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/iprocedure.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/pathfinding/searches/pathingrequestflyland.h"

template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator=<PathingRequestFlyLand>(BSTSmartPointer<PathingRequestFlyLand, ::BSTSmartPointerIntrusiveRefCount> const &);
template AutoRegisterCreator<BGSProcedureSit, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterCreator<BGSProcedureSleep, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSit, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSleep, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes>::BGSProcedureTyped();
template BGSProcedureTyped<BGSProcedureBase, kProcedureSleepParamTypes>::BGSProcedureTyped();
template BSTDerivedCreator<BGSProcedureSit, IProcedure>::BSTDerivedCreator();
template BSTDerivedCreator<BGSProcedureSleep, IProcedure>::BSTDerivedCreator();
template BSTSmartPointer<PathingRequestFlyLand, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequestFlyLand *);
template AutoRegisterCreator<BGSProcedureSit, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterCreator<BGSProcedureSleep, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSit, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSleep, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes>::~BGSProcedureTyped();
template BGSProcedureTyped<BGSProcedureBase, kProcedureSleepParamTypes>::~BGSProcedureTyped();
template BSTDerivedCreator<BGSProcedureSit, IProcedure>::~BSTDerivedCreator();
template BSTDerivedCreator<BGSProcedureSleep, IProcedure>::~BSTDerivedCreator();
template BSTSmartPointer<PathingRequestFlyLand, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template PathingRequestFlyLand * BSTSmartPointer<PathingRequestFlyLand, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template PathingRequestFlyLand * BSTSmartPointerIntrusiveRefCount<PathingRequestFlyLand>::Acquire(PathingRequestFlyLand *);
template IProcedure * BSTDerivedCreator<BGSProcedureSit, IProcedure>::Create() const;
template IProcedure * BSTDerivedCreator<BGSProcedureSleep, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedureSit, IProcedure>::Destroy(IProcedure const *) const;
template void BSTDerivedCreator<BGSProcedureSleep, IProcedure>::Destroy(IProcedure const *) const;
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes>::GetParamRequired(unsigned int) const;
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureSleepParamTypes>::GetParamRequired(unsigned int) const;
template char const * BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes>::QExpectedParamName(unsigned int) const;
template char const * BGSProcedureTyped<BGSProcedureBase, kProcedureSleepParamTypes>::QExpectedParamName(unsigned int) const;
template IPackageDataTypeCheck const & BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes>::QExpectedParamType(unsigned int) const;
template IPackageDataTypeCheck const & BGSProcedureTyped<BGSProcedureBase, kProcedureSleepParamTypes>::QExpectedParamType(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes>::QExpectedParamTypeName(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureSleepParamTypes>::QExpectedParamTypeName(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes>::QType() const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureSleepParamTypes>::QType() const;
template BSFixedString const & BGSTypedItem<BGSProcedureSitSleepExecState, IProcedureTreeExecState>::QType() const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes>::QTypeS();
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureSleepParamTypes>::QTypeS();
template void BSTSmartPointerIntrusiveRefCount<PathingRequestFlyLand>::Release(PathingRequestFlyLand *);
