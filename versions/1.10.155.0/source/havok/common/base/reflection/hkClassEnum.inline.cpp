// The inline functions and templates of headers that the original's compiler wrote out for hkClassEnum.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkClassEnum;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/source/common/base/container/array/hkarray.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<const char * (hkClassEnum::Item::*)() const, &hkClassEnum::Item::getName>;
template struct Emit<int (hkClassEnum::Item::*)() const, &hkClassEnum::Item::getValue>;
template void hkArray<char const *, hkContainerHeapAllocator>::pushBack(char const *const &);
