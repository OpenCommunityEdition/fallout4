#include "f4_common.h"
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"
#include "hknpSolverInfo.h"
#include "hknpCollisionTypes.h"

// @f4 0x1416b36b0
// hknpStreamContactSolver::buildJacobianCacheless   hknpstreamcontactsolver.cpp:2790
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416b36c0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: reasoned names from contact configuration use
extern const float DAT_142c4b7a8; // Linear recovery velocity
extern const float DAT_142d3d798; // Exponential recovery velocity

class hknpBody;
class hknpMaterial;
class hknpModifierManager;
class hknpCsContactJacWriter;
struct hknpStreamContactJacobian;

// src: PDB 1.10.155
struct hknpCollisionFlags
{
	int m_storage;
};

// src: PDB 1.10.155
class hknpMotion
{
	public:
		hkVector4f m_centerOfMassAndMassFactor;   // 0x00
		hkQuaternionf m_orientation;              // 0x10
		hkHalf m_inverseInertia[4];               // 0x20
};

// src: PDB 1.10.155 (hkcdManifold4 read through hknpPaddedManifold<0>)
struct hknpManifold
{
	public:
		int m_numPoints;                          // 0x00
		float m_minimumDistance;                  // 0x04
		hkVector4f m_normal;                      // 0x10
		hkVector4f m_weldNormal;                  // 0x20
		float m_distances[4];                     // 0x30
		hkVector4f m_positions[4];                // 0x40
		hkVector4f m_gskPosition;                 // 0x80
		unsigned char m_manifoldType;             // 0x90
		unsigned char m_useIncreasedIterations;   // 0x91
		unsigned char m_isNewSurface;             // 0x92
		unsigned char m_isNewManifold;            // 0x93
		int m_numVerticesOfQuad;                  // 0x94
		const hknpMaterial* m_materialB;          // 0x98
		unsigned int m_shapeKeyA;                 // 0xa0
		unsigned int m_shapeKeyB;                 // 0xa4
		void* m_collisionCache;                   // 0xa8
		void* m_collisionCacheInMainMemory;       // 0xb0
		hkVector4f m_comAOffset;                  // 0xc0
		hkVector4f m_comBOffset;                  // 0xd0
		hkVector4f m_invInertiaAndMassFactorA;    // 0xe0
		hkVector4f m_invInertiaAndMassFactorB;    // 0xf0
};

// src: PDB 1.10.155
struct hknpCdBodyBase
{
	public:
		const hknpBody* m_body;          // 0x00
		const void* m_quality;           // 0x08
		const hknpMotion* m_motion;      // 0x10
		const void* m_rootShape;         // 0x18
		const hknpMaterial* m_material;  // 0x20
		unsigned int m_shapeKey;         // 0x28
};

// src: PDB 1.10.155
class hknpStreamContactSolverTypes
{
	public:
		struct BuildConfig
		{
			public:
				hkVector4f m_comA;                        // 0x00
				hkVector4f m_comB;                        // 0x10
				hkRotationf m_orientA;                    // 0x20
				hkRotationf m_orientB;                    // 0x50
				hkSimdFloat32 m_linearRecoveryVel;        // 0x80
				hkSimdFloat32 m_exponentialRecoveryVel;   // 0x90
				hkHalf m_maxImpulse;                      // 0xa0
				unsigned char m_clipImpulseFraction;      // 0xa2
				hkHalf m_friction;                        // 0xa4
				hkHalf m_staticFrictionExtra;             // 0xa6
				hkHalf m_frictionRhsMultiplier;           // 0xa8
				hknpCollisionFlags m_bodyFlags;           // 0xac
				unsigned short m_qualityFlags;            // 0xb0
				const hknpModifierManager* m_modManager;  // 0xb8
				const void* m_tc;                         // 0xc0
		};

		struct MergeFriction
		{
			public:
				bool m_enable;            // 0x00
				int m_numSamples;         // 0x04
				float m_sumImpulses;      // 0x08
				hkVector4f m_applNormal;  // 0x10
				hkVector4f m_applPoint;   // 0x20
				hkVector4f m_M2;          // 0x30
		};

		struct BuildState
		{
			public:
				MergeFriction m_mergeFrict;
		};

		struct ConstraintState
		{
			public:
				hkVector4f m_invInertiaA;              // 0x00
				hkVector4f m_invInertiaB;              // 0x10
				hkVector4f* m_integratedFrictionRhs;   // 0x20
				float* m_distanceOffsets;              // 0x28
				float* m_prevFrameRhss;                // 0x30
				float* m_appliedImpulses;              // 0x38
		};
};

// src: PDB 1.10.155
class hknpStreamContactSolver
{
	public:
		static hknpStreamContactJacobian* buildJacobianCacheless( hknpManifold const& manifold, hknpSolverInfo const& solverInfo,
																  hknpModifierManager const* modifierManager, float frictionIn,
																  float maxImpulseIn, float clipImpulseFractionIn,
																  hknpCollisionFlags bodyFlagsIn, unsigned short bodyQualityFlagsIn,
																  hknpBody const* __restrict bodyA, hknpMotion const* motionA,
																  hknpMaterial const* childMaterialA, hknpBody const* __restrict bodyB,
																  hknpMotion const* motionB, hknpMaterial const* childMaterialB,
																  hknpCsContactJacWriter* writer );
};

namespace StreamContactSolver
{
	hknpStreamContactJacobian* buildContact( hknpSolverInfo const& solverInfo, hknpManifold const* manifold,
											 hknpStreamContactSolverTypes::BuildConfig const& bcfg,
											 hknpStreamContactSolverTypes::BuildState& bs,
											 hknpStreamContactSolverTypes::ConstraintState& cs,
											 hknpCdBodyBase const& cdBodyA, hknpCdBodyBase const& cdBodyB,
											 hknpCsContactJacWriter* writer );
}

// src: PC_PDB_2019 0x1416b36c0
hknpStreamContactJacobian* hknpStreamContactSolver::buildJacobianCacheless( hknpManifold const& manifold,
																		   hknpSolverInfo const& solverInfo,
																		   hknpModifierManager const* modifierManager,
																		   float frictionIn,
																		   float maxImpulseIn,
																		   float clipImpulseFractionIn,
																		   hknpCollisionFlags bodyFlagsIn,
																		   unsigned short bodyQualityFlagsIn,
																		   hknpBody const* __restrict bodyA,
																		   hknpMotion const* motionA,
																		   hknpMaterial const* childMaterialA,
																		   hknpBody const* __restrict bodyB,
																		   hknpMotion const* motionB,
																		   hknpMaterial const* childMaterialB,
																		   hknpCsContactJacWriter* writer )
{
	hknpStreamContactSolverTypes::BuildConfig bcfg;
	hknpStreamContactSolverTypes::BuildState bs;
	hknpStreamContactSolverTypes::ConstraintState cs;
	hknpCdBodyBase cdBodyA;
	hknpCdBodyBase cdBodyB;
	hkVector4f integratedFrictionRhs;

	// Nothing is cached on this path, so the per point data the builder reads
	// back (distance offsets, previous right hand sides, applied impulses) is zero.
	hkVector4f zeroedPointData[4];
	hkVector4f prevImpulses[4];

	bs.m_mergeFrict.m_enable = false;

	prevImpulses[0] = hkVector4f::getZero();
	prevImpulses[1] = hkVector4f::getZero();
	prevImpulses[2] = hkVector4f::getZero();
	prevImpulses[3] = hkVector4f::getZero();
	zeroedPointData[0] = hkVector4f::getZero();
	zeroedPointData[1] = hkVector4f::getZero();
	zeroedPointData[2] = hkVector4f::getZero();
	zeroedPointData[3] = hkVector4f::getZero();

	// Contact frame of both bodies.
	union FloatBits
	{
		float m_float;
		int m_int;
	} frictionBits, maxImpulseBits;

	maxImpulseBits.m_float = maxImpulseIn;
	frictionBits.m_float = frictionIn;
	hkHalf friction;
	friction.setStorage( (hkHalf::Storage)( frictionBits.m_int >> 16 ) );
	hkVector4Util::convertQuaternionToRotation( motionA->m_orientation, bcfg.m_orientA );

	integratedFrictionRhs.setZero();
	bcfg.m_comA = motionA->m_centerOfMassAndMassFactor;
	bcfg.m_comB = motionB->m_centerOfMassAndMassFactor;
	hkVector4Util::convertQuaternionToRotation( motionB->m_orientation, bcfg.m_orientB );

	switch ( manifold.m_manifoldType )
	{
		case 0:   // TYPE_NORMAL
			bcfg.m_maxImpulse.setStorage( (hkHalf::Storage)( maxImpulseBits.m_int >> 16 ) );
			bcfg.m_clipImpulseFraction = (unsigned char)( clipImpulseFractionIn * 0.003921569f );
			bcfg.m_friction = friction;
			bcfg.m_staticFrictionExtra.setZero();
			bcfg.m_frictionRhsMultiplier.setZero();
			bcfg.m_bodyFlags = bodyFlagsIn;
			bcfg.m_qualityFlags = bodyQualityFlagsIn;
			break;
		case 1:   // TYPE_TRIGGER
			bcfg.m_maxImpulse.setZero();
			bcfg.m_clipImpulseFraction = 0xff;
			bcfg.m_friction.setZero();
			bcfg.m_staticFrictionExtra.setZero();
			bcfg.m_frictionRhsMultiplier.setZero();
			bcfg.m_bodyFlags = bodyFlagsIn;
			bcfg.m_qualityFlags = bodyQualityFlagsIn;
			break;
		case 2:   // TYPE_TOI
			bcfg.m_maxImpulse.setZero();
			bcfg.m_clipImpulseFraction = 0xff;
			bcfg.m_friction = friction;
			bcfg.m_staticFrictionExtra.setZero();
			bcfg.m_frictionRhsMultiplier.setZero();
			bcfg.m_bodyFlags = bodyFlagsIn;
			bcfg.m_qualityFlags = bodyQualityFlagsIn;
			break;
		case 3:   // TYPE_DISABLED
			bcfg.m_maxImpulse.setZero();
			bcfg.m_clipImpulseFraction = 0xff;
			bcfg.m_friction.setZero();
			bcfg.m_staticFrictionExtra.setZero();
			bcfg.m_frictionRhsMultiplier.setZero();
			bcfg.m_bodyFlags.m_storage = 0;
			bcfg.m_qualityFlags = 0;
			break;
	}

	bcfg.m_comA.add( manifold.m_comAOffset );
	bcfg.m_comB.add( manifold.m_comBOffset );

	bcfg.m_linearRecoveryVel = hkSimdFloat32::fromFloat( DAT_142c4b7a8 );
	bcfg.m_exponentialRecoveryVel = hkSimdFloat32::fromFloat( DAT_142d3d798 );

	cs.m_integratedFrictionRhs = &integratedFrictionRhs;
	cs.m_distanceOffsets = (float*)&zeroedPointData[0];
	cs.m_prevFrameRhss = (float*)&zeroedPointData[0];
	cs.m_appliedImpulses = (float*)prevImpulses;

	cs.m_invInertiaA.load<4>( motionA->m_inverseInertia );
	cs.m_invInertiaB.load<4>( motionB->m_inverseInertia );

	bcfg.m_modManager = modifierManager;
	bcfg.m_tc = nullptr;

	// Gravity impulse of the step, scaled by the inverse mass of the pair, so a
	// fresh contact starts where the free motion would have taken it.
	hkVector4f invMassSum;
	invMassSum.setAdd( cs.m_invInertiaB, cs.m_invInertiaA );

	hkSimdFloat32 invMassTotal;
	invMassTotal.setReciprocal< HK_ACC_12_BIT, HK_DIV_SET_ZERO >( invMassSum.getComponent<3>() );

	hkSimdFloat32 nomGrav;
	nomGrav.load<1>( &solverInfo.m_nominalGravityLength );
	nomGrav.mul( solverInfo.m_subStepDeltaTime );
	invMassTotal.mul( nomGrav );
	invMassTotal.store<1>( cs.m_appliedImpulses );

	cdBodyA.m_body = bodyA;
	cdBodyA.m_motion = motionA;
	cdBodyA.m_rootShape = nullptr;
	cdBodyA.m_quality = nullptr;
	cdBodyA.m_material = childMaterialA;
	cdBodyA.m_shapeKey = (unsigned int)-1;

	cdBodyB.m_body = bodyB;
	cdBodyB.m_motion = motionB;
	cdBodyB.m_material = childMaterialB;
	cdBodyB.m_rootShape = nullptr;
	cdBodyB.m_quality = nullptr;
	cdBodyB.m_shapeKey = (unsigned int)-1;

	return StreamContactSolver::buildContact( solverInfo, &manifold, bcfg, bs, cs, cdBodyA, cdBodyB, writer );
}
}   // namespace f4m_1416b36c0
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416b93b0
// hknpStreamContactSolver::solveJacobians   hknpstreamcontactsolver.cpp:2645
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace f4m_1416b93c0 {
// src: PC_PDB_2019 0x1416cbe50 (types, fields and inline sites)
// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h)
// src: Havok 2014.1.0 SDK (Common/Base/Container/BlockStream/hkBlockStreamBaseIterators.h:21-87, hkBlockStreamBaseIterators.inl:30-50, hkBlockStream.h:103-127, hkBlockStream.inl:133-138)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#ifndef HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#endif
#define HK_DISABLE_OLD_VECTOR4_INTERFACE

// Q14: Inline the stream, size and solver helpers into the contact specialization.
// Our names include byteOffset, the mode labels, applied, row, angularA, angularB, vector intermediates,
// exec and the mode parameters of the inline helpers. The target has no
// recorded locals. Our local names include firstRange, stats, jac, state,
// bytesLeft, wordsLeft, numPoints, manifoldType, solve, cache, modTypes,
// frictionType, xyz, contiguous, local, angVelA, impulseApplied, vel, radius, a,
// temps, stateBytes, stateWords, clipped, impulses and the loop indices.
// Q14: This switch never uses the paired template arm from 0x1416cf310 and 0x1416cefb0. Dropping it breaks the match.

extern const int DAT_142dc0c58[];

// src: Havok 2014.1.0 SDK (Common/Base/Container/BlockStream/hkBlockStreamBaseIterators.h:21-87, hkBlockStreamBaseIterators.inl:30-50); PC_PDB_2019 0x1416d1880 (public advanceAndAccessNext)
namespace hkBlockStreamBase {
struct Block;
// Q14: Align ranges to 16 so the linked range includes its full storage.
__declspec(align(16)) class Range {
public:
  Block *m_startBlock;
  hkUint16 m_startByteLocation;
  hkUint16 m_startBlockNumElements;
  int m_numElements;
};
class LinkedRange : public Range {
public:
  LinkedRange *m_next;
};

class Reader {
public:
  void setToRange(const Range *range);
  __forceinline const void *access() const { return m_currentByteLocation; }

protected:
  const void *advanceToNewBlock();

public:
  __forceinline const void *advanceAndAccessNext(int thisElemSize) {
    m_numElementsToReadInThisBlock = m_numElementsToReadInThisBlock - 1;
    if (m_numElementsToReadInThisBlock > 0) {
      // Q14: Update the cursor directly. Return the new block directly on the slow path.
      m_currentByteLocation = hkAddByteOffsetConst(m_currentByteLocation, thisElemSize);
      return m_currentByteLocation;
    } else {
      return advanceToNewBlock();
    }
  }

  const hkBlockStreamBase::Block *m_currentBlock;
  const char *m_currentByteLocation;
  int m_numElementsToReadInOtherBlocks;
  int m_numElementsToReadInThisBlock;
};
class Modifier : public Reader {
public:
  __forceinline void setToRange(const Range *range) { Reader::setToRange(range); }
  __forceinline void *access() { return const_cast<void *>(Reader::access()); }
  // Blocks are 4 KB; the block header is part of that size.
  __forceinline int getBlockBytesLeft() const {
    return int(hkAddByteOffsetConst(reinterpret_cast<const char *>(m_currentBlock), 0x1000) -
               m_currentByteLocation);
  }
  __forceinline void *batchAdvanceAndAccessNext(unsigned int count, int thisElemSize) {
    const char *nextLocation = hkAddByteOffsetConst(m_currentByteLocation, count * thisElemSize);
    m_currentByteLocation = nextLocation;
    m_numElementsToReadInThisBlock = m_numElementsToReadInThisBlock - count;
    if (m_numElementsToReadInThisBlock > 0)
      return const_cast<char *>(nextLocation);
    return advanceToNewBlock();
  }

protected:
  void *advanceToNewBlock();

public:
  void *m_allocator;
};
} // namespace hkBlockStreamBase

// src: Havok 2014.1.0 SDK (Common/Base/Container/BlockStream/hkBlockStream.h:103-127, hkBlockStream.inl:133-138)
template <typename T> class hkBlockStream {
public:
  class Modifier : public hkBlockStreamBase::Modifier {};
  class Reader : public hkBlockStreamBase::Reader {
  public:
    template <typename T2> __forceinline const T2 *advanceAndAccessNext(int thisElemSize) {
      return (const T2 *)hkBlockStreamBase::Reader::advanceAndAccessNext(thisElemSize);
    }
  };
};

// src: PC_PDB_2019
class hknpCsUint8Reader : public hkBlockStream<unsigned char>::Reader {};

// src: PC_PDB_2019
struct hknpSolverStep {
  hkPadSpu<int> m_currentStep;
  hkSimdFloat32 m_intregratePositionFactor;
  hkPadSpu<int> m_flags;

  __forceinline unsigned int isLastIteration() const { return (unsigned int)(m_flags & 2); }
};

// src: PC_PDB_2019
struct hknpBodyIdBaseDiscriminant {};
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> {
  hknpBodyId() {}
  explicit hknpBodyId(int value) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(value) {}
  hknpBodyId(const hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> &handle)
      : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(handle) {}
};

// src: PC_PDB_2019 hkcdGsk::Cache
namespace hkcdGsk {
struct Cache {
  hkUint8 m_vertexIds[4];
  hkUint8 m_dimAb;
};
} // namespace hkcdGsk
struct hknpManifoldSolverInfo {
  hkHalf m_frictionRhsMultiplier;
  hkUint8 m_manifoldIndex;
  hkUint8 m_flags;
};
struct hknpManifoldCollisionCache {
  hknpBodyId m_bodyA, m_bodyB;
  hkUint8 m_type, m_sizeDiv16;
  // src: PC_PDB_2019 hknpCollisionCache::m_scratch
  union {
    struct {
      hkUint8 m_edgeWeldingInfo, m_propertiesStartOffset;
    } m_gsk;
    struct {
      hkUint8 m_state;
    } m_trigger;
    hkUint16 m_data16;
  } m_scratch;
  hkUint16 m_linearTim, m_qualityFlagsOrTriggerFlags;
  hkcdGsk::Cache m_gskCache;
  hkUint8 m_propertyKeysUsed;
  hkUint16 m_shapeBmaterialId;
  hkUint32 m_propertyOffsets;
  hkUint32 m_separatingNormal;
  hknpManifoldSolverInfo m_manifoldSolverInfo;

  // The normal impulses are stored after the property blocks of the cache.
  __forceinline float *getImpulsesApplied() {
    const int keysUsed = m_propertyKeysUsed & 1;
    const int propertyBytes = (int((m_propertyOffsets & 0xf) * 4) + 15) & ~15;
    const int offset =
        propertyBytes * (1 - keysUsed) + (m_scratch.m_gsk.m_propertiesStartOffset + keysUsed * 4) * 16;
    return hkAddByteOffset(reinterpret_cast<float *>(this), offset);
  }
};

// src: PC_PDB_2019
struct hknpStreamContactJacobian {
  unsigned char m_type;
  unsigned char m_flags;
  unsigned char m_numPoints;
  unsigned char m_frictionType;
  unsigned char m_modTypes;
  unsigned char m_manifoldType;
  unsigned char m_clipImpulseFraction;
  unsigned char m_padding0;
  hknpBodyId m_bodyA;
  hknpBodyId m_bodyB;
  unsigned int m_solverVelIdA;
  unsigned int m_solverVelIdB;
  float m_clipMaxImpulse;
  unsigned int m_padding1;
  hkVector4f m_normal;
  hkPackedUnitVector<3> m_contactPlaneNormal;
  unsigned short m_padding2;
  hknpManifoldCollisionCache *m_manifoldCache;
  hknpStreamContactJacobian &operator=(const hknpStreamContactJacobian &);
};

// src: PC_PDB_2019
struct hknpStreamContactSolverTypes {
  struct JacModHdr {
    unsigned int m_bodyFlags;
    unsigned char m_modTypes;
    unsigned char m_pad1[11];
  };

  struct JacModSurfaceVel {
    hkVector4f m_deltaRhs;
  };

  struct JacModInertiaFactor {
    hkHalf m_inertiaFactorA[4];
    hkHalf m_inertiaFactorB[4];
  };

  struct JacModMfoldData {
    unsigned int m_shapeKeyA;
    unsigned int m_shapeKeyB;
    unsigned int m_pad[2];
  };
};

// src: PC_PDB_2019
class __declspec(align(16)) hknpSolverVelocity {
private:
  float m_linearVelocity[3];
  float m_angularVelocity[3];
  hkHalf m_invInertiaTensor[3];
  hkHalf m_invMassIntertia;

  __forceinline const hkVector4f *vector1() const { return (const hkVector4f *)this + 1; }

public:
  __forceinline const hkVector4f *linearVelocity() const { return (const hkVector4f *)this; }
  __forceinline hkVector4f *linearVelocity() {
    // Q14: Take the address of the linear components before viewing the packed vector.
    float *xyz = m_linearVelocity;
    return reinterpret_cast<hkVector4f *>(xyz);
  }

  __forceinline void getAngularVelocity(hkVector4f &angVelOut) const {
    angVelOut.load<4, HK_IO_NATIVE_ALIGNED>(m_angularVelocity);
    angVelOut.zeroComponent<3>();
  }

  __forceinline void getInvInertias(hkVector4f &invInertiasOut) const {
    hkHalf8Util::unpackSecond(*vector1(), invInertiasOut);
  }

  __forceinline void setVelocity(const hkVector4f &linVel, const hkVector4f &angVel) {
    hkVector4f angPerm;
    angPerm.setPermutation<hkVectorPermutation::YZXX>(angVel);
    linearVelocity()->setXYZ_W(linVel, angPerm);
    angPerm.store<2>(&m_angularVelocity[1]);
  }
};

// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h); PC_PDB_2019 (getEffMassSr, getRhsSr renames)
class hkp2AngJacobian {
public:
  hkVector4f m_angular[2];

  __forceinline const hkSimdFloat32 getRhsSr() const { return m_angular[1].getComponent<3>(); }
};

// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h); PC_PDB_2019 (getRhsSr, getUserValueSr renames)
class hkp1Lin2AngJacobian {
public:
  hkVector4f m_linear0;
  hkVector4f m_angular[2];

  __forceinline const hkSimdFloat32 getRhsSr() const { return m_linear0.getComponent<3>(); }
  __forceinline hkSimdFloat32 getUserValueSr() const { return m_angular[1].getComponent<3>(); }
};

class hknpCsJacRange : public hkBlockStreamBase::LinkedRange {
public:
  hkUint8 m_solverId;
};
class hknpCsJacAndTempsRange : public hknpCsJacRange {
public:
  hkBlockStreamBase::Range m_tempsRange;
};
class hknpCsContactJacRange : public hknpCsJacAndTempsRange {
public:
  int m_totalBytes, m_maxNumPoints;
};
class hknpSolverStepInfo;
struct hknpIdxRange {
  int m_start, m_numElements;
};

// src: PDB 1.10.155 (0x1419996f0), hknpCollisionFlags
struct hknpCollisionFlags : public hkFlags<void, int> {
  hknpCollisionFlags(const int &other) : hkFlags<void, int>(other) {}
  hknpCollisionFlags() {}
  operator int() const { return get(); }
};
class hknpSimulationThreadContext;
namespace StreamContactSolver {
struct ImpulseClipper;
}
struct hknpCdBody;
struct hknpCdBodyBase;
struct hknpSolverInfo;
struct hknpManifold;
class hknpModifierSharedData;
class hknpContactJacobian;
struct hknpCollisionCacheDestructReason {
  enum Enum : int;
};
class hknpModifier {
public:
  struct ContactSolverCallbackInput {
    const hknpStreamContactJacobian *m_contactJacobian;
    const hknpStreamContactJacobian *m_contactJacobianInMainMemory;
    hknpManifoldCollisionCache *m_collisionCache;
    int m_manifoldIndex;
    hkUint32 m_wasImpulseClipped;
  };
  struct ManifoldCreatedCallbackInput;
  // src: PDB 1.10.155, virtual slots 1 to 6 (0x1419996f0)
  virtual ~hknpModifier();
  virtual int getEnabledFunctions() = 0;
  virtual void manifoldCreatedCallback(const hknpSimulationThreadContext &tl,
                                       const hknpModifierSharedData &sharedData, const hknpCdBody &cdBodyA,
                                       const hknpCdBody &cdBodyB,
                                       hknpModifier::ManifoldCreatedCallbackInput *input);
  virtual void manifoldProcessCallback(const hknpSimulationThreadContext &tl,
                                       const hknpModifierSharedData &sharedData, const hknpCdBody &cdBodyA,
                                       const hknpCdBody &cdBodyB, hknpManifold *manifold);
  virtual void manifoldDestroyedCallback(const hknpSimulationThreadContext &tl,
                                         const hknpModifierSharedData &sharedData,
                                         const hknpCdBodyBase &cdBodyA, const hknpCdBodyBase &cdBodyB,
                                         hknpManifoldCollisionCache *cache,
                                         hknpCollisionCacheDestructReason::Enum reason);
  virtual void postContactJacobianSetup(const hknpSimulationThreadContext &tl,
                                        const hknpSolverInfo &solverInfo, const hknpCdBodyBase &cdBodyA,
                                        const hknpCdBodyBase &cdBodyB,
                                        const hknpManifoldCollisionCache *cache, const hknpManifold *manifold,
                                        hknpContactJacobian *jacobian, int mxJacIdx);
  virtual void postContactJacobianReused(const hknpSimulationThreadContext &tl,
                                         const hknpSolverInfo &solverInfo, const hknpCdBodyBase &cdBodyA,
                                         const hknpCdBodyBase &cdBodyB, hknpManifoldCollisionCache *cache,
                                         hknpStreamContactJacobian *jac);
  virtual void postContactSolve(const hknpSimulationThreadContext &tc,
                                const hknpModifier::ContactSolverCallbackInput &input,
                                const hkVector4f &contactImpulses, float frictionFactor);
  virtual void postContactImpulseClipped(const hknpSimulationThreadContext &tc,
                                         const hknpModifier::ContactSolverCallbackInput &input,
                                         const float &sumContactImpulseUnclipped,
                                         const float &sumContactImpulseClipped);
};
class hknpModifierManager {
public:
  enum FunctionType { FUNCTION_POST_CONTACT_SOLVE = 4, FUNCTION_POST_CONTACT_IMPULSE_CLIPPED = 5 };
  struct ModifierEntry {
    hknpCollisionFlags m_enablingFlags;
    hknpModifier *m_modifier;
  };
  struct ModifierEntries {
    int m_allEnablingFlags;
    int m_numModifiers;
    ModifierEntry m_entries[8];
  };
  __forceinline hkUint32 isFunctionRegistered(int function, hknpCollisionFlags flags) const {
    return m_modifiersPerFunction[function].m_allEnablingFlags & flags.get();
  }
  ModifierEntries m_modifiersPerFunction[10];
};
struct hkCommand {
  hkUint16 m_sizePaddedTo16;
  hkUint8 m_filterBits;
  hkUint8 m_primaryType;
  hkUint16 m_secondaryType;
};
struct hknpBinaryBodyEvent : hkCommand {
  hknpBodyId m_bodyIds[2];
};
struct hknpContactSolverEvent : hknpBinaryBodyEvent {
  const hknpStreamContactJacobian *m_contactJacobian;
  hkUint8 m_manifoldIndex;
  hkUint8 m_contactSolverType;
};
struct hknpMotionWeldTOICommand : hknpContactSolverEvent {
  hknpMotionWeldTOICommand(hknpBodyId bodyA, hknpBodyId bodyB);
};
// src: PC_PDB_2019 hkSecondaryCommandDispatcher inherits the four base slots.
class hkSecondaryCommandDispatcher : public hkReferencedObject {
public:
  virtual void exec(const hkCommand &command);
};
class hkBlockStreamCommandWriter : public hkSecondaryCommandDispatcher {};
// src: PC_PDB_2019 hknpInplaceTriangleShape and hkBlockStreamBase::Stream
class hknpInplaceTriangleShape {
public:
  __declspec(align(16)) unsigned char m_buffer[240];
};
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
class Stream {
public:
  hkBlockStreamAllocator *m_allocator;
  int m_numTotalElements;
  Stream *m_blockStreamPpu;
  hkBool m_partiallyFreed, m_zeroNewBlocks, m_isLocked, m_spuWronglySentConsumedBlockStreamBack;
  hkInplaceArrayAligned16<Block *, 24, hkContainerHeapAllocator> m_blocks;
};
} // namespace hkBlockStreamBase
template <> class hkBlockStream<hkCommand> : public hkBlockStreamBase::Stream {};
// src: PC_PDB_2019 hknpSimulationThreadContext
class hknpSimulationThreadContext {
public:
  void *m_world;
  const void *m_qualities;
  hkPadSpu<unsigned int> m_numQualities;
  const void *m_materials;
  hkPadSpu<unsigned int> m_numMaterials;
  const void *m_motionProperties;
  hkPadSpu<hknpModifierManager *> m_modifierManager;
  const void *m_shapeTagCodec;
  int m_contactSolverType;
  hknpInplaceTriangleShape m_triangleShapePrototype0, m_triangleShapePrototype1;
  void *m_triangleShapePrototypes[2];
  void *m_deactivationData;
  hknpSolverStepInfo *m_solverStepInfo;
  void *m_deactivationStepInfo;
  void *m_cellIdxToGlobalSolverId;
  void *m_spaceSplitterData;
  bool m_useHeapMemoryForJacobians;
  void *m_tempAllocator, *m_heapAllocator, *m_jacobianAllocator;
  void *m_jacInjectors[3];
  hkBlockStream<hkCommand> m_commandBlockStream;
  hkPadSpu<hkBlockStreamCommandWriter *> m_commandWriter;
  __forceinline void execCommand(const hkCommand &command) const { m_commandWriter->exec(command); }
};

static_assert(offsetof(hknpSimulationThreadContext, m_commandWriter) == 0x3a0, "command writer");

// src: PC_PDB_2019 0x1416ca400
namespace StreamContactSolver {
enum FrictionType {
  JH_NO_FRICTION = 0,
  JH_FRICTION_3D = 3,
  JH_FRICTION_3D_ITER = 4,
  JH_NUM_FRICTION_TYPES = 5
};

enum ModifierType {
  MODIFIER_NONE = 0x0,
  MODIFIER_MASSCHANGER = 0x1,
  MODIFIER_SURFACEVEL = 0x2,
  MODIFIER_FUNC_BEGIN = 0x4,
  MODIFIER_FUNC_POSTSOLVE = 0x4,
  MODIFIER_FUNC_CLIPPED = 0x8,
  MODIFIER_FUNC_TOI = 0x10,
  MODIFIER_MFOLD_DATA = 0x1c
};

enum JacHeaderFlags {
  JH_NO_FLAGS = 0x0,
  JH_IS_LINK_FLIPPED = 0x1,
  JH_CONVERGE = 0x2,
  JH_ENABLE_STICKY = 0x4,
  JH_SURFACE_VELOCITY_DIRTY = 0x8
};

struct JacAngular {
  hkVector4f m_angular[2];

  __forceinline hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
  __forceinline hkSimdFloat32 getRhs() const { return m_angular[1].getW(); }
};

struct Jac3dFriction {
  hkp1Lin2AngJacobian m_jacDir0;
  hkp1Lin2AngJacobian m_jacDir1;
  hkp2AngJacobian m_jacAng;
  float m_invJac01;
  float m_maxImpulse;
  float m_contactRadius;
  float m_iterativeFriction;
};

struct PairVelocities {
  hkVector4f m_angVelA;
  hkVector4f m_angVelB;
  hkVector4f m_linVelA;
  hkVector4f m_linVelB;
};

struct VelocityAccumulator : public PairVelocities {
  hkVector4f m_invMassA;
  hkVector4f m_invMassB;
  hknpSolverVelocity *m_velA;
  hknpSolverVelocity *m_velB;
  hkSimdFloat32 m_iterSumImpulses;

  template <int ONE_BODY>
  __forceinline void read(const hknpStreamContactJacobian *header, hknpSolverVelocity **sv) {
    // Q14: Resolve both pointers before unpacking each quantity for A and B.
    // Q14: Clear the pointer and all three vectors for a fixed B.
    const int flipped = header->m_flags & JH_IS_LINK_FLIPPED;
    m_velA = &sv[flipped][header->m_solverVelIdA];
    m_velB = ONE_BODY ? 0 : &sv[1 - flipped][header->m_solverVelIdB];
    // Q14: Unpack the two resolved velocity pointers in a second read overload.
    read<ONE_BODY>(m_velA, m_velB);
  }

  template <int ONE_BODY> __forceinline void read(hknpSolverVelocity *velA, hknpSolverVelocity *velB) {
    velA->getAngularVelocity(m_angVelA);
    if (ONE_BODY)
      m_angVelB.setZero();
    else
      velB->getAngularVelocity(m_angVelB);
    m_linVelA = *velA->linearVelocity();
    if (ONE_BODY)
      m_linVelB.setZero();
    else
      m_linVelB = *velB->linearVelocity();
    velA->getInvInertias(m_invMassA);
    if (ONE_BODY)
      m_invMassB.setZero();
    else
      velB->getInvInertias(m_invMassB);
    m_iterSumImpulses.setZero();
  }

  template <int ONE_BODY> __forceinline void write(hknpSolverVelocity *velA, hknpSolverVelocity *velB) {
    // Q14: Bind the angular velocity and destination for A by reference.
    const hkVector4f &angVelA = m_angVelA;
    hknpSolverVelocity &a = *velA;
    a.setVelocity(m_linVelA, angVelA);
    if (!ONE_BODY) {
      velB->setVelocity(m_linVelB, m_angVelB);
    }
  }

  // Q14: Forward the stored velocity pointers to the two-argument writer.
  template <int ONE_BODY> __forceinline void write() { write<ONE_BODY>(m_velA, m_velB); }
};

struct SolveStateHdr {
  float frictionFraction;
  float firstNormalImpulse;

  __forceinline float *normalImpulse(int idx) { return &firstNormalImpulse + idx; }
  __forceinline const float *normalImpulse(int idx) const { return &firstNormalImpulse + idx; }
  static __forceinline int sizeOfSolveState(int numPoints) { return (numPoints + 1) * int(sizeof(float)); }
  __forceinline void init(int numPoints) { hkString::memSet4(this, 0, sizeOfSolveState(numPoints) / 4); }
  template <int WRITE_FRICTION> __forceinline void write(hknpManifoldCollisionCache *cache, int numPoints) {
    // Q14: Copy the impulses with an int index and float pointers.
    float *normalImpulses = cache->getImpulsesApplied();
    const float *pimp = &firstNormalImpulse;
    for (int i = 0; i < numPoints; i++)
      normalImpulses[i] = pimp[i];
    if (WRITE_FRICTION)
      cache->m_manifoldSolverInfo.m_frictionRhsMultiplier.setReal<false>(frictionFraction);
  }
};

struct ConvergeState {
  hkSimdFloat32 maxDv;

  __forceinline void reset() { maxDv.setZero(); }
  __forceinline void update(const hkSimdFloat32 &dv) { maxDv.setMax(maxDv, dv); }
};

struct ImpulseClipper {
  hkSimdFloat32 maxImpulseThreshold;
  hkSimdFloat32 maxImpulseToAppply;
  float sumUnclipped;
  float sumClipped;
  unsigned int wasClipped;
  bool hasModifier;
  bool enableSticky;

