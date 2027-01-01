// The inline functions and templates of headers that the original's compiler wrote out for hkbSymbolLinker.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template char const ** hkAllocateStack<char const *>(int, char const *);
template void hkDeallocateStack<char const *>(char const **, int);
template hkFixedArray<char const *>::hkFixedArray();
template hkLocalBuffer<char const *>::hkLocalBuffer(int, char const *);
template hkPadSpu<char const **>::hkPadSpu();
template hkLocalBuffer<char const *>::~hkLocalBuffer();
template void hkPadSpu<char const **>::operator=(char const **);
template char const *& hkFixedArray<char const *>::operator[](int);
template struct EmitConversion<hkPadSpu<char const **>, char const **>;
template char const ** hkFixedArray<char const *>::begin();
template char const ** hkPadSpu<char const **>::val() const;

template void hkStringMap<int, hkContainerHeapAllocator>::insert(char const *, int);
