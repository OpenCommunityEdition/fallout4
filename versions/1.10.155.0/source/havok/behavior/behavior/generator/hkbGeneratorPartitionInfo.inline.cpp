// The inline functions and templates of headers that the original's compiler wrote out for hkbGeneratorPartitionInfo.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbGeneratorPartitionInfo;

#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratorpartitioninfo.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template hkFixedArray<short>::hkFixedArray<short>();
template hkLocalBuffer<short>::hkLocalBuffer(int, char const *);
template hkPadSpu<short *>::hkPadSpu<short *>();
template hkLocalBuffer<short>::~hkLocalBuffer<short>();
template void hkPadSpu<short *>::operator=(short *);
template short & hkFixedArray<short>::operator[](int);
template hkPadSpu<short *>::operator short *() const;
template short * hkFixedArray<short>::begin();
template short * hkPadSpu<short *>::val() const;

#ifdef BETAVERSION
template short * hkAllocateStack<short>(int, char const *);
template void hkDeallocateStack<short>(short *, int);
#endif