  template <int CLIP> __forceinline void init(const hknpStreamContactJacobian *header) {
    if (CLIP) {
      // Q14: The clipped cases record the callback bit even when the solve ignores it.
      hasModifier = (header->m_modTypes & MODIFIER_FUNC_CLIPPED) != 0;
      sumClipped = 0.0f;
      wasClipped = 0;
      sumUnclipped = 0.0f;
      maxImpulseThreshold.load<1, HK_IO_NATIVE_ALIGNED>(&header->m_clipMaxImpulse);
      hkSimdFloat32 fraction;
      fraction.setFromUint8(header->m_clipImpulseFraction);
      fraction.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>());
      maxImpulseToAppply.setMul(fraction, maxImpulseThreshold);
    }
    enableSticky = (header->m_flags & JH_ENABLE_STICKY) != 0;
  }

  __forceinline void clipBelow(const hkSimdFloat32 &impulseApplied, hkSimdFloat32 &impulse) const {
    hkSimdFloat32 minImp;
    // Q14: Set the lower bound in separate sticky and zero branches.
    if (enableSticky) {
      minImp = -impulseApplied;
    } else {
      minImp.setZero();
    }
    impulse.setMax(minImp, impulse);
  }

  __forceinline void clipAbove(hkSimdFloat32 &impulse) {
    wasClipped |= impulse.isGreater(maxImpulseThreshold);
    hkSimdFloat32 suc;
    suc.load<1, HK_IO_NATIVE_ALIGNED>(&sumUnclipped);
    hkSimdFloat32 sc;
    sc.load<1, HK_IO_NATIVE_ALIGNED>(&sumClipped);
    suc.add(impulse);
    // Q14: Name the comparison mask before selecting the clipped impulse.
    const hkVector4fComparison clipped = impulse.greater(maxImpulseThreshold);
    impulse.setSelect(clipped, maxImpulseToAppply, impulse);
    sc.add(impulse);
    suc.store<1, HK_IO_NATIVE_ALIGNED>(&sumUnclipped);
    sc.store<1, HK_IO_NATIVE_ALIGNED>(&sumClipped);
  }

  template <int CLIP> __forceinline void clip(const hkSimdFloat32 &impulseApplied, hkSimdFloat32 &impulse) {
    clipBelow(impulseApplied, impulse);
    if (CLIP) {
      clipAbove(impulse);
    }
  }
};

struct Stats {
  int iter;
  unsigned int id;
  unsigned int solveJacCallCount;
  unsigned int manifoldCount;
  unsigned int contactPointCount;
  unsigned int contactPairPointCount;
  unsigned int solveSingleNoEarlyOutCount;
  unsigned int contiguousManifoldCount;
  unsigned int staticManifoldCount;
  unsigned int staticContactPointCount;
};

template <typename T> __forceinline T *byteOffset(const void *base, int offset) {
  return (T *)((char *)base + offset);
}

__forceinline int sizeoOfJacFriction(int frictionType) { return DAT_142dc0c58[frictionType]; }

__forceinline int sizeoOfUpToJacAng(int pointIdx) {
  return (int)sizeof(hknpStreamContactJacobian) + pointIdx * (int)sizeof(JacAngular);
}

__forceinline int sizeoOfUpToFriction(int numPoints) { return sizeoOfUpToJacAng(numPoints); }

__forceinline int sizeoOfUpToFriction(const hknpStreamContactJacobian *jh) {
  // Q14: Use the end of the angular rows as the start of friction.
  return sizeoOfUpToJacAng(jh->m_numPoints);
}

__forceinline int sizeoOfJacModData(unsigned char modTypes) {
  // Q14: Keep the nonempty branch first, as in getTotalSize (0x1416b3640).
  if (modTypes) {
    return static_cast<int>(
        sizeof(hknpStreamContactSolverTypes::JacModHdr) +
        ((modTypes & MODIFIER_SURFACEVEL) ? sizeof(hknpStreamContactSolverTypes::JacModSurfaceVel) : 0) +
        ((modTypes & MODIFIER_MASSCHANGER) ? sizeof(hknpStreamContactSolverTypes::JacModInertiaFactor) : 0) +
        ((modTypes & MODIFIER_MFOLD_DATA) ? sizeof(hknpStreamContactSolverTypes::JacModMfoldData) : 0));
  }
  return 0;
}

__forceinline int sizeoOfUpToModHdr(int numPoints, unsigned char frictionType) {
  return sizeoOfUpToFriction(numPoints) + sizeoOfJacFriction(frictionType);
}

__forceinline int sizeoOfUpToModHdr(const hknpStreamContactJacobian *jh) {
  return sizeoOfUpToModHdr(jh->m_numPoints, jh->m_frictionType);
}

// Q14: Pass the point count and both type bytes directly to the size helper.
__forceinline int sizeOf(int numPoints, unsigned char frictionType, unsigned char modTypes) {
  return sizeoOfUpToModHdr(numPoints, frictionType) + sizeoOfJacModData(modTypes);
}

__forceinline int sizeoOfUpToSurfaceVel(const hknpStreamContactSolverTypes::JacModHdr *hdr) {
  return hdr->m_modTypes ? (int)sizeof(hknpStreamContactSolverTypes::JacModHdr) : 0;
}

__forceinline int sizeoOfUpToInertiaFactor(const hknpStreamContactSolverTypes::JacModHdr *hdr) {
  return sizeoOfUpToSurfaceVel(hdr) + (int)((hdr->m_modTypes & MODIFIER_SURFACEVEL)
                                                ? sizeof(hknpStreamContactSolverTypes::JacModSurfaceVel)
                                                : 0);
}

__forceinline hknpStreamContactSolverTypes::JacModHdr *getJacModHdr(const hknpStreamContactJacobian *jh) {
  return byteOffset<hknpStreamContactSolverTypes::JacModHdr>(jh, sizeoOfUpToModHdr(jh));
}

__forceinline hknpStreamContactSolverTypes::JacModSurfaceVel *
getJacModSurfaceVel(const hknpStreamContactSolverTypes::JacModHdr *hdr) {
  return (hknpStreamContactSolverTypes::JacModSurfaceVel *)((char *)hdr + sizeoOfUpToSurfaceVel(hdr));
}

__forceinline hknpStreamContactSolverTypes::JacModInertiaFactor *
getJacModInertiaFactor(const hknpStreamContactSolverTypes::JacModHdr *hdr) {
  return byteOffset<hknpStreamContactSolverTypes::JacModInertiaFactor>(hdr, sizeoOfUpToInertiaFactor(hdr));
}

__forceinline void modify(const hknpStreamContactJacobian *header, VelocityAccumulator *accum) {
  if (header->m_modTypes & MODIFIER_MASSCHANGER) {
    const hknpStreamContactSolverTypes::JacModHdr *jmh = getJacModHdr(header);
    const hknpStreamContactSolverTypes::JacModInertiaFactor *jmif = getJacModInertiaFactor(jmh);
    // Q14: Load both scales before either multiply and scale the zero B vector in cases 1 and 9.
    hkVector4f inertiaFactorA;
    inertiaFactorA.load<4>(jmif->m_inertiaFactorA);
    hkVector4f inertiaFactorB;
    inertiaFactorB.load<4>(jmif->m_inertiaFactorB);
    accum->m_invMassA.mul(inertiaFactorA);
    accum->m_invMassB.mul(inertiaFactorB);
  }
}

template <int ONE_BODY>
__forceinline hkSimdFloat32 calcNormalVelDiff(const hkVector4f &normal, const JacAngular *aj,
                                              const hkVector4f &linVelA, const hkVector4f &angVelA,
                                              const hkVector4f &linVelB, const hkVector4f &angVelB) {
  hkVector4f c;
  if (ONE_BODY) {
    c = linVelA;
  } else {
    c.setSub(linVelA, linVelB);
  }
  // Q14: Multiply the linear term separately and add it after the angular terms.
  c.mul(normal);
  hkVector4f a;
  a.setMul(aj->m_angular[0], angVelA);
  if (!ONE_BODY) {
    // Q14: Accumulate the second angular product directly in the normal projection.
    a.addMul(aj->m_angular[1], angVelB);
  }
  a.add(c);
  // Q14: Return the named horizontal sum as in calcNormalVelDiff at 0x1416cbe50.
  hkSimdFloat32 vel = a.horizontalAdd<3>();
  return vel;
}

template <int ONE_BODY>
__forceinline hkSimdFloat32 calcNormalVelDiff(const hknpStreamContactJacobian *header, const JacAngular *aj,
                                              VelocityAccumulator &accum) {
  // Q14: Subtract the projection directly from the target velocity.
  return aj->getRhs() - calcNormalVelDiff<ONE_BODY>(header->m_normal, aj, accum.m_linVelA, accum.m_angVelA,
                                                    accum.m_linVelB, accum.m_angVelB);
}

template <int CLIP>
__forceinline void clipAndStoreImpulse(ImpulseClipper &clipper, hkSimdFloat32 &impulse,
                                       float *impulseAppliedPtr, const hkSimdFloat32 &prevImpulse) {
  clipper.clip<CLIP>(prevImpulse, impulse);
  // Q14: Store the updated impulse through a named scalar in both overloads.
  const hkSimdFloat32 impulseApplied = prevImpulse + impulse;
  impulseApplied.store<1>(impulseAppliedPtr);
}

template <int CLIP>
__forceinline void clipAndStoreImpulse(ImpulseClipper &clipper, hkSimdFloat32 &impulse,
                                       float *impulseAppliedPtr) {
  hkSimdFloat32 prevImpulse;
  prevImpulse.load<1, HK_IO_NATIVE_ALIGNED>(impulseAppliedPtr);
  clipAndStoreImpulse<CLIP>(clipper, impulse, impulseAppliedPtr, prevImpulse);
}

// src: PC_PDB_2019 0x1416cd8f0 (inline name) and 0x1416ce6e0 (angular row)
// Q14: Pass both angular vectors by reference and broadcast each linear scale.
template <int ONE_BODY>
__forceinline void applyImpulseBroadscast(const hkSimdFloat32 &impulse, const hkVector4f &normal,
                                          const hkVector4f &angularA, const hkVector4f &angularB,
                                          VelocityAccumulator &accum) {
  hkVector4f impA;
  impA.setMul(impulse, accum.m_invMassA);
  hkVector4f impB;
  if (!ONE_BODY) {
    impB.setMul(impulse, accum.m_invMassB);
  }
  hkVector4f linA;
  linA.setBroadcast<3>(impA);
  accum.m_linVelA.addMul(normal, linA);
  if (!ONE_BODY) {
    hkVector4f linB;
    linB.setBroadcast<3>(impB);
    accum.m_linVelB.subMul(normal, linB);
  }
  // Q14: Bind the angular velocity of A by reference just before updating it.
  hkVector4f &angVelA = accum.m_angVelA;
  angVelA.addMul(impA, angularA);
  if (!ONE_BODY) {
    accum.m_angVelB.addMul(impB, angularB);
  }
  // Q14: Assign the sum directly to the accumulator.
  accum.m_iterSumImpulses = accum.m_iterSumImpulses + impulse;
}

template <int ONE_BODY, int EARLY_OUT, int CLIP, int CONVERGE>
__forceinline void solveNormal(const hknpStreamContactJacobian *header, const JacAngular *aj, int pi,
                               VelocityAccumulator &accum, ImpulseClipper &clipper, SolveStateHdr *state,
                               ConvergeState &converge, Stats &stats) {
  (void)stats;
  hkSimdFloat32 dv = calcNormalVelDiff<ONE_BODY>(header, aj, accum);
  // Q14: Resolve the impulse slot before updating convergence and testing for an early exit.
  float *applied = state->normalImpulse(pi);
  if (CONVERGE)
    converge.update(dv);
  hkSimdFloat32 prevImpulse;
  prevImpulse.load<1, HK_IO_NATIVE_ALIGNED>(applied);
  if (EARLY_OUT) {
    hkSimdFloat32 checkdv;
    checkdv.setMax(prevImpulse, dv);
    if (checkdv.isLessEqualZero())
      return;
  }
  // Q14: Reuse the loaded impulse during unclipped convergence. Use the general load path otherwise.
  // Q14: Both arms compute the same values and both run. The match needs the split; either arm alone breaks it.
  // Q14: Bind the angular row by reference after storing each impulse.
  if (CONVERGE && !CLIP) {
    hkSimdFloat32 impulse = dv * aj->getEffMass();
    clipAndStoreImpulse<false>(clipper, impulse, applied, prevImpulse);
    const JacAngular &row = *aj;
    applyImpulseBroadscast<ONE_BODY>(impulse, header->m_normal, row.m_angular[0], row.m_angular[1], accum);
  } else {
    hkSimdFloat32 impulse = dv * aj->getEffMass();
    clipAndStoreImpulse<CLIP>(clipper, impulse, applied);
    const JacAngular &row = *aj;
    applyImpulseBroadscast<ONE_BODY>(impulse, header->m_normal, row.m_angular[0], row.m_angular[1], accum);
  }
}

template <int ONE_BODY, int CONTIGUOUS, int EARLY_OUT, int CLIP, int CONVERGE>
__forceinline void solveNormals(hknpCsUint8Reader &reader, const hknpStreamContactJacobian *header,
                                VelocityAccumulator &accum, ImpulseClipper &clipper, SolveStateHdr *state,
                                ConvergeState &converge, Stats &stats) {
  (void)reader;
  const hknpStreamContactJacobian &contact = *header;
  const JacAngular *aj = reinterpret_cast<const JacAngular *>(&contact + 1);
  // Q14: Bind the header by reference. Advance the angular row and point index in the loop update.
  for (int pi = 0; pi < contact.m_numPoints; ++aj, ++pi) {
    solveNormal<ONE_BODY, EARLY_OUT, CLIP, CONVERGE>(&contact, aj, pi, accum, clipper, state, converge, stats);
  }
}

// src: PC_PDB_2019 0x1416cf310, 0x1416cefb0, 0x1416cfb80
template <int ONE_BODY>
__forceinline hkSimdFloat32 calcPairDependency(const hkVector4f &angA0, const hkVector4f &angA1,
                                               const hkVector4f &invMassA, const hkVector4f &angB0,
                                               const hkVector4f &angB1, const hkVector4f &invMassB) {
  hkVector4f va;
  va.setMul(angA0, angA1);
  va.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
  hkSimdFloat32 dep = va.dot<4>(invMassA);
  if (!ONE_BODY) {
    va.setMul(angB0, angB1);
    va.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    dep.add(va.dot<4>(invMassB));
  }
  return dep;
}

template <int ONE_BODY, int EARLY_OUT, int CLIP, int CONVERGE>
__forceinline void solvePairNormal(const hknpStreamContactJacobian *header, const JacAngular *aj0, int pi,
                                   VelocityAccumulator &accum, ImpulseClipper &clipper, SolveStateHdr *state,
                                   ConvergeState &converge, Stats &stats) {
  (void)stats;
  hkSimdFloat32 dv0 = calcNormalVelDiff<ONE_BODY>(header, &aj0[0], accum);
  if (CONVERGE) {
    converge.update(dv0);
  }
  hkSimdFloat32 dv1 = calcNormalVelDiff<ONE_BODY>(header, &aj0[1], accum);
  if (CONVERGE) {
    converge.update(dv1);
  }
  hkSimdFloat32 impulse0 = dv0 * aj0[0].getEffMass();
  clipAndStoreImpulse<CLIP>(clipper, impulse0, state->normalImpulse(pi));
  applyImpulseBroadscast<ONE_BODY>(impulse0, header->m_normal, aj0[0].m_angular[0], aj0[0].m_angular[1], accum);
  dv1.subMul(calcPairDependency<ONE_BODY>(aj0[0].m_angular[0], aj0[1].m_angular[0], accum.m_invMassA,
                                          aj0[0].m_angular[1], aj0[1].m_angular[1], accum.m_invMassB),
             impulse0);
  hkSimdFloat32 checkdv1;
  checkdv1.load<1, HK_IO_NATIVE_ALIGNED>(state->normalImpulse(pi + 1));
  checkdv1.setMax(checkdv1, dv1);
  if (checkdv1.isLessEqualZero()) {
    return;
  }
  hkSimdFloat32 impulse1 = dv1 * aj0[1].getEffMass();
  clipAndStoreImpulse<CLIP>(clipper, impulse1, state->normalImpulse(pi + 1));
  applyImpulseBroadscast<ONE_BODY>(impulse1, header->m_normal, aj0[1].m_angular[0], aj0[1].m_angular[1], accum);
}

template <int ONE_BODY, int EARLY_OUT, int CLIP, int CONVERGE>
__forceinline void solvePairNormals(hknpCsUint8Reader &reader, const hknpStreamContactJacobian *header,
                                    VelocityAccumulator &accum, ImpulseClipper &clipper, SolveStateHdr *state,
                                    ConvergeState &converge, Stats &stats) {
  (void)reader;
  const JacAngular *aj0 = (const JacAngular *)(header + 1);
  for (int pi = 0; pi < header->m_numPoints; pi += 2, aj0 += 2) {
    solvePairNormal<ONE_BODY, EARLY_OUT, CLIP, CONVERGE>(header, aj0, pi, accum, clipper, state, converge, stats);
  }
}

template <int CONTIGUOUS, int ONE_BODY, int USE_PAIR, int EARLY_OUT, int CLIP, int CONVERGE>
__forceinline void solveContactNormals(hknpCsUint8Reader &reader, const hknpStreamContactJacobian *header,
                                       VelocityAccumulator &accum, ImpulseClipper &clipper,
                                       SolveStateHdr *state, ConvergeState &converge, Stats &stats) {
  if (USE_PAIR) {
    solvePairNormals<ONE_BODY, EARLY_OUT, CLIP, CONVERGE>(reader, header, accum, clipper, state, converge, stats);
  } else {
    solveNormals<ONE_BODY, CONTIGUOUS, EARLY_OUT, CLIP, CONVERGE>(reader, header, accum, clipper, state, converge, stats);
  }
}

template <int CONTIGUOUS, int ONE_BODY, int USE_PAIR, int EARLY_OUT, int CLIP>
__forceinline void solveContactNormalsConverge(hknpCsUint8Reader &reader,
                                               const hknpStreamContactJacobian *header,
                                               VelocityAccumulator &accum, ImpulseClipper &clipper,
                                               SolveStateHdr *state, ConvergeState &converge, Stats &stats) {
  converge.reset();
  int z = 0;
  do {
    solveContactNormals<CONTIGUOUS, ONE_BODY, USE_PAIR, EARLY_OUT, CLIP, true>(reader, header, accum, clipper, state, converge,
                                                              stats);
    ++z;
  } while (z < 16 && converge.maxDv >= hkSimdFloat32::getConstant<HK_QUADREAL_1>());
}

template <int ONE_BODY>
__forceinline void applyImpulse(const hkSimdFloat32 &impulse, const hkVector4f &linear,
                                const hkVector4f *angular, PairVelocities &vel,
                                const hkVector4f &invMassA, const hkVector4f &invMassB) {
  // Q14: Use a PairVelocities reference and index the angular rows in both friction impulse helpers.
  hkVector4f linfA;
  linfA.setMul(linear, invMassA.getComponent<3>());
  hkVector4f linfB;
  if (!ONE_BODY) {
    linfB.setMul(linear, invMassB.getComponent<3>());
  }
  hkVector4f angfA;
  angfA.setMul(angular[0], invMassA);
  hkVector4f angfB;
  if (!ONE_BODY) {
    angfB.setMul(angular[1], invMassB);
  }
  vel.m_linVelA.addMul(linfA, impulse);
  if (!ONE_BODY) {
    vel.m_linVelB.subMul(linfB, impulse);
  }
  vel.m_angVelA.addMul(angfA, impulse);
  if (!ONE_BODY) {
    vel.m_angVelB.addMul(angfB, impulse);
  }
}

template <int ONE_BODY>
__forceinline void applyAngularImpulse(const hkSimdFloat32 &impulse, const hkVector4f *angular,
                                       PairVelocities &vel, const hkVector4f &invMassA,
                                       const hkVector4f &invMassB) {
  hkVector4f angfA;
  angfA.setMul(angular[0], invMassA);
  hkVector4f angfB;
  if (!ONE_BODY) {
    angfB.setMul(angular[1], invMassB);
  }
  vel.m_angVelA.addMul(angfA, impulse);
  if (!ONE_BODY) {
    vel.m_angVelB.addMul(angfB, impulse);
  }
}

// Q14: Return each friction projection difference directly.
template <int ONE_BODY>
__forceinline hkSimdFloat32 getLinProjVel(const hkp1Lin2AngJacobian &jac, const hkVector4f &velAminusB,
                                          const hkVector4f &angVelA, const hkVector4f &angVelB,
                                          const hkSimdFloat32 &rhs) {
  hkVector4f a;
  a.setMul(angVelA, jac.m_angular[0]);
  // Q14: Use addMul for the second angular term and the linear term in the friction projections.
  if (!ONE_BODY) {
    a.addMul(angVelB, jac.m_angular[1]);
  }
  a.addMul(velAminusB, jac.m_linear0);
  return rhs - a.horizontalAdd<3>();
}

template <int ONE_BODY>
__forceinline hkSimdFloat32 getAngProjVel(const hkp2AngJacobian &jac, const hkVector4f &angVelA,
                                          const hkVector4f &angVelB, const hkSimdFloat32 &rhs) {
  hkVector4f a;
  a.setMul(angVelA, jac.m_angular[0]);
  if (!ONE_BODY) {
    a.addMul(angVelB, jac.m_angular[1]);
  }
  return rhs - a.horizontalAdd<3>();
}

template <int ONE_BODY>
__forceinline void calc3dFrictionVelDiffs(const hknpSolverStep &step, const hknpStreamContactJacobian *jh,
                                          const Jac3dFriction *jf, VelocityAccumulator &accum,
                                          hkSimdFloat32 &dv0, hkSimdFloat32 &dv1, hkSimdFloat32 &dva) {
  // Q14: Form the two-body velocity difference with setSub.
  hkVector4f velAminusB;
  if (ONE_BODY) {
    velAminusB = accum.m_linVelA;
  } else {
    velAminusB.setSub(accum.m_linVelA, accum.m_linVelB);
  }
  // Q14: Bind both angular velocities before the surface-velocity test.
  const hkVector4f &angVelA = accum.m_angVelA;
  const hkVector4f &angVelB = accum.m_angVelB;
  if (jh->m_modTypes & MODIFIER_SURFACEVEL) {
    const hkVector4f &surface = getJacModSurfaceVel(getJacModHdr(jh))->m_deltaRhs;
    // Q14: Bind the surface vector before projecting its three components.
    // Q14: Initialize both tangent targets with the sum and product operators. Keep setAddMul for spin.
    const hkSimdFloat32 rhs0 =
        jf->m_jacDir0.getRhsSr() + surface.getComponent<0>() * step.m_intregratePositionFactor;
    dv0 = getLinProjVel<ONE_BODY>(jf->m_jacDir0, velAminusB, angVelA, angVelB, rhs0);
    const hkSimdFloat32 rhs1 =
        jf->m_jacDir1.getRhsSr() + surface.getComponent<1>() * step.m_intregratePositionFactor;
    dv1 = getLinProjVel<ONE_BODY>(jf->m_jacDir1, velAminusB, angVelA, angVelB, rhs1);
    hkSimdFloat32 rhsa;
    rhsa.setAddMul(jf->m_jacAng.getRhsSr(), surface.getComponent<2>(), step.m_intregratePositionFactor);
    dva = getAngProjVel<ONE_BODY>(jf->m_jacAng, angVelA, angVelB, rhsa);
  } else {
    dv0 = getLinProjVel<ONE_BODY>(jf->m_jacDir0, velAminusB, angVelA, angVelB, jf->m_jacDir0.getRhsSr());
    dv1 = getLinProjVel<ONE_BODY>(jf->m_jacDir1, velAminusB, angVelA, angVelB, jf->m_jacDir1.getRhsSr());
    dva = getAngProjVel<ONE_BODY>(jf->m_jacAng, angVelA, angVelB, jf->m_jacAng.getRhsSr());
  }
}

template <int ONE_BODY>
__forceinline void solve3dFrictionOrig(const hknpSolverStep &step, const hknpStreamContactJacobian *jh,
                                       const Jac3dFriction *jf, const hkSimdFloat32 &maxImpulse,
                                       VelocityAccumulator &accum, SolveStateHdr *state) {
  hkSimdFloat32 dv0, dv1, dva;
  calc3dFrictionVelDiffs<ONE_BODY>(step, jh, jf, accum, dv0, dv1, dva);

  // Q14: Read the angular mass directly from W as in 0x1416c9ab0.
  // Q14: Copy the projected angular velocity difference before scaling it in place with setMul.
  hkSimdFloat32 angularImp = dva;
  angularImp.setMul(jf->m_jacAng.m_angular[0].getComponent<3>(), angularImp);

  // Q14: Load the off-diagonal coefficient as a scalar.
  hkSimdFloat32 invJac01;
  invJac01.load<1>(&jf->m_invJac01);
  hkSimdFloat32 imp0 = jf->m_jacDir0.getUserValueSr() * dv0 + invJac01 * dv1;
  hkSimdFloat32 imp1 = jf->m_jacDir1.getUserValueSr() * dv1 + invJac01 * dv0;

  // Q14: Use setMul for the squared impulse limit.
  hkSimdFloat32 maxSquared;
  maxSquared.setMul(maxImpulse, maxImpulse);
  hkSimdFloat32 impSquared = imp0 * imp0 + imp1 * imp1 + angularImp * angularImp;

  if (impSquared.isGreater(maxSquared)) {
    if (maxSquared.isEqualZero()) {
      state->frictionFraction = 0.0f;
      return;
    }

    hkSimdFloat32 frictionRadius;
    // Q14: Read the radius through a reference for the limit and again for the final impulse.
    const float &radius = jf->m_contactRadius;
    frictionRadius.load<1>(&radius);
    hkSimdFloat32 angVel = dva * frictionRadius;
    // Q14: Halve the squared linear speed before squaring the angular speed.
    // Q14: Pass the half constant by value to getConstant.
    hkSimdFloat32 linVelSqr = dv0 * dv0 + dv1 * dv1;
    linVelSqr.mul(hkSimdFloat32::getConstant(HK_QUADREAL_INV_2));
    hkSimdFloat32 angVelSqr = angVel * angVel;

    hkSimdFloat32 relLinFrictionImportance;
    relLinFrictionImportance.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(linVelSqr, angVelSqr);
    relLinFrictionImportance.setMin(relLinFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    // Q14: Read both lower bounds with the template overload.
    relLinFrictionImportance.setMax(relLinFrictionImportance,
                                    hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());

    // Q14: As in solve3dFrictionOrig<1> (0x1416c9ab0), form the linear term again at normalization.
    const hkSimdFloat32 sumSqrLinFrictionImpulses = imp0 * imp0 + imp1 * imp1;
    // Q14: Reuse the inverse length as the linear friction multiplier.
    hkSimdFloat32 linFrictionMultiplier = sumSqrLinFrictionImpulses.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_IGNORE>();

    hkSimdFloat32 relAngFrictionImportance =
        hkSimdFloat32::getConstant<HK_QUADREAL_1>() - relLinFrictionImportance;
    relAngFrictionImportance.setMax(relAngFrictionImportance,
                                    hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());

    hkSimdFloat32 maxAngFriction;
    maxAngFriction.setMul(relAngFrictionImportance, maxImpulse);

    linFrictionMultiplier.mul(relLinFrictionImportance * maxImpulse);
    linFrictionMultiplier.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), linFrictionMultiplier);

    hkSimdFloat32 angFrictionImpulse;
    angFrictionImpulse.setAbs(angularImp);
    hkSimdFloat32 angFrictionMultiplier;
    angFrictionMultiplier.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(maxAngFriction, angFrictionImpulse);
    angFrictionMultiplier.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), angFrictionMultiplier);

    imp0 = imp0 * linFrictionMultiplier;
    imp1 = imp1 * linFrictionMultiplier;
    angularImp = angularImp * angFrictionMultiplier;

    if (step.isLastIteration()) {
      hkSimdFloat32 minMultiplier;
      minMultiplier.setMin(linFrictionMultiplier, angFrictionMultiplier);
      minMultiplier.mul(hkSimdFloat32::getConstant<HK_QUADREAL_15>());
      hkSimdFloat32 maxMultiplier;
      maxMultiplier.setMax(linFrictionMultiplier, angFrictionMultiplier);
      hkSimdFloat32 multiplier;
      multiplier.setMin(minMultiplier, maxMultiplier);
      multiplier.store<1>(&state->frictionFraction);
    }
  } else {
    state->frictionFraction = 1.0f;
  }

  hkSimdFloat32 contactRadius;
  const float &radius = jf->m_contactRadius;
  contactRadius.load<1>(&radius);
  applyImpulse<ONE_BODY>(imp0, jf->m_jacDir0.m_linear0, jf->m_jacDir0.m_angular, accum, accum.m_invMassA,
                         accum.m_invMassB);
  applyImpulse<ONE_BODY>(imp1, jf->m_jacDir1.m_linear0, jf->m_jacDir1.m_angular, accum, accum.m_invMassA,
                         accum.m_invMassB);
  angularImp.mul(contactRadius);
  applyAngularImpulse<ONE_BODY>(angularImp, jf->m_jacAng.m_angular, accum, accum.m_invMassA,
                                accum.m_invMassB);
}

template <int ONE_BODY>
__forceinline void solve3dFriction(const hknpSolverStep &step, const hknpStreamContactJacobian *jh,
                                   const Jac3dFriction *jf, VelocityAccumulator &accum,
                                   SolveStateHdr *state) {
  hkSimdFloat32 maxImpulse;
  if (jh->m_frictionType == JH_FRICTION_3D_ITER) {
    // Q14: Broadcast the iterative coefficient with setFromFloat.
    hkSimdFloat32 iterFrict;
    iterFrict.setFromFloat(jf->m_iterativeFriction);
    maxImpulse.setMul(iterFrict, accum.m_iterSumImpulses);
  } else {
    maxImpulse.load<1>(&jf->m_maxImpulse);
  }
  solve3dFrictionOrig<ONE_BODY>(step, jh, jf, maxImpulse, accum, state);
}

template <int CONTIGUOUS, int ONE_BODY, int USE_PAIR, int EARLY_OUT, int CLIP>
__forceinline void solveContact(const hknpSolverStep &step, hknpCsUint8Reader &reader,
                                const hknpStreamContactJacobian *header, hknpSolverVelocity **const sv,
                                ImpulseClipper &clipper, SolveStateHdr *state, Stats &stats) {
  clipper.init<CLIP>(header);
  VelocityAccumulator accum;
  accum.read<ONE_BODY>(header, sv);
  modify(header, &accum);
  ConvergeState converge;
  solveContactNormals<CONTIGUOUS, ONE_BODY, USE_PAIR, EARLY_OUT, CLIP, false>(
      reader, header, accum, clipper, state, converge, stats);
  if (header->m_frictionType != JH_NO_FRICTION) {
    const Jac3dFriction *friction = byteOffset<const Jac3dFriction>(header, sizeoOfUpToFriction(header));
    solve3dFriction<ONE_BODY>(step, header, friction, accum, state);
  }
  if (header->m_flags & JH_CONVERGE) {
    solveContactNormalsConverge<CONTIGUOUS, ONE_BODY, USE_PAIR, EARLY_OUT, CLIP>(
        reader, header, accum, clipper, state, converge, stats);
  }
  accum.write<ONE_BODY>();
  // Q14: Advance the reader inside each specialization so a trap skips advancement.
  reader.advanceAndAccessNext<hknpStreamContactJacobian>(
      sizeOf(header->m_numPoints, header->m_frictionType, header->m_modTypes));
}

static __forceinline void skipContact(hknpCsUint8Reader &reader, const hknpStreamContactJacobian *jac,
                                      Stats &) {
  const bool contiguous = !(jac->m_type & 2);
  hknpStreamContactJacobian local;
  if (!contiguous) {
    local = *jac;
    reader.advanceAndAccessNext<hknpStreamContactJacobian>(sizeof(local));
  }
  const hknpStreamContactJacobian *header = contiguous ? jac : &local;
  for (int i = 0; i < jac->m_numPoints; ++i)
    if (!contiguous)
      reader.advanceAndAccessNext<hknpStreamContactJacobian>(sizeof(JacAngular));
  if (header->m_frictionType && !contiguous)
    reader.advanceAndAccessNext<hknpStreamContactJacobian>(sizeof(Jac3dFriction));
  if (!contiguous) {
    // Q14: Read the modifier byte directly from the header for the fragment test and size.
    if (header->m_modTypes)
      reader.advanceAndAccessNext<hknpStreamContactJacobian>(sizeoOfJacModData(header->m_modTypes));
  } else {
    reader.advanceAndAccessNext<hknpStreamContactJacobian>(
        sizeOf(header->m_numPoints, header->m_frictionType, header->m_modTypes));
  }
}

// Q14: Index both callback loops directly and test the enabling bits with get() and the body mask.
static __forceinline void firePostSolveModifiers(const hknpSimulationThreadContext &tc,
                                                 const hknpStreamContactJacobian *jh,
                                                 const hknpStreamContactJacobian *jhInMainMemory,
                                                 const ImpulseClipper &clipper, const SolveStateHdr *state) {
  if (jh->m_modTypes < MODIFIER_FUNC_BEGIN)
    return;
  const hknpStreamContactSolverTypes::JacModHdr *jmh = getJacModHdr(jh);
  hknpModifier::ContactSolverCallbackInput callbackInput;
  callbackInput.m_contactJacobian = jh;
  callbackInput.m_contactJacobianInMainMemory = jhInMainMemory;
  callbackInput.m_collisionCache = jh->m_manifoldCache;
  callbackInput.m_manifoldIndex = 0;
  // Q14: Read the clipping flag directly for the input and the callback tests.
  callbackInput.m_wasImpulseClipped = clipper.wasClipped;
  if ((jh->m_modTypes & MODIFIER_FUNC_CLIPPED) && clipper.wasClipped &&
      tc.m_modifierManager->isFunctionRegistered(hknpModifierManager::FUNCTION_POST_CONTACT_IMPULSE_CLIPPED,
                                                 jmh->m_bodyFlags)) {
    const hknpModifierManager::ModifierEntries &entries =
        tc.m_modifierManager
            ->m_modifiersPerFunction[hknpModifierManager::FUNCTION_POST_CONTACT_IMPULSE_CLIPPED];
    int i = 0;
    do {
      if (entries.m_entries[i].m_enablingFlags.get() & jmh->m_bodyFlags) {
        entries.m_entries[i].m_modifier->postContactImpulseClipped(tc, callbackInput, clipper.sumUnclipped,
                                                                   clipper.sumClipped);
      }
    } while (++i < entries.m_numModifiers);
  }
  if ((jh->m_modTypes & MODIFIER_FUNC_TOI) && jh->m_manifoldType == 2 && clipper.wasClipped) {
    hknpMotionWeldTOICommand event(jh->m_bodyA, jh->m_bodyB);
    event.m_contactJacobian = callbackInput.m_contactJacobian;
    event.m_manifoldIndex = hkUint8(callbackInput.m_manifoldIndex);
    event.m_contactSolverType = 0;
    tc.execCommand(event);
  }
  if ((jh->m_modTypes & MODIFIER_FUNC_POSTSOLVE) && tc.m_modifierManager->isFunctionRegistered(
                                  hknpModifierManager::FUNCTION_POST_CONTACT_SOLVE, jmh->m_bodyFlags)) {
    hkVector4f contactImpulses;
    // Q14: Clear the callback vector before the point count switch.
    contactImpulses.setZero();
    // Q14: Name the first impulse through the const accessor and the point count before the load switch.
    const float *impulses = state->normalImpulse(0);
    const int numPoints = jh->m_numPoints;
    switch (numPoints) {
    case 0:
      break;
    case 1:
      contactImpulses.load<1, HK_IO_NATIVE_ALIGNED>(impulses);
      break;
    case 2:
      contactImpulses.load<2, HK_IO_NATIVE_ALIGNED>(impulses);
      break;
    case 3:
      contactImpulses.load<3, HK_IO_NATIVE_ALIGNED>(impulses);
      break;
    default:
      contactImpulses.load<4, HK_IO_NATIVE_ALIGNED>(impulses);
      break;
    }
    const hknpModifierManager::ModifierEntries &entries =
        tc.m_modifierManager->m_modifiersPerFunction[hknpModifierManager::FUNCTION_POST_CONTACT_SOLVE];
    int i = 0;
    do {
      if (entries.m_entries[i].m_enablingFlags.get() & jmh->m_bodyFlags) {
        entries.m_entries[i].m_modifier->postContactSolve(tc, callbackInput, contactImpulses,
                                                          state->frictionFraction);
      }
    } while (++i < entries.m_numModifiers);
  }
}

