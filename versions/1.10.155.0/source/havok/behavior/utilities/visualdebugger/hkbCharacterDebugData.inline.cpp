// The inline functions and templates of headers that the original's compiler wrote out for hkbCharacterDebugData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbCharacterDebugData;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/geometryutilities/mesh/hkmeshbody.h"
#include "havok/source/animation/animation/rig/hkaboneattachment.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/character/hkbcharacterstringdata.h"
#include "havok/source/behavior/utilities/visualdebugger/hkbcharacterdebugdata.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template void hkArrayUtil::construct<hkbCharacterDebugData::AttachmentIdPair>(hkbCharacterDebugData::AttachmentIdPair *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkbCharacterDebugData::MeshBodyIdPair>(hkbCharacterDebugData::MeshBodyIdPair *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkbCharacterDebugData::AttachmentIdPair>(hkbCharacterDebugData::AttachmentIdPair *, int, hkbCharacterDebugData::AttachmentIdPair const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkbCharacterDebugData::MeshBodyIdPair>(hkbCharacterDebugData::MeshBodyIdPair *, int, hkbCharacterDebugData::MeshBodyIdPair const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkbCharacterDebugData::AttachmentIdPair>(hkbCharacterDebugData::AttachmentIdPair *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkbCharacterDebugData::MeshBodyIdPair>(hkbCharacterDebugData::MeshBodyIdPair *, int, hkTrait::TraitBool<0>);
template hkbCharacterDebugData::AttachmentIdPair const * hkAddByteOffsetConst<hkbCharacterDebugData::AttachmentIdPair>(hkbCharacterDebugData::AttachmentIdPair const *, __int64);
template hkbCharacterDebugData::MeshBodyIdPair const * hkAddByteOffsetConst<hkbCharacterDebugData::MeshBodyIdPair>(hkbCharacterDebugData::MeshBodyIdPair const *, __int64);
template hkArray<hkbCharacterDebugData::AttachmentIdPair, hkContainerHeapAllocator>::hkArray();
template hkArray<hkbCharacterDebugData::MeshBodyIdPair, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkbCharacterDebugData::AttachmentIdPair>::hkArrayBase();
template hkArrayBase<hkbCharacterDebugData::MeshBodyIdPair>::hkArrayBase();
template hkRefPtr<hkMeshBody>::hkRefPtr(hkRefPtr<hkMeshBody> const &);
template hkRefPtr<hkMeshBody>::hkRefPtr();
template hkRefPtr<hkaBoneAttachment>::hkRefPtr(hkRefPtr<hkaBoneAttachment> const &);
template hkRefPtr<hkaBoneAttachment>::hkRefPtr();
template hkRefPtr<hkbCharacter>::hkRefPtr(hkbCharacter *);
template hkArray<hkbCharacterDebugData::AttachmentIdPair, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkbCharacterDebugData::MeshBodyIdPair, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbCharacterDebugData::AttachmentIdPair>::~hkArrayBase();
template hkArrayBase<hkbCharacterDebugData::MeshBodyIdPair>::~hkArrayBase();
template hkRefPtr<hkbCharacter>::~hkRefPtr();
template void hkRefPtr<hkMeshBody>::operator=(hkMeshBody *);
template void hkRefPtr<hkaBoneAttachment>::operator=(hkaBoneAttachment *);
template hkbCharacterDebugData::AttachmentIdPair & hkArrayBase<hkbCharacterDebugData::AttachmentIdPair>::operator[](int);
template hkbCharacterStringData::FileNameMeshNamePair const & hkArrayBase<hkbCharacterStringData::FileNameMeshNamePair>::operator[](int) const;
template hkbCharacterDebugData::MeshBodyIdPair & hkArrayBase<hkbCharacterDebugData::MeshBodyIdPair>::operator[](int);
template struct EmitConversion<hkRefPtr<hkbCharacter>, hkbCharacter *>;
template hkbCharacter * hkRefPtr<hkbCharacter>::operator->() const;
template void hkArrayBase<hkbCharacterDebugData::AttachmentIdPair>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbCharacterDebugData::MeshBodyIdPair>::_clearAndDeallocate(hkMemoryAllocator &);
template hkbCharacterDebugData::AttachmentIdPair & hkArrayBase<hkbCharacterDebugData::AttachmentIdPair>::_expandOne(hkMemoryAllocator &);
template hkbCharacterDebugData::MeshBodyIdPair & hkArrayBase<hkbCharacterDebugData::MeshBodyIdPair>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkbCharacterDebugData::AttachmentIdPair>::_pushBack(hkMemoryAllocator &, hkbCharacterDebugData::AttachmentIdPair const &);
template void hkArrayBase<hkbCharacterDebugData::MeshBodyIdPair>::_pushBack(hkMemoryAllocator &, hkbCharacterDebugData::MeshBodyIdPair const &);
template void hkArrayBase<hkbCharacterDebugData::AttachmentIdPair>::clear();
template void hkArrayBase<hkbCharacterDebugData::MeshBodyIdPair>::clear();
template void hkArray<hkbCharacterDebugData::AttachmentIdPair, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbCharacterDebugData::MeshBodyIdPair, hkContainerHeapAllocator>::clearAndDeallocate();
template hkbCharacterDebugData::AttachmentIdPair & hkArray<hkbCharacterDebugData::AttachmentIdPair, hkContainerHeapAllocator>::expandOne();
template hkbCharacterDebugData::MeshBodyIdPair & hkArray<hkbCharacterDebugData::MeshBodyIdPair, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hkbCharacterDebugData::AttachmentIdPair>::getCapacity() const;
template int hkArrayBase<hkbCharacterDebugData::MeshBodyIdPair>::getCapacity() const;
template int hkArrayBase<hkbCharacterDebugData::AttachmentIdPair>::getSize() const;
template int hkArrayBase<hkbCharacterDebugData::MeshBodyIdPair>::getSize() const;
template void hkArray<hkbCharacterDebugData::AttachmentIdPair, hkContainerHeapAllocator>::pushBack(hkbCharacterDebugData::AttachmentIdPair const &);
template void hkArray<hkbCharacterDebugData::MeshBodyIdPair, hkContainerHeapAllocator>::pushBack(hkbCharacterDebugData::MeshBodyIdPair const &);
template void hkArrayBase<hkbCharacterDebugData::AttachmentIdPair>::removeAtAndCopy(int);
template void hkArrayBase<hkbCharacterDebugData::MeshBodyIdPair>::removeAtAndCopy(int);
template void hkArrayBase<unsigned __int64>::removeAtAndCopy(int);
template hkbCharacter * hkRefPtr<hkbCharacter>::val() const;
