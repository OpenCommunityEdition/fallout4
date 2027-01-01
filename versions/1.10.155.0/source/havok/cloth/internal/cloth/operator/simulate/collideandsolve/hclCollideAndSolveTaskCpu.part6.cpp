#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x142029fb0
// _collideAndSolveSingleCollidable<hclPlaneShape,hclPinchedContactHandlerCPU>   hclcollideandsolvetaskcollect.cxx:24
namespace f4m_142029fc0 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define HKMASKALIGN_SPECIAL_MEMBERS
// src: PC_PDB_2019 0x142029fc0 (_collideAndSolveSingleCollidable<hclPlaneShape,hclPinchedContactHandlerCPU>)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#ifndef HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#endif

// src: PC_PDB_2019 layout (hclShape, size 0x18)
class hclShape : public hkReferencedObject
{
public:
    struct hclShapeBufferStorage
    {
        __declspec(align(16)) char m_storage[512];
    };

    int m_type;
};

// src: PC_PDB_2019 layout (hclPlaneShape, size 0x30)
class hclPlaneShape : public hclShape
{
public:
    hkVector4f m_planeEquation; // 0x20

    hclPlaneShape(const hkVector4f& planeEquation);
    static inline void* operator new(size_t, void* p) { return p; }
    static inline void operator delete(void*, void*) {}

    inline hclPlaneShape* createTransformedShape(
        const hkTransformf& transform,
        hclShape::hclShapeBufferStorage& buffer) const;

    inline void getClosestPoint4(
        const hkVector4f* const positions,
        const hkVector4f&,
        const unsigned short* const,
        hkVector4f* const contactPoints,
        hkVector4f* const contactNormals,
        hkVector4f& signedDistances) const;

    inline void getClosestPoint(
        const hkVector4f& position,
        const hkSimdFloat32&,
        unsigned short,
        hkVector4f& contactPoint,
        hkVector4f& contactNormal,
        hkSimdFloat32& signedDistance) const;
};

// src: PC_PDB_2019 0x141dffa30
// @f4-second-body 0x141dffa30
inline void hclPlaneShape::getClosestPoint(
        const hkVector4f& position,
        const hkSimdFloat32&,
        unsigned short,
        hkVector4f& contactPoint,
        hkVector4f& contactNormal,
        hkSimdFloat32& signedDistance) const
{
        const hkVector4f p = m_planeEquation;
        signedDistance = p.dot4xyz1(position);
        contactNormal = m_planeEquation;
        contactPoint.setAddMul(position, contactNormal, -signedDistance);
    }

// src: PC_PDB_2019 0x141dff570 (hclPlaneShape::createTransformedShape)
// @f4-second-body 0x141dff570
inline hclPlaneShape* hclPlaneShape::createTransformedShape(
    const hkTransformf& transform,
    hclShape::hclShapeBufferStorage& buffer) const
{
    hkVector4f transformedPlane;
    transformedPlane._setRotatedDir(transform.getRotation(), m_planeEquation);
    hkSimdFloat32 d;
    d.setSub(m_planeEquation.getComponent(3), transformedPlane.dot<3>(transform.getTranslation()));
    transformedPlane(3) = d.getReal();
    return new (&buffer) hclPlaneShape(transformedPlane);
}

// src: PC_PDB_2019 0x141dff6b0 (hclPlaneShape::getClosestPoint4)
// @f4-second-body 0x141dff6b0
inline void hclPlaneShape::getClosestPoint4(
    const hkVector4f* const positions,
    const hkVector4f&,
    const unsigned short* const,
    hkVector4f* const contactPoints,
    hkVector4f* const contactNormals,
    hkVector4f& signedDistances) const
{
    const hkVector4f plane = m_planeEquation;
    hkVector4f w;
    w.setAll(plane.getComponent(3));
    hkVector4f dist;
    hkVector4fUtil::dot3_1vs4(plane, positions[0], positions[1], positions[2], positions[3], dist);
    dist.add(w);
    const hkSimdFloat32 d0 = dist.getComponent(0);
    const hkSimdFloat32 d1 = dist.getComponent(1);
    const hkSimdFloat32 d2 = dist.getComponent(2);
    const hkSimdFloat32 d3 = dist.getComponent(3);
    hkVector4f p0, p1, p2, p3;
    p0.setSubMul(positions[0], plane, d0);
    p1.setSubMul(positions[1], plane, d1);
    p2.setSubMul(positions[2], plane, d2);
    p3.setSubMul(positions[3], plane, d3);
    contactPoints[0] = p0;
    contactPoints[1] = p1;
    contactPoints[2] = p2;
    contactPoints[3] = p3;
    contactNormals[0] = plane;
    contactNormals[1] = plane;
    contactNormals[2] = plane;
    contactNormals[3] = plane;
    signedDistances = dist;
}

