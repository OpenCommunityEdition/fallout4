// The inline functions and templates of headers that the original's compiler wrote out for hkParserBuffer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkParserBuffer;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/serialize/util/xml/hkparserbuffer.h"
#include "havok/source/common/base/container/array/hkarray.h"

template char const * hkArrayBase<char>::end() const;
template char * hkArray<char, hkContainerHeapAllocator>::expandBy(int);
