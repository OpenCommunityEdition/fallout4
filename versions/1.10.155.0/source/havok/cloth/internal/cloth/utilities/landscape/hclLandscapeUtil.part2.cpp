#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"

// @f4 0x141fb9720
// collideParticlesAndTriangles   hcllandscapeutil.cpp:498
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141fb9730 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hclCollisionTriangles {
public:
    struct Triangle {
        hkVector4f m_a, m_b, m_c;
    };
};

extern const hkSimdFloat32 DAT_142c7b730, DAT_143828490, DAT_143828480;
extern const hkVector4f clampVector;
extern const hkSimdFloat32 maxLength, maxVector;
extern const float DAT_142eab0c0, DAT_142eab0c4;

class ParticleTriangleIterator {
    int m_flipped;
    const hkAabb16 *__restrict m_current, *__restrict m_other;
    const hkAabb16 *__restrict m_particles, *__restrict m_triangles;
    int m_numParticles, m_numTriangles;

    static __forceinline unsigned yz(const unsigned short *bounds) {
        return *reinterpret_cast<const unsigned *>(&bounds[1]);
    }

    __forceinline void selectRange() {
        m_flipped = m_particles->m_min[0] > m_triangles->m_min[0];
        if (m_flipped) {
            m_current = m_triangles;
            m_other = m_particles;
        } else {
            m_current = m_particles;
            m_other = m_triangles;
        }
    }

    __forceinline void findOverlap() {
        const hkAabb16 *other = m_other;
        const hkAabb16 *current = m_current;
        int flipped = m_flipped;
        do {
            while (other->m_min[0] < current->m_max[0]) {
                unsigned lower = yz(other->m_max) - yz(current->m_min);
                unsigned upper = yz(current->m_max) - yz(other->m_min);
                if (!((upper | lower) & 0x80008000u)) {
                    m_current = current;
                    m_other = other;
                    m_flipped = flipped;
                    return;
                }
                ++other;
            }
            ++(flipped ? m_triangles : m_particles);
            --(flipped ? m_numTriangles : m_numParticles);
            flipped = m_particles->m_min[0] > m_triangles->m_min[0];
            if (flipped) {
                current = m_triangles;
                other = m_particles;
            } else {
                current = m_particles;
                other = m_triangles;
            }
        } while (isValid());
    }

public:
    __forceinline ParticleTriangleIterator(const hkAabb16 *particles, int numParticles,
                                            const hkAabb16 *triangles, int numTriangles)
        : m_particles(particles), m_triangles(triangles),
          m_numParticles(numParticles), m_numTriangles(numTriangles) {
        selectRange();
        findOverlap();
    }

    __forceinline bool isValid() const { return m_numParticles > 0 && m_numTriangles > 0; }
    __forceinline void next() {
        ++m_other;
        findOverlap();
    }
    __forceinline void getKeys(unsigned &particle, unsigned &triangle) const {
        const hkAabb16 *p, *t;
        if (m_flipped) {
            p = m_other;
            t = m_triangles;
        } else {
            p = m_particles;
            t = m_other;
        }
        triangle = t->m_key;
        particle = p->m_key;
    }
};

static __forceinline float contactWeight(float exponent) {
    union { int bits; float weight; } result;
    result.bits = static_cast<int>(hkMath::max2(-87.0f, exponent) * DAT_142eab0c0 + DAT_142eab0c4);
    return result.weight;
}

