// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureGuard.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureGuard;
class __declspec(dllexport) BGSProcedureGuardArea;
namespace GuardUtils { struct __declspec(dllexport) FindActorToWarn; }
class __declspec(dllexport) BGSProcedureGuardExecState;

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
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/aiprocess.h"
#include "shared/ai/bgsaiguardutils.h"
#include "shared/ai/bgspackagedata.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgsprocedureguard.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/iprocedure.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/ai/packagetarget.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/lipsynchanimdb.h"

template void AIProcess::ForEachActorKnowledge<GuardUtils::FindActorToWarn>(GuardUtils::FindActorToWarn &);
template PackageTarget * BGSProcedureBase::GetParam<BGSPackageDataTargetSelector, PackageTarget *>(BGSProcessContext &, unsigned int, PackageTarget *) const;
template AutoRegisterCreator<BGSProcedureGuard, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterCreator<BGSProcedureGuardArea, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuard, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuardArea, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BGSProcedureTyped<BGSProcedureBase, kProcedureGuardAreaParamTypes>::BGSProcedureTyped();
template BGSProcedureTyped<BGSProcedureBase, kProcedureGuardParamTypes>::BGSProcedureTyped();
template BGSTypedItem<BGSProcedureGuardExecState, IProcedureTreeExecState>::BGSTypedItem();
template BSTDerivedCreator<BGSProcedureGuard, IProcedure>::BSTDerivedCreator();
template BSTDerivedCreator<BGSProcedureGuardArea, IProcedure>::BSTDerivedCreator();
template AutoRegisterCreator<BGSProcedureGuard, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterCreator<BGSProcedureGuardArea, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuard, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuardArea, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BGSProcedureTyped<BGSProcedureBase, kProcedureGuardAreaParamTypes>::~BGSProcedureTyped();
template BGSProcedureTyped<BGSProcedureBase, kProcedureGuardParamTypes>::~BGSProcedureTyped();
template BGSTypedItem<BGSProcedureGuardExecState, IProcedureTreeExecState>::~BGSTypedItem();
template BSTDerivedCreator<BGSProcedureGuard, IProcedure>::~BSTDerivedCreator();
template BSTDerivedCreator<BGSProcedureGuardArea, IProcedure>::~BSTDerivedCreator();
template IProcedure * BSTDerivedCreator<BGSProcedureGuard, IProcedure>::Create() const;
template IProcedure * BSTDerivedCreator<BGSProcedureGuardArea, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedureGuard, IProcedure>::Destroy(IProcedure const *) const;
template void BSTDerivedCreator<BGSProcedureGuardArea, IProcedure>::Destroy(IProcedure const *) const;
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureGuardAreaParamTypes>::GetParamRequired(unsigned int) const;
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureGuardParamTypes>::GetParamRequired(unsigned int) const;
template char const * BGSProcedureTyped<BGSProcedureBase, kProcedureGuardAreaParamTypes>::QExpectedParamName(unsigned int) const;
template char const * BGSProcedureTyped<BGSProcedureBase, kProcedureGuardParamTypes>::QExpectedParamName(unsigned int) const;
template IPackageDataTypeCheck const & BGSProcedureTyped<BGSProcedureBase, kProcedureGuardAreaParamTypes>::QExpectedParamType(unsigned int) const;
template IPackageDataTypeCheck const & BGSProcedureTyped<BGSProcedureBase, kProcedureGuardParamTypes>::QExpectedParamType(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureGuardAreaParamTypes>::QExpectedParamTypeName(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureGuardParamTypes>::QExpectedParamTypeName(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureGuardAreaParamTypes>::QType() const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureGuardParamTypes>::QType() const;
template BSFixedString const & BGSTypedItem<BGSProcedureGuardExecState, IProcedureTreeExecState>::QType() const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureGuardAreaParamTypes>::QTypeS();
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureGuardParamTypes>::QTypeS();
