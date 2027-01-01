// The inline functions and templates of headers that the original's compiler wrote out for hclSceneDataSetupMesh.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclSceneDataSetupMeshSection;

#include <xmmintrin.h>
#include "havok/cloth/setup/setupmesh/scenedata/hclscenedatasetupmeshsection.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/scenedata/mesh/hkxmesh.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template void hkArrayUtil::constructWithCopy<hclSceneDataSetupMeshSection *>(hclSceneDataSetupMeshSection **, int, hclSceneDataSetupMeshSection *const &, hkTrait::TraitBool<1>);
template hkArray<hclSceneDataSetupMeshSection *, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclSceneDataSetupMeshSection *>::hkArrayBase();
template hclSceneDataSetupMeshSection *& hkArrayBase<hclSceneDataSetupMeshSection *>::operator[](int);
template hclSceneDataSetupMeshSection *const & hkArrayBase<hclSceneDataSetupMeshSection *>::operator[](int) const;
template hkRefPtr<hkxMesh::UserChannelInfo> const & hkArrayBase<hkRefPtr<hkxMesh::UserChannelInfo>>::operator[](int) const;

template struct EmitConversion<hkRefPtr<hkxMesh::UserChannelInfo>, hkxMesh::UserChannelInfo *>;
template void hkArrayBase<hclSceneDataSetupMeshSection *>::_pushBack(hkMemoryAllocator &, hclSceneDataSetupMeshSection *const &);
template int hkArrayBase<hclSceneDataSetupMeshSection *>::getSize() const;
template void hkArray<hclSceneDataSetupMeshSection *, hkContainerHeapAllocator>::pushBack(hclSceneDataSetupMeshSection *const &);
template hkxMesh::UserChannelInfo * hkRefPtr<hkxMesh::UserChannelInfo>::val() const;
