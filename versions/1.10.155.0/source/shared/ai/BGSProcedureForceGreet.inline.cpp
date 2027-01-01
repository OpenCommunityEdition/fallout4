// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureForceGreet.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureForceGreet;
class __declspec(dllexport) BGSPackageDataTopic;
class __declspec(dllexport) MenuTopicManager;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoreutils.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/aiprocess.h"
#include "game/dialogue/menutopic.h"
#include "shared/ai/bgspackagedatatopic.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgsprocedureforcegreet.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/iprocedure.h"
#include "shared/misc/lipsynchanimdb.h"

template BGSPackageDataTopic const * BSBetaDyncast<BGSPackageDataTopic const *, IPackageData *>(IPackageData *);
template AutoRegisterCreator<BGSProcedureForceGreet, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureForceGreet, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BGSProcedureTyped<BGSProcedureBase, kProcedureForceGreetParamTypes>::BGSProcedureTyped();
template BSTDerivedCreator<BGSProcedureForceGreet, IProcedure>::BSTDerivedCreator();
template AutoRegisterCreator<BGSProcedureForceGreet, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureForceGreet, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BGSProcedureTyped<BGSProcedureBase, kProcedureForceGreetParamTypes>::~BGSProcedureTyped();
template BSTDerivedCreator<BGSProcedureForceGreet, IProcedure>::~BSTDerivedCreator();
template IProcedure * BSTDerivedCreator<BGSProcedureForceGreet, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedureForceGreet, IProcedure>::Destroy(IProcedure const *) const;
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureForceGreetParamTypes>::GetParamRequired(unsigned int) const;
template char const * BGSProcedureTyped<BGSProcedureBase, kProcedureForceGreetParamTypes>::QExpectedParamName(unsigned int) const;
template IPackageDataTypeCheck const & BGSProcedureTyped<BGSProcedureBase, kProcedureForceGreetParamTypes>::QExpectedParamType(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureForceGreetParamTypes>::QExpectedParamTypeName(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureForceGreetParamTypes>::QType() const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureForceGreetParamTypes>::QTypeS();
