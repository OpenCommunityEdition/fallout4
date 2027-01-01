// The inline functions and templates of headers that the original's compiler wrote out for LocalMap.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstsingleton.h"
#include "bsmenu/bsscaleformmanager.h"
#include "bsshader/imagespaceeffect.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "shared/camera/tescamerastate.h"

template BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>::operator=(TESCameraState *);
template TESCameraState * BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>::operator->() const;
template TESCameraState * BSTSmartPointerIntrusiveRefCount<TESCameraState>::Acquire(TESCameraState *);
template ImageSpaceEffect *const & NiTArray<ImageSpaceEffect *, NiTMallocInterface<ImageSpaceEffect *>>::GetAt(unsigned int) const;
template BSScaleformManager & BSTSingletonSDM<BSScaleformManager, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSScaleformManager & BSTSingletonSDMBase<BSTSDMTraits<BSScaleformManager, BSTSingletonSDMOpStaticBuffer<BSScaleformManager>>>::QInstance();
template BSScaleformManager *& BSTSingletonSDMBase<BSTSDMTraits<BSScaleformManager, BSTSingletonSDMOpStaticBuffer<BSScaleformManager>>>::QInstancePtr();
template void BSTSmartPointerIntrusiveRefCount<TESCameraState>::Release(TESCameraState *);
