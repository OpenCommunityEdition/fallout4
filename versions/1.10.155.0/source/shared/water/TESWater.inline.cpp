// The inline functions and templates of headers that the original's compiler wrote out for TESWater.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bsshader/shaders/bswatershadermaterial.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "shared/water/bgswateraudio.h"
#include "shared/water/teswater.h"

template void BSTArray<NiPoint2, BSTArrayHeapAllocator>::ConstructItems<NiPoint2 const &>(unsigned int, unsigned int, NiPoint2 const &);
template BSTSingletonSDM<TESWaterSystem, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<TESWaterSystem, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<TESWaterSystem, BSTSingletonSDMOpStaticBuffer<TESWaterSystem>>>::BSTSingletonSDMBase<BSTSDMTraits<TESWaterSystem, BSTSingletonSDMOpStaticBuffer<TESWaterSystem>>>();
template BSTSingletonSDMOpStaticBuffer<TESWaterSystem>::BSTSingletonSDMOpStaticBuffer<TESWaterSystem>();
template BSTSmartPointer<BSWaterShaderMaterial, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<BSWaterShaderMaterial, BSTSmartPointerIntrusiveRefCount>();
template BSTSingletonSDM<TESWaterSystem, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<TESWaterSystem, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<TESWaterSystem, BSTSingletonSDMOpStaticBuffer<TESWaterSystem>>>::~BSTSingletonSDMBase<BSTSDMTraits<TESWaterSystem, BSTSingletonSDMOpStaticBuffer<TESWaterSystem>>>();
template BSTSingletonSDMOpStaticBuffer<TESWaterSystem>::~BSTSingletonSDMOpStaticBuffer<TESWaterSystem>();
template BSTSmartPointer<BSWaterShaderMaterial, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BSWaterShaderMaterial, BSTSmartPointerIntrusiveRefCount>();
template BSTSmartPointer<BSWaterShaderMaterial, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSWaterShaderMaterial, BSTSmartPointerIntrusiveRefCount>::operator=(BSWaterShaderMaterial *);
template bool BSTSmartPointer<BSWaterShaderMaterial, BSTSmartPointerIntrusiveRefCount>::operator!() const;
template BSWaterShaderMaterial * BSTSmartPointer<BSWaterShaderMaterial, BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSWaterShaderMaterial * BSTSmartPointerIntrusiveRefCount<BSWaterShaderMaterial>::Acquire(BSWaterShaderMaterial *);
template unsigned int BSTArray<NiPoint2, BSTArrayHeapAllocator>::Add(NiPoint2 const &);
template unsigned int BSTArray<NiPoint2, BSTArrayHeapAllocator>::AddUninitialized();
template BGSWaterAudio * BSTSingletonSDMOpStaticBuffer<BGSWaterAudio>::Create();
template void BSTSingletonSDMOpStaticBuffer<BGSWaterAudio>::Destroy(BGSWaterAudio *);
template void BSTSingletonSDM<BGSWaterAudio, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSWaterAudio, BSTSingletonSDMOpStaticBuffer<BGSWaterAudio>>>::InitSDM();
template void BSTSingletonSDM<BGSWaterAudio, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSWaterAudio, BSTSingletonSDMOpStaticBuffer<BGSWaterAudio>>>::KillSDM();
template void * BSTSingletonSDMOpStaticBuffer<BGSWaterAudio>::QBuffer();
template bool BSTSingletonSDMBase<BSTSDMTraits<TESWaterSystem, BSTSingletonSDMOpStaticBuffer<TESWaterSystem>>>::QInitialized();
template BGSWaterAudio & BSTSingletonSDM<BGSWaterAudio, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BGSWaterAudio & BSTSingletonSDMBase<BSTSDMTraits<BGSWaterAudio, BSTSingletonSDMOpStaticBuffer<BGSWaterAudio>>>::QInstance();
template void BSTSmartPointerIntrusiveRefCount<BSWaterShaderMaterial>::Release(BSWaterShaderMaterial *);
template void NiTArray<bool, NiTMallocInterface<bool>>::SetAt(unsigned int, bool const &);
