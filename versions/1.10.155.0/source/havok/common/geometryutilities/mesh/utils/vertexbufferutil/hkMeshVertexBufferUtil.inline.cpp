// The inline functions and templates of headers that the original's compiler wrote out for hkMeshVertexBufferUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkVertexFormat;

#include <xmmintrin.h>
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/geometryutilities/mesh/hkmeshvertexbuffer.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
unsigned char (*phkMath_max2_unsigned_char_unsigned_char)(unsigned char, unsigned char) = &hkMath::max2<unsigned char, unsigned char>;
hkEnum<hkVertexFormat::ComponentType, unsigned char> (*phkMath_max2_hkEnum_hkVertexFormat_ComponentType_unsigned_char_hkEnum_hkVertexFormat_ComponentType_unsigned_char)(hkEnum<hkVertexFormat::ComponentType, unsigned char>, hkEnum<hkVertexFormat::ComponentType, unsigned char>) = &hkMath::max2<hkEnum<hkVertexFormat::ComponentType, unsigned char>, hkEnum<hkVertexFormat::ComponentType, unsigned char> >;
template void hkArrayUtil::construct<hkMeshVertexBuffer::LockedVertices::Buffer>(hkMeshVertexBuffer::LockedVertices::Buffer *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkMeshVertexBuffer::LockedVertices::Buffer>(hkMeshVertexBuffer::LockedVertices::Buffer *, int, hkTrait::TraitBool<0>);
template hkVector4f const & hkVector4f::getConstant<13>();
template hkMeshVertexBuffer::LockedVertices::Buffer * hkAllocateStack<hkMeshVertexBuffer::LockedVertices::Buffer>(int, char const *);
template void hkDeallocateStack<hkMeshVertexBuffer::LockedVertices::Buffer>(hkMeshVertexBuffer::LockedVertices::Buffer *, int);
template void hkAlgorithm::quickSort<hkMeshVertexBuffer::LockedVertices::Buffer, bool (*)(hkMeshVertexBuffer::LockedVertices::Buffer const &, hkMeshVertexBuffer::LockedVertices::Buffer const &)>(hkMeshVertexBuffer::LockedVertices::Buffer *, int, bool (*)(hkMeshVertexBuffer::LockedVertices::Buffer const &, hkMeshVertexBuffer::LockedVertices::Buffer const &));
template void hkAlgorithm::quickSortRecursive<hkMeshVertexBuffer::LockedVertices::Buffer, bool (*)(hkMeshVertexBuffer::LockedVertices::Buffer const &, hkMeshVertexBuffer::LockedVertices::Buffer const &)>(hkMeshVertexBuffer::LockedVertices::Buffer *, int, int, bool (*)(hkMeshVertexBuffer::LockedVertices::Buffer const &, hkMeshVertexBuffer::LockedVertices::Buffer const &));
template void hkVector4f::setConstant<13>();
template hkArray<hkMeshVertexBuffer::LockedVertices::Buffer, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkMeshVertexBuffer::LockedVertices::Buffer>::hkArrayBase();
template hkLocalArray<hkMeshVertexBuffer::LockedVertices::Buffer>::hkLocalArray(int);
template hkArray<hkMeshVertexBuffer::LockedVertices::Buffer, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkMeshVertexBuffer::LockedVertices::Buffer>::~hkArrayBase();
template hkLocalArray<hkMeshVertexBuffer::LockedVertices::Buffer>::~hkLocalArray();
template hkBool hkEnum<hkVertexFormat::ComponentUsage, unsigned char>::operator!=(hkVertexFormat::ComponentUsage) const;
template hkMeshVertexBuffer::LockedVertices::Buffer & hkArrayBase<hkMeshVertexBuffer::LockedVertices::Buffer>::operator[](int);
template void hkArrayBase<hkMeshVertexBuffer::LockedVertices::Buffer>::_clearAndDeallocate(hkMemoryAllocator &);
template hkMeshVertexBuffer::LockedVertices::Buffer * hkArrayBase<hkMeshVertexBuffer::LockedVertices::Buffer>::begin();
template struct Emit<int (hkVertexFormat::Element::*)() const, &hkVertexFormat::Element::calculateAlignedSize>;
template void hkArrayBase<hkMeshVertexBuffer::LockedVertices::Buffer>::clear();
template void hkArray<hkMeshVertexBuffer::LockedVertices::Buffer, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkMeshVertexBuffer::LockedVertices::Buffer>::getCapacity() const;
template void hkArrayBase<hkMeshVertexBuffer::LockedVertices::Buffer>::setSizeUnchecked(int);
template hkBool hkLocalArray<hkMeshVertexBuffer::LockedVertices::Buffer>::wasReallocated() const;