// src: PC_PDB_2019 layout (hclCollidable, size 0x90)
class hclCollidable : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkTransformf m_transform;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkBool m_pinchDetectionEnabled;
    hkInt8 m_pinchDetectionPriority;
    hkReal m_pinchDetectionRadius;
    const hclShape* m_shape;

    inline void getPointVelocity(const hkVector4f& point, hkVector4f& velocityOut) const;
};

// src: PC_PDB_2019 0x142034a40
// @f4-second-body 0x142034a40
inline void hclCollidable::getPointVelocity(const hkVector4f& point, hkVector4f& velocityOut) const
{
        hkVector4f r;
        r.setSub(point, m_transform.getTranslation());
        velocityOut.setCross(m_angularVelocity, r);
        velocityOut.add(m_linearVelocity);
    }

// src: PC_PDB_2019 layout (hclSimClothData)
class hclSimClothData : public hkReferencedObject
{
public:
    struct ParticleData
    {
        float m_mass;
        float m_invMass;
        float m_radius;
        float m_friction;
    };

    struct OverridableSimulationInfo
    {
        hkVector4f m_gravity;
        float m_globalDampingPerSecond;
        float m_collisionTolerance;
        unsigned m_subSteps;
        hkBool m_pinchDetectionEnabled;
        hkBool m_landscapeCollisionEnabled;
        hkBool m_transferMotionEnabled;
    };

    OverridableSimulationInfo m_simulationInfo;
    hkStringPtr m_name;
    hkArray<ParticleData> m_particleDatas;
};

// src: PC_PDB_2019 layout (hclSimClothInstance)
class hclSimClothInstance : public hkReferencedObject
{
public:
    const hclSimClothData* m_simClothData;
    hkArray<hkVector4f> m_particlePositions;
    hkArray<hkVector4f> m_particlePositionsPrevious;
};

// src: PC_PDB_2019 layout (hclContactPointSet::ContactPoint, size 0x30)
class hclContactPointSet
{
public:
    struct ContactPoint
    {
        hkVector4f m_contactPoint;
        hkVector4f m_contactNormal;
        hkVector4f m_contactVelocity;
    };
};

// src: PC_PDB_2019 layout (hclPinchedContactHandlerCPU, size 0x28)
class hclPinchedContactHandlerCPU
{
public:
    hkBool* m_contactEnabledInOut;
    hkBool* m_particlePinchedInOut;
    signed char* m_contactPinchPriorityInOut;
    hclContactPointSet::ContactPoint* m_contactPointsOut;
    unsigned short m_minPinchedParticleIndex;

    inline void pinchedContactLogic(
        unsigned short particleIndex,
        hkSimdFloat32 signedDistance,
        const hkVector4f& contactPoint,
        const hkVector4f& contactNormal,
        const hkVector4f& contactVelocity,
        hkSimdFloat32 pinchDetectionRadius,
        signed char currentCollidablePriority);

    inline void handle1Contact(
        unsigned short particleIndex,
        float signedDistance,
        const hclCollidable* pCollidable,
        const hkVector4f& contactPoint,
        const hkVector4f& contactNormal,
        float particleRadius,
        float particleFriction,
        hkVector4f* currentPositionPtr,
        hkVector4f* previousPositionPtr,
        const hkSimdFloat32& timestep);
};

