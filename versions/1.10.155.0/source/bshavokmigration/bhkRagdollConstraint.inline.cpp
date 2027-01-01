// The inline functions and templates of headers that the original's compiler wrote out for bhkRagdollConstraint.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hkpRagdollConstraintData;
#endif

#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/source/physics/constraint/data/ragdoll/hkpragdollconstraintdata.h"
#endif

#ifdef BETAVERSION
template void NiBinaryStreamLoad<hkTransformf>(NiBinaryStream &, hkTransformf *, unsigned int);
template void NiStreamLoadBinary<hkTransformf>(NiStream &, hkTransformf &);
#endif
