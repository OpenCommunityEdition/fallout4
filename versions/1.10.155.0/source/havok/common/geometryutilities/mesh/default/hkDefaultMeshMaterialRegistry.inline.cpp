// The inline functions and templates of headers that the original's compiler wrote out for hkDefaultMeshMaterialRegistry.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

template void hkArrayUtil::construct<hkMeshMaterial *>(hkMeshMaterial **, int, hkTrait::TraitBool<1>);

template void hkArrayUtil::destruct<hkMeshMaterial *>(hkMeshMaterial **, int, hkTrait::TraitBool<1>);
template hkRefPtr<hkMeshMaterial>::hkRefPtr();
template hkMeshMaterial *& hkArrayBase<hkMeshMaterial *>::operator[](int);



template hkResult hkArrayBase<hkMeshMaterial *>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkMeshMaterial *>::_setSize(hkMemoryAllocator &, int);

template int hkArrayBase<hkMeshMaterial *>::getCapacity() const;


