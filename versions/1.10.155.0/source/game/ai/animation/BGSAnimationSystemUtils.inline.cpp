// The inline functions and templates of headers that the original's compiler wrote out for BGSAnimationSystemUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) BSAnimationGraphEvent;
class __declspec(dllexport) BSAlignBoneModifierInterface;
class __declspec(dllexport) BSDirectAtModifierInterface;
class __declspec(dllexport) BSLookAtModifierInterface;
class __declspec(dllexport) BSPassByTargetTriggerModifierInterface;
class __declspec(dllexport) BSRagdollContactListenerModifierInterface;
class __declspec(dllexport) Actor;
struct __declspec(dllexport) RequestIdleFunctor;
class __declspec(dllexport) BShkbAnimationGraph;
class __declspec(dllexport) BSIAlignBoneModifierSingleton;
class __declspec(dllexport) BSIDirectAtModifierSingleton;
class __declspec(dllexport) BSILookAtModifierSingleton;
class __declspec(dllexport) BSIPassByTargetTriggerModifierSingleton;
class __declspec(dllexport) BSIRagdollContactListenerModifierSingleton;
class __declspec(dllexport) BSIRagdollDriverSingleton;
class __declspec(dllexport) IAnimationClipLoaderSingleton;
class __declspec(dllexport) hkbContext;
class __declspec(dllexport) hkbnpRagdollInterface;
class __declspec(dllexport) hkbCharacter;
class __declspec(dllexport) hkbGeneratorOutput;
class __declspec(dllexport) hkQsTransformf;
class __declspec(dllexport) hkQuaternionf;
class __declspec(dllexport) hkVector4f;