// src: PC_PDB_2019 0x142034c90 (hclPinchedContactHandlerCPU::pinchedContactLogic)
// @f4-second-body 0x142034c90
inline void hclPinchedContactHandlerCPU::pinchedContactLogic(
    unsigned short particleIndex,
    hkSimdFloat32 signedDistance,
    const hkVector4f& contactPoint,
    const hkVector4f& contactNormal,
    const hkVector4f& contactVelocity,
    hkSimdFloat32 pinchDetectionRadius,
    signed char currentCollidablePriority)
{
    const unsigned short localIndex = static_cast<unsigned short>(particleIndex - m_minPinchedParticleIndex);
    hkBool& contactEnabled = m_contactEnabledInOut[localIndex];
    signed char& pinchPriority = m_contactPinchPriorityInOut[localIndex];
    m_particlePinchedInOut[localIndex] = (pinchPriority >= 0);

    if (currentCollidablePriority > pinchPriority)
    {
        pinchPriority = currentCollidablePriority;
        const hkVector4fComparison mask = (signedDistance + pinchDetectionRadius).signBitSet();
        hclContactPointSet::ContactPoint& contact = m_contactPointsOut[localIndex];
        contact.m_contactPoint.setSelect(mask, contactPoint, contact.m_contactPoint);
        contact.m_contactNormal.setSelect(mask, contactNormal, contact.m_contactNormal);
        contact.m_contactVelocity.setSelect(mask, contactVelocity, contact.m_contactVelocity);
        contactEnabled = (mask.anyIsSet() != 0);
    }
    else if (currentCollidablePriority == pinchPriority)
    {
        contactEnabled = false;
    }
}

// src: PC_PDB_2019 0x142034a80 (hclPinchedContactHandlerCPU::handle1Contact)
// @f4-second-body 0x142034a80
inline void hclPinchedContactHandlerCPU::handle1Contact(
    unsigned short particleIndex,
    float signedDistance,
    const hclCollidable* pCollidable,
    const hkVector4f& contactPoint,
    const hkVector4f& contactNormal,
    float /*particleRadius*/,
    float /*particleFriction*/,
    hkVector4f* /*currentPositionPtr*/,
    hkVector4f* /*previousPositionPtr*/,
    const hkSimdFloat32& /*timestep*/)
{
    hkVector4f contactVelocity;
    pCollidable->getPointVelocity(contactPoint, contactVelocity);
    pinchedContactLogic(
        particleIndex,
        hkSimdFloat32(signedDistance),
        contactPoint,
        contactNormal,
        contactVelocity,
        hkSimdFloat32(pCollidable->m_pinchDetectionRadius),
        pCollidable->m_pinchDetectionPriority);
}

