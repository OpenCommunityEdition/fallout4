// The inline functions and templates of headers that the original's compiler wrote out for hknpConstraintViewer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/types/hksignalslots.h"
#include "havok/physics/physics/dynamics/world/hknpworldsignals.h"
#include "havok/source/common/base/types/hksignalslots.hxx"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraint.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"

template hkSignal2<hknpWorld *, hknpConstraint *>::Slot::~Slot();
template void hkSignal2<hknpWorld *, hknpConstraint *>::Slot::operator delete(void *, unsigned __int64);
