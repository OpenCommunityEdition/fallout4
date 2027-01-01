#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <type_traits>
#include "hkAabb16.h"

// @f4 0x141910da0
// setupManifoldAndCvxManifoldCache   hknpcollision2dfastprocessutil.inl:320
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141910db0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
struct hknpCollisionFlags : hkFlags<void, int> {};

struct hknpBody {
  hkTransformf m_transform;
  hknpCollisionFlags m_flags;
};

struct hknpBodyQuality {
  int m_priority;
  unsigned m_supportedFlags, m_requestedFlags;
};

struct hknpMotion {
  char m_motionState[56];
  unsigned short m_motionPropertiesId;
};

class hknpMaterial {
public:
  char m_nameAndOwnership[12];
  hknpCollisionFlags m_flags;
};

struct hknpCdBodyBase {
  const hknpBody *m_body;
  const hknpBodyQuality *m_quality;
  const hknpMotion *m_motion;
  const class hknpShape *m_rootShape;
  const hknpMaterial *m_material;
  unsigned m_shapeKey;
};

struct hknpMotionProperties {
  unsigned m_isExclusive;
  hknpCollisionFlags m_flags;
  char m_parameters[56];
};

class hknpModifierSharedData;
class hknpSimulationThreadContext;
struct hknpCollisionCacheDestructReason {
  enum Enum : int;
};

class hknpManifoldCollisionCache;
struct hknpManifold {
  char m_contactGeometry[144];
  unsigned char m_manifoldType, m_useIncreasedIterations, m_isNewSurface, m_isNewManifold;
  int m_numVerticesOfQuad;
  const hknpMaterial *m_materialB;
  unsigned m_shapeKeyA, m_shapeKeyB;
  hknpManifoldCollisionCache *m_collisionCache, *m_collisionCacheInMainMemory;
  hkVector4f m_comAOffset, m_comBOffset, m_invInertiaAndMassFactorA, m_invInertiaAndMassFactorB;
};

class hknpManifoldCollisionCache {
public:
  unsigned m_bodies[2];
  unsigned char m_type, m_sizeDiv16, m_scratch, m_properties;
  unsigned short m_linearTim, m_qualityFlagsOrTriggerFlags;
  char m_gskCache[5];
  unsigned char m_propertyKeysUsed;
  unsigned short m_shapeBmaterialId;
  unsigned m_propertyOffsets;
  unsigned m_separatingNormal;
  unsigned m_manifoldSolverInfo;
  hknpCollisionFlags m_collisionFlags;
  void demoteToCvxCvxCache() {
    m_propertyKeysUsed = 0;
    m_propertyOffsets = 0;
    m_properties = 0;
    m_sizeDiv16 = 2;
  }
  void setFrictionAndRestitution(const hknpMaterial &, const hknpMaterial &);
  void fireManifoldDestroyed(const hknpSimulationThreadContext &, const hknpModifierSharedData &,
                             const hknpCdBodyBase &, const hknpCdBodyBase &,
                             hknpCollisionCacheDestructReason::Enum);
};

class hknpModifier {
public:
  struct ManifoldCreatedCallbackInput {
    hknpManifoldCollisionCache *m_collisionCache;
    hknpManifoldCollisionCache *m_collisionCacheInMainMemory;
    hknpManifold *m_manifold;
  };
  virtual ~hknpModifier();
  virtual void getEnabledFunctions();
  virtual void manifoldCreatedCallback(const hknpSimulationThreadContext &,
                                       const hknpModifierSharedData &, const hknpCdBodyBase &,
                                       const hknpCdBodyBase &, ManifoldCreatedCallbackInput &);
  virtual void manifoldProcessCallback(const hknpSimulationThreadContext &,
                                       const hknpModifierSharedData &, const hknpCdBodyBase &,
                                       const hknpCdBodyBase &, hknpManifold &);
  virtual void manifoldDestroyedCallback(const hknpSimulationThreadContext &,
                                         const hknpModifierSharedData &, const hknpCdBodyBase &,
                                         const hknpCdBodyBase &, hknpManifoldCollisionCache *, int);
};

struct hknpWeldingModifier {
  virtual ~hknpWeldingModifier();
  struct WeldingInfo {
    unsigned m_qualityFlags;
  };
  virtual void postMeshCollideCallback(const hknpSimulationThreadContext &,
                                       const hknpModifierSharedData &, WeldingInfo &,
                                       const hknpCdBodyBase &, const hknpCdBodyBase &,
                                       hknpManifold *, int);
};

