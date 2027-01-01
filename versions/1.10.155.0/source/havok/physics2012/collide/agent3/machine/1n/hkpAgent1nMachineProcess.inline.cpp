// The inline functions and templates of headers that the original's compiler wrote out for hkpAgent1nMachineProcess.cxx, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkContactPoint;

#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/physics/contactpoint/hkcontactpoint.h"
#include "havok/source/common/base/types/physics/contactpoint/hkcontactpoint.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

void (*phkMath_prefetch128)(const void *) = &hkMath::prefetch128;

