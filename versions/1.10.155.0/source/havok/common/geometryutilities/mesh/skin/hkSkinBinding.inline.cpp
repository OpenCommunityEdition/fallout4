// The inline functions and templates of headers that the original's compiler wrote out for hkSkinBinding.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkSkinBinding;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"
#include "havok/common/geometryutilities/mesh/skin/hkskinbinding.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

template void hkArrayUtil::constructWithArray<hkMatrix4f>(hkMatrix4f *, int, hkMatrix4f const *, hkTrait::TraitBool<1>);
template hkMeshShape * hkRefPtr<hkMeshShape>::operator->() const;
template void hkArrayBase<hkMatrix4f>::_append(hkMemoryAllocator &, hkMatrix4f const *, int);
template void hkArray<hkMatrix4f, hkContainerHeapAllocator>::append(hkMatrix4f const *, int);