struct hknpModifierManager {
  struct ModifierEntry {
    hknpCollisionFlags m_enablingFlags;
    hknpModifier *m_modifier;
  };
  struct ModifierEntries {
    unsigned m_allEnablingFlags;
    int m_numModifiers;
    ModifierEntry m_entries[8];
  };
  ModifierEntries m_modifiersPerFunction[10];
  hknpWeldingModifier *m_neighborWeldingModifier, *m_motionWeldingModifier,
      *m_triangleWeldingModifier;
  char m_detectors[136];
  hknpCollisionFlags m_globalBodyFlags;
};

class hknpSimulationThreadContext {
public:
  char m_libraries[40];
  hkPadSpu<const hknpMotionProperties *> m_motionProperties;
  hkPadSpu<hknpModifierManager *> m_modifierManager;
};
// The cache and output stores leave both input materials live for the friction update.
// The main-memory slot is unused here. Both cache fields receive the same pointer.
// src: PC_PDB_2019 0x141910db0
int setupManifoldAndCvxManifoldCache(
    const hknpSimulationThreadContext &tl, const hknpModifierSharedData &sharedData,
    const hknpCdBodyBase &cdBodyA, const hknpCdBodyBase &cdBodyB, int delayProcessCallback,
    int numContactPoints, hknpManifoldCollisionCache *__restrict manifoldCache,
    hknpManifoldCollisionCache *cacheOnPpu, unsigned cacheQualityFlags,
    hknpManifold *__restrict manifoldOut, int numManifoldsGenerated) {
  if (numContactPoints) {
    manifoldOut->m_shapeKeyA = cdBodyA.m_shapeKey;
    const hknpMaterial *materialB = cdBodyB.m_material;
    manifoldOut->m_shapeKeyB = cdBodyB.m_shapeKey;
    manifoldOut->m_collisionCache = manifoldCache;
    manifoldOut->m_materialB = materialB;
    manifoldOut->m_collisionCacheInMainMemory = manifoldCache;
    manifoldOut->m_manifoldType = 0;
    manifoldOut->m_useIncreasedIterations = (cacheQualityFlags >> 6) & 1;
    manifoldOut->m_comAOffset.setZero();
    manifoldOut->m_comBOffset.setZero();
    manifoldOut->m_invInertiaAndMassFactorA.setConstant<HK_QUADREAL_1>();
    manifoldOut->m_invInertiaAndMassFactorB.setConstant<HK_QUADREAL_1>();
    ++numManifoldsGenerated;
    manifoldOut->m_isNewManifold = 0;

    hknpCollisionFlags combinedBodyAndMaterialFlags;
    combinedBodyAndMaterialFlags.setAll(
        tl.m_motionProperties[cdBodyA.m_motion->m_motionPropertiesId].m_flags.get());
    combinedBodyAndMaterialFlags.orWith(
        tl.m_motionProperties[cdBodyB.m_motion->m_motionPropertiesId].m_flags.get());
    combinedBodyAndMaterialFlags.orWith(cdBodyA.m_material->m_flags.get());
    combinedBodyAndMaterialFlags.orWith(cdBodyB.m_material->m_flags.get());
    combinedBodyAndMaterialFlags.orWith(tl.m_modifierManager->m_globalBodyFlags.get());
    combinedBodyAndMaterialFlags.orWith(cdBodyA.m_body->m_flags.get());
    combinedBodyAndMaterialFlags.orWith(cdBodyB.m_body->m_flags.get());

    if (manifoldCache->m_propertyOffsets == 0xaaa00) {
      manifoldCache->m_propertyOffsets = 0;
      manifoldOut->m_isNewSurface = manifoldOut->m_isNewManifold = 1;
      manifoldCache->m_collisionFlags = combinedBodyAndMaterialFlags;
      manifoldCache->setFrictionAndRestitution(*cdBodyA.m_material, *materialB);
      hknpModifier::ManifoldCreatedCallbackInput callbackInput;
      callbackInput.m_manifold = manifoldOut;
      callbackInput.m_collisionCache = manifoldCache;
      callbackInput.m_collisionCacheInMainMemory = manifoldCache;
      if (tl.m_modifierManager->m_modifiersPerFunction[0].m_allEnablingFlags &
          combinedBodyAndMaterialFlags.get()) {
        const hknpModifierManager::ModifierEntries &modifiersPerFunction =
            tl.m_modifierManager->m_modifiersPerFunction[0];
        int uniqueIterator = 0;
        do {
          const hknpModifierManager::ModifierEntry &entry =
              modifiersPerFunction.m_entries[uniqueIterator];
          if (entry.m_enablingFlags.get() & combinedBodyAndMaterialFlags.get())
            entry.m_modifier->manifoldCreatedCallback(tl, sharedData, cdBodyA, cdBodyB,
                                                      callbackInput);
        } while (++uniqueIterator < modifiersPerFunction.m_numModifiers);
      }
      if (manifoldCache->m_qualityFlagsOrTriggerFlags & 1) {
        manifoldOut->m_collisionCache = 0;
        manifoldOut->m_collisionCacheInMainMemory = 0;
        manifoldCache->fireManifoldDestroyed(
            tl, sharedData, cdBodyA, cdBodyB,
            static_cast<hknpCollisionCacheDestructReason::Enum>(4));
        manifoldCache->demoteToCvxCvxCache();
        return numManifoldsGenerated;
      }
    }

    if (!delayProcessCallback) {
      const hknpBodyQuality &qA = *cdBodyA.m_quality;
      const hknpBodyQuality &qB = *cdBodyB.m_quality;
      unsigned combinedBodyQuality =
          (qA.m_priority >= qB.m_priority ? qA.m_requestedFlags & qB.m_supportedFlags
                                          : qA.m_supportedFlags & qB.m_requestedFlags) &
          ~0x280u;
      const hknpModifierManager *manager = tl.m_modifierManager;
      if (combinedBodyQuality & 0x380) {
        hknpWeldingModifier *modifier = 0;
        if (combinedBodyQuality & 0x80)
          modifier = manager->m_neighborWeldingModifier;
        else if (combinedBodyQuality & 0x100)
          modifier = manager->m_motionWeldingModifier;
        else if (combinedBodyQuality & 0x200)
          modifier = manager->m_triangleWeldingModifier;
        hknpWeldingModifier::WeldingInfo info = {combinedBodyQuality};
        modifier->postMeshCollideCallback(tl, sharedData, info, cdBodyA, cdBodyB, manifoldOut, 1);
      }
      if (tl.m_modifierManager->m_modifiersPerFunction[1].m_allEnablingFlags &
          combinedBodyAndMaterialFlags.get()) {
        const hknpModifierManager::ModifierEntries &modifiersPerFunction =
            tl.m_modifierManager->m_modifiersPerFunction[1];
        int uniqueIterator = 0;
        do {
          const hknpModifierManager::ModifierEntry &e =
              modifiersPerFunction.m_entries[uniqueIterator];
          if (e.m_enablingFlags.get() & combinedBodyAndMaterialFlags.get())
            e.m_modifier->manifoldProcessCallback(tl, sharedData, cdBodyA, cdBodyB, *manifoldOut);
        } while (++uniqueIterator < modifiersPerFunction.m_numModifiers);
      }
    }
  } else {
    if (manifoldCache->m_propertyOffsets != 0xaaa00) {
      hknpCollisionFlags flags;
      flags.setAll(manifoldCache->m_collisionFlags.get());
      if (tl.m_modifierManager->m_modifiersPerFunction[0].m_allEnablingFlags & flags.get()) {
        const hknpModifierManager::ModifierEntries &modifiersPerFunction =
            tl.m_modifierManager->m_modifiersPerFunction[0];
        int uniqueIterator = 0;
        do {
          const hknpModifierManager::ModifierEntry &e =
              modifiersPerFunction.m_entries[uniqueIterator];
          if (e.m_enablingFlags.get() & flags.get())
            e.m_modifier->manifoldDestroyedCallback(tl, sharedData, cdBodyA, cdBodyB, manifoldCache,
                                                    1);
        } while (++uniqueIterator < modifiersPerFunction.m_numModifiers);
      }
    }
    manifoldCache->demoteToCvxCvxCache();
  }
  return numManifoldsGenerated;
}
}   // namespace f4m_141910db0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141913100
// computeMinMax4   hknpfullmanifoldutil.inl:205
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141913110 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// @f4-second-body 0x1419134d0
inline void computeMinMax(const hk4xVector2f& vertsA, const hk4xVector2f& vertsB, const hk4xVector2f& edgeA, const hk4xVector2f& edgeB,
	const hk4xVector2f& edgeBNormalized, hkVector4f& mins, hkVector4f& maxs, hkVector4f& distA)
{
	hk4xVector2f delta; delta.setSub(vertsB, vertsA);
	hkVector4f num; hk4xVector2f::dotPerpendicular(delta, edgeA, num);
	hk4xVector2f::dotPerpendicular(delta, edgeBNormalized, distA);
	hkVector4f den; hk4xVector2f::dotPerpendicular(edgeA, edgeB, den);
	hkVector4fComparison denIsZero = den.equalZero();
	hkVector4f invDen; invDen.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(den);
	invDen.setSelect(denIsZero, hkVector4f::getConstant<HK_QUADREAL_HIGH>(), invDen);
	hkVector4f fraction; fraction.setMul(invDen, num);
	hkVector4fComparison negative = den.lessZero();
	mins = fraction;
	mins.zeroIfTrue(negative);
	maxs.setSelect(negative, fraction, hkVector4f::getConstant<HK_QUADREAL_1>());
}

