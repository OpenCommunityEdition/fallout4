// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureForceGreet.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureForceGreet;
class __declspec(dllexport) BGSPackageDataTopic;
class __declspec(dllexport) MenuTopicManager;

#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/aiprocess.h"
#include "game/dialogue/menutopic.h"
#include "shared/ai/bgspackagedatatopic.h"
#include "shared/ai/bgsprocedureforcegreet.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/iprocedure.h"

template BGSPackageDataTopic const * BSBetaDyncast<BGSPackageDataTopic const *, IPackageData *>(IPackageData *);
template AutoRegisterCreator<BGSProcedureForceGreet, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureForceGreet, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BSTDerivedCreator<BGSProcedureForceGreet, IProcedure>::BSTDerivedCreator();
template AutoRegisterCreator<BGSProcedureForceGreet, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureForceGreet, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BSTDerivedCreator<BGSProcedureForceGreet, IProcedure>::~BSTDerivedCreator();
template IProcedure * BSTDerivedCreator<BGSProcedureForceGreet, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedureForceGreet, IProcedure>::Destroy(IProcedure const *) const;
