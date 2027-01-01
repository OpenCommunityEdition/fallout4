// The inline functions and templates of headers that the original's compiler wrote out for hknpBSMaterialReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpBSMaterial;
struct __declspec(dllexport) hknpBSMaterialProperties;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/custom/collide/shape/material/hknpbsmaterial.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/custom/collide/shape/material/hknpbsmaterial.h"

template hkArray<hknpBSMaterial, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hknpBSMaterial>::hkArrayBase(hkFinishLoadedObjectFlag);
