// The inline functions and templates of headers that the original's compiler wrote out for hkbPoseMatchingGenerator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkaPoseMatchingUtility;
class __declspec(dllexport) hkbPoseMatchingGenerator;

#include "havok/animation/animation/rig/hkaposematchingutility.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/generator/posematching/hkbposematchinggenerator.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template hkEnum<hkbPoseMatchingGenerator::Mode, signed char>::hkEnum(hkbPoseMatchingGenerator::Mode);
template hkBool hkEnum<hkbPoseMatchingGenerator::Mode, signed char>::operator==(hkbPoseMatchingGenerator::Mode) const;

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
#endif
