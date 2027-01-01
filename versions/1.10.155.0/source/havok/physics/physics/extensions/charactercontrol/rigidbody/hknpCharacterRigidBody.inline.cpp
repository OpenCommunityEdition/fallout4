// The inline functions and templates of headers that the original's compiler wrote out for hknpCharacterRigidBody.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpCharacterRigidBody;
class __declspec(dllexport) hkContactPoint;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/base/types/physics/contactpoint/hkcontactpoint.h"
#include "havok/common/internal/simplexsolver/hksimplexsolver.h"
#include "havok/physics/physics/collide/event/hknpcollideevents.h"
#include "havok/physics/physics/collide/narrowphase/hknpmanifold.h"
#include "havok/physics/physics/dynamics/world/hknpworldsignals.h"
#include "havok/physics/physics/extensions/charactercontrol/rigidbody/hknpcharacterrigidbody.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/base/types/physics/contactpoint/hkcontactpoint.h"
#include "havok/source/physics/physics/extensions/charactercontrol/rigidbody/hknpcharacterrigidbody.h"
#include "havok/source/physics/physics/extensions/charactercontrol/rigidbody/hknpcharacterrigidbodylistener.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template void hkArrayUtil::constructWithCopy<hknpCharacterRigidBody::ContactPointInfo>(hknpCharacterRigidBody::ContactPointInfo *, int, hknpCharacterRigidBody::ContactPointInfo const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpCharacterRigidBody::ContactPointInfo>(hknpCharacterRigidBody::ContactPointInfo *, int, hkTrait::TraitBool<0>);
template hknpCharacterRigidBody::ContactPointInfo const * hkAddByteOffsetConst<hknpCharacterRigidBody::ContactPointInfo>(hknpCharacterRigidBody::ContactPointInfo const *, __int64);
template hkArray<hknpCharacterRigidBody::ContactPointInfo, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::hkArrayBase();
template hkEnum<hknpCharacterRigidBody::ContactType, unsigned char>::hkEnum();
template hkRefPtr<hknpCharacterRigidBodyListener>::hkRefPtr();
template hkArray<hknpCharacterRigidBody::ContactPointInfo, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::~hkArrayBase();
template hkRefPtr<hknpCharacterRigidBodyListener>::~hkRefPtr();
template void hkEnum<hknpCharacterRigidBody::ContactType, unsigned char>::operator=(hknpCharacterRigidBody::ContactType);
template void hkRefPtr<hknpCharacterRigidBodyListener>::operator=(hknpCharacterRigidBodyListener *);
template hkBool hkEnum<hknpCharacterRigidBody::ContactType, unsigned char>::operator==(hknpCharacterRigidBody::ContactType) const;
template hkBool hkEnum<hknpCharacterRigidBody::ContactType, unsigned char>::operator!=(hknpCharacterRigidBody::ContactType) const;
template hknpCharacterRigidBody::ContactPointInfo & hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::operator[](int);
template hknpCharacterRigidBody::ContactPointInfo const & hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::operator[](int) const;
template hknpCharacterRigidBodyListener * hkRefPtr<hknpCharacterRigidBodyListener>::operator->() const;
template void hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template hkSurfaceConstraintInfo & hkArrayBase<hkSurfaceConstraintInfo>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::_pushBack(hkMemoryAllocator &, hknpCharacterRigidBody::ContactPointInfo const &);
template hkResult hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::clear();
template void hkArray<hknpCharacterRigidBody::ContactPointInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template hkSurfaceConstraintInfo & hkArray<hkSurfaceConstraintInfo, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::getCapacity() const;
template int hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::getSize() const;
template hkBool hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::isEmpty() const;
template void hkArray<hknpCharacterRigidBody::ContactPointInfo, hkContainerHeapAllocator>::pushBack(hknpCharacterRigidBody::ContactPointInfo const &);
template hkResult hkArray<hknpCharacterRigidBody::ContactPointInfo, hkContainerHeapAllocator>::reserve(int);
template hknpCharacterRigidBodyListener * hkRefPtr<hknpCharacterRigidBodyListener>::val() const;
