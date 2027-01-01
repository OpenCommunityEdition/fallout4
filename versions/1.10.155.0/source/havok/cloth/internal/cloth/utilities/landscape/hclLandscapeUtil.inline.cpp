// The inline functions and templates of headers that the original's compiler wrote out for hclLandscapeUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkSimdFloat32;

#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template hkFixedArray<unsigned short>::hkFixedArray<unsigned short>();
template hkLocalBuffer<unsigned short>::hkLocalBuffer(int, char const *);
template hkPadSpu<unsigned short *>::hkPadSpu<unsigned short *>();
template hkLocalBuffer<unsigned short>::~hkLocalBuffer<unsigned short>();
template void hkPadSpu<unsigned short *>::operator=(unsigned short *);
template unsigned short & hkFixedArray<unsigned short>::operator[](int);
template hkPadSpu<unsigned short *>::operator unsigned short *() const;
template unsigned short * hkFixedArray<unsigned short>::begin();
template unsigned short * hkPadSpu<unsigned short *>::val() const;
