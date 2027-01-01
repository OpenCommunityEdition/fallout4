#include "f4_common.h"
#include "hknpSolverInfo.h"
#include <Windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>

// @f4 0x141782d90
// hknpConvexCompositeCollisionDetector::getMaximumLinearTim   hknpconvexcompositecollisiondetector.cpp:894
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141782da0 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?getMaximumLinearTim@hknpConvexCompositeCollisionDetector@@SAGPEBUhknpSolverInfo@@PEBUhknpCdBody@@1@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Collide/NarrowPhase/Detector/ConvexComposite/hknpConvexCompositeCollisionDetector.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
struct hkAabb16;
class hkRefCountedProperties;
class hknpBody;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
class hknpBodyQuality;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
struct hknpCdBody;
struct hknpCdBodyBase;
class hknpCollisionDetector;
struct hknpCollisionDispatchType;
struct hknpCollisionFlags;
class hknpCompositeCollisionDetector;
class hknpConvexCompositeCollisionDetector;
class hknpMaterial;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpMotion;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpShape;
struct hknpSolverIdDiscriminant;
class hknpSurfaceVelocity;
class hknpCollisionDetector
{
public:
	virtual ~hknpCollisionDetector();
	unsigned int m_useChildCaches;
};
class hknpCompositeCollisionDetector : public hknpCollisionDetector
{
public:
};
class hknpConvexCompositeCollisionDetector : public hknpCompositeCollisionDetector
{
public:
	static unsigned short getMaximumLinearTim(hknpSolverInfo const * solverInfo, hknpCdBody const * cdBodyA, hknpCdBody const * cdBodyB);
};
struct hknpCdBodyBase
{
	const hknpBody* m_body;
	const hknpBodyQuality* m_quality;
	const hknpMotion* m_motion;
	const hknpShape* m_rootShape;
	const hknpMaterial* m_material;
	unsigned int m_shapeKey;
};
struct hknpCdBody : public hknpCdBodyBase
{
	const hknpShape* m_leafShape;
	const hkTransformf* m_transform;
};
struct hkAabb16
{
	unsigned short m_min[3];
	unsigned short m_key;
	unsigned short m_max[3];
	unsigned short m_key1;
};
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
struct hknpBodyQualityId : public hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>
{
	hknpBodyQualityId() {}
	explicit hknpBodyQualityId(int value) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(value) {}
	hknpBodyQualityId(const hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>& handle) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(handle) {}
};
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId() {}
	explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
	hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
	hknpMotionId() {}
	explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
	hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
};
class hknpBody
{
public:
	enum SpuFlagsEnum {};
	hkTransformf m_transform;
	hknpCollisionFlags m_flags;
	unsigned int m_collisionFilterInfo;
	const hknpShape* m_shape;
	hkAabb16 m_aabb;
	hknpBodyId m_id;
	hknpBodyId m_nextAttachedBodyId;
	hknpMotionId m_motionId;
	unsigned int m_broadPhaseId;
	hknpMaterialId m_materialId;
	hknpBodyQualityId m_qualityId;
	unsigned char m_timAngle;
	unsigned short m_maxTimDistance;
	unsigned short m_maxContactDistance;
	unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
	hkHalf m_radiusOfComCenteredBoundingSphere;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	unsigned char m_shapeSizeDiv16;
	hkPackedUnitVector<4> m_motionToBodyRotation;
	unsigned __int64 m_userData;
};
class hknpBodyQuality
{
public:
	enum FlagsEnum {};
	int m_priority;
	hkFlags<hknpBodyQuality::FlagsEnum,unsigned int> m_supportedFlags;
	hkFlags<hknpBodyQuality::FlagsEnum,unsigned int> m_requestedFlags;
	float m_contactCachingRelativeMovementThreshold;
};
extern const __m128 DAT_142dba620;
unsigned short hknpConvexCompositeCollisionDetector::getMaximumLinearTim(const hknpSolverInfo* solverInfo, const hknpCdBody* cdBodyA, const hknpCdBody* cdBodyB)
{
    const hknpBody* bodyA = cdBodyA->m_body;
    const hknpBody* bodyB = cdBodyB->m_body;
    hkSimdFloat32 radA; radA.load<1>(&bodyA->m_radiusOfComCenteredBoundingSphere);
    hkSimdFloat32 radB; radB.load<1>(&bodyB->m_radiusOfComCenteredBoundingSphere);
    hkSimdFloat32 maxA = radA * hkSimdFloat32::fromFloat(cdBodyA->m_quality->m_contactCachingRelativeMovementThreshold);
    hkSimdFloat32 maxB = radB * hkSimdFloat32::fromFloat(cdBodyB->m_quality->m_contactCachingRelativeMovementThreshold);
    hkSimdFloat32 distA = hkSimdFloat32::fromUint16(bodyA->m_maxContactDistance);
    hkSimdFloat32 distB = hkSimdFloat32::fromUint16(bodyB->m_maxContactDistance);
    hkSimdFloat32 dist = (distB + distA) * solverInfo->m_linearTimToDistance;
    if (!bodyA->m_flags.anyIsSet(1))
        dist.setMin(dist, maxA);
    if (!bodyB->m_flags.anyIsSet(1))
        dist.setMin(dist, maxB);
    hkSimdFloat32 tim = solverInfo->m_distanceToLinearTim * dist;
    hkSimdFloat32 zero; zero.setZero(); tim.setMax(tim, zero);
    tim.setMin(tim, hkSimdFloat32::convert(DAT_142dba620));
    return (unsigned short)_mm_cvtsi128_si32(_mm_cvttps_epi32(tim.m_real));
}
}   // namespace f4m_141782da0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141784870
// hknpConvexCompositeCollisionDetector::reuseConvexWithComposite   hknpconvexcompositecollisiondetector.cpp:771
namespace f4m_141784880 {
struct hknpBody {
  char m_beforeTim[115];
  hkUint8 m_timAngle;
  hkUint16 m_maxTimDistance;
};
class hknpMotion;
class hknpMaterial {
public:
  char properties[80];
};
struct hknpCdBodyBase {
  const hknpBody *m_body;
  const class hknpBodyQuality *m_quality;
  const hknpMotion *m_motion;
  const class hknpShape *m_rootShape;
  const hknpMaterial *m_material;
  unsigned m_shapeKey;
};
struct hknpCdBody : hknpCdBodyBase {};
struct hknpCsContactJacInjector;
class hknpCsUint8Reader;
struct hknpSolverInfo;
class hknpCsJacRange;
class hknpCsUint8Writer;
class hknpCsContactJacWriter;
class hknpSolverVelocity;
struct hknpSolverStepInfo;
struct hknpSolverStep;
struct hknpIdxRange;
class hknpSimulationThreadContext;
class hknpContactSolver : public hkReferencedObject {
public:
  virtual hknpCsJacRange *allocateTemps(hknpCsJacRange *, hknpCsUint8Writer **);
  virtual const hknpCsJacRange *
  solveJacobians(const hknpSimulationThreadContext &,
                 const hknpSolverStepInfo &, const hknpSolverStep &,
                 const hknpCsJacRange *, hknpSolverVelocity *__restrict,
                 hknpSolverVelocity *__restrict, const hknpIdxRange &,
                 const hknpIdxRange &);
  virtual int getContactSolverType();
  virtual void createInjectors(int, hknpCsContactJacInjector **);
  virtual void destroyInjectors(hknpCsContactJacInjector **, int);
  virtual void bindInjectors(hknpCsContactJacInjector **,
                             hknpCsContactJacWriter **, int);
  virtual void flushInjectors(hknpCsContactJacInjector **, int);
  virtual void initInjector(hknpCsContactJacInjector *, const hknpMotion *,
                            const hknpBody *, const hknpMotion *,
                            const hknpBody *);
};
struct hknpModifierManager {
  char m_modifiers[1384];
  hknpContactSolver *m_constraintSolvers[8];
};
class hknpSimulationThreadContext {
public:
  char worldAndQualities[24];
  const hknpMaterial *m_materials;
  char motionProperties[16];
  hknpModifierManager *m_modifierManager;
};
class hknpInternalCollideSharedData {
public:
  char spaceSplitter[24];
  const hknpSolverInfo *m_solverInfo;
};
struct hknpManifoldCollisionCache {
  union {
    unsigned m_bodyA;
    unsigned m_shapeKey;
  };
  unsigned m_bodyB;
  hkUint8 m_type, m_sizeDiv16, m_scratch[2];
  hkUint16 m_linearTim, m_qualityFlagsOrTriggerFlags;
  char m_gskCache[5];
  hkUint8 m_propertyKeysUsed;
  hkUint16 m_shapeBmaterialId;
  char m_solverProperties[16];
  // The stored block and its byte displacement form the Jacobian address.
  const char *m_contactJacobianBlock;
  hkUint16 m_contactJacobianOffset;
  char m_contactData[14];
  hkVector4f m_integratedFrictionRhs;
};
struct hknpConvexConvexManifoldCollisionCache : hknpManifoldCollisionCache {
  hkPackedUnitVector<3> m_normal;
  hkUint16 m_faceIndices;
  hkUint8 m_bestQuad[4];
  hkUint8 m_angularTim;
  hkUint8 m_angularTimPadding;
  hkUint8 m_startPointIndex;
  hkUint16 m_contactCacheLinearTim;
};
extern void *hkBlockStreamBase_Writer_allocateAndAccessNewBlock(void *);
extern const void *hkBlockStreamBase_Consumer_freeAndAdvanceToNewBlock(void *);
extern void hkBlockStreamBase_RandomAccessConsumer_consumeCurrentBlock(void *);
extern hkResult hknpStreamContactSolver_reuseJacobian(const hknpSimulationThreadContext *,
                              const hknpSolverInfo &, const void *,
                              hknpManifoldCollisionCache *,
                              const hknpCdBodyBase &, const hknpCdBodyBase &,
                              hknpCsUint8Reader *, hknpCsContactJacInjector *);
class hknpCollisionCacheWriter {
public:
  void *m_stream;
  char *m_currentBlock;
  int m_currentByteOffset, m_currentBlockNumElems;
  hknpManifoldCollisionCache *reserve() {
    return static_cast<hknpManifoldCollisionCache *>(
        m_currentByteOffset + 384 <= 4064
            ? static_cast<void *>(m_currentBlock + 32 + m_currentByteOffset)
            : hkBlockStreamBase_Writer_allocateAndAccessNewBlock(this));
  }
};
class hknpCollisionCacheConsumer {
public:
  void *m_block;
  const char *m_current;
  int m_numElementsInOtherBlocks, m_numElementsToReadInThisBlock;
  const hknpManifoldCollisionCache *advance(int size) {
    const char *next = m_current + size;
    int left = m_numElementsToReadInThisBlock - 1;
    m_numElementsToReadInThisBlock = left;
    if (left > 0)
      m_current = next;
    else
      next = static_cast<const char *>(hkBlockStreamBase_Consumer_freeAndAdvanceToNewBlock(this));
    return reinterpret_cast<const hknpManifoldCollisionCache *>(next);
  }
};
struct hknpJacobianConsumer {
  void *m_blockStream;
  int m_debugOffset;
  void *m_allocator;
  const char *m_currentBlock;
  int m_numElementsToFreeInCurrentBlock;
  void consume(const char *block, int offset) {
    if (block == m_currentBlock)
      ++m_numElementsToFreeInCurrentBlock;
    else {
      if (m_currentBlock)
        hkBlockStreamBase_RandomAccessConsumer_consumeCurrentBlock(this);
      m_currentBlock = block;
      m_numElementsToFreeInCurrentBlock = 1;
    }
    m_debugOffset = offset;
  }
};
struct hknpReuseContactCacheTimers {
  struct TimerCommand {
    const char *name;
    unsigned m_time0, m_time1;
  };
  struct MultiTimer {
    TimerCommand m_timerCommand;
    unsigned m_callCount;
  } m_reuseContactCache;
  hkPadSpu<unsigned> m_compositeNumCachesReused;
};
struct MultiTimerScope {
  hknpReuseContactCacheTimers::MultiTimer &cmd;
  // The monitoring mode stays fixed for the duration of the cache pass.
  hknpReuseContactCacheTimers::TimerCommand m_start;
  __forceinline MultiTimerScope(hknpReuseContactCacheTimers::MultiTimer &c)
      : cmd(c) {
    if (!cmd.m_timerCommand.m_time1)
      m_start.m_time0 = (unsigned)__rdtsc();
  }
  __forceinline void end() {
    if (!cmd.m_timerCommand.m_time1) {
      unsigned end = (unsigned)__rdtsc(), start = m_start.m_time0;
      if (start > end) {
        cmd.m_timerCommand.m_time0 += end - start - 1;
        ++cmd.m_callCount;
      } else {
        cmd.m_timerCommand.m_time0 += end - start;
        ++cmd.m_callCount;
      }
    }
  }
};
class hknpConvexCompositeCollisionDetector {
public:
  static void reuseConvexWithComposite(const hknpSimulationThreadContext &,
                                       const hknpInternalCollideSharedData &,
                                       const hknpCdBody &,
                                       hknpCdBody *__restrict, int,
                                       hknpCollisionCacheConsumer *__restrict,
                                       hknpCollisionCacheWriter *__restrict,
                                       hknpJacobianConsumer *__restrict,
                                       hknpCsContactJacInjector *__restrict,
                                       hknpReuseContactCacheTimers *__restrict);
};

// src: PC_PDB_2019 0x141784880
void hknpConvexCompositeCollisionDetector::reuseConvexWithComposite(
    const hknpSimulationThreadContext &tl,
    const hknpInternalCollideSharedData &sharedData, const hknpCdBody &cdBodyA,
    hknpCdBody *__restrict cdBodyB, int numKeys,
    hknpCollisionCacheConsumer *__restrict srcChildCacheConsumer,
    hknpCollisionCacheWriter *__restrict childCacheWriter,
    hknpJacobianConsumer *__restrict jacobianConsumer,
    hknpCsContactJacInjector *__restrict jacInjector,
    hknpReuseContactCacheTimers *__restrict collideTimers) {
  MultiTimerScope _multiTimerHelper772(collideTimers->m_reuseContactCache);
  collideTimers->m_compositeNumCachesReused += numKeys;
  const hknpManifoldCollisionCache *src =
      reinterpret_cast<const hknpManifoldCollisionCache *>(
          srcChildCacheConsumer->m_current);
  // The writer reserves a separate output range for the cache copy.
  hknpManifoldCollisionCache *__restrict dst = childCacheWriter->reserve();
  int linearTim =
      cdBodyA.m_body->m_maxTimDistance + cdBodyB->m_body->m_maxTimDistance;
  int angularTim = cdBodyA.m_body->m_timAngle + cdBodyB->m_body->m_timAngle;
  while (--numKeys >= 0) {
    int quads = src->m_sizeDiv16;
    hkString::memCpy16NonEmpty(dst, src, quads);
    src = srcChildCacheConsumer->advance(quads * 16);
    hkMath::prefetch128(hkAddByteOffsetConst(src, 256));
    if (dst->m_sizeDiv16 > 2 && dst->m_contactJacobianBlock) {
      const char *block = dst->m_contactJacobianBlock;
      const hkUlong offset = dst->m_contactJacobianOffset;
      hknpConvexConvexManifoldCollisionCache *cache =
          static_cast<hknpConvexConvexManifoldCollisionCache *>(dst);
      const int delta = int(cache->m_angularTim) - angularTim;
      const hkUint8 remaining = delta < 0 ? 0 : static_cast<hkUint8>(delta);
      cache->m_angularTim = remaining;
      cdBodyB->m_shapeKey = dst->m_shapeKey;
      cdBodyB->m_material = &tl.m_materials[dst->m_shapeBmaterialId];
      hknpContactSolver *solver = tl.m_modifierManager->m_constraintSolvers[0];
      solver->initInjector(jacInjector, cdBodyA.m_motion, cdBodyA.m_body,
                           cdBodyB->m_motion, cdBodyB->m_body);
      hknpStreamContactSolver_reuseJacobian(&tl, *sharedData.m_solverInfo, block + offset, dst, cdBodyA,
                    *cdBodyB, 0, jacInjector);
      jacobianConsumer->consume(block, static_cast<int>(offset));
    }
    dst->m_linearTim = static_cast<hkUint16>(
        hkMath::max2(0, int(dst->m_linearTim) - linearTim));
    ++childCacheWriter->m_currentBlockNumElems;
    childCacheWriter->m_currentByteOffset += dst->m_sizeDiv16 * 16;
    dst = childCacheWriter->reserve();
  }
  _multiTimerHelper772.end();
}
}   // namespace f4m_141784880