// src: PC_PDB_2019 0x142029fc0
void collideAndSolveSingleCollidable(
    const hclCollidable* pCollidable,
    const hkArrayBase<unsigned short>& particles,
    const hkArrayBase<float>& radii,
    const hkArrayBase<float>& frictions,
    hclSimClothInstance* simClothInstance,
    float timestepf,
    hclPinchedContactHandlerCPU& contactHandler)
{
    const hkSimdFloat32 timestep(timestepf);
    const hkTransformf& collidableTransform = pCollidable->m_transform;
    hclShape::hclShapeBufferStorage buffer;
    const hclPlaneShape* shape =
        static_cast<const hclPlaneShape*>(pCollidable->m_shape)->createTransformedShape(collidableTransform, buffer);

    hkVector4f* positions = simClothInstance->m_particlePositions.begin();
    const unsigned short* particlePtr = particles.begin();

    hkVector4f pinchDetectionRadius;
    pinchDetectionRadius.setAll(hkSimdFloat32::fromFloat(pCollidable->m_pinchDetectionRadius));
    hkVector4f contactNormals[4];
    const unsigned short numQuads = static_cast<unsigned short>(particles.getSize() / 4);
    for (unsigned short i = 0; i < numQuads; ++i)
    {
        const float* __restrict rptr = &radii[i * 4];
        hkVector4f particleRadii;
        particleRadii.load<4, HK_IO_SIMD_ALIGNED>(rptr);

        const unsigned short particleIndices[4] = { particlePtr[0], particlePtr[1], particlePtr[2], particlePtr[3] };
        const unsigned short index0 = particleIndices[0];
        const unsigned short index1 = particleIndices[1];
        const unsigned short index2 = particleIndices[2];
        const unsigned short index3 = particleIndices[3];
        particlePtr += 4;

        hkVector4f particleFrictions;
        hkVector4f particlePositions[4];
        hkVector4f* posPtrs[4];
        posPtrs[0] = positions + index0;
        posPtrs[1] = positions + index1;
        posPtrs[2] = positions + index2;
        posPtrs[3] = positions + index3;
        particlePositions[0].load<4, HK_IO_SIMD_ALIGNED>(&(*posPtrs[0])(0));
        particlePositions[1].load<4, HK_IO_SIMD_ALIGNED>(&(*posPtrs[1])(0));
        particlePositions[2].load<4, HK_IO_SIMD_ALIGNED>(&(*posPtrs[2])(0));
        particlePositions[3].load<4, HK_IO_SIMD_ALIGNED>(&(*posPtrs[3])(0));

        hkVector4f contactPoints[4];
        hkVector4f signedDistances;
        shape->getClosestPoint4(particlePositions, particleRadii, particleIndices, contactPoints, contactNormals, signedDistances);

        signedDistances.sub(particleRadii);
        signedDistances.sub(pinchDetectionRadius);
        particleFrictions.load<4, HK_IO_SIMD_ALIGNED>(&frictions[i * 4]);

        const hkVector4fComparison cmp = signedDistances.lessZero();
        if (cmp.anyIsSet<hkVector4ComparisonMask::MASK_X>())
        {
            contactHandler.handle1Contact(
                index0, signedDistances(0), pCollidable,
                contactPoints[0], contactNormals[0],
                particleRadii(0),
                particleFrictions(0),
                posPtrs[0], &simClothInstance->m_particlePositionsPrevious[index0], timestep);
        }
        if (cmp.anyIsSet<hkVector4ComparisonMask::MASK_Y>())
        {
            contactHandler.handle1Contact(
                index1, signedDistances(1), pCollidable,
                contactPoints[1], contactNormals[1],
                particleRadii(1),
                particleFrictions(1),
                posPtrs[1], &simClothInstance->m_particlePositionsPrevious[index1], timestep);
        }
        if (cmp.anyIsSet<hkVector4ComparisonMask::MASK_Z>())
        {
            contactHandler.handle1Contact(
                index2, signedDistances(2), pCollidable,
                contactPoints[2], contactNormals[2],
                particleRadii(2),
                particleFrictions(2),
                posPtrs[2], &simClothInstance->m_particlePositionsPrevious[index2], timestep);
        }
        if (cmp.anyIsSet<hkVector4ComparisonMask::MASK_W>())
        {
            contactHandler.handle1Contact(
                index3, signedDistances(3), pCollidable,
                contactPoints[3], contactNormals[3],
                particleRadii(3),
                particleFrictions(3),
                posPtrs[3], &simClothInstance->m_particlePositionsPrevious[index3], timestep);
        }
    }

    const unsigned short numRemaining = static_cast<unsigned short>(particles.getSize() & 3);
    for (unsigned short i = 0; i < numRemaining; ++i)
    {
        const unsigned short particleIndex = *particlePtr++;
        hkVector4f contactNormal;
        hkVector4f contactPoint;
        const hkSimdFloat32 particleRadius(simClothInstance->m_simClothData->m_particleDatas[particleIndex].m_radius);
        hkVector4f& particlePosition = simClothInstance->m_particlePositions[particleIndex];
        hkSimdFloat32 signedDistance;
        shape->getClosestPoint(particlePosition, particleRadius, particleIndex, contactPoint, contactNormal, signedDistance);

        signedDistance.sub(particleRadius);
        signedDistance.sub(pinchDetectionRadius.getComponent<0>());
        if (signedDistance.getReal() < 0.0f)
        {
            hkVector4f& prevPosition = simClothInstance->m_particlePositionsPrevious[particleIndex];
            contactHandler.handle1Contact(
                particleIndex, signedDistance.getReal(), pCollidable,
                contactPoint, contactNormal,
                particleRadius.getReal(),
                simClothInstance->m_simClothData->m_particleDatas[particleIndex].m_friction,
                &particlePosition, &prevPosition, timestep);
        }
    }
}
}   // namespace f4m_142029fc0

// @f4 0x14202b8c0
// _collideAndSolveSingleCollidable<hclSphereShape,hclRegularContactHandler>   hclcollideandsolvetaskcollect.cxx:24
namespace f4m_14202b8d0 {
// src: PC_PDB_2019 0x14202b8d0 (_collideAndSolveSingleCollidable<hclSphereShape,hclRegularContactHandler>)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
// Q14: disables default math constructors so stack locals remain uninitialized and match register/frame layout
#ifndef HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#endif

// Four-lane FLT_EPSILON (0x34000000) constant in .data
extern const hkVector4f hclShape_s_kEpsilon;

// src: PC_PDB_2019 layout (hclShape, size 0x18)
class hclShape : public hkReferencedObject
{
public:
    struct hclShapeBufferStorage
    {
        char m_storage[512];
    };

