// The inline functions and templates of headers that the original's compiler wrote out for hkbRagdollDriver.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkbRagdollControllerSetup;
class __declspec(dllexport) hkbGeneratorPartitionInfo;
class __declspec(dllexport) hkbRagdollDriver;
class __declspec(dllexport) BSIRagdollDriverSingleton;
class __declspec(dllexport) hkbGeneratorOutput;
class __declspec(dllexport) hkQsTransformf;
class __declspec(dllexport) hkbPhysicsInterface;
class __declspec(dllexport) hkbPhysicsUtils;
class __declspec(dllexport) hkbRagdollUtils;
class __declspec(dllexport) hkVector4f;

#include <xmmintrin.h>
#include "havok/animation/animation/rig/hkaposematchingutility.h"
#include "havok/behavior/utilities/physics/hkbragdollutils.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/driver/ragdoll/hkbragdolldriver.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratorpartitioninfo.h"
#include "havok/source/behavior/behavior/modifier/ragdoll/hkbworldfrommodelmodedata.h"
#include "havok/source/behavior/utilities/physics/hkbphysicsbasetypes.h"
#include "havok/source/behavior/utilities/physics/hkbphysicsutils.h"
#include "havok/source/behavior/utilities/physics/interface/hkbphysicsinterface.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkbasetypes.h"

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

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
template unsigned int hkPointerMap<hkReferencedObject *, unsigned int, hkContainerHeapAllocator>::LoadCast<unsigned int>(unsigned __int64);
template unsigned __int64 hkPointerMap<hkReferencedObject *, unsigned int, hkContainerHeapAllocator>::StoreCast<unsigned int>(unsigned int);
template unsigned __int64 hkPointerMap<hkReferencedObject *, unsigned int, hkContainerHeapAllocator>::StoreCast<hkReferencedObject *>(hkReferencedObject *);
template void hkArrayUtil::destruct<hkaPoseMatchingUtility::CandidatePoseInfo>(hkaPoseMatchingUtility::CandidatePoseInfo *, int, hkTrait::TraitBool<0>);
template hkQsTransformf * hkAllocate<hkQsTransformf>(int, int);
template hkQsTransformf * hkAllocateChunk<hkQsTransformf>(int, int);
template float * hkAllocateStack<float>(int, char const *);
template hkbRagdollDriver::KeyframeInfo * hkAllocateStack<hkbRagdollDriver::KeyframeInfo>(int, char const *);
template hkQsTransformf * hkAllocateStack<hkQsTransformf>(int, char const *);
template void hkDeallocate<hkQsTransformf>(hkQsTransformf *);
template void hkDeallocateChunk<hkQsTransformf>(hkQsTransformf *, int, int);
template void hkDeallocateStack<float>(float *, int);
template void hkDeallocateStack<hkbRagdollDriver::KeyframeInfo>(hkbRagdollDriver::KeyframeInfo *, int);
template void hkDeallocateStack<hkQsTransformf>(hkQsTransformf *, int);
template hkEnum<hkbRagdollControllerSetup::Type, signed char>::hkEnum(hkbRagdollControllerSetup::Type);
template hkEnum<hkbWorldFromModelModeData::WorldFromModelMode, signed char>::hkEnum();
template hkFixedArray<int>::hkFixedArray();
template hkFixedArray<float>::hkFixedArray();
template hkFixedArray<hkbRagdollDriver::KeyframeInfo>::hkFixedArray();
template hkFixedArray<hkQsTransformf>::hkFixedArray();
template hkFixedArray<hkVector4f>::hkFixedArray();
template hkLocalBuffer<int>::hkLocalBuffer(int, char const *);
template hkLocalBuffer<float>::hkLocalBuffer(int, char const *);
template hkLocalBuffer<hkbRagdollDriver::KeyframeInfo>::hkLocalBuffer(int, char const *);
template hkLocalBuffer<hkQsTransformf>::hkLocalBuffer(int, char const *);
template hkLocalBuffer<hkVector4f>::hkLocalBuffer(int, char const *);
template hkPadSpu<int *>::hkPadSpu();
template hkPadSpu<float *>::hkPadSpu();
template hkPadSpu<hkbRagdollDriver::KeyframeInfo *>::hkPadSpu();
template hkPadSpu<hkQsTransformf *>::hkPadSpu();
template hkPadSpu<hkVector4f *>::hkPadSpu();
template hkPointerMap<hkReferencedObject *, unsigned int, hkContainerHeapAllocator>::hkPointerMap();
template hkArray<hkaPoseMatchingUtility::CandidatePoseInfo, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkaPoseMatchingUtility::CandidatePoseInfo>::~hkArrayBase();
template hkLocalBuffer<int>::~hkLocalBuffer();
template hkLocalBuffer<float>::~hkLocalBuffer();
template hkLocalBuffer<hkbRagdollDriver::KeyframeInfo>::~hkLocalBuffer();
template hkLocalBuffer<hkQsTransformf>::~hkLocalBuffer();
template hkLocalBuffer<hkVector4f>::~hkLocalBuffer();
template hkPointerMap<hkReferencedObject *, unsigned int, hkContainerHeapAllocator>::~hkPointerMap();
template void hkEnum<hkbWorldFromModelModeData::WorldFromModelMode, signed char>::operator=(hkbWorldFromModelModeData::WorldFromModelMode);
template void hkPadSpu<int *>::operator=(int *);
template void hkPadSpu<float *>::operator=(float *);
template void hkPadSpu<hkbRagdollDriver::KeyframeInfo *>::operator=(hkbRagdollDriver::KeyframeInfo *);
template void hkPadSpu<hkQsTransformf *>::operator=(hkQsTransformf *);
template void hkPadSpu<hkVector4f *>::operator=(hkVector4f *);
template hkBool hkEnum<hkbWorldFromModelModeData::WorldFromModelMode, signed char>::operator==(hkbWorldFromModelModeData::WorldFromModelMode) const;
template int & hkFixedArray<int>::operator[](int);
template float & hkFixedArray<float>::operator[](int);
template hkbRagdollDriver::KeyframeInfo & hkFixedArray<hkbRagdollDriver::KeyframeInfo>::operator[](int);
template hkQsTransformf & hkFixedArray<hkQsTransformf>::operator[](int);
template hkVector4f & hkFixedArray<hkVector4f>::operator[](int);
template struct EmitConversion<hkEnum<hkbWorldFromModelModeData::WorldFromModelMode, signed char>, hkbWorldFromModelModeData::WorldFromModelMode>;
template struct EmitConversion<hkPadSpu<int *>, int *>;
template struct EmitConversion<hkPadSpu<float *>, float *>;
template struct EmitConversion<hkPadSpu<hkbRagdollDriver::KeyframeInfo *>, hkbRagdollDriver::KeyframeInfo *>;
template struct EmitConversion<hkPadSpu<hkQsTransformf *>, hkQsTransformf *>;
template struct EmitConversion<hkPadSpu<hkVector4f *>, hkVector4f *>;
template unsigned int hkPointerMapCast<unsigned int, unsigned __int64>::LoadCast(unsigned __int64);
template unsigned __int64 hkPointerMapCast<unsigned int, unsigned __int64>::StoreCast(unsigned int);
template unsigned __int64 hkPointerMapCast<hkReferencedObject *, unsigned __int64>::StoreCast(hkReferencedObject *);
template void hkArrayBase<hkaPoseMatchingUtility::CandidatePoseInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template struct Emit<float * (hkbGeneratorOutput::Track::*)(), &hkbGeneratorOutput::Track::accessDataReal>;
template hkQsTransformf const * hkArrayBase<hkQsTransformf>::begin() const;
template int * hkFixedArray<int>::begin();
template float * hkFixedArray<float>::begin();
template hkQsTransformf * hkFixedArray<hkQsTransformf>::begin();
template void hkArrayBase<hkaPoseMatchingUtility::CandidatePoseInfo>::clear();
template void hkPointerMap<hkReferencedObject *, unsigned int, hkContainerHeapAllocator>::clear();
template void hkArray<hkaPoseMatchingUtility::CandidatePoseInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkaPoseMatchingUtility::CandidatePoseInfo>::getCapacity() const;
template struct Emit<int (hkbGeneratorOutput::ConstTrack::*)() const, &hkbGeneratorOutput::ConstTrack::getCapacity>;
template struct Emit<const hkQsTransformf * (hkbGeneratorOutput::ConstTrack::*)() const, &hkbGeneratorOutput::ConstTrack::getDataQsTransform>;
template struct Emit<const float * (hkbGeneratorOutput::ConstTrack::*)() const, &hkbGeneratorOutput::ConstTrack::getDataReal>;
template struct Emit<const signed char * (hkbGeneratorOutput::ConstTrack::*)() const, &hkbGeneratorOutput::ConstTrack::getIndices>;
template struct Emit<float (hkbGeneratorOutput::ConstTrack::*)() const, &hkbGeneratorOutput::ConstTrack::getOnFraction>;
template int hkLocalBuffer<float>::getSize() const;
template int hkLocalBuffer<hkQsTransformf>::getSize() const;
template unsigned int hkPointerMap<hkReferencedObject *, unsigned int, hkContainerHeapAllocator>::getWithDefault(hkReferencedObject *, unsigned int) const;
template unsigned int hkPointerMap<hkReferencedObject *, unsigned int, hkContainerHeapAllocator>::insert(hkReferencedObject *, unsigned int);
template hkResult hkPointerMap<hkReferencedObject *, unsigned int, hkContainerHeapAllocator>::remove(hkReferencedObject *);
template int * hkPadSpu<int *>::val() const;
template float * hkPadSpu<float *>::val() const;
template hkbRagdollDriver::KeyframeInfo * hkPadSpu<hkbRagdollDriver::KeyframeInfo *>::val() const;
template hkQsTransformf * hkPadSpu<hkQsTransformf *>::val() const;
template hkVector4f * hkPadSpu<hkVector4f *>::val() const;
