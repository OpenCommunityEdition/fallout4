// The inline functions and templates of headers that the original's compiler wrote out for hkbGeneratorOutputUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template signed char * hkAllocateStack<signed char>(int, char const *);
template void hkDeallocateStack<signed char>(signed char *, int);
template hkFixedArray<signed char>::hkFixedArray<signed char>();
template hkLocalBuffer<signed char>::hkLocalBuffer(int, char const *);
template hkPadSpu<signed char *>::hkPadSpu<signed char *>();
template hkLocalBuffer<signed char>::~hkLocalBuffer<signed char>();
template void hkPadSpu<signed char *>::operator=(signed char *);
template signed char & hkFixedArray<signed char>::operator[](int);
template hkPadSpu<signed char *>::operator signed char *() const;
template signed char * hkFixedArray<signed char>::begin();
template signed char * hkPadSpu<signed char *>::val() const;
