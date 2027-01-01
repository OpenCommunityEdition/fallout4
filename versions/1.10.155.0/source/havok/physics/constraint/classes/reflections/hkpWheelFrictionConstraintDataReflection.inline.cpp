// The inline functions and templates of headers that the original's compiler wrote out for hkpWheelFrictionConstraintDataReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkpWheelFrictionConstraintAtom;
class __declspec(dllexport) hkpWheelFrictionConstraintData;

#include <new>
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/physics/constraint/data/wheelfriction/hkpwheelfrictionconstraintdata.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkpWheelFrictionConstraintData::Atoms(a0); }
#pragma inline_depth()