    int m_type;
};

// src: Havok 2014.1 SDK Common/Base/Types/Geometry/Sphere/hkSphere.h
class hkSphere
{
public:
    inline hkSphere() {}
    inline hkSphere(const hkVector4f& pt, float radius)
    {
        m_pos = pt;
        m_pos(3) = radius;
    }
    inline float getRadius() const { return m_pos(3); }
    inline const hkVector4f& getPosition() const { return m_pos; }

protected:
    hkVector4f m_pos;
};

// src: PC_PDB_2019 layout (hclSphereShape, size 0x30)
class hclSphereShape : public hclShape
{
public:
    hclSphereShape(const hkSphere& sphere);

    inline hclSphereShape* createTransformedShape(const hkTransformf& transform, hclShape::hclShapeBufferStorage& buffer) const
    {
        hkVector4f pos;
        pos._setTransformedPos(transform, m_sphere.getPosition());
        const hkSphere s(pos, m_sphere.getRadius());
        return new (&buffer) hclSphereShape(s);
    }

    inline void getClosestPoint(const hkVector4f& pos, const hkSimdFloat32&, unsigned short,
                                hkVector4f& pointOnSurface, hkVector4f& normal, hkSimdFloat32& signedDistance) const
    {
        const hkSimdFloat32 radius(m_sphere.getRadius());
        normal.setSub(pos, m_sphere.getPosition());
        const hkSimdFloat32 distSq = normal.lengthSquared<3>();
        const hkSimdFloat32 invDist = distSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
        normal.mul(invDist);
        signedDistance.setMul(invDist, distSq);
        signedDistance.sub(radius);
        pointOnSurface.setAddMul(m_sphere.getPosition(), normal, radius);
    }

    inline void getClosestPoint4(const hkVector4f* pos, const hkVector4f&, const unsigned short*,
                                 hkVector4f* pointOnSurface, hkVector4f* normal, hkVector4f& signedDistance) const
    {
        // Q14: local value copy of center and scalar temporaries for lanes 0-2 keep the lane 0-2 vs lane 3 dot-product operand order
        const hkVector4f center = m_sphere.getPosition();
        const hkSimdFloat32 radius(m_sphere.getRadius());
        hkVector4f delta0;
        delta0.setSub(pos[0], center);
        hkVector4f delta1;
        delta1.setSub(pos[1], center);
        hkVector4f delta2;
        delta2.setSub(pos[2], center);
        normal[3].setSub(pos[3], center);
        hkVector4f distSq;
        hkVector4Util::dot3_4vs4(delta0, delta0, delta1, delta1, delta2, delta2, normal[3], normal[3], distSq);
        distSq.add(hclShape_s_kEpsilon);
        hkVector4f invDist;
        invDist.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(distSq);
        delta0.mul(invDist.getComponent<0>());
        delta1.mul(invDist.getComponent<1>());
        delta2.mul(invDist.getComponent<2>());
        normal[3].mul(invDist.getComponent<3>());
        normal[0] = delta0;
        normal[1] = delta1;
        normal[2] = delta2;
        pointOnSurface[0].setAddMul(center, delta0, radius);
        pointOnSurface[1].setAddMul(center, delta1, radius);
        pointOnSurface[2].setAddMul(center, delta2, radius);
        pointOnSurface[3].setAddMul(center, normal[3], radius);
        hkVector4f radiusVec;
        radiusVec.setAll(radius);
        signedDistance.setMul(invDist, distSq);
        signedDistance.sub(radiusVec);
    }

    hkSphere m_sphere;
};

// src: PC_PDB_2019 layout (hclCollidable, size 0x90)
class hclCollidable : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkTransformf m_transform;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkBool m_pinchDetectionEnabled;
    hkInt8 m_pinchDetectionPriority;
    hkReal m_pinchDetectionRadius;
    const hclShape* m_shape;
};

// src: PC_PDB_2019 layout (hclSimClothData)
class hclSimClothData : public hkReferencedObject
{
public:
    struct ParticleData
    {
        float m_mass;
        float m_invMass;
        float m_radius;
        float m_friction;
    };

