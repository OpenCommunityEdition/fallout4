// The inline functions and templates of headers that the original's compiler wrote out for hkbLuaBase.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalue.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalueset.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<hkBool (hkbVariableValue::*)() const, &hkbVariableValue::get<class hkBool>>;
template signed char hkbVariableValueSet::getWord<signed char>(int) const;
template short hkbVariableValueSet::getWord<short>(int) const;
template hkBool hkbVariableValueSet::getWord<hkBool>(int) const;
