// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureLockUnlock.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureLock;
class __declspec(dllexport) BGSProcedureUnlock;
namespace LockUtils { struct __declspec(dllexport) FindActorToWarn; }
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
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/aiprocess.h"
#include "shared/ai/bgsailockutils.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgsprocedurelockunlock.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/iprocedure.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/lipsynchanimdb.h"

template void AIProcess::ForEachActorKnowledge<LockUtils::FindActorToWarn>(LockUtils::FindActorToWarn &);
template AutoRegisterCreator<BGSProcedureLock, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterCreator<BGSProcedureUnlock, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureLock, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUnlock, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BGSProcedureTyped<BGSProcedureBase, kProcedureLockParamTypes>::BGSProcedureTyped();
template BGSProcedureTyped<BGSProcedureBase, kProcedureUnlockParamTypes>::BGSProcedureTyped();
template BSTDerivedCreator<BGSProcedureLock, IProcedure>::BSTDerivedCreator();
template BSTDerivedCreator<BGSProcedureUnlock, IProcedure>::BSTDerivedCreator();
template AutoRegisterCreator<BGSProcedureLock, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterCreator<BGSProcedureUnlock, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureLock, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUnlock, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BGSProcedureTyped<BGSProcedureBase, kProcedureLockParamTypes>::~BGSProcedureTyped();
template BGSProcedureTyped<BGSProcedureBase, kProcedureUnlockParamTypes>::~BGSProcedureTyped();
template BSTDerivedCreator<BGSProcedureLock, IProcedure>::~BSTDerivedCreator();
template BSTDerivedCreator<BGSProcedureUnlock, IProcedure>::~BSTDerivedCreator();
template IProcedure * BSTDerivedCreator<BGSProcedureLock, IProcedure>::Create() const;
template IProcedure * BSTDerivedCreator<BGSProcedureUnlock, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedureLock, IProcedure>::Destroy(IProcedure const *) const;
template void BSTDerivedCreator<BGSProcedureUnlock, IProcedure>::Destroy(IProcedure const *) const;
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureLockParamTypes>::GetParamRequired(unsigned int) const;
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureUnlockParamTypes>::GetParamRequired(unsigned int) const;
template char const * BGSProcedureTyped<BGSProcedureBase, kProcedureLockParamTypes>::QExpectedParamName(unsigned int) const;
template char const * BGSProcedureTyped<BGSProcedureBase, kProcedureUnlockParamTypes>::QExpectedParamName(unsigned int) const;
template IPackageDataTypeCheck const & BGSProcedureTyped<BGSProcedureBase, kProcedureLockParamTypes>::QExpectedParamType(unsigned int) const;
template IPackageDataTypeCheck const & BGSProcedureTyped<BGSProcedureBase, kProcedureUnlockParamTypes>::QExpectedParamType(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureLockParamTypes>::QExpectedParamTypeName(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureUnlockParamTypes>::QExpectedParamTypeName(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureLockParamTypes>::QType() const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureUnlockParamTypes>::QType() const;
template BSFixedString const & BGSTypedItem<BGSProcedureLockUnlockExecState, IProcedureTreeExecState>::QType() const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureLockParamTypes>::QTypeS();
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureUnlockParamTypes>::QTypeS();
