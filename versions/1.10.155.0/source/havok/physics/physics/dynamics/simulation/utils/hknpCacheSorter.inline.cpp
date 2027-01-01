// The inline functions and templates of headers that the original's compiler wrote out for hknpCacheSorter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#endif

#ifdef BETAVERSION
template hkFixedArray<int>::hkFixedArray<int>();
template hkLocalBuffer<int>::hkLocalBuffer(int, char const *);
template hkPadSpu<int *>::hkPadSpu<int *>();
template hkLocalBuffer<int>::~hkLocalBuffer<int>();
template void hkPadSpu<int *>::operator=(int *);
template int & hkFixedArray<int>::operator[](int);
template int * hkPadSpu<int *>::val() const;
#endif