struct TriangleCache {
    unsigned lastTriangle;
    hkVector4f ab, ac, bc, normal, sideAB, sideAC, sideBC, lengths;
    hkSimdFloat32 areaWeight;
    __forceinline TriangleCache() : lastTriangle(~0u) {
        ab.setZero();
        ac.setZero();
        bc.setZero();
        normal.setZero();
        lengths.setZero();
        sideAB.setZero();
        sideAC.setZero();
        sideBC.setZero();
        areaWeight = DAT_143828480;
    }
    __forceinline void update(const hclCollisionTriangles::Triangle &triangle, unsigned triangleIndex,
                  const hkSimdFloat32 &areaLimit, const hkSimdFloat32 &invAreaLimit) {
        if (lastTriangle != triangleIndex) {
            ab.setSub(triangle.m_b, triangle.m_a);
            ac.setSub(triangle.m_c, triangle.m_a);
            bc.setSub(triangle.m_c, triangle.m_b);
            normal.setCross(ab, bc);
            hkVector4f squared, inverse;
            hkVector4Util::dot3_4vs4(ab, ab, ac, ac, bc, bc, normal, normal, squared);
            inverse.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_IGNORE>(squared);
            lengths.setMul(squared, inverse);
            ab.mul(inverse.getComponent<0>());
            ac.mul(inverse.getComponent<1>());
            bc.mul(inverse.getComponent<2>());
            normal.mul(inverse.getComponent<3>());
            sideAB.setCross(ab, normal);
            sideAC.setCross(normal, ac);
            sideBC.setCross(bc, normal);
            areaWeight.setMin(lengths.getComponent<3>(), areaLimit);
            areaWeight.mul(invAreaLimit);
            lastTriangle = triangleIndex;
        }
    }
};

// src: PC_PDB_2019 0x141fb9730
void collideParticlesAndTriangles(const hkVector4f *__restrict particlePositions,
    const hkVector4f *__restrict prevParticlePositions, int numActiveParticles,
    hkAabb16 *__restrict particleAabbs, const hclCollisionTriangles::Triangle *__restrict triangles,
    int numTriangles, const hkAabb16 *__restrict triangleAabbs, const hkSimdFloat32 &radius,
    hkVector4f *__restrict contactPlanes) {
    const hkSimdFloat32 radiusSq = radius * radius + DAT_142c7b730;
    const hkSimdFloat32 areaLimit = radiusSq * DAT_143828490;
    hkSimdFloat32 invAreaLimit;
    invAreaLimit.setReciprocal(areaLimit);
    const hkSimdFloat32 scale = -DAT_143828490 / radiusSq;
    TriangleCache cache;
    ParticleTriangleIterator iter(particleAabbs, numActiveParticles, triangleAabbs, numTriangles);
    for (; iter.isValid(); iter.next()) {
        unsigned particleIndex, triangleIndex;
        iter.getKeys(particleIndex, triangleIndex);
        const hclCollisionTriangles::Triangle triangle = triangles[triangleIndex];
        cache.update(triangle, triangleIndex, areaLimit, invAreaLimit);
        const hkVector4f &position = particlePositions[particleIndex];
        hkVector4f fromA, fromB, projection, sides;
        fromA.setSub(position, triangle.m_a);
        fromB.setSub(position, triangle.m_b);
        hkVector4Util::dot3_4vs4(cache.ab, fromA, cache.ac, fromA, cache.bc, fromB, cache.normal, fromA, projection);
        hkVector4Util::dot3_3vs3(cache.sideAB, fromA, cache.sideAC, fromA, cache.sideBC, fromB, sides);
        sides.setXYZ_0(sides);
        hkVector4f upper, clamped;
        upper.setXYZ_W(cache.lengths, maxLength);
        clamped.setMax(projection, clampVector);
        clamped.setMin(clamped, upper);
        hkVector4f onAB, onAC, onBC, onFace;
        onAB.setAddMul(triangle.m_a, cache.ab, clamped.getComponent<0>());
        onAC.setAddMul(triangle.m_a, cache.ac, clamped.getComponent<1>());
        onBC.setAddMul(triangle.m_b, cache.bc, clamped.getComponent<2>());
        onFace.setSubMul(position, cache.normal, clamped.getComponent<3>());

        hkVector4f dAB, dAC, dBC, dFace, distances;
        dAB.setSub(onAB, position);
        dAC.setSub(onAC, position);
        dBC.setSub(onBC, position);
        dFace.setSub(onFace, position);
        hkVector4Util::dot3_4vs4(dAB, dAB, dAC, dAC, dBC, dBC, dFace, dFace, distances);
        const hkSimdFloat32 distAB = distances.getComponent<0>();
        const hkSimdFloat32 distAC = distances.getComponent<1>();
        const hkSimdFloat32 distBC = distances.getComponent<2>();
        hkSimdFloat32 distFace;
        distFace = distances.getComponent<3>();
        onAB.setW(distAB);
        onAC.setW(distAC);
        onBC.setW(distBC);
        onFace.setW(distFace);
        distFace.setSelect(sides.horizontalMax<4>().lessEqualZero(), distFace, maxVector);
        const hkVector4fComparison first = distAB.less(distAC);
        const hkVector4fComparison second = distBC.less(distFace);
        hkSimdFloat32 firstDistance, secondDistance;
        firstDistance.setSelect(first, distAB, distAC);
        secondDistance.setSelect(second, distBC, distFace);
        hkVector4f firstPoint, secondPoint, closest;
        firstPoint.setSelect(first, onAB, onAC);
        secondPoint.setSelect(second, onBC, onFace);
        closest.setSelect(firstDistance.less(secondDistance), firstPoint, secondPoint);
        const float contribution = contactWeight((closest.getComponent<3>() * scale).getReal());
        hkVector4f plane;
        plane.setXYZ_W(cache.normal, -projection.getComponent<3>());
        hkSimdFloat32 weight;
        weight.load<1>(&contribution);
        contactPlanes[particleIndex].addMul(plane, weight * cache.areaWeight);
    }
}
}   // namespace f4m_141fb9730
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141fbcae0
// collideParticlesAndConvex<hclTaperedCapsuleShape>   hcllandscapeutilcollidewithconvex.cxx:23
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141fbcaf0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern const hkQuadFloat32 DAT_142c7b730;   // 1e-4 in all four lanes

