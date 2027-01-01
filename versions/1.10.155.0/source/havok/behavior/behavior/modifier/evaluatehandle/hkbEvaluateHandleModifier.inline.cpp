// The inline functions and templates of headers that the original's compiler wrote out for hkbEvaluateHandleModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbEvaluateHandleModifier;

#include "havok/behavior/behavior/modifier/evaluatehandle/hkbevaluatehandlemodifier.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/utils/hkbhandle.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template hkEnum<hkbEvaluateHandleModifier::HandleChangeMode, signed char>::hkEnum(hkbEvaluateHandleModifier::HandleChangeMode);
template hkEnum<hkbEvaluateHandleModifier::HandleChangeMode, signed char>::hkEnum();
template hkRefPtr<hkbHandle>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkbHandle>::hkRefPtr();
template hkRefPtr<hkbHandle>::~hkRefPtr();
template void hkRefPtr<hkbHandle>::operator=(hkbHandle *);
template hkBool hkEnum<hkbEvaluateHandleModifier::HandleChangeMode, signed char>::operator==(hkbEvaluateHandleModifier::HandleChangeMode) const;
template hkbHandle * hkRefPtr<hkbHandle>::operator->() const;
template hkbHandle * hkRefPtr<hkbHandle>::val() const;

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
#endif
