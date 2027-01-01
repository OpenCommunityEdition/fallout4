// The inline functions and templates of headers that the original's compiler wrote out for hkMemoryMeshShapeReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkMemoryMeshShape;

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
