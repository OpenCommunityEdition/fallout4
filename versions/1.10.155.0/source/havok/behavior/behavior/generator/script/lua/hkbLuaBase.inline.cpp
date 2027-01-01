// The inline functions and templates of headers that the original's compiler wrote out for hkbLuaBase.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkQsTransformf;
class __declspec(dllexport) hkQuaternionf;
class __declspec(dllexport) hkVector4f;
class __declspec(dllexport) hkbLineDockingTarget;
class __declspec(dllexport) hkbPlaneDockingTarget;
class __declspec(dllexport) hkbCharacter;
class __declspec(dllexport) hkColor;

#include <xmmintrin.h>
#include "havok/behavior/behavior/driver/docking/target/line/hkblinedockingtarget.h"
#include "havok/behavior/behavior/driver/docking/target/plane/hkbplanedockingtarget.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/color/hkcolor.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/driver/docking/target/hkbdockingtarget.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalue.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalueset.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/common/base/container/hkcontainerallocators.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
bool (*phkMath_clamp_bool_bool_bool)(bool, bool, bool) = &hkMath::clamp<bool, bool, bool>;
signed char (*phkMath_clamp_signed_char_signed_char_signed_char)(signed char, signed char, signed char) = &hkMath::clamp<signed char, signed char, signed char>;
short (*phkMath_clamp_short_short_short)(short, short, short) = &hkMath::clamp<short, short, short>;
int (*phkMath_clamp_int_int_int)(int, int, int) = &hkMath::clamp<int, int, int>;
template struct Emit<hkBool (hkbVariableValue::*)() const, &hkbVariableValue::get<class hkBool>>;
template signed char hkbVariableValueSet::getWord<signed char>(int) const;
template short hkbVariableValueSet::getWord<short>(int) const;
template hkBool hkbVariableValueSet::getWord<hkBool>(int) const;
template bool hkVector4f::isNormalized<4>(float) const;
template hkSimdFloat32 const hkVector4f::length<4>() const;
template hkSimdFloat32 const hkVector4f::normalizeWithLength<3, (hkMathAccuracyMode)2, (hkMathNegSqrtMode)1>();
template hkSimdFloat32 const hkVector4f::normalizeWithLength<4, (hkMathAccuracyMode)1, (hkMathNegSqrtMode)1>();
template void hkVector4f::setDot<3>(hkVector4f const &, hkVector4f const &);
template void hkVector4f::setDot<4>(hkVector4f const &, hkVector4f const &);
template void hkbBehaviorGraph::setVariableValueQuad<hkQuaternionf>(int, hkQuaternionf const &);
template void hkbBehaviorGraph::setVariableValueQuad<hkVector4f>(int, hkVector4f const &);
template void hkbBehaviorGraph::setVariableValueWord<signed char>(int, signed char, bool);
template void hkbBehaviorGraph::setVariableValueWord<short>(int, short, bool);
template void hkbBehaviorGraph::setVariableValueWord<int>(int, int, bool);
template void hkbBehaviorGraph::setVariableValueWord<float>(int, float, bool);
template void hkbBehaviorGraph::setVariableValueWord<bool>(int, bool, bool);
template void hkbVariableValueSet::setWord<signed char>(int, signed char);
template void hkbVariableValueSet::setWord<short>(int, short);
template hkLocalArray<char const *>::hkLocalArray(int);
template hkLocalArray<char const *>::~hkLocalArray();
template void hkRefPtr<hkbDockingTarget>::operator=(hkbDockingTarget *);
template hkbVariableBounds & hkArrayBase<hkbVariableBounds>::operator[](int);
template hkBool hkLocalArray<char const *>::wasReallocated() const;

template char * hkArray<char, hkContainerHeapAllocator>::expandBy(int);