// Q14: Keep both stream setups and the contact loop together in the inline range helper.
// src: PC_PDB_2019 0x1416d90f0
static __forceinline void solveJacRanges(const hknpSimulationThreadContext &tc, const hknpSolverStepInfo &stepInfo,
                    const hknpSolverStep &solverStep, const hknpCsContactJacRange *jacRange,
                    hknpSolverVelocity *solverVelA, hknpSolverVelocity *solverVelB,
                    const hknpIdxRange &motionEntryA, const hknpIdxRange &motionEntryB) {
  hknpCsUint8Reader reader;
  reader.setToRange(jacRange);
  hknpSolverVelocity *sv[2] = {solverVelA, solverVelB};
  hkBlockStream<unsigned char>::Modifier stateModifier;
  // Q14: Bind the temporary range by reference before setting up the modifier.
  const hkBlockStreamBase::Range &temps = jacRange->m_tempsRange;
  stateModifier.setToRange(&temps);
  // src: PC_PDB_2019 0x1416d6580 takes an unused Stats reference in this build.
  Stats stats;
  // Only cases 0 and 1 initialize the clipping totals and flag.
  ImpulseClipper clipper;
  const hknpStreamContactJacobian *jac = static_cast<const hknpStreamContactJacobian *>(reader.access());
  SolveStateHdr *state = static_cast<SolveStateHdr *>(stateModifier.access());
  do {
    hknpManifoldCollisionCache *cache = jac->m_manifoldCache;
    // Q14: Name the point count and the number of words left in the block.
    const int numPoints = jac->m_numPoints;
    const int bytesLeft = stateModifier.getBlockBytesLeft();
    // Q14: Name the record size in bytes for the boundary test and in words for the final advance.
    const int stateBytes = SolveStateHdr::sizeOfSolveState(numPoints);
    if (bytesLeft < stateBytes) {
      const int wordsLeft = bytesLeft / 4;
      state = static_cast<SolveStateHdr *>(stateModifier.batchAdvanceAndAccessNext(wordsLeft, 4));
    }
    if (solverStep.m_flags.val() & 1)
      state->init(jac->m_numPoints);
    // Q14: Name the manifold type and the full solve condition, then switch on the type byte.
    const unsigned char manifoldType = jac->m_manifoldType;
    const bool solve = manifoldType != 3 && (manifoldType == 0 || solverStep.isLastIteration());
    if (solve) {
      switch (jac->m_type) {
      case 0:
        solveContact<1, 0, 0, 1, 1>(solverStep, reader, jac, sv, clipper, state, stats);
        break;
      case 1:
        solveContact<1, 1, 0, 1, 1>(solverStep, reader, jac, sv, clipper, state, stats);
        break;
      // Q14: Give each unsupported type its own breakpoint arm in numeric order.
      case 2:
        __debugbreak();
        break;
      case 3:
        __debugbreak();
        break;
      case 4:
        __debugbreak();
        break;
      case 5:
        __debugbreak();
        break;
      case 6:
        __debugbreak();
        break;
      case 7:
        __debugbreak();
        break;
      case 8:
        solveContact<1, 0, 0, 1, 0>(solverStep, reader, jac, sv, clipper, state, stats);
        break;
      case 9:
        solveContact<1, 1, 0, 1, 0>(solverStep, reader, jac, sv, clipper, state, stats);
        break;
      case 10:
        __debugbreak();
        break;
      case 11:
        __debugbreak();
        break;
      case 12:
        __debugbreak();
        break;
      case 13:
        __debugbreak();
        break;
      default:
        __debugbreak();
        break;
      }
    } else {
      skipContact(reader, jac, stats);
    }
    if ((solverStep.m_flags.val() & 2) && jac->m_manifoldType != 3) {
      firePostSolveModifiers(tc, jac, jac, clipper, state);
      if (cache)
        state->write<1>(cache, jac->m_numPoints);
    }
    const int stateWords = SolveStateHdr::sizeOfSolveState(jac->m_numPoints) / 4;
    state = static_cast<SolveStateHdr *>(stateModifier.batchAdvanceAndAccessNext(stateWords, 4));
    jac = static_cast<const hknpStreamContactJacobian *>(reader.access());
  } while (jac);
}
} // namespace StreamContactSolver

extern "C" void hknpCheckKeycode();
extern "C" void hknpProcessFlyingColors(hkBool *success);
extern hkBool HK_flyingcolors_newphysics;

class hknpConstraintSolver : public hkReferencedObject {
public:
    virtual const hknpCsJacRange *solveJacobians(const hknpSimulationThreadContext &tc,
                                                 const hknpSolverStepInfo &stepInfo, const hknpSolverStep &solverStep,
                                                 const hknpCsJacRange *jacRange, hknpSolverVelocity *__restrict solverVelA,
                                                 hknpSolverVelocity *__restrict solverVelB,
                                                 const hknpIdxRange &motionEntryA, const hknpIdxRange &motionEntryB);
};

class hknpContactConstraintSolver : public hknpConstraintSolver {};
class hknpStreamContactSolverBase : public hknpContactConstraintSolver, public hknpStreamContactSolverTypes {};
class hknpStreamContactSolver : public hknpStreamContactSolverBase {
public:
    virtual const hknpCsJacRange *solveJacobians(const hknpSimulationThreadContext &tc,
                                                 const hknpSolverStepInfo &stepInfo, const hknpSolverStep &solverStep,
                                                 const hknpCsJacRange *jacRange, hknpSolverVelocity *__restrict solverVelA,
                                                 hknpSolverVelocity *__restrict solverVelB,
                                                 const hknpIdxRange &motionEntryA, const hknpIdxRange &motionEntryB);
};

// src: PC_PDB_2019 0x1416b93c0
const hknpCsJacRange *hknpStreamContactSolver::solveJacobians(const hknpSimulationThreadContext &tc,
                                                              const hknpSolverStepInfo &stepInfo,
                                                              const hknpSolverStep &solverStep,
                                                              const hknpCsJacRange *jacRange,
                                                              hknpSolverVelocity *__restrict solverVelA,
                                                              hknpSolverVelocity *__restrict solverVelB,
                                                              const hknpIdxRange &motionEntryA,
                                                              const hknpIdxRange &motionEntryB) {
    using namespace StreamContactSolver;
    if (!HK_flyingcolors_newphysics) {
        hknpCheckKeycode();
        hknpProcessFlyingColors(&HK_flyingcolors_newphysics);
        if (!HK_flyingcolors_newphysics) {
            return 0;
        }
    }

    const hknpCsJacRange *firstRange = jacRange;
    while (jacRange && jacRange->m_solverId == firstRange->m_solverId) {
        solveJacRanges(tc, stepInfo, solverStep, static_cast<const hknpCsContactJacRange *>(jacRange),
                       solverVelA, solverVelB, motionEntryA, motionEntryB);
        jacRange = static_cast<const hknpCsJacRange *>(jacRange->m_next);
    }
    return jacRange;
}
}   // namespace f4m_1416b93c0
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

// @f4 0x1416bf390
// StreamContactSolver::buildContact<1,1,1>   hknpstreamcontactsolver.cpp:1916
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
#pragma push_macro("hkPackedUnitVector_m_offset")
namespace f4m_1416bf3a0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS
#define hkPackedUnitVector_m_offset hkPackedUnitVector_m_offset_f

struct hknpManifoldCollisionCache;
struct hkcdManifold4 {
    int m_numPoints;
    hkReal m_minimumDistance;
    hkVector4f m_normal, m_weldNormal;
    hkReal m_distances[4];
    hkVector4f m_positions[4];
    __forceinline hkSimdFloat32 getDistance(int i) const {
        hkSimdFloat32 d;
        d.load<1>(&m_distances[i]);
        return d;
    }
};
struct hknpManifoldBase : hkcdManifold4 {};
template <int PadSize> struct hknpPaddedManifold : hknpManifoldBase {
    hkVector4f m_gskPosition;
    hkUint8 m_manifoldType, m_useIncreasedIterations, m_isNewSurface, m_isNewManifold;
    int m_numVerticesOfQuad;
    const class hknpMaterial* m_materialB;
    hkUint32 m_shapeKeyA, m_shapeKeyB;
    hknpManifoldCollisionCache *m_collisionCache, *m_collisionCacheInMainMemory;
    hkVector4f m_comAOffset, m_comBOffset;
    hkVector4f m_invInertiaAndMassFactorA, m_invInertiaAndMassFactorB;
};
struct hknpManifold : hknpPaddedManifold<0> {};
struct hknpBodyId : hkHandle<unsigned int, 2147483647, struct hknpBodyIdBaseDiscriminant> {};
struct hknpCollisionFlags : hkFlags<void, int> {};
class hknpBody {
public:
    hkTransformf m_transform;
    hknpCollisionFlags m_flags;
    hkUint32 m_collisionFilterInfo;
    const class hknpShape* m_shape;
    hkUint8 reserved50[16];
    hknpBodyId m_id;
    hkUint8 reserved64[44];
};
class hknpMotion {
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkHandle<unsigned int, 2147483647, struct hknpSolverIdDiscriminant> m_solverId;
    hkUint8 reserved30[16];
    hkVector4f m_linearVelocity, m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity, m_previousStepAngularVelocity;
    __forceinline bool isStatic() const { return m_solverId.value() == 0; }
};
struct hknpCdBodyBase {
    const hknpBody* m_body;
    const class hknpBodyQuality* m_quality;
    const hknpMotion* m_motion;
    const hknpShape* m_rootShape;
    const hknpMaterial* m_material;
    unsigned int m_shapeKey;
};
struct hknpStreamContactJacobian {
    hkUint8 m_type, m_flags, m_numPoints, m_frictionType;
    hkUint8 m_modTypes, m_manifoldType, m_clipImpulseFraction;
    hkUint8 m_padding0;
    hknpBodyId m_bodyA, m_bodyB;
    hkUint32 m_solverVelIdA, m_solverVelIdB;
    hkReal m_clipMaxImpulse;
    hkUint32 m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    hkUint16 m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};
class hknpSimulationThreadContext;
class hknpModifierSharedData;
class hknpCdBody;
struct hknpCollisionCacheDestructReason { enum Enum {}; };
class hknpModifier {
public:
    struct ManifoldCreatedCallbackInput;
    enum FunctionType { FUNCTION_POST_CONTACT_JACOBIAN_SETUP = 2, FUNCTION_MAX = 10 };
    virtual ~hknpModifier();
    virtual int getEnabledFunctions() = 0;
    virtual void manifoldCreatedCallback(const hknpSimulationThreadContext&, const hknpModifierSharedData&, const hknpCdBody&, const hknpCdBody&, ManifoldCreatedCallbackInput*);
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext&, const hknpModifierSharedData&, const hknpCdBody&, const hknpCdBody&, hknpManifold*);
    virtual void manifoldDestroyedCallback(const hknpSimulationThreadContext&, const hknpModifierSharedData&, const hknpCdBodyBase&, const hknpCdBodyBase&, hknpManifoldCollisionCache*, hknpCollisionCacheDestructReason::Enum);
    virtual void postContactJacobianSetup(const hknpSimulationThreadContext&, const hknpSolverInfo&, const hknpCdBodyBase&, const hknpCdBodyBase&, const hknpManifoldCollisionCache*, const hknpManifold*, hknpStreamContactJacobian*, int);
};
class hknpModifierManager {
public:
    struct ModifierEntry {
        hknpCollisionFlags m_enablingFlags;
        hknpModifier* m_modifier;
    };
    struct ModifierEntries {
        int m_allEnablingFlags, m_numModifiers;
        ModifierEntry m_entries[8];
    };
    ModifierEntries m_modifiersPerFunction[hknpModifier::FUNCTION_MAX];
    hkUint8 reserved550[0xc8];
};
class hknpSimulationThreadContext {
public:
    hkUint8 reserved00[0x30];
    hkPadSpu<hknpModifierManager*> m_modifierManager;
    hkUint8 reserved38[0x3a8];
};
class hkBlockStreamBase {
public:
    class Writer {
    public:
        hkBlockStreamBase* m_blockStream;
        class Block* m_currentBlock;
        int m_currentByteLocation, m_currentBlockNumElems;
        hkUint8 reserved18[16];
        __forceinline void advance(int size) { m_currentByteLocation += size; ++m_currentBlockNumElems; }
    };
};
template <typename T> class hkBlockStream {
public:
    class Writer : public hkBlockStreamBase::Writer {};
};
class hknpCsContactJacWriter : public hkBlockStream<hkUint8>::Writer {
public:
    struct SolveStateInfo {
        int totalBytes, maxNumPoints;
        __forceinline void add(int sizeBytes, int numPoints) {
            totalBytes += sizeBytes;
            maxNumPoints = hkMath::max2(maxNumPoints, numPoints);
        }
    } m_solveStateInfo;
};

namespace hknpStreamContactSolverTypes {
struct BuildConfig {
    hkVector4f m_comA, m_comB;
    hkRotationf m_orientA, m_orientB;
    hkSimdFloat32 m_linearRecoveryVel, m_exponentialRecoveryVel;
    hkHalf m_maxImpulse;
    unsigned char m_clipImpulseFraction;
    hkHalf m_friction, m_staticFrictionExtra, m_frictionRhsMultiplier;
    hknpCollisionFlags m_bodyFlags;
    unsigned short m_qualityFlags;
    const hknpModifierManager* m_modManager;
    const hknpSimulationThreadContext* m_tc;
};
struct BuildState {
    struct MergeFriction {
        bool m_enable;
        int m_numSamples;
        float m_sumImpulses;
        hkVector4f m_applNormal, m_applPoint, m_M2;
    } m_mergeFrict;
};
struct ConstraintState {
    hkVector4f m_invInertiaA, m_invInertiaB;
    hkVector4f* m_integratedFrictionRhs;
    hkReal *m_distanceOffsets, *m_prevFrameRhss, *m_appliedImpulses;
};
struct JacModHdr { unsigned int m_bodyFlags; hkUint8 m_modTypes, m_pad1[11]; };
struct JacModSurfaceVel { hkVector4f m_deltaRhs; };
struct JacModInertiaFactor { hkHalf m_invInertiaFactorA[4], m_invInertiaFactorB[4]; };
struct JacModMfoldData { unsigned int m_shapeKeyA, m_shapeKeyB, m_pad[2]; };
}

class hkp1Lin2AngJacobian {
public:
    hkVector4f m_linear0, m_angular[2];
    __forceinline void setEffMass(hkSimdFloat32Parameter mass) { m_angular[0].setComponent<3>(mass); }
    __forceinline hkSimdFloat32 getEffMassSr() const { return m_angular[0].getComponent<3>(); }
    __forceinline void setRHS(hkSimdFloat32Parameter rhs) { m_linear0.setComponent<3>(rhs); }
    __forceinline void setUserValue(hkSimdFloat32Parameter v) { m_angular[1].setComponent<3>(v); }
};
class hkp2AngJacobian {
public:
    hkVector4f m_angular[2];
    __forceinline void setEffMass(hkSimdFloat32Parameter mass) { m_angular[0].setComponent<3>(mass); }
    __forceinline void setAngularRhs(hkSimdFloat32Parameter rhs) { m_angular[1].setComponent<3>(rhs); }
};

namespace StreamContactSolver {
using namespace hknpStreamContactSolverTypes;
enum JacHeaderType {
    JH_SHIFT_DYNAMIC_STATIC = 0,
    JH_SHIFT_NOT_CONTIG = 1,
    JH_SHIFT_PAIR = 2,
    JH_SHIFT_PURE = 3,
    JH_SHIFT_NOT_BRANCHING = 4,
    JH_DYNAMIC_STATIC = 1,
    JH_NOT_CONTIG = 2,
    JH_PAIR = 4,
    JH_PURE = 8,
    JH_NOT_BRANCHING = 16
};
enum JacHeaderFlags {
    JH_NO_FLAGS = 0,
    JH_IS_LINK_FLIPPED = 1,
    JH_CONVERGE = 2,
    JH_ENABLE_STICKY = 4,
    JH_SURFACE_VELOCITY_DIRTY = 8
};
enum ModifierType { MODIFIER_MASSCHANGER = 1, MODIFIER_SURFACEVEL = 2, MODIFIER_MFOLD_DATA = 0x1c };

struct WriterHelperContig {
    template <typename T>
    __forceinline static T* reserve(void* address, int /*sizeBytes*/) {
        return static_cast<T*>(address);
    }
    template <typename T>
    __forceinline static void advance(void*& address, int sizeBytes) {
        address = hkAddByteOffset(address, sizeBytes);
    }
    template <typename T>
    __forceinline static T* reserveBatch(void* address, int /*num*/) {
        return static_cast<T*>(address);
    }
    template <typename T>
    __forceinline static void advanceBatch(void*& address, int num) {
        address = hkAddByteOffset(address, num * (int)sizeof(T));
    }
    __forceinline static void end(hknpCsContactJacWriter* writer, int fullSize) {
        writer->advance(fullSize);
    }
};

template <int Type> struct WriterHelper;
template <> struct WriterHelper<1> {
    hknpCsContactJacWriter* m_writer;
    void* m_address;
    int m_fullSize;
    template <typename T>
    __forceinline T* reserve(int sizeBytes = sizeof(T)) {
        return WriterHelperContig::reserve<T>(m_address, sizeBytes);
    }
    template <typename T>
    __forceinline void advance(int sizeBytes = sizeof(T)) {
        WriterHelperContig::advance<T>(m_address, sizeBytes);
    }
    template <typename T>
    __forceinline T* reserveBatch(int num) {
        return WriterHelperContig::reserveBatch<T>(m_address, num);
    }
    template <typename T>
    __forceinline void advanceBatch(int num) {
        WriterHelperContig::advanceBatch<T>(m_address, num);
    }
    __forceinline bool isContig() const { return true; }
    __forceinline void end() { WriterHelperContig::end(m_writer, m_fullSize); }
};

struct JacAngular {
    hkVector4f m_angular[2];
    __forceinline void setEffMass(hkSimdFloat32Parameter mass) { m_angular[0].setW(mass); }
    __forceinline void setRhs(hkSimdFloat32Parameter rhs) { m_angular[1].setW(rhs); }
};
struct Jac3dFriction {
    hkp1Lin2AngJacobian m_jacDir0, m_jacDir1;
    hkp2AngJacobian m_jacAng;
    hkReal m_invJac01, m_maxImpulse, m_contactRadius, m_iterativeFriction;
};

template <int I> __forceinline hkSimdFloat32 el(hkVector4fParameter v) { return v.getComponent<I>(); }
__forceinline hkSimdFloat32 el0(hkVector4fParameter v) { return el<0>(v); }
__forceinline hkSimdFloat32 el1(hkVector4fParameter v) { return el<1>(v); }
__forceinline hkSimdFloat32 el2(hkVector4fParameter v) { return el<2>(v); }
__forceinline hkSimdFloat32 el3(hkVector4fParameter v) { return el<3>(v); }
__forceinline bool decidePathPure(const hkHalf& clipImpulseMax, const hknpManifoldCollisionCache* cache) {
    return (cache != 0) && clipImpulseMax.isMax();
}

__forceinline hkSimdFloat32 reciprocal(hkSimdFloat32Parameter value) {
    hkSimdFloat32 result;
    result.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(value);
    return result;
}

template <int StaticB, int AngularOnly>
__forceinline void calcEffMass(
    hkVector4fParameter invInertiaA, hkVector4fParameter axisAL,
    hkVector4fParameter invInertiaB, hkVector4fParameter axisBL,
    hkSimdFloat32Parameter effmFactor, hkSimdFloat32* effm)
{
    hkVector4f invEffm;
    invEffm.setMul(axisAL, axisAL);
    invEffm.zeroComponent<3>();
    invEffm.mul(invInertiaA);
    if (!StaticB) {
        hkVector4f invEffmB;
        invEffmB.setMul(axisBL, axisBL);
        invEffmB.zeroComponent<3>();
        invEffmB.mul(invInertiaB);
        invEffm.add(invEffmB);
        if (!AngularOnly) {
            hkVector4f sumMass;
            sumMass.setAdd(invInertiaA, invInertiaB);
            invEffm.setW(sumMass);
        }
    } else {
        if (!AngularOnly) {
            invEffm.setW(invInertiaA);
        }
    }
    if (AngularOnly) {
        effm->setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, invEffm.horizontalAdd<3>());
    } else {
        effm->setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, invEffm.horizontalAdd<4>());
    }
}

template <int StaticB>
__forceinline void calcLinearJac(
    hkVector4fParameter comA, const hkRotationf& orientA, hkVector4fParameter invInertiaA,
    hkVector4fParameter comB, const hkRotationf& orientB, hkVector4fParameter invInertiaB,
    hkVector4fParameter position, hkVector4fParameter direction,
    hkSimdFloat32Parameter effmFactor,
    hkVector4f* __restrict jacAngA, hkVector4f* __restrict jacAngB,
    hkSimdFloat32& jacEffm)
{
    hkVector4f armA, crossA, axisAL;
    armA.setSub(position, comA);
    crossA.setCross(armA, direction);
    axisAL._setRotatedInverseDir(orientA, crossA);
    *jacAngA = axisAL;
    if (!StaticB) {
        hkVector4f armB, crossB, axisBL;
        armB.setSub(position, comB);
        crossB.setCross(direction, armB);
        axisBL._setRotatedInverseDir(orientB, crossB);
        *jacAngB = axisBL;
        calcEffMass<0, 0>(invInertiaA, axisAL, invInertiaB, axisBL, effmFactor, &jacEffm);
    } else {
        jacAngB->setZero();
        hkVector4f dummy;
        calcEffMass<1, 0>(invInertiaA, axisAL, invInertiaB, dummy, effmFactor, &jacEffm);
    }
}

template <int StaticB, typename JacType>
__forceinline void buildPairEffMass(
    hkVector4fParameter invInertiaA, hkVector4fParameter invInertiaB,
    hkSimdFloat32Parameter effmFactor,
    JacType* __restrict ja0, JacType* __restrict ja1)
{
    hkVector4f invEffm0A, invEffm1A;
    invEffm0A.setMul(ja0->m_angular[0], ja0->m_angular[0]);
    invEffm1A.setMul(ja1->m_angular[0], ja1->m_angular[0]);
    invEffm0A.zeroComponent<3>();
    invEffm1A.zeroComponent<3>();
    invEffm0A.mul(invInertiaA);
    invEffm1A.mul(invInertiaA);
    if (!StaticB) {
        hkVector4f invEffm0B, invEffm1B;
        invEffm0B.setMul(ja0->m_angular[1], ja0->m_angular[1]);
        invEffm1B.setMul(ja1->m_angular[1], ja1->m_angular[1]);
        invEffm0B.zeroComponent<3>();
        invEffm1B.zeroComponent<3>();
        invEffm0B.mul(invInertiaB);
        invEffm1B.mul(invInertiaB);
        invEffm0A.add(invEffm0B);
        invEffm1A.add(invEffm1B);
        hkVector4f sumMass;
        sumMass.setAdd(invInertiaA, invInertiaB);
        invEffm0A.setW(sumMass);
        invEffm1A.setW(sumMass);
    } else {
        invEffm0A.setW(invInertiaA);
        invEffm1A.setW(invInertiaA);
    }
    hkSimdFloat32 effm0, effm1;
    effm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, invEffm0A.horizontalAdd<4>());
    effm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, invEffm1A.horizontalAdd<4>());
    ja0->setEffMass(effm0);
    ja1->setEffMass(effm1);
}

template <int StaticB, typename JacType>
__forceinline void buildPairLinearJac_fromAxes(
    const hkRotationf& orientA, hkVector4fParameter invInertiaA,
    const hkRotationf& orientB, hkVector4fParameter invInertiaB,
    hkSimdFloat32Parameter effmFactor,
    hkVector4fParameter angAxisA0, hkVector4fParameter angAxisB0,
    hkVector4fParameter angAxisA1, hkVector4fParameter angAxisB1,
    JacType* __restrict ja0, JacType* __restrict ja1)
{
    ja0->m_angular[0]._setRotatedInverseDir(orientA, angAxisA0);
    ja1->m_angular[0]._setRotatedInverseDir(orientA, angAxisA1);
    if (!StaticB) {
        ja0->m_angular[1]._setRotatedInverseDir(orientB, angAxisB0);
        ja1->m_angular[1]._setRotatedInverseDir(orientB, angAxisB1);
    } else {
        ja0->m_angular[1].setZero();
        ja1->m_angular[1].setZero();
    }
    buildPairEffMass<StaticB>(invInertiaA, invInertiaB, effmFactor, ja0, ja1);
}

template <int StaticB, typename JacType>
__forceinline void buildPairLinearJac_sameDir(
    hkVector4fParameter comA, const hkRotationf& orientA, hkVector4fParameter invInertiaA,
    hkVector4fParameter comB, const hkRotationf& orientB, hkVector4fParameter invInertiaB,
    hkVector4fParameter position0, hkVector4fParameter position1,
    hkVector4fParameter direction, hkSimdFloat32Parameter effmFactor,
    JacType* __restrict ja0, JacType* __restrict ja1)
{
    hkVector4f armA0, armA1, axisA0, axisA1;
    armA0.setSub(position0, comA);
    armA1.setSub(position1, comA);
    axisA0.setCross(armA0, direction);
    axisA1.setCross(armA1, direction);
    hkVector4f axisB0, axisB1;
    if (!StaticB) {
        hkVector4f armB0, armB1;
        armB0.setSub(position0, comB);
        armB1.setSub(position1, comB);
        axisB0.setCross(direction, armB0);
        axisB1.setCross(direction, armB1);
    }
    buildPairLinearJac_fromAxes<StaticB>(orientA, invInertiaA, orientB, invInertiaB, effmFactor, axisA0, axisB0, axisA1, axisB1, ja0, ja1);
}

template <int StaticB>
__forceinline hkSimdFloat32 diffPointVelsForJac(
    hkVector4fParameter linVelA, hkVector4fParameter angVelA,
    hkVector4fParameter linVelB, hkVector4fParameter angVelB,
    hkVector4fParameter jacLinA, hkVector4fParameter jacAngA, hkVector4fParameter jacAngB)
{
    hkVector4f ang;
    ang.setMul(angVelA, jacAngA);
    if (!StaticB) {
        hkVector4f angB;
        angB.setMul(angVelB, jacAngB);
        ang.add(angB);
        hkVector4f lin;
        lin.setSub(linVelA, linVelB);
        return lin.dot<3>(jacLinA) + ang.horizontalAdd<3>();
    } else {
        return linVelA.dot<3>(jacLinA) + ang.horizontalAdd<3>();
    }
}

template <typename JacType>
__forceinline void calcLinearRhs(
    const hknpSolverInfo& si, hkUint8 reset,
    hkSimdFloat32Parameter linRecovVel, hkSimdFloat32Parameter expRecovVel,
    hkSimdFloat32Parameter dist, hkSimdFloat32Parameter prevVel, hkSimdFloat32Parameter prevRhs,
    const JacType* ja,
    hkSimdFloat32* __restrict distOffsetInOut, hkSimdFloat32* __restrict rhsOut)
{
    (void)ja;
    hkSimdFloat32 maxRecov = si.m_unitScale * si.m_deltaTime * linRecovVel;
    hkSimdFloat32 predictedRhs;
    if (!reset) {
        predictedRhs = prevVel * si.m_deltaTime + prevRhs;
    } else {
        predictedRhs = prevRhs;
    }
    hkSimdFloat32 distOffset = *distOffsetInOut;
    hkSimdFloat32 negEps = -hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
    if (distOffset >= negEps && dist > predictedRhs - maxRecov) {
        *rhsOut = dist;
        return;
    }
    hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
    hkSimdFloat32 recov;
    if (!reset) {
        recov.setMin(distOffset * expRecovVel, maxRecov);
    } else {
        hkSimdFloat32 tmp;
        tmp.setMin(dist * expRecovVel, maxRecov);
        recov.setMax(zero, tmp);
    }
    hkSimdFloat32 gap = dist - distOffset;
    hkSimdFloat32 minPrevRhs;
    minPrevRhs.setMin(predictedRhs, zero);
    hkSimdFloat32 excess;
    excess.setSub(minPrevRhs, gap);
    hkSimdFloat32 limit = recov * hkSimdFloat32::getConstant<HK_QUADREAL_2>() + maxRecov;
    hkSimdFloat32 correction;
    correction.setSelect(excess.greater(limit), excess, zero);
    hkSimdFloat32 newOffset = distOffset + recov;
    newOffset.sub(correction);
    newOffset.setMax(newOffset, dist - recov);
    newOffset.setMin(newOffset, negEps);
    *distOffsetInOut = newOffset;
    hkSimdFloat32 newRhs;
    newRhs.setSub(gap, recov);
    newRhs.add(correction);
    *rhsOut = newRhs;
}

template <int StaticB, typename JacType>
__forceinline void buildLinearRhs(
    const hknpSolverInfo& si,
    hkVector4fParameter prevLinVelA, hkVector4fParameter prevAngVelA,
    hkVector4fParameter prevLinVelB, hkVector4fParameter prevAngVelB,
    const hknpManifold& manifold, hkUint8 reset,
    hkSimdFloat32Parameter linRecovVel, hkSimdFloat32Parameter expRecovVel,
    int pi, JacType* __restrict ja,
    float* __restrict distanceOffsets, float* __restrict prevFrameRhss)
{
    hkSimdFloat32 distOffset, prevRhs;
    distOffset.load<1>(&distanceOffsets[pi]);
    prevRhs.load<1>(&prevFrameRhss[pi]);
    hkSimdFloat32 dist = manifold.getDistance(pi);
    hkSimdFloat32 prevVel = diffPointVelsForJac<StaticB>(prevLinVelA, prevAngVelA, prevLinVelB, prevAngVelB, manifold.m_normal, ja->m_angular[0], ja->m_angular[1]);
    hkSimdFloat32 rhs;
    calcLinearRhs(si, reset, linRecovVel, expRecovVel, dist, prevVel, prevRhs, ja, &distOffset, &rhs);
    distOffset.store<1>(&distanceOffsets[pi]);
    rhs.store<1>(&prevFrameRhss[pi]);
    ja->setRhs(-si.m_rhsFactor * rhs);
}


template <int Merge>
__forceinline bool calcFrictCenter(const hknpManifold* manifold, hkVector4f& applNormal, hkVector4f& applPoint) {
    applNormal = manifold->m_normal;
    applPoint.setZero();
    for (int i = 0; i < manifold->m_numPoints; ++i) applPoint.add(manifold->m_positions[i]);
    applPoint.mul(hkSimdFloat32::fromInt32(manifold->m_numPoints).reciprocal());
    return true;
}

template <int StaticB>
__forceinline void calcAngularJac(
    const hkRotationf& orientA, hkVector4fParameter invInertiaA,
    const hkRotationf& orientB, hkVector4fParameter invInertiaB,
    hkVector4fParameter direction, hkSimdFloat32Parameter effmFactor,
    hkVector4f* __restrict jacAngA, hkVector4f* __restrict jacAngB, hkSimdFloat32& jacEffm)
{
    hkVector4f axisAL, axisBL;
    axisAL._setRotatedInverseDir(orientA, direction);
    *jacAngA = axisAL;
    if (!StaticB) {
        hkVector4f negDir; negDir.setNeg<4>(direction);
        axisBL._setRotatedInverseDir(orientB, negDir);
        *jacAngB = axisBL;
    } else {
        jacAngB->setZero();
    }
    calcEffMass<StaticB, 1>(invInertiaA, axisAL, invInertiaB, axisBL, effmFactor, &jacEffm);
}


template <int StaticB>
__forceinline void calcEffMassBlock2D(
    hkVector4fParameter invInertiaA, const hkp1Lin2AngJacobian& jacA,
    hkVector4fParameter invInertiaB, const hkp1Lin2AngJacobian& jacB,
    hkSimdFloat32Parameter effmFactor,
    hkSimdFloat32& invA, hkSimdFloat32& invC, hkSimdFloat32& invD)
{
    (void)invInertiaB;
    struct Internal {
        static __forceinline hkSimdFloat32 calcNonDiag(hkVector4fParameter invInA, const hkp1Lin2AngJacobian& jA, const hkp1Lin2AngJacobian& jB) {
            hkVector4f invMassA; invMassA.setBroadcast<3>(invInA);
            hkVector4f lin; lin.setMul(jA.m_linear0, jB.m_linear0);
            hkVector4f linTerm; linTerm.setMul(invMassA, lin);
            hkVector4f a = jA.m_angular[0], b = jB.m_angular[0]; hkVector4f ang; ang.setMul(b, a);
            ang.mul(invInA);
            linTerm.add(ang);
            return linTerm.horizontalAdd<3>();
        }
    };
    hkSimdFloat32 nonDiag = Internal::calcNonDiag(invInertiaA, jacA, jacB);
    hkSimdFloat32 diagA = effmFactor * jacA.getEffMassSr().reciprocal();
    hkSimdFloat32 diagB = effmFactor * jacB.getEffMassSr().reciprocal();
    hkSimdFloat32 det = diagA * diagB - nonDiag * nonDiag;
    hkSimdFloat32 invDet; invDet.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(effmFactor, det);
    invA = invDet * diagB;
    invC = invDet * diagA;
    invD = -nonDiag * invDet;
}


