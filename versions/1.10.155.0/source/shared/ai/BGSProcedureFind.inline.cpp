// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureFind.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureFind;
class __declspec(dllexport) BGSProcessContext;
class __declspec(dllexport) BGSProcessParams;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoreutils.h"
#include "bscore/bstsingleton.h"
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
#include "shared/ai/bgspackagedata.h"
#include "shared/ai/bgspackagedataobjectlist.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgsprocedurefind.h"
#include "shared/ai/bgsprocedurefind.local.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/iprocedure.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template BGSPackageDataObjectList * BSBetaDyncast<BGSPackageDataObjectList *, IPackageData *>(IPackageData *);
template BGSPackageDataTargetSelector const * BSBetaDyncast<BGSPackageDataTargetSelector const *, IPackageData *>(IPackageData *);
template void BGSInventoryList::ForEach<ValidateAndAddToObjectListFunctor>(ValidateAndAddToObjectListFunctor &) const;
template void TESObjectREFR::ForEachInventoryItem<ValidateAndAddToObjectListFunctor>(ValidateAndAddToObjectListFunctor &, bool) const;
template AutoRegisterCreator<BGSProcedureFind, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFind, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BGSPackageDataTypeCheck<BGSPackageDataObjectList, BGSPackageDataObjectList>::BGSPackageDataTypeCheck();
template BGSProcedureTyped<BGSProcedureBase, kProcedureFindParamTypes>::BGSProcedureTyped();
template BSTDerivedCreator<BGSProcedureFind, IProcedure>::BSTDerivedCreator();
template AutoRegisterCreator<BGSProcedureFind, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFind, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BGSPackageDataTypeCheck<BGSPackageDataObjectList, BGSPackageDataObjectList>::~BGSPackageDataTypeCheck();
template BGSProcedureTyped<BGSProcedureBase, kProcedureFindParamTypes>::~BGSProcedureTyped();
template BSTDerivedCreator<BGSProcedureFind, IProcedure>::~BSTDerivedCreator();
template IProcedure * BSTDerivedCreator<BGSProcedureFind, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedureFind, IProcedure>::Destroy(IProcedure const *) const;
template BSFixedString const & BGSPackageDataTypeCheck<BGSPackageDataObjectList, BGSPackageDataObjectList>::GetDefaultTypeName() const;
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureFindParamTypes>::GetParamRequired(unsigned int) const;
template BSFixedString const & BGSPackageDataTypeCheck<BGSPackageDataObjectList, BGSPackageDataObjectList>::GetTypeName() const;
template char const * BGSProcedureTyped<BGSProcedureBase, kProcedureFindParamTypes>::QExpectedParamName(unsigned int) const;
template IPackageDataTypeCheck const & BGSProcedureTyped<BGSProcedureBase, kProcedureFindParamTypes>::QExpectedParamType(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureFindParamTypes>::QExpectedParamTypeName(unsigned int) const;
template BGSPackageDataTypeCheck<BGSPackageDataObjectList, BGSPackageDataObjectList> const * BGSPackageDataTypeCheck<BGSPackageDataObjectList, BGSPackageDataObjectList>::QInstanceS();
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureFindParamTypes>::QType() const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureFindParamTypes>::QTypeS();