// @f4 0x141785950
// `anonymous namespace'::_buildJacobiansForManifold   hknpconvexcompositecollisiondetector.cpp:50
namespace f4m_141785960 {
namespace hkBlockStreamBase {
class Block;
class Stream;
} // namespace hkBlockStreamBase
class hkThreadLocalBlockStreamAllocator;
struct hknpCollisionFlags : hkFlags<void, int> {};
struct hknpMaterialId {
  hkUint16 m_value;
};
struct hknpMotionPropertiesId {
  hkUint16 m_value;
};
struct hknpBody {
  hkTransformf m_transform;
  hknpCollisionFlags m_flags;
  unsigned m_collisionFilterInfo;
  char m_shapeAndMotion[40];
  hknpMaterialId m_materialId;
};
struct hknpBodyQuality {
  enum FlagsEnum {
    NeighborWelding = 0x80,
    MotionWelding = 0x100,
    TriangleWelding = 0x200,
    WeldingMask = NeighborWelding | MotionWelding | TriangleWelding,
    MergeFriction = 1u << 18
  };
  typedef hkFlags<FlagsEnum, unsigned> Flags;
  int m_priority;
  Flags m_supportedFlags, m_requestedFlags;
  float m_contactCachingRelativeMovementThreshold;
};
struct hknpMaterial {
  char m_nameAndSharing[12];
  hknpCollisionFlags m_flags;
  char m_properties[64];
};
struct hknpMotionProperties {
  enum FlagsEnum : int;
  unsigned m_exclusive;
  hkFlags<FlagsEnum, unsigned> m_flags;
  char m_properties[56];
};
class hknpMotion {
public:
  char m_state[56];
  hknpMotionPropertiesId m_motionPropertiesId;
};
struct hknpCdBodyBase {
  const hknpBody *m_body;
  const hknpBodyQuality *m_quality;
  const hknpMotion *m_motion;
  const class hknpShape *m_rootShape;
  const hknpMaterial *m_material;
  unsigned m_shapeKey;
};
struct hknpCdBody : hknpCdBodyBase {};
struct hknpManifoldCollisionCache {
  char m_cacheAndSolverInfo[36];
  hknpCollisionFlags m_collisionFlags;
  hkBlockStreamBase::Block *m_contactJacobianBlock;
  unsigned short m_contactJacobianOffset;
};
struct hknpManifold {
  int m_numPoints;
  float m_minimumDistance;
  hkVector4f m_normal, m_weldNormal;
  float m_distances[4];
  hkVector4f m_positions[4], m_gskPosition;
  unsigned char m_manifoldType, m_useIncreasedIterations, m_isNewSurface, m_isNewManifold;
  int m_numVerticesOfQuad;
  const hknpMaterial *m_materialB;
  unsigned m_shapeKeyA, m_shapeKeyB;
  hknpManifoldCollisionCache *m_collisionCache, *m_collisionCacheInMainMemory;
  hkVector4f m_comAOffset, m_comBOffset, m_invInertiaAndMassFactorA, m_invInertiaAndMassFactorB;
};
class hknpModifierSharedData;
struct hknpCsContactJacInjector;
struct hknpCollisionCacheDestructReason {
  enum Enum : int;
};

class hknpCsJacRange;
class hknpCsUint8Writer;
class hknpCsContactJacWriter;
class hknpSolverVelocity;
struct hknpSolverStepInfo;
struct hknpSolverStep;
struct hknpIdxRange;
class hknpSimulationThreadContext;
class hknpConstraintSolver : public hkReferencedObject {
public:
  virtual hknpCsJacRange *allocateTemps(hknpCsJacRange *, hknpCsUint8Writer **);
  virtual const hknpCsJacRange *
  solveJacobians(const hknpSimulationThreadContext &, const hknpSolverStepInfo &,
                 const hknpSolverStep &, const hknpCsJacRange *, hknpSolverVelocity *__restrict,
                 hknpSolverVelocity *__restrict, const hknpIdxRange &, const hknpIdxRange &);
};
class hknpContactConstraintSolver : public hknpConstraintSolver {
public:
  virtual int getContactSolverType();
  virtual void createInjectors(int, hknpCsContactJacInjector **);
  virtual void destroyInjectors(hknpCsContactJacInjector **, int);
  virtual void bindInjectors(hknpCsContactJacInjector **, hknpCsContactJacWriter **, int);
  virtual void flushInjectors(hknpCsContactJacInjector **, int);
  virtual void initInjector(hknpCsContactJacInjector *, const hknpMotion *, const hknpBody *,
                            const hknpMotion *, const hknpBody *);
  virtual void setMergeFriction(hknpCsContactJacInjector *, unsigned);
  virtual void injectJacobian(hknpCsContactJacInjector *, unsigned,
                              const hknpSimulationThreadContext *, const hknpSolverInfo &,
                              const hknpManifoldCollisionCache *, const hknpManifold *,
                              const hknpCdBodyBase &, const hknpCdBodyBase &);
};

class hknpModifier {
public:
  virtual ~hknpModifier();
  struct ManifoldCreatedCallbackInput;
  virtual void manifoldCreatedCallback(const hknpSimulationThreadContext &,
                                       const hknpModifierSharedData &, const hknpCdBody &,
                                       const hknpCdBody &, ManifoldCreatedCallbackInput *);
  virtual void manifoldDestroyedCallback(const hknpSimulationThreadContext &,
                                         const hknpModifierSharedData &, const hknpCdBodyBase &,
                                         const hknpCdBodyBase &, hknpManifoldCollisionCache *,
                                         hknpCollisionCacheDestructReason::Enum);
  virtual void manifoldProcessCallback(const hknpSimulationThreadContext &,
                                       const hknpModifierSharedData &, const hknpCdBody &,
                                       const hknpCdBody &, hknpManifold *);
};
class hknpWeldingModifier {
public:
  struct WeldingInfo {
    hknpBodyQuality::Flags m_qualityFlags;
  };
  virtual ~hknpWeldingModifier();
  virtual void postMeshCollideCallback(const hknpSimulationThreadContext &,
                                       const hknpModifierSharedData &, const WeldingInfo &,
                                       const hknpCdBody &, const hknpCdBodyBase &, hknpManifold *,
                                       int);
};
struct hknpModifierManager {
  struct ModifierEntry {
    hknpCollisionFlags m_enablingFlags;
    hknpModifier *m_modifier;
  };
  struct ModifierEntries {
    int m_allEnablingFlags;
    int m_numModifiers;
    ModifierEntry m_entries[8];
  };
  ModifierEntries m_modifiersPerFunction[10];
  hknpWeldingModifier *m_neighborWeldingModifier, *m_motionWeldingModifier,
      *m_triangleWeldingModifier;
  hknpConstraintSolver *m_constraintSolvers[8];
  void *m_collisionDetectors[8], *m_collisionFilter;
  hknpCollisionFlags m_globalBodyFlags;
};
class hknpSimulationThreadContext {
public:
  hkPadSpu<void *> m_world;
  hkPadSpu<const hknpBodyQuality *> m_qualities;
  hkPadSpu<unsigned> m_numQualities;
  hkPadSpu<const hknpMaterial *> m_materials;
  hkPadSpu<unsigned> m_numMaterials;
  hkPadSpu<const hknpMotionProperties *> m_motionProperties;
  hkPadSpu<hknpModifierManager *> m_modifierManager;
  const void *m_shapeTagCodec;
  int m_contactSolverType;
};
class hknpModifierSharedData {
public:
  hkPadSpu<void *> m_lastFrameContactData;
  hkPadSpu<void *> m_spaceSplitter;
  hkPadSpu<unsigned> m_spaceSplitterSize;
  hkPadSpu<const hknpSolverInfo *> m_solverInfo;
  hkSimdFloat32 m_collisionTolerance;
};
namespace hkBlockStreamBase {
class RandomAccessConsumer {
protected:
  void consumeCurrentBlock();

public:
  Stream *m_blockStream;
  int m_debugOffset;
  hkThreadLocalBlockStreamAllocator *m_allocator;
  Block *m_currentBlock;
  int m_numElementsToFreeInCurrentBlock;
  void consume(Block *block, int offset) {
    if (block == m_currentBlock)
      ++m_numElementsToFreeInCurrentBlock;
    else {
      if (m_currentBlock)
        consumeCurrentBlock();
      m_currentBlock = block;
      m_numElementsToFreeInCurrentBlock = 1;
    }
    m_debugOffset = offset;
  }
};
} // namespace hkBlockStreamBase
class hkMonitorStream {
public:
  struct Command {
    const char *m_commandAndMonitor;
  };
  struct TimerCommand : Command {
    unsigned m_time0, m_time1;
  };
  struct MultiTimerCommand {
    TimerCommand m_timerCommand;
    unsigned m_callCount;
  };
};
struct hknpCheckContactCacheTimers {
  hkMonitorStream::MultiTimerCommand m_checkContactCache;
  hkPadSpu<unsigned> m_maxRotationExceeded, m_maxPositionExceeded;
};
struct hknpCvxCvxCollideTimers {
  hkMonitorStream::MultiTimerCommand m_CvxCvx, m_Gsk;
  hkPadSpu<unsigned> m_rerunGskBecauseOfNormal, m_skippedSinceNoPredictedHit;
};
struct hknpCvxCompositeKeysTimers : hknpCheckContactCacheTimers {
  hkMonitorStream::MultiTimerCommand m_getData, m_getLeafShapes, m_createNewCache;
  hknpCvxCvxCollideTimers m_cvxCvxTimers;
  hkMonitorStream::MultiTimerCommand m_CvxVsPlane, m_buildJac, m_weldingModifier,
      m_processModifiers;
};
struct hknpJacobianConsumer : hkBlockStreamBase::RandomAccessConsumer {};
class hkMultiTimerScopeHelper {
  hkMonitorStream::MultiTimerCommand *m_timer;
  hkMonitorStream::TimerCommand m_scopeTime;

public:
  // The caller keeps each timer enabled or disabled for the entire interval.
  __forceinline explicit hkMultiTimerScopeHelper(hkMonitorStream::MultiTimerCommand *timer)
      : m_timer(timer) {
    if (m_timer->m_timerCommand.m_time1 == 0)
      m_scopeTime.m_time0 = static_cast<unsigned>(__rdtsc());
  }

