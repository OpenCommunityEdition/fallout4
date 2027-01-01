// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureDialogueActivate.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESPackage;
class __declspec(dllexport) IAIWorldLocationHandle;
#ifdef BETAVERSION
class __declspec(dllexport) BGSProcessContext;
class __declspec(dllexport) BGSProcessParams;
#endif

#include "bscore/bstsingleton.h"
#include "bspathfinding/bspathingrequest.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/ai/bgsaiopsmeter.h"
#include "shared/ai/iaitarget.h"
#include "shared/ai/iaiworldlocation.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/package.h"
#ifdef BETAVERSION
#include "shared/ai/bgsprocesscontext.h"
#endif

template IAITarget const * BSBetaDyncast<IAITarget const *, IPackageData *>(IPackageData *);
template BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSPathingRequest *);
template BGSAIOperationsMeter & BSTSingletonSDM<BGSAIOperationsMeter, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BGSAIOperationsMeter & BSTSingletonSDMBase<BSTSDMTraits<BGSAIOperationsMeter, BSTSingletonSDMOpStaticBuffer<BGSAIOperationsMeter>>>::QInstance();