template <int StaticB>
__forceinline void calcFrictionRhs(
    const hknpSolverInfo& solverInfo,
    hkVector4fParameter comA, const hkRotationf& orientA, hkVector4fParameter prevLinVelA, hkVector4fParameter prevAngVelA,
    hkVector4fParameter frictPoint, hkVector4fParameter frictNormal,
    hkVector4fParameter frictTan1, hkVector4fParameter frictTan2,
    hkSimdFloat32Parameter frictRhsMultiplier,
    hkVector4f& ioRhsVec, hkVector4f& rhs)
{
    hkVector4f armA; armA.setSub(frictPoint, comA);
    hkVector4f angVelAW; angVelAW._setRotatedDir(orientA, prevAngVelA);
    hkVector4f velA; velA.setCross(angVelAW, armA); velA.add(prevLinVelA);
    hkSimdFloat32 angRhs = el3(ioRhsVec);
    ioRhsVec.addMul(velA, solverInfo.m_deltaTime);
    ioRhsVec.mul(frictRhsMultiplier);
    hkVector4f linRhs; linRhs.setSubMul(ioRhsVec, frictNormal, ioRhsVec.dot<3>(frictNormal));
    hkSimdFloat32 angVelN = angVelAW.dot<3>(frictNormal);
    angRhs = (angRhs + angVelN * solverInfo.m_deltaTime) * frictRhsMultiplier;
    rhs.set(frictTan1.dot<3>(linRhs), frictTan2.dot<3>(linRhs), angRhs, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    rhs.mul(solverInfo.m_frictionRhsFactor);
    ioRhsVec.setXYZ_W(linRhs, angRhs);
}

__forceinline void buildJac3dFriction(const hknpSolverInfo& si, const hknpManifold* manifold, const BuildConfig& bcfg,
                               hkVector4fParameter invInertia, const hknpMotion& motion, float sumImpulses,
                               hkVector4f& integrated, Jac3dFriction& jf) {
    hkVector4f normal, center;
    calcFrictCenter<0>(manifold, normal, center);
    hkVector4f delta; delta.setSub(center, manifold->m_positions[0]);
    hkSimdFloat32 r2 = delta.lengthSquared<3>() + hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>();
    hkSimdFloat32 radius = r2.sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    float frictRhsMul = bcfg.m_frictionRhsMultiplier.getReal();
    float friction = bcfg.m_friction.getReal();
    friction += bcfg.m_staticFrictionExtra.getReal() * frictRhsMul;
    jf.m_maxImpulse = sumImpulses * si.m_invNumSteps * si.m_invNumMicroSteps * friction;
    jf.m_iterativeFriction = friction;
    radius.store<1>(&jf.m_contactRadius);
    hkp1Lin2AngJacobian& dir0 = jf.m_jacDir0;
    hkp1Lin2AngJacobian& dir1 = jf.m_jacDir1;
    hkVector4UtilImpl<float>::calculatePerpendicularNormalizedVectors<false>(normal, dir0.m_linear0, dir1.m_linear0);

    hkSimdFloat32 multiplier; multiplier.setFromHalf(bcfg.m_frictionRhsMultiplier);
    hkVector4f rhs;
    calcFrictionRhs<1>(si, bcfg.m_comA, bcfg.m_orientA, motion.m_previousStepLinearVelocity, motion.m_previousStepAngularVelocity,
                       center, normal, dir0.m_linear0, dir1.m_linear0, multiplier, integrated, rhs);

    hkSimdFloat32 minDist; minDist.load<1>(&manifold->m_minimumDistance);
    hkVector4f arm; arm.setSub(center, bcfg.m_comA);
    arm.addMul(normal, minDist);
    hkVector4f axis0, axis1, dummy;
    axis0.setCross(arm, dir0.m_linear0);
    axis1.setCross(arm, dir1.m_linear0);
    buildPairLinearJac_fromAxes<1>(bcfg.m_orientA, invInertia, bcfg.m_orientB, invInertia, si.m_damping, axis0, dummy, axis1, dummy, &dir0, &dir1);
    dir0.setRHS(el0(rhs));
    dir1.setRHS(el1(rhs));

    hkSimdFloat32 invA, invC, invD;
    calcEffMassBlock2D<1>(invInertia, dir0, invInertia, dir1, si.m_damping, invA, invC, invD);
    dir0.setUserValue(invA);
    dir1.setUserValue(invC);
    invD.store<1>(&jf.m_invJac01);

    hkSimdFloat32 invRad; invRad.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(radius);
    hkSimdFloat32 angularDamping = si.m_damping * invRad;
    hkSimdFloat32 angularMass;
    calcAngularJac<1>(bcfg.m_orientA, invInertia, bcfg.m_orientB, invInertia, normal, angularDamping,
                      &jf.m_jacAng.m_angular[0], &jf.m_jacAng.m_angular[1], angularMass);
    jf.m_jacAng.setEffMass(angularMass);
    jf.m_jacAng.setAngularRhs(el2(rhs));
}

__forceinline void buildModifierData(const hknpManifold* manifold, hkUint8 modTypes, unsigned int bodyFlags, JacModHdr* hdr) {
    hdr->m_bodyFlags = bodyFlags;
    hdr->m_modTypes = modTypes;
    if (modTypes & MODIFIER_SURFACEVEL) {
        int offset = hdr->m_modTypes ? sizeof(JacModHdr) : 0;
        reinterpret_cast<JacModSurfaceVel*>(hkAddByteOffset(hdr, offset))->m_deltaRhs.setZero();
    }
    if (modTypes & MODIFIER_MASSCHANGER) {
        int offset = (hdr->m_modTypes ? sizeof(JacModHdr) : 0) + ((hdr->m_modTypes & MODIFIER_SURFACEVEL) ? sizeof(JacModSurfaceVel) : 0);
        JacModInertiaFactor* factor = reinterpret_cast<JacModInertiaFactor*>(hkAddByteOffset(hdr, offset));
        manifold->m_invInertiaAndMassFactorA.store<4>(factor->m_invInertiaFactorA);
        manifold->m_invInertiaAndMassFactorB.store<4>(factor->m_invInertiaFactorB);
    }
    if (modTypes & MODIFIER_MFOLD_DATA) {
        int offset = (hdr->m_modTypes ? sizeof(JacModHdr) : 0) + ((hdr->m_modTypes & MODIFIER_SURFACEVEL) ? sizeof(JacModSurfaceVel) : 0) + ((hdr->m_modTypes & MODIFIER_MASSCHANGER) ? sizeof(JacModInertiaFactor) : 0);
        JacModMfoldData* data = reinterpret_cast<JacModMfoldData*>(hkAddByteOffset(hdr, offset));
        data->m_shapeKeyA = manifold->m_shapeKeyA;
        data->m_shapeKeyB = manifold->m_shapeKeyB;
    }
}

template <int StaticB, int Sticky, int Contig>
hknpStreamContactJacobian* buildContact(bool, const hknpSolverInfo&, const hknpManifold*, const BuildConfig&, BuildState&, ConstraintState&, const hknpCdBodyBase&, const hknpCdBodyBase&, hkUint8, hkUint8, hkUint8, float, WriterHelper<Contig>&);
// src: PC_PDB_2019 0x1416bf3a0
template <> hknpStreamContactJacobian* buildContact<1,1,1>(bool runtimePathStaticB, const hknpSolverInfo& si, const hknpManifold* manifold,
        const BuildConfig& bcfg, BuildState&, ConstraintState& cs, const hknpCdBodyBase& bodyA, const hknpCdBodyBase& bodyB,
        hkUint8 isLinkFlipped, hkUint8 modTypes, hkUint8 frictionType, float sumImpulses, WriterHelper<1>& writer) {
    const hkUint8 treatAsNew = manifold->m_isNewSurface;
    writer.m_writer->m_solveStateInfo.add(4 + manifold->m_numPoints * 4, manifold->m_numPoints);
    hknpStreamContactJacobian* __restrict jh = writer.reserve<hknpStreamContactJacobian>();
    int type = runtimePathStaticB ? JH_DYNAMIC_STATIC : 0;
    type |= decidePathPure(bcfg.m_maxImpulse, manifold->m_collisionCache) ? JH_PURE : 0;
    if (!writer.isContig()) type |= JH_NOT_CONTIG;
    jh->m_type = (hkUint8)type;
    jh->m_flags = (isLinkFlipped ? JH_IS_LINK_FLIPPED : 0) | (manifold->m_useIncreasedIterations ? JH_CONVERGE : 0) | JH_ENABLE_STICKY;
    jh->m_numPoints = (hkUint8)manifold->m_numPoints;
    jh->m_frictionType = frictionType;
    jh->m_manifoldCache = manifold->m_collisionCacheInMainMemory;
    const hknpMotion* motionA = bodyA.m_motion;
    const hknpMotion* motionB = bodyB.m_motion;
    jh->m_solverVelIdA = motionA->m_solverId.value();
    jh->m_solverVelIdB = motionB->m_solverId.value();
    jh->m_bodyA = bodyA.m_body->m_id;
    jh->m_bodyB = bodyB.m_body->m_id;
    const hknpMotion* motion = motionB->isStatic() ? motionA : motionB;
    const hkVector4f firstPoint = manifold->m_positions[0];
    hkVector4f planeNormal;
    planeNormal = manifold->m_normal;
    hkVector4f arm; arm.setSub(firstPoint, motion->m_centerOfMassAndMassFactor);
    jh->m_normal.setXYZ_W(planeNormal, arm.dot<3>(planeNormal));
    if (manifold->m_numPoints >= 3) {
        hkVector4f v0, v1;
        v1.setSub(manifold->m_positions[2], firstPoint);
        v0.setSub(manifold->m_positions[1], firstPoint);
        planeNormal.setCross(v0, v1);
        planeNormal.normalize<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
    }
    jh->m_contactPlaneNormal.pack(planeNormal);
    jh->m_clipImpulseFraction = bcfg.m_clipImpulseFraction;
    jh->m_clipMaxImpulse = bcfg.m_maxImpulse;
    jh->m_modTypes = modTypes;
    jh->m_manifoldType = manifold->m_manifoldType;
    writer.advance<hknpStreamContactJacobian>();

    int bi = 0, numPoints = manifold->m_numPoints;
    do {
        switch (numPoints) {
        case 0: break;
        case 1: {
            JacAngular* __restrict ja0 = writer.reserve<JacAngular>();
            hkSimdFloat32 jacEffm;
            calcLinearJac<1>(bcfg.m_comA, bcfg.m_orientA, cs.m_invInertiaA,
                             bcfg.m_comB, bcfg.m_orientB, cs.m_invInertiaB,
                             manifold->m_positions[bi], manifold->m_normal, si.m_damping,
                             &ja0->m_angular[0], &ja0->m_angular[1], jacEffm);
            ja0->setEffMass(jacEffm);
            buildLinearRhs<1>(si, bodyA.m_motion->m_previousStepLinearVelocity, bodyA.m_motion->m_previousStepAngularVelocity,
                              bodyB.m_motion->m_previousStepLinearVelocity, bodyB.m_motion->m_previousStepAngularVelocity,
                              *manifold, treatAsNew, bcfg.m_linearRecoveryVel, bcfg.m_exponentialRecoveryVel,
                              bi, ja0, cs.m_distanceOffsets, cs.m_prevFrameRhss);
            writer.advance<JacAngular>();
            break;
        }
        default: {
            JacAngular* __restrict ja0 = writer.reserveBatch<JacAngular>(2);
            JacAngular* __restrict ja1 = ja0 + 1;
            buildPairLinearJac_sameDir<1>(bcfg.m_comA, bcfg.m_orientA, cs.m_invInertiaA,
                                          bcfg.m_comB, bcfg.m_orientB, cs.m_invInertiaB,
                                          manifold->m_positions[bi], manifold->m_positions[bi + 1],
                                          manifold->m_normal, si.m_damping, ja0, ja1);
            buildLinearRhs<1>(si, bodyA.m_motion->m_previousStepLinearVelocity, bodyA.m_motion->m_previousStepAngularVelocity,
                              bodyB.m_motion->m_previousStepLinearVelocity, bodyB.m_motion->m_previousStepAngularVelocity,
                              *manifold, treatAsNew, bcfg.m_linearRecoveryVel, bcfg.m_exponentialRecoveryVel,
                              bi, ja0, cs.m_distanceOffsets, cs.m_prevFrameRhss);
            buildLinearRhs<1>(si, bodyA.m_motion->m_previousStepLinearVelocity, bodyA.m_motion->m_previousStepAngularVelocity,
                              bodyB.m_motion->m_previousStepLinearVelocity, bodyB.m_motion->m_previousStepAngularVelocity,
                              *manifold, treatAsNew, bcfg.m_linearRecoveryVel, bcfg.m_exponentialRecoveryVel,
                              bi + 1, ja1, cs.m_distanceOffsets, cs.m_prevFrameRhss);
            writer.advanceBatch<JacAngular>(2);
            break;
        }
        }
        bi += 2;
        numPoints -= 2;
    } while (numPoints > 0);

    if (frictionType) {
        Jac3dFriction* __restrict jf = writer.reserve<Jac3dFriction>();
        buildJac3dFriction(si, manifold, bcfg, cs.m_invInertiaA, *bodyA.m_motion, sumImpulses, *cs.m_integratedFrictionRhs, *jf);
        writer.advance<Jac3dFriction>();
    }
    if (modTypes) { JacModHdr* __restrict jm = writer.reserve<JacModHdr>(); buildModifierData(manifold, modTypes, bcfg.m_bodyFlags.get(), jm); }

    const hknpSimulationThreadContext* tc = bcfg.m_tc;
    int flags = bcfg.m_bodyFlags.get();
    const hknpManifoldCollisionCache* cache = manifold->m_collisionCache;
    if (bcfg.m_modManager->m_modifiersPerFunction[hknpModifier::FUNCTION_POST_CONTACT_JACOBIAN_SETUP].m_allEnablingFlags & flags) {
        const hknpModifierManager::ModifierEntries& entries = tc->m_modifierManager->m_modifiersPerFunction[hknpModifier::FUNCTION_POST_CONTACT_JACOBIAN_SETUP];
        int i = 0;
        do {
            if (entries.m_entries[i].m_enablingFlags.get() & flags)
                entries.m_entries[i].m_modifier->postContactJacobianSetup(*tc, si, bodyA, bodyB, cache, manifold, jh, 0);
        } while (++i < entries.m_numModifiers);
        if (jh->m_clipMaxImpulse <= 1.8446726e19f) jh->m_type &= ~JH_PURE;
    }
    writer.end();
    return jh;
}
}
}   // namespace f4m_1416bf3a0
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
#pragma pop_macro("hkPackedUnitVector_m_offset")

// @f4 0x1416c3030
// StreamContactSolver::buildContact<1,0,3>   hknpstreamcontactsolver.cpp:1916
#pragma push_macro("HK_ASSERT")
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
#pragma push_macro("hkPackedUnitVector_m_offset")
namespace f4m_1416c3040 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define hkPackedUnitVector_m_offset hkPackedUnitVector_m_offset_f

// The game was built without assertions: they leave no code.
#define HK_ASSERT(id, a) do { } while (0)

// src: PC_PDB_2019 (hknpMotion::isStatic): solver velocity 0 belongs to the fixed world. A free function here, because the shared class does not declare it.
__forceinline bool isStatic(const hknpMotion* motion) { return motion->m_solverId == hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant>(0); }

// src: PC_PDB_2019 (hknpStreamContactJacobian): the header in front of the contact Jacobians of one manifold
struct hknpStreamContactJacobian
{
    hkUint8 m_type, m_flags, m_numPoints, m_frictionType;
    hkUint8 m_modTypes, m_manifoldType, m_clipImpulseFraction, m_padding0;
    hknpBodyId m_bodyA, m_bodyB;
    unsigned int m_solverVelIdA, m_solverVelIdB;
    float m_clipMaxImpulse;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    hknpManifoldCollisionCache* m_manifoldCache;
};

struct hknpContactJacobian;
// src: PC_PDB_2019 (hknpModifier::postContactJacobianSetup): the function after manifoldDestroyedCallback in the table of hknpModifier
// Q14: the shared hknpModifier ends at manifoldDestroyedCallback; this class of our own only adds the next table slot, and its name is not the game's.
class hknpModifierContactJacobianSlot : public hknpModifier
{
public:
    // src: PC_PDB_2019 hknpModifier::FunctionType: the index of postContactJacobianSetup in hknpModifierManager::m_modifiersPerFunction
    enum FunctionType { FUNCTION_POST_CONTACT_JACOBIAN_SETUP = 2 };
    virtual void postContactJacobianSetup(const hknpSimulationThreadContext& tl, const hknpSolverInfo& solverInfo,
        const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB, const hknpManifoldCollisionCache* cache,
        const hknpManifold* manifold, hknpContactJacobian* jacobian, int manifoldIndex);
};

namespace hknpStreamContactSolverTypes
{
    // src: PC_PDB_2019 (hknpStreamContactSolverTypes::BuildConfig): what stays the same for all manifolds of a pair of bodies
    struct BuildConfig
    {
        hkVector4f m_comA, m_comB;
        hkRotationf m_orientA, m_orientB;
        hkSimdFloat32 m_linearRecoveryVel, m_exponentialRecoveryVel;
        hkHalf m_maxImpulse;
        unsigned char m_clipImpulseFraction;
        hkHalf m_friction, m_staticFrictionExtra, m_frictionRhsMultiplier;
        hknpCollisionFlags m_bodyFlags;
        unsigned short m_qualityFlags;
        const hknpModifierManager* m_modManager;
        const hknpSimulationThreadContext* m_tc;
    };
    struct BuildState;
    // src: PC_PDB_2019 (hknpStreamContactSolverTypes::ConstraintState): the inverse inertias, and where the values are that a manifold keeps from step to step
    struct ConstraintState
    {
        hkVector4f m_invInertiaA, m_invInertiaB;
        hkVector4f* m_integratedFrictionRhs;
        float *m_distanceOffsets, *m_prevFrameRhss, *m_appliedImpulses;
    };
    // src: PC_PDB_2019 (hknpStreamContactSolverTypes::JacModHdr): in front of the data for modifiers; m_modTypes says which parts follow
    struct JacModHdr { unsigned m_bodyFlags; hkUint8 m_modTypes, m_padding[11]; };
    // src: PC_PDB_2019 (hknpStreamContactSolverTypes::JacModSurfaceVel): there when m_modTypes & 2
    struct JacModSurfaceVel { hkVector4f m_deltaRhs; };
    // src: PC_PDB_2019 (hknpStreamContactSolverTypes::JacModInertiaFactor): there when m_modTypes & 1
    struct JacModInertiaFactor { hkHalf m_inertiaFactorA[4], m_inertiaFactorB[4]; };
    // src: PC_PDB_2019 (hknpStreamContactSolverTypes::JacModMfoldData): there when m_modTypes & 0x1c
    struct JacModMfoldData { unsigned m_shapeKeyA, m_shapeKeyB; hkUint8 m_padding[8]; };
}

// src: PC_PDB_2019 (hkp2AngJacobian): the angular parts of both bodies; the w components hold the effective mass and the right hand side
class hkp2AngJacobian
{
public:
    hkVector4f m_angular[2];
    __forceinline void setEffMass(const hkSimdFloat32& mass) { m_angular[0].setComponent<3>(mass); }
    __forceinline void setAngularRhs(const hkSimdFloat32& rhs) { m_angular[1].setComponent<3>(rhs); }
};
// src: PC_PDB_2019 (hkp1Lin2AngJacobian): one direction and the angular parts of both bodies; the w components hold the right hand side, the
// effective mass and a user value
class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0, m_angular[2];
    __forceinline void setEffMass(const hkSimdFloat32& mass) { m_angular[0].setComponent<3>(mass); }
    __forceinline void setRHS(const hkSimdFloat32& rhs) { m_linear0.setComponent<3>(rhs); }
    __forceinline void setUserValue(const hkSimdFloat32& x) { m_angular[1].setComponent<3>(x); }
    __forceinline hkSimdFloat32 getEffMassSr() const { return m_angular[0].getComponent<3>(); }
};
// src: PC_PDB_2019 (hknpCsContactJacWriter): writes contact Jacobians into the block stream
// Q14: INFERRED: m_blockStreamWriter stands for the 40 bytes of the block stream writer, which this function never touches.
class hknpCsContactJacWriter
{
public:
    // src: PC_PDB_2019 (hknpCsContactJacWriter::SolveStateInfo): how much solve state the written Jacobians will need
    // Q14: INFERRED: only the WriterNumJacs == 1 part of buildContact uses it; the names of the two fields are not known.
    struct SolveStateInfo
    {
        int totalBytes, maxNumPoints;
        __forceinline void add(int numBytes, int numPoints)
        {
            totalBytes += numBytes;
            maxNumPoints = hkMath::max2(maxNumPoints, numPoints);
        }
    };
    void* m_blockStreamWriter[5];
    SolveStateInfo m_solveStateInfo;
};

namespace StreamContactSolver
{
using namespace hknpStreamContactSolverTypes;

// src: PC_PDB_2019 (StreamContactSolver::JacAngular): the Jacobian of one contact point; its direction is the normal in the header
struct JacAngular
{
    hkVector4f m_angular[2];
    __forceinline void setEffMass(const hkSimdFloat32& mass) { m_angular[0].setW(mass); }
    __forceinline void setRhs(const hkSimdFloat32& rhs) { m_angular[1].setW(rhs); }
};
// src: PC_PDB_2019 (StreamContactSolver::Jac3dFriction): two directions of friction and the friction of turning about the normal
struct Jac3dFriction
{
    hkp1Lin2AngJacobian m_jacDir0, m_jacDir1;
    hkp2AngJacobian m_jacAng;
    float m_invJac01, m_maxImpulse, m_contactRadius, m_iterativeFriction;
};
// src: PC_PDB_2019 (StreamContactSolver::SolveStateHdr): the solve state of one manifold, 4 bytes and then one impulse per contact point
// Q14: INFERRED: only its size is used here, and only when WriterNumJacs is 1; the names of the two fields are not known.
struct SolveStateHdr { float frictionFraction, firstNormalImpulse; };
__forceinline int sizeOfSolveState(int numPoints) { return sizeof(SolveStateHdr) + (numPoints - 1) * sizeof(float); }

// src: PC_PDB_2019 (StreamContactSolver::WriterHelperBasic): reserving and advancing at a plain pointer
// Q14: INFERRED: the parameters of its functions are not known.
struct WriterHelperBasic
{
    template<class T> static __forceinline T* reserve(void* current) { return reinterpret_cast<T*>(current); }
    template<class T> static __forceinline T* reserveBatch(void* current) { return reinterpret_cast<T*>(current); }
    static __forceinline void advance(void*& current, int size) { current = hkAddByteOffset(current, size); }
    template<class T> static __forceinline void advanceBatch(void*& current, int n) { current = hkAddByteOffset(current, n * sizeof(T)); }
};

// src: PC_PDB_2019 (StreamContactSolver::WriterHelper): where the Jacobians of one manifold are written. WriterHelper<3> writes into a plain buffer.
// Q14: INFERRED: this function only reads m_current (0x8) and m_reserved (0x10); the names of the fields are not known. The first field is the
// stream writer in the game's WriterHelper<1>, which only the WriterNumJacs == 1 part of buildContact uses. WriterHelper<1> needs a text of its own:
// its reserve does not count in m_reserved.
template <int NumJacs>
struct WriterHelper
{
    hknpCsContactJacWriter* m_writer;
    void* m_current;
    void* m_reserved;

    template<class T> __forceinline T* reserve(int size)
    {
        m_reserved = hkAddByteOffset(m_reserved, size);
        return WriterHelperBasic::reserve<T>(m_current);
    }
    template<class T> __forceinline void advance(int size) { WriterHelperBasic::advance(m_current, size); }
    template<class T> __forceinline T* reserveBatch(int n)
    {
        m_reserved = hkAddByteOffset(m_reserved, n * sizeof(T));
        return WriterHelperBasic::reserveBatch<T>(m_current);
    }
    template<class T> __forceinline void advanceBatch(int n) { WriterHelperBasic::advanceBatch<T>(m_current, n); }
    template<class T> __forceinline T* reserve() { return reserve<T>(sizeof(T)); }
    template<class T> __forceinline void advance() { advance<T>(sizeof(T)); }
};

// src: PC_PDB_2019 (el0, el1, el2): one component of a vector
template <int I>
__forceinline hkSimdFloat32 el(const hkVector4f& v) { return v.getComponent<I>(); }
__forceinline hkSimdFloat32 el0(const hkVector4f& v) { return el<0>(v); }
__forceinline hkSimdFloat32 el1(const hkVector4f& v) { return el<1>(v); }
__forceinline hkSimdFloat32 el2(const hkVector4f& v) { return el<2>(v); }

template <int StaticB, class Jac>
__forceinline void buildPairEffMass(const hkVector4f& invInertiaA, const hkVector4f& invInertiaB, const hkSimdFloat32& effmFactor,
    Jac* __restrict ja0, Jac* __restrict ja1)
{
    hkVector4f angA0; angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]); angA0.zeroComponent<3>(); angA0.mul(invInertiaA);
    hkVector4f angA1; angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]); angA1.zeroComponent<3>(); angA1.mul(invInertiaA);
    hkVector4f sum0, sum1, sm;
    if (!StaticB)
    {
        hkVector4f angB0; angB0.setMul(ja0->m_angular[1], ja0->m_angular[1]); angB0.zeroComponent<3>(); angB0.mul(invInertiaB);
        hkVector4f angB1; angB1.setMul(ja1->m_angular[1], ja1->m_angular[1]); angB1.zeroComponent<3>(); angB1.mul(invInertiaB);
        sum0.setAdd(angA0, angB0);
        sum1.setAdd(angA1, angB1);
        sm.setAdd(invInertiaA, invInertiaB);
    }
    else
    {
        // Q14: INFERRED: runs when StaticB is 1 (body B is fixed to the world); never runs in this instantiation. The game's StaticB = 1 copy (0x1416c5c40) has it.
        sum0 = angA0;
        sum1 = angA1;
        sm = invInertiaA;
    }
    sum0.setW(sm);
    sum1.setW(sm);
    hkSimdFloat32 effm0, effm1;
    effm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, sum0.horizontalAdd<4>());
    effm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, sum1.horizontalAdd<4>());
    ja0->setEffMass(effm0);
    ja1->setEffMass(effm1);
}

template <int StaticB, class Jac>
__forceinline void buildPairLinearJac_fromAxes(const hkRotationf& orientA, const hkVector4f& invInertiaA, const hkRotationf& orientB, const hkVector4f& invInertiaB,
    const hkSimdFloat32& effmFactor, const hkVector4f& angAxisA0, const hkVector4f& angAxisB0, const hkVector4f& angAxisA1, const hkVector4f& angAxisB1,
    Jac* __restrict ja0, Jac* __restrict ja1)
{
    ja0->m_angular[0]._setRotatedInverseDir(orientA, angAxisA0);
    ja1->m_angular[0]._setRotatedInverseDir(orientA, angAxisA1);
    // Q14: INFERRED: the two else parts run when StaticB is 1 (body B is fixed to the world); they never run in this instantiation. The game's StaticB = 1 copy (0x1416c60f0) has them.
    if (!StaticB) ja0->m_angular[1]._setRotatedInverseDir(orientB, angAxisB0); else ja0->m_angular[1].setZero();
    if (!StaticB) ja1->m_angular[1]._setRotatedInverseDir(orientB, angAxisB1); else ja1->m_angular[1].setZero();

    buildPairEffMass<StaticB>(invInertiaA, invInertiaB, effmFactor, ja0, ja1);
}

template <int StaticB, class Jac>
__forceinline void buildPairLinearJac_sameDir(const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& invInertiaA,
    const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& invInertiaB,
    const hkVector4f& position0, const hkVector4f& position1, const hkVector4f& direction, const hkSimdFloat32& effmFactor,
    Jac* __restrict ja0, Jac* __restrict ja1)
{
    hkVector4f armA0; armA0.setSub(position0, comA);
    hkVector4f armA1; armA1.setSub(position1, comA);
    hkVector4f armB0; if (!StaticB) armB0.setSub(position0, comB);
    hkVector4f armB1; if (!StaticB) armB1.setSub(position1, comB);

    hkVector4f angAxisA0; angAxisA0.setCross(armA0, direction);
    hkVector4f angAxisA1; angAxisA1.setCross(armA1, direction);
    hkVector4f angAxisB0; if (!StaticB) angAxisB0.setCross(direction, armB0);
    hkVector4f angAxisB1; if (!StaticB) angAxisB1.setCross(direction, armB1);

    buildPairLinearJac_fromAxes<StaticB>(orientA, invInertiaA, orientB, invInertiaB, effmFactor, angAxisA0, angAxisB0, angAxisA1, angAxisB1, ja0, ja1);
}

template <int StaticB, int Projected, class Jac>
__forceinline void buildPairLinearJac_samePos(const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& invInertiaA,
    const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& invInertiaB,
    const hkVector4f& projDirA, const hkSimdFloat32& projDistA, const hkVector4f& position, const hkVector4f& direction0, const hkVector4f& direction1,
    const hkSimdFloat32& effmFactor, Jac* __restrict ja0, Jac* __restrict ja1)
{
    hkVector4f armA; armA.setSub(position, comA);
    if (Projected) armA.addMul(projDirA, projDistA);
    hkVector4f armB; if (!StaticB) armB.setSub(position, comB);

    hkVector4f angAxisA0; angAxisA0.setCross(armA, direction0);
    hkVector4f angAxisA1; angAxisA1.setCross(armA, direction1);
    hkVector4f angAxisB0; if (!StaticB) angAxisB0.setCross(direction0, armB);
    hkVector4f angAxisB1; if (!StaticB) angAxisB1.setCross(direction1, armB);

    buildPairLinearJac_fromAxes<StaticB>(orientA, invInertiaA, orientB, invInertiaB, effmFactor, angAxisA0, angAxisB0, angAxisA1, angAxisB1, ja0, ja1);
}

template <int StaticB, int AngularOnly>
__forceinline void calcEffMass(const hkVector4f& invInertiaA, const hkVector4f& axisAL, const hkVector4f& invInertiaB, const hkVector4f& axisBL,
    const hkSimdFloat32& effmFactor, hkSimdFloat32* effm)
{
    hkVector4f angA; angA.setMul(axisAL, axisAL); angA.zeroComponent<3>();
    hkVector4f angB; if (!StaticB) { angB.setMul(axisBL, axisBL); angB.zeroComponent<3>(); }

    angA.mul(invInertiaA);
    if (!StaticB) angB.mul(invInertiaB);
    if (!StaticB) angA.add(angB);

    if (AngularOnly)
    {
        effm->setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, angA.horizontalAdd<3>());
    }
    else
    {
        // Q14: INFERRED: the else part runs when StaticB is 1 (body B is fixed to the world); never runs in this instantiation. The game's StaticB = 1 copy of calcLinearJac (0x1416c8370) has it.
        hkVector4f sm; if (!StaticB) sm.setAdd(invInertiaA, invInertiaB); else sm = invInertiaA;
        angA.setW(sm);
        effm->setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, angA.horizontalAdd<4>());
    }
}

template <int StaticB>
__forceinline void calcLinearJac(const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& invInertiaA,
    const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& invInertiaB,
    const hkVector4f& position, const hkVector4f& direction, const hkSimdFloat32& effmFactor,
    hkVector4f* __restrict jacAngA, hkVector4f* __restrict jacAngB, hkSimdFloat32& jacEffm)
{
    hkVector4f armA; armA.setSub(position, comA);
    hkVector4f armB; if (!StaticB) armB.setSub(position, comB);

    hkVector4f angAxisA; angAxisA.setCross(armA, direction);
    hkVector4f angAxisB; if (!StaticB) angAxisB.setCross(direction, armB);

    hkVector4f angAxisAL; angAxisAL._setRotatedInverseDir(orientA, angAxisA);
    hkVector4f angAxisBL; if (!StaticB) angAxisBL._setRotatedInverseDir(orientB, angAxisB);

    *jacAngA = angAxisAL;
    // Q14: INFERRED: the else part runs when StaticB is 1 (body B is fixed to the world); never runs in this instantiation. The game's StaticB = 1 copy (0x1416c8370) has it.
    if (!StaticB) *jacAngB = angAxisBL; else jacAngB->setZero();

    calcEffMass<StaticB, 0>(invInertiaA, angAxisAL, invInertiaB, angAxisBL, effmFactor, &jacEffm);
}

template <int StaticB>
__forceinline void calcAngularJac(const hkRotationf& orientA, const hkVector4f& invInertiaA, const hkRotationf& orientB, const hkVector4f& invInertiaB,
    const hkVector4f& direction, const hkSimdFloat32& effmFactor,
    hkVector4f* __restrict jacAngA, hkVector4f* __restrict jacAngB, hkSimdFloat32& jacEffm)
{
    hkVector4f negDir; if (!StaticB) negDir.setNeg<4>(direction);

    hkVector4f angAxisAL; angAxisAL._setRotatedInverseDir(orientA, direction);
    hkVector4f angAxisBL; if (!StaticB) angAxisBL._setRotatedInverseDir(orientB, negDir);

    *jacAngA = angAxisAL;
    // Q14: INFERRED: the else part runs when StaticB is 1 (body B is fixed to the world); never runs in this instantiation. The game's StaticB = 1 copy of buildJac3dFriction (0x1416c47a0) has it.
    if (!StaticB) *jacAngB = angAxisBL; else jacAngB->setZero();

    calcEffMass<StaticB, 1>(invInertiaA, angAxisAL, invInertiaB, angAxisBL, effmFactor, &jacEffm);
}

template <int StaticB>
__forceinline hkSimdFloat32 diffPointVelsForJac(const hkVector4f& linVelA, const hkVector4f& angVelA, const hkVector4f& linVelB, const hkVector4f& angVelB,
    const hkVector4f& jacLinA, const hkVector4f& jacAngA, const hkVector4f& jacAngB)
{
    hkVector4f mulA; mulA.setMul(jacAngA, angVelA);
    hkVector4f mulB; if (!StaticB) mulB.setMul(jacAngB, angVelB);
    if (!StaticB) mulA.add(mulB);
    hkSimdFloat32 dv = mulA.horizontalAdd<3>();
    // Q14: INFERRED: the else part runs when StaticB is 1 (body B is fixed to the world); never runs in this instantiation. The game's StaticB = 1 copy of buildLinearRhs (0x1416c5870) has it.
    hkVector4f linDiff; if (!StaticB) linDiff.setSub(linVelA, linVelB); else linDiff = linVelA;
    return dv + linDiff.dot<3>(jacLinA);
}

// ja is a parameter of the game's function that its body does not use.
template <class Jac>
__forceinline void calcLinearRhs(const hknpSolverInfo& si, hkUint8 reset, const hkSimdFloat32& linRecovVel, const hkSimdFloat32& expRecovVel,
    const hkSimdFloat32& dist, const hkSimdFloat32& prevVel, const hkSimdFloat32& prevRhs, const Jac* ja,
    hkSimdFloat32* __restrict distOffsetInOut, hkSimdFloat32* __restrict rhsOut)
{
    const hkSimdFloat32 linRecoveryDist = si.m_deltaTime * si.m_unitScale * linRecovVel;
    hkSimdFloat32 distOffset = *distOffsetInOut;
    hkSimdFloat32 estimRhs;
    if (!reset)
    {
        estimRhs = prevVel * si.m_deltaTime + prevRhs;
    }
    else
    {
        estimRhs = prevRhs;
    }

    if (distOffset >= -hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() && dist > estimRhs - linRecoveryDist)
    {
        *rhsOut = dist;
        return;
    }
    else
    {
        hkSimdFloat32 recoveryDist;
        if (!reset)
        {
            recoveryDist.setMin(distOffset * expRecovVel, linRecoveryDist);
        }
        else
        {
            recoveryDist.setMin(dist * expRecovVel, linRecoveryDist);
            recoveryDist.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), recoveryDist);
        }

        hkSimdFloat32 rhs = dist - distOffset;

        hkSimdFloat32 negEstimRhs; negEstimRhs.setMin(estimRhs, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        hkSimdFloat32 secondOrderError; secondOrderError.setSub(negEstimRhs, rhs);

        distOffset = distOffset + recoveryDist;
        rhs.sub(recoveryDist);

        secondOrderError.setSelect(secondOrderError.greater(linRecoveryDist + recoveryDist * hkSimdFloat32::getConstant<HK_QUADREAL_2>()), secondOrderError, hkSimdFloat32::getConstant<HK_QUADREAL_0>());

        distOffset.sub(secondOrderError);
        rhs.add(secondOrderError);

        distOffset.setMax(distOffset, dist - recoveryDist);
        distOffset.setMin(distOffset, -hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());

        *distOffsetInOut = distOffset;
        *rhsOut = rhs;
    }
}

// Q14: this text is exact only where the function is inlined into buildContact: the game's copies of its own (0x1416c5a40, and 0x1416c5870 for
// StaticB = 1) read the distance after the relative velocity.
template <int StaticB, class Jac>
__forceinline void buildLinearRhs(const hknpSolverInfo& si, const hkVector4f& prevLinVelA, const hkVector4f& prevAngVelA, const hkVector4f& prevLinVelB, const hkVector4f& prevAngVelB,
    const hknpManifold& manifold, hkUint8 reset, const hkSimdFloat32& linRecovVel, const hkSimdFloat32& expRecovVel, int pi,
    Jac* ja, float* __restrict distanceOffsets, float* __restrict prevFrameRhss)
{
    hkSimdFloat32 distOffset; distOffset.load<1>(&distanceOffsets[pi]);
    hkSimdFloat32 prevRhs; prevRhs.load<1>(&prevFrameRhss[pi]);
    hkSimdFloat32 dist; dist.load<1>(&manifold.m_distances[pi]);

    const hkSimdFloat32 dpv0 = diffPointVelsForJac<StaticB>(prevLinVelA, prevAngVelA, prevLinVelB, prevAngVelB, manifold.m_normal, ja->m_angular[0], ja->m_angular[1]);
    hkSimdFloat32 rhs;
    calcLinearRhs(si, reset, linRecovVel, expRecovVel, dist, dpv0, prevRhs, ja, &distOffset, &rhs);
    distOffset.store<1>(&distanceOffsets[pi]);
    rhs.store<1>(&prevFrameRhss[pi]);
    ja->setRhs(-si.m_rhsFactor * rhs);
}

