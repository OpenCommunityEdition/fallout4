// The inline functions and templates of headers that the original's compiler wrote out for TESWater.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiFrustumPlanes;
class __declspec(dllexport) NiFogProperty;
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) Main;
class __declspec(dllexport) BSPortal;
class __declspec(dllexport) TESWaterForm;
class __declspec(dllexport) BSPortalSharedNode;
class __declspec(dllexport) BSCompoundFrustum;
class __declspec(dllexport) NiPlane;
class __declspec(dllexport) BSCubeMapCamera;
class __declspec(dllexport) BSSpinLock;

#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bscompoundfrustum.h"
#include "bsmain/bsmultiboundaabb.h"
#include "bsmain/bsportal.h"
#include "bsshader/bscubemapcamera.h"
#include "bsshader/shaders/bswatershadermaterial.h"
#include "bssystem/bstsmartpointer.h"
#include "game/misc/main.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nifogproperty.h"
#include "gamebryo/corelibs/nimain/nifrustumplanes.h"
#include "gamebryo/corelibs/nimain/niplane.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "shared/tesforms/world/teswaterform.h"
#include "shared/water/bgswateraudio.h"

template void BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>::ConstructItems<NiPointer<BSMultiBoundAABB> const &>(unsigned int, unsigned int, NiPointer<BSMultiBoundAABB> const &);
template void BSTArray<NiPoint2, BSTArrayHeapAllocator>::ConstructItems<NiPoint2 const &>(unsigned int, unsigned int, NiPoint2 const &);
template BSTArrayConstIterator<NiPointer<BSMultiBoundAABB>>::BSTArrayConstIterator(NiPointer<BSMultiBoundAABB> const *);
template BSTSmartPointer<BSWaterShaderMaterial, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<BSWaterShaderMaterial, BSTSmartPointerIntrusiveRefCount>();
template NiPointer<BSCubeMapCamera>::NiPointer<BSCubeMapCamera>();
template NiPointer<BSMultiBoundAABB>::NiPointer(NiPointer<BSMultiBoundAABB> const &);
template BSTArrayConstIterator<NiPointer<BSMultiBoundAABB>>::~BSTArrayConstIterator<NiPointer<BSMultiBoundAABB>>();
template BSTSmartPointer<BSWaterShaderMaterial, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BSWaterShaderMaterial, BSTSmartPointerIntrusiveRefCount>();
template NiPointer<BSCubeMapCamera>::~NiPointer<BSCubeMapCamera>();
template BSTSmartPointer<BSWaterShaderMaterial, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSWaterShaderMaterial, BSTSmartPointerIntrusiveRefCount>::operator=(BSWaterShaderMaterial *);
template NiPointer<BSCubeMapCamera> & NiPointer<BSCubeMapCamera>::operator=(BSCubeMapCamera *);
template bool BSTSmartPointer<BSWaterShaderMaterial, BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTArrayConstIterator<NiPointer<BSMultiBoundAABB>>::operator!=(BSTArrayConstIterator<NiPointer<BSMultiBoundAABB>> const &) const;
template NiPointer<BSMultiBoundAABB> & BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSWaterShaderMaterial * BSTSmartPointer<BSWaterShaderMaterial, BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSCubeMapCamera * NiPointer<BSCubeMapCamera>::operator->() const;
template NiPointer<BSMultiBoundAABB> const & BSTArrayConstIterator<NiPointer<BSMultiBoundAABB>>::operator*() const;
template BSTArrayConstIterator<NiPointer<BSMultiBoundAABB>> & BSTArrayConstIterator<NiPointer<BSMultiBoundAABB>>::operator++();
template BSWaterShaderMaterial * BSTSmartPointerIntrusiveRefCount<BSWaterShaderMaterial>::Acquire(BSWaterShaderMaterial *);
template BSCubeMapCamera * NiPointer<BSCubeMapCamera>::Acquire(BSCubeMapCamera *);
template unsigned int BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>::Add(NiPointer<BSMultiBoundAABB> const &);
template unsigned int BSTArray<NiPoint2, BSTArrayHeapAllocator>::Add(NiPoint2 const &);
template unsigned int BSTArray<NiPoint2, BSTArrayHeapAllocator>::AddUninitialized();
template BGSWaterAudio * BSTSingletonSDMOpStaticBuffer<BGSWaterAudio>::Create();
template void BSTSingletonSDMOpStaticBuffer<BGSWaterAudio>::Destroy(BGSWaterAudio *);
template void BSTSingletonSDM<BGSWaterAudio, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSWaterAudio, BSTSingletonSDMOpStaticBuffer<BGSWaterAudio>>>::InitSDM();
template void BSTSingletonSDM<BGSWaterAudio, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSWaterAudio, BSTSingletonSDMOpStaticBuffer<BGSWaterAudio>>>::KillSDM();
template unsigned int BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>::QAllocSize() const;
template void * BSTSingletonSDMOpStaticBuffer<BGSWaterAudio>::QBuffer();
template BGSWaterAudio & BSTSingletonSDM<BGSWaterAudio, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BGSWaterAudio & BSTSingletonSDMBase<BSTSDMTraits<BGSWaterAudio, BSTSingletonSDMOpStaticBuffer<BGSWaterAudio>>>::QInstance();
template void BSTSmartPointerIntrusiveRefCount<BSWaterShaderMaterial>::Release(BSWaterShaderMaterial *);
template void NiPointer<BSCubeMapCamera>::Release(BSCubeMapCamera *);
template bool BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template void NiTArray<bool, NiTMallocInterface<bool>>::SetAt(unsigned int, bool const &);
template BSTArrayConstIterator<NiPointer<BSMultiBoundAABB>> BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<NiPointer<BSMultiBoundAABB>> BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>::end() const;