  __forceinline void end() {
    if (m_timer->m_timerCommand.m_time1 == 0) {
      const unsigned end = static_cast<unsigned>(__rdtsc());
      const unsigned start = m_scopeTime.m_time0;
      m_timer->m_timerCommand.m_time0 += start > end ? end - start - 1 : end - start;
      ++m_timer->m_callCount;
    }
  }
};

// The monitor-stream argument occupies the unused slot before the collision
// bodies. Its pointee is never accessed.

// src: PC_PDB_2019 0x141785960
void _buildJacobiansForManifold(const hknpSimulationThreadContext &tl,
                                const hknpModifierSharedData &sharedData, int delayProcessCallback,
                                hknpManifold *manifolds, const int numManifolds,
                                hkMonitorStream *mStream, const hknpCdBody &cdBodyA,
                                hknpCdBody *__restrict cdBodyB,
                                hknpJacobianConsumer *jacobianConsumer,
                                hknpCsContactJacInjector *jacInjector,
                                hknpCvxCompositeKeysTimers *collideTimers) {
  const hknpBodyQuality &qa = *cdBodyA.m_quality;
  const hknpBodyQuality &qb = *cdBodyB->m_quality;
  hknpBodyQuality::Flags quality;
  if (qa.m_priority >= qb.m_priority)
    quality = qb.m_supportedFlags.get() & qa.m_requestedFlags.get();
  else
    quality = qb.m_requestedFlags.get() & qa.m_supportedFlags.get();

  if (delayProcessCallback) {
    const hknpModifierManager *manager = tl.m_modifierManager;
    hknpCollisionFlags flags;
    flags.setAll(
        tl.m_motionProperties[cdBodyA.m_motion->m_motionPropertiesId.m_value].m_flags.get() |
        tl.m_motionProperties[cdBodyB->m_motion->m_motionPropertiesId.m_value].m_flags.get() |
        tl.m_materials[cdBodyA.m_body->m_materialId.m_value].m_flags.get() |
        tl.m_materials[cdBodyB->m_body->m_materialId.m_value].m_flags.get() |
        cdBodyA.m_body->m_flags.get() | cdBodyB->m_body->m_flags.get() |
        manager->m_globalBodyFlags.get());

    if (quality.anyIsSet(hknpBodyQuality::WeldingMask)) {
      hkMultiTimerScopeHelper _multiTimerHelper75(&collideTimers->m_weldingModifier);
      hknpWeldingModifier *weld = 0;
      if (quality.anyIsSet(hknpBodyQuality::NeighborWelding))
        weld = manager->m_neighborWeldingModifier;
      else if (quality.anyIsSet(hknpBodyQuality::MotionWelding))
        weld = manager->m_motionWeldingModifier;
      else if (quality.anyIsSet(hknpBodyQuality::TriangleWelding))
        weld = manager->m_triangleWeldingModifier;
      hknpWeldingModifier::WeldingInfo info = {quality};
      weld->postMeshCollideCallback(tl, sharedData, info, cdBodyA, *cdBodyB, manifolds,
                                    numManifolds);
      _multiTimerHelper75.end();
    }

    if (tl.m_modifierManager->m_modifiersPerFunction[1].m_allEnablingFlags & flags.get()) {
      hkMultiTimerScopeHelper _multiTimerHelper83(&collideTimers->m_processModifiers);
      int i = 0;
      do {
        cdBodyB->m_shapeKey = manifolds[i].m_shapeKeyB;
        cdBodyB->m_material = manifolds[i].m_materialB;
        const hknpModifierManager::ModifierEntries &list =
            tl.m_modifierManager->m_modifiersPerFunction[1];
        int j = 0;
        do {
          const hknpModifierManager::ModifierEntry &entry = list.m_entries[j];
          if (entry.m_enablingFlags.anyIsSet(flags.get()))
            entry.m_modifier->manifoldProcessCallback(tl, sharedData, cdBodyA, *cdBodyB,
                                                      &manifolds[i]);
        } while (++j < list.m_numModifiers);
      } while (++i < numManifolds);
      _multiTimerHelper83.end();
    }
  }

  hkMultiTimerScopeHelper _multiTimerHelper111(&collideTimers->m_buildJac);

  const hknpSolverInfo &solverInfo = *sharedData.m_solverInfo;
  hknpContactConstraintSolver *solver =
      static_cast<hknpContactConstraintSolver *>(tl.m_modifierManager->m_constraintSolvers[0]);
  solver->initInjector(jacInjector, cdBodyA.m_motion, cdBodyA.m_body, cdBodyB->m_motion,
                       cdBodyB->m_body);

  cdBodyB->m_material = manifolds[0].m_materialB;
  unsigned mergeCount = 0;
  for (int i = 0; i < numManifolds; ++i) {
    hknpManifold &manifold = manifolds[i];
    hknpManifoldCollisionCache *cache = manifold.m_collisionCache;
    if (!tl.m_contactSolverType && cache && cache->m_contactJacobianBlock)
      jacobianConsumer->consume(cache->m_contactJacobianBlock, cache->m_contactJacobianOffset);
    if (cache && cache->m_collisionFlags.anyIsSet(0x200)) {
      cache->m_contactJacobianBlock = 0;
      cache->m_contactJacobianOffset = 0;
      continue;
    }
    const hknpMaterial *material = manifold.m_materialB;
    if (material == cdBodyB->m_material && quality.anyIsSet(hknpBodyQuality::MergeFriction)) {
      unsigned remaining = numManifolds - i - 1;
      if (mergeCount != remaining) {
        mergeCount = remaining;
        solver->setMergeFriction(jacInjector, remaining);
      }
    }
    cdBodyB->m_shapeKey = manifold.m_shapeKeyB;
    cdBodyB->m_material = material;
    solver->injectJacobian(jacInjector, 1, &tl, solverInfo, cache, &manifold, cdBodyA, *cdBodyB);
  }
  _multiTimerHelper111.end();
}
}   // namespace f4m_141785960

