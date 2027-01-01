// The inline functions and templates of headers that the original's compiler wrote out for BSDismember.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSShaderMaterialExtraData;
class __declspec(dllexport) hkQuaternionf;
class __declspec(dllexport) BSDismembermentExtraData;
struct __declspec(dllexport) hknpCollisionFlags;
class __declspec(dllexport) VATSCommand;
class __declspec(dllexport) BSDismembermentLimbExtraData;
class __declspec(dllexport) Actor;
class __declspec(dllexport) BGSCameraShot;
class __declspec(dllexport) VATS;
class __declspec(dllexport) BSGeometry;
class __declspec(dllexport) AIProcess;
class __declspec(dllexport) NiMatrix3;
class __declspec(dllexport) NiTransform;
class __declspec(dllexport) BSTAlignedHeapArrayAllocatorBase;
class __declspec(dllexport) BSTempEffectGeometryDecal;
namespace BSDismember { class __declspec(dllexport) BSShaderDismembermentExtraData; }
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) CFilter;
#ifdef BETAVERSION
class __declspec(dllexport) BSPrecisionTimer;
#endif

#include <xmmintrin.h>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bscore/bstbtree.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstlocklessqueue.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstpoint3.h"
#include "bscore/bstpointbase.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscrapset.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkcollisionfilter.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bssubindextrishape.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsshaderdismembermentdata.h"
#include "bsshader/bsshadermaterial.h"
#include "bsshader/bsshadertextureset.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/hitdata.h"
#include "game/ai/combat/vats.h"
#include "game/ai/processlists.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bsgeometrysegmentdata.h"
#include "gamebryo/corelibs/nimain/bsskininstance.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/physics/physics/collide/hknpcollisionflags.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/havok/havokstream.h"
#include "shared/misc/handletypes.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tempeffects/bsdismember.h"
#include "shared/tempeffects/bsdismember.local.h"
#include "shared/tempeffects/bstempeffectgeometrydecal.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"
#include "shared/tesforms/gameplay/bgscamerashot.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "bscore/bsprecisiontimer.h"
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

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template NiPoint3::operator BSTPoint3<float, BSTPointDefaultOps<float>>();
template unsigned int BSTArray<NiPointer<BSSubIndexTriShape>, BSTArrayHeapAllocator>::Add<BSSubIndexTriShape *>(BSSubIndexTriShape *);
template unsigned int BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaHeapAlloc, 16>::Add<NiAVObject *>(NiAVObject *);
template void BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearEachImpl<BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::ClearEachImpl<BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearNode<BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node **, BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor>(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor &);
template void BSTArray<BSDismember::DismemberCSData *, BSTArrayHeapAllocator>::ConstructItems<BSDismember::DismemberCSData *const &>(unsigned int, unsigned int, BSDismember::DismemberCSData *const &);
template void BSTArray<NiNode *, BSScrapArrayAllocator>::ConstructItems<NiNode *const &>(unsigned int, unsigned int, NiNode *const &);
template void BSTArray<BSDismember::SeveredLimbData, BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructItems<BSDismember::SeveredLimbData const &>(unsigned int, unsigned int, BSDismember::SeveredLimbData const &);
template void BSTArray<NiPointer<BSSubIndexTriShape>, BSTArrayHeapAllocator>::ConstructItems<BSSubIndexTriShape *>(unsigned int, unsigned int, BSSubIndexTriShape *);
template void BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::CopyTo<BSTObjectArenaHeapAlloc, 16>(BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16> &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<FinalizeDismembermentData *>(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, FinalizeDismembermentData *&) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &) const;
template BSDismembermentExtraData * NiObjectNET::GetOrCreateExtraDataType<BSDismembermentExtraData>();
template BSDismember::BSShaderDismembermentExtraData * NiObjectNET::GetOrCreateExtraDataType<BSDismember::BSShaderDismembermentExtraData>();
template bool BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntry<BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *&, NiPointer<bhkNPCollisionObject> const &, NiPointer<bhkNPCollisionObject> const &, BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntryAtRoot<BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(NiPointer<bhkNPCollisionObject> const &, NiPointer<bhkNPCollisionObject> const &, BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntryAtRoot<BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSFixedString const &, unsigned int const &, BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, FinalizeDismembermentData *const &)>(void (&)(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, FinalizeDismembermentData *const &), bool);
template bool BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::SearchAtRoot<BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSFixedString const &, BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, FinalizeDismembermentData *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtIfNotPresentImpl<BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSFixedString const &, unsigned int const &, BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template bool BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtImpl<BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(NiPointer<bhkNPCollisionObject> const &, NiPointer<bhkNPCollisionObject> const &, BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, FinalizeDismembermentData *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template hkSimdFloat32 const hkVector4f::dot<4>(hkVector4f const &) const;
template hkSimdFloat32 const hkVector4f::lengthInverse<4, (hkMathAccuracyMode)1, (hkMathNegSqrtMode)0>() const;
template hkSimdFloat32 const hkVector4f::lengthSquared<4>() const;
template void hkVector4f::normalize<4, (hkMathAccuracyMode)1, (hkMathNegSqrtMode)0>();
template hkSimdFloat32 const hkSimdFloat32::sqrtInverse<(hkMathAccuracyMode)1, (hkMathNegSqrtMode)0>() const;
template HandleDetail::AsKeyStorage<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *>::AsKeyStorage(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *const &);
template BSScrapArray<NiNode *>::BSScrapArray();
template BSTArray<BSDismember::DismemberCSData *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiNode *, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSDismember::SeveredLimbData, BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray(unsigned int);
template BSTArray<NiPointer<BSSubIndexTriShape>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSDismember::DismemberCSData *>::BSTArrayConstIterator(BSDismember::DismemberCSData *const *);
template BSTArrayConstIterator<NiNode *>::BSTArrayConstIterator(NiNode *const *);
template BSTArrayConstIterator<BSDismember::SeveredLimbData>::BSTArrayConstIterator(BSDismember::SeveredLimbData const *);
template BSTArrayConstIterator<NiPointer<BSSubIndexTriShape>>::BSTArrayConstIterator(NiPointer<BSSubIndexTriShape> const *);
template BSTArrayIterator<BSDismember::DismemberCSData *>::BSTArrayIterator(BSDismember::DismemberCSData **);
template BSTArrayIterator<NiNode *>::BSTArrayIterator(NiNode **);
template BSTArrayIterator<BSDismember::SeveredLimbData>::BSTArrayIterator(BSDismember::SeveredLimbData *);
template BSTArrayIterator<NiPointer<BSSubIndexTriShape>>::BSTArrayIterator(NiPointer<BSSubIndexTriShape> *);
template BSTAtomicValue<unsigned __int64>::BSTAtomicValue(unsigned __int64);
template BSTBTree<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTree();
template BSTBTree<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTree();
template BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTreePolicy();
template BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTreePolicy();
template BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *>::BSTDefaultScatterTable();
template BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned int, BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>>>::BSTHashMapBase();
template BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16>::BSTObjectArena();
template BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::BSTObjectArena();
template BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaHeapAlloc, 16>::BSTObjectArena();
template BSTPoint3<float, BSTPointDefaultOps<float>>::BSTPoint3(float, float, float);
template BSTPoint3<float, BSTPointDefaultOps<float>>::BSTPoint3();
template BSTPoint3Base<float>::BSTPoint3Base(float, float, float);
template BSTPoint3Base<float>::BSTPoint3Base();
template BSTScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *>::BSTScatterTableDefaultKVStorage(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *const &);
template BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage> *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScrapSet<NiPointer<bhkNPCollisionObject>>::BSTScrapSet();
template BSTSingletonSDM<BGSDismembermentManager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BGSDismembermentManager, BSTSingletonSDMOpStaticBuffer<BGSDismembermentManager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BGSDismembermentManager>::BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTTuple<NiPointer<NiAVObject>, bool>::BSTTuple(BSTTuple<NiPointer<NiAVObject>, bool> const &);
template BSTTuple<NiPointer<NiAVObject>, bool>::BSTTuple();
template NiPointer<BSShaderTextureSet>::NiPointer(NiPointer<BSShaderTextureSet> const &);
template NiPointer<BSSubIndexTriShape>::NiPointer(NiPointer<BSSubIndexTriShape> const &);
template NiPointer<BSSubIndexTriShape>::NiPointer();
template NiPointer<bhkNPCollisionObject>::NiPointer(NiPointer<bhkNPCollisionObject> const &);
template NiPointer<bhkNPCollisionObject>::NiPointer();
template BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::PreviousValueInvokedDetect(BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::PreviousValueInvokedDetect(BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template BSTLocklessQueue::PtrMultiProdCons<BGSDismembermentManager::DismemberState, 256, 0>::PtrMultiProdCons();
template BSTAlignedHeapArrayAllocator<16>::Allocator::Allocator();
template BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor::AllocatorFunctor(BSTAlignedHeapArrayAllocatorBase *);
template BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::AlwaysMatchExtractValueFunctor(FinalizeDismembermentData **);
template BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry::Entry(BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry const &);
template BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry::Entry();
template BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::EntryAccum();
template BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Iterator::Iterator(HavokBodySaveLoad *, BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Page *);
template BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Iterator::Iterator(BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Iterator const &);
template BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(HavokBodySaveLoad *, BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16>::Page::Page(BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16>::Page **&);
template BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Page::Page(BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Page **&);
template BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaHeapAlloc, 16>::Page::Page(BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaHeapAlloc, 16>::Page **&);
template BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::Page::Page(BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::Page **&);
template HandleDetail::AsKeyStorage<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *>::~AsKeyStorage();
template BSTArray<BSDismember::DismemberCSData *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NiNode *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSDismember::SeveredLimbData, BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray();
template BSTArray<NiPointer<BSSubIndexTriShape>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSDismember::DismemberCSData *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<NiNode *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSDismember::SeveredLimbData>::~BSTArrayConstIterator();
template BSTArrayConstIterator<NiPointer<BSSubIndexTriShape>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSDismember::DismemberCSData *>::~BSTArrayIterator();
template BSTArrayIterator<NiNode *>::~BSTArrayIterator();
template BSTArrayIterator<BSDismember::SeveredLimbData>::~BSTArrayIterator();
template BSTArrayIterator<NiPointer<BSSubIndexTriShape>>::~BSTArrayIterator();
template BSTBTree<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTree();
template BSTBTree<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTree();
template BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTreePolicy();
template BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *>::~BSTDefaultScatterTable();
template BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned int, BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>>>::~BSTHashMapBase();
template BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16>::~BSTObjectArena();
template BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::~BSTObjectArena();
template BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaHeapAlloc, 16>::~BSTObjectArena();
template BSTScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScrapSet<NiPointer<bhkNPCollisionObject>>::~BSTScrapSet();
template BSTSingletonSDM<BGSDismembermentManager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BGSDismembermentManager, BSTSingletonSDMOpStaticBuffer<BGSDismembermentManager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BGSDismembermentManager>::~BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTTuple<NiPointer<NiAVObject>, bool>::~BSTTuple();
template NiPointer<BSShaderTextureSet>::~NiPointer();
template BSTAlignedHeapArrayAllocator<16>::Allocator::~Allocator();
template BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor::~AllocatorFunctor();
template BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry::~Entry();
template BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::~EntryAccum();
template BSTPoint3Base<float> & BSTPoint3Base<float>::operator=(BSTPoint3Base<float> const &);
template NiPointer<BSShaderTextureSet> & NiPointer<BSShaderTextureSet>::operator=(NiPointer<BSShaderTextureSet> const &);
template NiPointer<BSSubIndexTriShape> & NiPointer<BSSubIndexTriShape>::operator=(NiPointer<BSSubIndexTriShape> const &);
template NiPointer<BSSubIndexTriShape> & NiPointer<BSSubIndexTriShape>::operator=(BSSubIndexTriShape *);
template NiPointer<bhkNPCollisionObject> & NiPointer<bhkNPCollisionObject>::operator=(NiPointer<bhkNPCollisionObject> const &);
template BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor> const & BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::operator=(NiPointer<bhkNPCollisionObject> const &);
template BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor> const & BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::operator=(unsigned int const &);
template BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry const & BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry::operator=(BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry const &);
template BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const & BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::operator=(BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator=(NiPointer<bhkNPCollisionObject> const &);
template void BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator=(unsigned int const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(FinalizeDismembermentData *const &);
template bool BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>::operator==(VATSCommand const *) const;
template bool NiPointer<bhkNPCollisionObject>::operator==(NiPointer<bhkNPCollisionObject> const &) const;
template bool BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Iterator::operator==(BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Iterator const &) const;
template bool BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTArrayConstIterator<BSDismember::DismemberCSData *>::operator!=(BSTArrayConstIterator<BSDismember::DismemberCSData *> const &) const;
template bool BSTArrayConstIterator<NiNode *>::operator!=(BSTArrayConstIterator<NiNode *> const &) const;
template bool BSTArrayConstIterator<BSDismember::SeveredLimbData>::operator!=(BSTArrayConstIterator<BSDismember::SeveredLimbData> const &) const;
template bool BSTArrayConstIterator<NiPointer<BSSubIndexTriShape>>::operator!=(BSTArrayConstIterator<NiPointer<BSSubIndexTriShape>> const &) const;
template bool NiPointer<NiNode>::operator!=(NiPointer<NiNode> const &) const;
template bool BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Iterator::operator!=(BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Iterator const &) const;
template bool BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template struct EmitConversion<NiPointer<BSGeometrySegmentData>, BSGeometrySegmentData *>;
template struct EmitConversion<NiPointer<BSShaderTextureSet>, BSShaderTextureSet *>;
template VATSCommand * BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template HavokBodySaveLoad * BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Iterator::operator->();
template NiPointer<BSSubIndexTriShape> const & BSTArrayConstIterator<NiPointer<BSSubIndexTriShape>>::operator*() const;
template BSDismember::DismemberCSData *& BSTArrayIterator<BSDismember::DismemberCSData *>::operator*() const;
template NiNode *& BSTArrayIterator<NiNode *>::operator*() const;
template BSDismember::SeveredLimbData & BSTArrayIterator<BSDismember::SeveredLimbData>::operator*() const;
template NiPointer<BSSubIndexTriShape> & BSTArrayIterator<NiPointer<BSSubIndexTriShape>>::operator*() const;
template HavokBodySaveLoad & BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTArrayConstIterator<NiPointer<BSSubIndexTriShape>> & BSTArrayConstIterator<NiPointer<BSSubIndexTriShape>>::operator++();
template BSTArrayIterator<BSDismember::DismemberCSData *> & BSTArrayIterator<BSDismember::DismemberCSData *>::operator++();
template BSTArrayIterator<NiNode *> & BSTArrayIterator<NiNode *>::operator++();
template BSTArrayIterator<BSDismember::SeveredLimbData> & BSTArrayIterator<BSDismember::SeveredLimbData>::operator++();
template BSTArrayIterator<NiPointer<BSSubIndexTriShape>> & BSTArrayIterator<NiPointer<BSSubIndexTriShape>>::operator++();
template BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Iterator & BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Iterator::operator++();
template BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::operator()(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, FinalizeDismembermentData *const &) const;
template BSContainer::ForEachResult BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator()(NiPointer<bhkNPCollisionObject> const &, NiPointer<bhkNPCollisionObject> const &);
template BSContainer::ForEachResult BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator()(BSFixedString const &, unsigned int const &);
template void BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator()(unsigned int const &);
template BSShaderTextureSet * NiPointer<BSShaderTextureSet>::Acquire(BSShaderTextureSet *);
template unsigned int BSTArray<BSDismember::DismemberCSData *, BSTArrayHeapAllocator>::Add(BSDismember::DismemberCSData *const &);
template unsigned int BSTArray<NiNode *, BSScrapArrayAllocator>::Add(NiNode *const &);
template unsigned int BSTArray<BSDismember::SeveredLimbData, BSTAlignedHeapArrayAllocator<16>::Allocator>::Add(BSDismember::SeveredLimbData const &);
template unsigned int BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16>::Add(BSTTuple<NiPointer<NiAVObject>, bool> const &);
template unsigned int BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Add(HavokBodySaveLoad const &);
template unsigned int BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::Add(BGSBodyPartDefs::LIMB_ENUM const &);
template void BSTLocklessQueue::PtrMultiProdCons<BGSDismembermentManager::DismemberState, 256, 0>::Add(BGSDismembermentManager::DismemberState *);
template bool BSTScrapSet<NiPointer<bhkNPCollisionObject>>::AddElement(NiPointer<bhkNPCollisionObject> const &);
template unsigned int BSTArray<BSDismember::DismemberCSData *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiNode *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSDismember::SeveredLimbData, BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<BSSubIndexTriShape>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::AdoptNodeEntry(BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int);
template BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template bool BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor::Allocate(unsigned int, unsigned int) const;
template void BSTAtomicValue<unsigned __int64>::AtomicSet(unsigned __int64);
template struct Emit<unsigned __int64 (*)(unsigned __int64 &, unsigned __int64), &BSAtomicAssign>;
template struct Emit<unsigned __int64 (*)(unsigned __int64 *, unsigned __int64, unsigned __int64), &BSAtomicCompareExchange>;
template struct Emit<unsigned __int64 (*)(unsigned __int64 &), &BSAtomicDecrement>;
template BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Iterator BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Begin() const;
template BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template unsigned __int64 BSTAtomicValue<unsigned __int64>::CAS(unsigned __int64, unsigned __int64);
template void BSTArray<BSDismember::DismemberCSData *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiNode *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSDismember::SeveredLimbData, BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear(bool);
template void BSTArray<NiPointer<BSSubIndexTriShape>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16>::Clear(bool);
template void BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Clear(bool);
template void BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaHeapAlloc, 16>::Clear(bool);
template void BSTLocklessQueue::PtrMultiProdCons<BGSDismembermentManager::DismemberState, 256, 0>::Clear();
template void BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16>::ClearFront(bool);
template void BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaHeapAlloc, 16>::ClearFront(bool);
template void BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearImpl(bool);
template void BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::ClearImpl(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage> *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, FinalizeDismembermentData *const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTAlignedHeapArrayAllocator<16>::Allocator::Deallocate();
template void BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor::Deallocate() const;
template unsigned __int64 BSTAtomicValue<unsigned __int64>::Decrement();
template void BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::DeleteNode(BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, bool);
template void BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::DeleteNode(BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSDismember::DismemberCSData *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiNode *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSDismember::SeveredLimbData, BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<BSSubIndexTriShape>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Iterator BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::End() const;
template BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::End() const;
template unsigned __int64 BSTAtomicValue<unsigned __int64>::Get() const;
template NiNode *const & BSTArray<NiNode *, BSScrapArrayAllocator>::GetAt(unsigned int) const;
template bool BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *>>>::GetAt(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, FinalizeDismembermentData *&) const;
template BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, FinalizeDismembermentData *&) const;
template BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template bool BSTArray<BSDismember::SeveredLimbData, BSTAlignedHeapArrayAllocator<16>::Allocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::MoveToNode(BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template void BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::MoveToNode(BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NewNode();
template BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::NewNode();
template BGSDismembermentManager::DismemberState * BSTLocklessQueue::PtrMultiProdCons<BGSDismembermentManager::DismemberState, 256, 0>::Next();
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, FinalizeDismembermentData *const &);
template char const * BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16>::PageEnd(BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16>::Page const *);
template char const * BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::PageEnd(BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Page const *);
template char const * BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaHeapAlloc, 16>::PageEnd(BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaHeapAlloc, 16>::Page const *);
template char const * BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::PageEnd(BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::Page const *);
template BSTTuple<NiPointer<NiAVObject>, bool> const * BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16>::PageEndT(BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16>::Page const *);
template HavokBodySaveLoad const * BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::PageEndT(BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Page const *);
template HavokBodySaveLoad const * BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Page const *);
template NiPointer<NiAVObject> const * BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaHeapAlloc, 16>::PageEndT(BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaHeapAlloc, 16>::Page const *);
template struct Emit<const BSTArray<const NiAVObject *, BSTArrayHeapAllocator> & (BSSkin::Instance::*)() const, &BSSkin::Instance::QBones>;
template bool BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *>>>::QContainsKey(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &) const;
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned int, BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>>>::QContainsKey(BSFixedString const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKey(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &) const;
template bool BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::QContainsKeyImpl(BSFixedString const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKeyImpl(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &) const;
template bool BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16>::QEmpty() const;
template bool BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::QEmpty() const;
template bool BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaHeapAlloc, 16>::QEmpty() const;
template VATS & BSTSingletonSDM<VATS, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template VATS & BSTSingletonSDMBase<BSTSDMTraits<VATS, BSTSingletonSDMOpStaticBuffer<VATS>>>::QInstance();
template VATS *& BSTSingletonSDMBase<BSTSDMTraits<VATS, BSTSingletonSDMOpStaticBuffer<VATS>>>::QInstancePtr();
template BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> HandleDetail::AsKeyStorage<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *>::QKey() const;
template BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template NiPointer<bhkNPCollisionObject> const & BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry::QKey() const;
template BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QLeftEntryNode(unsigned int) const;
template BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QLeftEntryNode(unsigned int) const;
template struct Emit<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > (Actor::*)() const, &Actor::QMyKiller>;
template BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QRightEntryNode(unsigned int) const;
template BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QRightEntryNode(unsigned int) const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *>>>::QSize() const;
template unsigned int BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16>::QSize() const;
template unsigned int BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::QSize() const;
template unsigned int BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaHeapAlloc, 16>::QSize() const;
template unsigned int BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template struct Emit<const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> & (HitData::*)() const, &HitData::QVATSCommand>;
template FinalizeDismembermentData *const & HandleDetail::AsKeyStorage<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *>::QValue() const;
template FinalizeDismembermentData *const & BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template NiPointer<bhkNPCollisionObject> const & BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry::QValue() const;
template bool BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTSmartPointerIntrusiveRefCount<VATSCommand>::Release(VATSCommand *);
template void NiPointer<BSShaderTextureSet>::Release(BSShaderTextureSet *);
template bool BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *>>>::RemoveAt(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, FinalizeDismembermentData *&);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveAt(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, FinalizeDismembermentData *&);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveAtImpl(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, FinalizeDismembermentData *&);
template void BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16>::RemoveHeadPage(bool);
template void BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::RemoveHeadPage(bool);
template void BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaHeapAlloc, 16>::RemoveHeadPage(bool);
template void * BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16>::Reserve();
template void * BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Reserve();
template void * BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaHeapAlloc, 16>::Reserve();
template void * BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::Reserve();
template void BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry::Set(NiPointer<bhkNPCollisionObject> const &, NiPointer<bhkNPCollisionObject> const &);
template bool BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *>>>::SetAt(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, FinalizeDismembermentData *const &);
template bool BSTHashMapBase<BSTHashMapTraits<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::SetAt(NiPointer<bhkNPCollisionObject> const &, NiPointer<bhkNPCollisionObject> const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned int, BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>>>::SetAtIfNotPresent(BSFixedString const &, unsigned int const &);
template bool BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtIfNotPresentImpl(BSFixedString const &, unsigned int const &);
template bool BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtImpl(NiPointer<bhkNPCollisionObject> const &, NiPointer<bhkNPCollisionObject> const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, FinalizeDismembermentData *const &);
template void BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetFromAccum(unsigned int, BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetLeftEntryNode(unsigned int, BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template void BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetLeftEntryNode(unsigned int, BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template void BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetRightEntryNode(unsigned int, BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template void BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetRightEntryNode(unsigned int, BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void HandleDetail::AsKeyStorage<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *>::SetValue(FinalizeDismembermentData *const &);
template void BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, ::BSTScatterTableDefaultKVStorage>::SetValue(FinalizeDismembermentData *const &);
template void BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry::SetValue(NiPointer<bhkNPCollisionObject> const &);
template void BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ShiftRight(BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template void BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::ShiftRight(BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template void BSTLocklessQueue::PtrMultiProdCons<BGSDismembermentManager::DismemberState, 256, 0>::Sync(BSIntToType<0>);
template BSTArrayIterator<BSDismember::DismemberCSData *> BSTArray<BSDismember::DismemberCSData *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<NiNode *> BSTArray<NiNode *, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BSDismember::SeveredLimbData> BSTArray<BSDismember::SeveredLimbData, BSTAlignedHeapArrayAllocator<16>::Allocator>::begin();
template BSTArrayIterator<NiPointer<BSSubIndexTriShape>> BSTArray<NiPointer<BSSubIndexTriShape>, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<NiPointer<BSSubIndexTriShape>> BSTArray<NiPointer<BSSubIndexTriShape>, BSTArrayHeapAllocator>::begin() const;
template BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTArrayIterator<BSDismember::DismemberCSData *> BSTArray<BSDismember::DismemberCSData *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<NiNode *> BSTArray<NiNode *, BSScrapArrayAllocator>::end();
template BSTArrayIterator<BSDismember::SeveredLimbData> BSTArray<BSDismember::SeveredLimbData, BSTAlignedHeapArrayAllocator<16>::Allocator>::end();
template BSTArrayIterator<NiPointer<BSSubIndexTriShape>> BSTArray<NiPointer<BSSubIndexTriShape>, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<NiPointer<BSSubIndexTriShape>> BSTArray<NiPointer<BSSubIndexTriShape>, BSTArrayHeapAllocator>::end() const;
template BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::end() const;
template NiNode * NiPointer<NiNode>::getPtr() const;

#ifdef BETAVERSION
template void BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::ClearFront(bool);
template unsigned int BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned int, BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>>>::QSize() const;
template unsigned int BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::QSizeImpl() const;
#endif