template <int StaticB>
__forceinline void calcFrictionRhs(const hknpSolverInfo& si, const hkVector4f& comA, const hkRotationf& orientA,
    const hkVector4f& linVelA, const hkVector4f& angVelA, const hkVector4f& comB, const hkRotationf& orientB,
    const hkVector4f& linVelB, const hkVector4f& angVelB, const hkVector4f& point, const hkVector4f& normal,
    const hkVector4f& dir0, const hkVector4f& dir1, const hkSimdFloat32& rhsMul, hkVector4f& integratedRhs,
    hkVector4f& rhsOut)
{
    hkVector4f armA;
    armA.setSub(point, comA);
    hkVector4f armB;
    if (!StaticB)
    {
        armB.setSub(point, comB);
    }
    hkVector4f angVelWsA;
    angVelWsA._setRotatedDir(orientA, angVelA);
    hkVector4f angVelWsB;
    if (!StaticB)
    {
        angVelWsB._setRotatedDir(orientB, angVelB);
    }
    hkVector4f velA;
    velA.setCross(angVelWsA, armA);
    hkVector4f vel;
    if (StaticB)
    {
        // Q14: INFERRED: runs when StaticB is 1 (body B is fixed to the world); never runs in this instantiation. The game's StaticB = 1 copy (0x1416c8020) has it.
        vel.setAdd(linVelA, velA);
    }
    else
    {
        hkVector4f velB;
        velB.setCross(angVelWsB, armB);
        hkVector4f linVel;
        linVel.setSub(linVelA, linVelB);
        vel.setAdd(linVel, velA);
        vel.sub(velB);
        angVelWsA.sub(angVelWsB);
    }

    hkSimdFloat32 angRhs = integratedRhs.getComponent<3>();
    integratedRhs.addMul(vel, si.m_deltaTime);
    integratedRhs.mul(rhsMul);

    hkVector4f linRhs;
    linRhs.setSubMul(integratedRhs, normal, normal.dot<3>(integratedRhs));
    const hkSimdFloat32 angVel = normal.dot<3>(angVelWsA);
    angRhs.addMul(angVel, si.m_deltaTime);
    angRhs.mul(rhsMul);

    rhsOut.set(linRhs.dot<3>(dir0), linRhs.dot<3>(dir1), angRhs, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    rhsOut.mul(si.m_frictionRhsFactor);
    integratedRhs.setXYZ_W(linRhs, angRhs);
}

template <int StaticB>
__forceinline void calcEffMassBlock2D(const hkVector4f& invInertiaA, const hkp1Lin2AngJacobian& jacA, const hkVector4f& invInertiaB, const hkp1Lin2AngJacobian& jacB,
    const hkSimdFloat32& effmFactor, hkSimdFloat32& invA, hkSimdFloat32& invC, hkSimdFloat32& invD)
{
    struct Internal
    {
        static __forceinline hkSimdFloat32 calcNonDiag(const hkVector4f& _invInertiaA, const hkVector4f& _invInertiaB, const hkp1Lin2AngJacobian& _jacA, const hkp1Lin2AngJacobian& _jacB)
        {
            hkVector4f lin; lin.setMul(_jacA.m_linear0, _jacB.m_linear0);

            hkVector4f ang0; ang0.setMul(_jacA.m_angular[0], _jacB.m_angular[0]);
            hkVector4f ang1; if (!StaticB) ang1.setMul(_jacA.m_angular[1], _jacB.m_angular[1]);

            hkVector4f lin0; lin0.setBroadcast<3>(_invInertiaA);
            hkVector4f lin1; if (!StaticB) lin1.setBroadcast<3>(_invInertiaB);
            lin0.setMul(lin0, lin);
            if (!StaticB) lin1.setMul(lin1, lin);

            ang0.mul(_invInertiaA);
            if (!StaticB) ang1.mul(_invInertiaB);

            if (!StaticB) lin0.add(lin1);
            if (!StaticB) ang0.add(ang1);

            lin0.add(ang0);

            return lin0.horizontalAdd<3>();
        }
    };

    const hkSimdFloat32 nonDiag = Internal::calcNonDiag(invInertiaA, invInertiaB, jacA, jacB);
    const hkSimdFloat32 a = effmFactor * jacA.getEffMassSr().reciprocal();
    const hkSimdFloat32 b = effmFactor * jacB.getEffMassSr().reciprocal();

    const hkSimdFloat32 det = a * b - nonDiag * nonDiag;
    hkSimdFloat32 idet; idet.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(effmFactor, det);

    invA = b * idet;
    invC = a * idet;
    invD = -nonDiag * idet;
}

__forceinline void calcFrictCenter(const hknpManifold* manifold, hkVector4f& normal, hkVector4f& center)
{
    normal = manifold->m_normal;
    center.setZero();
    for (int i = 0; i < manifold->m_numPoints; ++i)
    {
        const hkVector4f pos = manifold->m_positions[i];   // Q14: a copy of the position; adding it directly would say the same.
        center.add(pos);
    }
    hkSimdFloat32 invCount;
    invCount.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(hkSimdFloat32::fromInt32(manifold->m_numPoints));
    center.mul(invCount);
}

__forceinline hkSimdFloat32 calcFrictContactRad(const hknpManifold* manifold, const hkVector4f& applPoint)
{
    hkVector4f vec; vec.setSub(applPoint, manifold->m_positions[0]);
    const hkSimdFloat32 lengthSqrd = vec.lengthSquared<3>() + hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>();
    return lengthSqrd.sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
}

template <int StaticB>
__forceinline void buildJac3dFriction(const hknpSolverInfo& si, const hknpManifold* manifold, const BuildConfig& bcfg,
    const hkVector4f& invInertiaA, const hkVector4f& prevLinVelA, const hkVector4f& prevAngVelA,
    const hkVector4f& invInertiaB, const hkVector4f& prevLinVelB, const hkVector4f& prevAngVelB,
    float sumImpulses, hkVector4f* integratedFrictionRhs, Jac3dFriction* jfOut)
{
    enum { Block2D = 1 };   // the two directions of friction are solved together as a 2 x 2 block
    hkVector4f frictApplyNormal;
    hkVector4f frictApplyPoint;
    hkSimdFloat32 frictContactRadius;
    calcFrictCenter(manifold, frictApplyNormal, frictApplyPoint);
    frictContactRadius = calcFrictContactRad(manifold, frictApplyPoint);

    {
        const float frictRhsMul = bcfg.m_frictionRhsMultiplier.getReal();
        float friction = bcfg.m_friction.getReal();
        friction += bcfg.m_staticFrictionExtra.getReal() * frictRhsMul;
        jfOut->m_maxImpulse = sumImpulses * si.m_invNumSteps * si.m_invNumMicroSteps * friction;
        jfOut->m_iterativeFriction = friction;
    }
    frictContactRadius.store<1>(&jfOut->m_contactRadius);

    hkVector4f& frictTan1 = jfOut->m_jacDir0.m_linear0;
    hkVector4f& frictTan2 = jfOut->m_jacDir1.m_linear0;
    hkVector4UtilImpl<float>::calculatePerpendicularNormalizedVectors<false>(frictApplyNormal, frictTan1, frictTan2);
    if (!Block2D)
    {
        // Q14: INFERRED: runs when the two friction directions are solved one by one instead of as a 2 x 2 block: the block's values are cleared.
        // Never runs in this instantiation, because Block2D is 1; this text is not read from the game.
        jfOut->m_jacDir0.setUserValue(hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        jfOut->m_jacDir1.setUserValue(hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        jfOut->m_invJac01 = 0.0f;
    }

    hkVector4f frictRhs;
    hkSimdFloat32 frictRhsMul; frictRhsMul.setFromHalf(bcfg.m_frictionRhsMultiplier);
    calcFrictionRhs<StaticB>(si, bcfg.m_comA, bcfg.m_orientA, prevLinVelA, prevAngVelA, bcfg.m_comB, bcfg.m_orientB, prevLinVelB, prevAngVelB,
        frictApplyPoint, frictApplyNormal, frictTan1, frictTan2, frictRhsMul, *integratedFrictionRhs, frictRhs);

    hkSimdFloat32 minDist; minDist.load<1>(&manifold->m_minimumDistance);
    buildPairLinearJac_samePos<StaticB, 1>(bcfg.m_comA, bcfg.m_orientA, invInertiaA, bcfg.m_comB, bcfg.m_orientB, invInertiaB,
        frictApplyNormal, minDist, frictApplyPoint, frictTan1, frictTan2, si.m_damping, &jfOut->m_jacDir0, &jfOut->m_jacDir1);
    jfOut->m_jacDir0.setRHS(el0(frictRhs));
    jfOut->m_jacDir1.setRHS(el1(frictRhs));
    {
        hkSimdFloat32 invA, invC, invD;
        calcEffMassBlock2D<StaticB>(invInertiaA, jfOut->m_jacDir0, invInertiaB, jfOut->m_jacDir1, si.m_damping, invA, invC, invD);
        jfOut->m_jacDir0.setUserValue(invA);
        jfOut->m_jacDir1.setUserValue(invC);
        invD.store<1>(&jfOut->m_invJac01);
    }

    hkSimdFloat32 invRadius; invRadius.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(frictContactRadius);
    const hkSimdFloat32 effMassFactor = si.m_damping * invRadius;
    hkSimdFloat32 jacEffm;
    calcAngularJac<StaticB>(bcfg.m_orientA, invInertiaA, bcfg.m_orientB, invInertiaB, frictApplyNormal, effMassFactor, &jfOut->m_jacAng.m_angular[0], &jfOut->m_jacAng.m_angular[1], jacEffm);
    jfOut->m_jacAng.setEffMass(jacEffm);
    jfOut->m_jacAng.setAngularRhs(el2(frictRhs));
}

// The offsets of the parts behind a JacModHdr: surface velocity, inertia factors, manifold data; a part that is not there takes no room.
__forceinline int sizeoOfUpToSurfaceVel(const JacModHdr* jmh) { return jmh->m_modTypes ? sizeof(JacModHdr) : 0; }
__forceinline int sizeoOfUpToInertiaFactor(const JacModHdr* jmh) { return sizeoOfUpToSurfaceVel(jmh) + ((jmh->m_modTypes & 2) ? sizeof(JacModSurfaceVel) : 0); }
__forceinline int sizeoOfUpToMfoldData(const JacModHdr* jmh) { return sizeoOfUpToInertiaFactor(jmh) + ((jmh->m_modTypes & 1) ? sizeof(JacModInertiaFactor) : 0); }
__forceinline int sizeoOfJacModData(hkUint8 modTypes)
{
    if (modTypes)
    {
        return sizeof(JacModHdr) + ((modTypes & 2) ? sizeof(JacModSurfaceVel) : 0) + ((modTypes & 1) ? sizeof(JacModInertiaFactor) : 0)
            + ((modTypes & 0x1c) ? sizeof(JacModMfoldData) : 0);
    }
    return 0;
}

// Q14: INFERRED: this helper and getJacModInertiaFactor are ours; how the original writes these offsets is not known.
template <class To, class From>
__forceinline To* byteOffset(From* base, int offset) { return reinterpret_cast<To*>(hkAddByteOffset(const_cast<typename hkTrait::RemoveConst<From>::type*>(base), offset)); }
__forceinline JacModInertiaFactor* getJacModInertiaFactor(const JacModHdr* jmh) { return byteOffset<JacModInertiaFactor>(jmh, sizeoOfUpToInertiaFactor(jmh)); }
}

// src: PC_PDB_2019 (hknpStreamContactJacobianUtil::getJacModSurfaceVel 0x1416b2a50, getJacModMfoldData 0x1416b2aa0)
class hknpStreamContactJacobianUtil
{
public:
    static __forceinline hknpStreamContactSolverTypes::JacModSurfaceVel* getJacModSurfaceVel(const hknpStreamContactSolverTypes::JacModHdr* jmh)
    {
        return StreamContactSolver::byteOffset<hknpStreamContactSolverTypes::JacModSurfaceVel>(jmh, StreamContactSolver::sizeoOfUpToSurfaceVel(jmh));
    }
    static __forceinline hknpStreamContactSolverTypes::JacModMfoldData* getJacModMfoldData(const hknpStreamContactSolverTypes::JacModHdr* jmh)
    {
        return StreamContactSolver::byteOffset<hknpStreamContactSolverTypes::JacModMfoldData>(jmh, StreamContactSolver::sizeoOfUpToMfoldData(jmh));
    }
};

namespace StreamContactSolver
{
__forceinline void buildModifierData(const hknpManifold* mfold, hkUint8 modTypes, unsigned int bodyFlags, JacModHdr* __restrict jmh)
{
    jmh->m_bodyFlags = bodyFlags;
    jmh->m_modTypes = modTypes;

    if (modTypes & 2)
    {
        JacModSurfaceVel* __restrict surfaceVel = hknpStreamContactJacobianUtil::getJacModSurfaceVel(jmh);
        surfaceVel->m_deltaRhs.setZero();
    }
    if (modTypes & 1)
    {
        JacModInertiaFactor* __restrict inertiaFactor = getJacModInertiaFactor(jmh);
        mfold->m_invInertiaAndMassFactorA.store<4>(inertiaFactor->m_inertiaFactorA);
        mfold->m_invInertiaAndMassFactorB.store<4>(inertiaFactor->m_inertiaFactorB);
    }
    if (modTypes & 0x1c)
    {
        JacModMfoldData* __restrict mfoldData = hknpStreamContactJacobianUtil::getJacModMfoldData(jmh);
        mfoldData->m_shapeKeyA = mfold->m_shapeKeyA;
        mfoldData->m_shapeKeyB = mfold->m_shapeKeyB;
    }
}

__forceinline void firePostBuildModifiers(const hknpSimulationThreadContext* tc, const hknpModifierManager* modMan,
    const hknpSolverInfo& si, const hknpManifold* manifold, const hknpCdBodyBase& bodyA, const hknpCdBodyBase& bodyB,
    hknpStreamContactJacobian* jh, hknpManifoldCollisionCache* cache, unsigned int bodyFlags)
{
    if (modMan->isFunctionRegistered(hknpModifierContactJacobianSlot::FUNCTION_POST_CONTACT_JACOBIAN_SETUP, hknpCollisionFlags(bodyFlags)))
    {
        const hknpModifierManager::ModifierEntries& modifiersPerFunction = tc->m_modifierManager->m_modifiersPerFunction[hknpModifierContactJacobianSlot::FUNCTION_POST_CONTACT_JACOBIAN_SETUP];
        int uniqueIterator = 0;
        do {
            if (modifiersPerFunction.m_entries[uniqueIterator].m_enablingFlags.get() & bodyFlags)
            {
                static_cast<hknpModifierContactJacobianSlot*>(modifiersPerFunction.m_entries[uniqueIterator].m_modifier)->postContactJacobianSetup(*tc, si, bodyA, bodyB, cache, manifold, reinterpret_cast<hknpContactJacobian*>(jh), 0);
            }
        } while (++uniqueIterator < modifiersPerFunction.m_numModifiers);
        // A modifier may have limited the impulse: then the Jacobian is no longer of the pure type (8, see decidePathPure).
        if (jh->m_clipMaxImpulse <= 1.8446726e+019f)
            jh->m_type &= ~8;
    }
}

// Pure: the manifold has a collision cache and no limit on its impulse.
__forceinline bool decidePathPure(const hkHalf& clipImpulseMax, const hknpManifoldCollisionCache* cache)
{
    return cache && clipImpulseMax.isMax();
}

template <int UsePairs, int StaticB, int WriterNumJacs>
hknpStreamContactJacobian* buildContact(bool, const hknpSolverInfo&, const hknpManifold*, const BuildConfig&, BuildState&,
    ConstraintState&, const hknpCdBodyBase&, const hknpCdBodyBase&, hkUint8, hkUint8, hkUint8, float, WriterHelper<WriterNumJacs>&);

// bs is a parameter of the game's function that this instantiation does not read.
// src: PC_PDB_2019 0x1416c3040
template <>
hknpStreamContactJacobian* buildContact<1, 0, 3>(bool runtimePathStaticB, const hknpSolverInfo& si, const hknpManifold* manifold,
    const BuildConfig& bcfg, BuildState& bs, ConstraintState& cs, const hknpCdBodyBase& bodyA, const hknpCdBodyBase& bodyB,
    hkUint8 isLinkFlipped, hkUint8 modTypes, hkUint8 frictionType, float sumImpulses, WriterHelper<3>& writer)
{
    enum { UsePairs = 1, StaticB = 0, WriterNumJacs = 3 };   // the template arguments by name
    const hkUint8 treatAsNew = manifold->m_isNewSurface;
    if (WriterNumJacs == 1)
    {
        // Q14: INFERRED: runs when WriterNumJacs is 1 (writing into the block stream): the stream also adds up the solve state it will need.
        // Never runs in this instantiation. The game's <1, 0, 1> copy (0x1416c1930) has it.
        writer.m_writer->m_solveStateInfo.add(sizeOfSolveState(manifold->m_numPoints), manifold->m_numPoints);
    }
    hknpStreamContactJacobian* __restrict jh = writer.reserve<hknpStreamContactJacobian>();
    // Type bits: 1 is a body B that is fixed to the world, 8 is the pure path.
    // Q14: cache, iterationFlag, linkFlag, numPoints8, cacheInMainMemory and clipMaxImpulse only hold a value until it is used; using it directly
    // would say the same.
    const hknpManifoldCollisionCache* cache = manifold->m_collisionCache;
    int type = runtimePathStaticB ? 1 : 0;
    type |= decidePathPure(bcfg.m_maxImpulse, cache) ? 8 : 0;
    // Q14: INFERRED: a check of every contact point that leaves no code. What the original checks here is not known; this condition holds for every
    // valid manifold.
    for (int pi = 0; pi < manifold->m_numPoints; pi++) { HK_ASSERT(0x6, hkMath::isFinite(manifold->m_distances[pi])); }
    jh->m_type = static_cast<hkUint8>(type);
    const int iterationFlag = manifold->m_useIncreasedIterations ? 2 : 0;
    const int linkFlag = isLinkFlipped ? 1 : 0;
    jh->m_flags = static_cast<hkUint8>(iterationFlag | linkFlag | 4);
    const hkUint8 numPoints8 = static_cast<hkUint8>(manifold->m_numPoints);
    jh->m_numPoints = numPoints8;
    jh->m_frictionType = frictionType;
    hknpManifoldCollisionCache* cacheInMainMemory = manifold->m_collisionCacheInMainMemory;
    jh->m_manifoldCache = cacheInMainMemory;
    jh->m_solverVelIdA = bodyA.m_motion->m_solverId.value();
    jh->m_solverVelIdB = bodyB.m_motion->m_solverId.value();
    jh->m_bodyA = bodyA.m_body->m_id;
    jh->m_bodyB = bodyB.m_body->m_id;

    hkVector4f planeNormal = manifold->m_normal;
    const hknpMotion* motion = isStatic(bodyB.m_motion) ? bodyA.m_motion : bodyB.m_motion;
    hkVector4f arm; arm.setSub(manifold->m_positions[0], motion->m_centerOfMassAndMassFactor);
    jh->m_normal.setXYZ_W(planeNormal, arm.dot<3>(planeNormal));
    if (manifold->m_numPoints >= 3)
    {
        hkVector4f v0, v1;
        v0.setSub(manifold->m_positions[1], manifold->m_positions[0]);
        v1.setSub(manifold->m_positions[2], manifold->m_positions[0]);
        planeNormal.setCross(v0, v1);
        planeNormal.normalize<3>();
    }
    jh->m_contactPlaneNormal.pack(planeNormal);
    jh->m_clipImpulseFraction = bcfg.m_clipImpulseFraction;
    const float clipMaxImpulse = bcfg.m_maxImpulse;
    jh->m_clipMaxImpulse = clipMaxImpulse;
    jh->m_modTypes = modTypes;
    jh->m_manifoldType = manifold->m_manifoldType;
    writer.advance<hknpStreamContactJacobian>();

    int numPoints = manifold->m_numPoints;
    int bi = 0;
    do {
        enum { step = 2 };   // UsePairs: the contact points are built two at a time, a single one at the end alone
        switch (numPoints)
        {
        case 0:
            break;
        case 1:
        {
            JacAngular* __restrict ja0 = writer.reserve<JacAngular>();
            hkSimdFloat32 jacEffm;
            const hkVector4f& position = manifold->m_positions[bi];   // Q14: a name for the point; passing it directly would say the same.
            calcLinearJac<StaticB>(bcfg.m_comA, bcfg.m_orientA, cs.m_invInertiaA, bcfg.m_comB, bcfg.m_orientB, cs.m_invInertiaB,
                position, manifold->m_normal, si.m_damping, &ja0->m_angular[0], &ja0->m_angular[1], jacEffm);
            ja0->setEffMass(jacEffm);
            buildLinearRhs<StaticB>(si, bodyA.m_motion->m_previousStepLinearVelocity, bodyA.m_motion->m_previousStepAngularVelocity,
                bodyB.m_motion->m_previousStepLinearVelocity, bodyB.m_motion->m_previousStepAngularVelocity,
                *manifold, treatAsNew, bcfg.m_linearRecoveryVel, bcfg.m_exponentialRecoveryVel, bi, ja0, cs.m_distanceOffsets, cs.m_prevFrameRhss);
            writer.advance<JacAngular>();
            break;
        }
        default:
        {
            JacAngular* __restrict ja0 = writer.reserveBatch<JacAngular>(2); JacAngular* __restrict ja1 = ja0 + 1;
            buildPairLinearJac_sameDir<StaticB>(bcfg.m_comA, bcfg.m_orientA, cs.m_invInertiaA, bcfg.m_comB, bcfg.m_orientB, cs.m_invInertiaB,
                manifold->m_positions[bi], manifold->m_positions[bi + 1], manifold->m_normal, si.m_damping, ja0, ja1);
            buildLinearRhs<StaticB>(si, bodyA.m_motion->m_previousStepLinearVelocity, bodyA.m_motion->m_previousStepAngularVelocity,
                bodyB.m_motion->m_previousStepLinearVelocity, bodyB.m_motion->m_previousStepAngularVelocity,
                *manifold, treatAsNew, bcfg.m_linearRecoveryVel, bcfg.m_exponentialRecoveryVel, bi, ja0, cs.m_distanceOffsets, cs.m_prevFrameRhss);
            buildLinearRhs<StaticB>(si, bodyA.m_motion->m_previousStepLinearVelocity, bodyA.m_motion->m_previousStepAngularVelocity,
                bodyB.m_motion->m_previousStepLinearVelocity, bodyB.m_motion->m_previousStepAngularVelocity,
                *manifold, treatAsNew, bcfg.m_linearRecoveryVel, bcfg.m_exponentialRecoveryVel, bi + 1, ja1, cs.m_distanceOffsets, cs.m_prevFrameRhss);
            writer.advanceBatch<JacAngular>(2);
            break;
        }
        }
        numPoints -= step;
        bi += step;
    } while (numPoints > 0);

    if (frictionType)
    {
        Jac3dFriction* __restrict jf = writer.reserve<Jac3dFriction>();
        buildJac3dFriction<StaticB>(si, manifold, bcfg, cs.m_invInertiaA, bodyA.m_motion->m_previousStepLinearVelocity, bodyA.m_motion->m_previousStepAngularVelocity,
            cs.m_invInertiaB, bodyB.m_motion->m_previousStepLinearVelocity, bodyB.m_motion->m_previousStepAngularVelocity,
            sumImpulses, cs.m_integratedFrictionRhs, jf);
        writer.advance<Jac3dFriction>();
    }
    if (modTypes)
    {
        JacModHdr* __restrict jm = writer.reserve<JacModHdr>(sizeoOfJacModData(modTypes));
        buildModifierData(manifold, modTypes, bcfg.m_bodyFlags.get(), jm);
    }
    firePostBuildModifiers(bcfg.m_tc, bcfg.m_modManager, si, manifold, bodyA, bodyB, jh, manifold->m_collisionCache, bcfg.m_bodyFlags.get());
    return jh;
}
}
}   // namespace f4m_1416c3040
#pragma pop_macro("HK_ASSERT")
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
#pragma pop_macro("hkPackedUnitVector_m_offset")

// @f4 0x1416c4790
// StreamContactSolver::buildJac3dFriction<1>   hknpstreamcontactsolver.cpp:1821
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace f4m_1416c47a0 {
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#ifndef HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#endif
#ifndef HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#endif

// Shared headers: kit f4_common.h, hkPlanarPrelude.h, hknpSolverInfo.h
// src: PC_PDB_2019 0x1416c47a0 (StreamContactSolver::buildJac3dFriction<1>, hknpStreamContactSolverTypes::BuildConfig, hknpManifold, hkp1Lin2AngJacobian, hkp2AngJacobian)
// src: Havok 2014.1.0 SDK (Common/Base/Math/Vector/hkVector4Util.inl:562-587)
// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h:16-115)

struct hknpMaterial;
struct hknpManifoldCollisionCache;
struct hknpModifierManager;
struct hknpSimulationThreadContext;

// src: PC_PDB_2019 (hkcdManifold4)
struct hkcdManifold4
{
	int m_numPoints;
	float m_minimumDistance;
	hkVector4f m_normal;
	hkVector4f m_weldNormal;
	float m_distances[4];
	hkVector4f m_positions[4];
};

// src: PC_PDB_2019 (hknpManifoldBase)
struct hknpManifoldBase : public hkcdManifold4
{
	enum ManifoldType
	{
		MANIFOLD_TYPE_NONE = 0
	};
};

// src: PC_PDB_2019 (hknpPaddedManifold<0>)
template <int N>
struct hknpPaddedManifold : public hknpManifoldBase
{
	hkVector4f m_gskPosition;
	hkEnum<hknpManifoldBase::ManifoldType, unsigned char> m_manifoldType;
	unsigned char m_useIncreasedIterations;
	unsigned char m_isNewSurface;
	unsigned char m_isNewManifold;
	int m_numVerticesOfQuad;
	const hknpMaterial* m_materialB;
	unsigned int m_shapeKeyA;
	unsigned int m_shapeKeyB;
	hknpManifoldCollisionCache* m_collisionCache;
	hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
	hkVector4f m_comAOffset;
	hkVector4f m_comBOffset;
	hkVector4f m_invInertiaAndMassFactorA;
	hkVector4f m_invInertiaAndMassFactorB;
};

// src: PC_PDB_2019 (hknpManifold)
struct hknpManifold : public hknpPaddedManifold<0>
{
};

// src: PC_PDB_2019 (hknpCollisionFlags)
struct hknpCollisionFlags : public hkFlags<void, int>
{
};

// src: PC_PDB_2019 (hknpStreamContactSolverTypes::BuildConfig)
struct hknpStreamContactSolverTypes
{
	struct BuildConfig
	{
		hkVector4f m_comA;
		hkVector4f m_comB;
		hkRotationf m_orientA;
		hkRotationf m_orientB;
		hkSimdFloat32 m_linearRecoveryVel;
		hkSimdFloat32 m_exponentialRecoveryVel;
		hkHalf m_maxImpulse;
		unsigned char m_clipImpulseFraction;
		hkHalf m_friction;
		hkHalf m_staticFrictionExtra;
		hkHalf m_frictionRhsMultiplier;
		hknpCollisionFlags m_bodyFlags;
		unsigned short m_qualityFlags;
		const hknpModifierManager* m_modManager;
		const hknpSimulationThreadContext* m_tc;
	};
};

// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h:27-35); PC_PDB_2019 (hkp2AngJacobian, setEffMass rename)
class hkp2AngJacobian
{
public:
	hkVector4f m_angular[2];

	__forceinline void setEffMass(const hkSimdFloat32& v) { m_angular[0].setComponent<3>(v); }
	__forceinline void setAngularRhs(const hkSimdFloat32& v) { m_angular[1].setComponent<3>(v); }
};

// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h:69-83); PC_PDB_2019 (hkp1Lin2AngJacobian, getEffMassSr and setEffMass renames)
class hkp1Lin2AngJacobian
{
public:
	hkVector4f m_linear0;
	hkVector4f m_angular[2];

	__forceinline void setRHS(const hkSimdFloat32& v) { m_linear0.setComponent<3>(v); }
	__forceinline hkSimdFloat32 getEffMassSr() const { return m_angular[0].getComponent<3>(); }
	__forceinline void setEffMass(const hkSimdFloat32& v) { m_angular[0].setComponent<3>(v); }
	__forceinline void setUserValue(const hkSimdFloat32& v) { m_angular[1].setComponent<3>(v); }
};

// src: PC_PDB_2019 0x1416c47a0
namespace StreamContactSolver
{
	// src: PC_PDB_2019 (StreamContactSolver::Jac3dFriction)
	struct Jac3dFriction
	{
		hkp1Lin2AngJacobian m_jacDir0;
		hkp1Lin2AngJacobian m_jacDir1;
		hkp2AngJacobian m_jacAng;
		float m_invJac01;
		float m_maxImpulse;
		float m_contactRadius;
		float m_iterativeFriction;
	};

	// src: PC_PDB_2019 0x1416d48e0 StreamContactSolver::el0
	// @f4-second-body 0x1416d48e0
	__forceinline hkSimdFloat32 el0(const hkVector4f& v) { return v.getComponent<0>(); }
	// src: PC_PDB_2019 0x1416d48f0 StreamContactSolver::el1
	// @f4-second-body 0x1416d48f0
	__forceinline hkSimdFloat32 el1(const hkVector4f& v) { return v.getComponent<1>(); }
	// src: PC_PDB_2019 0x1416d4900 StreamContactSolver::el2
	// @f4-second-body 0x1416d4900
	__forceinline hkSimdFloat32 el2(const hkVector4f& v) { return v.getComponent<2>(); }
	// src: PC_PDB_2019 0x1416d4910 StreamContactSolver::el3
	// @f4-second-body 0x1416d4910
	__forceinline hkSimdFloat32 el3(const hkVector4f& v) { return v.getComponent<3>(); }

	// src: PC_PDB_2019 0x1416d47b0 StreamContactSolver::calcFrictContactRad
	// @f4-second-body 0x1416d47b0
	__forceinline hkSimdFloat32 calcFrictContactRad(const hknpManifold* manifold, const hkVector4f& frictApplyPoint)
	{
		hkVector4f vec; vec.setSub(frictApplyPoint, manifold->m_positions[0]);
		hkSimdFloat32 lengthSqrd = vec.lengthSquared<3>() + hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>();
		return lengthSqrd.sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
	}

	template <bool B_IS_FIXED>
	// src: PC_PDB_2019 0x1416c8020 StreamContactSolver::calcFrictionRhs
	// @f4-second-body 0x1416c8020
	__forceinline void calcFrictionRhs(
		const hknpSolverInfo& si,
		const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& prevLinVelA, const hkVector4f& prevAngVelA,
		const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& prevLinVelB, const hkVector4f& prevAngVelB,
		const hkVector4f& point, const hkVector4f& normal, const hkVector4f& dir0, const hkVector4f& dir1,
		const hkSimdFloat32& frictRhsMul,
		hkVector4f& integratedFrictionRhs, hkVector4f& frictRhsOut)
	{
		hkVector4f armA; armA.setSub(point, comA);
		hkVector4f armB;
		if (!B_IS_FIXED) armB.setSub(point, comB);
		hkVector4f angVelA; angVelA._setRotatedDir(orientA, prevAngVelA);
		hkVector4f angVelB;
		if (!B_IS_FIXED) angVelB._setRotatedDir(orientB, prevAngVelB);
		hkVector4f diffVel;
		if (!B_IS_FIXED)
		{
			diffVel.setSub(prevLinVelA, prevLinVelB);
			hkVector4f va; va.setCross(angVelA, armA); va.add(diffVel);
			hkVector4f vb; vb.setCross(angVelB, armB); va.sub(vb);
			diffVel = va;
		}
		else
		{
			diffVel.setCross(angVelA, armA);
			diffVel.add(prevLinVelA);
		}
		hkSimdFloat32 angRhs = el3(integratedFrictionRhs);
		integratedFrictionRhs.addMul(si.m_deltaTime, diffVel);
		integratedFrictionRhs.mul(frictRhsMul);
		hkVector4f planeRhsVec; planeRhsVec.setSubMul(integratedFrictionRhs, normal, integratedFrictionRhs.dot<3>(normal));
		if (!B_IS_FIXED)
		{
			hkVector4f diffAngVel; diffAngVel.setSub(angVelA, angVelB);
			angRhs = (diffAngVel.dot<3>(normal) * si.m_deltaTime + angRhs) * frictRhsMul;
		}
		else
		{
			angRhs = (angVelA.dot<3>(normal) * si.m_deltaTime + angRhs) * frictRhsMul;
		}
		frictRhsOut.set(planeRhsVec.dot<3>(dir0), planeRhsVec.dot<3>(dir1), angRhs, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
		frictRhsOut.mul(si.m_frictionRhsFactor);
		integratedFrictionRhs.setXYZ_W(planeRhsVec, angRhs);
	}

	template <bool B_IS_FIXED, bool PROJECT_A, class Jacobian>
	// src: PC_PDB_2019 0x1416c6f80 StreamContactSolver::buildPairLinearJac_samePos
	// @f4-second-body 0x1416c6f80
	__forceinline void buildPairLinearJac_samePos(
		const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& invInertiaA,
		const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& invInertiaB,
		const hkVector4f& normal, const hkSimdFloat32& minDist, const hkVector4f& pos,
		const hkVector4f& dir0, const hkVector4f& dir1, const hkSimdFloat32& effMassFactor,
		Jacobian* __restrict jac0, Jacobian* __restrict jac1)
	{
		hkVector4f armA; armA.setSub(pos, comA);
		if (PROJECT_A) armA.addMul(normal, minDist);
		hkVector4f angAxisA0; angAxisA0.setCross(armA, dir0);
		hkVector4f angAxisA1; angAxisA1.setCross(armA, dir1);
		hkVector4f angAxisB0;
		hkVector4f angAxisB1;
		if (!B_IS_FIXED)
		{
			hkVector4f armB; armB.setSub(pos, comB);
			angAxisB0.setCross(dir0, armB);
			angAxisB1.setCross(dir1, armB);
		}
		jac0->m_angular[0]._setRotatedInverseDir(orientA, angAxisA0);
		jac1->m_angular[0]._setRotatedInverseDir(orientA, angAxisA1);
		if (!B_IS_FIXED)
		{
			jac0->m_angular[1]._setRotatedInverseDir(orientB, angAxisB0);
			jac1->m_angular[1]._setRotatedInverseDir(orientB, angAxisB1);
		}
		else
		{
			jac0->m_angular[1].setZero();
			jac1->m_angular[1].setZero();
		}
		hkVector4f angA0; angA0.setMul(jac0->m_angular[0], jac0->m_angular[0]); angA0.zeroComponent<3>(); angA0.mul(invInertiaA);
		hkVector4f angA1; angA1.setMul(jac1->m_angular[0], jac1->m_angular[0]); angA1.zeroComponent<3>(); angA1.mul(invInertiaA);
		hkVector4f sm;
		if (!B_IS_FIXED)
		{
			hkVector4f angB0; angB0.setMul(jac0->m_angular[1], jac0->m_angular[1]); angB0.zeroComponent<3>(); angB0.mul(invInertiaB);
			hkVector4f angB1; angB1.setMul(jac1->m_angular[1], jac1->m_angular[1]); angB1.zeroComponent<3>(); angB1.mul(invInertiaB);
			angA0.add(angB0);
			angA1.add(angB1);
			sm.setAdd(invInertiaA, invInertiaB);
		}
		else
		{
			sm = invInertiaA;
		}
		angA0.setW(sm);
		angA1.setW(sm);
		hkSimdFloat32 effm0; effm0.setDiv<HK_ACC_MID, HK_DIV_SET_ZERO>(effMassFactor, angA0.horizontalAdd<4>());
		hkSimdFloat32 effm1; effm1.setDiv<HK_ACC_MID, HK_DIV_SET_ZERO>(effMassFactor, angA1.horizontalAdd<4>());
		jac0->setEffMass(effm0);
		jac1->setEffMass(effm1);
	}
	template <bool B_IS_FIXED>
	// src: PC_PDB_2019 0x1416c7d90 StreamContactSolver::calcEffMassBlock2D
	// @f4-second-body 0x1416c7d90
	__forceinline void calcEffMassBlock2D(
		const hkVector4f& invInertiaA, const hkp1Lin2AngJacobian& jac0,
		const hkVector4f& invInertiaB, const hkp1Lin2AngJacobian& jac1,
		const hkSimdFloat32& damping,
		hkSimdFloat32& out00, hkSimdFloat32& out11, hkSimdFloat32& out01)
	{
		hkSimdFloat32 nonDiag;
		{
			hkVector4f lin; lin.setMul(jac0.m_linear0, jac1.m_linear0);
			hkVector4f lin0; lin0.setBroadcast<3>(invInertiaA); lin0.setMul(lin, lin0);
			hkVector4f ang0; ang0.setMul(jac0.m_angular[0], jac1.m_angular[0]); ang0.mul(invInertiaA);
			if (!B_IS_FIXED)
			{
				hkVector4f lin1; lin1.setBroadcast<3>(invInertiaB); lin1.setMul(lin, lin1);
				hkVector4f ang1; ang1.setMul(jac0.m_angular[1], jac1.m_angular[1]); ang1.mul(invInertiaB);
				lin0.add(lin1);
				ang0.add(ang1);
			}
			lin0.add(ang0);
			nonDiag = lin0.horizontalAdd<3>();
		}
		hkSimdFloat32 a = jac0.getEffMassSr().reciprocal() * damping;
		hkSimdFloat32 b = jac1.getEffMassSr().reciprocal() * damping;
		hkSimdFloat32 det = a * b - nonDiag * nonDiag;
		hkSimdFloat32 idet; idet.setDiv<HK_ACC_MID, HK_DIV_IGNORE>(damping, det);
		out00 = idet * b;
		out11 = idet * a;
		out01 = (-nonDiag) * idet;
	}
	template <bool B_IS_FIXED>
	// src: PC_PDB_2019 0x1416c7bc0 StreamContactSolver::calcEffMass
	// @f4-second-body 0x1416c7bc0
	__forceinline void calcEffMass(
		const hkVector4f& invInertiaA, const hkVector4f& angAxisA,
		const hkVector4f& invInertiaB, const hkVector4f& angAxisB,
		const hkSimdFloat32& effMassFactor, hkSimdFloat32* effMassOut)
	{
		hkVector4f angA; angA.setMul(angAxisA, angAxisA); angA.zeroComponent<3>(); angA.mul(invInertiaA);
		if (!B_IS_FIXED)
		{
			hkVector4f angB; angB.setMul(angAxisB, angAxisB); angB.zeroComponent<3>(); angB.mul(invInertiaB);
			angA.add(angB);
			effMassOut->setDiv<HK_ACC_MID, HK_DIV_SET_ZERO>(effMassFactor, angA.horizontalAdd<3>());
		}
		else
		{
			effMassOut->setDiv<HK_ACC_MID, HK_DIV_SET_ZERO>(effMassFactor, angA.horizontalAdd<3>());
		}
	}
	// src: PC_PDB_2019 0x1416c47a0 (StreamContactSolver::buildJac3dFriction<1>)
	template <bool B_IS_FIXED>
	void buildJac3dFriction(
		const hknpSolverInfo& si,
		const hknpManifold* manifold,
		const hknpStreamContactSolverTypes::BuildConfig& bcfg,
		const hkVector4f& invInertiaA,
		const hkVector4f& prevLinVelA,
		const hkVector4f& prevAngVelA,
		const hkVector4f& invInertiaB,
		const hkVector4f& prevLinVelB,
		const hkVector4f& prevAngVelB,
		float sumImpulses,
		hkVector4f* integratedFrictionRhs,
		Jac3dFriction* jfOut)
	{
		hkVector4f frictApplyNormal;
		hkVector4f frictApplyPoint;
		frictApplyNormal = manifold->m_normal;
		frictApplyPoint.setZero();
		for (int i = 0; i < manifold->m_numPoints; ++i)
		{
			frictApplyPoint.add(manifold->m_positions[i]);
		}
		frictApplyPoint.mul(hkSimdFloat32::fromInt32(manifold->m_numPoints).reciprocal());
		hkSimdFloat32 frictContactRadius;
		frictContactRadius = calcFrictContactRad(manifold, frictApplyPoint);
		hkVector4f frictRhs;
		{
			float frictRhsMul = bcfg.m_frictionRhsMultiplier.getReal();
			float friction = bcfg.m_friction.getReal();
			friction += bcfg.m_staticFrictionExtra.getReal() * frictRhsMul;
			jfOut->m_maxImpulse = sumImpulses * si.m_invNumSteps * si.m_invNumMicroSteps * friction;
			jfOut->m_iterativeFriction = friction;
		}
		frictContactRadius.store<1>(&jfOut->m_contactRadius);
		hkVector4f& dir0 = jfOut->m_jacDir0.m_linear0;
		hkVector4f& dir1 = jfOut->m_jacDir1.m_linear0;
		hkVector4Util::calculatePerpendicularNormalizedVectors<false>(frictApplyNormal, dir0, dir1);
		{
			hkSimdFloat32 frictRhsMul; frictRhsMul.setFromHalf(bcfg.m_frictionRhsMultiplier);
			calcFrictionRhs<B_IS_FIXED>(
				si,
				bcfg.m_comA, bcfg.m_orientA, prevLinVelA, prevAngVelA,
				bcfg.m_comB, bcfg.m_orientB, prevLinVelB, prevAngVelB,
				frictApplyPoint, frictApplyNormal, dir0, dir1,
				frictRhsMul, *integratedFrictionRhs, frictRhs);
		}
		hkSimdFloat32 minDist; minDist.load<1>(&manifold->m_minimumDistance);
		buildPairLinearJac_samePos<B_IS_FIXED, true>(
			bcfg.m_comA, bcfg.m_orientA, invInertiaA,
			bcfg.m_comB, bcfg.m_orientB, invInertiaB,
			frictApplyNormal, minDist, frictApplyPoint,
			dir0, dir1,
			si.m_damping, &jfOut->m_jacDir0, &jfOut->m_jacDir1);
		jfOut->m_jacDir0.setRHS(el0(frictRhs));
		jfOut->m_jacDir1.setRHS(el1(frictRhs));
		{
			hkSimdFloat32 invJac00, invJac11, invJac01;
			calcEffMassBlock2D<B_IS_FIXED>(invInertiaA, jfOut->m_jacDir0, invInertiaB, jfOut->m_jacDir1, si.m_damping, invJac00, invJac11, invJac01);
			jfOut->m_jacDir0.setUserValue(invJac00);
			jfOut->m_jacDir1.setUserValue(invJac11);
			invJac01.store<1>(&jfOut->m_invJac01);
		}
		hkSimdFloat32 effMassFactor; effMassFactor.setReciprocal(frictContactRadius);
		effMassFactor = effMassFactor * si.m_damping;
		hkSimdFloat32 jacEffm;
		hkVector4f& axis0 = jfOut->m_jacAng.m_angular[0];
		hkVector4f& axis1 = jfOut->m_jacAng.m_angular[1];
		hkVector4f negDir;
		if (!B_IS_FIXED) negDir.setNeg<4>(frictApplyNormal);
		hkVector4f angAxisAL; angAxisAL._setRotatedInverseDir(bcfg.m_orientA, frictApplyNormal);
		axis0 = angAxisAL;
		hkVector4f angAxisBL;
		if (!B_IS_FIXED)
		{
			angAxisBL._setRotatedInverseDir(bcfg.m_orientB, negDir);
			axis1 = angAxisBL;
		}
		else
		{
			axis1.setZero();
		}
		calcEffMass<B_IS_FIXED>(invInertiaA, angAxisAL, invInertiaB, angAxisBL, effMassFactor, &jacEffm);
		jfOut->m_jacAng.setEffMass(jacEffm);
		jfOut->m_jacAng.setAngularRhs(el2(frictRhs));
	}
}

template void StreamContactSolver::buildJac3dFriction<true>(const hknpSolverInfo&, const hknpManifold*, const hknpStreamContactSolverTypes::BuildConfig&, const hkVector4f&, const hkVector4f&, const hkVector4f&, const hkVector4f&, const hkVector4f&, const hkVector4f&, float, hkVector4f*, StreamContactSolver::Jac3dFriction*);
}   // namespace f4m_1416c47a0
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

// @f4 0x1416c9100
// StreamContactSolver::solve3dFriction<1>   hknpstreamcontactsolver.cpp:1171
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416c9110 {
// Shared header: kit hkPlanarPrelude.h
// src: PC_PDB_2019 0x1416c9110 (hknp* and StreamContactSolver structs, enums, and inline helpers)
// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#ifndef HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#endif

extern const int DAT_142dc0c58[];

// src: PC_PDB_2019
struct hknpSolverStep
{
	hkPadSpu<int> m_currentStep;
	hkSimdFloat32 m_intregratePositionFactor;
	hkPadSpu<int> m_flags;

	__forceinline unsigned int isLastIteration() const { return (unsigned int)(m_flags & 2); }
};

// src: PC_PDB_2019
struct hknpBodyIdBaseDiscriminant {};
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(handle) {}
};

struct hknpManifoldCollisionCache;

// src: PC_PDB_2019
struct hknpStreamContactJacobian
{
	unsigned char m_type;
	unsigned char m_flags;
	unsigned char m_numPoints;
	unsigned char m_frictionType;
	unsigned char m_modTypes;
	unsigned char m_manifoldType;
	unsigned char m_clipImpulseFraction;
	unsigned char m_padding0;
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	unsigned int m_solverVelIdA;
	unsigned int m_solverVelIdB;
	float m_clipMaxImpulse;
	unsigned int m_padding1;
	hkVector4f m_normal;
	hkPackedUnitVector<3> m_contactPlaneNormal;
	unsigned short m_padding2;
	hknpManifoldCollisionCache* m_manifoldCache;
};

// src: PC_PDB_2019
struct hknpStreamContactSolverTypes
{
	struct JacModHdr
	{
		unsigned int m_bodyFlags;
		unsigned char m_modTypes;
		unsigned char m_pad1[11];
	};

	struct JacModSurfaceVel
	{
		hkVector4f m_deltaRhs;
	};
};

// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h); PC_PDB_2019 (getEffMassSr, getRhsSr renames)
class hkp2AngJacobian
{
public:
	hkVector4f m_angular[2];

	__forceinline hkSimdFloat32 getEffMassSr() const { return m_angular[0].getComponent<3>(); }
	__forceinline const hkSimdFloat32 getRhsSr() const { return m_angular[1].getComponent<3>(); }
};

// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h)
class hkp1Lin2AngJacobian
{
public:
	hkVector4f m_linear0;
	hkVector4f m_angular[2];

	__forceinline const hkSimdFloat32 getRhsSr() const { return m_linear0.getComponent<3>(); }
	__forceinline hkSimdFloat32 getUserValueSr() const { return m_angular[1].getComponent<3>(); }
};

// src: PC_PDB_2019
class hknpSolverVelocity;

// src: PC_PDB_2019 0x1416c9110
namespace StreamContactSolver
{
	enum FrictionType
	{
		JH_NO_FRICTION = 0,
		JH_FRICTION_3D = 3,
		JH_FRICTION_3D_ITER = 4,
		JH_NUM_FRICTION_TYPES = 5
	};

	enum ModifierType
	{
		MODIFIER_NONE = 0x0,
		MODIFIER_MASSCHANGER = 0x1,
		MODIFIER_SURFACEVEL = 0x2,
		MODIFIER_FUNC_BEGIN = 0x4,
		MODIFIER_FUNC_POSTSOLVE = 0x4,
		MODIFIER_FUNC_CLIPPED = 0x8,
		MODIFIER_FUNC_TOI = 0x10,
		MODIFIER_MFOLD_DATA = 0x1c
	};

	struct Jac3dFriction
	{
		hkp1Lin2AngJacobian m_jacDir0;
		hkp1Lin2AngJacobian m_jacDir1;
		hkp2AngJacobian m_jacAng;
		float m_invJac01;
		float m_maxImpulse;
		float m_contactRadius;
		float m_iterativeFriction;
	};

	struct PairVelocities
	{
		hkVector4f m_angVelA;
		hkVector4f m_angVelB;
		hkVector4f m_linVelA;
		hkVector4f m_linVelB;
	};

	struct VelocityAccumulator : public PairVelocities
	{
		hkVector4f m_invMassA;
		hkVector4f m_invMassB;
		hknpSolverVelocity* m_velA;
		hknpSolverVelocity* m_velB;
		hkSimdFloat32 m_iterSumImpulses;
	};

	struct SolveStateHdr
	{
		float frictionFraction;
		float firstNormalImpulse;
	};

	template <int I>
	__forceinline hkSimdFloat32 el(const hkVector4f& v) { return v.getComponent<I>(); }
	__forceinline hkSimdFloat32 el0(const hkVector4f& v) { return el<0>(v); }
	__forceinline hkSimdFloat32 el1(const hkVector4f& v) { return el<1>(v); }
	__forceinline hkSimdFloat32 el2(const hkVector4f& v) { return el<2>(v); }

	template <typename T>
	__forceinline T* byteOffset(const hknpStreamContactJacobian* jh, int offset)
	{
		return (T*)((char*)jh + offset);
	}

	__forceinline int sizeoOfJacFriction(int frictionType)
	{
		return DAT_142dc0c58[frictionType];
	}

	__forceinline int sizeoOfUpToModHdr(int numPoints, unsigned char frictionType)
	{
		return (int)sizeof(hknpStreamContactJacobian) + (numPoints << 5) + sizeoOfJacFriction(frictionType);
	}

	__forceinline int sizeoOfUpToModHdr(const hknpStreamContactJacobian* jh)
	{
		return sizeoOfUpToModHdr(jh->m_numPoints, jh->m_frictionType);
	}

	__forceinline int sizeoOfUpToSurfaceVel(const hknpStreamContactSolverTypes::JacModHdr* hdr)
	{
		return hdr->m_modTypes ? (int)sizeof(hknpStreamContactSolverTypes::JacModHdr) : 0;
	}

	__forceinline hknpStreamContactSolverTypes::JacModHdr* getJacModHdr(const hknpStreamContactJacobian* jh)
	{
		return byteOffset<hknpStreamContactSolverTypes::JacModHdr>(jh, sizeoOfUpToModHdr(jh));
	}

	__forceinline hknpStreamContactSolverTypes::JacModSurfaceVel* getJacModSurfaceVel(const hknpStreamContactSolverTypes::JacModHdr* hdr)
	{
		return (hknpStreamContactSolverTypes::JacModSurfaceVel*)((char*)hdr + sizeoOfUpToSurfaceVel(hdr));
	}

	template <bool ONE_BODY>
	__forceinline void applyImpulse(
		const hkSimdFloat32& impulse,
		const hkVector4f& linear,
		const hkVector4f* angular,
		hkVector4f& linVelA,
		hkVector4f& angVelA,
		const hkVector4f& invMassA,
		hkVector4f& linVelB,
		hkVector4f& angVelB,
		const hkVector4f& invMassB)
	{
		hkVector4f linfA; linfA.setMul(linear, invMassA.getW());
		hkVector4f angfA; angfA.setMul(angular[0], invMassA);
		linVelA.addMul(linfA, impulse);
		angVelA.addMul(angfA, impulse);
		if (!ONE_BODY)
		{
			hkVector4f linfB; linfB.setMul(linear, invMassB.getW());
			hkVector4f angfB; angfB.setMul(angular[1], invMassB);
			linVelB.subMul(linfB, impulse);
			angVelB.addMul(angfB, impulse);
		}
	}

	template <bool ONE_BODY>
	__forceinline void applyAngularImpulse(
		const hkSimdFloat32& impulse,
		const hkVector4f* angular,
		hkVector4f& angVelA,
		const hkVector4f& invMassA,
		hkVector4f& angVelB,
		const hkVector4f& invMassB)
	{
		hkVector4f angfA; angfA.setMul(angular[0], invMassA);
		angVelA.addMul(angfA, impulse);
		if (!ONE_BODY)
		{
			hkVector4f angfB; angfB.setMul(angular[1], invMassB);
			angVelB.addMul(angfB, impulse);
		}
	}

	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 getLinProjVel(
		const hknpSolverStep& step,
		const hkp1Lin2AngJacobian& jac,
		const hkVector4f& velAminusB,
		const hkVector4f& angVelA,
		const hkVector4f& angVelB,
		const hkSimdFloat32& rhs)
	{
		(void)step;
		hkVector4f a; a.setMul(jac.m_angular[0], angVelA);
		hkVector4f b;
		if (!ONE_BODY) { b.setMul(jac.m_angular[1], angVelB); }
		hkVector4f c; c.setMul(jac.m_linear0, velAminusB);
		if (!ONE_BODY) { a.add(b); }
		a.add(c);
		hkSimdFloat32 vel = rhs - a.horizontalAdd<3>();
		return vel;
	}

	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 getAngProjVel(
		const hknpSolverStep& step,
		const hkp2AngJacobian& jac,
		const hkVector4f& angVelA,
		const hkVector4f& angVelB,
		const hkSimdFloat32& rhs)
	{
		(void)step;
		hkVector4f a; a.setMul(jac.m_angular[0], angVelA);
		if (!ONE_BODY)
		{
			hkVector4f b; b.setMul(jac.m_angular[1], angVelB);
			a.add(b);
		}
		hkSimdFloat32 vel = rhs - a.horizontalAdd<3>();
		return vel;
	}

	template <bool ONE_BODY>
	__forceinline void calc3dFrictionVelDiffs(
		const hknpSolverStep& step,
		const hknpStreamContactJacobian* jh,
		const Jac3dFriction* jf,
		VelocityAccumulator& accum,
		hkSimdFloat32& dv0,
		hkSimdFloat32& dv1,
		hkSimdFloat32& dva)
	{
		hkVector4f velAminusB;
		if (ONE_BODY)
		{
			velAminusB = accum.m_linVelA;
		}
		else
		{
			velAminusB.setSub(accum.m_linVelA, accum.m_linVelB);
		}
		if (jh->m_modTypes & MODIFIER_SURFACEVEL)
		{
			const hknpStreamContactSolverTypes::JacModSurfaceVel* sv = getJacModSurfaceVel(getJacModHdr(jh));
			hkSimdFloat32 rhs0; rhs0.setAddMul(jf->m_jacDir0.getRhsSr(), el0(sv->m_deltaRhs), step.m_intregratePositionFactor);
			dv0 = getLinProjVel<ONE_BODY>(step, jf->m_jacDir0, velAminusB, accum.m_angVelA, accum.m_angVelB, rhs0);
			hkSimdFloat32 rhs1; rhs1.setAddMul(jf->m_jacDir1.getRhsSr(), el1(sv->m_deltaRhs), step.m_intregratePositionFactor);
			dv1 = getLinProjVel<ONE_BODY>(step, jf->m_jacDir1, velAminusB, accum.m_angVelA, accum.m_angVelB, rhs1);
			hkSimdFloat32 rhsa; rhsa.setAddMul(jf->m_jacAng.getRhsSr(), el2(sv->m_deltaRhs), step.m_intregratePositionFactor);
			dva = getAngProjVel<ONE_BODY>(step, jf->m_jacAng, accum.m_angVelA, accum.m_angVelB, rhsa);
		}
		else
		{
			dv0 = getLinProjVel<ONE_BODY>(step, jf->m_jacDir0, velAminusB, accum.m_angVelA, accum.m_angVelB, jf->m_jacDir0.getRhsSr());
			dv1 = getLinProjVel<ONE_BODY>(step, jf->m_jacDir1, velAminusB, accum.m_angVelA, accum.m_angVelB, jf->m_jacDir1.getRhsSr());
			dva = getAngProjVel<ONE_BODY>(step, jf->m_jacAng, accum.m_angVelA, accum.m_angVelB, jf->m_jacAng.getRhsSr());
		}
	}

	template <bool ONE_BODY>
	__forceinline void solve3dFrictionOrig(
		const hknpSolverStep& step,
		const hknpStreamContactJacobian* jh,
		const Jac3dFriction* jf,
		const hkSimdFloat32& maxImpulse,
		VelocityAccumulator& accum,
		SolveStateHdr* state)
	{
		hkSimdFloat32 dv0, dv1, dva;
		calc3dFrictionVelDiffs<ONE_BODY>(step, jh, jf, accum, dv0, dv1, dva);

		hkSimdFloat32 angularImp = jf->m_jacAng.getEffMassSr() * dva;

		hkSimdFloat32 invJac01; invJac01.load<1>(&jf->m_invJac01);
		hkSimdFloat32 imp0 = jf->m_jacDir0.getUserValueSr() * dv0 + invJac01 * dv1;
		hkSimdFloat32 imp1 = jf->m_jacDir1.getUserValueSr() * dv1 + invJac01 * dv0;

		hkSimdFloat32 maxSquared = maxImpulse * maxImpulse;
		hkSimdFloat32 sumSqrLinFrictionImpulses = imp0 * imp0 + imp1 * imp1;
		hkSimdFloat32 impSquared = sumSqrLinFrictionImpulses + angularImp * angularImp;

		if (impSquared.isGreater(maxSquared))
		{
			if (maxSquared.isEqualZero())
			{
				state->frictionFraction = 0.0f;
				return;
			}

			hkSimdFloat32 frictionRadius; frictionRadius.load<1>(&jf->m_contactRadius);
			hkSimdFloat32 angVel = dva * frictionRadius;
			hkSimdFloat32 linVelSqr = dv0 * dv0 + dv1 * dv1;
			hkSimdFloat32 angVelSqr = angVel * angVel;
			linVelSqr.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());

			hkSimdFloat32 relLinFrictionImportance;
			relLinFrictionImportance.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(linVelSqr, angVelSqr);
			relLinFrictionImportance.setMin(relLinFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
			relLinFrictionImportance.setMax(relLinFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());

			hkSimdFloat32 invLen = sumSqrLinFrictionImpulses.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_IGNORE>();
			hkSimdFloat32 relAngFrictionImportance = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - relLinFrictionImportance;
			relAngFrictionImportance.setMax(relAngFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());

			hkSimdFloat32 maxLinFriction; maxLinFriction.setMul(relLinFrictionImportance, maxImpulse);
			hkSimdFloat32 maxAngFriction; maxAngFriction.setMul(relAngFrictionImportance, maxImpulse);

			hkSimdFloat32 linFrictionMultiplier; linFrictionMultiplier.setMul(maxLinFriction, invLen);
			linFrictionMultiplier.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), linFrictionMultiplier);

			hkSimdFloat32 angFrictionImpulse; angFrictionImpulse.setAbs(angularImp);
			hkSimdFloat32 angFrictionMultiplier;
			angFrictionMultiplier.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(maxAngFriction, angFrictionImpulse);
			angFrictionMultiplier.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), angFrictionMultiplier);

			imp0 = imp0 * linFrictionMultiplier;
			imp1 = imp1 * linFrictionMultiplier;
			angularImp = angularImp * angFrictionMultiplier;

			if (step.isLastIteration())
			{
				hkSimdFloat32 minMultiplier; minMultiplier.setMin(linFrictionMultiplier, angFrictionMultiplier);
				minMultiplier.mul(hkSimdFloat32::getConstant<HK_QUADREAL_15>());
				hkSimdFloat32 maxMultiplier; maxMultiplier.setMax(linFrictionMultiplier, angFrictionMultiplier);
				hkSimdFloat32 multiplier; multiplier.setMin(minMultiplier, maxMultiplier);
				multiplier.store<1>(&state->frictionFraction);
			}
		}
		else
		{
			state->frictionFraction = 1.0f;
		}

		hkSimdFloat32 contactRadius; contactRadius.load<1>(&jf->m_contactRadius);
		applyImpulse<ONE_BODY>(imp0, jf->m_jacDir0.m_linear0, jf->m_jacDir0.m_angular, accum.m_linVelA, accum.m_angVelA, accum.m_invMassA, accum.m_linVelB, accum.m_angVelB, accum.m_invMassB);
		applyImpulse<ONE_BODY>(imp1, jf->m_jacDir1.m_linear0, jf->m_jacDir1.m_angular, accum.m_linVelA, accum.m_angVelA, accum.m_invMassA, accum.m_linVelB, accum.m_angVelB, accum.m_invMassB);
		angularImp.mul(contactRadius);
		applyAngularImpulse<ONE_BODY>(angularImp, jf->m_jacAng.m_angular, accum.m_angVelA, accum.m_invMassA, accum.m_angVelB, accum.m_invMassB);
	}

	// src: PC_PDB_2019 0x1416c9110
	template <bool ONE_BODY>
	void solve3dFriction(
		const hknpSolverStep& step,
		const hknpStreamContactJacobian* jh,
		const Jac3dFriction* jf,
		VelocityAccumulator& accum,
		SolveStateHdr* state)
	{
		hkSimdFloat32 maxImpulse;
		if (jh->m_frictionType == JH_FRICTION_3D_ITER)
		{
			hkSimdFloat32 iterFrict; iterFrict.load<1>(&jf->m_iterativeFriction);
			maxImpulse.setMul(iterFrict, accum.m_iterSumImpulses);
		}
		else
		{
			maxImpulse.load<1>(&jf->m_maxImpulse);
		}
		solve3dFrictionOrig<ONE_BODY>(step, jh, jf, maxImpulse, accum, state);
	}

	template void solve3dFriction<true>(const hknpSolverStep&, const hknpStreamContactJacobian*, const Jac3dFriction*, VelocityAccumulator&, SolveStateHdr*);
}
}   // namespace f4m_1416c9110
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416ca3f0
// StreamContactSolver::solveContact<1,1,0,1,1>   hknpstreamcontactsolver.cpp:2212
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416ca400 {
// Shared header: kit hkPlanarPrelude.h
// src: PC_PDB_2019 0x1416ca400 (hknp* and StreamContactSolver structs, enums, and inline helpers)
// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h)
// src: Havok 2014.1.0 SDK (Common/Base/Container/BlockStream/hkBlockStreamBaseIterators.h:21-87, hkBlockStreamBaseIterators.inl:30-50, hkBlockStream.h:103-127, hkBlockStream.inl:133-138)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#ifndef HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#endif

extern const int DAT_142dc0c58[];

// src: Havok 2014.1.0 SDK (Common/Base/Container/BlockStream/hkBlockStreamBaseIterators.h:21-87, hkBlockStreamBaseIterators.inl:30-50); PC_PDB_2019 0x1416d1880 (public advanceAndAccessNext)
namespace hkBlockStreamBase
{
	struct Block;

	class Reader
	{
	protected:
		const void* advanceToNewBlock();

	public:
		__forceinline const void* advanceAndAccessNext(int thisElemSize)
		{
			m_numElementsToReadInThisBlock = m_numElementsToReadInThisBlock - 1;
			if (m_numElementsToReadInThisBlock > 0)
			{
				const char* nextLocation = hkAddByteOffsetConst((const char*)m_currentByteLocation, thisElemSize);
				m_currentByteLocation = nextLocation;
				return (const void*)nextLocation;
			}
			else
			{
				const void* data = advanceToNewBlock();
				return data;
			}
		}

		const hkBlockStreamBase::Block* m_currentBlock;
		const char* m_currentByteLocation;
		int m_numElementsToReadInOtherBlocks;
		int m_numElementsToReadInThisBlock;
	};
}

// src: Havok 2014.1.0 SDK (Common/Base/Container/BlockStream/hkBlockStream.h:103-127, hkBlockStream.inl:133-138)
template <typename T>
class hkBlockStream
{
public:
	class Reader : public hkBlockStreamBase::Reader
	{
	public:
		template <typename T2>
		__forceinline const T2* advanceAndAccessNext(int thisElemSize)
		{
			return (const T2*)hkBlockStreamBase::Reader::advanceAndAccessNext(thisElemSize);
		}
	};
};

// src: PC_PDB_2019
class hknpCsUint8Reader : public hkBlockStream<unsigned char>::Reader
{
};

// src: PC_PDB_2019
struct hknpSolverStep
{
	hkPadSpu<int> m_currentStep;
	hkSimdFloat32 m_intregratePositionFactor;
	hkPadSpu<int> m_flags;

	__forceinline unsigned int isLastIteration() const { return (unsigned int)(m_flags & 2); }
};

// src: PC_PDB_2019
struct hknpBodyIdBaseDiscriminant {};
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(handle) {}
};

