// The inline functions and templates of headers that the original's compiler wrote out for bhkCylinderShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) bhkCylinderShape;
class __declspec(dllexport) hkCylinderShapeCinfo;
class __declspec(dllexport) hkDisplayCylinder;
class __declspec(dllexport) hkpCylinderShape;
class __declspec(dllexport) hkDisplayGeometry;
class __declspec(dllexport) hkContactPoint;
#endif

#ifdef BETAVERSION
#include <xmmintrin.h>
#include "bshavokmigration/bhkmigrationconvert.h"
#include "havok/common/visualize/shape/hkdisplaycylinder.h"
#include "havok/source/common/base/types/physics/contactpoint/hkcontactpoint.h"
#include "havok/source/common/visualize/shape/hkdisplaycylinder.h"
#include "havok/source/common/visualize/shape/hkdisplaygeometry.h"
#endif

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
float (*phkMath_sqrt)(const float) = &hkMath::sqrt;
#endif
