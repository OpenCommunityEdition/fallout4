// The inline functions and templates of headers that the original's compiler wrote out for hknpConstraint.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <new>
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintid.h"

template char * hkAllocateChunk<char>(int, int);
template hkHandle<unsigned short, 65535, hknpImmediateConstraintIdDiscriminant>::hkHandle(int);
template void hkEnum<hkpConstraintData::ConstraintType, unsigned char>::operator=(hkpConstraintData::ConstraintType);
template hkHandle<unsigned short, 65535, hknpImmediateConstraintIdDiscriminant> & hkHandle<unsigned short, 65535, hknpImmediateConstraintIdDiscriminant>::operator=(hkHandle<unsigned short, 65535, hknpImmediateConstraintIdDiscriminant>);
template hkHandle<unsigned short, 65535, hknpImmediateConstraintIdDiscriminant> hkHandle<unsigned short, 65535, hknpImmediateConstraintIdDiscriminant>::invalid();

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) hkpConstraintData::ConstraintInfo(); }
#pragma inline_depth()