// @f4 0x141786270
// hkAlgorithm::_explicitStackQuickSort<unsigned int,bool (__cdecl*)(unsigned int,unsigned int)>   hksort.inl:155
namespace f4m_141786280 {
// src: PC_PDB_2019 0x141786280

// src: PC_PDB_2019 0x141786280
namespace hkAlgorithm
{
    template <typename T, typename Less>
    void _explicitStackQuickSort(T* base, int numMem, Less cmpLess)
    {
        if (numMem <= 1)
        {
            return;
        }

        T* lbStack[64];
        T* ubStack[64];
        int stackPos = 0;

        lbStack[0] = base;
        ubStack[0] = base + (numMem - 1);

        while (stackPos >= 0)
        {
            T* lb = lbStack[stackPos];
            T* ub = ubStack[stackPos];

            while (true)
            {
                T* i = lb;
                T* j = ub;
                T pivot = lb[(ub - lb) >> 1];

                do
                {
                    while (cmpLess(*i, pivot))
                    {
                        ++i;
                    }
                    while (cmpLess(pivot, *j))
                    {
                        --j;
                    }
                    if (j >= i)
                    {
                        if (j != i)
                        {
                            T swap = *j;
                            *j = *i;
                            *i = swap;
                        }
                        --j;
                        ++i;
                    }
                }
                while (i <= j);

                if (lb < j)
                {
                    if (i < ub)
                    {
                        if ((ub - i) > (j - lb))
                        {
                            lbStack[stackPos] = i;
                            ubStack[stackPos] = ub;
                            ++stackPos;
                            ub = j;
                        }
                        else
                        {
                            lbStack[stackPos] = lb;
                            ubStack[stackPos] = j;
                            ++stackPos;
                            lb = i;
                        }
                        continue;
                    }
                    ub = j;
                }
                else if (i < ub)
                {
                    lb = i;
                }
                else
                {
                    --stackPos;
                    break;
                }
            }
        }
    }

