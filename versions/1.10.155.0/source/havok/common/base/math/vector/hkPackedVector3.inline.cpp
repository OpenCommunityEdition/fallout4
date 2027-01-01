// The inline functions and templates of headers that the original's compiler wrote out for hkPackedVector3.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkIntVector;

#include "havok/common/base/math/vector/hkintvector.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned char hkIntVector::getU8<3>() const;
template unsigned char hkIntVector::getU8<7>() const;
template unsigned char hkIntVector::getU8<11>() const;
template struct Emit<void (hkIntVector::*)(const hkIntVector &), &hkIntVector::setHorizontalMaxS32<4>>;
