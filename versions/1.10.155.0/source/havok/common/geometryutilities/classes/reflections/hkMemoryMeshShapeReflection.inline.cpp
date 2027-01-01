// The inline functions and templates of headers that the original's compiler wrote out for hkMemoryMeshShapeReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkMemoryMeshShape;

#include <new>
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"
#include "havok/common/geometryutilities/mesh/hkmeshvertexbuffer.h"
#include "havok/common/geometryutilities/mesh/memory/hkmemorymeshshape.h"
#include "havok/source/common/base/types/hkrefptr.h"

template hkRefPtr<hkMeshMaterial>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkMeshVertexBuffer>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkMeshMaterial>::~hkRefPtr();
template hkRefPtr<hkMeshVertexBuffer>::~hkRefPtr();

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkMemoryMeshShape::Section(a0); }
#pragma inline_depth()
