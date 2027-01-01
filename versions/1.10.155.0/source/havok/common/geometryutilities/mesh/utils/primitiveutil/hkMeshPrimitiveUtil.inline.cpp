// The inline functions and templates of headers that the original's compiler wrote out for hkMeshPrimitiveUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <new>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"
#include "havok/common/geometryutilities/mesh/utils/primitiveutil/hkmeshprimitiveutil.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

int (*phkMath_max2_int_hkMeshSection_MeshSectionIndexType)(int, hkMeshSection::MeshSectionIndexType) = &hkMath::max2<int, hkMeshSection::MeshSectionIndexType>;
template struct Emit<int (hkMeshPrimitiveUtil::PrimitiveProvider::*)(), &hkMeshPrimitiveUtil::PrimitiveProvider::readIndex>;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, const void * a0, hkMeshSection::PrimitiveType a1, hkMeshSection::MeshSectionIndexType a2) { ::new (p) hkMeshPrimitiveUtil::PrimitiveProvider(a0, a1, a2); }
#pragma inline_depth()
