// The inline functions and templates of headers that the original's compiler wrote out for BGSInteractionUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) IAnimationEventDataForEachFunctor;
class __declspec(dllexport) IRaceSubGraphDataFunctor;
class __declspec(dllexport) NiTransform;
class __declspec(dllexport) hknpConvexShape;
class __declspec(dllexport) hknpShape;
class __declspec(dllexport) hknpSphereShape;
class __declspec(dllexport) hkcdVertex;
class __declspec(dllexport) NiPoint3;
class __declspec(dllexport) BSFurnitureMarker;
class __declspec(dllexport) TESIdleForm;
class __declspec(dllexport) TESRace;
class __declspec(dllexport) TESFurniture;
class __declspec(dllexport) NiQuaternion;
class __declspec(dllexport) hkSimdFloat32;
class __declspec(dllexport) hkReferencedObject;

#include <new>
#include <xmmintrin.h>
#include "bsanimation/animationclipdatasingleton.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsfurnituremarker.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bspathfinding/bspathingcell.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "havok/common/base/math/types/mx/hkmxmathtypes.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/math/vector/mx/hkmxmaskf.h"
#include "havok/common/base/math/vector/mx/hkmxrealf.h"
#include "havok/common/base/math/vector/mx/hkmxsinglef.h"
#include "havok/common/base/math/vector/mx/hkmxvectorf.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/relarray/hkrelarray.h"
#include "havok/source/common/base/math/vector/mx/hkmxsinglef.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/geometry/internal/types/hkcdvertex.h"
#include "havok/source/physics/physics/collide/shape/convex/hknpconvexshape.h"
#include "havok/source/physics/physics/collide/shape/convex/sphere/hknpsphereshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapetype.h"
#include "shared/animation/animationeventlookupsingleton.h"
#include "shared/animation/animationsystemutils.h"
#include "shared/animation/bgsanimationsubgraphdatasingleton.h"
#include "shared/animation/bgsbehaviorrootdata.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsinteractionutils.h"
#include "shared/misc/bgsinteractionutils.local.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/tesidleform.h"
#include "shared/tesforms/character/tesidlemanager.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/objects/bgsterminal.h"
#include "shared/tesforms/objects/tesfurniture.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template BSScrapArray<BGSKeyword const *>::BSScrapArray(BSTArray<BGSKeyword const *, BSTSmallArrayHeapAllocator<8>> const &);
template BSTArray<BGSKeyword const *, BSScrapArrayAllocator>::BSTArray(BSTArray<BGSKeyword const *, BSTSmallArrayHeapAllocator<8>> const &);
template unsigned int BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::Add<BSFixedString const &, BSFixedString const &, SubgraphIdentifier const &, bool const>(BSFixedString const &, BSFixedString const &, SubgraphIdentifier const &, bool);
template unsigned int BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::Add<BSFixedString const &, BSFixedString const &, SubgraphIdentifier const &, bool>(BSFixedString const &, BSFixedString const &, SubgraphIdentifier const &, bool);
template unsigned int BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::Add<BSFixedString const &, BSFixedString const &, SubgraphIdentifier, bool const>(BSFixedString const &, BSFixedString const &, SubgraphIdentifier, bool);
template unsigned int BSTArray<BSTTuple<IDLE_ANIM_ROOT *, unsigned int>, BSScrapArrayAllocator>::Add<IDLE_ANIM_ROOT *, unsigned int>(IDLE_ANIM_ROOT *, unsigned int);
template unsigned int BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator>::Add<TESObjectREFR const *>(TESObjectREFR const *);
template unsigned int AddUnique<SubgraphIdentifier, BSScrapArrayAllocator>(BSTArray<SubgraphIdentifier, BSScrapArrayAllocator> &, SubgraphIdentifier const &);
template unsigned int AddUnique<BSFixedString, BSTObjectArenaScrapAlloc, 32>(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &, BSFixedString const &);
template void AllocateSufficient<BGSBehaviorRootData, BSScrapArrayAllocator>(BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator> &, unsigned int);
template void AllocateSufficient<CollectQualifyingIdlesHelperData, BSScrapArrayAllocator>(BSTArray<CollectQualifyingIdlesHelperData, BSScrapArrayAllocator> &, unsigned int);
template void AllocateSufficient<InteractionUtils::InteractionCombatData, BSScrapArrayAllocator>(BSTArray<InteractionUtils::InteractionCombatData, BSScrapArrayAllocator> &, unsigned int);
template void AllocateSufficient<InteractionUtils::InteractionData, BSScrapArrayAllocator>(BSTArray<InteractionUtils::InteractionData, BSScrapArrayAllocator> &, unsigned int);
template void BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator>::ConstructItems<IKeywordFormBase const *const &>(unsigned int, unsigned int, IKeywordFormBase const *const &);
template void BSTArray<TESIdleForm const *, BSScrapArrayAllocator>::ConstructItems<TESIdleForm const *const &>(unsigned int, unsigned int, TESIdleForm const *const &);
template void BSTArray<InteractionUtils::EntryPoint, BSScrapArrayAllocator>::ConstructItems<InteractionUtils::EntryPoint const &>(unsigned int, unsigned int, InteractionUtils::EntryPoint const &);
template void BSTArray<SubgraphIdentifier, BSScrapArrayAllocator>::ConstructItems<SubgraphIdentifier const &>(unsigned int, unsigned int, SubgraphIdentifier const &);
template void BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::ConstructItems<BSFixedString const &, BSFixedString const &, SubgraphIdentifier const &, bool const>(unsigned int, unsigned int, BSFixedString const &, BSFixedString const &, SubgraphIdentifier const &, bool);
template void BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::ConstructItems<BSFixedString const &, BSFixedString const &, SubgraphIdentifier const &, bool>(unsigned int, unsigned int, BSFixedString const &, BSFixedString const &, SubgraphIdentifier const &, bool);
template void BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::ConstructItems<BSFixedString const &, BSFixedString const &, SubgraphIdentifier, bool const>(unsigned int, unsigned int, BSFixedString const &, BSFixedString const &, SubgraphIdentifier, bool);
template void BSTArray<BSTTuple<IDLE_ANIM_ROOT *, unsigned int>, BSScrapArrayAllocator>::ConstructItems<IDLE_ANIM_ROOT *, unsigned int>(unsigned int, unsigned int, IDLE_ANIM_ROOT *, unsigned int);
template void BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator>::ConstructItems<TESObjectREFR const *>(unsigned int, unsigned int, TESObjectREFR const *);
template bool BSTArray<TESIdleForm const *, BSScrapArrayAllocator>::CopyTo<TESIdleForm const *, BSScrapArrayAllocator>(BSTArray<TESIdleForm const *, BSScrapArrayAllocator> &) const;
template unsigned int Find<CollectQualifyingSubgraphsHelperData, bool (CollectQualifyingSubgraphsHelperData const &, BSTSmallArray<BGSKeyword const *, 1> const &), BSScrapArrayAllocator, BSTSmallArray<BGSKeyword const *, 1>>(BSTArray<CollectQualifyingSubgraphsHelperData, BSScrapArrayAllocator> const &, BSTSmallArray<BGSKeyword const *, 1> const &, unsigned int, bool (&)(CollectQualifyingSubgraphsHelperData const &, BSTSmallArray<BGSKeyword const *, 1> const &));
template unsigned int Find<SubgraphIdentifier, ArrayEqualFunctor<SubgraphIdentifier, SubgraphIdentifier>, BSScrapArrayAllocator, SubgraphIdentifier>(BSTArray<SubgraphIdentifier, BSScrapArrayAllocator> const &, SubgraphIdentifier const &, unsigned int, ArrayEqualFunctor<SubgraphIdentifier, SubgraphIdentifier> const &);
template unsigned int Find<SubgraphIdentifier, BSScrapArrayAllocator, SubgraphIdentifier>(BSTArray<SubgraphIdentifier, BSScrapArrayAllocator> const &, SubgraphIdentifier const &);
template unsigned int Find<BSFixedString, ArrayEqualFunctor<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, BSFixedString, 32>(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> const &, BSFixedString const &, ArrayEqualFunctor<BSFixedString, BSFixedString> const &);
template unsigned int Find<BSFixedString, BSTObjectArenaScrapAlloc, BSFixedString, 32>(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> const &, BSFixedString const &);
template void TESFurniture::ForEachEnabledMarker<CollectMarkerDataFunctor>(CollectMarkerDataFunctor &);
template BGSTerminal * GetFormAsTypeChecked<BGSTerminal>(TESForm *);
template TESFurniture * GetFormAsTypeChecked<TESFurniture>(TESForm *);
template struct Emit<void (*)(const hkSimdFloat32 *, const hkVector4f *, hkVector4fComparison *), &hkMxRealf_Implementation::compareLessThanHR<1>>;
template void hkMxRealf_Implementation::compareLessThanHR<2>(hkSimdFloat32 const *, hkVector4f const *, hkVector4fComparison *);
template void hkMxRealf_Implementation::compareLessThanHR<3>(hkSimdFloat32 const *, hkVector4f const *, hkVector4fComparison *);
template void hkMxRealf_Implementation::compareLessThanHR<4>(hkSimdFloat32 const *, hkVector4f const *, hkVector4fComparison *);
template hkVector4f const & hkVector4f::getConstant<29>();
template hkVector4f const & hkVector4f::getConstant<30>();
template hkVector4f const & hkVector4f::getConstant<31>();
template hkSimdFloat32 const hkMxRealf<4>::getReal<1>() const;
template hkSimdFloat32 const hkMxRealf<4>::getReal<2>() const;
template hkSimdFloat32 const hkMxRealf<4>::getReal<3>() const;
template hkSimdFloat32 const hkMxRealf<4>::getReal<0>() const;
template hkVector4f const & hkMxVectorf<4>::getVector<1>() const;
template hkVector4f const & hkMxVectorf<4>::getVector<2>() const;
template hkVector4f const & hkMxVectorf<4>::getVector<3>() const;
template hkVector4f const & hkMxVectorf<4>::getVector<0>() const;
template struct Emit<void (*)(hkVector4f *__restrict, hkVector4f const *__restrict), &hkMxVectorf_Implementation::moveH<1>>;
template void hkMxVectorf_Implementation::moveH<2>(hkVector4f *__restrict, hkVector4f const *__restrict);
template void hkMxVectorf_Implementation::moveH<3>(hkVector4f *__restrict, hkVector4f const *__restrict);
template void hkMxVectorf_Implementation::moveH<4>(hkVector4f *__restrict, hkVector4f const *__restrict);
template struct Emit<void (*)(hkVector4f *, const hkVector4fComparison *, const hkVector4f *, const hkVector4f *), &hkMxVectorf_Implementation::selectH<1>>;
template void hkMxVectorf_Implementation::selectH<2>(hkVector4f *, hkVector4fComparison const *, hkVector4f const *, hkVector4f const *);
template void hkMxVectorf_Implementation::selectH<3>(hkVector4f *, hkVector4fComparison const *, hkVector4f const *, hkVector4f const *);
template void hkMxVectorf_Implementation::selectH<4>(hkVector4f *, hkVector4fComparison const *, hkVector4f const *, hkVector4f const *);
template struct Emit<void (*)(hkSimdFloat32 *, const hkVector4fComparison *, const hkSimdFloat32 *, const hkSimdFloat32 *), &hkMxRealf_Implementation::selectRH<1>>;
template void hkMxRealf_Implementation::selectRH<2>(hkSimdFloat32 *, hkVector4fComparison const *, hkSimdFloat32 const *, hkSimdFloat32 const *);
template void hkMxRealf_Implementation::selectRH<3>(hkSimdFloat32 *, hkVector4fComparison const *, hkSimdFloat32 const *, hkSimdFloat32 const *);
template void hkMxRealf_Implementation::selectRH<4>(hkSimdFloat32 *, hkVector4fComparison const *, hkSimdFloat32 const *, hkSimdFloat32 const *);
template struct Emit<void (*)(hkVector4f *, const hkSimdFloat32 *), &hkMxVectorf_Implementation::setBCH<1>>;
template void hkMxVectorf_Implementation::setBCH<2>(hkVector4f *, hkSimdFloat32 const *);
template void hkMxVectorf_Implementation::setBCH<3>(hkVector4f *, hkSimdFloat32 const *);
template void hkMxVectorf_Implementation::setBCH<4>(hkVector4f *, hkSimdFloat32 const *);
template void hkMxRealf<4>::setDot<3>(hkMxSinglef<4> const &, hkMxVectorf<4> const &);
template BSScrapArray<TESIdleForm const *>::BSScrapArray(unsigned int);
template BSScrapArray<BSTTuple<IDLE_ANIM_ROOT *, unsigned int>>::BSScrapArray(unsigned int);
template BSScrapArray<BGSBehaviorRootData>::BSScrapArray(unsigned int);
template BSScrapArray<CollectQualifyingIdlesHelperData>::BSScrapArray(unsigned int);
template BSScrapArray<CollectQualifyingSubgraphsHelperData>::BSScrapArray();
template BSScrapArray<InteractionUtils::EntryPoint>::BSScrapArray();
template BSScrapArray<InteractionUtils::InteractionData>::BSScrapArray(unsigned int);
template BSScrapArray<InteractionUtils::MarkerData>::BSScrapArray();
template BSScrapArray<AnimationSystemUtils::UtilsClipData>::BSScrapArray();
template BSTArray<TESIdleForm const *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSTTuple<IDLE_ANIM_ROOT *, unsigned int>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<CollectQualifyingIdlesHelperData, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<CollectQualifyingSubgraphsHelperData, BSScrapArrayAllocator>::BSTArray();
template BSTArray<InteractionUtils::EntryPoint, BSScrapArrayAllocator>::BSTArray();
template BSTArray<InteractionUtils::InteractionData, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<InteractionUtils::MarkerData, BSScrapArrayAllocator>::BSTArray();
template BSTArray<AnimationSystemUtils::UtilsClipData, BSScrapArrayAllocator>::BSTArray();
template BSTArrayConstIterator<TESIdleForm const *>::BSTArrayConstIterator(TESIdleForm const *const *);
template BSTArrayConstIterator<BGSBehaviorRootData>::BSTArrayConstIterator(BGSBehaviorRootData const *);
template BSTArrayConstIterator<CollectQualifyingIdlesHelperData>::BSTArrayConstIterator(CollectQualifyingIdlesHelperData const *);
template BSTArrayConstIterator<InteractionUtils::EntryPoint>::BSTArrayConstIterator(InteractionUtils::EntryPoint const *);
template BSTArrayConstIterator<InteractionUtils::MarkerData>::BSTArrayConstIterator(InteractionUtils::MarkerData const *);
template BSTArrayIterator<BGSBehaviorRootData>::BSTArrayIterator(BGSBehaviorRootData *);
template BSTArrayIterator<CollectQualifyingIdlesHelperData>::BSTArrayIterator(CollectQualifyingIdlesHelperData *);
template BSTArrayIterator<InteractionUtils::EntryPoint>::BSTArrayIterator(InteractionUtils::EntryPoint *);
template BSTArrayIterator<InteractionUtils::MarkerData>::BSTArrayIterator(InteractionUtils::MarkerData *);
template BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSPathingCell *);
template BSTTuple<IDLE_ANIM_ROOT *, unsigned int>::BSTTuple(IDLE_ANIM_ROOT *const &, unsigned int const &);
template hkEnum<hknpCollisionDispatchType::Enum, unsigned char>::hkEnum();
template hkFlags<hknpShape::FlagsEnum, unsigned short>::hkFlags(unsigned short);
template hkFlags<hknpShape::FlagsEnum, unsigned short>::hkFlags();
template hkMxRealf<4>::hkMxRealf();
template hkMxRealfStorage<4>::hkMxRealfStorage();
template hkMxSinglef<4>::hkMxSinglef();
template hkMxSinglefStorage<4>::hkMxSinglefStorage();
template hkMxVectorf<4>::hkMxVectorf();
template hkMxVectorfStorage<4>::hkMxVectorfStorage();
template hkRelArray<hkcdVertex>::hkRelArray();
template BSScrapArray<InteractionUtils::EntryPoint>::~BSScrapArray();
template BSScrapArray<AnimationSystemUtils::UtilsClipData>::~BSScrapArray();
template BSTArray<TESIdleForm const *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTTuple<IDLE_ANIM_ROOT *, unsigned int>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<CollectQualifyingIdlesHelperData, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<CollectQualifyingSubgraphsHelperData, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<InteractionUtils::EntryPoint, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<InteractionUtils::InteractionData, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<InteractionUtils::MarkerData, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<AnimationSystemUtils::UtilsClipData, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<TESIdleForm const *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BGSBehaviorRootData>::~BSTArrayConstIterator();
template BSTArrayConstIterator<CollectQualifyingIdlesHelperData>::~BSTArrayConstIterator();
template BSTArrayConstIterator<InteractionUtils::EntryPoint>::~BSTArrayConstIterator();
template BSTArrayConstIterator<InteractionUtils::MarkerData>::~BSTArrayConstIterator();
template BSTArrayIterator<BGSBehaviorRootData>::~BSTArrayIterator();
template BSTArrayIterator<CollectQualifyingIdlesHelperData>::~BSTArrayIterator();
template BSTArrayIterator<InteractionUtils::EntryPoint>::~BSTArrayIterator();
template BSTArrayIterator<InteractionUtils::MarkerData>::~BSTArrayIterator();
template BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template hkRelArray<hkcdVertex>::~hkRelArray();
template void hkEnum<hknpCollisionDispatchType::Enum, unsigned char>::operator=(hknpCollisionDispatchType::Enum);
template bool BSTArrayConstIterator<TESIdleForm const *>::operator!=(BSTArrayConstIterator<TESIdleForm const *> const &) const;
template bool BSTArrayConstIterator<BGSBehaviorRootData>::operator!=(BSTArrayConstIterator<BGSBehaviorRootData> const &) const;
template bool BSTArrayConstIterator<CollectQualifyingIdlesHelperData>::operator!=(BSTArrayConstIterator<CollectQualifyingIdlesHelperData> const &) const;
template bool BSTArrayConstIterator<InteractionUtils::EntryPoint>::operator!=(BSTArrayConstIterator<InteractionUtils::EntryPoint> const &) const;
template bool BSTArrayConstIterator<InteractionUtils::MarkerData>::operator!=(BSTArrayConstIterator<InteractionUtils::MarkerData> const &) const;
template TESIdleForm const *& BSTArray<TESIdleForm const *, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTTuple<IDLE_ANIM_ROOT *, unsigned int> & BSTArray<BSTTuple<IDLE_ANIM_ROOT *, unsigned int>, BSScrapArrayAllocator>::operator[](unsigned int);
template BGSBehaviorRootData & BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::operator[](unsigned int);
template BGSBehaviorRootData const & BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::operator[](unsigned int) const;
template CollectQualifyingIdlesHelperData const & BSTArray<CollectQualifyingIdlesHelperData, BSScrapArrayAllocator>::operator[](unsigned int) const;
template CollectQualifyingSubgraphsHelperData & BSTArray<CollectQualifyingSubgraphsHelperData, BSScrapArrayAllocator>::operator[](unsigned int);
template CollectQualifyingSubgraphsHelperData const & BSTArray<CollectQualifyingSubgraphsHelperData, BSScrapArrayAllocator>::operator[](unsigned int) const;
template InteractionUtils::InteractionData & BSTArray<InteractionUtils::InteractionData, BSScrapArrayAllocator>::operator[](unsigned int);
template InteractionUtils::MarkerData & BSTArray<InteractionUtils::MarkerData, BSScrapArrayAllocator>::operator[](unsigned int);
template SubgraphIdentifier const & BSTArray<SubgraphIdentifier, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSFurnitureMarker & BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>::operator[](unsigned int);
template TESIdleForm const *const & BSTArrayConstIterator<TESIdleForm const *>::operator*() const;
template BGSBehaviorRootData & BSTArrayIterator<BGSBehaviorRootData>::operator*() const;
template CollectQualifyingIdlesHelperData & BSTArrayIterator<CollectQualifyingIdlesHelperData>::operator*() const;
template InteractionUtils::EntryPoint & BSTArrayIterator<InteractionUtils::EntryPoint>::operator*() const;
template InteractionUtils::MarkerData & BSTArrayIterator<InteractionUtils::MarkerData>::operator*() const;
template BSTArrayConstIterator<TESIdleForm const *> & BSTArrayConstIterator<TESIdleForm const *>::operator++();
template BSTArrayIterator<BGSBehaviorRootData> & BSTArrayIterator<BGSBehaviorRootData>::operator++();
template BSTArrayIterator<CollectQualifyingIdlesHelperData> & BSTArrayIterator<CollectQualifyingIdlesHelperData>::operator++();
template BSTArrayIterator<InteractionUtils::EntryPoint> & BSTArrayIterator<InteractionUtils::EntryPoint>::operator++();
template BSTArrayIterator<InteractionUtils::MarkerData> & BSTArrayIterator<InteractionUtils::MarkerData>::operator++();
template bool ArrayEqualFunctor<SubgraphIdentifier, SubgraphIdentifier>::operator()(SubgraphIdentifier const &, SubgraphIdentifier const &) const;
template BSPathingCell * BSTSmartPointerIntrusiveRefCount<BSPathingCell>::Acquire(BSPathingCell *);
template unsigned int BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator>::Add(IKeywordFormBase const *const &);
template unsigned int BSTArray<TESIdleForm const *, BSScrapArrayAllocator>::Add(TESIdleForm const *const &);
template unsigned int BSTArray<InteractionUtils::EntryPoint, BSScrapArrayAllocator>::Add(InteractionUtils::EntryPoint const &);
template unsigned int BSTArray<InteractionUtils::MarkerData, BSScrapArrayAllocator>::Add();
template unsigned int BSTArray<SubgraphIdentifier, BSScrapArrayAllocator>::Add(SubgraphIdentifier const &);
template unsigned int BSTArray<TESIdleForm const *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<IDLE_ANIM_ROOT *, unsigned int>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<CollectQualifyingIdlesHelperData, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<CollectQualifyingSubgraphsHelperData, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<InteractionUtils::EntryPoint, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<InteractionUtils::InteractionCombatData, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<InteractionUtils::InteractionData, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<InteractionUtils::MarkerData, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<SubgraphIdentifier, BSScrapArrayAllocator>::AddUninitialized();
template struct Emit<float (*)(float), &BSCos>;
template void BSTArray<TESIdleForm const *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<IDLE_ANIM_ROOT *, unsigned int>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<CollectQualifyingIdlesHelperData, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<CollectQualifyingSubgraphsHelperData, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<InteractionUtils::EntryPoint, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<InteractionUtils::InteractionData, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<InteractionUtils::MarkerData, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<AnimationSystemUtils::UtilsClipData, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<TESIdleForm const *, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<InteractionUtils::MarkerData, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<TESIdleForm const *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<IDLE_ANIM_ROOT *, unsigned int>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CollectQualifyingIdlesHelperData, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CollectQualifyingSubgraphsHelperData, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<InteractionUtils::EntryPoint, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<InteractionUtils::InteractionData, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<InteractionUtils::MarkerData, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<AnimationSystemUtils::UtilsClipData, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template struct Emit<bool (TESObjectREFR::*)(const BGSKeyword *) const, &TESObjectREFR::HasKeywordDirect>;
template bool BSTArray<TESIdleForm const *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTTuple<IDLE_ANIM_ROOT *, unsigned int>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<CollectQualifyingIdlesHelperData, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<InteractionUtils::InteractionData, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTArray<CollectQualifyingSubgraphsHelperData, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<InteractionUtils::InteractionData, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template unsigned int BSTArray<TESIdleForm const *, BSScrapArrayAllocator>::QAllocSize() const;
template unsigned int BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::QAllocSize() const;
template unsigned int BSTArray<CollectQualifyingIdlesHelperData, BSScrapArrayAllocator>::QAllocSize() const;
template unsigned int BSTArray<InteractionUtils::InteractionCombatData, BSScrapArrayAllocator>::QAllocSize() const;
template unsigned int BSTArray<InteractionUtils::InteractionData, BSScrapArrayAllocator>::QAllocSize() const;
template void BSTSmartPointerIntrusiveRefCount<BSPathingCell>::Release(BSPathingCell *);
template void BSTArray<CollectQualifyingSubgraphsHelperData, BSScrapArrayAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<TESIdleForm const *, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<CollectQualifyingIdlesHelperData, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<InteractionUtils::EntryPoint, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<InteractionUtils::InteractionCombatData, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<InteractionUtils::InteractionData, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<TESIdleForm const *, BSScrapArrayAllocator>::SetSize(unsigned int);
template void hkRelArray<hkcdVertex>::_setOffset(int);
template void hkRelArray<hkcdVertex>::_setSize(int);
template BSTArrayConstIterator<TESIdleForm const *> BSTArray<TESIdleForm const *, BSScrapArrayAllocator>::begin() const;
template BSTArrayIterator<BGSBehaviorRootData> BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<CollectQualifyingIdlesHelperData> BSTArray<CollectQualifyingIdlesHelperData, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<InteractionUtils::EntryPoint> BSTArray<InteractionUtils::EntryPoint, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<InteractionUtils::MarkerData> BSTArray<InteractionUtils::MarkerData, BSScrapArrayAllocator>::begin();
template hkcdVertex * hkRelArray<hkcdVertex>::begin();
template void hkFlags<hknpShape::FlagsEnum, unsigned short>::clear();
template BSTArrayConstIterator<TESIdleForm const *> BSTArray<TESIdleForm const *, BSScrapArrayAllocator>::end() const;
template BSTArrayIterator<BGSBehaviorRootData> BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::end();
template BSTArrayIterator<CollectQualifyingIdlesHelperData> BSTArray<CollectQualifyingIdlesHelperData, BSScrapArrayAllocator>::end();
template BSTArrayIterator<InteractionUtils::EntryPoint> BSTArray<InteractionUtils::EntryPoint, BSScrapArrayAllocator>::end();
template BSTArrayIterator<InteractionUtils::MarkerData> BSTArray<InteractionUtils::MarkerData, BSScrapArrayAllocator>::end();
template void hkMxRealf<4>::less(hkMxVectorf<4> const &, hkMxMaskf<4> &) const;
template void hkMxVectorf<4>::moveLoad(hkVector4f const *__restrict);
template void hkFlags<hknpShape::FlagsEnum, unsigned short>::orWith(unsigned short);
template void hkMxVectorf<4>::setBroadcast(hkMxRealf<4> const &);
template void hkMxRealf<4>::setSelect(hkMxMaskf<4> const &, hkMxRealf<4> const &, hkMxRealf<4> const &);
template void hkMxVectorf<4>::setSelect(hkMxMaskf<4> const &, hkMxVectorf<4> const &, hkMxVectorf<4> const &);
template void hkMxSinglef<4>::setVector(hkVector4f const &);

