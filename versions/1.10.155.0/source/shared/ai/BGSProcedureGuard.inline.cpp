// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureGuard.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureGuard;
class __declspec(dllexport) BGSProcedureGuardArea;
namespace GuardUtils { struct __declspec(dllexport) FindActorToWarn; }
class __declspec(dllexport) BGSProcedureGuardExecState;

#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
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
#include "shared/ai/iprocedure.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/ai/packagetarget.h"

template void AIProcess::ForEachActorKnowledge<GuardUtils::FindActorToWarn>(GuardUtils::FindActorToWarn &);
template PackageTarget * BGSProcedureBase::GetParam<BGSPackageDataTargetSelector, PackageTarget *>(BGSProcessContext &, unsigned int, PackageTarget *) const;
template AutoRegisterCreator<BGSProcedureGuard, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterCreator<BGSProcedureGuardArea, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuard, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuardArea, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BGSTypedItem<BGSProcedureGuardExecState, IProcedureTreeExecState>::BGSTypedItem();
template BSTDerivedCreator<BGSProcedureGuard, IProcedure>::BSTDerivedCreator();
template BSTDerivedCreator<BGSProcedureGuardArea, IProcedure>::BSTDerivedCreator();
template AutoRegisterCreator<BGSProcedureGuard, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterCreator<BGSProcedureGuardArea, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuard, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuardArea, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BGSTypedItem<BGSProcedureGuardExecState, IProcedureTreeExecState>::~BGSTypedItem();
template BSTDerivedCreator<BGSProcedureGuard, IProcedure>::~BSTDerivedCreator();
template BSTDerivedCreator<BGSProcedureGuardArea, IProcedure>::~BSTDerivedCreator();
template IProcedure * BSTDerivedCreator<BGSProcedureGuard, IProcedure>::Create() const;
template IProcedure * BSTDerivedCreator<BGSProcedureGuardArea, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedureGuard, IProcedure>::Destroy(IProcedure const *) const;
template void BSTDerivedCreator<BGSProcedureGuardArea, IProcedure>::Destroy(IProcedure const *) const;
template BSFixedString const & BGSTypedItem<BGSProcedureGuardExecState, IProcedureTreeExecState>::QType() const;
