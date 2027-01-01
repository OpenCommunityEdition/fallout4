// The inline functions and templates of headers that the original's compiler wrote out for hkxSceneUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/scenedata/attributes/hkxattribute.h"
#include "havok/source/common/scenedata/attributes/hkxattributegroup.h"
#include "havok/source/common/scenedata/mesh/hkxmesh.h"
#endif

#ifdef BETAVERSION
template void hkArray<hkRefPtr<hkxMesh>, hkContainerHeapAllocator>::append<hkRefPtr<hkxMesh>>(hkArrayBase<hkRefPtr<hkxMesh>> const &);
template void hkArrayUtil::constructWithArray<hkRefPtr<hkxMesh>>(hkRefPtr<hkxMesh> *, int, hkRefPtr<hkxMesh> const *, hkTrait::TraitBool<0>);
template hkRefPtr<hkxMesh>::hkRefPtr(hkRefPtr<hkxMesh> const &);
template hkxAttribute & hkArrayBase<hkxAttribute>::operator[](int);
template hkxAttributeGroup & hkArrayBase<hkxAttributeGroup>::operator[](int);
template hkRefPtr<hkxMesh::UserChannelInfo> & hkArrayBase<hkRefPtr<hkxMesh::UserChannelInfo>>::operator[](int);
template hkRefPtr<hkxMesh> & hkArrayBase<hkRefPtr<hkxMesh>>::operator[](int);
template hkRefPtr<hkxMesh> const & hkArrayBase<hkRefPtr<hkxMesh>>::operator[](int) const;
template void hkArrayBase<hkRefPtr<hkxMesh>>::_append(hkMemoryAllocator &, hkRefPtr<hkxMesh> const *, int);
template hkResult hkArrayBase<hkRefPtr<hkxMesh>>::_reserve(hkMemoryAllocator &, int);
template void hkArray<hkRefPtr<hkxMesh>, hkContainerHeapAllocator>::append(hkRefPtr<hkxMesh> const *, int);
template hkRefPtr<hkxMesh> const * hkArrayBase<hkRefPtr<hkxMesh>>::begin() const;
template int hkArrayBase<hkRefPtr<hkxMesh>>::getSize() const;
template void hkArrayBase<hkRefPtr<hkxMesh>>::removeAt(int);
template hkxMesh * hkRefPtr<hkxMesh>::val() const;
#endif
