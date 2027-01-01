// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureDialogueActivate.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureDialogueActivate;
class __declspec(dllexport) BGSProcedureDialogueActivateExecState;
class __declspec(dllexport) TESPackage;
class __declspec(dllexport) IAIWorldLocationHandle;
#ifdef BETAVERSION
class __declspec(dllexport) BGSProcessContext;
class __declspec(dllexport) BGSProcessParams;
#endif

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
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aiprocess.h"
#include "shared/ai/bgsaiopsmeter.h"
#include "shared/ai/bgspackagedata.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgsproceduredialogueactivate.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/iaitarget.h"
#include "shared/ai/iaiworldlocation.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/iprocedure.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/ai/package.h"
#include "shared/misc/lipsynchanimdb.h"
#ifdef BETAVERSION
#include "shared/ai/bgsprocesscontext.h"
#endif

template BGSPackageDataBool const * BSBetaDyncast<BGSPackageDataBool const *, IPackageData *>(IPackageData *);
template IAITarget const * BSBetaDyncast<IAITarget const *, IPackageData *>(IPackageData *);
template AutoRegisterCreator<BGSProcedureDialogueActivate, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueActivate, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataLocation>::BGSPackageDataTypeCheck();
template BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueActivateParamTypes>::BGSProcedureTyped();
template BGSTypedItem<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState>::BGSTypedItem();
template BSTDerivedCreator<BGSProcedureDialogueActivate, IProcedure>::BSTDerivedCreator();
template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSPathingRequest *);
template AutoRegisterCreator<BGSProcedureDialogueActivate, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueActivate, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataLocation>::~BGSPackageDataTypeCheck();
template BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueActivateParamTypes>::~BGSProcedureTyped();
template BGSTypedItem<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState>::~BGSTypedItem();
template BSTDerivedCreator<BGSProcedureDialogueActivate, IProcedure>::~BSTDerivedCreator();
template IProcedure * BSTDerivedCreator<BGSProcedureDialogueActivate, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedureDialogueActivate, IProcedure>::Destroy(IProcedure const *) const;
template BSFixedString const & BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataLocation>::GetDefaultTypeName() const;
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueActivateParamTypes>::GetParamRequired(unsigned int) const;
template BSFixedString const & BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataLocation>::GetTypeName() const;
template char const * BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueActivateParamTypes>::QExpectedParamName(unsigned int) const;
template IPackageDataTypeCheck const & BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueActivateParamTypes>::QExpectedParamType(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueActivateParamTypes>::QExpectedParamTypeName(unsigned int) const;
template BGSAIOperationsMeter & BSTSingletonSDM<BGSAIOperationsMeter, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BGSAIOperationsMeter & BSTSingletonSDMBase<BSTSDMTraits<BGSAIOperationsMeter, BSTSingletonSDMOpStaticBuffer<BGSAIOperationsMeter>>>::QInstance();
template BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataLocation> const * BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataLocation>::QInstanceS();
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueActivateParamTypes>::QType() const;
template BSFixedString const & BGSTypedItem<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState>::QType() const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueActivateParamTypes>::QTypeS();