    template void _explicitStackQuickSort<unsigned int, bool (__cdecl*)(unsigned int, unsigned int)>(
        unsigned int*, int, bool (__cdecl*)(unsigned int, unsigned int));
}
}   // namespace f4m_141786280

// @f4 0x141786570
// hknpModifierManager::fireWeldingModifier   hknpmodifiermanager.inl:118
namespace f4m_141786580 {
struct vc0 {
    virtual void s0();
    virtual void s1(void*, void*, void*, void*, void*, void*, int);
};

struct Manager {
    uint8_t m_modifiersPerFunction[0x550]; // +0x0
    vc0* m_neighborWeldingModifier; // +0x550
    vc0* m_motionWeldingModifier; // +0x558
    vc0* m_triangleWeldingModifier; // +0x560
    void hknpModifierManager_fireWeldingModifier(void* tl, void* sharedData, uint32_t flags, void* cdBodyA, void* cdBodyB, void* manifolds, int numManifolds);
};

void Manager::hknpModifierManager_fireWeldingModifier(void* tl, void* sharedData, unsigned int flags, void* cdBodyA, void* cdBodyB, void* manifolds, int numManifolds)
{
    Manager& self = *this;
    if ((flags & 0x380u) != 0)
    {
        vc0* wInfo;
        wInfo = nullptr;
        if ((int8_t)flags < 0)
            wInfo = self.m_neighborWeldingModifier;
        else if ((flags & 0x100u) != 0)
            wInfo = self.m_motionWeldingModifier;
        else if ((flags & 0x200u) != 0)
            wInfo = self.m_triangleWeldingModifier;
        __declspec(align(16)) uint32_t flagsCopy;
        flagsCopy = flags;
        wInfo->s1(tl, sharedData, &flagsCopy, cdBodyA, cdBodyB, manifolds, numManifolds);
    }
}
}   // namespace f4m_141786580