#include <xmmintrin.h>
#include "bsanimation/animationfilemanagersingleton.h"
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bsanimationgraphevent.h"
#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bshkbanimationgraph.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bsragdollutils.h"
#include "bsanimation/bsresponse.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsanimation/bstobjectdictionary.h"
#include "bsanimation/ihandlerfunctor.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bscrc32.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/animation/actoreventsystem.h"
#include "game/ai/animation/animationgraph.h"
#include "game/ai/animation/bgsanimationsystemutils.h"
#include "game/ai/animation/bgsanimationsystemutils.local.h"
#include "game/ai/animation/bsalignbonemodifierinterface.h"
#include "game/ai/animation/bsdirectatmodifierinterface.h"
#include "game/ai/animation/bslookatmodifierinterface.h"
#include "game/ai/animation/bspassbytargettriggermodifierinterface.h"
#include "game/ai/animation/bsragdollcontactlistenermodifierinterface.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/animation/physicsbridge/ragdoll/hknpragdoll.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/driver/ragdoll/hkbragdolldriver.h"
#include "havok/source/behavior/behavior/generator/clip/ianimationcliploadersingleton.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/custom/modifier/bsalignbone/bsialignbonemodifiersingleton.h"
#include "havok/source/behavior/custom/modifier/bsdirectat/bsidirectatmodifiersingleton.h"
#include "havok/source/behavior/custom/modifier/bslookat/bsilookatmodifiersingleton.h"
#include "havok/source/behavior/custom/modifier/bspassbytargettrigger/bsipassbytargettriggermodifiersingleton.h"
#include "havok/source/behavior/custom/modifier/bsragdollcontactlistener/bsiragdollcontactlistenermodifiersingleton.h"
#include "havok/source/behavior/physicsbridge/ragdoll/hkbnpragdollinterface.h"
#include "havok/source/behavior/utilities/physics/interface/hkbragdollinterface.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "shared/animation/animationsystemutils_visitor.h"
#include "shared/animation/bgsbehaviorrootdata.h"
#include "shared/misc/lipsynchanimdb.h"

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

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template void BSSwap<SubgraphHandle>(SubgraphHandle &, SubgraphHandle &);
template unsigned int BSCRC32::CRC<short>(short const &, unsigned int);
template unsigned int BSCRC32::CRC<short>(short const &, unsigned int, BSIntToType<2>);
template void BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::CopyTo<BSTObjectArenaHeapAlloc, 32>(BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32> &) const;
template bool BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::CopyTo<BSFixedString, BSTObjectArenaScrapAlloc, 32>(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &) const;
template void BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::VisithkbGraphFunctor<SubBehaviorReleaseFunctor>>(AnimationSystemUtils::VisithkbGraphFunctor<SubBehaviorReleaseFunctor> &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<short, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<short>(BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, short const &, short &) const;
template BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier> && std::move<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier> &>(BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier> &);
template BSTTuple<BSFixedString, bool> && std::move<BSTTuple<BSFixedString, bool> &>(BSTTuple<BSFixedString, bool> &);
template SubgraphHandle && std::move<SubgraphHandle &>(SubgraphHandle &);
template BSTDefaultScatterTable<BSFixedString, BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>>::BSTDefaultScatterTable();
template BSTHashMap<BSFixedString, BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<BSFixedString, BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>>>>::BSTHashMapBase();
template BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTScatterTable<BSFixedString, BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTSingletonSDM<BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString, ::ResponseDefinitionMissPolicy, ::PreloadResponsesInitializationPolicy>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSRagdollDriverInterface, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString, ::ResponseDefinitionMissPolicy, ::PreloadResponsesInitializationPolicy>, BSTSingletonSDMOpStaticBuffer<BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString, ::ResponseDefinitionMissPolicy, ::PreloadResponsesInitializationPolicy>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSRagdollDriverInterface, BSTSingletonSDMOpStaticBuffer<BSRagdollDriverInterface>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString, ::ResponseDefinitionMissPolicy, ::PreloadResponsesInitializationPolicy>>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString, ::HandlerCreationMissPolicy, ::NoInitializationPolicy>>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSRagdollDriverInterface>::BSTSingletonSDMOpStaticBuffer();
template BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>::BSTTuple(BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier> &&);
template BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>::BSTTuple(BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier> const &);
template BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>::BSTTuple(BSTTuple<BSFixedString, bool> const &, SubgraphIdentifier const &);
template BSTTuple<BSFixedString, bool>::BSTTuple(BSTTuple<BSFixedString, bool> &&);
template BSTTuple<BSFixedString, bool>::BSTTuple(BSTTuple<BSFixedString, bool> const &);
template BSTTuple<BSFixedString, bool>::BSTTuple(BSFixedString const &, bool const &);
template HandlerCreationMissPolicy<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString>::HandlerCreationMissPolicy();
template PreloadResponsesInitializationPolicy<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString>::PreloadResponsesInitializationPolicy();
template ResponseDefinitionMissPolicy<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString>::ResponseDefinitionMissPolicy();
template AnimationSystemUtils::VisithkbGraphFunctor<SubgraphDataLoadingFunctor<BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>>>::VisithkbGraphFunctor(SubgraphDataLoadingFunctor<BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>> &);
template AnimationSystemUtils::VisithkbGraphFunctor<SubgraphDataLoadingFunctor<BSTSmallArray<SubgraphHandle, 2>>>::VisithkbGraphFunctor(SubgraphDataLoadingFunctor<BSTSmallArray<SubgraphHandle, 2>> &);
template AnimationSystemUtils::VisithkbGraphFunctor<SubBehaviorLoadingFunctor>::VisithkbGraphFunctor(SubBehaviorLoadingFunctor &);
template AnimationSystemUtils::VisithkbGraphFunctor<SubBehaviorReleaseFunctor>::VisithkbGraphFunctor(SubBehaviorReleaseFunctor &);
template BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier> *, BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32>::Page::Page(BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32>::Page **&);
template BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTDefaultScatterTable<BSFixedString, BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>>::~BSTDefaultScatterTable();
template BSTHashMap<BSFixedString, BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<BSFixedString, BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>>>>::~BSTHashMapBase();
template BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTScatterTable<BSFixedString, BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTSingletonSDM<BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString, ::ResponseDefinitionMissPolicy, ::PreloadResponsesInitializationPolicy>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString, ::HandlerCreationMissPolicy, ::NoInitializationPolicy>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSRagdollDriverInterface, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString, ::ResponseDefinitionMissPolicy, ::PreloadResponsesInitializationPolicy>, BSTSingletonSDMOpStaticBuffer<BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString, ::ResponseDefinitionMissPolicy, ::PreloadResponsesInitializationPolicy>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString, ::HandlerCreationMissPolicy, ::NoInitializationPolicy>, BSTSingletonSDMOpStaticBuffer<BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString, ::HandlerCreationMissPolicy, ::NoInitializationPolicy>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSRagdollDriverInterface, BSTSingletonSDMOpStaticBuffer<BSRagdollDriverInterface>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString, ::ResponseDefinitionMissPolicy, ::PreloadResponsesInitializationPolicy>>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString, ::HandlerCreationMissPolicy, ::NoInitializationPolicy>>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSRagdollDriverInterface>::~BSTSingletonSDMOpStaticBuffer();
template HandlerCreationMissPolicy<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString>::~HandlerCreationMissPolicy();
template PreloadResponsesInitializationPolicy<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString>::~PreloadResponsesInitializationPolicy();
template ResponseDefinitionMissPolicy<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString>::~ResponseDefinitionMissPolicy();
template bool BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template BSFixedString & BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::operator[](unsigned int);
template hkRefPtr<hkReferencedObject const> const & hkArrayBase<hkRefPtr<hkReferencedObject const>>::operator[](int) const;
template struct EmitConversion<hkRefPtr<hkReferencedObject const>, hkReferencedObject const *>;
template struct EmitConversion<hkRefPtr<hkbRagdollInterface>, hkbRagdollInterface *>;
template struct EmitConversion<hkRefPtr<hknpRagdoll>, hknpRagdoll *>;
template hkReferencedObject const * hkRefPtr<hkReferencedObject const>::operator->() const;
template BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier> & BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template BSContainer::ForEachResult AnimationSystemUtils::VisithkbGraphFunctor<SubgraphDataLoadingFunctor<BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>>>::operator()(BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template BSContainer::ForEachResult AnimationSystemUtils::VisithkbGraphFunctor<SubgraphDataLoadingFunctor<BSTSmallArray<SubgraphHandle, 2>>>::operator()(BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template BSContainer::ForEachResult AnimationSystemUtils::VisithkbGraphFunctor<SubBehaviorLoadingFunctor>::operator()(BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template BSContainer::ForEachResult AnimationSystemUtils::VisithkbGraphFunctor<SubBehaviorReleaseFunctor>::operator()(BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount> &);
template BSStaticStringT<260> & BSStaticStringT<260>::operator+=(BSStaticStringT<260> const &);
template unsigned int BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32>::Add(BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier> const &);
template unsigned int BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Add(BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier> &&);
template unsigned int BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Add(SubgraphHandle const &);
template BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::ConstructDefaultItems(unsigned int, unsigned int);
template BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString, ::ResponseDefinitionMissPolicy, ::PreloadResponsesInitializationPolicy> * BSTSingletonSDMOpStaticBuffer<BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString, ::ResponseDefinitionMissPolicy, ::PreloadResponsesInitializationPolicy>>::Create();
template AnimationFileManagerSingleton * BSTSingletonSDMOpStaticBuffer<AnimationFileManagerSingleton>::Create();
template AnimationGraph * BSTSingletonSDMOpStaticBuffer<AnimationGraph>::Create();
template BSAlignBoneModifierInterface * BSTSingletonSDMOpStaticBuffer<BSAlignBoneModifierInterface>::Create();
template BSDirectAtModifierInterface * BSTSingletonSDMOpStaticBuffer<BSDirectAtModifierInterface>::Create();
template BSLookAtModifierInterface * BSTSingletonSDMOpStaticBuffer<BSLookAtModifierInterface>::Create();
template BSPassByTargetTriggerModifierInterface * BSTSingletonSDMOpStaticBuffer<BSPassByTargetTriggerModifierInterface>::Create();
template BSRagdollContactListenerModifierInterface * BSTSingletonSDMOpStaticBuffer<BSRagdollContactListenerModifierInterface>::Create();
template void BSTSingletonSDMOpStaticBuffer<BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString, ::ResponseDefinitionMissPolicy, ::PreloadResponsesInitializationPolicy>>::Destroy(BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString, ::ResponseDefinitionMissPolicy, ::PreloadResponsesInitializationPolicy> *);
template void BSTSingletonSDMOpStaticBuffer<BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString, ::HandlerCreationMissPolicy, ::NoInitializationPolicy>>::Destroy(BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString, ::HandlerCreationMissPolicy, ::NoInitializationPolicy> *);
template void BSTSingletonSDMOpStaticBuffer<AnimationGraph>::Destroy(AnimationGraph *);
template void BSTSingletonSDMOpStaticBuffer<BSAlignBoneModifierInterface>::Destroy(BSAlignBoneModifierInterface *);
template void BSTSingletonSDMOpStaticBuffer<BSDirectAtModifierInterface>::Destroy(BSDirectAtModifierInterface *);
template void BSTSingletonSDMOpStaticBuffer<BSLookAtModifierInterface>::Destroy(BSLookAtModifierInterface *);
template void BSTSingletonSDMOpStaticBuffer<BSPassByTargetTriggerModifierInterface>::Destroy(BSPassByTargetTriggerModifierInterface *);
template void BSTSingletonSDMOpStaticBuffer<BSRagdollDriverInterface>::Destroy(BSRagdollDriverInterface *);
template BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::End() const;
template bool BSTHashMapBase<BSTHashMapTraits<short, short, BSTDefaultScatterTable<short, short>>>::GetAt(short const &, short &) const;
template BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<short, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, short const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<short, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(short const &, short &) const;
template unsigned int BSTScatterTableDefaultHashPolicy<short>::Hash(short const &) const;
template BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<short, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<short, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTSingletonSDM<BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString, ::ResponseDefinitionMissPolicy, ::PreloadResponsesInitializationPolicy>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<AnimationFileManagerSingleton, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<AnimationGraph, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BSAlignBoneModifierInterface, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BSDirectAtModifierInterface, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BSLookAtModifierInterface, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BSPassByTargetTriggerModifierInterface, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BSRagdollContactListenerModifierInterface, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString, ::ResponseDefinitionMissPolicy, ::PreloadResponsesInitializationPolicy>, BSTSingletonSDMOpStaticBuffer<BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString, ::ResponseDefinitionMissPolicy, ::PreloadResponsesInitializationPolicy>>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<AnimationFileManagerSingleton, BSTSingletonSDMOpStaticBuffer<AnimationFileManagerSingleton>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<AnimationGraph, BSTSingletonSDMOpStaticBuffer<AnimationGraph>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSAlignBoneModifierInterface, BSTSingletonSDMOpStaticBuffer<BSAlignBoneModifierInterface>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSDirectAtModifierInterface, BSTSingletonSDMOpStaticBuffer<BSDirectAtModifierInterface>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSLookAtModifierInterface, BSTSingletonSDMOpStaticBuffer<BSLookAtModifierInterface>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSPassByTargetTriggerModifierInterface, BSTSingletonSDMOpStaticBuffer<BSPassByTargetTriggerModifierInterface>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSRagdollContactListenerModifierInterface, BSTSingletonSDMOpStaticBuffer<BSRagdollContactListenerModifierInterface>>>::InitSDM();
template void BSTSingletonSDM<BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString, ::ResponseDefinitionMissPolicy, ::PreloadResponsesInitializationPolicy>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString, ::HandlerCreationMissPolicy, ::NoInitializationPolicy>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<AnimationGraph, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSAlignBoneModifierInterface, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSDirectAtModifierInterface, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSLookAtModifierInterface, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSPassByTargetTriggerModifierInterface, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSRagdollDriverInterface, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString, ::ResponseDefinitionMissPolicy, ::PreloadResponsesInitializationPolicy>, BSTSingletonSDMOpStaticBuffer<BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString, ::ResponseDefinitionMissPolicy, ::PreloadResponsesInitializationPolicy>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString, ::HandlerCreationMissPolicy, ::NoInitializationPolicy>, BSTSingletonSDMOpStaticBuffer<BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString, ::HandlerCreationMissPolicy, ::NoInitializationPolicy>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<AnimationGraph, BSTSingletonSDMOpStaticBuffer<AnimationGraph>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSAlignBoneModifierInterface, BSTSingletonSDMOpStaticBuffer<BSAlignBoneModifierInterface>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSDirectAtModifierInterface, BSTSingletonSDMOpStaticBuffer<BSDirectAtModifierInterface>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSLookAtModifierInterface, BSTSingletonSDMOpStaticBuffer<BSLookAtModifierInterface>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSPassByTargetTriggerModifierInterface, BSTSingletonSDMOpStaticBuffer<BSPassByTargetTriggerModifierInterface>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSRagdollDriverInterface, BSTSingletonSDMOpStaticBuffer<BSRagdollDriverInterface>>>::KillSDM();
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedString const &, BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount> const &);
template char const * BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32>::PageEnd(BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32>::Page const *);
template char const * BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier> const * BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32>::PageEndT(BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32>::Page const *);
template BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier> const * BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BGSBehaviorRootData const * BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>::Page const *);
template void * BSTSingletonSDMOpStaticBuffer<BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString, ::ResponseDefinitionMissPolicy, ::PreloadResponsesInitializationPolicy>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString, ::HandlerCreationMissPolicy, ::NoInitializationPolicy>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<AnimationFileManagerSingleton>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<AnimationGraph>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSAlignBoneModifierInterface>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSDirectAtModifierInterface>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSLookAtModifierInterface>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSPassByTargetTriggerModifierInterface>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSRagdollContactListenerModifierInterface>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSRagdollDriverInterface>::QBuffer();
template bool BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template BSAlignBoneModifierInterface & BSTSingletonSDM<BSAlignBoneModifierInterface, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSDirectAtModifierInterface & BSTSingletonSDM<BSDirectAtModifierInterface, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSLookAtModifierInterface & BSTSingletonSDM<BSLookAtModifierInterface, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSPassByTargetTriggerModifierInterface & BSTSingletonSDM<BSPassByTargetTriggerModifierInterface, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSRagdollDriverInterface & BSTSingletonSDM<BSRagdollDriverInterface, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSAlignBoneModifierInterface & BSTSingletonSDMBase<BSTSDMTraits<BSAlignBoneModifierInterface, BSTSingletonSDMOpStaticBuffer<BSAlignBoneModifierInterface>>>::QInstance();
template BSDirectAtModifierInterface & BSTSingletonSDMBase<BSTSDMTraits<BSDirectAtModifierInterface, BSTSingletonSDMOpStaticBuffer<BSDirectAtModifierInterface>>>::QInstance();
template BSLookAtModifierInterface & BSTSingletonSDMBase<BSTSDMTraits<BSLookAtModifierInterface, BSTSingletonSDMOpStaticBuffer<BSLookAtModifierInterface>>>::QInstance();
template BSPassByTargetTriggerModifierInterface & BSTSingletonSDMBase<BSTSDMTraits<BSPassByTargetTriggerModifierInterface, BSTSingletonSDMOpStaticBuffer<BSPassByTargetTriggerModifierInterface>>>::QInstance();
template BSRagdollDriverInterface & BSTSingletonSDMBase<BSTSDMTraits<BSRagdollDriverInterface, BSTSingletonSDMOpStaticBuffer<BSRagdollDriverInterface>>>::QInstance();
template BSDirectAtModifierInterface *& BSTSingletonSDMBase<BSTSDMTraits<BSDirectAtModifierInterface, BSTSingletonSDMOpStaticBuffer<BSDirectAtModifierInterface>>>::QInstancePtr();
template BSPassByTargetTriggerModifierInterface *& BSTSingletonSDMBase<BSTSDMTraits<BSPassByTargetTriggerModifierInterface, BSTSingletonSDMOpStaticBuffer<BSPassByTargetTriggerModifierInterface>>>::QInstancePtr();
template BSRagdollDriverInterface *& BSTSingletonSDMBase<BSTSDMTraits<BSRagdollDriverInterface, BSTSingletonSDMOpStaticBuffer<BSRagdollDriverInterface>>>::QInstancePtr();
template short const & BSTScatterTableDefaultKVStorage<short, short>::QKey() const;
template short const & BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template struct Emit<const BSTHashMap<short, short, BSTDefaultScatterTable> & (hkbnpRagdollSkeletonRemapData::*)() const, &hkbnpRagdollSkeletonRemapData::QMap>;
template unsigned int BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32>::QSize() const;
template unsigned int BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template short const & BSTScatterTableDefaultKVStorage<short, short>::QValue() const;
template short const & BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16>>::RemoveLast();
template void * BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32>::Reserve();
template void * BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Reserve();
template bool BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::SetSize(unsigned int);
template BSTArrayIterator<BSFixedString> BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::begin();
template BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTArrayIterator<BSFixedString> BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::end();
template BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::end() const;
template int hkArrayBase<hkRefPtr<hkReferencedObject const>>::getSize() const;
template hkReferencedObject const * hkRefPtr<hkReferencedObject const>::val() const;
template hkbRagdollInterface * hkRefPtr<hkbRagdollInterface>::val() const;
template hknpRagdoll * hkRefPtr<hknpRagdoll>::val() const;

#ifdef BETAVERSION
template BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template void BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString, ::HandlerCreationMissPolicy, ::NoInitializationPolicy> * BSTSingletonSDMOpStaticBuffer<BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString, ::HandlerCreationMissPolicy, ::NoInitializationPolicy>>::Create();
template BSRagdollDriverInterface * BSTSingletonSDMOpStaticBuffer<BSRagdollDriverInterface>::Create();
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, ::DoNothingUnhandledPolicy>, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *);
template void BSTSingletonSDM<BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString, ::HandlerCreationMissPolicy, ::NoInitializationPolicy>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BSRagdollDriverInterface, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString, ::HandlerCreationMissPolicy, ::NoInitializationPolicy>, BSTSingletonSDMOpStaticBuffer<BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString, ::HandlerCreationMissPolicy, ::NoInitializationPolicy>>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSRagdollDriverInterface, BSTSingletonSDMOpStaticBuffer<BSRagdollDriverInterface>>>::InitSDM();
#endif
