// The inline functions and templates of headers that the original's compiler wrote out for hknpConstraintViewer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpConstraintViewer;
class __declspec(dllexport) hknpViewer;

#include "havok/common/base/types/hksignalslots.h"
#include "havok/physics/physics/dynamics/world/hknpworldsignals.h"
#include "havok/physics/physics/extensions/viewers/hknpviewer.h"
#include "havok/source/common/base/types/hkptrandint.h"
#include "havok/source/common/base/types/hksignalslots.h"
#include "havok/source/common/base/types/hksignalslots.hxx"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraint.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"

template hkSignal2<hknpWorld *, hknpConstraint *>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpConstraintViewer *, char const *);
template hkSignal2<hknpWorld *, hknpConstraint *>::Slot * hkSignal2<hknpWorld *, hknpConstraint *>::subscribe<hknpConstraintViewer, void (hknpConstraintViewer::*)(hknpWorld *, hknpConstraint const *)>(hknpConstraintViewer *, void (hknpConstraintViewer::*)(hknpWorld *, hknpConstraint const *), char const *);
template hkSignal2<hknpWorld *, hknpConstraint *>::MemberSlot<hknpConstraintViewer, void (hknpConstraintViewer::*)(hknpWorld *, hknpConstraint const *)>::MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpConstraintViewer *, void (hknpConstraintViewer::*)(hknpWorld *, hknpConstraint const *), char const *);
template hkSignal2<hknpWorld *, hknpConstraint *>::MemberSlot<hknpConstraintViewer, void (hknpConstraintViewer::*)(hknpWorld *, hknpConstraint const *)>::~MemberSlot();
template hkSignal2<hknpWorld *, hknpConstraint *>::Slot::~Slot();
template void * hkSignal2<hknpWorld *, hknpConstraint *>::MemberSlot<hknpConstraintViewer, void (hknpConstraintViewer::*)(hknpWorld *, hknpConstraint const *)>::operator new(unsigned __int64);
template void hkSignal2<hknpWorld *, hknpConstraint *>::MemberSlot<hknpConstraintViewer, void (hknpConstraintViewer::*)(hknpWorld *, hknpConstraint const *)>::operator delete(void *, unsigned __int64);
template void hkSignal2<hknpWorld *, hknpConstraint *>::Slot::operator delete(void *, unsigned __int64);
template void hkSignal2<hknpWorld *, hknpConstraint *>::MemberSlot<hknpConstraintViewer, void (hknpConstraintViewer::*)(hknpWorld *, hknpConstraint const *)>::call(hknpWorld *, hknpConstraint *);
