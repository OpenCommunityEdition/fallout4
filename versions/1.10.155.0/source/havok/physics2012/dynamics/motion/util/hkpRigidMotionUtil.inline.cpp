// The inline functions and templates of headers that the original's compiler wrote out for hkpRigidMotionUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hkSimdFloat32;
class __declspec(dllexport) hkVector4f;
class __declspec(dllexport) hkIntVector;
#endif

#ifdef BETAVERSION
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics/constraintsolver/accumulator/hkpvelocityaccumulator.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#endif

#ifdef BETAVERSION
template void hkVector4f::setConstant<29>();
template void hkVector4f::setConstant<30>();
template void hkVector4f::setConstant<31>();
template void hkEnum<hkpVelocityAccumulator::hkpAccumulatorContext, unsigned char>::operator=(hkpVelocityAccumulator::hkpAccumulatorContext);
template void hkEnum<hkpVelocityAccumulator::hkpAccumulatorType, unsigned char>::operator=(hkpVelocityAccumulator::hkpAccumulatorType);
#endif
