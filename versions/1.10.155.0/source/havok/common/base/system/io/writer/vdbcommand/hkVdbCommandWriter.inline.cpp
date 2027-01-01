// The inline functions and templates of headers that the original's compiler wrote out for hkVdbCommandWriter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkVdbCommandWriter;
struct __declspec(dllexport) hkContainerDebugAllocator;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/system/io/writer/vdbcommand/hkvdbcommandwriter.h"
#include "havok/source/common/base/container/array/hkarray.h"

int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
template hkArray<char, hkContainerDebugAllocator>::hkArray(int);
template hkArray<char, hkContainerDebugAllocator>::~hkArray();
template void hkArrayBase<char>::_setDataUnchecked(char *, int, int);
template void hkArray<char, hkContainerDebugAllocator>::clearAndDeallocate();