struct hknpManifoldCollisionCache;

// src: PC_PDB_2019
struct hknpStreamContactJacobian
{
	unsigned char m_type;
	unsigned char m_flags;
	unsigned char m_numPoints;
	unsigned char m_frictionType;
	unsigned char m_modTypes;
	unsigned char m_manifoldType;
	unsigned char m_clipImpulseFraction;
	unsigned char m_padding0;
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	unsigned int m_solverVelIdA;
	unsigned int m_solverVelIdB;
	float m_clipMaxImpulse;
	unsigned int m_padding1;
	hkVector4f m_normal;
	hkPackedUnitVector<3> m_contactPlaneNormal;
	unsigned short m_padding2;
	hknpManifoldCollisionCache* m_manifoldCache;
};

// src: PC_PDB_2019
struct hknpStreamContactSolverTypes
{
	struct JacModHdr
	{
		unsigned int m_bodyFlags;
		unsigned char m_modTypes;
		unsigned char m_pad1[11];
	};

	struct JacModSurfaceVel
	{
		hkVector4f m_deltaRhs;
	};

	struct JacModInertiaFactor
	{
		hkHalf m_inertiaFactorA[4];
		hkHalf m_inertiaFactorB[4];
	};

	struct JacModMfoldData
	{
		unsigned int m_shapeKeyA;
		unsigned int m_shapeKeyB;
		unsigned int m_pad[2];
	};
};

// src: PC_PDB_2019
class __declspec(align(16)) hknpSolverVelocity
{
private:
	float m_linearVelocity[3];
	float m_angularVelocity[3];
	hkHalf m_invInertiaTensor[3];
	hkHalf m_invMassIntertia;

	__forceinline const hkVector4f* vector1() const { return (const hkVector4f*)this + 1; }

public:
	__forceinline const hkVector4f* linearVelocity() const { return (const hkVector4f*)this; }
	__forceinline hkVector4f* linearVelocity() { return (hkVector4f*)this; }

	__forceinline void getAngularVelocity(hkVector4f& angVelOut) const
	{
		angVelOut.load<4, HK_IO_NATIVE_ALIGNED>(m_angularVelocity);
		angVelOut.zeroComponent<3>();
	}

	__forceinline void getInvInertias(hkVector4f& invInertiasOut) const
	{
		hkHalf8Util::unpackSecond(*vector1(), invInertiasOut);
	}

	__forceinline void setVelocity(const hkVector4f& linVel, const hkVector4f& angVel)
	{
		hkVector4f angPerm;
		angPerm.setPermutation<hkVectorPermutation::YZXX>(angVel);
		linearVelocity()->setXYZ_W(linVel, angPerm);
		angPerm.store<2>(&m_angularVelocity[1]);
	}
};

// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h); PC_PDB_2019 (getEffMassSr, getRhsSr renames)
class hkp2AngJacobian
{
public:
	hkVector4f m_angular[2];

	__forceinline hkSimdFloat32 getEffMassSr() const { return m_angular[0].getComponent<3>(); }
	__forceinline const hkSimdFloat32 getRhsSr() const { return m_angular[1].getComponent<3>(); }
};

// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h); PC_PDB_2019 (getRhsSr, getUserValueSr renames)
class hkp1Lin2AngJacobian
{
public:
	hkVector4f m_linear0;
	hkVector4f m_angular[2];

	__forceinline const hkSimdFloat32 getRhsSr() const { return m_linear0.getComponent<3>(); }
	__forceinline hkSimdFloat32 getUserValueSr() const { return m_angular[1].getComponent<3>(); }
};

// src: PC_PDB_2019 0x1416ca400
namespace StreamContactSolver
{
	enum FrictionType
	{
		JH_NO_FRICTION = 0,
		JH_FRICTION_3D = 3,
		JH_FRICTION_3D_ITER = 4,
		JH_NUM_FRICTION_TYPES = 5
	};

	enum ModifierType
	{
		MODIFIER_NONE = 0x0,
		MODIFIER_MASSCHANGER = 0x1,
		MODIFIER_SURFACEVEL = 0x2,
		MODIFIER_FUNC_BEGIN = 0x4,
		MODIFIER_FUNC_POSTSOLVE = 0x4,
		MODIFIER_FUNC_CLIPPED = 0x8,
		MODIFIER_FUNC_TOI = 0x10,
		MODIFIER_MFOLD_DATA = 0x1c
	};

	enum JacHeaderFlags
	{
		JH_NO_FLAGS = 0x0,
		JH_IS_LINK_FLIPPED = 0x1,
		JH_CONVERGE = 0x2,
		JH_ENABLE_STICKY = 0x4,
		JH_SURFACE_VELOCITY_DIRTY = 0x8
	};

	struct JacAngular
	{
		hkVector4f m_angular[2];

		__forceinline hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
		__forceinline hkSimdFloat32 getRhs() const { return m_angular[1].getW(); }
	};

	struct Jac3dFriction
	{
		hkp1Lin2AngJacobian m_jacDir0;
		hkp1Lin2AngJacobian m_jacDir1;
		hkp2AngJacobian m_jacAng;
		float m_invJac01;
		float m_maxImpulse;
		float m_contactRadius;
		float m_iterativeFriction;
	};

	struct PairVelocities
	{
		hkVector4f m_angVelA;
		hkVector4f m_angVelB;
		hkVector4f m_linVelA;
		hkVector4f m_linVelB;
	};

	struct VelocityAccumulator : public PairVelocities
	{
		hkVector4f m_invMassA;
		hkVector4f m_invMassB;
		hknpSolverVelocity* m_velA;
		hknpSolverVelocity* m_velB;
		hkSimdFloat32 m_iterSumImpulses;

		template <bool ONE_BODY>
		__forceinline void read(const hknpStreamContactJacobian* header, hknpSolverVelocity** sv)
		{
			const int flipped = header->m_flags & JH_IS_LINK_FLIPPED;
			m_velA = &sv[flipped][header->m_solverVelIdA];
			m_velA->getAngularVelocity(m_angVelA);
			m_linVelA = *m_velA->linearVelocity();
			m_velA->getInvInertias(m_invMassA);
			if (!ONE_BODY)
			{
				m_velB = &sv[1 - flipped][header->m_solverVelIdB];
				m_velB->getAngularVelocity(m_angVelB);
				m_linVelB = *m_velB->linearVelocity();
				m_velB->getInvInertias(m_invMassB);
			}
			m_iterSumImpulses.setZero();
		}

		template <bool ONE_BODY>
		__forceinline void write()
		{
			m_velA->setVelocity(m_linVelA, m_angVelA);
			if (!ONE_BODY) { m_velB->setVelocity(m_linVelB, m_angVelB); }
		}
	};

	struct SolveStateHdr
	{
		float frictionFraction;
		float firstNormalImpulse;

		__forceinline float* normalImpulse(int idx) { return &firstNormalImpulse + idx; }
	};

	struct ConvergeState
	{
		hkSimdFloat32 maxDv;

		__forceinline void reset() { maxDv.setZero(); }
		__forceinline void update(const hkSimdFloat32& dv) { maxDv.setMax(maxDv, dv); }
	};

	struct ImpulseClipper
	{
		hkSimdFloat32 maxImpulseThreshold;
		hkSimdFloat32 maxImpulseToAppply;
		float sumUnclipped;
		float sumClipped;
		unsigned int wasClipped;
		bool hasModifier;
		bool enableSticky;

		template <bool CLIP>
		__forceinline void init(const hknpStreamContactJacobian* header)
		{
			if (CLIP)
			{
				hasModifier = (header->m_modTypes & MODIFIER_FUNC_CLIPPED) != 0;
				sumClipped = 0.0f;
				wasClipped = 0;
				sumUnclipped = 0.0f;
				maxImpulseThreshold.load<1, HK_IO_NATIVE_ALIGNED>(&header->m_clipMaxImpulse);
				hkSimdFloat32 fraction;
				fraction.setFromUint8(header->m_clipImpulseFraction);
				fraction.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>());
				maxImpulseToAppply.setMul(fraction, maxImpulseThreshold);
			}
			enableSticky = (header->m_flags & JH_ENABLE_STICKY) != 0;
		}

		__forceinline void clipBelow(const hkSimdFloat32& impulseApplied, hkSimdFloat32& impulse) const
		{
			hkSimdFloat32 minImp;
			minImp.setZero();
			if (enableSticky)
			{
				minImp = -impulseApplied;
			}
			impulse.setMax(minImp, impulse);
		}

		__forceinline void clipAbove(hkSimdFloat32& impulse)
		{
			wasClipped |= impulse.isGreater(maxImpulseThreshold);
			hkSimdFloat32 suc; suc.load<1, HK_IO_NATIVE_ALIGNED>(&sumUnclipped);
			hkSimdFloat32 sc; sc.load<1, HK_IO_NATIVE_ALIGNED>(&sumClipped);
			suc.add(impulse);
			impulse.setSelect(impulse.greater(maxImpulseThreshold), maxImpulseToAppply, impulse);
			sc.add(impulse);
			suc.store<1, HK_IO_NATIVE_ALIGNED>(&sumUnclipped);
			sc.store<1, HK_IO_NATIVE_ALIGNED>(&sumClipped);
		}

