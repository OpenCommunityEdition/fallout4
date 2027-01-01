// The inline functions and templates of headers that the original's compiler wrote out for hkMeshPrimitiveUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"

int (*phkMath_max2_int_hkMeshSection_MeshSectionIndexType)(int, hkMeshSection::MeshSectionIndexType) = &hkMath::max2<int, hkMeshSection::MeshSectionIndexType>;
