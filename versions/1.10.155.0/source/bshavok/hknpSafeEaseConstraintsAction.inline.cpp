// The inline functions and templates of headers that the original's compiler wrote out for hknpSafeEaseConstraintsAction.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpSafeEaseConstraintsAction;

#include "bshavok/bhkconvert.h"
#include "bshavok/hknpsafeeaseconstraintsaction.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkptrandint.h"
#include "havok/source/common/base/types/hksignalslots.h"
#include "havok/source/common/base/types/hksignalslots.hxx"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintid.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"

template hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpSafeEaseConstraintsAction *, char const *);
template hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::Slot * hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::subscribe<hknpSafeEaseConstraintsAction, void (hknpSafeEaseConstraintsAction::*)(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>)>(hknpSafeEaseConstraintsAction *, void (hknpSafeEaseConstraintsAction::*)(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>), char const *);
template hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::MemberSlot<hknpSafeEaseConstraintsAction, void (hknpSafeEaseConstraintsAction::*)(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>)>::MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpSafeEaseConstraintsAction *, void (hknpSafeEaseConstraintsAction::*)(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>), char const *);
template hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::MemberSlot<hknpSafeEaseConstraintsAction, void (hknpSafeEaseConstraintsAction::*)(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>)>::~MemberSlot();
template void * hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::MemberSlot<hknpSafeEaseConstraintsAction, void (hknpSafeEaseConstraintsAction::*)(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>)>::operator new(unsigned __int64);
template void hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::MemberSlot<hknpSafeEaseConstraintsAction, void (hknpSafeEaseConstraintsAction::*)(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>)>::operator delete(void *, unsigned __int64);
template void hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::MemberSlot<hknpSafeEaseConstraintsAction, void (hknpSafeEaseConstraintsAction::*)(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>)>::call(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>);
template int hkArrayBase<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::indexOf(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> const &, int, int) const;
template unsigned int hkSignal2<hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::MemberSlot<hknpSafeEaseConstraintsAction, void (hknpSafeEaseConstraintsAction::*)(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>)>::matchMethod(void const *, int) const;
