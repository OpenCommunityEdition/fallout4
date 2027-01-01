// The inline functions and templates of headers that the original's compiler wrote out for hknpCacheSorter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/common/base/types/geometry/aabb16/hkaabb16.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#endif

#ifdef BETAVERSION
template hkFixedArray<int>::hkFixedArray();
template hkLocalBuffer<int>::hkLocalBuffer(int, char const *);
template hkPadSpu<int *>::hkPadSpu();
template hkLocalBuffer<int>::~hkLocalBuffer();
template void hkPadSpu<int *>::operator=(int *);
template int & hkFixedArray<int>::operator[](int);
template int * hkPadSpu<int *>::val() const;
#endif
