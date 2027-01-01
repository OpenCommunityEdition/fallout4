// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureKeepAnEyeOn.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureKeepAnEyeOn;
class __declspec(dllexport) DetectionState;

#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/aiprocess.h"
#include "game/ai/detection/detectionstate.h"
#include "shared/ai/bgspackagedataobjectlist.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgsprocedurekeepaneyeon.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/iaitarget.h"
#include "shared/ai/iprocedure.h"

template IPackageDataAIWorldLocationHandle * BGSProcedureBase::GetParam<IPackageDataAIWorldLocationHandle>(BGSProcessContext &, unsigned int) const;
template AutoRegisterCreator<BGSProcedureKeepAnEyeOn, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureKeepAnEyeOn, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BSTDerivedCreator<BGSProcedureKeepAnEyeOn, IProcedure>::BSTDerivedCreator();
template AutoRegisterCreator<BGSProcedureKeepAnEyeOn, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureKeepAnEyeOn, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BSTDerivedCreator<BGSProcedureKeepAnEyeOn, IProcedure>::~BSTDerivedCreator();
template BSTArrayConstIterator<ObjectListItem> const & BSTArrayConstIterator<ObjectListItem>::operator=(BSTArrayConstIterator<ObjectListItem> const &);
template ObjectListItem const * BSTArrayConstIterator<ObjectListItem>::operator->() const;
template IProcedure * BSTDerivedCreator<BGSProcedureKeepAnEyeOn, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedureKeepAnEyeOn, IProcedure>::Destroy(IProcedure const *) const;
