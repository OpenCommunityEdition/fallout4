// The inline functions and templates of headers that the original's compiler wrote out for hkpMoppBvTreeShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkMoppBvTreeShapeBase;
class __declspec(dllexport) hkpMoppLongRayVirtualMachine;
class __declspec(dllexport) hkpMoppObbVirtualMachine;
class __declspec(dllexport) hkpMoppRayBundleVirtualMachine;
class __declspec(dllexport) hkpMoppVirtualMachine;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;







template void hkArrayBase<unsigned char>::setDataAutoFree(unsigned char *, int, int);