    struct OverridableSimulationInfo
    {
        hkVector4f m_gravity;
        float m_globalDampingPerSecond;
        float m_collisionTolerance;
        unsigned m_subSteps;
        hkBool m_pinchDetectionEnabled;
        hkBool m_landscapeCollisionEnabled;
        hkBool m_transferMotionEnabled;
    };

    OverridableSimulationInfo m_simulationInfo;
    hkStringPtr m_name;
    hkArray<ParticleData> m_particleDatas;
};

// src: PC_PDB_2019 layout (hclSimClothInstance)
class hclSimClothInstance : public hkReferencedObject
{
public:
    const hclSimClothData* m_simClothData;
    hkArray<hkVector4f> m_particlePositions;
    hkArray<hkVector4f> m_particlePositionsPrevious;
};

// src: PC_PDB_2019 layout (hclRegularContactHandler, size 0x1)
class hclRegularContactHandler
{
public:
    inline void handle1Contact(
        unsigned short,
        float,
        const hclCollidable* pCollidable,
        const hkVector4f& contactPoint,
        const hkVector4f& contactNormal,
        const hkSimdFloat32& particleRadius,
        const hkSimdFloat32& particleFriction,
        hkVector4f* currentPosition,
        hkVector4f* previousPosition,
        const hkSimdFloat32& timestep)
    {
        hkVector4f curPosition = *currentPosition;
        hkVector4f prevPosition = *previousPosition;
        hkVector4f delta;
        delta.setSub(curPosition, contactPoint);
        hkSimdFloat32 penetration;
        penetration.setSub(particleRadius, delta.dot<3>(contactNormal));
        hkVector4f newPosition;
        newPosition.setAddMul(curPosition, contactNormal, penetration);

        // Q14: inline collidable point velocity so cross-product operand ordering matches lanes 0-3
        hkVector4f r;
        r.setSub(contactPoint, pCollidable->m_transform.getTranslation());
        hkVector4f contactVelocity;
        contactVelocity.setCross(pCollidable->m_angularVelocity, r);
        contactVelocity.add(pCollidable->m_linearVelocity);

        hkVector4f relDisp;
        relDisp.setSub(newPosition, prevPosition);
        hkVector4f relVel;
        relVel.setSubMul(relDisp, contactVelocity, timestep);
        relVel.subMul(contactNormal, relVel.dot<3>(contactNormal));
        prevPosition.addMul(relVel, particleFriction);
        *currentPosition = newPosition;
        *previousPosition = prevPosition;
    }
};

template <typename TShape, typename TContactHandlerType>
static void _collideAndSolveSingleCollidable(
    const hclCollidable* pCollidable,
    const hkArray<unsigned short>& particles,
    const hkArray<float>& radii,
    const hkArray<float>& frictions,
    hclSimClothInstance* simClothInstance,
    float timestepf,
    TContactHandlerType& contactHandler);

