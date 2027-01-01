// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureKeepAnEyeOn.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureKeepAnEyeOn;
class __declspec(dllexport) DetectionState;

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
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/aiprocess.h"
#include "game/ai/detection/detectionstate.h"
#include "shared/ai/bgspackagedataobjectlist.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgsprocedurekeepaneyeon.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/iaitarget.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/iprocedure.h"
#include "shared/misc/lipsynchanimdb.h"

template IPackageDataAIWorldLocationHandle * BGSProcedureBase::GetParam<IPackageDataAIWorldLocationHandle>(BGSProcessContext &, unsigned int) const;
template AutoRegisterCreator<BGSProcedureKeepAnEyeOn, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureKeepAnEyeOn, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BGSProcedureTyped<BGSProcedureBase, kProcedureKeepAnEyeOnParamTypes>::BGSProcedureTyped();
template BSTDerivedCreator<BGSProcedureKeepAnEyeOn, IProcedure>::BSTDerivedCreator();
template AutoRegisterCreator<BGSProcedureKeepAnEyeOn, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureKeepAnEyeOn, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BGSProcedureTyped<BGSProcedureBase, kProcedureKeepAnEyeOnParamTypes>::~BGSProcedureTyped();
template BSTDerivedCreator<BGSProcedureKeepAnEyeOn, IProcedure>::~BSTDerivedCreator();
template BSTArrayConstIterator<ObjectListItem> const & BSTArrayConstIterator<ObjectListItem>::operator=(BSTArrayConstIterator<ObjectListItem> const &);
template ObjectListItem const * BSTArrayConstIterator<ObjectListItem>::operator->() const;
template IProcedure * BSTDerivedCreator<BGSProcedureKeepAnEyeOn, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedureKeepAnEyeOn, IProcedure>::Destroy(IProcedure const *) const;
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureKeepAnEyeOnParamTypes>::GetParamRequired(unsigned int) const;
template char const * BGSProcedureTyped<BGSProcedureBase, kProcedureKeepAnEyeOnParamTypes>::QExpectedParamName(unsigned int) const;
template IPackageDataTypeCheck const & BGSProcedureTyped<BGSProcedureBase, kProcedureKeepAnEyeOnParamTypes>::QExpectedParamType(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureKeepAnEyeOnParamTypes>::QExpectedParamTypeName(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureKeepAnEyeOnParamTypes>::QType() const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureKeepAnEyeOnParamTypes>::QTypeS();
