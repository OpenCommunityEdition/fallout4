// The inline functions and templates of headers that the original's compiler wrote out for bhkCompressedMeshShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) bhkShapeCollection;
class __declspec(dllexport) hkShapeCollectionCinfo;
class __declspec(dllexport) hkpNamedMeshMaterial;
class __declspec(dllexport) hkpCompressedMeshShapeCinfo;
class __declspec(dllexport) bhkCompressedMeshShapeData;
class __declspec(dllexport) hkpCompressedMeshShape;
class __declspec(dllexport) bhkCompressedMeshShape;
class __declspec(dllexport) MaterialGeomData;
class __declspec(dllexport) NiGeometry;
class __declspec(dllexport) hkVector4f;
class __declspec(dllexport) hkQsTransformf;
#endif

#ifdef BETAVERSION
#include <xmmintrin.h>
#include "bscore/bstarray.h"
#include "bshavokmigration/bhkcompressedmeshshape.h"
#include "bshavokmigration/bhkcompressedmeshshape.local.h"
#include "bshavokmigration/bhkmigrationconvert.h"
#include "bshavokmigration/bhkmigrationutilfunctions.h"
#include "gamebryo/corelibs/nimain/nigeometry.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitristripsdata.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/source/common/base/types/hkbasetypes.h"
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
template void NiBinaryStreamLoad<int>(NiBinaryStream &, int *, unsigned int);
template void NiStreamLoadBinary<unsigned char>(NiStream &, unsigned char *, unsigned int);
template void NiStreamLoadBinary<unsigned short>(NiStream &, unsigned short *, unsigned int);
template void NiStreamLoadBinary<int>(NiStream &, int &);
template void NiStreamLoadBinary<unsigned int>(NiStream &, unsigned int *, unsigned int);
template void NiStreamSaveBinary<unsigned char>(NiStream &, unsigned char const *, unsigned int);
template void NiStreamSaveBinary<unsigned short>(NiStream &, unsigned short const *, unsigned int);
template void NiStreamSaveBinary<unsigned int>(NiStream &, unsigned int const *, unsigned int);
template hkGeometry * hkMemoryAllocator::_bufAlloc<hkGeometry>(int &);
template void hkArrayUtil::construct<hkQsTransformf>(hkQsTransformf *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkpNamedMeshMaterial>(hkpNamedMeshMaterial *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkpCompressedMeshShape::BigTriangle>(hkpCompressedMeshShape::BigTriangle *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkpCompressedMeshShape::ConvexPiece>(hkpCompressedMeshShape::ConvexPiece *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkpCompressedMeshShape::Chunk>(hkpCompressedMeshShape::Chunk *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkpBSMaterial>(hkpBSMaterial *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkpNamedMeshMaterial>(hkpNamedMeshMaterial *, int, hkTrait::TraitBool<0>);
template BSTArray<bhkCompressedMeshShapeData::DebugGeomData, BSTArrayHeapAllocator>::BSTArray();
template NiPointer<bhkCompressedMeshShapeData>::NiPointer(bhkCompressedMeshShapeData *);
template hkArray<hkpCompressedMeshShape::BigTriangle, hkContainerHeapAllocator>::hkArray();
template hkArray<hkpCompressedMeshShape::ConvexPiece, hkContainerHeapAllocator>::hkArray();
template hkArray<hkGeometry, hkContainerHeapAllocator>::hkArray(int);
template hkArray<hkpCompressedMeshShape::Chunk, hkContainerHeapAllocator>::hkArray();
template hkArray<hkQsTransformf, hkContainerHeapAllocator>::hkArray();
template hkArray<hkpBSMaterial, hkContainerHeapAllocator>::hkArray();
template hkArray<hkpNamedMeshMaterial, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkpCompressedMeshShape::BigTriangle>::hkArrayBase();
template hkArrayBase<hkpCompressedMeshShape::ConvexPiece>::hkArrayBase();
template hkArrayBase<hkpCompressedMeshShape::Chunk>::hkArrayBase();
template hkArrayBase<hkQsTransformf>::hkArrayBase();
template hkArrayBase<hkpBSMaterial>::hkArrayBase();
template hkArrayBase<hkpNamedMeshMaterial>::hkArrayBase();
template NiPointer<bhkCompressedMeshShapeData>::~NiPointer();
template hkArray<hkpCompressedMeshShape::BigTriangle, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkpCompressedMeshShape::ConvexPiece, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkpCompressedMeshShape::Chunk, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkpBSMaterial, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkpNamedMeshMaterial, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkpCompressedMeshShape::BigTriangle>::~hkArrayBase();
template hkArrayBase<hkpCompressedMeshShape::ConvexPiece>::~hkArrayBase();
template hkArrayBase<hkpCompressedMeshShape::Chunk>::~hkArrayBase();
template hkArrayBase<hkpBSMaterial>::~hkArrayBase();
template hkArrayBase<hkpNamedMeshMaterial>::~hkArrayBase();
template NiPointer<bhkCompressedMeshShapeData> & NiPointer<bhkCompressedMeshShapeData>::operator=(NiPointer<bhkCompressedMeshShapeData> const &);
template NiPointer<bhkCompressedMeshShapeData> & NiPointer<bhkCompressedMeshShapeData>::operator=(bhkCompressedMeshShapeData *);
template bool NiPointer<bhkCompressedMeshShapeData>::operator==(NiPointer<bhkCompressedMeshShapeData> const &) const;
template hkBool hkEnum<hkpWeldingUtility::WeldingType, unsigned char>::operator!=(hkpWeldingUtility::WeldingType) const;
template bhkCompressedMeshShapeData::DebugGeomData & BSTArray<bhkCompressedMeshShapeData::DebugGeomData, BSTArrayHeapAllocator>::operator[](unsigned int);
template hkGeometry const & hkArrayBase<hkGeometry>::operator[](int) const;
template hkpBSMaterial & hkArrayBase<hkpBSMaterial>::operator[](int);
template hkpNamedMeshMaterial & hkArrayBase<hkpNamedMeshMaterial>::operator[](int);
template struct EmitConversion<NiPointer<NiGeometryData>, NiGeometryData *>;
template struct EmitConversion<NiPointer<NiTriStripsData>, NiTriStripsData *>;
template struct EmitConversion<NiPointer<bhkCompressedMeshShapeData>, bhkCompressedMeshShapeData *>;
template struct EmitConversion<hkEnum<hkpCompressedMeshShape::MaterialType, unsigned char>, hkpCompressedMeshShape::MaterialType>;
template bhkCompressedMeshShapeData * NiPointer<bhkCompressedMeshShapeData>::operator->() const;
template bhkCompressedMeshShapeData * NiPointer<bhkCompressedMeshShapeData>::Acquire(bhkCompressedMeshShapeData *);
template unsigned int BSTArray<bhkCompressedMeshShapeData::DebugGeomData, BSTArrayHeapAllocator>::AddUninitialized();
template struct Emit<const NiGeometryData::TConstPtrAllocation<NiPoint3> & (NiGeometryData::*)() const, &NiGeometryData::GetVertices>;
template struct Emit<hkArray<hkpBSMaterial, hkContainerHeapAllocator> & (bhkCompressedMeshShapeData::*)(), &bhkCompressedMeshShapeData::QMatA>;
template void NiPointer<bhkCompressedMeshShapeData>::Release(bhkCompressedMeshShapeData *);
template void hkArrayBase<hkpCompressedMeshShape::BigTriangle>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkpCompressedMeshShape::ConvexPiece>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkpCompressedMeshShape::Chunk>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkpBSMaterial>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkpNamedMeshMaterial>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkpCompressedMeshShape::ConvexPiece>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkpCompressedMeshShape::Chunk>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkQsTransformf>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkpBSMaterial>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkpNamedMeshMaterial>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<unsigned short>::_setDataUnchecked(unsigned short *, int, int);
template void hkArrayBase<hkpCompressedMeshShape::BigTriangle>::_setDataUnchecked(hkpCompressedMeshShape::BigTriangle *, int, int);
template void hkArrayBase<hkGeometry>::_setDataUnchecked(hkGeometry *, int, int);
template void hkArrayBase<hkQsTransformf>::_setDataUnchecked(hkQsTransformf *, int, int);
template void hkArrayBase<hkpNamedMeshMaterial>::_setDataUnchecked(hkpNamedMeshMaterial *, int, int);
template void hkArrayBase<hkQsTransformf>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkpNamedMeshMaterial>::_setSize(hkMemoryAllocator &, int);
template unsigned char const * hkArrayBase<unsigned char>::begin() const;
template hkpCompressedMeshShape::BigTriangle * hkArrayBase<hkpCompressedMeshShape::BigTriangle>::begin();
template hkpCompressedMeshShape::ConvexPiece * hkArrayBase<hkpCompressedMeshShape::ConvexPiece>::begin();
template hkpCompressedMeshShape::ConvexPiece const * hkArrayBase<hkpCompressedMeshShape::ConvexPiece>::begin() const;
template hkpCompressedMeshShape::Chunk * hkArrayBase<hkpCompressedMeshShape::Chunk>::begin();
template hkpCompressedMeshShape::Chunk const * hkArrayBase<hkpCompressedMeshShape::Chunk>::begin() const;
template hkpBSMaterial * hkArrayBase<hkpBSMaterial>::begin();
template hkpBSMaterial const * hkArrayBase<hkpBSMaterial>::begin() const;
template hkpNamedMeshMaterial * hkArrayBase<hkpNamedMeshMaterial>::begin();
template hkpNamedMeshMaterial const * hkArrayBase<hkpNamedMeshMaterial>::begin() const;
template void hkArrayBase<hkpCompressedMeshShape::BigTriangle>::clear();
template void hkArrayBase<hkpCompressedMeshShape::ConvexPiece>::clear();
template void hkArrayBase<hkpCompressedMeshShape::Chunk>::clear();
template void hkArrayBase<hkpBSMaterial>::clear();
template void hkArrayBase<hkpNamedMeshMaterial>::clear();
template void hkArray<hkpCompressedMeshShape::BigTriangle, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkpCompressedMeshShape::ConvexPiece, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkpCompressedMeshShape::Chunk, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkpBSMaterial, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkpNamedMeshMaterial, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<unsigned char>::copy(unsigned char *, unsigned char const *, int);
template void hkArrayBase<hkpCompressedMeshShape::BigTriangle>::copy(hkpCompressedMeshShape::BigTriangle *, hkpCompressedMeshShape::BigTriangle const *, int);
template void hkArrayBase<hkpCompressedMeshShape::ConvexPiece>::copy(hkpCompressedMeshShape::ConvexPiece *, hkpCompressedMeshShape::ConvexPiece const *, int);
template void hkArrayBase<hkpCompressedMeshShape::Chunk>::copy(hkpCompressedMeshShape::Chunk *, hkpCompressedMeshShape::Chunk const *, int);
template void hkArrayBase<hkQsTransformf>::copy(hkQsTransformf *, hkQsTransformf const *, int);
template void hkArrayBase<hkpBSMaterial>::copy(hkpBSMaterial *, hkpBSMaterial const *, int);
template void hkArrayBase<hkpNamedMeshMaterial>::copy(hkpNamedMeshMaterial *, hkpNamedMeshMaterial const *, int);
template int hkArrayBase<hkpBSMaterial>::getCapacity() const;
template int hkArrayBase<hkpNamedMeshMaterial>::getCapacity() const;
template int hkArrayBase<unsigned char>::getCapacityAndFlags() const;
template int hkArrayBase<unsigned short>::getCapacityAndFlags() const;
template int hkArrayBase<unsigned int>::getCapacityAndFlags() const;
template int hkArrayBase<hkpCompressedMeshShape::BigTriangle>::getCapacityAndFlags() const;
template int hkArrayBase<hkQsTransformf>::getCapacityAndFlags() const;
template int hkArrayBase<hkVector4f>::getCapacityAndFlags() const;
template int hkArrayBase<hkpNamedMeshMaterial>::getCapacityAndFlags() const;
template int hkArrayBase<hkpBSMaterial>::getSize() const;
template int hkArrayBase<hkpNamedMeshMaterial>::getSize() const;
template void hkArray<hkQsTransformf, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkpNamedMeshMaterial, hkContainerHeapAllocator>::setSize(int);
#endif
