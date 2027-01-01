// The inline functions and templates of headers that the original's compiler wrote out for bhkCompressedMeshShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) NiGeometry;
#endif

#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nigeometry.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/source/common/base/container/array/hkarray.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
template hkGeometry * hkMemoryAllocator::_bufAlloc<hkGeometry>(int &);
template hkGeometry const & hkArrayBase<hkGeometry>::operator[](int) const;
template NiPointer<NiGeometryData>::operator NiGeometryData *() const;
template struct Emit<const NiGeometryData::TConstPtrAllocation<NiPoint3> & (NiGeometryData::*)() const, &NiGeometryData::GetVertices>;
template void hkArrayBase<unsigned short>::_setDataUnchecked(unsigned short *, int, int);
template void hkArrayBase<hkGeometry>::_setDataUnchecked(hkGeometry *, int, int);
template unsigned char const * hkArrayBase<unsigned char>::begin() const;
template void hkArrayBase<unsigned char>::copy(unsigned char *, unsigned char const *, int);
template int hkArrayBase<unsigned char>::getCapacityAndFlags() const;
template int hkArrayBase<unsigned short>::getCapacityAndFlags() const;
template int hkArrayBase<unsigned int>::getCapacityAndFlags() const;
#endif
