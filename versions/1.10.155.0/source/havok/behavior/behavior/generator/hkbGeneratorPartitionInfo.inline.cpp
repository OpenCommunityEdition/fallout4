// The inline functions and templates of headers that the original's compiler wrote out for hkbGeneratorPartitionInfo.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbGeneratorPartitionInfo;

#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratorpartitioninfo.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template void hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::andWith<hkBitFieldStorage<hkLocalArray<unsigned int>>>(hkBitFieldBase<hkBitFieldStorage<hkLocalArray<unsigned int>>> const &);
template void hkBitFieldBase<hkBitFieldStorage<hkLocalArray<unsigned int>>>::assignAll<0>();
template void hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::orWith<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>(hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>> const &);
template hkFixedArray<short>::hkFixedArray();
template hkLocalBuffer<short>::hkLocalBuffer(int, char const *);
template hkPadSpu<short *>::hkPadSpu();
template hkLocalBuffer<short>::~hkLocalBuffer();
template void hkPadSpu<short *>::operator=(short *);
template hkaSkeleton::Partition const & hkArrayBase<hkaSkeleton::Partition>::operator[](int) const;
template short & hkFixedArray<short>::operator[](int);
template hkPadSpu<short *>::operator short *() const;
template short * hkFixedArray<short>::begin();
template int hkBitFieldBase<hkBitFieldStorage<hkLocalArray<unsigned int>>>::getNumWords() const;
template int hkBitFieldBase<hkBitFieldStorage<hkLocalArray<unsigned int>>>::getOffset() const;
template unsigned int const * hkBitFieldBase<hkBitFieldStorage<hkLocalArray<unsigned int>>>::getWords() const;
template short * hkPadSpu<short *>::val() const;

#ifdef BETAVERSION
template short * hkAllocateStack<short>(int, char const *);
template void hkDeallocateStack<short>(short *, int);
template int hkArrayBase<hkaSkeleton::Partition>::getSize() const;
#endif
