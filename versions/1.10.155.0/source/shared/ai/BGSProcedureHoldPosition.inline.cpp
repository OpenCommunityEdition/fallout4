// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureHoldPosition.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureHoldPosition;
class __declspec(dllexport) BGSProcedureCleanUpContext;

#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/aiprocess.h"
#include "shared/ai/bgsprocedureholdposition.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/iprocedure.h"

template AutoRegisterCreator<BGSProcedureHoldPosition, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHoldPosition, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BSTDerivedCreator<BGSProcedureHoldPosition, IProcedure>::BSTDerivedCreator();
template AutoRegisterCreator<BGSProcedureHoldPosition, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHoldPosition, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BSTDerivedCreator<BGSProcedureHoldPosition, IProcedure>::~BSTDerivedCreator();
template IProcedure * BSTDerivedCreator<BGSProcedureHoldPosition, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedureHoldPosition, IProcedure>::Destroy(IProcedure const *) const;