// @f4 0x141786600
// hknpModifierManager::getCombinedBodyRootFlags   hknpmodifiermanager.inl:89
namespace f4m_141786610 {
uint32_t * hknpModifierManager_getCombinedBodyRootFlags(int64_t argument1,uint32_t *argument2,int64_t argument3,int64_t *argument4, int64_t *argument5,int64_t argument6)
{
  *argument2 = *(uint32_t *)((uint64_t)*(uint16_t *)(argument4[2] + 0x38) * 0x40 + 4 + argument6) |
             *(uint32_t *)((uint64_t)*(uint16_t *)(argument5[2] + 0x38) * 0x40 + 4 + argument6) |
             *(uint32_t *)(argument3 + 0xc + (uint64_t)*(uint16_t *)(*argument5 + 0x70) * 0x50) |
             *(uint32_t *)(argument3 + 0xc + (uint64_t)*(uint16_t *)(*argument4 + 0x70) * 0x50) |
             *(uint32_t *)(*argument5 + 0x40) | *(uint32_t *)(*argument4 + 0x40) | *(uint32_t *)(argument1 + 0x5f0);
  return argument2;
}
}   // namespace f4m_141786610

// @f4 0x1417866a0
// hknpCompositeShape::getEdgeWeldingInfo   hknpcompositeshape.inl:25
namespace f4m_1417866b0 {
// src: PC_PDB_2019 0x1417866b0
// hknpCompositeShape::getEdgeWeldingInfo: look up the welding info of a child key in the sparse map.

template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    const T& operator[](int i) const { return m_data[i]; }
};

