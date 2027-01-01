#include "f4_common.h"
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"
#include "hknpSolverInfo.h"

// @f4 0x141780bb0
// `anonymous namespace'::setupMotionWeldConfigBodyA   hknpweldingmodifier.cpp:48
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141780bc0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: Havok hkLocalBuffer and PC_PDB_2019 0x141780bc0
template <typename TVertex>
class hkFixedArray
{
public:
    TVertex* begin() { return m_data; }
    const TVertex* begin() const { return m_data; }
protected:
    TVertex* m_data;
    int m_size;
};

template <typename TVertex>
class hkLocalBuffer : public hkFixedArray<TVertex>
{
public:
    int getSize() const { return this->m_size; }
};

struct hknpBody;
struct hknpBodyQuality;
struct hknpMaterial;
class hknpShape;

// src: PC_PDB_2019 0x141751e70. Unused identifier fields use their storage widths.
class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hkUint32 m_firstAttachedBodyId;
    hkUint32 m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    hkUint16 m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    hkUint8 m_cellIndex;
    hkUint8 m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

// src: PC_PDB_2019 0x141780bc0
struct hknpCdBodyBase
{
    const hknpBody* m_body;
    const hknpBodyQuality* m_quality;
    const hknpMotion* m_motion;
    const hknpShape* m_rootShape;
    const hknpMaterial* m_material;
    unsigned int m_shapeKey;
};

class hkcdVertex : public hkVector4f
{
};

class hknpShapeSignals;
class hkRefCountedProperties;
namespace hknpShapeType { enum Enum : int; }

// src: PC_PDB_2019 0x141751e70 and hknpShape virtual methods
class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& bounds) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex* vertices, int numVertices) const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
};

// src: PC_PDB_2019 0x141780bc0
struct hknpCdBody : hknpCdBodyBase
{
    const hknpShape* m_leafShape;
    const hkTransformf* m_transform;
};

// src: PC_PDB_2019 0x141780bc0
struct hkcdWeldingUtil
{
    struct MotionWeldConfig
    {
        hkTransformf m_transformA;
        const hkcdVertex* m_verticesA;
        int m_numVerticesA;
        const void* m_shapeA;
        hkVector4f m_velocityDirection;
        hkVector4f m_velocityDirectionA;
        hkSimdFloat32 m_relLinearVelocity;
        hkSimdFloat32 m_maxAllowedTotalCastDistance;
        hkSimdFloat32 m_gskDistance;
        hkSimdFloat32 m_extraConvexRadius;
        hkSimdFloat32 m_allowedApproachingVelocity;
        hkTransformf m_aTb;
        const hkcdVertex* m_verticesB;
        int m_numVerticesB;
        const void* m_shapeB;
        hkSimdFloat32 m_allowedPenetration;
    };
};

static_assert(sizeof(hknpMotion) == 128, "Motion layout");
static_assert(sizeof(hknpShape) == 48, "Shape layout");
static_assert(sizeof(hkcdVertex) == 16, "Vertex layout");
static_assert(sizeof(hknpCdBodyBase) == 48, "Body base layout");
static_assert(sizeof(hknpCdBody) == 64, "Body layout");
static_assert(sizeof(hkLocalBuffer<hkcdVertex>) == 16, "Local buffer layout");
static_assert(sizeof(hkcdWeldingUtil::MotionWeldConfig) == 320, "Weld configuration layout");

