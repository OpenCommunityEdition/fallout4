// The inline functions and templates of headers that the original's compiler wrote out for TESWater.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) CubeMapSide;
class __declspec(dllexport) WadingWaterData;
class __declspec(dllexport) NiColorA;
class __declspec(dllexport) NiGeometry;
class __declspec(dllexport) NiFrustumPlanes;
class __declspec(dllexport) TESWaterDisplacement;
class __declspec(dllexport) BSShaderProperty;
class __declspec(dllexport) TESWaterObject;
class __declspec(dllexport) TESWaterReflections;
class __declspec(dllexport) NiFogProperty;
class __declspec(dllexport) ShadowSceneNode;
class __declspec(dllexport) BSPortalGraphEntry;
class __declspec(dllexport) TESObjectCELL;
class __declspec(dllexport) BSWaterShaderProperty;
class __declspec(dllexport) TESWaterNormals;
class __declspec(dllexport) NiCamera;
class __declspec(dllexport) TESWaterSystem;
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) Main;
class __declspec(dllexport) ImageSpaceManager;
class __declspec(dllexport) BSPortal;
class __declspec(dllexport) TESWaterForm;
class __declspec(dllexport) BSPortalSharedNode;
class __declspec(dllexport) BSCompoundFrustum;
class __declspec(dllexport) BSWaterShaderMaterial;
class __declspec(dllexport) NiPlane;
class __declspec(dllexport) BSEffectShaderProperty;
class __declspec(dllexport) BSCubeMapCamera;
class __declspec(dllexport) BSSpinLock;

