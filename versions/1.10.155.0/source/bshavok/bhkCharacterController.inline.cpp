// The inline functions and templates of headers that the original's compiler wrote out for bhkCharacterController.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) bhkCharacterState;
class __declspec(dllexport) bhkCharacterStateClimbing;
class __declspec(dllexport) bhkCharacterStateFlying;
class __declspec(dllexport) bhkQuadOrientationController;
class __declspec(dllexport) hknpCharacterState;
class __declspec(dllexport) hknpCharacterStateManager;
class __declspec(dllexport) bhkICharOrientationController;
class __declspec(dllexport) bhkWorld;
class __declspec(dllexport) hknpWorld;
class __declspec(dllexport) hknpCharacterContext;
#ifdef BETAVERSION
class __declspec(dllexport) hknpConvexPolytopeShape;
#endif

#include <xmmintrin.h>
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkbipedorientationcontroller.h"
#include "bshavok/bhkcharactercontroller.local.h"
#include "bshavok/bhkcharacterstate.h"
#include "bshavok/bhkcharacterstateclimbing.h"
#include "bshavok/bhkcharacterstateflying.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhkicharorientationcontroller.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkquadorientationcontroller.h"
#include "bshavok/bhkworld.h"
#include "bsmain/bsnodevisitation.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/gamebryoenums.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/dynamics/body/hknpbodyqualitylibrary.h"
#include "havok/physics/physics/dynamics/world/commands/hknpinternalcommands.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/source/common/base/container/relarray/hkrelarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/custom/collide/shape/material/hknpbsmaterial.h"
#include "havok/source/physics/physics/collide/query/dispatcher/hknpcollisionquerydispatcher.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/hknpshapeinstance.h"
#include "havok/source/physics/physics/collide/shape/convex/capsule/hknpcapsuleshape.h"
#include "havok/source/physics/physics/collide/shape/convex/hknpconvexshape.h"
#include "havok/source/physics/physics/collide/shape/convex/polytope/hknpconvexpolytopeshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/material/hknpmateriallibrary.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertieslibrary.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolvervelocity.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventdispatcher.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharactercontext.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharacterstate.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharacterstatemanager.h"
#ifdef BETAVERSION
#include "havok/source/common/base/container/commandstream/hkcommandstream.h"
#endif

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
int (*phkMath_clamp_int_int_int)(int, int, int) = &hkMath::clamp<int, int, int>;
template unsigned int BSTArray<NiPointer<bhkNPCollisionObject>, BSScrapArrayAllocator>::Add<bhkNPCollisionObject *>(bhkNPCollisionObject *);
template unsigned int BSCRC32::CRC<bhkNPCollisionObject *>(bhkNPCollisionObject *const &, unsigned int);
template unsigned int BSCRC32::CRC<bhkNPCollisionObject *>(bhkNPCollisionObject *const &, unsigned int, BSIntToType<8>);
template void BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>::ConstructItems<NiPointer<bhkNPCollisionObject> const &>(unsigned int, unsigned int, NiPointer<bhkNPCollisionObject> const &);
template void BSTArray<NiPointer<bhkNPCollisionObject>, BSScrapArrayAllocator>::ConstructItems<bhkNPCollisionObject *>(unsigned int, unsigned int, bhkNPCollisionObject *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &) const;
template BSVisit::BSVisitControl BSVisit::TraverseScenegraphNPCollision<FindCharacterWorldObjFunctor>(NiAVObject *, FindCharacterWorldObjFunctor &);
template void hkArrayUtil::constructWithCopy<hknpBSMaterial>(hknpBSMaterial *, int, hknpBSMaterial const &, hkTrait::TraitBool<0>);
template hknpBSMaterial const * hkAddByteOffsetConst<hknpBSMaterial>(hknpBSMaterial const *, __int64);
template void hknpWorld::setBodyProperty<void *>(hknpBodyId, unsigned short, void *const &);
template BSScrapArray<hknpBody const *>::BSScrapArray(unsigned int);
template BSScrapArray<NiPointer<bhkNPCollisionObject>>::BSScrapArray();
template BSTArray<hknpBody const *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<NiPointer<bhkNPCollisionObject>, BSScrapArrayAllocator>::BSTArray();
template BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>::BSTScatterTableDefaultHashPolicy();
template BSTSingletonSDM<bhkCharacterControllerShapeManager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<bhkCharacterControllerShapeManager, BSTSingletonSDMOpStaticBuffer<bhkCharacterControllerShapeManager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<bhkCharacterControllerShapeManager>::BSTSingletonSDMOpStaticBuffer();
template hkRefPtr<bhkCharacterState>::hkRefPtr();
template hkRefPtr<hknpCapsuleShape>::hkRefPtr();
template hkRefPtr<hknpCharacterStateManager>::hkRefPtr(hknpCharacterStateManager *);
template hkRefPtr<hknpConvexShape>::hkRefPtr();
template BSTArray<hknpBody const *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<NiPointer<bhkNPCollisionObject>, BSScrapArrayAllocator>::~BSTArray();
template BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>::~BSTScatterTableDefaultHashPolicy();
template BSTSingletonSDM<bhkCharacterControllerShapeManager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<bhkCharacterControllerShapeManager, BSTSingletonSDMOpStaticBuffer<bhkCharacterControllerShapeManager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<bhkCharacterControllerShapeManager>::~BSTSingletonSDMOpStaticBuffer();
template hkRefPtr<bhkCharacterState>::~hkRefPtr();
template hkRefPtr<hknpCapsuleShape>::~hkRefPtr();
template hkRefPtr<hknpCharacterStateManager>::~hkRefPtr();
template hkRefPtr<hknpConvexShape>::~hkRefPtr();
template void hkRefPtr<hknpCapsuleShape>::operator=(hknpCapsuleShape *);
template void hkRefPtr<hknpCharacterStateManager>::operator=(hknpCharacterStateManager *);
template void hkRefPtr<hknpConvexShape>::operator=(hknpConvexShape *);
template void hkRefPtr<hknpShape>::operator=(hkRefPtr<hknpShape> const &);
template hknpBody const *& BSTArray<hknpBody const *, BSScrapArrayAllocator>::operator[](unsigned int);
template NiPointer<NiAVObject> & BSTArray<NiPointer<NiAVObject>, BSScrapArrayAllocator>::operator[](unsigned int);
template NiPointer<bhkNPCollisionObject> & BSTArray<NiPointer<bhkNPCollisionObject>, BSScrapArrayAllocator>::operator[](unsigned int);
template hknpShapeInstance & hkArrayBase<hknpShapeInstance>::operator[](int);
template unsigned char & hkRelArray<unsigned char>::operator[](int);
template hknpConvexPolytopeShape::Face & hkRelArray<hknpConvexPolytopeShape::Face>::operator[](int);
template hkVector4f & hkRelArray<hkVector4f>::operator[](int);
template hknpShape const * hkRefPtr<hknpShape const>::operator->() const;
template unsigned int BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>::Add(NiPointer<bhkNPCollisionObject> const &);
template unsigned int BSTArray<NiPointer<bhkNPCollisionObject>, BSScrapArrayAllocator>::AddUninitialized();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<unsigned int, float, BSTDefaultScatterTable<unsigned int, float>>>::Begin();
template void BSTArray<hknpBody const *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<NiPointer<bhkNPCollisionObject>, BSScrapArrayAllocator>::Clear(bool);
template bhkCharacterControllerShapeManager * BSTSingletonSDMOpStaticBuffer<bhkCharacterControllerShapeManager>::Create();
template void BSTSingletonSDMOpStaticBuffer<bhkCharacterControllerShapeManager>::Destroy(bhkCharacterControllerShapeManager *);
template void BSTArray<hknpBody const *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<bhkNPCollisionObject>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<unsigned int, float, BSTDefaultScatterTable<unsigned int, float>>>::End();
template void BSTHashMapBase<BSTHashMapTraits<unsigned int, float, BSTDefaultScatterTable<unsigned int, float>>>::GetAt(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, unsigned int &, float &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, unsigned int &, float &) const;
template unsigned int BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>::Hash(bhkNPCollisionObject *const &) const;
template void BSTSingletonSDM<bhkCharacterControllerShapeManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<bhkCharacterControllerShapeManager, BSTSingletonSDMOpStaticBuffer<bhkCharacterControllerShapeManager>>>::InitSDM();
template bool BSTArray<hknpBody const *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTSingletonSDM<bhkCharacterControllerShapeManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<bhkCharacterControllerShapeManager, BSTSingletonSDMOpStaticBuffer<bhkCharacterControllerShapeManager>>>::KillSDM();
template void * BSTSingletonSDMOpStaticBuffer<bhkCharacterControllerShapeManager>::QBuffer();
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, float, BSTDefaultScatterTable<unsigned int, float>>>::QContainsKey(unsigned int const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKey(BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKeyImpl(unsigned int const &) const;
template bhkBipedOrientationController & BSTSingletonSDM<bhkBipedOrientationController, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template bhkCharacterControllerShapeManager & BSTSingletonSDM<bhkCharacterControllerShapeManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template bhkBipedOrientationController & BSTSingletonSDMBase<BSTSDMTraits<bhkBipedOrientationController, BSTSingletonSDMOpStaticBuffer<bhkBipedOrientationController>>>::QInstance();
template bhkCharacterControllerShapeManager & BSTSingletonSDMBase<BSTSDMTraits<bhkCharacterControllerShapeManager, BSTSingletonSDMOpStaticBuffer<bhkCharacterControllerShapeManager>>>::QInstance();
template bhkCharacterControllerShapeManager *& BSTSingletonSDMBase<BSTSDMTraits<bhkCharacterControllerShapeManager, BSTSingletonSDMOpStaticBuffer<bhkCharacterControllerShapeManager>>>::QInstancePtr();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<unsigned int, float, BSTDefaultScatterTable<unsigned int, float>>>::RemoveAt(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const &);
template bool BSTArray<NiPointer<bhkNPCollisionObject>, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template void BSTHashMapBase<BSTHashMapTraits<unsigned int, float, BSTDefaultScatterTable<unsigned int, float>>>::SetValue(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const &, float const &);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetValueImpl(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const &, float const &);
template void hkArrayBase<hknpBSMaterial>::_pushBack(hkMemoryAllocator &, hknpBSMaterial const &);
template hkResult hkArrayBase<hknpShapeInstance>::_reserve(hkMemoryAllocator &, int);
template bhkNPCollisionObject * NiPointer<bhkNPCollisionObject>::getPtr() const;
template void hkArray<hknpBSMaterial, hkContainerHeapAllocator>::pushBack(hknpBSMaterial const &);
template void hkRefPtr<bhkCharacterState>::setAndDontIncrementRefCount(bhkCharacterState *);
template bhkCharacterState * hkRefPtr<bhkCharacterState>::val() const;
template hknpCapsuleShape * hkRefPtr<hknpCapsuleShape>::val() const;
template hknpCharacterStateManager * hkRefPtr<hknpCharacterStateManager>::val() const;
template hknpConvexShape * hkRefPtr<hknpConvexShape>::val() const;
