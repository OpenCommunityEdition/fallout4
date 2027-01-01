// The inline functions and templates of headers that the original's compiler wrote out for hkpCogWheelConstraintDataReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkpCogWheelConstraintAtom;
class __declspec(dllexport) hkpCogWheelConstraintData;

#include <new>
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/physics/constraint/data/cogwheel/hkpcogwheelconstraintdata.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkpCogWheelConstraintData::Atoms(a0); }
#pragma inline_depth()
