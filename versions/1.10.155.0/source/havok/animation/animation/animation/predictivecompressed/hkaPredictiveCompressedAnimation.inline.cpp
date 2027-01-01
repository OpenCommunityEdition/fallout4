// The inline functions and templates of headers that the original's compiler wrote out for hkaPredictiveCompressedAnimation.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template hkFixedArray<unsigned char>::hkFixedArray<unsigned char>();
template hkLocalBuffer<unsigned char>::hkLocalBuffer(int, char const *);
template hkLocalBuffer<unsigned char>::~hkLocalBuffer<unsigned char>();
template unsigned char & hkFixedArray<unsigned char>::operator[](int);
template void hkArrayBase<unsigned short>::_setData(unsigned short *, int, int, hkTrait::TraitBool<1>);
template unsigned char * hkFixedArray<unsigned char>::begin();
template void hkArrayBase<unsigned short>::setDataUserFree(unsigned short *, int, int);
template unsigned char * hkPadSpu<unsigned char *>::val() const;
