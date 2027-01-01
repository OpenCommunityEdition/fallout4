// The inline functions and templates of headers that the original's compiler wrote out for PlayerCamera.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) AutoVanityState;
class __declspec(dllexport) BleedoutCameraState;
class __declspec(dllexport) FirstPersonState;
class __declspec(dllexport) FreeCameraState;
class __declspec(dllexport) FurnitureCameraState;
class __declspec(dllexport) IronSightsState;
class __declspec(dllexport) PlayerCameraTransitionState;
class __declspec(dllexport) ThirdPersonState;
class __declspec(dllexport) DialogueCameraState;
class __declspec(dllexport) PlayerCharacter;
class __declspec(dllexport) PlayerCamera;
class __declspec(dllexport) TweenMenuCameraState;
class __declspec(dllexport) hknpWorld;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhkworld.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aiprocess.h"
#include "game/ai/camera/autovanitystate.h"
#include "game/ai/camera/bleedoutcamerastate.h"
#include "game/ai/camera/dialoguecamerastate.h"
#include "game/ai/camera/firstpersonstate.h"
#include "game/ai/camera/freecamerastate.h"
#include "game/ai/camera/furniturecamerastate.h"
#include "game/ai/camera/ironsightsstate.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/camera/playercameratransitionstate.h"
#include "game/ai/camera/thirdpersonstate.h"
#include "game/ai/camera/tweenmenucamerastate.h"
#include "game/ai/playercharacter.h"
#include "havok/physics/physics/dynamics/body/hknpbodyqualitylibrary.h"
#include "havok/physics/physics/dynamics/world/commands/hknpinternalcommands.h"
#include "havok/source/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h"
#include "havok/source/physics/physics/dynamics/material/hknpmateriallibrary.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertieslibrary.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolvervelocity.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventdispatcher.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "shared/camera/tescamerastate.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/lipsynchanimdb.h"
#ifdef BETAVERSION
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotioncinfo.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(ThirdPersonState *);
template bool BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>::operator==<BleedoutCameraState>(BleedoutCameraState const *) const;
template bool BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>::operator==<FurnitureCameraState>(FurnitureCameraState const *) const;
template bool BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>::operator==<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template bool BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>::operator==<ThirdPersonState>(ThirdPersonState const *) const;
template bool operator==<ThirdPersonState>(ThirdPersonState const *, BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int BSTArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>>::Add<TESCameraState *>(TESCameraState *);
template void BSTArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>>::ConstructItems<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount> const &>(unsigned int, unsigned int, BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>>::ConstructItems<TESCameraState *>(unsigned int, unsigned int, TESCameraState *);
template unsigned int Find<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BleedoutCameraState *>, BSTSmallArrayHeapAllocator<104>, BleedoutCameraState *>(BSTArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>> const &, BleedoutCameraState *const &, unsigned int, ArrayEqualFunctor<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BleedoutCameraState *> const &);
template unsigned int Find<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, FurnitureCameraState *>, BSTSmallArrayHeapAllocator<104>, FurnitureCameraState *>(BSTArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>> const &, FurnitureCameraState *const &, unsigned int, ArrayEqualFunctor<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, FurnitureCameraState *> const &);
template unsigned int Find<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, FurnitureCameraState const *>, BSTSmallArrayHeapAllocator<104>, FurnitureCameraState const *>(BSTArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>> const &, FurnitureCameraState const *const &, unsigned int, ArrayEqualFunctor<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, FurnitureCameraState const *> const &);
template unsigned int Find<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>, BleedoutCameraState *>(BSTArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>> const &, BleedoutCameraState *const &);
template unsigned int Find<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>, FurnitureCameraState *>(BSTArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>> const &, FurnitureCameraState *const &);
template unsigned int Find<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>, FurnitureCameraState const *>(BSTArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>> const &, FurnitureCameraState const *const &);
template BSTArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>>::BSTArray();
template BSTArrayConstIterator<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount> const *);
template BSTArrayIterator<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount> *);
template BSTSingletonSDM<PlayerCamera, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<PlayerCamera, BSTSingletonSDMOpStaticBuffer<PlayerCamera>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<PlayerCamera>::BSTSingletonSDMOpStaticBuffer();
template BSTSmallArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, 13>::BSTSmallArray();
template BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(TESCameraState *);
template BSTArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>>::~BSTArray();
template BSTArrayConstIterator<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayIterator();
template BSTSingletonSDM<PlayerCamera, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<PlayerCamera, BSTSingletonSDMOpStaticBuffer<PlayerCamera>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<PlayerCamera>::~BSTSingletonSDMOpStaticBuffer();
template void hkRefPtr<hknpBSWorld>::operator=(hknpBSWorld *);
template void hkRefPtr<hknpShape>::operator=(hknpShape *);
template bool BSTArrayConstIterator<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>>::operator!=(BSTArrayConstIterator<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>> const &) const;
template bool BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>::operator!=(TESCameraState const *) const;
template BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount> & BSTArrayIterator<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>>::operator*() const;
template BSTArrayIterator<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>> & BSTArrayIterator<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>>::operator++();
template bool ArrayEqualFunctor<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BleedoutCameraState *>::operator()(BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount> const &, BleedoutCameraState *const &) const;
template bool ArrayEqualFunctor<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, FurnitureCameraState *>::operator()(BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount> const &, FurnitureCameraState *const &) const;
template bool ArrayEqualFunctor<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, FurnitureCameraState const *>::operator()(BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount> const &, FurnitureCameraState const *const &) const;
template ThirdPersonState * BSTSmartPointerIntrusiveRefCount<ThirdPersonState>::Acquire(ThirdPersonState *);
template unsigned int BSTArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>>::Add(BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int BSTArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>>::AddUninitialized();
template void BSTArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>>::Clear(bool);
template void BSTArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>>::DestructItems(unsigned int, unsigned int);
template BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount> & BSTArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>>::GetLast();
template void BSTArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>>::Remove(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>>::RemoveLast();
template BSTArrayIterator<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>>::begin();
template BSTArrayIterator<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104>>::end();

#ifdef BETAVERSION
template struct Emit<hknpBodyId (hknpWorld::*)(const hknpBodyCinfo &, const hknpMotionCinfo &, hknpWorld::AdditionMode, hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char>), &hknpWorld::createDynamicBody>;
#endif
