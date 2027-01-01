// The inline functions and templates of headers that the original's compiler wrote out for bhkCapsuleShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) bhkCapsuleShape;
class __declspec(dllexport) hkCapsuleShapeCinfo;
class __declspec(dllexport) hkpCapsuleShape;
class __declspec(dllexport) hkDisplayCapsule;
#endif

#ifdef BETAVERSION
#include <xmmintrin.h>
#include "bshavokmigration/bhkmigrationconvert.h"
#include "havok/source/common/visualize/shape/hkdisplaycapsule.h"
#endif

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
float (*phkMath_sqrt)(const float) = &hkMath::sqrt;
#endif
