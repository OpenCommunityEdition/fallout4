// The inline functions and templates of headers that the original's compiler wrote out for hknpCharacterContext.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpCharacterContext;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/extensions/charactercontrol/hknpcharactersurfaceinfo.h"
#include "havok/physics/physics/extensions/charactercontrol/statemachine/hknpcharactercontext.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/extensions/charactercontrol/hknpcharactersurfaceinfo.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharactercontext.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
bool (*phkMath_isFinite)(const float) = &hkMath::isFinite;
template bool hkVector4f::isNormalized<3>(float) const;
template hkBool hkEnum<hknpCharacterSurfaceInfo::SupportedState, unsigned char>::operator==(hknpCharacterSurfaceInfo::SupportedState) const;
