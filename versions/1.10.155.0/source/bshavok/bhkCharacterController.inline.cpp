// The inline functions and templates of headers that the original's compiler wrote out for bhkCharacterController.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkcharactercontroller.local.h"
#include "bshavok/bhkcharacterstate.h"
#include "bshavok/bhknpcollisionobject.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/relarray/hkrelarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/custom/collide/shape/material/hknpbsmaterial.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharacterstatemanager.h"

template unsigned int BSTArray<NiPointer<bhkNPCollisionObject>, BSScrapArrayAllocator>::Add<bhkNPCollisionObject *>(bhkNPCollisionObject *);
template unsigned int BSCRC32::CRC<bhkNPCollisionObject *>(bhkNPCollisionObject *const &, unsigned int);
template unsigned int BSCRC32::CRC<bhkNPCollisionObject *>(bhkNPCollisionObject *const &, unsigned int, BSIntToType<8>);
template void BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>::ConstructItems<NiPointer<bhkNPCollisionObject> const &>(unsigned int, unsigned int, NiPointer<bhkNPCollisionObject> const &);
template void BSTArray<NiPointer<bhkNPCollisionObject>, BSScrapArrayAllocator>::ConstructItems<bhkNPCollisionObject *>(unsigned int, unsigned int, bhkNPCollisionObject *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &) const;
template void hkArrayUtil::constructWithCopy<hknpBSMaterial>(hknpBSMaterial *, int, hknpBSMaterial const &, hkTrait::TraitBool<0>);
template hknpBSMaterial const * hkAddByteOffsetConst<hknpBSMaterial>(hknpBSMaterial const *, __int64);
template BSScrapArray<NiPointer<bhkNPCollisionObject>>::BSScrapArray();
template BSTArray<NiPointer<bhkNPCollisionObject>, BSScrapArrayAllocator>::BSTArray();
template BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>::BSTScatterTableDefaultHashPolicy();
template BSTSingletonSDM<bhkCharacterControllerShapeManager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<bhkCharacterControllerShapeManager, BSTSingletonSDMOpStaticBuffer<bhkCharacterControllerShapeManager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<bhkCharacterControllerShapeManager>::BSTSingletonSDMOpStaticBuffer();
template hkRefPtr<bhkCharacterState>::hkRefPtr();
template hkRefPtr<hknpCharacterStateManager>::hkRefPtr(hknpCharacterStateManager *);
template BSTArray<NiPointer<bhkNPCollisionObject>, BSScrapArrayAllocator>::~BSTArray();
template BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>::~BSTScatterTableDefaultHashPolicy();
template BSTSingletonSDM<bhkCharacterControllerShapeManager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<bhkCharacterControllerShapeManager, BSTSingletonSDMOpStaticBuffer<bhkCharacterControllerShapeManager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<bhkCharacterControllerShapeManager>::~BSTSingletonSDMOpStaticBuffer();
template hkRefPtr<bhkCharacterState>::~hkRefPtr();
template hkRefPtr<hknpCharacterStateManager>::~hkRefPtr();
template void hkRefPtr<hknpCharacterStateManager>::operator=(hknpCharacterStateManager *);
template NiPointer<NiAVObject> & BSTArray<NiPointer<NiAVObject>, BSScrapArrayAllocator>::operator[](unsigned int);
template NiPointer<bhkNPCollisionObject> & BSTArray<NiPointer<bhkNPCollisionObject>, BSScrapArrayAllocator>::operator[](unsigned int);
template unsigned char & hkRelArray<unsigned char>::operator[](int);
template unsigned int BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>::Add(NiPointer<bhkNPCollisionObject> const &);