template <typename StoreT>
struct hknpSparseCompactMap
{
    unsigned int m_secondaryKeyMask;
    unsigned int m_sencondaryKeyBits;
    hkArray<unsigned short> m_primaryKeyToIndex;
    hkArray<StoreT> m_valueAndSecondaryKeys;

    __forceinline unsigned int lookup(unsigned int key) const
    {
        if (m_secondaryKeyMask != 0xFFFFFFFF)
        {
            unsigned int secondaryKey = key & m_secondaryKeyMask;
            unsigned int primaryKey = key >> m_sencondaryKeyBits;
            unsigned int lo = m_primaryKeyToIndex[primaryKey];
            unsigned int hi = m_primaryKeyToIndex[primaryKey + 1];
            while (lo < hi)
            {
                unsigned int mid = (lo + hi) >> 1;
                unsigned int entry = m_valueAndSecondaryKeys[mid];
                unsigned int entryKey = entry & m_secondaryKeyMask;
                if (entryKey > secondaryKey)
                {
                    hi = mid;
                }
                else if (entryKey < secondaryKey)
                {
                    lo = mid + 1;
                }
                else
                {
                    return entry >> m_sencondaryKeyBits;
                }
            }
        }
        return 0xFFFFFFFF;
    }
};

class hknpCompositeShape
{
public:
    unsigned char getEdgeWeldingInfo(unsigned int key) const;

    char m_pad0[0x12];
    unsigned char m_numShapeKeyBits;  // 0x12
    char m_pad13[0x30 - 0x13];
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;  // 0x30
};

unsigned char hknpCompositeShape::getEdgeWeldingInfo(unsigned int key) const
{
    unsigned char shift = 32 - m_numShapeKeyBits;
    unsigned int childKey = key >> shift;
    unsigned int info = m_edgeWeldingMap.lookup(childKey);
    if (info != 0xFFFFFFFF)
    {
        return (unsigned char)info;
    }
    return 0;
}
}   // namespace f4m_1417866b0

// @f4 0x141786fa0
// hknpSparseCompactMap<unsigned short>::lookup   hknpsparsecompactmap.inl:72
namespace f4m_141786fb0 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T>
class hknpSparseCompactMap
{
public:
    hkUint32 lookup(hkUint32 key) const;

    hkUint32 m_secondaryKeyMask;
    hkUint32 m_sencondaryKeyBits;
    hkArray<T, hkContainerHeapAllocator> m_primaryKeyToIndex;
    hkArray<T, hkContainerHeapAllocator> m_valueAndSecondaryKeys;
};

// Looks the key up: its high bits pick a range of sorted entries, a binary search on the low bits finds the value.
// src: PC_PDB_2019 0x141786fb0
template<typename T>
hkUint32 hknpSparseCompactMap<T>::lookup(hkUint32 key) const
{
    if (m_secondaryKeyMask == 0xffffffff)
        return 0xffffffff;

    const hkUint32 secondaryKey = key & m_secondaryKeyMask;
    const hkUint32 primaryKey = key >> m_sencondaryKeyBits;

    hkUint32 start = m_primaryKeyToIndex[primaryKey];
    hkUint32 end = m_primaryKeyToIndex[primaryKey + 1];
    while (start < end)
    {
        const hkUint32 mid = (start + end) >> 1;
        const hkUint32 entry = m_valueAndSecondaryKeys[mid];
        const hkUint32 entryKey = m_secondaryKeyMask & entry;
        if (entryKey > secondaryKey)
            end = mid;
        else if (entryKey < secondaryKey)
            start = mid + 1;
        else
            return entry >> m_sencondaryKeyBits;
    }
    return 0xffffffff;
}

template hkUint32 hknpSparseCompactMap<hkUint16>::lookup(hkUint32 key) const;
}   // namespace f4m_141786fb0

// @f4 0x141787050
// hknpGskCollisionCache::setQuality   hknpconvexconvexcollisioncache.inl:64
namespace f4m_141787060 {
// src: PDB 1.10.155
struct hknpCollisionFlags : hkFlags<void, int>
{
};

// src: PDB 1.10.155
struct hknpBodyQuality
{
	enum FlagsEnum
	{
		DROP_MANIFOLD_CACHE = 0x1,
		FORCE_GSK_EXECUTION = 0x2,
		FORCE_GSK_SINGLE_POINT_MANIFOLD = 0x4,
		ALLOW_INTERIOR_TRIANGLE_COLLISIONS = 0x8,
		ENABLE_SILHOUETTE_MANIFOLDS = 0x10,
		USE_HIGHER_QUALITY_CONTACT_SOLVING = 0x40,
		ENABLE_NEIGHBOR_WELDING = 0x80,
		ENABLE_MOTION_WELDING = 0x100,
		ENABLE_TRIANGLE_WELDING = 0x200,
		ANY_WELDING = 0x380,
		ENABLE_CONTACT_CACHING = 0x400,
		REQUEST_LINEAR_ONLY_COLLISION_LOOK_AHEAD = 0x800,
		FORCE_LINEAR_ONLY_COLLISION_LOOK_AHEAD = 0x1000,
		ENABLE_FRICTION_ESTIMATION = 0x2000,
		CUSTOM_NO_SHAPE_KEY_IN_CACHE = 0x4000,
		FIRST_NON_CACHABLE_FLAG = 0x10000,
		CLIP_ANGULAR_VELOCITY = 0x10000,
		USE_DISCRETE_AABB_EXPANSION = 0x20000,
		MERGE_FRICTION_JACOBIANS = 0x40000
	};

