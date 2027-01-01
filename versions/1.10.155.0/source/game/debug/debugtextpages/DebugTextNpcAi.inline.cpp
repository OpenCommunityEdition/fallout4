// The inline functions and templates of headers that the original's compiler wrote out for DebugTextNpcAi.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) BGSProcedureTreeDebugInfoContext;
class __declspec(dllexport) BGSVisitProceduresGetSandboxExecState;
class __declspec(dllexport) PlayerCharacter;
class __declspec(dllexport) ActorPackage;
class __declspec(dllexport) bhkCollisionFilter;
class __declspec(dllexport) PlayerCamera;
class __declspec(dllexport) ProcessLists;
class __declspec(dllexport) ActorKnowledge;
class __declspec(dllexport) ThirdPersonState;
class __declspec(dllexport) ExtraRefrPath;
class __declspec(dllexport) DetectionState;
class __declspec(dllexport) PlayerRegionState;
class __declspec(dllexport) TESAIForm;
class __declspec(dllexport) FirstPersonState;
#endif

#ifdef BETAVERSION
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoreutils.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkcollisionfilter.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/actorpackage.h"
#include "game/ai/actorpackagedata.h"
#include "game/ai/aiprocess.h"
#include "game/ai/camera/firstpersonstate.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/camera/thirdpersonstate.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/custompackages/custompackage.h"
#include "game/ai/detection/actorknowledge.h"
#include "game/ai/detection/detectionlistener.h"
#include "game/ai/detection/detectionstate.h"
#include "game/ai/playercharacter.h"
#include "game/ai/playerregionstate.h"
#include "game/ai/processlists.h"
#include "game/debug/debugtextpages/debugtextnpcai.local.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/camera/tescamerastate.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/extradata/extradatalist.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/tesaiform.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/bgsrefalias.h"
#include "shared/tesforms/character/tesactorbase.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

#ifdef BETAVERSION
template unsigned int AddUnique<TESActorBase *, BSScrapArrayAllocator>(BSTArray<TESActorBase *, BSScrapArrayAllocator> &, TESActorBase *const &);
template CustomActorPackageData * BSBetaDyncast<CustomActorPackageData *, ActorPackageData *>(ActorPackageData *);
template void BSTArray<TESActorBase *, BSScrapArrayAllocator>::ConstructItems<TESActorBase *const &>(unsigned int, unsigned int, TESActorBase *const &);
template unsigned int Find<TESActorBase *, ArrayEqualFunctor<TESActorBase *, TESActorBase *>, BSScrapArrayAllocator, TESActorBase *>(BSTArray<TESActorBase *, BSScrapArrayAllocator> const &, TESActorBase *const &, unsigned int, ArrayEqualFunctor<TESActorBase *, TESActorBase *> const &);
template unsigned int Find<TESActorBase *, BSScrapArrayAllocator, TESActorBase *>(BSTArray<TESActorBase *, BSScrapArrayAllocator> const &, TESActorBase *const &);
template void AIProcess::ForEachActorKnowledge<PrintDetectionInfo>(PrintDetectionInfo &);
template BSScrapArray<TESActorBase *>::BSScrapArray();
template BSTArray<TESActorBase *, BSScrapArrayAllocator>::BSTArray();
template BSTArrayConstIterator<TESActorBase *>::BSTArrayConstIterator(TESActorBase *const *);
template BSTArrayIterator<TESActorBase *>::BSTArrayIterator(TESActorBase **);
template NiPointer<ActorKnowledge>::NiPointer(ActorKnowledge *);
template NiPointer<DetectionState>::NiPointer(NiPointer<DetectionState> const &);
template NiPointer<DetectionState>::NiPointer(DetectionState *);
template BSTArray<TESActorBase *, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<TESActorBase *>::~BSTArrayConstIterator();
template BSTArrayIterator<TESActorBase *>::~BSTArrayIterator();
template NiPointer<ActorKnowledge>::~NiPointer();
template NiPointer<DetectionState>::~NiPointer();
template bool BSTArrayConstIterator<TESActorBase *>::operator!=(BSTArrayConstIterator<TESActorBase *> const &) const;
template TESActorBase *const & BSTArray<TESActorBase *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template struct EmitConversion<NiPointer<ActorKnowledge>, ActorKnowledge *>;
template struct EmitConversion<NiPointer<DetectionState>, DetectionState *>;
template DetectionState * NiPointer<DetectionState>::operator->() const;
template TESActorBase *& BSTArrayIterator<TESActorBase *>::operator*() const;
template BSTArrayIterator<TESActorBase *> & BSTArrayIterator<TESActorBase *>::operator++();
template bool ArrayEqualFunctor<TESActorBase *, TESActorBase *>::operator()(TESActorBase *const &, TESActorBase *const &) const;
template ActorKnowledge * NiPointer<ActorKnowledge>::Acquire(ActorKnowledge *);
template DetectionState * NiPointer<DetectionState>::Acquire(DetectionState *);
template unsigned int BSTArray<TESActorBase *, BSScrapArrayAllocator>::Add(TESActorBase *const &);
template unsigned int BSTArray<TESActorBase *, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<TESActorBase *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<TESActorBase *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount> const & BSTArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>>::GetAt(unsigned int) const;
template struct Emit<BSTSmallArray<BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>, 13> * (PlayerCamera::*)(), &PlayerCamera::GetCameraReturnArray>;
template struct Emit<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > (PlayerCamera::*)() const, &PlayerCamera::QHiddenActor>;
template struct Emit<const BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> * (ProcessLists::*)() const, &ProcessLists::QLowProcessArray>;
template struct Emit<const BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> * (ProcessLists::*)() const, &ProcessLists::QMiddleHighProcessArray>;
template struct Emit<const BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> * (ProcessLists::*)() const, &ProcessLists::QMiddleLowProcessArray>;
template void NiPointer<ActorKnowledge>::Release(ActorKnowledge *);
template void NiPointer<DetectionState>::Release(DetectionState *);
template BSTArrayIterator<TESActorBase *> BSTArray<TESActorBase *, BSScrapArrayAllocator>::begin();
template BSTArrayConstIterator<BSTTuple<BGSKeyword *, unsigned int>> BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<TESActorBase *> BSTArray<TESActorBase *, BSScrapArrayAllocator>::end();
template BSTArrayConstIterator<BSTTuple<BGSKeyword *, unsigned int>> BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSTArrayHeapAllocator>::end() const;
#endif