// src: PC_PDB_2019 0x141913110
void computeMinMax4(const hk4xVector2f& verticesA, const hk4xVector2f& vertsB, const hk4xVector2f& edgeDirectionsA4,
	const hk4xVector2f& edgeDirectionsB4, hkVector4f& minFractions, hkVector4f& maxFractions, hkVector4f& minDistA)
{
	hkVector4f edgeBLen2; hk4xVector2f::dot(edgeDirectionsB4, edgeDirectionsB4, edgeBLen2);
	hkVector4f invEdgeBLen; invEdgeBLen.setSqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>(edgeBLen2);
	hk4xVector2f edgeDirectionsB4Normalized; edgeDirectionsB4Normalized.setMul(edgeDirectionsB4, invEdgeBLen);

	hk4xVector2f vertsAPerm = verticesA;
	hk4xVector2f edgesAPerm = edgeDirectionsA4;
	computeMinMax(vertsAPerm, vertsB, edgesAPerm, edgeDirectionsB4, edgeDirectionsB4Normalized, minFractions, maxFractions, minDistA);
	minDistA.setPermutation<hkVectorPermutation::YZWX>(minDistA);

	{
		vertsAPerm.setPermutation<hkVectorPermutation::YZWX>(vertsAPerm);
		edgesAPerm.setPermutation<hkVectorPermutation::YZWX>(edgesAPerm);
		hkVector4f mins, maxs, distA;
		computeMinMax(vertsAPerm, vertsB, edgesAPerm, edgeDirectionsB4, edgeDirectionsB4Normalized, mins, maxs, distA);
		minFractions.setMax(minFractions, mins);
		maxFractions.setMin(maxFractions, maxs);
		minDistA.setMax(minDistA, distA);
		minDistA.setPermutation<hkVectorPermutation::YZWX>(minDistA);
	}
	{
		vertsAPerm.setPermutation<hkVectorPermutation::YZWX>(vertsAPerm);
		edgesAPerm.setPermutation<hkVectorPermutation::YZWX>(edgesAPerm);
		hkVector4f mins, maxs, distA;
		computeMinMax(vertsAPerm, vertsB, edgesAPerm, edgeDirectionsB4, edgeDirectionsB4Normalized, mins, maxs, distA);
		minFractions.setMax(minFractions, mins);
		maxFractions.setMin(maxFractions, maxs);
		minDistA.setMax(minDistA, distA);
		minDistA.setPermutation<hkVectorPermutation::YZWX>(minDistA);
	}
	{
		vertsAPerm.setPermutation<hkVectorPermutation::YZWX>(vertsAPerm);
		edgesAPerm.setPermutation<hkVectorPermutation::YZWX>(edgesAPerm);
		hkVector4f mins, maxs, distA;
		computeMinMax(vertsAPerm, vertsB, edgesAPerm, edgeDirectionsB4, edgeDirectionsB4Normalized, mins, maxs, distA);
		minFractions.setMax(minFractions, mins);
		maxFractions.setMin(maxFractions, maxs);
		minDistA.setMax(minDistA, distA);
		minDistA.setPermutation<hkVectorPermutation::YZWX>(minDistA);
	}
}
}   // namespace f4m_141913110
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141914f30
// findBestQuad   hknpcollision2dfastprocessutil.cpp:33
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141914f40 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x141914f40
class hkcdVertex : public hkVector4f
{
};

