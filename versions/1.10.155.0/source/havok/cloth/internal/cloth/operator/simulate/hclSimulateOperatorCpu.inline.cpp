// The inline functions and templates of headers that the original's compiler wrote out for hclSimulateOperatorCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclSimClothInstance;
class __declspec(dllexport) hclConvexHeightFieldShape;
class __declspec(dllexport) hclCollidable;

#include "havok/cloth/cloth/collide/shape/convexheightfield/hclconvexheightfieldshape.h"
#include "havok/cloth/cloth/collide/shape/hclshape.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/action/hclaction.h"
#include "havok/source/cloth/cloth/collide/collisiontriangles/hclcollisionconvexes.h"
#include "havok/source/cloth/cloth/collide/collisiontriangles/hclcollisiontriangles.h"
#include "havok/source/cloth/cloth/collide/hclcollidable.h"
#include "havok/source/cloth/cloth/operator/simulate/hclsimulateoperator.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template hclCollidable * hkAllocate<hclCollidable>(int, int);
template hclSimulateOperator::ParticleInterpolation * hkAllocateStack<hclSimulateOperator::ParticleInterpolation>(int, char const *);
template void hkDeallocateStack<hclSimulateOperator::ParticleInterpolation>(hclSimulateOperator::ParticleInterpolation *, int);
template hkFixedArray<hclSimulateOperator::ParticleInterpolation>::hkFixedArray();
template hkLocalBuffer<hclSimulateOperator::ParticleInterpolation>::hkLocalBuffer(int, char const *);
template hkPadSpu<hclSimulateOperator::ParticleInterpolation *>::hkPadSpu();
template hkLocalBuffer<hclSimulateOperator::ParticleInterpolation>::~hkLocalBuffer();
template void hkPadSpu<hclSimulateOperator::ParticleInterpolation *>::operator=(hclSimulateOperator::ParticleInterpolation *);
template hkBool hkEnum<hclShapeType, int>::operator==(hclShapeType) const;
template hclAction const *const & hkArrayBase<hclAction const *>::operator[](int) const;
template hclSimulateOperator::ParticleInterpolation & hkFixedArray<hclSimulateOperator::ParticleInterpolation>::operator[](int);
template hkPadSpu<hclSimulateOperator::ParticleInterpolation *>::operator hclSimulateOperator::ParticleInterpolation *() const;
template hclCollisionConvexes::Convex const * hkArrayBase<hclCollisionConvexes::Convex>::begin() const;
template hclCollisionTriangles::Triangle const * hkArrayBase<hclCollisionTriangles::Triangle>::begin() const;
template hclCollisionConvexes::Convex const * hkArrayBase<hclCollisionConvexes::Convex>::end() const;
template int hkArrayBase<hclCollisionTriangles::Triangle>::getSize() const;
template hclSimulateOperator::ParticleInterpolation * hkPadSpu<hclSimulateOperator::ParticleInterpolation *>::val() const;