		template <bool CLIP>
		__forceinline void clip(const hkSimdFloat32& impulseApplied, hkSimdFloat32& impulse)
		{
			clipBelow(impulseApplied, impulse);
			if (CLIP)
			{
				clipAbove(impulse);
			}
		}
	};

	struct Stats
	{
		int iter;
		unsigned int id;
		unsigned int solveJacCallCount;
		unsigned int manifoldCount;
		unsigned int contactPointCount;
		unsigned int contactPairPointCount;
		unsigned int solveSingleNoEarlyOutCount;
		unsigned int contiguousManifoldCount;
		unsigned int staticManifoldCount;
		unsigned int staticContactPointCount;
	};

	template <int I>
	__forceinline hkSimdFloat32 el(const hkVector4f& v) { return v.getComponent<I>(); }
	__forceinline hkSimdFloat32 el0(const hkVector4f& v) { return el<0>(v); }
	__forceinline hkSimdFloat32 el1(const hkVector4f& v) { return el<1>(v); }
	__forceinline hkSimdFloat32 el2(const hkVector4f& v) { return el<2>(v); }

	template <typename T>
	__forceinline T* byteOffset(const void* base, int offset)
	{
		return (T*)((char*)base + offset);
	}

	__forceinline int sizeoOfJacFriction(int frictionType)
	{
		return DAT_142dc0c58[frictionType];
	}

	__forceinline int sizeoOfUpToJacAng(int pointIdx)
	{
		return (int)sizeof(hknpStreamContactJacobian) + pointIdx * (int)sizeof(JacAngular);
	}

	__forceinline int sizeoOfUpToFriction(int numPoints)
	{
		return sizeoOfUpToJacAng(numPoints);
	}

	__forceinline int sizeoOfUpToFriction(const hknpStreamContactJacobian* jh)
	{
		return sizeoOfUpToFriction(jh->m_numPoints);
	}

	__forceinline int sizeoOfJacModData(unsigned char modTypes, int bodyFlags)
	{
		(void)bodyFlags;
		if (!modTypes)
		{
			return 0;
		}
		return (int)(sizeof(hknpStreamContactSolverTypes::JacModHdr)
			+ ((modTypes & MODIFIER_SURFACEVEL) ? sizeof(hknpStreamContactSolverTypes::JacModSurfaceVel) : 0)
			+ ((modTypes & MODIFIER_MASSCHANGER) ? sizeof(hknpStreamContactSolverTypes::JacModInertiaFactor) : 0)
			+ ((modTypes & MODIFIER_MFOLD_DATA) ? sizeof(hknpStreamContactSolverTypes::JacModMfoldData) : 0));
	}

	__forceinline int sizeoOfUpToModHdr(int numPoints, unsigned char frictionType)
	{
		return sizeoOfUpToFriction(numPoints) + sizeoOfJacFriction(frictionType);
	}

	__forceinline int sizeoOfUpToModHdr(const hknpStreamContactJacobian* jh)
	{
		return sizeoOfUpToModHdr(jh->m_numPoints, jh->m_frictionType);
	}

	__forceinline int sizeOf(int numPoints, unsigned char frictionType, unsigned char modTypes)
	{
		return sizeoOfUpToModHdr(numPoints, frictionType) + sizeoOfJacModData(modTypes, 0);
	}

	__forceinline int sizeOf(const hknpStreamContactJacobian* jh)
	{
		return sizeOf(jh->m_numPoints, jh->m_frictionType, jh->m_modTypes);
	}

	__forceinline int sizeoOfUpToSurfaceVel(const hknpStreamContactSolverTypes::JacModHdr* hdr)
	{
		return hdr->m_modTypes ? (int)sizeof(hknpStreamContactSolverTypes::JacModHdr) : 0;
	}

	__forceinline int sizeoOfUpToInertiaFactor(const hknpStreamContactSolverTypes::JacModHdr* hdr)
	{
		return sizeoOfUpToSurfaceVel(hdr) + (int)((hdr->m_modTypes & MODIFIER_SURFACEVEL) ? sizeof(hknpStreamContactSolverTypes::JacModSurfaceVel) : 0);
	}

	__forceinline hknpStreamContactSolverTypes::JacModHdr* getJacModHdr(const hknpStreamContactJacobian* jh)
	{
		return byteOffset<hknpStreamContactSolverTypes::JacModHdr>(jh, sizeoOfUpToModHdr(jh));
	}

	__forceinline hknpStreamContactSolverTypes::JacModSurfaceVel* getJacModSurfaceVel(const hknpStreamContactSolverTypes::JacModHdr* hdr)
	{
		return (hknpStreamContactSolverTypes::JacModSurfaceVel*)((char*)hdr + sizeoOfUpToSurfaceVel(hdr));
	}

	__forceinline hknpStreamContactSolverTypes::JacModInertiaFactor* getJacModInertiaFactor(const hknpStreamContactSolverTypes::JacModHdr* hdr)
	{
		return byteOffset<hknpStreamContactSolverTypes::JacModInertiaFactor>(hdr, sizeoOfUpToInertiaFactor(hdr));
	}

	template <bool ONE_BODY>
	__forceinline void modify(const hknpStreamContactJacobian* header, VelocityAccumulator* accum)
	{
		if (header->m_modTypes & MODIFIER_MASSCHANGER)
		{
			const hknpStreamContactSolverTypes::JacModHdr* jmh = getJacModHdr(header);
			const hknpStreamContactSolverTypes::JacModInertiaFactor* jmif = getJacModInertiaFactor(jmh);
			hkVector4f inertiaFactorA;
			inertiaFactorA.load<4>(jmif->m_inertiaFactorA);
			accum->m_invMassA.mul(inertiaFactorA);
			if (!ONE_BODY)
			{
				inertiaFactorA.load<4>(jmif->m_inertiaFactorB);
				accum->m_invMassB.mul(inertiaFactorA);
			}
		}
	}

	template <bool CONVERGE>
	struct NormalProjection
	{
		template <bool ONE_BODY>
		static __forceinline hkSimdFloat32 evaluate(
			const hkVector4f& normal,
			const JacAngular* aj,
			const hkVector4f& linVelA,
			const hkVector4f& angVelA,
			const hkVector4f& linVelB,
			const hkVector4f& angVelB)
		{
			// Q14: convergence projects the relative velocity and reduces the sum in the angular term.
			hkVector4f c;
			if (ONE_BODY)
			{
				c = linVelA;
			}
			else
			{
				c.setSub(linVelA, linVelB);
			}
			c.m_quad = _mm_mul_ps(c.m_quad, normal.m_quad);
			hkVector4f a; a.setMul(aj->m_angular[0], angVelA);
			if (!ONE_BODY)
			{
				hkVector4f b; b.setMul(aj->m_angular[1], angVelB);
				a.add(b);
			}
			a.add(c);
			return a.horizontalAdd<3>();
		}
	};

	template <>
	struct NormalProjection<false>
	{
		template <bool ONE_BODY>
		static __forceinline hkSimdFloat32 evaluate(
			const hkVector4f& normal,
			const JacAngular* aj,
			const hkVector4f& linVelA,
			const hkVector4f& angVelA,
			const hkVector4f& linVelB,
			const hkVector4f& angVelB)
		{
			// Q14: the initial pass reads the aligned linear product into the sum before reduction.
			hkVector4f c;
			if (ONE_BODY)
			{
				c = linVelA;
			}
			else
			{
				c.setSub(linVelA, linVelB);
			}
			c.mul(normal);
			hkVector4f a; a.setMul(aj->m_angular[0], angVelA);
			if (!ONE_BODY)
			{
				hkVector4f b; b.setMul(aj->m_angular[1], angVelB);
				a.add(b);
			}
			c.m_quad = _mm_add_ps(a.m_quad, _mm_load_ps(c.m_quad.m128_f32));
			return c.horizontalAdd<3>();
		}
	};

	template <bool ONE_BODY, bool CONVERGE>
	__forceinline hkSimdFloat32 calcNormalVelDiff(
		const hknpStreamContactJacobian* header,
		const JacAngular* aj,
		VelocityAccumulator& accum)
	{
		hkSimdFloat32 vel = NormalProjection<CONVERGE>::template evaluate<ONE_BODY>(header->m_normal, aj, accum.m_linVelA, accum.m_angVelA, accum.m_linVelB, accum.m_angVelB);
		return aj->getRhs() - vel;
	}

	template <bool CLIP>
	__forceinline void clipAndStoreImpulse(ImpulseClipper& clipper, hkSimdFloat32& impulse, float* impulseAppliedPtr)
	{
		hkSimdFloat32 prevImpulse;
		prevImpulse.load<1, HK_IO_NATIVE_ALIGNED>(impulseAppliedPtr);
		clipper.clip<CLIP>(prevImpulse, impulse);
		hkSimdFloat32 impulseApplied = prevImpulse + impulse;
		impulseApplied.store<1>(impulseAppliedPtr);
	}

	template <bool ONE_BODY>
	__forceinline void applyImpulseBroadscast(
		const hkSimdFloat32& impulse,
		const hkVector4f& normal,
		const hkVector4f& angularA,
		const hkVector4f& angularB,
		VelocityAccumulator& accum)
	{
		// Q14: update body A before the optional body B and sum the impulse last.
		hkVector4f impA; impA.setMul(impulse, accum.m_invMassA);
		hkVector4f linA; linA.setBroadcast<3>(impA);
		accum.m_linVelA.addMul(normal, linA);
		accum.m_angVelA.addMul(angularA, impA);
		if (!ONE_BODY)
		{
			hkVector4f impB; impB.setMul(impulse, accum.m_invMassB);
			hkVector4f linB; linB.setBroadcast<3>(impB);
			accum.m_linVelB.subMul(normal, linB);
			accum.m_angVelB.addMul(angularB, impB);
		}
		accum.m_iterSumImpulses.add(impulse);
	}

	template <bool ONE_BODY, bool D, bool CLIP, bool CONVERGE>
	__forceinline void solveNormal(
		const hknpStreamContactJacobian* header,
		const JacAngular* aj,
		int pi,
		VelocityAccumulator& accum,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		ConvergeState& converge,
		Stats& stats)
	{
		(void)stats;
		hkSimdFloat32 dv = calcNormalVelDiff<ONE_BODY, CONVERGE>(header, aj, accum);
		if (CONVERGE)
		{
			converge.update(dv);
		}
		// Q14: keep the clipping and impulse store together in each path.
		if (!D)
		{
			hkSimdFloat32 impulse = dv * aj->getEffMass();
			hkSimdFloat32 prevImpulse; prevImpulse.load<1, HK_IO_NATIVE_ALIGNED>(state->normalImpulse(pi));
			clipper.clip<CLIP>(prevImpulse, impulse);
			hkSimdFloat32 impulseApplied = prevImpulse + impulse;
			impulseApplied.store<1>(state->normalImpulse(pi));
			applyImpulseBroadscast<ONE_BODY>(impulse, header->m_normal, aj->m_angular[0], aj->m_angular[1], accum);
			return;
		}
		hkSimdFloat32 checkdv; checkdv.load<1, HK_IO_NATIVE_ALIGNED>(state->normalImpulse(pi));
		checkdv.setMax(checkdv, dv);
		if (checkdv.isLessEqualZero())
		{
			return;
		}
		hkSimdFloat32 impulse = dv * aj->getEffMass();
		hkSimdFloat32 prevImpulse; prevImpulse.load<1, HK_IO_NATIVE_ALIGNED>(state->normalImpulse(pi));
		clipper.clip<CLIP>(prevImpulse, impulse);
		hkSimdFloat32 impulseApplied = prevImpulse + impulse;
		impulseApplied.store<1>(state->normalImpulse(pi));
		applyImpulseBroadscast<ONE_BODY>(impulse, header->m_normal, aj->m_angular[0], aj->m_angular[1], accum);
	}

	template <bool ONE_BODY, bool A, bool D, bool CLIP, bool CONVERGE>
	__forceinline void solveNormals(
		hknpCsUint8Reader& reader,
		const hknpStreamContactJacobian* header,
		VelocityAccumulator& accum,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		ConvergeState& converge,
		Stats& stats)
	{
		(void)reader;
		const JacAngular* aj = (const JacAngular*)(header + 1);
		for (int pi = 0; pi < header->m_numPoints; ++pi, ++aj)
		{
			solveNormal<ONE_BODY, D, CLIP, CONVERGE>(header, aj, pi, accum, clipper, state, converge, stats);
		}
	}


	// src: PC_PDB_2019 0x1416cf310, 0x1416cefb0, 0x1416cfb80
	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 calcPairDependency(
		const hkVector4f& angA0,
		const hkVector4f& angA1,
		const hkVector4f& invMassA,
		const hkVector4f& angB0,
		const hkVector4f& angB1,
		const hkVector4f& invMassB)
	{
		hkVector4f va; va.setMul(angA0, angA1);
		va.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
		hkSimdFloat32 dep = va.dot<4>(invMassA);
		if (!ONE_BODY)
		{
			va.setMul(angB0, angB1);
			va.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
			dep.add(va.dot<4>(invMassB));
		}
		return dep;
	}

	template <bool ONE_BODY, bool D, bool CLIP, bool CONVERGE>
	__forceinline void solvePairNormal(
		const hknpStreamContactJacobian* header,
		const JacAngular* aj0,
		int pi,
		VelocityAccumulator& accum,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		ConvergeState& converge,
		Stats& stats)
	{
		(void)stats;
		hkSimdFloat32 dv0 = calcNormalVelDiff<ONE_BODY, CONVERGE>(header, &aj0[0], accum);
		if (CONVERGE) { converge.update(dv0); }
		hkSimdFloat32 dv1 = calcNormalVelDiff<ONE_BODY, CONVERGE>(header, &aj0[1], accum);
		if (CONVERGE) { converge.update(dv1); }
		hkSimdFloat32 impulse0 = dv0 * aj0[0].getEffMass();
		clipAndStoreImpulse<CLIP>(clipper, impulse0, state->normalImpulse(pi));
		applyImpulseBroadscast<ONE_BODY>(impulse0, header->m_normal, aj0[0].m_angular[0], aj0[0].m_angular[1], accum);
		dv1.subMul(calcPairDependency<ONE_BODY>(aj0[0].m_angular[0], aj0[1].m_angular[0], accum.m_invMassA, aj0[0].m_angular[1], aj0[1].m_angular[1], accum.m_invMassB), impulse0);
		hkSimdFloat32 checkdv1; checkdv1.load<1, HK_IO_NATIVE_ALIGNED>(state->normalImpulse(pi + 1));
		checkdv1.setMax(checkdv1, dv1);
		if (checkdv1.isLessEqualZero()) { return; }
		hkSimdFloat32 impulse1 = dv1 * aj0[1].getEffMass();
		clipAndStoreImpulse<CLIP>(clipper, impulse1, state->normalImpulse(pi + 1));
		applyImpulseBroadscast<ONE_BODY>(impulse1, header->m_normal, aj0[1].m_angular[0], aj0[1].m_angular[1], accum);
	}

	template <bool ONE_BODY, bool D, bool CLIP, bool CONVERGE>
	__forceinline void solvePairNormals(
		hknpCsUint8Reader& reader,
		const hknpStreamContactJacobian* header,
		VelocityAccumulator& accum,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		ConvergeState& converge,
		Stats& stats)
	{
		(void)reader;
		const JacAngular* aj0 = (const JacAngular*)(header + 1);
		for (int pi = 0; pi < header->m_numPoints; pi += 2, aj0 += 2)
		{
			solvePairNormal<ONE_BODY, D, CLIP, CONVERGE>(header, aj0, pi, accum, clipper, state, converge, stats);
		}
	}

	template <bool A, bool ONE_BODY, bool USE_PAIR, bool D, bool CLIP, bool CONVERGE>
	__forceinline void solveContactNormals(
		hknpCsUint8Reader& reader,
		const hknpStreamContactJacobian* header,
		VelocityAccumulator& accum,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		ConvergeState& converge,
		Stats& stats)
	{
		if (USE_PAIR)
		{
			solvePairNormals<ONE_BODY, D, CLIP, CONVERGE>(reader, header, accum, clipper, state, converge, stats);
		}
		else
		{
			solveNormals<ONE_BODY, A, D, CLIP, CONVERGE>(reader, header, accum, clipper, state, converge, stats);
		}
	}

	template <bool A, bool ONE_BODY, bool USE_PAIR, bool D, bool CLIP>
	__forceinline void solveContactNormalsConverge(
		hknpCsUint8Reader& reader,
		const hknpStreamContactJacobian* header,
		VelocityAccumulator& accum,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		ConvergeState& converge,
		Stats& stats)
	{
		converge.reset();
		int z = 0;
		do
		{
			solveContactNormals<A, ONE_BODY, USE_PAIR, D, CLIP, true>(reader, header, accum, clipper, state, converge, stats);
			++z;
		} while (z < 16 && converge.maxDv >= hkSimdFloat32::getConstant<HK_QUADREAL_1>());
	}

	template <bool ONE_BODY>
	__forceinline void applyImpulse(
		const hkSimdFloat32& impulse,
		const hkVector4f& linear,
		const hkVector4f* angular,
		hkVector4f& linVelA,
		hkVector4f& angVelA,
		const hkVector4f& invMassA,
		hkVector4f& linVelB,
		hkVector4f& angVelB,
		const hkVector4f& invMassB)
	{
		hkVector4f linfA; linfA.setMul(linear, invMassA.getComponent<3>());
		hkVector4f linfB;
		if (!ONE_BODY) { linfB.setMul(linear, invMassB.getComponent<3>()); }
		hkVector4f angfA; angfA.setMul(angular[0], invMassA);
		hkVector4f angfB;
		if (!ONE_BODY) { angfB.setMul(angular[1], invMassB); }
		// Q14: read the aligned linear factor when applying the impulse. The angular factor stays in vector form.
		linVelA.m_quad = _mm_add_ps(linVelA.m_quad, _mm_mul_ps(_mm_load_ps(linfA.m_quad.m128_f32), impulse.m_real));
		if (!ONE_BODY) { linVelB.subMul(linfB, impulse); }
		angVelA.m_quad = _mm_add_ps(angVelA.m_quad, _mm_mul_ps(angfA.m_quad, impulse.m_real));
		if (!ONE_BODY) { angVelB.addMul(angfB, impulse); }
	}

	template <bool ONE_BODY>
	__forceinline void applyAngularImpulse(
		const hkSimdFloat32& impulse,
		const hkVector4f* angular,
		hkVector4f& angVelA,
		const hkVector4f& invMassA,
		hkVector4f& angVelB,
		const hkVector4f& invMassB)
	{
		hkVector4f angfA = angular[0]; angfA.mul(invMassA);
		hkVector4f angfB;
		if (!ONE_BODY) { angfB = angular[1]; angfB.mul(invMassB); }
		angVelA.addMul(angfA, impulse);
		if (!ONE_BODY) { angVelB.addMul(angfB, impulse); }
	}

	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 getLinProjVel(
		const hknpSolverStep& step,
		const hkp1Lin2AngJacobian& jac,
		const hkVector4f& velAminusB,
		const hkVector4f& angVelA,
		const hkVector4f& angVelB,
		const hkSimdFloat32& rhs)
	{
		(void)step;
		// Q14: keep the angular product before the linear friction term.
		hkVector4f a;
		a.m_quad = _mm_mul_ps(angVelA.m_quad, jac.m_angular[0].m_quad);
		hkVector4f b;
		if (!ONE_BODY) { b.setMul(angVelB, jac.m_angular[1]); }
		hkVector4f c; c.setMul(velAminusB, jac.m_linear0);
		if (!ONE_BODY) { a.add(b); }
		a.add(c);
		hkSimdFloat32 vel = rhs - a.horizontalAdd<3>();
		return vel;
	}

	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 getAngProjVel(
		const hknpSolverStep& step,
		const hkp2AngJacobian& jac,
		const hkVector4f& angVelA,
		const hkVector4f& angVelB,
		const hkSimdFloat32& rhs)
	{
		(void)step;
		hkVector4f a; a.setMul(angVelA, jac.m_angular[0]);
		if (!ONE_BODY)
		{
			hkVector4f b; b.setMul(angVelB, jac.m_angular[1]);
			a.add(b);
		}
		hkSimdFloat32 vel = rhs - a.horizontalAdd<3>();
		return vel;
	}

	template <bool ONE_BODY>
	__forceinline void calc3dFrictionVelDiffs(
		const hknpSolverStep& step,
		const hknpStreamContactJacobian* jh,
		const Jac3dFriction* jf,
		VelocityAccumulator& accum,
		hkSimdFloat32& dv0,
		hkSimdFloat32& dv1,
		hkSimdFloat32& dva)
	{
		hkVector4f velAminusB;
		if (ONE_BODY) { velAminusB = accum.m_linVelA; }
		else { velAminusB.setSub(accum.m_linVelA, accum.m_linVelB); }
		if (jh->m_modTypes & MODIFIER_SURFACEVEL)
		{
			const hknpStreamContactSolverTypes::JacModSurfaceVel* sv = getJacModSurfaceVel(getJacModHdr(jh));
			hkSimdFloat32 rhs0; rhs0.setAddMul(jf->m_jacDir0.getRhsSr(), el0(sv->m_deltaRhs), step.m_intregratePositionFactor);
			hkSimdFloat32 rhs1; rhs1.setAddMul(jf->m_jacDir1.getRhsSr(), el1(sv->m_deltaRhs), step.m_intregratePositionFactor);
			hkSimdFloat32 rhsa; rhsa.setAddMul(jf->m_jacAng.getRhsSr(), el2(sv->m_deltaRhs), step.m_intregratePositionFactor);
			dv0 = getLinProjVel<ONE_BODY>(step, jf->m_jacDir0, velAminusB, accum.m_angVelA, accum.m_angVelB, rhs0);
			dv1 = getLinProjVel<ONE_BODY>(step, jf->m_jacDir1, velAminusB, accum.m_angVelA, accum.m_angVelB, rhs1);
			dva = getAngProjVel<ONE_BODY>(step, jf->m_jacAng, accum.m_angVelA, accum.m_angVelB, rhsa);
		}
		else
		{
			dv0 = getLinProjVel<ONE_BODY>(step, jf->m_jacDir0, velAminusB, accum.m_angVelA, accum.m_angVelB, jf->m_jacDir0.getRhsSr());
			dv1 = getLinProjVel<ONE_BODY>(step, jf->m_jacDir1, velAminusB, accum.m_angVelA, accum.m_angVelB, jf->m_jacDir1.getRhsSr());
			dva = getAngProjVel<ONE_BODY>(step, jf->m_jacAng, accum.m_angVelA, accum.m_angVelB, jf->m_jacAng.getRhsSr());
		}
	}

	template <bool ONE_BODY>
	__forceinline void solve3dFrictionOrig(
		const hknpSolverStep& step,
		const hknpStreamContactJacobian* jh,
		const Jac3dFriction* jf,
		const hkSimdFloat32& maxImpulse,
		VelocityAccumulator& accum,
		SolveStateHdr* state)
	{
		hkSimdFloat32 dv0, dv1, dva;
		calc3dFrictionVelDiffs<ONE_BODY>(step, jh, jf, accum, dv0, dv1, dva);

		hkSimdFloat32 angularImp = jf->m_jacAng.getEffMassSr() * dva;

		hkSimdFloat32 invJac01; invJac01.load<1>(&jf->m_invJac01);
		hkSimdFloat32 imp0 = jf->m_jacDir0.getUserValueSr() * dv0 + invJac01 * dv1;
		hkSimdFloat32 imp1 = jf->m_jacDir1.getUserValueSr() * dv1 + invJac01 * dv0;

		hkSimdFloat32 maxSquared = maxImpulse * maxImpulse;
		hkSimdFloat32 sumSqrLinFrictionImpulses = imp0 * imp0 + imp1 * imp1;
		hkSimdFloat32 impSquared = sumSqrLinFrictionImpulses + angularImp * angularImp;

		if (impSquared.isGreater(maxSquared))
		{
			if (maxSquared.isEqualZero())
			{
				state->frictionFraction = 0.0f;
				return;
			}

			hkSimdFloat32 frictionRadius; frictionRadius.load<1>(&jf->m_contactRadius);
			hkSimdFloat32 angVel = dva * frictionRadius;
			hkSimdFloat32 linVelSqr = dv0 * dv0 + dv1 * dv1;
			hkSimdFloat32 angVelSqr = angVel * angVel;
			linVelSqr.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());

			hkSimdFloat32 relLinFrictionImportance;
			relLinFrictionImportance.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(linVelSqr, angVelSqr);
			relLinFrictionImportance.setMin(relLinFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
			relLinFrictionImportance.setMax(relLinFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());

			hkSimdFloat32 invLen = sumSqrLinFrictionImpulses.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_IGNORE>();

			hkSimdFloat32 relAngFrictionImportance = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - relLinFrictionImportance;
			relAngFrictionImportance.setMax(relAngFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());

			hkSimdFloat32 maxLinFriction; maxLinFriction.setMul(relLinFrictionImportance, maxImpulse);
			hkSimdFloat32 maxAngFriction; maxAngFriction.setMul(relAngFrictionImportance, maxImpulse);

			hkSimdFloat32 linFrictionMultiplier; linFrictionMultiplier.setMul(maxLinFriction, invLen);
			linFrictionMultiplier.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), linFrictionMultiplier);

			hkSimdFloat32 angFrictionImpulse; angFrictionImpulse.setAbs(angularImp);
			hkSimdFloat32 angFrictionMultiplier;
			angFrictionMultiplier.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(maxAngFriction, angFrictionImpulse);
			angFrictionMultiplier.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), angFrictionMultiplier);

			imp0 = imp0 * linFrictionMultiplier;
			imp1 = imp1 * linFrictionMultiplier;
			angularImp = angularImp * angFrictionMultiplier;

			if (step.isLastIteration())
			{
				hkSimdFloat32 minMultiplier; minMultiplier.setMin(linFrictionMultiplier, angFrictionMultiplier);
				minMultiplier.mul(hkSimdFloat32::getConstant<HK_QUADREAL_15>());
				hkSimdFloat32 maxMultiplier; maxMultiplier.setMax(linFrictionMultiplier, angFrictionMultiplier);
				hkSimdFloat32 multiplier; multiplier.setMin(minMultiplier, maxMultiplier);
				multiplier.store<1>(&state->frictionFraction);
			}
		}
		else
		{
			state->frictionFraction = 1.0f;
		}

		hkSimdFloat32 contactRadius; contactRadius.load<1>(&jf->m_contactRadius);
		applyImpulse<ONE_BODY>(imp0, jf->m_jacDir0.m_linear0, jf->m_jacDir0.m_angular, accum.m_linVelA, accum.m_angVelA, accum.m_invMassA, accum.m_linVelB, accum.m_angVelB, accum.m_invMassB);
		applyImpulse<ONE_BODY>(imp1, jf->m_jacDir1.m_linear0, jf->m_jacDir1.m_angular, accum.m_linVelA, accum.m_angVelA, accum.m_invMassA, accum.m_linVelB, accum.m_angVelB, accum.m_invMassB);
		angularImp.mul(contactRadius);
		applyAngularImpulse<ONE_BODY>(angularImp, jf->m_jacAng.m_angular, accum.m_angVelA, accum.m_invMassA, accum.m_angVelB, accum.m_invMassB);
	}

	template <bool ONE_BODY>
	__forceinline void solve3dFriction(
		const hknpSolverStep& step,
		const hknpStreamContactJacobian* jh,
		const Jac3dFriction* jf,
		VelocityAccumulator& accum,
		SolveStateHdr* state)
	{
		hkSimdFloat32 maxImpulse;
		if (jh->m_frictionType == JH_FRICTION_3D_ITER)
		{
			hkSimdFloat32 iterFrict; iterFrict.load<1>(&jf->m_iterativeFriction);
			maxImpulse.setMul(iterFrict, accum.m_iterSumImpulses);
		}
		else
		{
			maxImpulse.load<1>(&jf->m_maxImpulse);
		}
		solve3dFrictionOrig<ONE_BODY>(step, jh, jf, maxImpulse, accum, state);
	}

	// src: PC_PDB_2019 0x1416ca400
	template <int A, int ONE_BODY, int C, int D, int CLIP>
	void solveContact(
		const hknpSolverStep& step,
		hknpCsUint8Reader& reader,
		const hknpStreamContactJacobian* header,
		hknpSolverVelocity** const sv,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		Stats& stats)
	{
		(void)stats;
		clipper.init<(CLIP != 0)>(header);
		VelocityAccumulator accum;
		accum.read<(ONE_BODY != 0)>(header, sv);
		modify<(ONE_BODY != 0)>(header, &accum);
		ConvergeState converge;
		solveContactNormals<(A != 0), (ONE_BODY != 0), (C != 0), (D != 0), (CLIP != 0), false>(reader, header, accum, clipper, state, converge, stats);
		if (header->m_frictionType != JH_NO_FRICTION)
		{
			const Jac3dFriction* friction = byteOffset<const Jac3dFriction>(header, sizeoOfUpToFriction(header));
			solve3dFriction<(ONE_BODY != 0)>(step, header, friction, accum, state);
		}
		if (header->m_flags & JH_CONVERGE)
		{
			solveContactNormalsConverge<(A != 0), (ONE_BODY != 0), (C != 0), (D != 0), (CLIP != 0)>(reader, header, accum, clipper, state, converge, stats);
		}
		accum.write<(ONE_BODY != 0)>();
		reader.advanceAndAccessNext<hknpStreamContactJacobian>(sizeOf(header));
	}
	template void solveContact<1, 1, 0, 1, 1>(const hknpSolverStep&, hknpCsUint8Reader&, const hknpStreamContactJacobian*, hknpSolverVelocity** const, ImpulseClipper&, SolveStateHdr*, Stats&);
}
}   // namespace f4m_1416ca400
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416cb410
// StreamContactSolver::solveContact<1,0,0,1,1>   hknpstreamcontactsolver.cpp:2212
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416cb420 {
// Shared header: kit hkPlanarPrelude.h
// src: PC_PDB_2019 0x1416ca400 (hknp* and StreamContactSolver structs, enums, and inline helpers)
// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h)
// src: Havok 2014.1.0 SDK (Common/Base/Container/BlockStream/hkBlockStreamBaseIterators.h:21-87, hkBlockStreamBaseIterators.inl:30-50, hkBlockStream.h:103-127, hkBlockStream.inl:133-138)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#ifndef HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#endif

extern const int DAT_142dc0c58[];

// src: Havok 2014.1.0 SDK (Common/Base/Container/BlockStream/hkBlockStreamBaseIterators.h:21-87, hkBlockStreamBaseIterators.inl:30-50); PC_PDB_2019 0x1416d1880 (public advanceAndAccessNext)
namespace hkBlockStreamBase
{
	struct Block;

	class Reader
	{
	protected:
		const void* advanceToNewBlock();

	public:
		__forceinline const void* advanceAndAccessNext(int thisElemSize)
		{
			m_numElementsToReadInThisBlock = m_numElementsToReadInThisBlock - 1;
			if (m_numElementsToReadInThisBlock > 0)
			{
				const char* nextLocation = hkAddByteOffsetConst((const char*)m_currentByteLocation, thisElemSize);
				m_currentByteLocation = nextLocation;
				return (const void*)nextLocation;
			}
			else
			{
				const void* data = advanceToNewBlock();
				return data;
			}
		}

		const hkBlockStreamBase::Block* m_currentBlock;
		const char* m_currentByteLocation;
		int m_numElementsToReadInOtherBlocks;
		int m_numElementsToReadInThisBlock;
	};
}

// src: Havok 2014.1.0 SDK (Common/Base/Container/BlockStream/hkBlockStream.h:103-127, hkBlockStream.inl:133-138)
template <typename T>
class hkBlockStream
{
public:
	class Reader : public hkBlockStreamBase::Reader
	{
	public:
		template <typename T2>
		__forceinline const T2* advanceAndAccessNext(int thisElemSize)
		{
			return (const T2*)hkBlockStreamBase::Reader::advanceAndAccessNext(thisElemSize);
		}
	};
};

// src: PC_PDB_2019
class hknpCsUint8Reader : public hkBlockStream<unsigned char>::Reader
{
};

// src: PC_PDB_2019
struct hknpSolverStep
{
	hkPadSpu<int> m_currentStep;
	hkSimdFloat32 m_intregratePositionFactor;
	hkPadSpu<int> m_flags;

	__forceinline unsigned int isLastIteration() const { return (unsigned int)(m_flags & 2); }
};

// src: PC_PDB_2019
struct hknpManifoldCollisionCache;

// src: PC_PDB_2019
struct hknpStreamContactJacobian
{
	unsigned char m_type;
	unsigned char m_flags;
	unsigned char m_numPoints;
	unsigned char m_frictionType;
	unsigned char m_modTypes;
	unsigned char m_manifoldType;
	unsigned char m_clipImpulseFraction;
	unsigned char m_padding0;
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	unsigned int m_solverVelIdA;
	unsigned int m_solverVelIdB;
	float m_clipMaxImpulse;
	unsigned int m_padding1;
	hkVector4f m_normal;
	hkPackedUnitVector<3> m_contactPlaneNormal;
	unsigned short m_padding2;
	hknpManifoldCollisionCache* m_manifoldCache;
};

// src: PC_PDB_2019
struct hknpStreamContactSolverTypes
{
	struct JacModHdr
	{
		unsigned int m_bodyFlags;
		unsigned char m_modTypes;
		unsigned char m_pad1[11];
	};

	struct JacModSurfaceVel
	{
		hkVector4f m_deltaRhs;
	};

	struct JacModInertiaFactor
	{
		hkHalf m_inertiaFactorA[4];
		hkHalf m_inertiaFactorB[4];
	};

	struct JacModMfoldData
	{
		unsigned int m_shapeKeyA;
		unsigned int m_shapeKeyB;
		unsigned int m_pad[2];
	};
};

// src: PC_PDB_2019
class __declspec(align(16)) hknpSolverVelocity
{
private:
	float m_linearVelocity[3];
	float m_angularVelocity[3];
	hkHalf m_invInertiaTensor[3];
	hkHalf m_invMassIntertia;

	__forceinline const hkVector4f* vector1() const { return (const hkVector4f*)this + 1; }

public:
	__forceinline const hkVector4f* linearVelocity() const { return (const hkVector4f*)this; }
	__forceinline hkVector4f* linearVelocity() { return (hkVector4f*)this; }

	__forceinline void getAngularVelocity(hkVector4f& angVelOut) const
	{
		angVelOut.load<4, HK_IO_NATIVE_ALIGNED>(m_angularVelocity);
		angVelOut.zeroComponent<3>();
	}

	__forceinline void getInvInertias(hkVector4f& invInertiasOut) const
	{
		hkHalf8Util::unpackSecond(*vector1(), invInertiasOut);
	}

	__forceinline void setVelocity(const hkVector4f& linVel, const hkVector4f& angVel)
	{
		hkVector4f angPerm;
		angPerm.setPermutation<hkVectorPermutation::YZXX>(angVel);
		linearVelocity()->setXYZ_W(linVel, angPerm);
		angPerm.store<2>(&m_angularVelocity[1]);
	}
};

// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h); PC_PDB_2019 (getEffMassSr, getRhsSr renames)
class hkp2AngJacobian
{
public:
	hkVector4f m_angular[2];

	__forceinline hkSimdFloat32 getEffMassSr() const { return m_angular[0].getComponent<3>(); }
	__forceinline const hkSimdFloat32 getRhsSr() const { return m_angular[1].getComponent<3>(); }
};

// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h); PC_PDB_2019 (getRhsSr, getUserValueSr renames)
class hkp1Lin2AngJacobian
{
public:
	hkVector4f m_linear0;
	hkVector4f m_angular[2];

	__forceinline const hkSimdFloat32 getRhsSr() const { return m_linear0.getComponent<3>(); }
	__forceinline hkSimdFloat32 getUserValueSr() const { return m_angular[1].getComponent<3>(); }
};

// src: PC_PDB_2019 0x1416ca400
namespace StreamContactSolver
{
	enum FrictionType
	{
		JH_NO_FRICTION = 0,
		JH_FRICTION_3D = 3,
		JH_FRICTION_3D_ITER = 4,
		JH_NUM_FRICTION_TYPES = 5
	};

	enum ModifierType
	{
		MODIFIER_NONE = 0x0,
		MODIFIER_MASSCHANGER = 0x1,
		MODIFIER_SURFACEVEL = 0x2,
		MODIFIER_FUNC_BEGIN = 0x4,
		MODIFIER_FUNC_POSTSOLVE = 0x4,
		MODIFIER_FUNC_CLIPPED = 0x8,
		MODIFIER_FUNC_TOI = 0x10,
		MODIFIER_MFOLD_DATA = 0x1c
	};

	enum JacHeaderFlags
	{
		JH_NO_FLAGS = 0x0,
		JH_IS_LINK_FLIPPED = 0x1,
		JH_CONVERGE = 0x2,
		JH_ENABLE_STICKY = 0x4,
		JH_SURFACE_VELOCITY_DIRTY = 0x8
	};

	struct JacAngular
	{
		hkVector4f m_angular[2];

		__forceinline hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
		__forceinline hkSimdFloat32 getRhs() const { return m_angular[1].getW(); }
	};

	struct Jac3dFriction
	{
		hkp1Lin2AngJacobian m_jacDir0;
		hkp1Lin2AngJacobian m_jacDir1;
		hkp2AngJacobian m_jacAng;
		float m_invJac01;
		float m_maxImpulse;
		float m_contactRadius;
		float m_iterativeFriction;
	};

	struct PairVelocities
	{
		hkVector4f m_angVelA;
		hkVector4f m_angVelB;
		hkVector4f m_linVelA;
		hkVector4f m_linVelB;
	};

	struct VelocityAccumulator : public PairVelocities
	{
		hkVector4f m_invMassA;
		hkVector4f m_invMassB;
		hknpSolverVelocity* m_velA;
		hknpSolverVelocity* m_velB;
		hkSimdFloat32 m_iterSumImpulses;

		template <bool ONE_BODY>
		__forceinline void read(const hknpStreamContactJacobian* header, hknpSolverVelocity** sv)
		{
			const int flipped = header->m_flags & JH_IS_LINK_FLIPPED;
			m_velA = &sv[flipped][header->m_solverVelIdA];
			m_velA->getAngularVelocity(m_angVelA);
			m_linVelA = *m_velA->linearVelocity();
			m_velA->getInvInertias(m_invMassA);
			if (!ONE_BODY)
			{
				m_velB = &sv[1 - flipped][header->m_solverVelIdB];
				m_velB->getAngularVelocity(m_angVelB);
				m_linVelB = *m_velB->linearVelocity();
				m_velB->getInvInertias(m_invMassB);
			}
			m_iterSumImpulses.setZero();
		}

		template <bool ONE_BODY>
		__forceinline void write(hknpSolverVelocity* velA, hknpSolverVelocity* velB)
		{
			velA->setVelocity(m_linVelA, m_angVelA);
			if (!ONE_BODY)
			{
				velB->setVelocity(m_linVelB, m_angVelB);
			}
		}

		template <bool ONE_BODY>
		__forceinline void write()
		{
			write<ONE_BODY>(m_velA, m_velB);
		}
	};

	struct SolveStateHdr
	{
		float frictionFraction;
		float firstNormalImpulse;

		__forceinline float* normalImpulse(int idx) { return &firstNormalImpulse + idx; }
	};

	struct ConvergeState
	{
		hkSimdFloat32 maxDv;

		__forceinline void reset() { maxDv.setZero(); }
		__forceinline void update(const hkSimdFloat32& dv) { maxDv.setMax(maxDv, dv); }
	};

	struct ImpulseClipper
	{
		hkSimdFloat32 maxImpulseThreshold;
		hkSimdFloat32 maxImpulseToAppply;
		float sumUnclipped;
		float sumClipped;
		unsigned int wasClipped;
		bool hasModifier;
		bool enableSticky;

		template <bool CLIP>
		__forceinline void init(const hknpStreamContactJacobian* header)
		{
			if (CLIP)
			{
				hasModifier = (header->m_modTypes & MODIFIER_FUNC_CLIPPED) != 0;
				sumClipped = 0.0f;
				wasClipped = 0;
				sumUnclipped = 0.0f;
				maxImpulseThreshold.load<1, HK_IO_NATIVE_ALIGNED>(&header->m_clipMaxImpulse);
				hkSimdFloat32 fraction;
				fraction.setFromUint8(header->m_clipImpulseFraction);
				fraction.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>());
				maxImpulseToAppply.setMul(fraction, maxImpulseThreshold);
			}
			enableSticky = (header->m_flags & JH_ENABLE_STICKY) != 0;
		}

		__forceinline void clipBelow(const hkSimdFloat32& impulseApplied, hkSimdFloat32& impulse) const
		{
			hkSimdFloat32 minImp;
			minImp.setZero();
			if (enableSticky)
			{
				minImp = -impulseApplied;
			}
			impulse.setMax(minImp, impulse);
		}

		__forceinline void clipAbove(hkSimdFloat32& impulse)
		{
			wasClipped |= impulse.isGreater(maxImpulseThreshold);
			hkSimdFloat32 suc; suc.load<1, HK_IO_NATIVE_ALIGNED>(&sumUnclipped);
			hkSimdFloat32 sc; sc.load<1, HK_IO_NATIVE_ALIGNED>(&sumClipped);
			suc.add(impulse);
			impulse.setSelect(impulse.greater(maxImpulseThreshold), maxImpulseToAppply, impulse);
			sc.add(impulse);
			suc.store<1, HK_IO_NATIVE_ALIGNED>(&sumUnclipped);
			sc.store<1, HK_IO_NATIVE_ALIGNED>(&sumClipped);
		}

		template <bool CLIP>
		__forceinline void clip(const hkSimdFloat32& impulseApplied, hkSimdFloat32& impulse)
		{
			clipBelow(impulseApplied, impulse);
			if (CLIP)
			{
				clipAbove(impulse);
			}
		}
	};

	struct Stats
	{
		int iter;
		unsigned int id;
		unsigned int solveJacCallCount;
		unsigned int manifoldCount;
		unsigned int contactPointCount;
		unsigned int contactPairPointCount;
		unsigned int solveSingleNoEarlyOutCount;
		unsigned int contiguousManifoldCount;
		unsigned int staticManifoldCount;
		unsigned int staticContactPointCount;
	};

	template <int I>
	__forceinline hkSimdFloat32 el(const hkVector4f& v) { return v.getComponent<I>(); }
	__forceinline hkSimdFloat32 el0(const hkVector4f& v) { return el<0>(v); }
	__forceinline hkSimdFloat32 el1(const hkVector4f& v) { return el<1>(v); }
	__forceinline hkSimdFloat32 el2(const hkVector4f& v) { return el<2>(v); }

	template <typename T>
	__forceinline T* byteOffset(const void* base, int offset)
	{
		return (T*)((char*)base + offset);
	}

	__forceinline int sizeoOfJacFriction(int frictionType)
	{
		return DAT_142dc0c58[frictionType];
	}

	__forceinline int sizeoOfUpToJacAng(int pointIdx)
	{
		return (int)sizeof(hknpStreamContactJacobian) + pointIdx * (int)sizeof(JacAngular);
	}

	__forceinline int sizeoOfUpToFriction(int numPoints)
	{
		return sizeoOfUpToJacAng(numPoints);
	}

	__forceinline int sizeoOfUpToFriction(const hknpStreamContactJacobian* jh)
	{
		return sizeoOfUpToFriction(jh->m_numPoints);
	}

	__forceinline int sizeoOfJacModData(unsigned char modTypes, int bodyFlags)
	{
		(void)bodyFlags;
		if (!modTypes)
		{
			return 0;
		}
		return (int)(sizeof(hknpStreamContactSolverTypes::JacModHdr)
			+ ((modTypes & MODIFIER_SURFACEVEL) ? sizeof(hknpStreamContactSolverTypes::JacModSurfaceVel) : 0)
			+ ((modTypes & MODIFIER_MASSCHANGER) ? sizeof(hknpStreamContactSolverTypes::JacModInertiaFactor) : 0)
			+ ((modTypes & MODIFIER_MFOLD_DATA) ? sizeof(hknpStreamContactSolverTypes::JacModMfoldData) : 0));
	}

	__forceinline int sizeoOfUpToModHdr(int numPoints, unsigned char frictionType)
	{
		return sizeoOfUpToFriction(numPoints) + sizeoOfJacFriction(frictionType);
	}

	__forceinline int sizeoOfUpToModHdr(const hknpStreamContactJacobian* jh)
	{
		return sizeoOfUpToModHdr(jh->m_numPoints, jh->m_frictionType);
	}

	__forceinline int sizeOf(int numPoints, unsigned char frictionType, unsigned char modTypes)
	{
		return sizeoOfUpToModHdr(numPoints, frictionType) + sizeoOfJacModData(modTypes, 0);
	}

	__forceinline int sizeOf(const hknpStreamContactJacobian* jh)
	{
		return sizeOf(jh->m_numPoints, jh->m_frictionType, jh->m_modTypes);
	}

	__forceinline int sizeoOfUpToSurfaceVel(const hknpStreamContactSolverTypes::JacModHdr* hdr)
	{
		return hdr->m_modTypes ? (int)sizeof(hknpStreamContactSolverTypes::JacModHdr) : 0;
	}

	__forceinline int sizeoOfUpToInertiaFactor(const hknpStreamContactSolverTypes::JacModHdr* hdr)
	{
		return sizeoOfUpToSurfaceVel(hdr) + (int)((hdr->m_modTypes & MODIFIER_SURFACEVEL) ? sizeof(hknpStreamContactSolverTypes::JacModSurfaceVel) : 0);
	}

	__forceinline hknpStreamContactSolverTypes::JacModHdr* getJacModHdr(const hknpStreamContactJacobian* jh)
	{
		return byteOffset<hknpStreamContactSolverTypes::JacModHdr>(jh, sizeoOfUpToModHdr(jh));
	}

	__forceinline hknpStreamContactSolverTypes::JacModSurfaceVel* getJacModSurfaceVel(const hknpStreamContactSolverTypes::JacModHdr* hdr)
	{
		return (hknpStreamContactSolverTypes::JacModSurfaceVel*)((char*)hdr + sizeoOfUpToSurfaceVel(hdr));
	}

	__forceinline hknpStreamContactSolverTypes::JacModInertiaFactor* getJacModInertiaFactor(const hknpStreamContactSolverTypes::JacModHdr* hdr)
	{
		return byteOffset<hknpStreamContactSolverTypes::JacModInertiaFactor>(hdr, sizeoOfUpToInertiaFactor(hdr));
	}

	template <bool ONE_BODY>
	__forceinline void modify(const hknpStreamContactJacobian* header, VelocityAccumulator* accum)
	{
		if (header->m_modTypes & MODIFIER_MASSCHANGER)
		{
			const hknpStreamContactSolverTypes::JacModHdr* jmh = getJacModHdr(header);
			const hknpStreamContactSolverTypes::JacModInertiaFactor* jmif = getJacModInertiaFactor(jmh);
			hkVector4f inertiaFactorA;
			inertiaFactorA.load<4>(jmif->m_inertiaFactorA);
			accum->m_invMassA.mul(inertiaFactorA);
			if (!ONE_BODY)
			{
				inertiaFactorA.load<4>(jmif->m_inertiaFactorB);
				accum->m_invMassB.mul(inertiaFactorA);
			}
		}
	}

	// Q14: the normal and the four velocities are taken by value (copies); taken by const reference the whole
	// function gets other saved-register seats and the converge loop keeps the normal in a register.
	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 calcNormalVelDiff(
		const hkVector4f& normal,
		const JacAngular* aj,
		const hkVector4f& linVelA,
		hkVector4f angVelA,
		const hkVector4f& linVelB,
		hkVector4f angVelB)
	{
		hkVector4f c;
		if (ONE_BODY)
		{
			c = linVelA;
		}
		else
		{
			c.setSub(linVelA, linVelB);
		}
		c.mul(normal);
		hkVector4f b; b.setMul(aj->m_angular[1], angVelB);
		hkVector4f a; a.setMul(aj->m_angular[0], angVelA);
		a.setAdd(a, b);
		a.add(c);
		return a.horizontalAdd<3>();
	}

	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 calcNormalVelDiff(
		const hknpStreamContactJacobian* header,
		const JacAngular* aj,
		VelocityAccumulator& accum)
	{
		hkSimdFloat32 vel = calcNormalVelDiff<ONE_BODY>(header->m_normal, aj, accum.m_linVelA, accum.m_angVelA, accum.m_linVelB, accum.m_angVelB);
		return aj->getRhs() - vel;
	}

	template <bool CLIP>
	__forceinline void clipAndStoreImpulseImpl0(ImpulseClipper& clipper, hkSimdFloat32& impulse, float* impulseAppliedPtr)
	{
		hkSimdFloat32 prevImpulse;
		prevImpulse.load<1, HK_IO_NATIVE_ALIGNED>(impulseAppliedPtr);
		clipper.clip<CLIP>(prevImpulse, impulse);
		hkSimdFloat32 impulseApplied = prevImpulse; impulseApplied.add(impulse);
		impulseApplied.store<1>(impulseAppliedPtr);
	}

	template <bool CLIP>
	__forceinline void clipAndStoreImpulse(ImpulseClipper& clipper, hkSimdFloat32& impulse, float* impulseAppliedPtr)
	{
		clipAndStoreImpulseImpl0<CLIP>(clipper, impulse, impulseAppliedPtr);
	}

	template <bool ONE_BODY>
	__forceinline void applyImpulseBroadscast(
		const hkSimdFloat32& impulse,
		const hkVector4f& normal,
		const hkVector4f& angularA,
		const hkVector4f& angularB,
		VelocityAccumulator& accum)
	{
		hkVector4f impA = accum.m_invMassA; impA.mul(impulse);
		hkVector4f impB;
		if (!ONE_BODY)
		{
			impB = accum.m_invMassB; impB.mul(impulse);
		}
		accum.m_linVelA.addMul(impA.getW(), normal);
		if (!ONE_BODY)
		{
			accum.m_linVelB.subMul(impB.getW(), normal);
		}
		impA.mul(angularA); accum.m_angVelA.add(impA);
		if (!ONE_BODY)
		{
			impB.mul(angularB); accum.m_angVelB.add(impB);
		}
		accum.m_iterSumImpulses.add(impulse);
	}

	// Q14: same maths as calcNormalVelDiff, different by-value parameters; see PassHelpers.
	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 calcNormalVelDiffConverge(
		hkVector4f normal,
		const JacAngular* aj,
		hkVector4f linVelA,
		const hkVector4f& angVelA,
		const hkVector4f& linVelB,
		hkVector4f angVelB)
	{
		hkVector4f c;
		if (ONE_BODY)
		{
			c = linVelA;
		}
		else
		{
			c.setSub(linVelA, linVelB);
		}
		c.mul(normal);
		hkVector4f a; a.setMul(aj->m_angular[0], angVelA);
		if (!ONE_BODY)
		{
			hkVector4f b; b.setMul(aj->m_angular[1], angVelB);
			a.add(b);
		}
		a.add(c);
		return a.horizontalAdd<3>();
	}
	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 calcNormalVelDiffConverge(
		const hknpStreamContactJacobian* header,
		const JacAngular* aj,
		VelocityAccumulator& accum)
	{
		hkSimdFloat32 vel = calcNormalVelDiffConverge<ONE_BODY>(header->m_normal, aj, accum.m_linVelA, accum.m_angVelA, accum.m_linVelB, accum.m_angVelB);
		return aj->getRhs() - vel;
	}

	// Q14: PassHelpers only selects between two forms of the same helper (calcNormalVelDiff and its Converge twin, same maths).
	// The original most likely has one shared helper; with one form for both passes, operand order differs in one of the loops.
	template <bool CONVERGE>
	struct PassHelpers;

	template <>
	struct PassHelpers<false>
	{
		template <bool ONE_BODY>
		static __forceinline hkSimdFloat32 velDiff(const hknpStreamContactJacobian* header, const JacAngular* aj, VelocityAccumulator& accum)
		{
			return calcNormalVelDiff<ONE_BODY>(header, aj, accum);
		}

		template <bool ONE_BODY>
		static __forceinline void apply(const hkSimdFloat32& impulse, const hknpStreamContactJacobian* header, const JacAngular* aj, VelocityAccumulator& accum)
		{
			applyImpulseBroadscast<ONE_BODY>(impulse, header->m_normal, aj->m_angular[0], aj->m_angular[1], accum);
		}
	};

	template <>
	struct PassHelpers<true>
	{
		template <bool ONE_BODY>
		static __forceinline hkSimdFloat32 velDiff(const hknpStreamContactJacobian* header, const JacAngular* aj, VelocityAccumulator& accum)
		{
			return calcNormalVelDiffConverge<ONE_BODY>(header, aj, accum);
		}

		template <bool ONE_BODY>
		static __forceinline void apply(const hkSimdFloat32& impulse, const hknpStreamContactJacobian* header, const JacAngular* aj, VelocityAccumulator& accum)
		{
			applyImpulseBroadscast<ONE_BODY>(impulse, header->m_normal, aj->m_angular[0], aj->m_angular[1], accum);
		}
	};

	template <bool ONE_BODY, bool D, bool CLIP, bool CONVERGE>
	__forceinline void solveNormal(
		const hknpStreamContactJacobian* header,
		const JacAngular* aj,
		int pi,
		VelocityAccumulator& accum,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		ConvergeState& converge,
		Stats& stats)
	{
		(void)stats;
		hkSimdFloat32 dv = PassHelpers<CONVERGE>::template velDiff<ONE_BODY>(header, aj, accum);
		if (CONVERGE)
		{
			converge.update(dv);
		}
		if (!D)
		{
			hkSimdFloat32 impulse = dv * aj->getEffMass();
			clipAndStoreImpulse<CLIP>(clipper, impulse, state->normalImpulse(pi));
			applyImpulseBroadscast<ONE_BODY>(impulse, header->m_normal, aj->m_angular[0], aj->m_angular[1], accum);
			return;
		}
		hkSimdFloat32 checkdv; checkdv.load<1, HK_IO_NATIVE_ALIGNED>(state->normalImpulse(pi)); checkdv.setMax(checkdv, dv);
		if (!checkdv.isLessEqualZero())
		{
		hkSimdFloat32 impulse = dv * aj->getEffMass();
		clipAndStoreImpulse<CLIP>(clipper, impulse, state->normalImpulse(pi));
		applyImpulseBroadscast<ONE_BODY>(impulse, header->m_normal, aj->m_angular[0], aj->m_angular[1], accum);
		}
	}

	template <bool ONE_BODY, bool A, bool D, bool CLIP, bool CONVERGE>
	__forceinline void solveNormals(
		hknpCsUint8Reader& reader,
		const hknpStreamContactJacobian* header,
		VelocityAccumulator& accum,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		ConvergeState& converge,
		Stats& stats)
	{
		(void)reader;
		const JacAngular* aj = (const JacAngular*)(header + 1);
		for (int pi = 0; pi < header->m_numPoints; ++pi)
		{
			solveNormal<ONE_BODY, D, CLIP, CONVERGE>(header, aj++, pi, accum, clipper, state, converge, stats);
		}
	}


	// src: PC_PDB_2019 0x1416cf310, 0x1416cefb0, 0x1416cfb80
	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 calcPairDependency(
		const hkVector4f& angA0,
		const hkVector4f& angA1,
		const hkVector4f& invMassA,
		const hkVector4f& angB0,
		const hkVector4f& angB1,
		const hkVector4f& invMassB)
	{
		hkVector4f va; va.setMul(angA0, angA1);
		va.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
		hkSimdFloat32 dep = va.dot<4>(invMassA);
		if (!ONE_BODY)
		{
			va.setMul(angB0, angB1);
			va.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
			dep.add(va.dot<4>(invMassB));
		}
		return dep;
	}

	template <bool ONE_BODY, bool D, bool CLIP, bool CONVERGE>
	__forceinline void solvePairNormal(
		const hknpStreamContactJacobian* header,
		const JacAngular* aj0,
		int pi,
		VelocityAccumulator& accum,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		ConvergeState& converge,
		Stats& stats)
	{
		(void)stats;
		hkSimdFloat32 dv0 = calcNormalVelDiff<ONE_BODY>(header, &aj0[0], accum);
		if (CONVERGE) { converge.update(dv0); }
		hkSimdFloat32 dv1 = calcNormalVelDiff<ONE_BODY>(header, &aj0[1], accum);
		if (CONVERGE) { converge.update(dv1); }
		hkSimdFloat32 impulse0 = dv0 * aj0[0].getEffMass();
		clipAndStoreImpulse<CLIP>(clipper, impulse0, state->normalImpulse(pi));
		applyImpulseBroadscast<ONE_BODY>(impulse0, header->m_normal, aj0[0].m_angular[0], aj0[0].m_angular[1], accum);
		dv1.subMul(calcPairDependency<ONE_BODY>(aj0[0].m_angular[0], aj0[1].m_angular[0], accum.m_invMassA, aj0[0].m_angular[1], aj0[1].m_angular[1], accum.m_invMassB), impulse0);
		hkSimdFloat32 checkdv1; checkdv1.load<1, HK_IO_NATIVE_ALIGNED>(state->normalImpulse(pi + 1));
		checkdv1.setMax(checkdv1, dv1);
		if (checkdv1.isLessEqualZero()) { return; }
		hkSimdFloat32 impulse1 = dv1 * aj0[1].getEffMass();
		clipAndStoreImpulse<CLIP>(clipper, impulse1, state->normalImpulse(pi + 1));
		applyImpulseBroadscast<ONE_BODY>(impulse1, header->m_normal, aj0[1].m_angular[0], aj0[1].m_angular[1], accum);
	}

	template <bool ONE_BODY, bool D, bool CLIP, bool CONVERGE>
	__forceinline void solvePairNormals(
		hknpCsUint8Reader& reader,
		const hknpStreamContactJacobian* header,
		VelocityAccumulator& accum,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		ConvergeState& converge,
		Stats& stats)
	{
		(void)reader;
		const JacAngular* aj0 = (const JacAngular*)(header + 1);
		for (int pi = 0; pi < header->m_numPoints; pi += 2, aj0 += 2)
		{
			solvePairNormal<ONE_BODY, D, CLIP, CONVERGE>(header, aj0, pi, accum, clipper, state, converge, stats);
		}
	}

	template <bool A, bool ONE_BODY, bool USE_PAIR, bool D, bool CLIP, bool CONVERGE>
	__forceinline void solveContactNormals(
		hknpCsUint8Reader& reader,
		const hknpStreamContactJacobian* header,
		VelocityAccumulator& accum,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		ConvergeState& converge,
		Stats& stats)
	{
		if (USE_PAIR)
		{
			solvePairNormals<ONE_BODY, D, CLIP, CONVERGE>(reader, header, accum, clipper, state, converge, stats);
		}
		else
		{
		const JacAngular* aj = (const JacAngular*)(header + 1);
		for (int pi = 0; pi < header->m_numPoints; ++pi)
		{
			solveNormal<ONE_BODY, D, CLIP, CONVERGE>(header, aj++, pi, accum, clipper, state, converge, stats);
		}
		}
	}

	template <bool A, bool ONE_BODY, bool USE_PAIR, bool D, bool CLIP>
	__forceinline void solveContactNormalsConverge(
		hknpCsUint8Reader& reader,
		const hknpStreamContactJacobian* header,
		VelocityAccumulator& accum,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		ConvergeState& converge,
		Stats& stats)
	{
		converge.reset();
		int z = 0;
		do
		{
			solveContactNormals<A, ONE_BODY, USE_PAIR, D, CLIP, true>(reader, header, accum, clipper, state, converge, stats);
			++z;
		} while (z < 16 && converge.maxDv >= hkSimdFloat32::getConstant<HK_QUADREAL_1>());
	}

	template <bool ONE_BODY>
	__forceinline void applyImpulse(
		hkSimdFloat32 impulse,
		const hkVector4f& linear,
		const hkVector4f* angular,
		hkVector4f& linVelA,
		hkVector4f& angVelA,
		const hkVector4f& invMassA,
		hkVector4f& linVelB,
		hkVector4f& angVelB,
		const hkVector4f& invMassB)
	{
		hkVector4f linfA; linfA.setMul(invMassA.getComponent<3>(), linear);
		hkVector4f linfB;
		if (!ONE_BODY) { linfB.setMul(invMassB.getComponent<3>(), linear); }
		hkVector4f angfA; angfA.setMul(invMassA, angular[0]);
		hkVector4f angfB;
		if (!ONE_BODY) { angfB.setMul(invMassB, angular[1]); }
		linVelA.addMul(linfA, impulse);
		if (!ONE_BODY) { linVelB.subMul(linfB, impulse); }
		angVelA.addMul(impulse, angfA);
		if (!ONE_BODY) { angVelB.addMul(angfB, impulse); }
	}

	template <bool ONE_BODY>
	__forceinline void applyAngularImpulse(
		const hkSimdFloat32& impulse,
		const hkVector4f& angularA,
		hkVector4f angularB,
		VelocityAccumulator& accum)
	{
		hkVector4f angfA; angfA = accum.m_invMassA; angfA.mul(angularA);
		hkVector4f angfB;
		if (!ONE_BODY) { angfB = accum.m_invMassB; angfB.mul(angularB); }
		accum.m_angVelA.addMul(angfA, impulse);
		if (!ONE_BODY) { accum.m_angVelB.addMul(angfB, impulse); }
	}

	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 getLinProjVel(
		const hkp1Lin2AngJacobian& jac,
		hkVector4f velAminusB,
		const hkVector4f& angVelA,
		const hkVector4f& angVelB,
		const hkSimdFloat32& rhs)
	{
		hkVector4f c; c.setMul(jac.m_linear0, velAminusB);
		hkVector4f b;
		if (!ONE_BODY) { b.setMul(jac.m_angular[1], angVelB); }
		hkVector4f a; a.setMul(jac.m_angular[0], angVelA);
		if (!ONE_BODY) { b.add(a); }
		else { b = a; }
		b.add(c);
		hkSimdFloat32 vel = rhs - b.horizontalAdd<3>();
		return vel;
	}

	// Q14: angVelB taken by value, angVelA by const reference (decides which product the friction code copies).
	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 getAngProjVel(
		const hknpSolverStep& step,
		const hkVector4f& angularA,
		hkVector4f angularB,
		const hkVector4f& angVelA,
		const hkVector4f& angVelB,
		const hkSimdFloat32& rhs)
	{
		(void)step;
		hkVector4f a; a.setMul(angVelA, angularA);
		if (!ONE_BODY)
		{
			hkVector4f b; b.setMul(angVelB, angularB);
			a.add(b);
		}
		hkSimdFloat32 vel = rhs - a.horizontalAdd<3>();
		return vel;
	}

	template <bool ONE_BODY>
	__forceinline void calc3dFrictionVelDiffs(
		const hknpSolverStep& step,
		const hknpStreamContactJacobian* jh,
		const Jac3dFriction* jf,
		VelocityAccumulator& accum,
		hkSimdFloat32& dv0,
		hkSimdFloat32& dv1,
		hkSimdFloat32& dva)
	{
		hkVector4f velAminusB;
		if (ONE_BODY) { velAminusB = accum.m_linVelA; }
		else { velAminusB.setSub(accum.m_linVelA, accum.m_linVelB); }
		if (jh->m_modTypes & MODIFIER_SURFACEVEL)
		{
			const hknpStreamContactSolverTypes::JacModSurfaceVel* sv = (getJacModSurfaceVel)(getJacModHdr(jh));
			// Q14: each rhs is formed right before its own projected velocity, so m_deltaRhs is re-read after each store.
			hkSimdFloat32 rhs0; rhs0.setAddMul(jf->m_jacDir0.getRhsSr(), el0(sv->m_deltaRhs), step.m_intregratePositionFactor);
			dv0 = getLinProjVel<ONE_BODY>(jf->m_jacDir0, velAminusB, accum.m_angVelA, accum.m_angVelB, rhs0);
			hkSimdFloat32 rhs1; rhs1.setAddMul(jf->m_jacDir1.getRhsSr(), el1(sv->m_deltaRhs), step.m_intregratePositionFactor);
			dv1 = getLinProjVel<ONE_BODY>(jf->m_jacDir1, velAminusB, accum.m_angVelA, accum.m_angVelB, rhs1);
			hkSimdFloat32 rhsa; rhsa.setAddMul(jf->m_jacAng.getRhsSr(), el2(sv->m_deltaRhs), step.m_intregratePositionFactor);
			dva = getAngProjVel<ONE_BODY>(step, jf->m_jacAng.m_angular[0], jf->m_jacAng.m_angular[1], accum.m_angVelA, accum.m_angVelB, rhsa);
		}
		else
		{
			hkSimdFloat32 rhs0 = jf->m_jacDir0.getRhsSr();
			hkSimdFloat32 rhs1 = jf->m_jacDir1.getRhsSr();
			dv0 = getLinProjVel<ONE_BODY>(jf->m_jacDir0, velAminusB, accum.m_angVelA, accum.m_angVelB, rhs0);
			dv1 = getLinProjVel<ONE_BODY>(jf->m_jacDir1, velAminusB, accum.m_angVelA, accum.m_angVelB, rhs1);
			dva = getAngProjVel<ONE_BODY>(step, jf->m_jacAng.m_angular[0], jf->m_jacAng.m_angular[1], accum.m_angVelA, accum.m_angVelB, jf->m_jacAng.getRhsSr());
		}
	}

	template <bool ONE_BODY>
	__forceinline void solve3dFrictionOrig(
		const hknpSolverStep& step,
		const hknpStreamContactJacobian* jh,
		const Jac3dFriction* jf,
		const hkSimdFloat32& maxImpulse,
		VelocityAccumulator& accum,
		SolveStateHdr* state)
	{
		hkSimdFloat32 dv0, dv1, dva;
		calc3dFrictionVelDiffs<ONE_BODY>(step, jh, jf, accum, dv0, dv1, dva);

		hkSimdFloat32 invJac01; invJac01.load<1>(&jf->m_invJac01);
		hkSimdFloat32 angularImp = jf->m_jacAng.getEffMassSr() * dva;

		hkSimdFloat32 imp0 = jf->m_jacDir0.getUserValueSr() * dv0 + invJac01 * dv1;
		hkSimdFloat32 imp1 = jf->m_jacDir1.getUserValueSr() * dv1 + invJac01 * dv0;

		hkSimdFloat32 maxSquared; maxSquared.setMul(maxImpulse, maxImpulse);
		hkSimdFloat32 sumSqrLinFrictionImpulses; sumSqrLinFrictionImpulses.setMul(imp0, imp0); sumSqrLinFrictionImpulses.addMul(imp1, imp1);
		hkSimdFloat32 impSquared = sumSqrLinFrictionImpulses; impSquared.addMul(angularImp, angularImp);

		if (impSquared.isGreater(maxSquared))
		{
			if (maxSquared.isEqualZero())
			{
				state->frictionFraction = 0.0f;
				return;
			}

			hkSimdFloat32 frictionRadius; frictionRadius.load<1>(&jf->m_contactRadius);
			hkSimdFloat32 angVel = dva * frictionRadius;
			hkSimdFloat32 linVelSqr = dv0 * dv0 + dv1 * dv1;
			hkSimdFloat32 angVelSqr = angVel * angVel;
			linVelSqr.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());

			hkSimdFloat32 relLinFrictionImportance;
			relLinFrictionImportance.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(linVelSqr, angVelSqr);
			relLinFrictionImportance.setMin(relLinFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
			relLinFrictionImportance.setMax(relLinFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());

			hkSimdFloat32 invLen = sumSqrLinFrictionImpulses.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_IGNORE>();

			hkSimdFloat32 relAngFrictionImportance = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - relLinFrictionImportance;
			relAngFrictionImportance.setMax(relAngFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());

			hkSimdFloat32 maxLinFriction; maxLinFriction.setMul(relLinFrictionImportance, maxImpulse);
			hkSimdFloat32 maxAngFriction; maxAngFriction.setMul(relAngFrictionImportance, maxImpulse);

			hkSimdFloat32 linFrictionMultiplier = maxLinFriction * invLen;
			linFrictionMultiplier.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), linFrictionMultiplier);

			hkSimdFloat32 angFrictionImpulse; angFrictionImpulse.setAbs(angularImp);
			hkSimdFloat32 angFrictionMultiplier;
			angFrictionMultiplier.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(maxAngFriction, angFrictionImpulse);
			angFrictionMultiplier.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), angFrictionMultiplier);

			imp0 = imp0 * linFrictionMultiplier;
			imp1 = imp1 * linFrictionMultiplier;
			angularImp = angularImp * angFrictionMultiplier;

			if (step.isLastIteration())
			{
				hkSimdFloat32 minMultiplier; minMultiplier.setMin(linFrictionMultiplier, angFrictionMultiplier);
				minMultiplier.mul(hkSimdFloat32::getConstant<HK_QUADREAL_15>());
				hkSimdFloat32 maxMultiplier; maxMultiplier.setMax(linFrictionMultiplier, angFrictionMultiplier);
				hkSimdFloat32 multiplier; multiplier.setMin(minMultiplier, maxMultiplier);
				multiplier.store<1>(&state->frictionFraction);
			}
		}
		else
		{
			state->frictionFraction = 1.0f;
		}

		hkSimdFloat32 contactRadius; contactRadius.load<1>(&jf->m_contactRadius);
		applyImpulse<ONE_BODY>(imp0, jf->m_jacDir0.m_linear0, jf->m_jacDir0.m_angular, accum.m_linVelA, accum.m_angVelA, accum.m_invMassA, accum.m_linVelB, accum.m_angVelB, accum.m_invMassB);
		applyImpulse<ONE_BODY>(imp1, jf->m_jacDir1.m_linear0, jf->m_jacDir1.m_angular, accum.m_linVelA, accum.m_angVelA, accum.m_invMassA, accum.m_linVelB, accum.m_angVelB, accum.m_invMassB);
		angularImp.mul(contactRadius);
		applyAngularImpulse<ONE_BODY>(angularImp, jf->m_jacAng.m_angular[0], jf->m_jacAng.m_angular[1], accum);
	}

	template <bool ONE_BODY>
	__forceinline void solve3dFriction(
		const hknpSolverStep& step,
		const hknpStreamContactJacobian* jh,
		const Jac3dFriction* jf,
		VelocityAccumulator& accum,
		SolveStateHdr* state)
	{
		hkSimdFloat32 maxImpulse;
		if (jh->m_frictionType == JH_FRICTION_3D_ITER)
		{
			hkSimdFloat32 iterFrict; iterFrict.load<1>(&jf->m_iterativeFriction);
			maxImpulse.setMul(iterFrict, accum.m_iterSumImpulses);
		}
		else
		{
			maxImpulse.load<1>(&jf->m_maxImpulse);
		}
		solve3dFrictionOrig<ONE_BODY>(step, jh, jf, maxImpulse, accum, state);
	}

	// src: PC_PDB_2019 0x1416cb420
	template <int A, int ONE_BODY, int C, int D, int CLIP>
	void solveContact(
		const hknpSolverStep& step,
		hknpCsUint8Reader& reader,
		const hknpStreamContactJacobian* header,
		hknpSolverVelocity** const sv,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		Stats& stats)
	{
		(void)stats;
		clipper.init<(CLIP != 0)>(header);
		VelocityAccumulator accum;
		accum.read<(ONE_BODY != 0)>(header, sv);
		modify<(ONE_BODY != 0)>(header, &accum);
		ConvergeState converge;
		solveContactNormals<(A != 0), (ONE_BODY != 0), (C != 0), (D != 0), (CLIP != 0), false>(reader, header, accum, clipper, state, converge, stats);
		if (header->m_frictionType != JH_NO_FRICTION)
		{
			solve3dFriction<(ONE_BODY != 0)>(step, header, byteOffset<const Jac3dFriction>(header, sizeoOfUpToFriction(header)), accum, state);
		}
		if (header->m_flags & JH_CONVERGE)
		{
			solveContactNormalsConverge<(A != 0), (ONE_BODY != 0), (C != 0), (D != 0), (CLIP != 0)>(reader, header, accum, clipper, state, converge, stats);
		}
		accum.write<(ONE_BODY != 0)>();
		reader.advanceAndAccessNext<hknpStreamContactJacobian>(sizeOf(header));
	}
	template void solveContact<1, 0, 0, 1, 1>(const hknpSolverStep&, hknpCsUint8Reader&, const hknpStreamContactJacobian*, hknpSolverVelocity** const, ImpulseClipper&, SolveStateHdr*, Stats&);
}
}   // namespace f4m_1416cb420
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
