// The inline functions and templates of headers that the original's compiler wrote out for bhkRagdollConstraint.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) bhkRagdollConstraint;
class __declspec(dllexport) hkpRagdollConstraintData;
#endif

#ifdef BETAVERSION
#include <xmmintrin.h>
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/source/physics/constraint/data/ragdoll/hkpragdollconstraintdata.h"
#endif

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template void NiBinaryStreamLoad<hkTransformf>(NiBinaryStream &, hkTransformf *, unsigned int);
template void NiStreamLoadBinary<hkTransformf>(NiStream &, hkTransformf &);
#endif
