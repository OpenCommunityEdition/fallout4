// The inline functions and templates of headers that the original's compiler wrote out for bhkSPCollisionObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) bhkSPCollisionObject;
class __declspec(dllexport) bhkShapePhantom;
#endif

#ifdef BETAVERSION
#include "bshavokmigration/bhkmigrationconvert.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "havok/common/base/math/matrix/hkrotationf.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
template struct Emit<hkRotationf & (*)(hkRotationf &, const NiMatrix3 &), &NI2HKMIGRATION>;
template struct Emit<hkTransformf & (*)(hkTransformf &, const NiTransform &), &NI2HKMIGRATION>;
#endif
