// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureAcquire.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureAcquire;
class __declspec(dllexport) BGSProcessContext;
class __declspec(dllexport) AITargetContext;

#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/aiprocess.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgsprocedureacquire.h"
#include "shared/ai/bgsprocedureactivate.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/iaitarget.h"
#include "shared/ai/iprocedure.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/tesforms/character/tesfaction.h"

template BGSProcedureActivateExecState * BSBetaDyncast<BGSProcedureActivateExecState *, IProcedureTreeExecState *>(IProcedureTreeExecState *);
template IAITarget * BGSProcedureBase::GetParam<IAITarget>(BGSProcessContext &, unsigned int) const;
template AutoRegisterCreator<BGSProcedureAcquire, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureAcquire, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BSTArray<TESFaction *, BSTSmallArrayHeapAllocator<1024>>::BSTArray(unsigned int);
template BSTDerivedCreator<BGSProcedureAcquire, IProcedure>::BSTDerivedCreator();
template BSTSmallArray<TESFaction *, 128>::BSTSmallArray(unsigned int);
template AutoRegisterCreator<BGSProcedureAcquire, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureAcquire, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BSTDerivedCreator<BGSProcedureAcquire, IProcedure>::~BSTDerivedCreator();
template IProcedure * BSTDerivedCreator<BGSProcedureAcquire, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedureAcquire, IProcedure>::Destroy(IProcedure const *) const;
template bool BSTArray<TESFaction *, BSTSmallArrayHeapAllocator<1024>>::InitialReserve(unsigned int);
template BSFixedString const & BGSTypedItem<BGSProcedureAcquireExecState, IProcedureTreeExecState>::QType() const;
