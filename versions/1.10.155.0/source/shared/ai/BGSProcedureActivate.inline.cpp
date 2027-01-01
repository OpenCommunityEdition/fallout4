// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureActivate.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSDeferredPathHelper;
class __declspec(dllexport) BGSProcedureActivate;
class __declspec(dllexport) BSPathingSolution;
class __declspec(dllexport) TESPackage;
class __declspec(dllexport) ActorPackage;
class __declspec(dllexport) ActorState;
class __declspec(dllexport) IMovementQueryPathingState;
class __declspec(dllexport) CustomActorPackageData;
class __declspec(dllexport) BSPathingRequest;
class __declspec(dllexport) BSPathingActorAttributes;
class __declspec(dllexport) BSPathingGoal;

#include <new>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/bspathingactorattributes.h"
#include "bspathfinding/bspathinggoal.h"
#include "bspathfinding/bspathingnode.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/imovementquerypathingstate.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/actor.h"
#include "game/ai/actorpackage.h"
#include "game/ai/actorstate.h"
#include "game/ai/aiprocess.h"
#include "game/ai/custompackages/custompackage.h"
#include "shared/ai/bgsdeferredpathhelper.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgsprocedureactivate.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/iaiworldlocation.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/iprocedure.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/ai/package.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template AutoRegisterCreator<BGSProcedureActivate, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureActivate, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BGSProcedureTyped<BGSProcedureBase, kProcedureActivateParamTypes>::BGSProcedureTyped();
template BSTDerivedCreator<BGSProcedureActivate, IProcedure>::BSTDerivedCreator();
template AutoRegisterCreator<BGSProcedureActivate, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureActivate, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BGSProcedureTyped<BGSProcedureBase, kProcedureActivateParamTypes>::~BGSProcedureTyped();
template BSTDerivedCreator<BGSProcedureActivate, IProcedure>::~BSTDerivedCreator();
template BSTEventSink<AttachReference::Event>::~BSTEventSink();
template BSTEventSink<TESFurnitureEvent>::~BSTEventSink();
template BSPathingNode const & BSTArray<BSPathingNode, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template IProcedure * BSTDerivedCreator<BGSProcedureActivate, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedureActivate, IProcedure>::Destroy(IProcedure const *) const;
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureActivateParamTypes>::GetParamRequired(unsigned int) const;
template char const * BGSProcedureTyped<BGSProcedureBase, kProcedureActivateParamTypes>::QExpectedParamName(unsigned int) const;
template IPackageDataTypeCheck const & BGSProcedureTyped<BGSProcedureBase, kProcedureActivateParamTypes>::QExpectedParamType(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureActivateParamTypes>::QExpectedParamTypeName(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureActivateParamTypes>::QType() const;
template BSFixedString const & BGSTypedItem<BGSProcedureActivateExecState, IProcedureTreeExecState>::QType() const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureActivateParamTypes>::QTypeS();
template struct Emit<bool (*)(const IAIWorldLocation *), &QValidLocation>;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > a0, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > a1, BGSProcedureActivateExecState::ActivationCompletionInfo::TYPE a2) { ::new (p) BGSProcedureActivateExecState::ActivationCompletionInfo(a0, a1, a2); }
void EmitCall2(void *p) { ::new (p) BGSProcedureActivateExecState::ActivationCompletionInfo(); }
#pragma inline_depth()
