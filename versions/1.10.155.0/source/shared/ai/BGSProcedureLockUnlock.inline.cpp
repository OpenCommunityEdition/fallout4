// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureLockUnlock.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureLock;
class __declspec(dllexport) BGSProcedureUnlock;
namespace LockUtils { struct __declspec(dllexport) FindActorToWarn; }
class __declspec(dllexport) BGSVisitProceduresInitActorLocation;

#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/aiprocess.h"
#include "shared/ai/bgsailockutils.h"
#include "shared/ai/bgsprocedurelockunlock.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/iprocedure.h"
#include "shared/ai/iproceduretreeitem.h"

template void AIProcess::ForEachActorKnowledge<LockUtils::FindActorToWarn>(LockUtils::FindActorToWarn &);
template AutoRegisterCreator<BGSProcedureLock, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterCreator<BGSProcedureUnlock, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureLock, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUnlock, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BSTDerivedCreator<BGSProcedureLock, IProcedure>::BSTDerivedCreator();
template BSTDerivedCreator<BGSProcedureUnlock, IProcedure>::BSTDerivedCreator();
template AutoRegisterCreator<BGSProcedureLock, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterCreator<BGSProcedureUnlock, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureLock, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUnlock, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BSTDerivedCreator<BGSProcedureLock, IProcedure>::~BSTDerivedCreator();
template BSTDerivedCreator<BGSProcedureUnlock, IProcedure>::~BSTDerivedCreator();
template IProcedure * BSTDerivedCreator<BGSProcedureLock, IProcedure>::Create() const;
template IProcedure * BSTDerivedCreator<BGSProcedureUnlock, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedureLock, IProcedure>::Destroy(IProcedure const *) const;
template void BSTDerivedCreator<BGSProcedureUnlock, IProcedure>::Destroy(IProcedure const *) const;
template BSFixedString const & BGSTypedItem<BGSProcedureLockUnlockExecState, IProcedureTreeExecState>::QType() const;
