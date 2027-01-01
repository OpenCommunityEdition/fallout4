// The inline functions and templates of headers that the original's compiler wrote out for hknpProjectileGun.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpGunProjectile;
class __declspec(dllexport) hknpProjectileGun;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hksignalslots.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpprojectilegun.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkptrandint.h"
#include "havok/source/common/base/types/hksignalslots.h"
#include "havok/source/common/base/types/hksignalslots.hxx"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventdispatcher.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpevents.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpProjectileGun *, char const *);
template void hkArrayUtil::constructWithCopy<hknpGunProjectile *>(hknpGunProjectile **, int, hknpGunProjectile *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpGunProjectile *>(hknpGunProjectile **, int, hkTrait::TraitBool<1>);
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::Slot * hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::subscribe<hknpProjectileGun, void (hknpProjectileGun::*)(hknpEventHandlerInput const &, hknpEvent const &)>(hknpProjectileGun *, void (hknpProjectileGun::*)(hknpEventHandlerInput const &, hknpEvent const &), char const *);
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<hknpProjectileGun, void (hknpProjectileGun::*)(hknpEventHandlerInput const &, hknpEvent const &)>::MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpProjectileGun *, void (hknpProjectileGun::*)(hknpEventHandlerInput const &, hknpEvent const &), char const *);
template hkArray<hknpGunProjectile *, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hknpGunProjectile *>::hkArrayBase();
template hkFlags<hknpGunProjectile::Flags, unsigned char>::hkFlags(unsigned char);
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<hknpProjectileGun, void (hknpProjectileGun::*)(hknpEventHandlerInput const &, hknpEvent const &)>::~MemberSlot();
template hkArray<hknpGunProjectile *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hknpGunProjectile *>::~hkArrayBase();
template void * hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<hknpProjectileGun, void (hknpProjectileGun::*)(hknpEventHandlerInput const &, hknpEvent const &)>::operator new(unsigned __int64);
template void hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<hknpProjectileGun, void (hknpProjectileGun::*)(hknpEventHandlerInput const &, hknpEvent const &)>::operator delete(void *, unsigned __int64);
template hknpGunProjectile *& hkArrayBase<hknpGunProjectile *>::operator[](int);
template hknpGunProjectile *const & hkArrayBase<hknpGunProjectile *>::operator[](int) const;
template void hkArrayBase<hknpGunProjectile *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpGunProjectile *>::_pushBack(hkMemoryAllocator &, hknpGunProjectile *const &);
template void hkFlags<hknpGunProjectile::Flags, unsigned char>::andWith(unsigned char);
template void hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<hknpProjectileGun, void (hknpProjectileGun::*)(hknpEventHandlerInput const &, hknpEvent const &)>::call(hknpEventHandlerInput const &, hknpEvent const &);
template void hkArrayBase<hknpGunProjectile *>::clear();
template void hkArray<hknpGunProjectile *, hkContainerHeapAllocator>::clearAndDeallocate();
template unsigned char hkFlags<hknpGunProjectile::Flags, unsigned char>::get() const;
template int hkArrayBase<hknpGunProjectile *>::getCapacity() const;
template int hkArrayBase<hknpGunProjectile *>::getSize() const;
template unsigned int hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<hknpProjectileGun, void (hknpProjectileGun::*)(hknpEventHandlerInput const &, hknpEvent const &)>::matchMethod(void const *, int) const;
template void hkFlags<hknpGunProjectile::Flags, unsigned char>::orWith(unsigned char);
template void hkArray<hknpGunProjectile *, hkContainerHeapAllocator>::pushBack(hknpGunProjectile *const &);
template void hkArrayBase<hknpGunProjectile *>::removeAt(int);