// src: PC_PDB_2019 0x141914f40
struct hknpManifoldCollisionCache
{
    std::aligned_storage<80, 16>::type m_manifoldData; // src: opaque base layout
};

// src: PC_PDB_2019 0x141914f40
struct hknpConvexConvexManifoldCollisionCache : hknpManifoldCollisionCache
{
    hkPackedUnitVector<3> m_normal;
    unsigned short m_faceIndices;
    unsigned char m_bestQuad[4];
    unsigned char m_angularTim;
    unsigned char m_angularTimPadding;
    unsigned char m_startPointIndex;
    unsigned short m_contactCacheLinearTim;
};

// src: PC_PDB_2019 0x141914f40
int findBestQuad(unsigned char* __restrict selectedVertices, int numSelectedVertices,
    int* __restrict selectedMaskInOut, int closestPoint, const hkSimdFloat32& collisionAccuracy,
    const hkcdVertex* __restrict vertices, int numVertices, const hkSimdFloat32* __restrict distances,
    hknpConvexConvexManifoldCollisionCache* __restrict manifoldCache, const hkVector4f& planeA,
    const hkTransformf& transformA)
{
    const int startPointIndex = selectedVertices[closestPoint];
    const int prevStartPointIndex = manifoldCache->m_startPointIndex;
    int prevSelectedMask;
    memcpy(&prevSelectedMask, manifoldCache->m_bestQuad, sizeof(prevSelectedMask));
    if (prevStartPointIndex != 0xff && (*selectedMaskInOut & prevSelectedMask) == prevSelectedMask)
    {
        hkSimdFloat32 distance;
        distance.setAdd(distances[startPointIndex], collisionAccuracy);
        if (distances[prevStartPointIndex].isLess(distance))
        {
            *selectedMaskInOut = prevSelectedMask;
            int indexMask = 1;
            int index = 0;
            for (int i = 0; i < 4; ++index, indexMask <<= 1)
            {
                if (prevSelectedMask & indexMask)
                {
                    selectedVertices[i++] = static_cast<unsigned char>(index);
                }
            }
            return prevStartPointIndex;
        }
    }

    hkMath::swap(selectedVertices[0], selectedVertices[closestPoint]);
    const hkVector4f p0 = vertices[startPointIndex];
    int furthestPoint = -1;
    hkSimdFloat32 maxDist = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>();
    for (int i = 1; i < numSelectedVertices; ++i)
    {
        hkVector4f diff;
        diff.setSub(vertices[selectedVertices[i]], p0);
        const hkSimdFloat32 distance = diff.lengthSquared<3>();
        if (distance.isGreater(maxDist))
        {
            maxDist = distance;
            furthestPoint = i;
        }
    }

    // Q14: Initialize the extrema before swapping in the farthest vertex.
    int minIndex = -1;
    int maxIndex = -1;
    hkMath::swap(selectedVertices[1], selectedVertices[furthestPoint]);
    const hkSimdFloat32 minDistance = distances[startPointIndex];
    // Q14: Read the tangent vertex index into a separate byte temporary.
    unsigned char tangentPoint;
    memcpy(&tangentPoint, selectedVertices + 1, sizeof(tangentPoint));
    hkVector4f diff;
    diff.setSub(vertices[tangentPoint], p0);
    hkVector4f tangent;
    tangent.setCross(diff, planeA);

    hkSimdFloat32 minValue = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    hkSimdFloat32 maxValue = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>();
    for (int i = 2; i < numSelectedVertices; ++i)
    {
        const int index = selectedVertices[i];
        hkVector4f p0pi;
        p0pi.setSub(vertices[index], p0);
        const hkSimdFloat32 tangentDot = p0pi.dot<3>(tangent);
        const hkSimdFloat32 value = tangentDot / (distances[index] - minDistance + collisionAccuracy);
        if (value.isLess(minValue))
        {
            minValue = value;
            minIndex = index;
        }
        if (value.isGreater(maxValue))
        {
            maxValue = value;
            maxIndex = index;
        }
    }

    selectedVertices[2] = static_cast<unsigned char>(minIndex);
    selectedVertices[3] = static_cast<unsigned char>(maxIndex);
    *selectedMaskInOut = (1 << selectedVertices[0]) | (1 << selectedVertices[3]) |
        (1 << selectedVertices[2]) | (1 << selectedVertices[1]);
    return startPointIndex;
}
}   // namespace f4m_141914f40
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