	int m_priority;
	hkFlags<FlagsEnum, unsigned int> m_supportedFlags;
	hkFlags<FlagsEnum, unsigned int> m_requestedFlags;
	float m_contactCachingRelativeMovementThreshold;
};

// src: PDB 1.10.155
struct hknpCollisionCache
{
	unsigned int m_bodyA;
	unsigned int m_bodyB;
	unsigned char m_type;
	unsigned char m_sizeDiv16;
	unsigned short m_scratch;
	unsigned short m_linearTim;
	hkFlags<hknpBodyQuality::FlagsEnum, unsigned short> m_qualityFlagsOrTriggerFlags;
};

struct hknpBody;
struct hknpMaterial;
struct hknpShape;

// src: PDB 1.10.155
struct hknpGskCollisionCache : hknpCollisionCache
{
	unsigned char m_gskCache[5];
	unsigned char m_propertyKeysUsed;
	unsigned short m_shapeBmaterialId;
	unsigned int m_propertyOffsets;
	unsigned int m_separatingNormal;

	void setQuality(hknpSolverInfo const& solverInfo, hknpBody const& bodyA, hknpBodyQuality const* qualityA, hknpMaterial const& materialA, hknpShape const& shapeA, hknpBody const& bodyB, hknpBodyQuality const* qualityB, hknpMaterial const& materialB, hknpShape const& shapeB);
};

// src: PDB 1.10.155
struct hknpBody
{
	hkTransformf m_transform;
	hknpCollisionFlags m_flags;
	unsigned int m_collisionFilterInfo;
	unsigned char m_padding2[44];
	unsigned short m_maxTimDistance;
	unsigned short m_maxContactDistance;
	unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
	unsigned char m_padding3[20];
};

// src: PDB 1.10.155
struct hknpMaterial
{
	hkStringPtr m_name;
	unsigned int m_isExclusive;
	hknpCollisionFlags m_flags;
	unsigned char m_padding2[40];
	hkHalf m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance;
	unsigned char m_padding3[22];
};

// src: PDB 1.10.155
struct hknpShape : hkReferencedObject
{
	enum FlagsEnum
	{
		IS_CONVEX_SHAPE = 0x1,
		IS_CONVEX_POLYTOPE_SHAPE = 0x2,
		IS_COMPOSITE_SHAPE = 0x4,
		IS_HEIGHT_FIELD_SHAPE = 0x8,
		USE_SINGLE_POINT_MANIFOLD = 0x10,
		IS_INTERIOR_TRIANGLE = 0x20,
		SUPPORTS_COLLISIONS_WITH_INTERIOR_TRIANGLES = 0x40,
		USE_NORMAL_TO_FIND_SUPPORT_PLANE = 0x80,
		USE_SMALL_FACE_INDICES = 0x100,
		NO_GET_SHAPE_KEYS_ON_SPU = 0x200,
		SHAPE_NOT_SUPPORTED_ON_SPU = 0x400,
		IS_TRIANGLE_OR_QUAD_SHAPE = 0x800,
		IS_QUAD_SHAPE = 0x1000
	};

	hkFlags<FlagsEnum, unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	unsigned char m_dispatchType;
	float m_convexRadius;
	unsigned char m_padding[24];
};

extern __m128 const DAT_142dba620;

// src: PC_PDB_2019 0x141787060
void hknpGskCollisionCache::setQuality(hknpSolverInfo const& solverInfo, hknpBody const& bodyA, hknpBodyQuality const* qualityA, hknpMaterial const& materialA, hknpShape const& shapeA, hknpBody const& bodyB, hknpBodyQuality const* qualityB, hknpMaterial const& materialB, hknpShape const& shapeB)
{
	hkFlags<hknpBodyQuality::FlagsEnum, unsigned int> v10;
	// Q14: Use requested flags only when qualityA has lower priority.
	if (qualityA->m_priority >= qualityB->m_priority)
	{
		v10.setAll(qualityB->m_supportedFlags.get());
		v10.andWith(qualityA->m_requestedFlags.get());
	}
	else
	{
		v10.setAll(qualityB->m_requestedFlags.get());
		v10.andWith(qualityA->m_supportedFlags.get());
	}

	if ((((materialB.m_flags.get() | materialA.m_flags.get()) & 0x200000) |
		 ((shapeB.m_flags.get() | shapeA.m_flags.get()) & 0x10)) != 0)
		v10.orWith(4);

	m_qualityFlagsOrTriggerFlags.setAll((unsigned short)v10.get());

	if ((bodyB.m_flags.get() & bodyA.m_flags.get() & 0x800) != 0)
	{
		__m128 v11 = _mm_cvtsi32_ss(_mm_setzero_ps(), bodyA.m_maxContactDistance);
		__m128 v12 = _mm_cvtsi32_ss(_mm_setzero_ps(), bodyB.m_maxContactDistance);
		// Q14: Reuse one scalar slot for both half-distance bit patterns.
		unsigned int factorBits = (unsigned int)((int)materialA.m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance.getStorage() << 16);
		__m128 v13 = _mm_load_ss(reinterpret_cast<float const*>(&factorBits));
		factorBits = (unsigned int)((int)materialB.m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance.getStorage() << 16);
		__m128 v14 = _mm_load_ss(reinterpret_cast<float const*>(&factorBits));

		m_linearTim = _mm_cvtsi128_si32(_mm_cvttps_epi32(_mm_min_ps(_mm_max_ps(_mm_add_ps(_mm_mul_ps(_mm_max_ps(_mm_shuffle_ps(v13, v13, 0), _mm_shuffle_ps(v14, v14, 0)), solverInfo.m_distanceToLinearTim.m_real), _mm_add_ps(_mm_shuffle_ps(v12, v12, 0), _mm_shuffle_ps(v11, v11, 0))), _mm_setzero_ps()), DAT_142dba620)));
	}
}
}   // namespace f4m_141787060
