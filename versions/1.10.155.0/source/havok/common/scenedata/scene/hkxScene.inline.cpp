// The inline functions and templates of headers that the original's compiler wrote out for hkxScene.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/scenedata/material/hkxmaterial.h"
#include "havok/source/common/scenedata/mesh/hkxmesh.h"
#endif

#ifdef BETAVERSION
template hkArray<hkRefPtr<hkxMaterial>, hkContainerHeapAllocator>::hkArray();
template hkArray<hkRefPtr<hkxMesh>, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkRefPtr<hkxMaterial>>::hkArrayBase();
template hkArrayBase<hkRefPtr<hkxMesh>>::hkArrayBase();
#endif
