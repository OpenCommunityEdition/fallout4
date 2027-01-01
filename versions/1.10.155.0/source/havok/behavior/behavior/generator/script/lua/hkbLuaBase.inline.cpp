// The inline functions and templates of headers that the original's compiler wrote out for hkbLuaBase.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalue.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<hkBool (hkbVariableValue::*)() const, &hkbVariableValue::get<class hkBool>>;
