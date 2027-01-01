// The inline functions and templates of headers that the original's compiler wrote out for hknpThreadSafetyCheck.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkCriticalSection;
class __declspec(dllexport) hknpThreadSafetyCheck;

#include "havok/common/base/thread/criticalsection/hkcriticalsection.h"
#include "havok/physics/physics/base/threadsafetycheck/hknpthreadsafetycheck.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"
#include "havok/source/physics/physics/base/threadsafetycheck/hknpthreadsafetycheck.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<hknpThreadSafetyCheck::State & (hknpThreadSafetyCheck::State::*)(volatile const hknpThreadSafetyCheck::State &), &hknpThreadSafetyCheck::State::operator=>;
