// The inline functions and templates of headers that the original's compiler wrote out for hknpFirstPersonGun.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpFirstPersonGun;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpfirstpersongun.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template void hkArrayUtil::destruct<hknpFirstPersonGunBulletListener *>(hknpFirstPersonGunBulletListener **, int, hkTrait::TraitBool<1>);
template hkArray<hknpFirstPersonGunBulletListener *, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hknpFirstPersonGunBulletListener *>::hkArrayBase();
template hkEnum<hknpFirstPersonGun::KeyboardKey, unsigned char>::hkEnum(hknpFirstPersonGun::KeyboardKey);
template hkEnum<hknpFirstPersonGun::KeyboardKey, unsigned char>::hkEnum();
template hkEnum<hknpFirstPersonGun::Type, unsigned char>::hkEnum(hknpFirstPersonGun::Type);
template hkEnum<hknpFirstPersonGun::Type, unsigned char>::hkEnum();
template hkArray<hknpFirstPersonGunBulletListener *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hknpFirstPersonGunBulletListener *>::~hkArrayBase();
template void hkArrayBase<hknpFirstPersonGunBulletListener *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpFirstPersonGunBulletListener *>::clear();
template void hkArray<hknpFirstPersonGunBulletListener *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hknpFirstPersonGunBulletListener *>::getCapacity() const;
