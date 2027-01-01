// The inline functions and templates of headers that the original's compiler wrote out for bhkCompressedMeshShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) NiGeometry;
class __declspec(dllexport) hkVector4f;
class __declspec(dllexport) hkQsTransformf;
#endif

#ifdef BETAVERSION
#include <xmmintrin.h>
#include "gamebryo/corelibs/nimain/nigeometry.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitristripsdata.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/memory/allocator/hkmemoryallocator.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

#ifdef BETAVERSION
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template hkGeometry * hkMemoryAllocator::_bufAlloc<hkGeometry>(int &);
template hkArray<hkGeometry, hkContainerHeapAllocator>::hkArray(int);
template hkArray<hkQsTransformf, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkQsTransformf>::hkArrayBase();
template hkGeometry const & hkArrayBase<hkGeometry>::operator[](int) const;
template struct EmitConversion<NiPointer<NiGeometryData>, NiGeometryData *>;
template struct EmitConversion<NiPointer<NiTriStripsData>, NiTriStripsData *>;
template struct Emit<const NiGeometryData::TConstPtrAllocation<NiPoint3> & (NiGeometryData::*)() const, &NiGeometryData::GetVertices>;
template hkResult hkArrayBase<hkQsTransformf>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<unsigned short>::_setDataUnchecked(unsigned short *, int, int);
template void hkArrayBase<hkGeometry>::_setDataUnchecked(hkGeometry *, int, int);
template void hkArrayBase<hkQsTransformf>::_setDataUnchecked(hkQsTransformf *, int, int);
template void hkArrayBase<hkQsTransformf>::_setSize(hkMemoryAllocator &, int);
template unsigned char const * hkArrayBase<unsigned char>::begin() const;
template void hkArrayBase<unsigned char>::copy(unsigned char *, unsigned char const *, int);
template void hkArrayBase<hkQsTransformf>::copy(hkQsTransformf *, hkQsTransformf const *, int);
template int hkArrayBase<unsigned char>::getCapacityAndFlags() const;
template int hkArrayBase<unsigned short>::getCapacityAndFlags() const;
template int hkArrayBase<unsigned int>::getCapacityAndFlags() const;
template int hkArrayBase<hkQsTransformf>::getCapacityAndFlags() const;
template int hkArrayBase<hkVector4f>::getCapacityAndFlags() const;
template void hkArray<hkQsTransformf, hkContainerHeapAllocator>::setSize(int);
#endif