#include <xmmintrin.h>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bsdevices/xprefsettings.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bscompoundfrustum.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsmultiboundaabb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsportal.h"
#include "bsmain/bsportalgraph.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bscubemapcamera.h"
#include "bsshader/bsshaderaccumulator.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/imagespacemanager.h"
#include "bsshader/shaders/bseffectshaderproperty.h"
#include "bsshader/shaders/bswatershadermaterial.h"
#include "bsshader/shaders/bswatershaderproperty.h"
#include "bsshader/shadowscenenode.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/misc/main.h"
#include "gamebryo/corelibs/nianimation/nianimation.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nifogproperty.h"
#include "gamebryo/corelibs/nimain/nifrustumplanes.h"
#include "gamebryo/corelibs/nimain/nigeometry.h"
#include "gamebryo/corelibs/nimain/niplane.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitlistbase.h"
#include "gamebryo/corelibs/nimain/nitmapbase.h"
#include "gamebryo/corelibs/nimain/nitpointerallocator.h"
#include "gamebryo/corelibs/nimain/nitpointerlistbase.h"
#include "gamebryo/corelibs/nimain/nitpointermap.h"
#include "gamebryo/gamebryoenums.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/source/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"
#include "havok/source/physics/physics/collide/query/dispatcher/hknpcollisionquerydispatcher.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/hknptypes.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/sky/sky.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/teswaterform.h"
#include "shared/water/bgswateraudio.h"
#include "shared/water/teswater.h"
#include "shared/water/teswater.local.h"
#ifdef BETAVERSION
#include "bscore/bstarrayalg.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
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

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *), &notImplementedClosestPoints>;
template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *), &nopClosestPoints>;
template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *), &notImplementedShapeCast>;
template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *), &nopShapeCast>;
template unsigned int BSTArray<NiPointer<TESWaterObject>, BSTArrayHeapAllocator>::Add<TESWaterObject *>(TESWaterObject *);
template void BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>::ConstructItems<NiPointer<BSMultiBoundAABB> const &>(unsigned int, unsigned int, NiPointer<BSMultiBoundAABB> const &);
template void BSTArray<NiPointer<TESWaterDisplacement>, BSTArrayHeapAllocator>::ConstructItems<NiPointer<TESWaterDisplacement> const &>(unsigned int, unsigned int, NiPointer<TESWaterDisplacement> const &);
template void BSTArray<NiPointer<TESWaterNormals>, BSTArrayHeapAllocator>::ConstructItems<NiPointer<TESWaterNormals> const &>(unsigned int, unsigned int, NiPointer<TESWaterNormals> const &);
template void BSTArray<NiPointer<TESWaterReflections>, BSTArrayHeapAllocator>::ConstructItems<NiPointer<TESWaterReflections> const &>(unsigned int, unsigned int, NiPointer<TESWaterReflections> const &);
template void BSTArray<NiPoint2, BSTArrayHeapAllocator>::ConstructItems<NiPoint2 const &>(unsigned int, unsigned int, NiPoint2 const &);
template void BSTArray<NiPointer<TESWaterObject>, BSTArrayHeapAllocator>::ConstructItems<TESWaterObject *>(unsigned int, unsigned int, TESWaterObject *);
template BSVisit::BSVisitControl BSVisit::TraverseScenegraphAVObjects<DoAddWater>(NiAVObject *, DoAddWater &);
template BSVisit::BSVisitControl BSVisit::TraverseScenegraphAVObjects<DoRemoveWater>(NiAVObject *, DoRemoveWater &);
template BSTArray<NiPointer<TESWaterDisplacement>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiPointer<TESWaterNormals>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiPointer<TESWaterObject>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiPointer<TESWaterReflections>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<NiPointer<BSMultiBoundAABB>>::BSTArrayConstIterator(NiPointer<BSMultiBoundAABB> const *);
template BSTSingletonSDM<TESWaterSystem, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<TESWaterSystem, BSTSingletonSDMOpStaticBuffer<TESWaterSystem>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<TESWaterSystem>::BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<BSWaterShaderMaterial, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template NiPointer<BSCubeMapCamera>::NiPointer();
template NiPointer<BSMultiBoundAABB>::NiPointer(NiPointer<BSMultiBoundAABB> const &);
template NiPointer<TESWaterDisplacement>::NiPointer(NiPointer<TESWaterDisplacement> const &);
template NiPointer<TESWaterDisplacement>::NiPointer(TESWaterDisplacement *);
template NiPointer<TESWaterDisplacement>::NiPointer();
template NiPointer<TESWaterNormals>::NiPointer(NiPointer<TESWaterNormals> const &);
template NiPointer<TESWaterNormals>::NiPointer(TESWaterNormals *);
template NiPointer<TESWaterNormals>::NiPointer();
template NiPointer<TESWaterObject>::NiPointer(TESWaterObject *);
template NiPointer<TESWaterReflections>::NiPointer(NiPointer<TESWaterReflections> const &);
template NiPointer<TESWaterReflections>::NiPointer(TESWaterReflections *);
template NiPointer<TESWaterReflections>::NiPointer();
template NiTListBase<NiTPointerAllocator<unsigned __int64>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::NiTListBase();
template NiTMapBase<NiTPointerAllocator<unsigned __int64>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, WadingWaterData *>::NiTMapBase(unsigned int);
template NiTPointerMap<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, WadingWaterData *>::NiTPointerMap(unsigned int);
template BSTArray<NiPointer<TESWaterDisplacement>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NiPointer<TESWaterNormals>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NiPointer<TESWaterObject>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NiPointer<TESWaterReflections>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<NiPointer<BSMultiBoundAABB>>::~BSTArrayConstIterator();
template BSTSingletonSDM<TESWaterSystem, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<TESWaterSystem, BSTSingletonSDMOpStaticBuffer<TESWaterSystem>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<TESWaterSystem>::~BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<BSWaterShaderMaterial, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template NiPointer<BSCubeMapCamera>::~NiPointer();
template NiPointer<TESWaterDisplacement>::~NiPointer();
template NiPointer<TESWaterNormals>::~NiPointer();
template NiPointer<TESWaterObject>::~NiPointer();
template NiPointer<TESWaterReflections>::~NiPointer();
template NiTListBase<NiTPointerAllocator<unsigned __int64>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::~NiTListBase();
template NiTMapBase<NiTPointerAllocator<unsigned __int64>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, WadingWaterData *>::~NiTMapBase();
template NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::~NiTPointerListBase();
template NiTPointerMap<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, WadingWaterData *>::~NiTPointerMap();
template BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const & BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>::operator=(unsigned int);
template BSTSmartPointer<BSWaterShaderMaterial, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSWaterShaderMaterial, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSWaterShaderMaterial *);
template NiPointer<BSCubeMapCamera> & NiPointer<BSCubeMapCamera>::operator=(BSCubeMapCamera *);
template NiPointer<TESWaterDisplacement> & NiPointer<TESWaterDisplacement>::operator=(NiPointer<TESWaterDisplacement> const &);
template NiPointer<TESWaterDisplacement> & NiPointer<TESWaterDisplacement>::operator=(TESWaterDisplacement *);
template NiPointer<TESWaterNormals> & NiPointer<TESWaterNormals>::operator=(NiPointer<TESWaterNormals> const &);
template NiPointer<TESWaterNormals> & NiPointer<TESWaterNormals>::operator=(TESWaterNormals *);
template NiPointer<TESWaterReflections> & NiPointer<TESWaterReflections>::operator=(NiPointer<TESWaterReflections> const &);
template NiPointer<TESWaterReflections> & NiPointer<TESWaterReflections>::operator=(TESWaterReflections *);
template bool BSTSmartPointer<BSWaterShaderMaterial, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool NiPointer<TESWaterDisplacement>::operator==(NiPointer<TESWaterDisplacement> const &) const;
template bool NiPointer<TESWaterNormals>::operator==(NiPointer<TESWaterNormals> const &) const;
template bool NiPointer<TESWaterReflections>::operator==(NiPointer<TESWaterReflections> const &) const;
template bool BSTArrayConstIterator<NiPointer<BSMultiBoundAABB>>::operator!=(BSTArrayConstIterator<NiPointer<BSMultiBoundAABB>> const &) const;
template NiPointer<BSMultiBoundAABB> & BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>::operator[](unsigned int);
template NiPointer<TESWaterDisplacement> & BSTArray<NiPointer<TESWaterDisplacement>, BSTArrayHeapAllocator>::operator[](unsigned int);
template NiPointer<TESWaterNormals> & BSTArray<NiPointer<TESWaterNormals>, BSTArrayHeapAllocator>::operator[](unsigned int);
template NiPointer<TESWaterObject> & BSTArray<NiPointer<TESWaterObject>, BSTArrayHeapAllocator>::operator[](unsigned int);
template NiPointer<TESWaterReflections> & BSTArray<NiPointer<TESWaterReflections>, BSTArrayHeapAllocator>::operator[](unsigned int);
template struct EmitConversion<NiPointer<BSCubeMapCamera>, BSCubeMapCamera *>;
template struct EmitConversion<NiPointer<BSMultiBoundAABB>, BSMultiBoundAABB *>;
template struct EmitConversion<NiPointer<TESWaterDisplacement>, TESWaterDisplacement *>;
template struct EmitConversion<NiPointer<TESWaterNormals>, TESWaterNormals *>;
template struct EmitConversion<NiPointer<TESWaterObject>, TESWaterObject *>;
template struct EmitConversion<NiPointer<TESWaterReflections>, TESWaterReflections *>;
template BSWaterShaderMaterial * BSTSmartPointer<BSWaterShaderMaterial, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSCubeMapCamera * NiPointer<BSCubeMapCamera>::operator->() const;
template TESWaterDisplacement * NiPointer<TESWaterDisplacement>::operator->() const;
template TESWaterNormals * NiPointer<TESWaterNormals>::operator->() const;
template TESWaterObject * NiPointer<TESWaterObject>::operator->() const;
template TESWaterReflections * NiPointer<TESWaterReflections>::operator->() const;
template NiPointer<BSMultiBoundAABB> const & BSTArrayConstIterator<NiPointer<BSMultiBoundAABB>>::operator*() const;
template BSTArrayConstIterator<NiPointer<BSMultiBoundAABB>> & BSTArrayConstIterator<NiPointer<BSMultiBoundAABB>>::operator++();
template BSWaterShaderMaterial * BSTSmartPointerIntrusiveRefCount<BSWaterShaderMaterial>::Acquire(BSWaterShaderMaterial *);
template BSCubeMapCamera * NiPointer<BSCubeMapCamera>::Acquire(BSCubeMapCamera *);
template TESWaterDisplacement * NiPointer<TESWaterDisplacement>::Acquire(TESWaterDisplacement *);
template TESWaterNormals * NiPointer<TESWaterNormals>::Acquire(TESWaterNormals *);
template TESWaterObject * NiPointer<TESWaterObject>::Acquire(TESWaterObject *);
template TESWaterReflections * NiPointer<TESWaterReflections>::Acquire(TESWaterReflections *);
template unsigned int BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>::Add(NiPointer<BSMultiBoundAABB> const &);
template unsigned int BSTArray<NiPointer<TESWaterDisplacement>, BSTArrayHeapAllocator>::Add(NiPointer<TESWaterDisplacement> const &);
template unsigned int BSTArray<NiPointer<TESWaterNormals>, BSTArrayHeapAllocator>::Add(NiPointer<TESWaterNormals> const &);
template unsigned int BSTArray<NiPointer<TESWaterReflections>, BSTArrayHeapAllocator>::Add(NiPointer<TESWaterReflections> const &);
template unsigned int BSTArray<NiPoint2, BSTArrayHeapAllocator>::Add(NiPoint2 const &);
template unsigned int BSTArray<NiPointer<TESWaterDisplacement>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<TESWaterNormals>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<TESWaterObject>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<TESWaterReflections>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPoint2, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<NiPointer<TESWaterDisplacement>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<TESWaterNormals>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<TESWaterObject>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<TESWaterReflections>, BSTArrayHeapAllocator>::Clear(bool);
template void NiTMapBase<NiTPointerAllocator<unsigned __int64>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, WadingWaterData *>::ClearValue(NiTMapItem<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, WadingWaterData *> *);
template BGSWaterAudio * BSTSingletonSDMOpStaticBuffer<BGSWaterAudio>::Create();
template void NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::DeleteItem(NiTListItem<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> *);
template void NiTPointerMap<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, WadingWaterData *>::DeleteItem(NiTMapItem<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, WadingWaterData *> *);
template void BSTSingletonSDMOpStaticBuffer<BGSWaterAudio>::Destroy(BGSWaterAudio *);
template void BSTArray<NiPointer<TESWaterDisplacement>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<TESWaterNormals>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<TESWaterObject>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<TESWaterReflections>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template NiPointer<TESWaterDisplacement> const & BSTArray<NiPointer<TESWaterDisplacement>, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template NiPointer<TESWaterNormals> const & BSTArray<NiPointer<TESWaterNormals>, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template NiPointer<TESWaterObject> const & BSTArray<NiPointer<TESWaterObject>, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template NiPointer<TESWaterReflections> const & BSTArray<NiPointer<TESWaterReflections>, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool NiTMapBase<NiTPointerAllocator<unsigned __int64>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, WadingWaterData *>::GetAt(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, WadingWaterData *&) const;
template void * NiTMapBase<NiTPointerAllocator<unsigned __int64>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, WadingWaterData *>::GetFirstPos() const;
template void NiTMapBase<NiTPointerAllocator<unsigned __int64>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, WadingWaterData *>::GetNext(void *&, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> &, WadingWaterData *&) const;
template struct Emit<const NiColor & (Sky::*)() const, &Sky::GetWaterMultiplierColor>;
template void BSTSingletonSDM<BGSWaterAudio, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSWaterAudio, BSTSingletonSDMOpStaticBuffer<BGSWaterAudio>>>::InitSDM();
template bool NiTMapBase<NiTPointerAllocator<unsigned __int64>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, WadingWaterData *>::IsKeysEqual(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>) const;
template unsigned int NiTMapBase<NiTPointerAllocator<unsigned __int64>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, WadingWaterData *>::KeyToHashIndex(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>) const;
template void BSTSingletonSDM<BGSWaterAudio, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSWaterAudio, BSTSingletonSDMOpStaticBuffer<BGSWaterAudio>>>::KillSDM();
template void BSTArray<NiPointer<TESWaterDisplacement>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<NiPointer<TESWaterNormals>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<NiPointer<TESWaterObject>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<NiPointer<TESWaterReflections>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template NiTMapItem<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, WadingWaterData *> * NiTPointerMap<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, WadingWaterData *>::NewItem();
template unsigned int BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>::QAllocSize() const;
template void * BSTSingletonSDMOpStaticBuffer<BGSWaterAudio>::QBuffer();
template bool BSTSingletonSDMBase<BSTSDMTraits<TESWaterSystem, BSTSingletonSDMOpStaticBuffer<TESWaterSystem>>>::QInitialized();
template BGSWaterAudio & BSTSingletonSDM<BGSWaterAudio, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BGSWaterAudio & BSTSingletonSDMBase<BSTSDMTraits<BGSWaterAudio, BSTSingletonSDMOpStaticBuffer<BGSWaterAudio>>>::QInstance();
template void BSTSmartPointerIntrusiveRefCount<BSWaterShaderMaterial>::Release(BSWaterShaderMaterial *);
template void NiPointer<BSCubeMapCamera>::Release(BSCubeMapCamera *);
template void NiPointer<TESWaterDisplacement>::Release(TESWaterDisplacement *);
template void NiPointer<TESWaterNormals>::Release(TESWaterNormals *);
template void NiPointer<TESWaterObject>::Release(TESWaterObject *);
template void NiPointer<TESWaterReflections>::Release(TESWaterReflections *);
template void NiTMapBase<NiTPointerAllocator<unsigned __int64>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, WadingWaterData *>::RemoveAll();
template void NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::RemoveAll();
template bool NiTMapBase<NiTPointerAllocator<unsigned __int64>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, WadingWaterData *>::RemoveAt(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>);
template void BSTArray<NiPointer<TESWaterDisplacement>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<NiPointer<TESWaterNormals>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<NiPointer<TESWaterObject>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<NiPointer<TESWaterReflections>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template void NiTArray<bool, NiTMallocInterface<bool>>::SetAt(unsigned int, bool const &);
template void NiTMapBase<NiTPointerAllocator<unsigned __int64>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, WadingWaterData *>::SetAt(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, WadingWaterData *);
template void NiTMapBase<NiTPointerAllocator<unsigned __int64>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, WadingWaterData *>::SetValue(NiTMapItem<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, WadingWaterData *> *, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, WadingWaterData *);
template BSTArrayConstIterator<NiPointer<BSMultiBoundAABB>> BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<NiPointer<BSMultiBoundAABB>> BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>::end() const;
template TESWaterDisplacement * NiPointer<TESWaterDisplacement>::getPtr() const;
template TESWaterNormals * NiPointer<TESWaterNormals>::getPtr() const;
template TESWaterObject * NiPointer<TESWaterObject>::getPtr() const;
template TESWaterReflections * NiPointer<TESWaterReflections>::getPtr() const;

#ifdef BETAVERSION
template bool BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>::AppendTo<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>(BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator> &) const;
template BSGeometry * NiAssertCastHelper<BSGeometry, NiAVObject>(NiAVObject *);
template NiGeometry * NiAssertCastHelper<NiGeometry, NiAVObject>(NiAVObject *);
template NiPointer<TESWaterObject> const & BSTArray<NiPointer<TESWaterObject>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
#endif