#ifdef BETAVERSION
template unsigned int AddUnique<TESIdleForm const *, BSScrapArrayAllocator>(BSTArray<TESIdleForm const *, BSScrapArrayAllocator> &, TESIdleForm const *const &);
template unsigned int Find<TESIdleForm const *, ArrayEqualFunctor<TESIdleForm const *, TESIdleForm const *>, BSScrapArrayAllocator, TESIdleForm const *>(BSTArray<TESIdleForm const *, BSScrapArrayAllocator> const &, TESIdleForm const *const &, unsigned int, ArrayEqualFunctor<TESIdleForm const *, TESIdleForm const *> const &);
template unsigned int Find<TESIdleForm const *, BSScrapArrayAllocator, TESIdleForm const *>(BSTArray<TESIdleForm const *, BSScrapArrayAllocator> const &, TESIdleForm const *const &);
template BSTArrayIterator<TESIdleForm const *>::BSTArrayIterator(TESIdleForm const **);
template BSTArrayIterator<TESIdleForm const *>::~BSTArrayIterator();
template TESIdleForm const *const & BSTArray<TESIdleForm const *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template CollectQualifyingIdlesHelperData & BSTArray<CollectQualifyingIdlesHelperData, BSScrapArrayAllocator>::operator[](unsigned int);
template TESIdleForm const *& BSTArrayIterator<TESIdleForm const *>::operator*() const;
template BSTArrayIterator<TESIdleForm const *> & BSTArrayIterator<TESIdleForm const *>::operator++();
template bool ArrayEqualFunctor<TESIdleForm const *, TESIdleForm const *>::operator()(TESIdleForm const *const &, TESIdleForm const *const &) const;
template void BSTArray<InteractionUtils::InteractionData, BSScrapArrayAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<TESIdleForm const *> BSTArray<TESIdleForm const *, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<TESIdleForm const *> BSTArray<TESIdleForm const *, BSScrapArrayAllocator>::end();
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, const AnimationClipDataSingleton::AnimationClipData & a0) { ::new (p) AnimationClipDataSingleton::AnimationClipData(a0); }
void EmitCall2(void *p) { ::new (p) AnimationClipDataSingleton::AnimationClipData(); }
#pragma inline_depth()