// src: PC_PDB_2019 0x14202b8d0
template <>
void _collideAndSolveSingleCollidable<hclSphereShape, hclRegularContactHandler>(
    const hclCollidable* pCollidable,
    const hkArray<unsigned short>& particles,
    const hkArray<float>& radii,
    const hkArray<float>& frictions,
    hclSimClothInstance* simClothInstance,
    float timestepf,
    hclRegularContactHandler& contactHandler)
{
    const hkSimdFloat32 timestep(timestepf);
    hclShape::hclShapeBufferStorage buffer;
    const hclSphereShape* shape =
        static_cast<const hclSphereShape*>(pCollidable->m_shape)->createTransformedShape(pCollidable->m_transform, buffer);

    hkVector4f* positions = simClothInstance->m_particlePositions.begin();
    hkVector4f* previousPositions = simClothInstance->m_particlePositionsPrevious.begin();
    const unsigned short* particlePtr = particles.begin();

    hkVector4f contactNormals[4];
    const unsigned short numQuads = static_cast<unsigned short>(particles.getSize() / 4);
    for (unsigned short i = 0; i < numQuads; ++i)
    {
        hkVector4f particleRadii;
        particleRadii.load<4, HK_IO_SIMD_ALIGNED>(&radii[i * 4]);

        unsigned short particleIndices[4];
        const unsigned short index0 = particleIndices[0] = particlePtr[0];
        const unsigned short index1 = particleIndices[1] = particlePtr[1];
        const unsigned short index2 = particleIndices[2] = particlePtr[2];
        const unsigned short index3 = particleIndices[3] = particlePtr[3];
        particlePtr += 4;

        hkVector4f particleFrictions;
        hkVector4f particlePositions[4];
        hkVector4f* posPtrs[4];
        posPtrs[0] = positions + index0;
        posPtrs[1] = positions + index1;
        posPtrs[2] = positions + index2;
        posPtrs[3] = positions + index3;
        particlePositions[0].load<4, HK_IO_SIMD_ALIGNED>(&(*posPtrs[0])(0));
        particlePositions[1].load<4, HK_IO_SIMD_ALIGNED>(&(*posPtrs[1])(0));
        particlePositions[2].load<4, HK_IO_SIMD_ALIGNED>(&(*posPtrs[2])(0));
        particlePositions[3].load<4, HK_IO_SIMD_ALIGNED>(&(*posPtrs[3])(0));

        hkVector4f contactPoints[4];
        hkVector4f signedDistances;
        shape->getClosestPoint4(particlePositions, particleRadii, particleIndices, contactPoints, contactNormals, signedDistances);

        signedDistances.sub(particleRadii);
        particleFrictions.load<4, HK_IO_SIMD_ALIGNED>(&frictions[i * 4]);

        const hkVector4fComparison cmp = signedDistances.lessZero();
        if (cmp.anyIsSet<hkVector4ComparisonMask::MASK_X>())
        {
            // Q14: __restrict prevents aliasing reload of previous-position pointer across position store
            hkVector4f* __restrict prevPos = &previousPositions[index0];
            contactHandler.handle1Contact(
                index0, signedDistances(0), pCollidable,
                contactPoints[0], contactNormals[0],
                hkSimdFloat32(particleRadii(0)),
                hkSimdFloat32(particleFrictions(0)),
                posPtrs[0], prevPos, timestep);
        }
        if (cmp.anyIsSet<hkVector4ComparisonMask::MASK_Y>())
        {
            hkVector4f* __restrict prevPos = &previousPositions[index1];
            contactHandler.handle1Contact(
                index1, signedDistances(1), pCollidable,
                contactPoints[1], contactNormals[1],
                hkSimdFloat32(particleRadii(1)),
                hkSimdFloat32(particleFrictions(1)),
                posPtrs[1], prevPos, timestep);
        }
        if (cmp.anyIsSet<hkVector4ComparisonMask::MASK_Z>())
        {
            hkVector4f* __restrict prevPos = &previousPositions[index2];
            contactHandler.handle1Contact(
                index2, signedDistances(2), pCollidable,
                contactPoints[2], contactNormals[2],
                hkSimdFloat32(particleRadii(2)),
                hkSimdFloat32(particleFrictions(2)),
                posPtrs[2], prevPos, timestep);
        }
        if (cmp.anyIsSet<hkVector4ComparisonMask::MASK_W>())
        {
            hkVector4f* __restrict prevPos = &previousPositions[index3];
            contactHandler.handle1Contact(
                index3, signedDistances(3), pCollidable,
                contactPoints[3], contactNormals[3],
                hkSimdFloat32(particleRadii(3)),
                hkSimdFloat32(particleFrictions(3)),
                posPtrs[3], prevPos, timestep);
        }
    }

    const unsigned short numRemaining = static_cast<unsigned short>(particles.getSize() & 3);
    for (unsigned short i = 0; i < numRemaining; ++i)
    {
        const unsigned short particleIndex = *particlePtr++;
        hkVector4f contactNormal;
        hkVector4f contactPoint;
        const hkSimdFloat32 particleRadius(simClothInstance->m_simClothData->m_particleDatas[particleIndex].m_radius);
        hkSimdFloat32 signedDistance;
        shape->getClosestPoint(simClothInstance->m_particlePositions[particleIndex], particleRadius, particleIndex, contactPoint, contactNormal, signedDistance);

        signedDistance.sub(particleRadius);
        if (signedDistance.getReal() < 0.0f)
        {
            contactHandler.handle1Contact(
                particleIndex, signedDistance.getReal(), pCollidable,
                contactPoint, contactNormal,
                particleRadius,
                hkSimdFloat32(simClothInstance->m_simClothData->m_particleDatas[particleIndex].m_friction),
                &simClothInstance->m_particlePositions[particleIndex], &simClothInstance->m_particlePositionsPrevious[particleIndex], timestep);
        }
    }
}
}   // namespace f4m_14202b8d0
