// The inline functions and templates of headers that the original's compiler wrote out for hkbRagdollDriver.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkbRagdollControllerSetup;

#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/modifier/ragdoll/hkbworldfrommodelmodedata.h"
#include "havok/source/behavior/utilities/physics/hkbphysicsbasetypes.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template unsigned int hkPointerMap<hkReferencedObject *, unsigned int, hkContainerHeapAllocator>::LoadCast<unsigned int>(unsigned __int64);
template unsigned __int64 hkPointerMap<hkReferencedObject *, unsigned int, hkContainerHeapAllocator>::StoreCast<unsigned int>(unsigned int);
template unsigned __int64 hkPointerMap<hkReferencedObject *, unsigned int, hkContainerHeapAllocator>::StoreCast<hkReferencedObject *>(hkReferencedObject *);
template float * hkAllocateStack<float>(int, char const *);
template void hkDeallocateStack<float>(float *, int);
template hkEnum<hkbRagdollControllerSetup::Type, signed char>::hkEnum(hkbRagdollControllerSetup::Type);
template hkEnum<hkbWorldFromModelModeData::WorldFromModelMode, signed char>::hkEnum();
template hkFixedArray<int>::hkFixedArray();
template hkFixedArray<float>::hkFixedArray();
template hkLocalBuffer<int>::hkLocalBuffer(int, char const *);
template hkLocalBuffer<float>::hkLocalBuffer(int, char const *);
template hkPadSpu<int *>::hkPadSpu();
template hkPadSpu<float *>::hkPadSpu();
template hkPointerMap<hkReferencedObject *, unsigned int, hkContainerHeapAllocator>::hkPointerMap();
template hkLocalBuffer<int>::~hkLocalBuffer();
template hkLocalBuffer<float>::~hkLocalBuffer();
template hkPointerMap<hkReferencedObject *, unsigned int, hkContainerHeapAllocator>::~hkPointerMap();
template void hkEnum<hkbWorldFromModelModeData::WorldFromModelMode, signed char>::operator=(hkbWorldFromModelModeData::WorldFromModelMode);
template void hkPadSpu<int *>::operator=(int *);
template void hkPadSpu<float *>::operator=(float *);
template hkBool hkEnum<hkbWorldFromModelModeData::WorldFromModelMode, signed char>::operator==(hkbWorldFromModelModeData::WorldFromModelMode) const;
template int & hkFixedArray<int>::operator[](int);
template float & hkFixedArray<float>::operator[](int);
template hkPadSpu<int *>::operator int *() const;
template hkPadSpu<float *>::operator float *() const;
template unsigned int hkPointerMapCast<unsigned int, unsigned __int64>::LoadCast(unsigned __int64);
template unsigned __int64 hkPointerMapCast<unsigned int, unsigned __int64>::StoreCast(unsigned int);
template unsigned __int64 hkPointerMapCast<hkReferencedObject *, unsigned __int64>::StoreCast(hkReferencedObject *);
template int * hkFixedArray<int>::begin();
template float * hkFixedArray<float>::begin();
template void hkPointerMap<hkReferencedObject *, unsigned int, hkContainerHeapAllocator>::clear();
template int hkLocalBuffer<float>::getSize() const;
template unsigned int hkPointerMap<hkReferencedObject *, unsigned int, hkContainerHeapAllocator>::getWithDefault(hkReferencedObject *, unsigned int) const;
template unsigned int hkPointerMap<hkReferencedObject *, unsigned int, hkContainerHeapAllocator>::insert(hkReferencedObject *, unsigned int);
template hkResult hkPointerMap<hkReferencedObject *, unsigned int, hkContainerHeapAllocator>::remove(hkReferencedObject *);
template int * hkPadSpu<int *>::val() const;
template float * hkPadSpu<float *>::val() const;