namespace
{
// src: PC_PDB_2019 0x141780bc0
hkResult setupMotionWeldConfigBodyA(const hknpSolverInfo* __restrict solverInfo,
                                    const hknpCdBody& cdBodyA, const hknpCdBodyBase& cdBodyB,
                                    const hkSimdFloat32& accuracy, hkLocalBuffer<hkcdVertex>* vertexBufferA,
                                    hkcdWeldingUtil::MotionWeldConfig& configOut)
{
    configOut.m_transformA = *cdBodyA.m_transform;
    configOut.m_allowedApproachingVelocity.setMul(solverInfo->m_unitScale, hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());

    hkVector4f velocityDifference;
    velocityDifference.setSub(cdBodyA.m_motion->m_linearVelocity, cdBodyB.m_motion->m_linearVelocity);

    hkSimdFloat32 velocityDifferenceLengthSquared = velocityDifference.lengthSquared<3>();
    hkSimdFloat32 minimumVelocityDifferenceSquared;
    minimumVelocityDifferenceSquared.setMul(configOut.m_allowedApproachingVelocity, configOut.m_allowedApproachingVelocity);
    if (velocityDifferenceLengthSquared < minimumVelocityDifferenceSquared)
    {
        return HK_FAILURE;
    }

    // Q14: Keep the inverse length by reference and use one packed multiply for the world direction.
    const hkSimdFloat32& inverseLength = velocityDifferenceLengthSquared.sqrtInverse<HK_ACC_MID, HK_SQRT_IGNORE>();
    configOut.m_velocityDirectionA._setRotatedInverseDir(configOut.m_transformA.getRotation(), velocityDifference);
    configOut.m_velocityDirection.m_quad = _mm_mul_ps(inverseLength.m_real, velocityDifference.m_quad);
    configOut.m_velocityDirectionA.mul(inverseLength);
    configOut.m_relLinearVelocity = inverseLength * velocityDifferenceLengthSquared;

    int numVerticesA = cdBodyA.m_leafShape->getNumberOfSupportVertices();
    configOut.m_verticesA = cdBodyA.m_leafShape->getSupportVertices(vertexBufferA->begin(), numVerticesA);
    configOut.m_numVerticesA = numVerticesA;

    const hkSimdFloat32 castAllowance = solverInfo->m_deltaTime * configOut.m_relLinearVelocity + accuracy;

    hkVector4f oppositeDirectionA;
    oppositeDirectionA.setNeg<4>(configOut.m_velocityDirectionA);

    // Search the same support vertices in the forward and reverse directions.
    const hkVector4f* supportVertices = configOut.m_verticesA;
    hk4xVector4 furthestAlongVerts; furthestAlongVerts.moveLoad(supportVertices);
    hk4xVector4 furthestAgainstVerts; furthestAgainstVerts.moveLoad(supportVertices);

    hk4xSingle alongSingle; alongSingle.setVector(configOut.m_velocityDirectionA);
    hk4xSingle againstSingle; againstSingle.setVector(oppositeDirectionA);

    hk4xReal bestAlongDots; bestAlongDots.setDot<3>(alongSingle, furthestAlongVerts);
    hk4xReal bestAgainstDots; bestAgainstDots.setDot<3>(againstSingle, furthestAgainstVerts);

    // Q14: The paired scan updates both cursors and both counts before the individual tails.
    int remainingAlong;
    const hkVector4f* scanAlong = supportVertices + 4;
    int remainingAgainst;
    remainingAgainst = remainingAlong = numVerticesA - 4;
    const hkVector4f* scanAgainst = supportVertices + 4;
    int jointRemaining = numVerticesA - 4;

    while (jointRemaining > 0)
    {
        hk4xVector4 groupAlongVerts; groupAlongVerts.moveLoad(scanAlong);
        hk4xVector4 groupAgainstVerts; groupAgainstVerts.moveLoad(scanAgainst);

        hk4xReal groupAlongDots; groupAlongDots.setDot<3>(alongSingle, groupAlongVerts);
        hk4xReal groupAgainstDots; groupAgainstDots.setDot<3>(againstSingle, groupAgainstVerts);

        hk4xVector4 broadcastAlong; broadcastAlong.setBroadcast(bestAlongDots);
        hk4xVector4 broadcastAgainst; broadcastAgainst.setBroadcast(bestAgainstDots);

        hk4xMask alongWins; groupAlongDots.greater(broadcastAlong, alongWins);
        hk4xMask againstWins; groupAgainstDots.greater(broadcastAgainst, againstWins);

        bestAlongDots.setSelect(alongWins, groupAlongDots, bestAlongDots);
        furthestAlongVerts.setSelect(alongWins, groupAlongVerts, furthestAlongVerts);
        bestAgainstDots.setSelect(againstWins, groupAgainstDots, bestAgainstDots);
        furthestAgainstVerts.setSelect(againstWins, groupAgainstVerts, furthestAgainstVerts);

        scanAlong += 4;
        scanAgainst += 4;
        remainingAlong -= 4;
        remainingAgainst -= 4;
        jointRemaining -= 4;
    }

    while (remainingAlong > 0)
    {
        hk4xVector4 groupAlongVerts; groupAlongVerts.moveLoad(scanAlong);
        hk4xReal groupAlongDots; groupAlongDots.setDot<3>(alongSingle, groupAlongVerts);

        hk4xVector4 broadcastAlong; broadcastAlong.setBroadcast(bestAlongDots);

        hk4xMask alongWins; groupAlongDots.greater(broadcastAlong, alongWins);

        bestAlongDots.setSelect(alongWins, groupAlongDots, bestAlongDots);
        furthestAlongVerts.setSelect(alongWins, groupAlongVerts, furthestAlongVerts);

        scanAlong += 4;
        remainingAlong -= 4;
    }

    while (remainingAgainst > 0)
    {
        hk4xVector4 groupAgainstVerts; groupAgainstVerts.moveLoad(scanAgainst);
        hk4xReal groupAgainstDots; groupAgainstDots.setDot<3>(againstSingle, groupAgainstVerts);

        hk4xVector4 broadcastAgainst; broadcastAgainst.setBroadcast(bestAgainstDots);

        hk4xMask againstWins; groupAgainstDots.greater(broadcastAgainst, againstWins);

        bestAgainstDots.setSelect(againstWins, groupAgainstDots, bestAgainstDots);
        furthestAgainstVerts.setSelect(againstWins, groupAgainstVerts, furthestAgainstVerts);

        scanAgainst += 4;
        remainingAgainst -= 4;
    }

    // Reduce the four winning lanes in pairs, retaining the original tie order.
    hkVector4f furthestVertex;
    {
        hkVector4fComparison lane1Wins = bestAlongDots.getReal<1>().greater(bestAlongDots.getReal<0>());
        hkVector4fComparison lane3Wins = bestAlongDots.getReal<3>().greater(bestAlongDots.getReal<2>());

        hkSimdFloat32 alongDots01; alongDots01.setSelect(lane1Wins, bestAlongDots.getReal<1>(), bestAlongDots.getReal<0>());
        hkVector4f alongVert01; alongVert01.setSelect(lane1Wins, furthestAlongVerts.getVector<1>(), furthestAlongVerts.getVector<0>());

        hkSimdFloat32 alongDots23; alongDots23.setSelect(lane3Wins, bestAlongDots.getReal<3>(), bestAlongDots.getReal<2>());
        hkVector4f alongVert23; alongVert23.setSelect(lane3Wins, furthestAlongVerts.getVector<3>(), furthestAlongVerts.getVector<2>());

        hkVector4fComparison along01Wins = alongDots01.greater(alongDots23);
        furthestVertex.setSelect(along01Wins, alongVert01, alongVert23);
    }
    hkVector4f nearestVertex;
    {
        hkVector4fComparison lane1Wins = bestAgainstDots.getReal<1>().greater(bestAgainstDots.getReal<0>());
        hkVector4fComparison lane3Wins = bestAgainstDots.getReal<3>().greater(bestAgainstDots.getReal<2>());

        hkSimdFloat32 againstDots01; againstDots01.setSelect(lane1Wins, bestAgainstDots.getReal<1>(), bestAgainstDots.getReal<0>());
        hkVector4f againstVert01; againstVert01.setSelect(lane1Wins, furthestAgainstVerts.getVector<1>(), furthestAgainstVerts.getVector<0>());

        hkSimdFloat32 againstDots23; againstDots23.setSelect(lane3Wins, bestAgainstDots.getReal<3>(), bestAgainstDots.getReal<2>());
        hkVector4f againstVert23; againstVert23.setSelect(lane3Wins, furthestAgainstVerts.getVector<3>(), furthestAgainstVerts.getVector<2>());

        hkVector4fComparison against01Wins = againstDots01.greater(againstDots23);
        nearestVertex.setSelect(against01Wins, againstVert01, againstVert23);
    }

    hkVector4f vertexExtent;
    vertexExtent.setSub(furthestVertex, nearestVertex);

    hkSimdFloat32 halfExtent;
    halfExtent.setMul(vertexExtent.dot<3>(configOut.m_velocityDirectionA), hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());

    configOut.m_maxAllowedTotalCastDistance.setAdd(
        halfExtent + castAllowance, hkSimdFloat32::fromFloat(cdBodyA.m_leafShape->m_convexRadius));

    return HK_SUCCESS;
}

}
}   // namespace f4m_141780bc0
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141782270
// hknpConvexShapeUtil::getSupportingVertices2   hknpconvexshapeutil.inl:28
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace f4m_141782280 {
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_MATH_CONSTRUCTORS

// The class and parameters come from the PDB. The local names are ours.
class hknpConvexShapeUtil
{
public:
    static void getSupportingVertices2(
        const hkVector4f* fvA, int numA, const hkVector4f* fvB, int numB,
        const hkVector4f& directionA, const hkVector4f& directionB,
        hkVector4f* bestAOut, hkVector4f* bestBOut);
};

// src: PC_PDB_2019 0x141782280
void hknpConvexShapeUtil::getSupportingVertices2(
        const hkVector4f* fvA, int numA, const hkVector4f* fvB, int numB,
        const hkVector4f& directionA, const hkVector4f& directionB,
        hkVector4f* bestAOut, hkVector4f* bestBOut)
{
    // Q14: Load A before B here and load both groups before projecting in the paired loop.
    hkMxVectorf<4> bestA;
    bestA.moveLoad(fvA);
    hkMxVectorf<4> bestB;
    bestB.moveLoad(fvB);
    hkMxSinglef<4> axisA;
    axisA.setVector(directionA);
    hkMxSinglef<4> axisB;
    axisB.setVector(directionB);
    hkMxRealf<4> bestDotsA;
    bestDotsA.setDot<3>(axisA, bestA);
    hkMxRealf<4> bestDotsB;
    bestDotsB.setDot<3>(axisB, bestB);

    // Q14: Count down the input sizes and take their minimum directly.
    numA -= 4;
    numB -= 4;
    fvA += 4;
    fvB += 4;

    for (int remainingCommon = numA < numB ? numA : numB; remainingCommon > 0; remainingCommon -= 4)
    {
        hkMxVectorf<4> verticesA;
        verticesA.moveLoad(fvA);
        hkMxVectorf<4> verticesB;
        verticesB.moveLoad(fvB);
        hkMxRealf<4> dotsA;
        dotsA.setDot<3>(axisA, verticesA);
        hkMxRealf<4> dotsB;
        dotsB.setDot<3>(axisB, verticesB);

        // Q14: In all three loops, broadcast the winning dots and update the vertices in place.
        hkMxVectorf<4> broadcastA;
        broadcastA.setBroadcast(bestDotsA);
        hkMxMaskf<4> closerA;
        dotsA.greater(broadcastA, closerA);
        hkMxVectorf<4> broadcastB;
        broadcastB.setBroadcast(bestDotsB);
        hkMxMaskf<4> closerB;
        dotsB.greater(broadcastB, closerB);

        bestDotsA.setSelect(closerA, dotsA, bestDotsA);
        bestA.setSelect(closerA, verticesA, bestA);
        bestDotsB.setSelect(closerB, dotsB, bestDotsB);
        bestB.setSelect(closerB, verticesB, bestB);
        fvA += 4;
        fvB += 4;
        numA -= 4;
        numB -= 4;
    }

    for (; numA > 0; numA -= 4)
    {
        hkMxVectorf<4> vertices;
        vertices.moveLoad(fvA);
        hkMxRealf<4> dots;
        dots.setDot<3>(axisA, vertices);
        hkMxVectorf<4> broadcastA;
        broadcastA.setBroadcast(bestDotsA);
        hkMxMaskf<4> closer;
        dots.greater(broadcastA, closer);
        bestDotsA.setSelect(closer, dots, bestDotsA);
        bestA.setSelect(closer, vertices, bestA);
        fvA += 4;
    }

    for (; numB > 0; numB -= 4)
    {
        hkMxVectorf<4> vertices;
        vertices.moveLoad(fvB);
        hkMxRealf<4> dots;
        dots.setDot<3>(axisB, vertices);
        hkMxVectorf<4> broadcastB;
        broadcastB.setBroadcast(bestDotsB);
        hkMxMaskf<4> closer;
        dots.greater(broadcastB, closer);
        bestDotsB.setSelect(closer, dots, bestDotsB);
        bestB.setSelect(closer, vertices, bestB);
        fvB += 4;
    }

    // Q14: Keep the pair masks and winners in locals and store both final results together.
    // On a tie the lower lane wins each pair, then the second pair wins.
    hkVector4 bestSelectA;
    {
        hkVector4Comparison cmp1gt0 = bestDotsA.getReal<1>().greater(bestDotsA.getReal<0>());
        hkVector4Comparison cmp3gt2 = bestDotsA.getReal<3>().greater(bestDotsA.getReal<2>());

        hkSimdReal bestDotA01;
        bestDotA01.setSelect(cmp1gt0, bestDotsA.getReal<1>(), bestDotsA.getReal<0>());
        hkVector4 bestVertA01;
        bestVertA01.setSelect(cmp1gt0, bestA.getVector<1>(), bestA.getVector<0>());
        hkSimdReal bestDotA23;
        bestDotA23.setSelect(cmp3gt2, bestDotsA.getReal<3>(), bestDotsA.getReal<2>());
        hkVector4 bestVertA23;
        bestVertA23.setSelect(cmp3gt2, bestA.getVector<3>(), bestA.getVector<2>());

        hkVector4Comparison a01GTa23 = bestDotA01.greater(bestDotA23);
        bestSelectA.setSelect(a01GTa23, bestVertA01, bestVertA23);
    }

    hkVector4 bestSelectB;
    {
        hkVector4Comparison cmp1gt0 = bestDotsB.getReal<1>().greater(bestDotsB.getReal<0>());
        hkVector4Comparison cmp3gt2 = bestDotsB.getReal<3>().greater(bestDotsB.getReal<2>());

        hkSimdReal bestDotB01;
        bestDotB01.setSelect(cmp1gt0, bestDotsB.getReal<1>(), bestDotsB.getReal<0>());
        hkVector4 bestVertB01;
        bestVertB01.setSelect(cmp1gt0, bestB.getVector<1>(), bestB.getVector<0>());
        hkSimdReal bestDotB23;
        bestDotB23.setSelect(cmp3gt2, bestDotsB.getReal<3>(), bestDotsB.getReal<2>());
        hkVector4 bestVertB23;
        bestVertB23.setSelect(cmp3gt2, bestB.getVector<3>(), bestB.getVector<2>());

        hkVector4Comparison b01GTb23 = bestDotB01.greater(bestDotB23);
        bestSelectB.setSelect(b01GTb23, bestVertB01, bestVertB23);
    }

    *bestAOut = bestSelectA;
    *bestBOut = bestSelectB;
}
}   // namespace f4m_141782280
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
