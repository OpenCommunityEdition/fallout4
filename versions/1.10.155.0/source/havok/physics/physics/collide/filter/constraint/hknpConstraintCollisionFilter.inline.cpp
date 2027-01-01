// The inline functions and templates of headers that the original's compiler wrote out for hknpConstraintCollisionFilter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpConstraintCollisionFilter;

#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hksignalslots.h"
#include "havok/physics/physics/collide/filter/constraint/hknpconstraintcollisionfilter.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkptrandint.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/base/types/hksignalslots.h"
#include "havok/source/common/base/types/hksignalslots.hxx"
#include "havok/source/physics/physics/collide/filter/hknpcollisionfilter.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintid.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"

template hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpConstraintCollisionFilter *, char const *);
template hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::Slot * hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::subscribe<hknpConstraintCollisionFilter, void (hknpConstraintCollisionFilter::*)(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>)>(hknpConstraintCollisionFilter *, void (hknpConstraintCollisionFilter::*)(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>), char const *);
template hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::MemberSlot<hknpConstraintCollisionFilter, void (hknpConstraintCollisionFilter::*)(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>)>::MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpConstraintCollisionFilter *, void (hknpConstraintCollisionFilter::*)(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>), char const *);
template hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::MemberSlot<hknpConstraintCollisionFilter, void (hknpConstraintCollisionFilter::*)(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>)>::~MemberSlot();
template hkRefPtr<hknpCollisionFilter const>::~hkRefPtr();
template hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::Slot::~Slot();
template void * hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::MemberSlot<hknpConstraintCollisionFilter, void (hknpConstraintCollisionFilter::*)(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>)>::operator new(unsigned __int64);
template void hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::MemberSlot<hknpConstraintCollisionFilter, void (hknpConstraintCollisionFilter::*)(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>)>::operator delete(void *, unsigned __int64);
template void hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::Slot::operator delete(void *, unsigned __int64);
template void hkEnum<hknpCollisionFilter::Type, unsigned char>::operator=(hknpCollisionFilter::Type);
template void hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::MemberSlot<hknpConstraintCollisionFilter, void (hknpConstraintCollisionFilter::*)(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>)>::call(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>);
template unsigned int hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::MemberSlot<hknpConstraintCollisionFilter, void (hknpConstraintCollisionFilter::*)(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>)>::matchMethod(void const *, int) const;