struct hclShape
{
	struct hclShapeBufferStorage
	{
		__declspec(align(16)) char m_storage[512];
	};
};

struct hclCollisionConvexes
{
	struct Convex
	{
		const hclShape* m_convex;
		hkTransformf m_transform;
		hkAabb m_aabb;
	};
};

class hclTaperedCapsuleShape : public hclShape
{
public:
	hclTaperedCapsuleShape* createTransformedShape(const hkTransformf& transform, hclShape::hclShapeBufferStorage& buffer) const;

	void getClosestPoint(const hkVector4f& pos, const hkSimdFloat32& tolerance, unsigned short particleIndex,
		hkVector4f& point, hkVector4f& normal, hkSimdFloat32& dist) const;

	void getClosestPoint4(const hkVector4f positions[4], const hkVector4f& tolerance, const unsigned short particleIndices[4],
		hkVector4f points[4], hkVector4f normals[4], hkVector4f& dists) const;
};

// exp(x) for x clamped at -87, with the bias constants folded into one
static inline hkFloat32 computeFactor(hkFloat32 x)
{
	const hkFloat32 v = hkMath::max2(-87.0f, x);
	union { float f; int i; } u; u.i = (int)(12102203 * v + (1065353216 - 545947));
	return u.f;
}

template <typename SHAPE>
void collideParticlesAndConvex(const hkVector4f* __restrict particlePositions, const hkVector4f* __restrict prevParticlePositions,
	int numActiveParticles, hkAabb16* __restrict particleAabbs, const hclCollisionConvexes::Convex* convex,
	const hkSimdFloat32& radius, const hkSimdFloat32& collisionTolerance, hkVector4f* __restrict contactPlanes)
{
	hkSimdFloat32 eps; eps.m_real = DAT_142c7b730;
	const hkSimdFloat32 radiusSquared = radius * radius + eps;
	hkSimdFloat32 zero; zero.setZero();
	const hkSimdFloat32 negTwo = zero - hkSimdFloat32::getConstant<HK_QUADREAL_2>();
	hkSimdFloat32 invRadiusSquared; invRadiusSquared.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(radiusSquared);
	hkSimdFloat32 scale = negTwo; scale.mul(invRadiusSquared);

	hclShape::hclShapeBufferStorage buffer;
	const SHAPE* shape = static_cast<const SHAPE*>(convex->m_convex)->createTransformedShape(convex->m_transform, buffer);


	const int numGrouped = numActiveParticles - numActiveParticles % 4;
	for (int i = 0; i < numGrouped; i += 4)
	{
		unsigned short particleIndex[4];
		particleIndex[1] = particleAabbs[i + 1].m_key;
		particleIndex[2] = particleAabbs[i + 2].m_key;
		particleIndex[0] = particleAabbs[i + 0].m_key;
		particleIndex[3] = particleAabbs[i + 3].m_key;

		hkVector4f poss[4];
		poss[0] = *hkAddByteOffsetConst(particlePositions, particleIndex[0] * hkUint32(sizeof(hkVector4f)));
		poss[1] = *hkAddByteOffsetConst(particlePositions, particleIndex[1] * hkUint32(sizeof(hkVector4f)));
		poss[2] = *hkAddByteOffsetConst(particlePositions, particleIndex[2] * hkUint32(sizeof(hkVector4f)));
		poss[3] = *hkAddByteOffsetConst(particlePositions, particleIndex[3] * hkUint32(sizeof(hkVector4f)));
		poss[0].setW(zero);
		poss[1].setW(zero);
		poss[2].setW(zero);
		poss[3].setW(zero);

		hkVector4f curs[4];
		curs[0] = poss[0];
		curs[1] = poss[1];
		curs[2] = poss[2];
		curs[3] = poss[3];

		hkVector4f tolerance; tolerance.setAll(collisionTolerance);
		hkVector4f normals[4];
		normals[0].setZero();
		normals[1].setZero();
		normals[2].setZero();
		normals[3].setZero();
		hkVector4f dists;
		shape->getClosestPoint4(poss, tolerance, particleIndex, curs, normals, dists);

		dists.mul(dists);
		dists.mul(scale);

		const hkSimdFloat32 f0 = hkSimdFloat32::fromFloat(computeFactor(dists.getComponent<0>().getReal()));
		hkVector4f f1; f1.setAll(computeFactor(dists.getComponent<1>().getReal()));
		hkVector4f f2; f2.setAll(computeFactor(dists.getComponent<2>().getReal()));
		hkVector4f f3; f3.setAll(computeFactor(dists.getComponent<3>().getReal()));

		hkVector4f deltas[4];
		deltas[0].setSub(curs[0], poss[0]);
		deltas[1].setSub(curs[1], poss[1]);
		deltas[2].setSub(curs[2], poss[2]);
		deltas[3].setSub(curs[3], poss[3]);
		hkVector4f dots;
		hkVector4Util::dot3_4vs4(deltas[0], normals[0], deltas[1], normals[1], deltas[2], normals[2], deltas[3], normals[3], dots);

		hkSimdFloat32 offsets[4] = { dots.getComponent<0>(), dots.getComponent<1>(), dots.getComponent<2>(), dots.getComponent<3>() };
		normals[0].setW(offsets[0]);
		normals[1].setW(offsets[1]);
		normals[2].setW(offsets[2]);
		normals[3].setW(offsets[3]);
		normals[0].mul(f0);
		normals[1].mul(f1);
		normals[2].mul(f2);
		normals[3].mul(f3);

		contactPlanes[particleIndex[0]].add(normals[0]);
		contactPlanes[particleIndex[1]].add(normals[1]);
		hkVector4f& plane2 = contactPlanes[particleIndex[2]];
		plane2.add(normals[2]);
		hkVector4f& plane3 = contactPlanes[particleIndex[3]];
		plane3.add(normals[3]);
	}

	for (int i = numGrouped; i < numActiveParticles; i++)
	{
		const unsigned short particleIndex = particleAabbs[i].m_key;
		const hkVector4f& position = particlePositions[particleIndex];
		hkVector4f pos; pos.setXYZ_0(position);
		hkVector4f normal; normal.setZero();
		hkSimdFloat32 dist;
		hkVector4f cur = pos;
		shape->getClosestPoint(pos, collisionTolerance, particleIndex, cur, normal, dist);

		hkVector4f diff; diff.setSub(cur, pos);
		dist = dist * dist * scale;
		hkVector4f f; f.setAll(computeFactor(dist.getReal()));
		hkVector4f plane; plane.setXYZ_W(normal, diff.dot<3>(normal));
		plane.mul(f);
		contactPlanes[particleIndex].add(plane);
	}
}

// src: PC_PDB_2019 0x141fbcaf0
template void collideParticlesAndConvex<hclTaperedCapsuleShape>(const hkVector4f* __restrict particlePositions, const hkVector4f* __restrict prevParticlePositions,
	int numActiveParticles, hkAabb16* __restrict particleAabbs, const hclCollisionConvexes::Convex* convex,
	const hkSimdFloat32& radius, const hkSimdFloat32& collisionTolerance, hkVector4f* __restrict contactPlanes);
}   // namespace f4m_141fbcaf0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141fbd8a0
// releaseStuckLinkParticlesBatch   hcllandscapeutil.cpp:316
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("NDEBUG")
namespace f4m_141fbd8b0 {
#define NDEBUG
#define HK_DISABLE_MATH_CONSTRUCTORS

inline hkVector4fComparison stretchedLinks(
    const hkVector4f* particlePositions, const unsigned short* indexAs, const unsigned short* indexBs,
    const float* restLengths, const hkSimdFloat32& stretchFactorSquared)
{
    hkVector4f delta0;
    delta0.setSub(particlePositions[indexBs[0]], particlePositions[indexAs[0]]);
    hkVector4f delta1;
    delta1.setSub(particlePositions[indexBs[1]], particlePositions[indexAs[1]]);
    hkVector4f delta2;
    delta2.setSub(particlePositions[indexBs[2]], particlePositions[indexAs[2]]);
    hkVector4f delta3;
    delta3.setSub(particlePositions[indexBs[3]], particlePositions[indexAs[3]]);
    hkVector4f distanceSquared;
    hkVector4fUtil::dot3_4vs4(delta0, delta0, delta1, delta1, delta2, delta2, delta3, delta3, distanceSquared);
    hkVector4f threshold;
    threshold.load<4, HK_IO_NATIVE_ALIGNED>(restLengths);
    threshold.mul(threshold);
    threshold.mul(stretchFactorSquared);
    return threshold.less(distanceSquared);
}

inline void releaseStretchedLinks(hkVector4f* contactPlanes, const unsigned short* indexAs, const unsigned short* indexBs, const hkVector4fComparison& release)
{
    const int bits = release.getMask();
    if (bits != 0) {
        if (bits & 1) {
            contactPlanes[indexAs[0]].setZero();
            contactPlanes[indexBs[0]].setZero();
        }
        if (bits & 2) {
            contactPlanes[indexAs[1]].setZero();
            contactPlanes[indexBs[1]].setZero();
        }
        if (bits & 4) {
            contactPlanes[indexAs[2]].setZero();
            contactPlanes[indexBs[2]].setZero();
        }
        if (bits & 8) {
            contactPlanes[indexAs[3]].setZero();
            contactPlanes[indexBs[3]].setZero();
        }
    }
}

// src: PC_PDB_2019 0x141fbd8b0
void releaseStuckLinkParticlesBatch(
    const hkVector4f* __restrict particlePositions, hkVector4f* __restrict contactPlanes,
    const unsigned short* __restrict indexAs, const unsigned short* __restrict indexBs,
    const float* __restrict restLengths, const hkSimdFloat32& stretchFactorSquared)
{
    hkVector4fComparison release0 = stretchedLinks(particlePositions, indexAs, indexBs, restLengths, stretchFactorSquared);
    hkVector4fComparison release1 = stretchedLinks(particlePositions, indexAs + 4, indexBs + 4, restLengths + 4, stretchFactorSquared);
    hkVector4fComparison release2 = stretchedLinks(particlePositions, indexAs + 8, indexBs + 8, restLengths + 8, stretchFactorSquared);
    hkVector4fComparison release3 = stretchedLinks(particlePositions, indexAs + 12, indexBs + 12, restLengths + 12, stretchFactorSquared);
    hkVector4fComparison firstHalf, secondHalf, any;
    firstHalf.setOr(release1, release0);
    secondHalf.setOr(release3, release2);
    any.setOr(secondHalf, firstHalf);
    if (!any.anyIsSet())
        return;
    releaseStretchedLinks(contactPlanes, indexAs, indexBs, release0);
    releaseStretchedLinks(contactPlanes, indexAs + 4, indexBs + 4, release1);
    releaseStretchedLinks(contactPlanes, indexAs + 8, indexBs + 8, release2);
    releaseStretchedLinks(contactPlanes, indexAs + 12, indexBs + 12, release3);
}
}   // namespace f4m_141fbd8b0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("NDEBUG")
