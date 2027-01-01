#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include "hknpSolverInfo.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x14190f240
// hknpCollision2DFastProcessUtil::collideWithInteriorTriangle   hknpcollision2dfastprocessutil.cpp:184
namespace f4m_14190f250 {
// src: PC_PDB_2019 0x14190f250 and 0x141908560 (collision types and shared helpers)

#ifndef HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS   // src: Havok 2014.1.0 SDK (HK_DISABLE_MATH_CONSTRUCTORS)
#endif
// src: PC_PDB_2019 hknpCollision2DFastProcessUtil.obj
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

class hknpShapeSignals;

struct hknpShapeType
{
    enum Enum : int;
};

template<class T0> class hkBlockStream;
template<class T0> class hknpGrid;
class hkBlockStreamAllocator;
namespace hkBlockStreamBase
{
    struct Block;
}

class hkBlockStreamCommandWriter;
class hkCommand;
class hkRefCountedProperties;
class hkThreadLocalBlockStreamAllocator;
namespace hkcdGsk
{
    struct Cache;
    struct GetClosestPointInput;
    struct GetClosestPointOutput;
}
class hknpBody;
struct hknpBodyIdBaseDiscriminant;
class hknpBodyQuality;
struct hknpBodyQualityIdBaseDiscriminant;
struct hknpCdBody;
struct hknpCdBodyBase;
class hknpCollisionDetector;
class hknpCollisionFilter;
class hknpCommandGrid;
class hknpConstraintSolver;
struct hknpCsContactJacInjector;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
struct hknpGskCollisionCache;
struct hknpIdxRange;
struct hknpManifold;
struct hknpManifoldCollisionCache;
class hknpMaterial;
struct hknpMaterialIdBaseDiscriminant;
class hknpModifier;
class hknpModifierManager;
class hknpModifierSharedData;
class hknpMotion;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionProperties;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpShapeTagCodec;
class hknpSimulationThreadContext;
struct hknpSolverIdDiscriminant;
class hknpSolverStepInfo;
class hknpSpaceSplitter;
struct hknpSpaceSplitterData;
class hknpSurfaceVelocity;
class hknpTriangleShape;
class hknpWeldingModifier;
class hknpWorld;

namespace hkcdGsk
{
    // src: Havok 2014.1.0 SDK (hkcdGskData.h)
    enum GetClosestPointStatus
    {
        STATUS_OK_NOT_PENTRATING = 0,
        STATUS_OK_PENETRATING = 1,
        STATUS_PD_HEURISTIC_SAMPLING,
        STATUS_PD_OUT_OF_MEMORY,
        STATUS_OK_FLAG,
        STATUS_PD_DISTANCE_TOO_BIG,
        STATUS_PENETRATING,
        STATUS_PD_UNSOLVABLE
    };
}

class hknpCollision2DFastProcessUtil
{
public:
    static int collideWithInteriorTriangle(const hknpSimulationThreadContext& tl,
        const hknpModifierSharedData& sharedData, const hkTransformf& aTb, hkUint32 delayProcessCallback,
        const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB, hknpGskCollisionCache* __restrict cache,
        hknpGskCollisionCache* __restrict cacheOnPpu, hknpManifold* __restrict manifoldOut);
};

namespace hkBlockStreamBase
{
    class Stream
    {
    public:
        hkBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
        Stream* m_blockStreamPpu;
        hkBool m_partiallyFreed;
        hkBool m_zeroNewBlocks;
        hkBool m_isLocked;
        hkBool m_spuWronglySentConsumedBlockStreamBack;
        hkInplaceArrayAligned16<Block*, 24, hkContainerHeapAllocator> m_blocks;
    };
}

template<> class hkBlockStream<hkCommand> : public hkBlockStreamBase::Stream
{
};

namespace hkBlockStreamBase
{
    class Range
    {
    public:
        // src: Havok 2014.1 SDK hkBlockStreamBaseRange.h:66 HK_ALIGN16
        __declspec(align(16)) Block* m_startBlock;
        hkUint16 m_startByteLocation;
        hkUint16 m_startBlockNumElements;
        int m_numElements;
    };

    class LinkedRange : public Range
    {
    public:
        LinkedRange* m_next;
    };
}

struct hknpContactSolverType
{
    enum Enum : int;
};

class hknpInplaceTriangleShape
{
public:
    // src: PC_PDB_2019 hknpSimulationThreadContext triangle prototypes at 0x50 and 0x140
    __declspec(align(16)) hkUint8 m_buffer[240];
};

class hknpSimulationThreadContext
{
public:
    hkPadSpu<hknpWorld *> m_world;
    hkPadSpu<hknpBodyQuality const *> m_qualities;
    hkPadSpu<hkUint32> m_numQualities;
    hkPadSpu<hknpMaterial const *> m_materials;
    hkPadSpu<hkUint32> m_numMaterials;
    hkPadSpu<hknpMotionProperties const *> m_motionProperties;
    hkPadSpu<hknpModifierManager *> m_modifierManager;
    hkPadSpu<hknpShapeTagCodec const *> m_shapeTagCodec;
    hknpContactSolverType::Enum m_contactSolverType;
    hknpInplaceTriangleShape m_triangleShapePrototype0;
    hknpInplaceTriangleShape m_triangleShapePrototype1;
    hkPadSpu<hknpTriangleShape *> m_triangleShapePrototypes[2];
    hkPadSpu<hknpDeactivationThreadData *> m_deactivationData;
    hkPadSpu<hknpSolverStepInfo *> m_solverStepInfo;
    hkPadSpu<hknpDeactivationStepInfo *> m_deactivationStepInfo;
    hkPadSpu<hknpGrid<hknpIdxRange> *> m_cellIdxToGlobalSolverId;
    hkPadSpu<hknpSpaceSplitterData *> m_spaceSplitterData;
    hkPadSpu<bool> m_useHeapMemoryForJacobians;
    hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_tempAllocator;
    hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_heapAllocator;
    hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_jacobianAllocator;
    hknpCsContactJacInjector* m_jacInjectors[3];
    hkBlockStream<hkCommand> m_commandBlockStream;
    hkPadSpu<hkBlockStreamCommandWriter *> m_commandWriter;
    hkPadSpu<hknpCommandGrid *> m_commandGrid;
    hkBlockStreamBase::LinkedRange m_currentGridEntryRange;
    int m_currentGridEntryDebug;
};

struct hknpBodyId : public hkHandle<hkUint32,2147483647,hknpBodyIdBaseDiscriminant>
{
};

struct hknpMotionId : public hkHandle<hkUint32,2147483647,hknpMotionIdBaseDiscriminant>
{
};

class hknpBodyQuality
{
public:
    enum FlagsEnum
    {
        DROP_MANIFOLD_CACHE = 0x1,
        ENABLE_NEIGHBOR_WELDING = 0x80,
        ENABLE_MOTION_WELDING = 0x100,
        ENABLE_TRIANGLE_WELDING = 0x200,
        ANY_WELDING = 0x380
    };
    int m_priority;
    hkFlags<FlagsEnum,hkUint32> m_supportedFlags;
    hkFlags<FlagsEnum,hkUint32> m_requestedFlags;
    float m_contactCachingRelativeMovementThreshold;
    // src: PC_PDB_2019 0x141786560
    static const hknpBodyQuality* combineBodyQualities(const hknpBodyQuality* qA,
        const hknpBodyQuality* qB, hkFlags<FlagsEnum, hkUint32>* flagsOut)
    {
        if (qA->m_priority >= qB->m_priority)
        {
            flagsOut->setAll(qB->m_supportedFlags.get() & qA->m_requestedFlags.get());
            return qA;
        }
        else
        {
            flagsOut->setAll(qB->m_requestedFlags.get() & qA->m_supportedFlags.get());
            return qB;
        }
    }
};

struct hknpCollisionFlags : public hkFlags<void,int>
{
    // src: PC_PDB_2019 (hknpcollisionflags.h:156)
    hknpCollisionFlags() {}
    explicit hknpCollisionFlags(const int& f) : hkFlags<void,int>(f) {}
};

class hknpMaterial
{
public:
    enum CombinePolicy : int;
    enum MassChangerCategory : int;
    enum TriggerType : int;
    hkStringPtr m_name;
    hkUint32 m_isExclusive;
    hknpCollisionFlags m_flags;
    hkEnum<TriggerType,hkUint8> m_triggerType;
    hkUFloat8 m_triggerManifoldTolerance;
    hkHalf m_dynamicFriction;
    hkHalf m_staticFriction;
    hkHalf m_restitution;
    hkEnum<CombinePolicy,hkUint8> m_frictionCombinePolicy;
    hkEnum<CombinePolicy,hkUint8> m_restitutionCombinePolicy;
    hkHalf m_weldingTolerance;
    float m_maxContactImpulse;
    float m_fractionOfClippedImpulseToApply;
    hkEnum<MassChangerCategory,hkUint8> m_massChangerCategory;
    hkHalf m_massChangerHeavyObjectFactor;
    hkHalf m_softContactForceFactor;
    hkHalf m_softContactDampFactor;
    hkUFloat8 m_softContactSeperationVelocity;
    hknpSurfaceVelocity* m_surfaceVelocity;
    hkHalf m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance;
    hkUint64 m_userData;
    hkBool m_isShared;
};

class hknpMotionProperties
{
public:
    enum FlagsEnum : int;
    hkUint32 m_isExclusive;
    hkFlags<FlagsEnum,hkUint32> m_flags;
    float m_gravityFactor;
    float m_timeFactor;
    float m_maxLinearSpeed;
    float m_maxAngularSpeed;
    float m_linearDamping;
    float m_angularDamping;
    float m_solverStabilizationSpeedThreshold;
    float m_solverStabilizationSpeedReduction;
    float m_maxDistSqrd;
    float m_maxRotSqrd;
    float m_invBlockSize;
    short m_pathingUpperThreshold;
    short m_pathingLowerThreshold;
    hkUint8 m_numDeactivationFrequencyPasses;
    hkUint8 m_deactivationVelocityScaleSquare;
    hkUint8 m_minimumPathingVelocityScaleSquare;
    hkUint8 m_spikingVelocityScaleThresholdSquared;
    hkUint8 m_minimumSpikingVelocityScaleSquared;
};

class hknpModifierManager
{
public:
    struct ModifierEntry
    {
        hknpCollisionFlags m_enablingFlags;
        hknpModifier* m_modifier;
    };
    struct ModifierEntries
    {
        int m_allEnablingFlags;
        int m_numModifiers;
        ModifierEntry m_entries[8];
    };
    ModifierEntries m_modifiersPerFunction[10];
    hknpWeldingModifier* m_neighborWeldingModifier;
    hknpWeldingModifier* m_motionWeldingModifier;
    hknpWeldingModifier* m_triangleWeldingModifier;
    hknpConstraintSolver* m_constraintSolvers[8];
    hknpCollisionDetector* m_collisionDetectors[8];
    hkRefPtr<hknpCollisionFilter> m_collisionFilter;
    hknpCollisionFlags m_globalBodyFlags;
    // src: PC_PDB_2019 0x1416d5d80
    hkUint32 isFunctionRegistered(int functionType, hknpCollisionFlags filter) const
    {
        return m_modifiersPerFunction[functionType].m_allEnablingFlags & filter.get();
    }
    hknpCollisionFlags getCombinedBodyFlags(const hknpCdBodyBase& cdBodyA,
        const hknpCdBodyBase& cdBodyB) const;
    hknpCollisionFlags getCombinedBodyFlags(const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB,
        const hknpMotionProperties* motionProperties) const;
    // src: PC_PDB_2019 0x141786580
    __forceinline void fireWeldingModifier(const hknpSimulationThreadContext& tl,
        const hknpModifierSharedData& sharedData, hkFlags<hknpBodyQuality::FlagsEnum, hkUint32> flags,
        const hknpCdBody& cdBodyA, hknpCdBody* cdBodyB, hknpManifold* manifolds, int numManifolds);
    hkUint8 m_globalBodyFlagCounts[32];
};

template<class T0> class hkRelArray
{
public:
    const T0& operator[](int index) const
    {
        const T0* ptr = reinterpret_cast<const T0*>(reinterpret_cast<const char*>(this) + m_offset);
        return ptr[index];
    }
    const T0* begin() const
    {
        return reinterpret_cast<const T0*>(reinterpret_cast<const char*>(this) + m_offset);
    }
    hkUint16 m_size;
    hkUint16 m_offset;
};

class hkcdVertex : public hkVector4f
{
};

struct hknpCollisionDispatchType
{
    enum Enum : int;
};

// src: CommonLibF4 RE/H/hknpShape.h:42 alignas(0x10), PC_PDB_2019 hknpShape size 0x30
class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum : int;
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const& transform, hkAabb& aabbOut) const;
    virtual hknpShapeSignals * getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual hkcdVertex const* getSupportVertices(hkcdVertex* vertexBuffer, int bufferSize) const;
    virtual void getSupportingVertex(hkVector4f const& direction, hkcdVertex* vertexBufferOut) const;
    virtual void convertVertexIdsToVertices(hkUint8 const* ids, int numIds, hkcdVertex* verticesOut) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const;
    virtual int getFaceVertices(int faceId, hkVector4f& planeOut, hkcdVertex* vertexBufferOut) const;
    virtual int getSupportingFace(hkVector4f const& surfacePoint, hkVector4f const& direction,
        hkcdGsk::Cache const* gskCache, bool useB, hkUint32 prevFaceId, hkVector4f& planeOut,
        int& minAngleOut) const;
    // The shape is aligned to 16 bytes. Derived vertex data starts at 0x30.
    __declspec(align(16)) hkFlags<FlagsEnum,hkUint16> m_flags;
    hkUint8 m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum,hkUint8> m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
};

class hknpConvexShape : public hknpShape
{
public:
    // src: PC_PDB_2019 0x1400690d0
    const hkRelArray<hkcdVertex>& getVertices() const { return m_vertices; }
    hkRelArray<hkcdVertex> m_vertices;
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face
    {
        hkUint16 m_firstIndex;
        hkUint8 m_numIndices;
        hkUint8 m_minHalfAngle;
    };
    // src: PC_PDB_2019 0x140254200 (inlined in computePlanesInA at 0x141910a00)
    void getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const
    {
        planeOut = m_planes[faceId];
        minAngleOut = m_faces[faceId].m_minHalfAngle;
    }
    // src: PC_PDB_2019 hknpconvexpolytopeshape.h:65
    const hkVector4f* getPlanes() const { return m_planes.begin(); }
    hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<hkUint8> m_indices;
};

class hknpModifierSharedData
{
public:
    hkPadSpu<hkBlockStream<char> *> m_lastFrameContactData;
    hkPadSpu<hknpSpaceSplitter *> m_spaceSplitter;
    hkPadSpu<hkUint32> m_spaceSplitterSize;
    hkPadSpu<hknpSolverInfo const *> m_solverInfo;
    hkSimdFloat32 m_collisionTolerance;
};

struct hknpCdBodyBase
{
    const hknpBody* m_body;
    const hknpBodyQuality* m_quality;
    const hknpMotion* m_motion;
    const hknpShape* m_rootShape;
    const hknpMaterial* m_material;
    hkUint32 m_shapeKey;
};

struct hknpCdBody : public hknpCdBodyBase
{
    const hknpShape* m_leafShape;
    const hkTransformf* m_transform;
};

struct hknpBodyQualityId : public hkHandle<hkUint8,255,hknpBodyQualityIdBaseDiscriminant>
{
};

struct hknpMaterialId : public hkHandle<hkUint16,65535,hknpMaterialIdBaseDiscriminant>
{
};

class hknpBody
{
public:
    enum SpuFlagsEnum : int;
    hkTransformf m_transform;
    hknpCollisionFlags m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    hkUint32 m_broadPhaseId;
    hknpMaterialId m_materialId;
    hknpBodyQualityId m_qualityId;
    hkUint8 m_timAngle;
    hkUint16 m_maxTimDistance;
    hkUint16 m_maxContactDistance;
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    hkFlags<SpuFlagsEnum,hkUint8> m_spuFlags;
    hkUint8 m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUint64 m_userData;
};

struct hknpMotionPropertiesId : public hkHandle<hkUint16,65535,hknpMotionPropertiesIdBaseDiscriminant>
{
};

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkHandle<hkUint32,2147483647,hknpSolverIdDiscriminant> m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    hkUint8 m_cellIndex;
    hkUint8 m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

struct hkPackedUnitVector8
{
    hkUint32 m_packed;
};

namespace hkcdGsk
{
    struct Cache
    {
        hkUint8 m_vertexIds[4];
        hkUint8 m_dimAb;
    };
}

struct hknpCollisionCacheType
{
    enum Enum : int;
};

struct hknpCollisionCache
{
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    hkEnum<hknpCollisionCacheType::Enum,hkUint8> m_type;
    hkUint8 m_sizeDiv16;
    union
    {
        struct
        {
            hkUint8 m_edgeWeldingInfo;
            hkUint8 m_propertiesStartOffset;
        } m_gsk;
        struct
        {
            hkUint8 m_state;
        } m_trigger;
        hkUint16 m_data16;
    } m_scratch;
    hkUint16 m_linearTim;
    hkFlags<hknpBodyQuality::FlagsEnum,hkUint16> m_qualityFlagsOrTriggerFlags;
};

struct hknpGskCollisionCache : public hknpCollisionCache
{
    // src: PC_PDB_2019 0x14175a6c0
    bool hasManifoldData() const { return m_sizeDiv16 > 2; }
    hkcdGsk::Cache m_gskCache;
    hkUint8 m_propertyKeysUsed;
    hknpMaterialId m_shapeBmaterialId;
    hkUint32 m_propertyOffsets;
    hkPackedUnitVector8 m_separatingNormal;
    // src: PC_PDB_2019 0x141911e90
    template<typename T>
    T* promoteTo(int sizeOfT)
    {
        T* dst = static_cast<T*>(this);
        hkString::memClear16(&dst->m_manifoldSolverInfo,
            static_cast<int>((sizeOfT + 0x40 - sizeof(hknpGskCollisionCache)) >> 4));
        dst->m_maxImpulse.setMax();
        dst->m_fractionOfClippedImpulseToApply = 0xff;
        dst->m_sizeDiv16 = static_cast<hkUint8>(sizeOfT >> 4);
        dst->m_scratch.m_gsk.m_propertiesStartOffset = static_cast<hkUint8>(sizeOfT >> 4);
        dst->m_propertyOffsets = 0xaaa00;
        return dst;
    }
};

struct hkcdManifold4
{
    int m_numPoints;
    float m_minimumDistance;
    hkVector4f m_normal;
    hkVector4f m_weldNormal;
    float m_distances[4];
    hkVector4f m_positions[4];
};

struct hknpManifoldBase : public hkcdManifold4
{
    enum ManifoldType
    {
        TYPE_NORMAL = 0
    };
};

template<int V0> struct hknpPaddedManifold : public hknpManifoldBase
{
    hkVector4f m_gskPosition;
    hkEnum<hknpManifoldBase::ManifoldType,hkUint8> m_manifoldType;
    hkUint8 m_useIncreasedIterations;
    hkUint8 m_isNewSurface;
    hkUint8 m_isNewManifold;
    int m_numVerticesOfQuad;
    const hknpMaterial* m_materialB;
    hkUint32 m_shapeKeyA;
    hkUint32 m_shapeKeyB;
    hknpManifoldCollisionCache* m_collisionCache;
    hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
    hkVector4f m_comAOffset;
    hkVector4f m_comBOffset;
    hkVector4f m_invInertiaAndMassFactorA;
    hkVector4f m_invInertiaAndMassFactorB;
};

struct hknpManifold : public hknpPaddedManifold<0>
{
};

struct hknpCollisionCacheDestructReason
{
    enum Enum
    {
        OBJECTS_TOO_FAR = 1,
        CACHE_DISABLED = 4
    };
};

struct hknpManifoldSolverInfo
{
    enum FlagsEnum : int;
    hkHalf m_frictionRhsMultiplier;
    hkUint8 m_manifoldIndex;
    hkFlags<FlagsEnum,hkUint8> m_flags;
};

// src: PC_PDB_2019 hknpconvexconvexcollisioncache.inl:369-390
struct hknpContactPointSolverProperties
{
    float m_impulsesAppliedBuffer[4];
    float m_distanceOffset[4];
    float m_prevFrameRhs[4];

    static int getSizeOfBuffer(int numContactPoints)
    {
        return static_cast<int>(HK_NEXT_MULTIPLE_OF(4, numContactPoints) * sizeof(float));
    }
    static int getTotalSize(int numContactPoints)
    {
        // Q14: Sum the three padded buffers separately in storage order.
        const int impulses = getSizeOfBuffer(numContactPoints);
        const int distanceOffsets = getSizeOfBuffer(numContactPoints);
        const int previousRhs = getSizeOfBuffer(numContactPoints);
        return impulses + distanceOffsets + previousRhs;
    }
    // src: PC_PDB_2019 0x1416d4f00
    float* getImpulsesApplied() { return reinterpret_cast<float*>(this); }
    float* getDistanceOffsets(int numContactPoints)
    {
        return hkAddByteOffset(reinterpret_cast<float*>(this), getSizeOfBuffer(numContactPoints));
    }
    float* getPrevFrameRhs(int numContactPoints)
    {
        return hkAddByteOffset(reinterpret_cast<float*>(this), 2 * getSizeOfBuffer(numContactPoints));
    }
    void clear(int numContactPoints)
    {
        hkString::memClear16(this, getTotalSize(numContactPoints) >> 4);
    }
};

struct hknpManifoldCollisionCache : public hknpGskCollisionCache
{
    // src: PC_PDB_2019 (hknpconvexconvexcollisioncache.inl:119-300)
    int getNumContactPoints() const { return m_numContactPoints; }
    int getPropertyOffset(hkUint8 key) const
    {
        int index = (m_propertyOffsets >> (key << 2)) & 0xf;
        return index * 4;
    }
    int getPropertiesBufferOffset() const { return m_scratch.m_gsk.m_propertiesStartOffset << 4; }
    int getModifierPropertiesSize() const
    {
        int isFull = m_propertyKeysUsed & 1;
        int sizeIfNotFull = HK_NEXT_MULTIPLE_OF(16, getPropertyOffset(0));
        // Q14: Scale the full-cache flag by the 64-byte capacity.
        return sizeIfNotFull * (1 - isFull) + isFull * 64;
    }
    int getSolverPropertiesBufferOffset() const
    {
        // Q14: Evaluate the cache offset and the modifier size separately.
        const int offset = getPropertiesBufferOffset();
        const int modifierSize = getModifierPropertiesSize();
        return offset + modifierSize;
    }
    int getSolverPropertiesSize() const
    {
        return hknpContactPointSolverProperties::getTotalSize(getNumContactPoints());
    }
    // src: PC_PDB_2019 0x1416d52f0 (const accessor, mutable result)
    hknpContactPointSolverProperties* getSolverProperties() const
    {
        return const_cast<hknpContactPointSolverProperties*>(
            reinterpret_cast<const hknpContactPointSolverProperties*>(
                hkAddByteOffset(this, getSolverPropertiesBufferOffset())));
    }
    float* getImpulsesApplied() const
    {
        return getSolverProperties()->getImpulsesApplied();
    }
    float* getDistanceOffsets() const
    {
        return getSolverProperties()->getDistanceOffsets(m_numContactPoints);
    }
    float* getPreviousFrameRhs() const
    {
        return getSolverProperties()->getPrevFrameRhs(m_numContactPoints);
    }
    // src: PC_PDB_2019 0x141915b90
    bool isNew() const { return m_propertyOffsets == 0xaaa00; }
    // src: PC_PDB_2019 0x141913850
    void copySolverProperties(void* dst)
    {
        hkString::memCpy16NonEmpty(dst, getSolverProperties(),
            hknpContactPointSolverProperties::getTotalSize(m_numContactPoints) >> 4);
    }
    // src: PC_PDB_2019 0x1419139b0
    void demoteToCvxCvxCache()
    {
        m_propertyKeysUsed = 0;
        m_propertyOffsets = 0;
        m_scratch.m_gsk.m_propertiesStartOffset = 0;
        m_sizeDiv16 = 2;
    }
    __forceinline void clearSolverProperties() { getSolverProperties()->clear(getNumContactPoints()); }
    __forceinline void setNumContactPoints(int numContactPoints, bool keepImpulses)
    {
        if (keepImpulses)
        {
            const int oldNumContactPoints = m_numContactPoints;
            m_numContactPoints = static_cast<hkUint8>(numContactPoints);
            if (numContactPoints > oldNumContactPoints)
            {
                hkString::memSet4(getImpulsesApplied() + oldNumContactPoints, 0,
                    numContactPoints - oldNumContactPoints);
            }
            hkString::memClear16(getDistanceOffsets(), (HK_NEXT_MULTIPLE_OF(4, numContactPoints) * 8) >> 4);
        }
        else
        {
            m_numContactPoints = static_cast<hkUint8>(numContactPoints);
            clearSolverProperties();
        }
        unsigned int newSize = static_cast<unsigned int>(getSolverPropertiesBufferOffset() +
            getSolverPropertiesSize());
        m_sizeDiv16 = static_cast<hkUint8>(newSize >> 4);
    }
    void setFrictionAndRestitution(hknpMaterial const& x, hknpMaterial const& y);   // src: PC_PDB_2019 0x1418eb400
    void fireManifoldDestroyed(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData,
        const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB,
        hknpCollisionCacheDestructReason::Enum reason);   // src: PC_PDB_2019 0x1418eb550
    // src: PC_PDB_2019 0x141787380
    __forceinline void _fireManifoldDestroyed(const hknpSimulationThreadContext& tl,
        const hknpModifierSharedData& sharedData, const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB,
        hknpCollisionCacheDestructReason::Enum reason);
    hknpManifoldSolverInfo m_manifoldSolverInfo;
    hknpCollisionFlags m_collisionFlags;
    hkBlockStreamBase::Block* m_contactJacobianBlock;
    unsigned short m_contactJacobianOffset;
    hkHalf m_friction;
    hkHalf m_staticFrictionExtra;
    hkHalf m_restitution;
    hkHalf m_maxImpulse;
    unsigned char m_fractionOfClippedImpulseToApply;
    unsigned char m_numContactPoints;
    union
    {
        struct CvxCvx
        {
            unsigned short m_contactCacheLinearTim;
            unsigned char m_contactCacheMaxAngTim;
        } m_cvxCvx;
        unsigned int m_generic;
    } m_scratch2;
    hkVector4f m_integratedFrictionRhs;
};

hkcdGsk::GetClosestPointStatus hknpConvexConvexShapeBaseInterfaceGetClosestPoint(
    const void* shapeA, const void* shapeB, const hkcdGsk::GetClosestPointInput& input,
    hkcdGsk::Cache* __restrict cache, hkcdGsk::GetClosestPointOutput& output);   // src: PC_PDB_2019 0x141901bb0

// src: Havok 2014.1.0 SDK (hkcdGskData.h)
namespace hkcdGsk
{
    struct GetClosestPointInput
    {
        GetClosestPointInput()
            :   m_handlePenetration(true)
            ,   m_terminationGrowthRate(1.4f)
        {
            m_coreCollisionTolerance = hkSimdFloat32::getConstant(HK_QUADREAL_MAX);
        }

        hkTransformf m_aTb;
        hkPadSpu<hkUint32> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<hkFloat32> m_terminationGrowthRate;
    };
    struct GetClosestPointOutput
    {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };
}
// src: PC_PDB_2019 hknpconvexconvexcollisioncache.h
struct hknpConvexConvexManifoldCollisionCache : public hknpManifoldCollisionCache
{
    hkPackedUnitVector<3> m_normal;
    unsigned short m_faceIndices;
    // src: PC_PDB_2019 0x1419154a0
    int* getVertexMask() { return reinterpret_cast<int*>(m_bestQuad); }
    unsigned char m_bestQuad[4];
    unsigned char m_angularTim;
    unsigned char m_angularTimPadding[1];
    unsigned char m_startPointIndex;
    unsigned short m_contactCacheLinearTim;
};

// src: PC_PDB_2019 hknpmodifier.h
class hknpModifier
{
public:
    struct ManifoldCreatedCallbackInput
    {
        hknpManifoldCollisionCache* m_collisionCache;
        hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
        hknpManifold* m_manifold;
    };
    virtual ~hknpModifier();
    virtual int getEnabledFunctions() = 0;
    virtual void manifoldCreatedCallback(const hknpSimulationThreadContext& tl,
        const hknpModifierSharedData& sharedData, const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB,
        ManifoldCreatedCallbackInput* info);
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext& tl,
        const hknpModifierSharedData& sharedData, const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB,
        hknpManifold* manifold);
    virtual void manifoldDestroyedCallback(const hknpSimulationThreadContext& tl,
        const hknpModifierSharedData& sharedData, const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB,
        hknpManifoldCollisionCache* cache, hknpCollisionCacheDestructReason::Enum reason);
};

// src: PC_PDB_2019 hknpweldingmodifier.h
class hknpWeldingModifier
{
public:
    struct WeldingInfo
    {
        hkFlags<hknpBodyQuality::FlagsEnum, hkUint32> m_qualityFlags;
    };
    virtual ~hknpWeldingModifier();
    virtual void postMeshCollideCallback(const hknpSimulationThreadContext& tl,
        const hknpModifierSharedData& sharedData, const WeldingInfo& wInfo, const hknpCdBody& cdBodyA,
        const hknpCdBodyBase& cdBodyB, hknpManifold* manifolds, int numManifolds) = 0;
};

extern const hkQuadFloat32 DAT_142dba620;
// src: PC_PDB_2019 (collideWithInteriorTriangle, minusOne[4])
extern __declspec(align(16)) const int DAT_143833dd0[4];

// src: PC_PDB_2019 0x141912fa0
struct hknpMotionUtil
{
    static int calcAngleAndConvertToAngularTIM(const hkVector4f& a, const hkVector4f& b)
    {
        hkVector4f cross;
        cross.setCross(a, b);
        hkSimdFloat32 len = cross.length<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        hkSimdFloat32 f = hkSimdFloat32::fromFloat(510.0f / 3.14159265358979f);
        len.mul(f);
        int result;
        len.storeSaturateInt32(&result);
        return result;
    }

    // src: PC_PDB_2019 hknpmotionutil.inl:50-53
    static void convertDistanceToLinearTIM(const hknpSolverInfo& solverInfo,
        const hkSimdFloat32& deltaDist, hkUint16& linearTimOut)
    {
        hkSimdFloat32 linearTim = deltaDist * solverInfo.m_distanceToLinearTim;
        hkSimdFloat32 zero;
        zero.setZero();
        linearTim.setMax(linearTim, zero);
        linearTim.setMin(linearTim, hkSimdFloat32::convert(DAT_142dba620));
        int linearTimInt;
        linearTim.storeSaturateInt32(&linearTimInt);
        linearTimOut = static_cast<hkUint16>(linearTimInt);
    }
};

struct hknpCvxCollisionProcessHelper
{
// src: PC_PDB_2019 hknpcvxcollisionprocesshelper.inl:39
    static int calcAngTim(const int minAngle, hkVector4fParameter plane, hkVector4fParameter normal)
    {
        int minRotation = hknpMotionUtil::calcAngleAndConvertToAngularTIM(plane, normal);
        int allowedRotation = minAngle - minRotation;
        int finTIM = hkMath::max2(minAngle >> 2, allowedRotation) + (minAngle >> 2);
        return finTIM;
    }
};

namespace
{
    // src: PC_PDB_2019 0x141911d30
    template<int V>
    inline hknpCollisionFlags _getCombinedBodyFlags(const hknpCdBodyBase& cdBodyA,
        const hknpCdBodyBase& cdBodyB)
    {
        return hknpCollisionFlags(
            cdBodyA.m_material->m_flags.get() |
            cdBodyA.m_body->m_flags.get() |
            cdBodyB.m_body->m_flags.get() |
            cdBodyB.m_material->m_flags.get());
    }
}
// src: PC_PDB_2019 0x141915230
inline hknpCollisionFlags hknpModifierManager::getCombinedBodyFlags(const hknpCdBodyBase& cdBodyA,
    const hknpCdBodyBase& cdBodyB) const
{
    return hknpCollisionFlags(_getCombinedBodyFlags<0>(cdBodyA, cdBodyB).get() | m_globalBodyFlags.get());
}
inline hknpCollisionFlags hknpModifierManager::getCombinedBodyFlags(const hknpCdBodyBase& cdBodyA,
    const hknpCdBodyBase& cdBodyB, const hknpMotionProperties* motionProperties) const
{
    return hknpCollisionFlags(
        (motionProperties[cdBodyA.m_motion->m_motionPropertiesId.value()].m_flags.get() |
         motionProperties[cdBodyB.m_motion->m_motionPropertiesId.value()].m_flags.get()) |
        getCombinedBodyFlags(cdBodyA, cdBodyB).get());
}
__forceinline void hknpModifierManager::fireWeldingModifier(const hknpSimulationThreadContext& tl,
    const hknpModifierSharedData& sharedData, hkFlags<hknpBodyQuality::FlagsEnum, unsigned int> flags,
    const hknpCdBody& cdBodyA, hknpCdBody* cdBodyB, hknpManifold* manifolds, int numManifolds)
{
    hknpModifierManager* modifierMgr = tl.m_modifierManager;
    if (flags.anyIsSet(hknpBodyQuality::ANY_WELDING))
    {
        hknpWeldingModifier* weldingModifier = 0;
        if (flags.anyIsSet(hknpBodyQuality::ENABLE_NEIGHBOR_WELDING))
        {
            weldingModifier = modifierMgr->m_neighborWeldingModifier;
        }
        else if (flags.anyIsSet(hknpBodyQuality::ENABLE_MOTION_WELDING))
        {
            weldingModifier = modifierMgr->m_motionWeldingModifier;
        }
        else if (flags.anyIsSet(hknpBodyQuality::ENABLE_TRIANGLE_WELDING))
        {
            weldingModifier = modifierMgr->m_triangleWeldingModifier;
        }
        hknpWeldingModifier::WeldingInfo wInfo;
        wInfo.m_qualityFlags = flags;
        weldingModifier->postMeshCollideCallback(tl, sharedData, wInfo, cdBodyA, *cdBodyB, manifolds, numManifolds);
    }
}
__forceinline void hknpManifoldCollisionCache::_fireManifoldDestroyed(const hknpSimulationThreadContext& tl,
    const hknpModifierSharedData& sharedData, const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB,
    hknpCollisionCacheDestructReason::Enum reason)
{
    const hknpCollisionFlags enabledModifiers = m_collisionFlags;
    if (tl.m_modifierManager->isFunctionRegistered(0, enabledModifiers))
    {
        const hknpModifierManager::ModifierEntries& modifiersPerFunction =
            tl.m_modifierManager->m_modifiersPerFunction[0];
        int uniqueIterator = 0;
        do
        {
            if (modifiersPerFunction.m_entries[uniqueIterator].m_enablingFlags.anyIsSet(enabledModifiers.get()))
            {
                modifiersPerFunction.m_entries[uniqueIterator].m_modifier->manifoldDestroyedCallback(tl, sharedData,
                    cdBodyA, cdBodyB, this, reason);
            }
        }
        while (++uniqueIterator < modifiersPerFunction.m_numModifiers);
    }
}

// src: PC_PDB_2019 0x141910db0
// Set up the manifold and run its callbacks, or demote the cache if there are no contacts.
static __forceinline int setupManifoldAndCvxManifoldCache(const hknpSimulationThreadContext& tl,
    const hknpModifierSharedData& sharedData, const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB,
    unsigned int delayProcessCallback, int numContactPoints,
    hknpConvexConvexManifoldCollisionCache* __restrict manifoldCache, hknpGskCollisionCache* cacheOnPpu,
    int cacheQualityFlags, hknpManifold* __restrict manifoldOut, int numManifoldsGenerated)
{
    if (numContactPoints)
    {
        manifoldOut->m_collisionCache = manifoldCache;
        manifoldOut->m_materialB = cdBodyB.m_material;
        manifoldOut->m_shapeKeyA = cdBodyA.m_shapeKey;
        manifoldOut->m_shapeKeyB = cdBodyB.m_shapeKey;
        manifoldOut->m_collisionCacheInMainMemory = manifoldCache;
        manifoldOut->m_useIncreasedIterations =
            static_cast<hkUint8>((static_cast<hkUint32>(cacheQualityFlags) >> 6) & 1);
        manifoldOut->m_manifoldType = hknpManifoldBase::TYPE_NORMAL;
        manifoldOut->m_comAOffset.setZero();
        manifoldOut->m_comBOffset.setZero();
        manifoldOut->m_invInertiaAndMassFactorA.setConstant<HK_QUADREAL_1>();
        manifoldOut->m_invInertiaAndMassFactorB.setConstant<HK_QUADREAL_1>();
        manifoldOut->m_isNewManifold = 0;

        numManifoldsGenerated++;

        const hknpCollisionFlags combinedBodyAndMaterialFlags = tl.m_modifierManager->getCombinedBodyFlags(cdBodyA,
            cdBodyB, tl.m_motionProperties);

        if (manifoldCache->isNew())
        {
            // First manifold in this cache.
            manifoldCache->m_propertyOffsets = 0;
            manifoldOut->m_isNewSurface = 1;
            manifoldOut->m_isNewManifold = 1;
            manifoldCache->m_collisionFlags = combinedBodyAndMaterialFlags;
            manifoldCache->setFrictionAndRestitution(*cdBodyA.m_material, *cdBodyB.m_material);

            hknpModifier::ManifoldCreatedCallbackInput callbackInput;
            callbackInput.m_manifold = manifoldOut;
            callbackInput.m_collisionCache = manifoldCache;
            callbackInput.m_collisionCacheInMainMemory = manifoldCache;
            if (tl.m_modifierManager->isFunctionRegistered(0, combinedBodyAndMaterialFlags))
            {
                const hknpModifierManager::ModifierEntries& modifiersPerFunction =
                    tl.m_modifierManager->m_modifiersPerFunction[0];
                int uniqueIterator = 0;
                do
                {
                    if (modifiersPerFunction.m_entries[uniqueIterator].m_enablingFlags.anyIsSet(
                        combinedBodyAndMaterialFlags.get()))
                    {
                        hknpModifier* modifier = modifiersPerFunction.m_entries[uniqueIterator].m_modifier;
                        modifier->manifoldCreatedCallback(tl, sharedData, cdBodyA, cdBodyB, &callbackInput);
                    }
                }
                while (++uniqueIterator < modifiersPerFunction.m_numModifiers);
            }

            if (manifoldCache->m_qualityFlagsOrTriggerFlags.anyIsSet(hknpBodyQuality::DROP_MANIFOLD_CACHE))
            {
                // Skip the solve for a trigger volume.
                manifoldOut->m_collisionCache = 0;
                manifoldOut->m_collisionCacheInMainMemory = 0;
                manifoldCache->fireManifoldDestroyed(tl, sharedData, cdBodyA, cdBodyB,
                    hknpCollisionCacheDestructReason::CACHE_DISABLED);
                manifoldCache->demoteToCvxCvxCache();
                return numManifoldsGenerated;
            }
        }

        if (!delayProcessCallback)
        {
            const hknpBodyQuality* qA = cdBodyA.m_quality;
            const hknpBodyQuality* qB = cdBodyB.m_quality;
            hkFlags<hknpBodyQuality::FlagsEnum, hkUint32> combinedBodyQuality;
            hknpBodyQuality::combineBodyQualities(qA, qB, &combinedBodyQuality);
            combinedBodyQuality.clear(hknpBodyQuality::ENABLE_NEIGHBOR_WELDING |
                hknpBodyQuality::ENABLE_TRIANGLE_WELDING);
            // src: PC_PDB_2019 0x141786580 (B is a mutable pointer)
            // The welding callback reads B by const reference.
            tl.m_modifierManager->fireWeldingModifier(tl, sharedData, combinedBodyQuality, cdBodyA,
                const_cast<hknpCdBody*>(&cdBodyB), manifoldOut, 1);

            if (tl.m_modifierManager->isFunctionRegistered(1, combinedBodyAndMaterialFlags))
            {
                const hknpModifierManager::ModifierEntries& modifiersPerFunction =
                    tl.m_modifierManager->m_modifiersPerFunction[1];
                int uniqueIterator = 0;
                do
                {
                    if (modifiersPerFunction.m_entries[uniqueIterator].m_enablingFlags.anyIsSet(
                        combinedBodyAndMaterialFlags.get()))
                    {
                        hknpModifier* modifier = modifiersPerFunction.m_entries[uniqueIterator].m_modifier;
                        modifier->manifoldProcessCallback(tl, sharedData, cdBodyA, cdBodyB, manifoldOut);
                    }
                }
                while (++uniqueIterator < modifiersPerFunction.m_numModifiers);
            }
        }
    }
    else
    {
        if (!manifoldCache->isNew())
        {
            manifoldCache->_fireManifoldDestroyed(tl, sharedData, cdBodyA, cdBodyB,
                hknpCollisionCacheDestructReason::OBJECTS_TOO_FAR);
        }
        manifoldCache->demoteToCvxCvxCache();
    }
    return numManifoldsGenerated;
}

// src: PC_PDB_2019 0x1419152c0
// Find the most distant plane, four planes at a time.
class hknpConvexShapeUtil
{
public:
    static __forceinline void getSupportingFace(const hkVector4f* __restrict planes, int numFaces,
        hkVector4fParameter surfacePoint, int& faceIdA)
    {
        hkVector4f pA;
        pA.setXYZ_W(surfacePoint, hkSimdFloat32::getConstant<HK_QUADREAL_1>());

        const int numFacesAminus4 = numFaces - 4;
        hkVector4f bestDotA;
        hkVector4fUtil::dot4_4vs4(planes[numFacesAminus4], pA, planes[numFacesAminus4 + 1], pA,
            planes[numFacesAminus4 + 2], pA, planes[numFacesAminus4 + 3], pA, bestDotA);

        hkIntVector curIndices = hkIntVector::getConstant<HK_QUADINT_0123>();
        hkIntVector stepIndices;
        stepIndices.splatImmediate32<4>();
        hkIntVector bestIndicesA;
        bestIndicesA.setAll(numFacesAminus4);
        bestIndicesA.setAddU32(bestIndicesA, curIndices);

        for (int i = 0; i < numFacesAminus4; i += 4)
        {
            hkVector4f curDot;
            hkVector4fUtil::dot4_4vs4(planes[0], pA, planes[1], pA, planes[2], pA, planes[3], pA, curDot);
            planes += 4;
            hkVector4fComparison comp = bestDotA.less(curDot);
            bestDotA.setSelect(comp, curDot, bestDotA);
            bestIndicesA.setSelect(comp, curIndices, bestIndicesA);
            curIndices.setAddU32(curIndices, stepIndices);
        }
        faceIdA = bestIndicesA.getComponentAtVectorMax(bestDotA);
    }
};

// src: PC_PDB_2019 0x141914f40
// Reuse a valid quad or select both ends of an edge and its two extremes.
static __forceinline int findBestQuad(hkUint8* __restrict selectedVertices, const int numSelectedVertices,
    int* __restrict selectedMaskInOut, const int closestPoint, hkSimdFloat32Parameter collisionAccuracy,
    const hkcdVertex* __restrict vertices, const int numVertices, const hkSimdFloat32* __restrict distances,
    hknpConvexConvexManifoldCollisionCache* __restrict manifoldCache, hkVector4fParameter planeA,
    const hkTransformf& transformA)
{
    const int startPointIndex = selectedVertices[closestPoint];
    const int prevStartPointIndex = manifoldCache->m_startPointIndex;
    const int prevSelectedMask = *manifoldCache->getVertexMask();
    hkSimdFloat32 minDistWithAccuracy;
    minDistWithAccuracy.setAdd(distances[startPointIndex], collisionAccuracy);
    if (prevStartPointIndex != 0xff && (prevSelectedMask & *selectedMaskInOut) == prevSelectedMask)
    {
        if (distances[prevStartPointIndex].isLess(minDistWithAccuracy))
        {
            *selectedMaskInOut = prevSelectedMask;
            int n = 0;
            for (int index = 0, indexMask = 1; n < 4; ++index, indexMask <<= 1)
            {
                if (prevSelectedMask & indexMask)
                {
                    selectedVertices[n++] = static_cast<hkUint8>(index);
                }
            }
            return prevStartPointIndex;
        }
    }

    hkMath::swap(selectedVertices[0], selectedVertices[closestPoint]);

    hkVector4f p0 = vertices[startPointIndex];

    hkSimdFloat32 maxDist = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>();
    int furthestPoint = -1;
    // Q14: Keep the int result index separate from the pointer-width walk.
    int i = 1;
    for (ptrdiff_t index = i; index < numSelectedVertices; index++, i++)
    {
        hkVector4f diff;
        diff.setSub(vertices[selectedVertices[index]], p0);
        hkSimdFloat32 distance = diff.lengthSquared<3>();
        if (distance.isGreater(maxDist))
        {
            maxDist = distance;
            furthestPoint = i;
        }
    }
    hkMath::swap(selectedVertices[1], selectedVertices[furthestPoint]);

    hkVector4f edge;
    edge.setSub(vertices[selectedVertices[1]], p0);
    hkVector4f tangent;
    tangent.setCross(edge, planeA);

    hkSimdFloat32 minValue = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    hkSimdFloat32 maxValue = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>();
    int minIndex = -1;
    int maxIndex = -1;
    hkSimdFloat32 minDistance = distances[startPointIndex];
    // Q14: Use a pointer-width counter for the second search.
    for (ptrdiff_t j = 2; j < numSelectedVertices; j++)
    {
        int index = selectedVertices[j];
        hkVector4f p0pi;
        p0pi.setSub(vertices[index], p0);
        hkSimdFloat32 tangentDot = p0pi.dot<3>(tangent);
        hkSimdFloat32 value = tangentDot / (distances[index] - minDistance + collisionAccuracy);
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
    selectedVertices[2] = static_cast<hkUint8>(minIndex);
    selectedVertices[3] = static_cast<hkUint8>(maxIndex);
    *selectedMaskInOut = (1 << selectedVertices[0]) | (1 << selectedVertices[1]) |
        (1 << selectedVertices[2]) | (1 << selectedVertices[3]);
    return startPointIndex;
}

// src: PC_PDB_2019 0x14190f250
int hknpCollision2DFastProcessUtil::collideWithInteriorTriangle(hknpSimulationThreadContext const& tl,
    hknpModifierSharedData const& sharedData, hkTransformf const& aTb, unsigned int delayProcessCallback,
    hknpCdBody const& cdBodyA, hknpCdBody const& cdBodyB, hknpGskCollisionCache* __restrict cache,
    hknpGskCollisionCache* __restrict cacheOnPpu, hknpManifold* __restrict manifoldOut)
{
    const hknpConvexPolytopeShape& shapeA = *static_cast<const hknpConvexPolytopeShape*>(cdBodyA.m_leafShape);
    const hknpConvexPolytopeShape& shapeB = *static_cast<const hknpConvexPolytopeShape*>(cdBodyB.m_leafShape);
    hknpConvexConvexManifoldCollisionCache* cvxCache;

    int numContactPoints;
    manifoldOut->m_numPoints = 0;
    manifoldOut->m_isNewSurface = 0;

    hkUint32 origFaceIdA = hkUint32(-1);
    hkUint32 faceIdA;

    const hknpBody& bodyA = *cdBodyA.m_body;
    const hknpBody& bodyB = *cdBodyB.m_body;

    // Express triangle B as a quad in A space and compute its edge planes.
    hkVector4f normalInA;
    hkTransformf edgePlanesInA;
    {
        const hkcdVertex* verticesB = shapeB.getVertices().begin();
        // Q14: Expand the first vertex transform into rotation and translation.
        hkVector4f vA;
        vA._setRotatedDir(aTb.getRotation(), verticesB[0]);
        vA.add(aTb.getTranslation());
        hkVector4f vB;
        vB._setTransformedPos(aTb, verticesB[1]);
        hkVector4f vC;
        vC._setTransformedPos(aTb, verticesB[2]);
        hkVector4f vD;
        vD._setTransformedPos(aTb, verticesB[3]);
        hkVector4fUtil::computeQuadEdgePlanes(vA, vB, vC, vD, &normalInA, &edgePlanesInA);
    }

    hkVector4f velOffsetOfEdgePlanes;
    {
        hkVector4f relVel;
        relVel.setSub(cdBodyA.m_motion->m_linearVelocity, cdBodyB.m_motion->m_linearVelocity);
        hkVector4f relVelInA;
        relVelInA._setRotatedInverseDir(cdBodyA.m_transform->getRotation(), relVel);
        hkVector4f relMovementOfA;
        relMovementOfA.setMul(relVelInA, sharedData.m_solverInfo->m_deltaTime);
        velOffsetOfEdgePlanes._setRotatedDir(edgePlanesInA.getRotation(), relMovementOfA);
    }

    hkVector4f planeAinA;

    if (cache->hasManifoldData())
    {
        cvxCache = static_cast<hknpConvexConvexManifoldCollisionCache*>(cache);
        faceIdA = cvxCache->m_faceIndices;
        origFaceIdA = faceIdA;
        int minAngleA;
        shapeA.getFaceInfo(faceIdA, planeAinA, minAngleA);
        int angularTim = cvxCache->m_angularTim - bodyB.m_timAngle - bodyA.m_timAngle;
        if (angularTim > 0)
        {
            cvxCache->m_angularTim = static_cast<hkUint8>(angularTim);
            goto FACE_INTERSECT;
        }
    }
    else
    {
        cvxCache = cache->promoteTo<hknpConvexConvexManifoldCollisionCache>(
            static_cast<int>(sizeof(hknpConvexConvexManifoldCollisionCache)));
        cvxCache->m_startPointIndex = 0xff;
    }

    {
        // Q14: Use a local __restrict pointer for the solver scale. The solver belongs to the
        // shared context and cannot overlap the support direction allocated by this call.
        const hknpSolverInfo* __restrict solverInfo = sharedData.m_solverInfo;
        const hkSimdFloat32 linearTimToDistance = solverInfo->m_linearTimToDistance;
        // Q14: Bind each radius before the SIMD load.
        const float& convexRadiusA = shapeA.m_convexRadius;
        hkSimdFloat32 radiusA;
        radiusA.load<1>(&convexRadiusA);
        const float& convexRadiusB = shapeB.m_convexRadius;
        hkSimdFloat32 radiusB;
        radiusB.load<1>(&convexRadiusB);

        hkSimdFloat32 maxPointDistanceForNextFrameA;
        maxPointDistanceForNextFrameA.setFromUint16(bodyA.m_maxContactDistance);
        hkSimdFloat32 maxPointDistanceForNextFrameB;
        maxPointDistanceForNextFrameB.setFromUint16(bodyB.m_maxContactDistance);
        hkSimdFloat32 maxPointDistanceForNextFrame;
        maxPointDistanceForNextFrame.setMul(maxPointDistanceForNextFrameA + maxPointDistanceForNextFrameB,
            linearTimToDistance);
        hkSimdFloat32 coreCollisionTolerance = maxPointDistanceForNextFrame + (radiusB + radiusA);

        hkVector4f reverseNormalB_A;
        reverseNormalB_A.setNeg<4>(normalInA);

        hkcdVertex referencePointA_A;
        shapeA.getSupportingVertex(normalInA, &referencePointA_A);
        hkcdVertex collisionPointA_A;
        shapeA.getSupportingVertex(reverseNormalB_A, &collisionPointA_A);

        hkSimdFloat32 dist = normalInA.dot4xyz1(collisionPointA_A);
        hkSimdFloat32 centerDistance = normalInA.dot4xyz1(referencePointA_A);
        centerDistance = centerDistance + dist * hkSimdFloat32::getConstant<HK_QUADREAL_2>();
        if (dist > coreCollisionTolerance || centerDistance.isLessZero())
        {
            hkSimdFloat32 distance = dist - coreCollisionTolerance;
            distance.setMax(distance, -centerDistance);
            hknpMotionUtil::convertDistanceToLinearTIM(*sharedData.m_solverInfo, distance, cache->m_linearTim);
            numContactPoints = 0;
            goto END_OF_FUNCTION;
        }

        cache->m_linearTim = 0;

        hkSimdFloat32 minimumSupportShift;
        minimumSupportShift.setFromFloat(0.001f);
        hkSimdFloat32 clampedDistance;
        clampedDistance.setMin(dist, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        hkSimdFloat32 supportShift = minimumSupportShift - clampedDistance;

        hkVector4f normalWorld;
        normalWorld._setRotatedDir(cdBodyA.m_transform->getRotation(), normalInA);
        hkVector4f nearestOnBinA;
        nearestOnBinA.setSubMul(collisionPointA_A, normalInA, dist);
        hkVector4f nearestOnBinWs;
        nearestOnBinWs._setTransformedPos(*cdBodyA.m_transform, nearestOnBinA);

        hkVector4f nearestOnAinA = collisionPointA_A;
        nearestOnAinA.subMul(supportShift + radiusA, normalInA);

        manifoldOut->m_gskPosition.setXYZ_W(nearestOnBinWs, dist);

        // getSupportingFace writes an int, while the face ID in this routine is unsigned.
        int supportingFace;
        hknpConvexShapeUtil::getSupportingFace(shapeA.getPlanes(), shapeA.m_faces.m_size, nearestOnAinA, supportingFace);
        faceIdA = static_cast<hkUint32>(supportingFace);

        int minAngleA;
        shapeA.hknpConvexPolytopeShape::getFaceInfo(faceIdA, planeAinA, minAngleA);
        cvxCache->m_normal.pack(normalWorld);
        cvxCache->m_angularTim = static_cast<hkUint8>(hknpCvxCollisionProcessHelper::calcAngTim(minAngleA, planeAinA,
            normalInA));

        cvxCache->m_faceIndices = static_cast<hkUint16>(faceIdA);
    }

FACE_INTERSECT:
    {
        hkVector4f planeAinAMem;
        hkcdVertex vAInMemory[16];
        int numVerticesA = shapeA.getFaceVertices(faceIdA, planeAinAMem, vAInMemory);

        // Select the vertices of face A inside the quad edge planes.
        hkUint8 selectedVertices[16];
        hkSimdFloat32 vertexDistanceToPlane[16];
        int numSelectedVertices = 0;
        int newMask = 0;
        hkSimdFloat32 minEdgeDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
        hkSimdFloat32 minDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
        int closestPoint = -1;
        // Q14: Start the output pointer on a nonempty face and advance the mask before the index.
        int bit = 1, index = 0;
        if (index < numVerticesA)
        {
            hkUint8* selectedVertex = selectedVertices;
            for (; index < numVerticesA; bit += bit, ++index)
            {
                hkVector4f p = vAInMemory[index];
                hkSimdFloat32 vdtop = normalInA.dot4xyz1(p);
                hkSimdFloat32 absVdtop;
                absVdtop.setAbs(vdtop);

                hkVector4f tolerance;
                tolerance.setAll(absVdtop * hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>() +
                    hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
                hkVector4f edgeDistances0;
                edgeDistances0._setTransformedPos(edgePlanesInA, p);
                hkVector4f edgeDistances1;
                edgeDistances1.setAdd(edgeDistances0, velOffsetOfEdgePlanes);
                hkVector4f edgeDistances;
                edgeDistances.setMin(edgeDistances0, edgeDistances1);
                vertexDistanceToPlane[index] = vdtop;

                if (edgeDistances.allLess<4>(tolerance))
                {
                    if (vdtop.isLess(minDistance))
                    {
                        minDistance = vdtop;
                        closestPoint = numSelectedVertices;
                    }
                    newMask |= bit;
                    *selectedVertex = static_cast<hkUint8>(index);
                    ++numSelectedVertices;
                    ++selectedVertex;
                }
                else
                {
                    minEdgeDistance.setMin(minEdgeDistance, edgeDistances.horizontalMax<4>());
                }
            }
        }

        cvxCache->m_scratch2.m_cvxCvx.m_contactCacheMaxAngTim = 0x33;

        // The original reads before testing the count. With no selection closestPoint is -1,
        // so this reads before the array. The cache then gets 0xff.
        int startVertex = selectedVertices[closestPoint];
        if (numSelectedVertices > 4)
        {
            startVertex = findBestQuad(selectedVertices, numSelectedVertices, &newMask, closestPoint,
                sharedData.m_solverInfo->m_collisionAccuracy, vAInMemory, numVerticesA, vertexDistanceToPlane,
                cvxCache, planeAinA, *cdBodyA.m_transform);
            numSelectedVertices = 4;
            cvxCache->m_scratch2.m_cvxCvx.m_contactCacheMaxAngTim = 5;
        }
        cvxCache->m_startPointIndex = (numSelectedVertices == 4) ? static_cast<hkUint8>(startVertex) :
            static_cast<hkUint8>(0xff);

        // Q14: Copy the final contact count before testing for an empty manifold.
        numContactPoints = numSelectedVertices;
        if (numContactPoints == 0)
        {
            hknpMotionUtil::convertDistanceToLinearTIM(*sharedData.m_solverInfo, minEdgeDistance,
                cvxCache->m_linearTim);
        }
        else
        {
            hkSimdFloat32 radiusA;
            radiusA.load<1>(&shapeA.m_convexRadius);
            hkSimdFloat32 radiusB;
            radiusB.load<1>(&shapeB.m_convexRadius);
            hkSimdFloat32 radiusSum = radiusA + radiusB;
            int oldMask = *cvxCache->getVertexMask();

            manifoldOut->m_numPoints = numSelectedVertices;

            hkSimdFloat32 closestDist = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
            for (int i = 0; i < numSelectedVertices; i++)
            {
                int index = selectedVertices[i];
                hkVector4f pos;
                pos.setSubMul(vAInMemory[index], normalInA, vertexDistanceToPlane[index] - radiusB);
                hkSimdFloat32 dist = vertexDistanceToPlane[index] - radiusSum;
                hkVector4f posWs;
                posWs._setTransformedPos(*cdBodyA.m_transform, pos);
                manifoldOut->m_positions[i] = posWs;
                closestDist.setMin(dist, closestDist);
                dist.store<1>(&manifoldOut->m_distances[i]);
            }
            closestDist.store<1>(&manifoldOut->m_minimumDistance);

            int numContactPointsPadded = (numSelectedVertices + 3) & ~3;
            for (int i = numSelectedVertices; i < numContactPointsPadded; i++)
            {
                manifoldOut->m_positions[i] = manifoldOut->m_positions[0];
                manifoldOut->m_distances[i] = manifoldOut->m_distances[0];
            }

            hkVector4f normalWs;
            normalWs._setRotatedDir(cdBodyA.m_transform->getRotation(), normalInA);
            manifoldOut->m_normal = normalWs;
            manifoldOut->m_weldNormal = normalWs;
            manifoldOut->m_numVerticesOfQuad = 0;

            if (origFaceIdA != faceIdA)
            {
                *cvxCache->getVertexMask() = newMask;
                cvxCache->setNumContactPoints(numSelectedVertices, true);
                manifoldOut->m_isNewSurface = 1;
            }
            else if (newMask != oldMask)
            {
                *cvxCache->getVertexMask() = newMask;

                // Move the solver properties of surviving points to their new slots.
                __declspec(align(16)) hkUint8 indexToOldPropertyIndex[16];
                hkString::memCpy16<16>(indexToOldPropertyIndex, DAT_143833dd0);
                {
                    int oldNum = 0;
                    int index = 0;
                    for (int bit = 1; oldMask; bit += bit, index++)
                    {
                        if (oldMask & bit)
                        {
                            oldMask -= bit;
                            indexToOldPropertyIndex[index] = static_cast<hkUint8>(oldNum++);
                        }
                    }
                }

                __declspec(align(16)) char propertyBuffer[192];
                cvxCache->copySolverProperties(propertyBuffer);

                // Q14: Capture the previous count once before computing both offsets.
                const int oldNumContactPoints = cvxCache->getNumContactPoints();
                hknpContactPointSolverProperties* oldProperties =
                    reinterpret_cast<hknpContactPointSolverProperties*>(propertyBuffer);
                const float* oldDistanceOffset = oldProperties->getDistanceOffsets(oldNumContactPoints);
                const float* oldPrevFrameRhs = oldProperties->getPrevFrameRhs(oldNumContactPoints);

                cvxCache->setNumContactPoints(numSelectedVertices, false);

                float* newImpulses = cvxCache->getImpulsesApplied();
                float* newDistanceOffset = cvxCache->getDistanceOffsets();
                float* newPrevFrameRhs = cvxCache->getPreviousFrameRhs();

                for (int i = 0; i < numSelectedVertices; i++)
                {
                    int oldPropIndex = indexToOldPropertyIndex[selectedVertices[i]];
                    if (oldPropIndex != 0xff)
                    {
                        newImpulses[i] = oldProperties->getImpulsesApplied()[oldPropIndex];
                        newDistanceOffset[i] = oldDistanceOffset[oldPropIndex];
                        newPrevFrameRhs[i] = oldPrevFrameRhs[oldPropIndex];
                    }
                }
            }
        }
    }

END_OF_FUNCTION:
    int numManifoldsGenerated = 0;
    numManifoldsGenerated = setupManifoldAndCvxManifoldCache(tl, sharedData, cdBodyA, cdBodyB,
        delayProcessCallback, numContactPoints, cvxCache, cacheOnPpu, cvxCache->m_qualityFlagsOrTriggerFlags.get(),
        manifoldOut, numManifoldsGenerated);
    return numManifoldsGenerated;
}
}   // namespace f4m_14190f250

// @f4 0x1419109f0
// hknpCollision2dUtil_computePlanesInA   hknpcollision2dfastprocessutil.inl:46
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141910a00 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hknpCollision2dUtil_computePlanesInA (0x141910a00, 349 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  
// params:     bothShapesAreConvexPolytope, shapeA, faceA, shapeB, faceB, aTb, planeAinAout, minAngleAOut, planeBinAout, minAngleBOut
// locals:     planeBinB, minAngleBOutMem, minAngleAOutMem, planeAinAMem, planeBinBMem  (names only: the PDB facts carry no local types)
// inlined:    getFaceInfo, transformPlaneEquation, load
// vcalls:     through vtable slots +0x68 (slot 13)
// lines:      22 statement groups from the dev PDB line table (1.10.155 rva 0x19109f0, identical)
//   +0x00..+0x17 hknpcollision2dfastprocessutil.inl:46  7 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x18..+0x1b hknpcollision2dfastprocessutil.inl:48  2 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x1c..+0x4c hknpcollision2dfastprocessutil.inl:51  10 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x4d..+0x4f hknpcollision2dfastprocessutil.inl:52  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x50..+0x51 hknpcollision2dfastprocessutil.inl:51  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x52..+0x81 hknpcollision2dfastprocessutil.inl:52  11 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x82..+0x83 hknpcollision2dfastprocessutil.inl:54  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x84..+0x9d hknpcollision2dfastprocessutil.inl:59  6 ins  calls qword ptr [rax + 0x68]  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x9e..+0xa9 hknpcollision2dfastprocessutil.inl:62  2 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xaa..+0xae hknpcollision2dfastprocessutil.inl:61  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xaf..+0xb0 hknpcollision2dfastprocessutil.inl:62  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xb1..+0xc5 hknpcollision2dfastprocessutil.inl:64  6 ins  calls qword ptr [rax + 0x68]  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xc6..+0xcd hknpcollision2dfastprocessutil.inl:66  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xce..+0xd5 hknpcollision2dfastprocessutil.inl:67  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xd6..+0xdd hknpcollision2dfastprocessutil.inl:66  2 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xde..+0xe3 hknpcollision2dfastprocessutil.inl:67  2 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xe4..+0xeb hknpcollision2dfastprocessutil.inl:69  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xec..+0xf0 hknpcollision2dfastprocessutil.inl:70  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xf1..+0x14a hknpcollision2dfastprocessutil.inl:69  25 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x14b..+0x14f hknpcollision2dfastprocessutil.inl:70  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x150..+0x156 hknpcollision2dfastprocessutil.inl:69  2 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x157..+0x15c hknpcollision2dfastprocessutil.inl:70  3 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   statement order: 46 48 51 52 51 52 54 59 62 61 62 64 66 67 66 67 69 70 69 70 69 70
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hknpCollision2DFastProcessUtil.obj  (module hknpCollision2DFastProcessUtil.obj, compiler 17.0.61219.0, build_diff identical, tier high)
// source:     Havok/Physics/Internal/Collide/Agent/ProcessCollision2DFast/hknpCollision2DFastProcessUtil.cpp
// flags:      -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_PHYSICS_BUILD HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION _UNICODE UNICODE
// types:      0 defined here, 0 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif


class hkcdVertex : public hkVector4f
{
public:
};
class hknpShapeSignals;
class hknpShapeKeyMask;
struct hknpCollisionDispatchType
{
    enum Enum {};
};
struct hknpShapeType
{
    enum Enum {};
};
class hkRefCountedProperties;
template<class T0> class hkRelArray
{
public:
    inline const T0& operator[](int index) const { return ((const T0*)((const char*)this + m_offset))[index]; }
    unsigned short m_size;
    unsigned short m_offset;
};
class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum {};
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const & transform, hkAabb & aabbOut) const;
    virtual hknpShapeSignals * getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual hkcdVertex const * getSupportVertices(hkcdVertex * vertexBuffer, int bufferSize) const;
    virtual void getSupportingVertex(hkVector4f const & direction, hkcdVertex * vertexBufferOut) const;
    virtual void convertVertexIdsToVertices(unsigned char const * ids, int numIds, hkcdVertex * verticesOut) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int faceId, hkVector4f & planeOut, int & minAngleOut) const;
    hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
    unsigned char m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    hkRefCountedProperties* m_properties;
    unsigned char pad_0028[0x8];
};
class hknpConvexShape : public hknpShape
{
public:
    hkRelArray<hkcdVertex> m_vertices;
    unsigned char pad_0034[0xc];
};
class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face
    {
        unsigned short m_firstIndex;
        unsigned char m_numIndices;
        unsigned char m_minHalfAngle;
    };
    inline void getFaceInfo(int faceId, hkVector4f & planeOut, int & minAngleOut) const
    {
        planeOut = m_planes[faceId];
        minAngleOut = m_faces[faceId].m_minHalfAngle;
    }
    hkRelArray<hkVector4f> m_planes;
    hkRelArray<hknpConvexPolytopeShape::Face> m_faces;
    hkRelArray<unsigned char> m_indices;
};
typedef char sz_shape[sizeof(hknpConvexPolytopeShape) == 80 ? 1 : -1];
typedef char off_planes[offsetof(hknpConvexPolytopeShape, m_planes) == 64 ? 1 : -1];

void hknpCollision2dUtil_computePlanesInA(int bothShapesAreConvexPolytope, hknpShape const * shapeA, int faceA, hknpShape const * shapeB, int faceB, hkTransformf const & aTb, hkVector4f * planeAinAout, int * minAngleAOut, hkVector4f * planeBinAout, int * minAngleBOut)
{
    hkVector4f planeBinB;
    if (bothShapesAreConvexPolytope)
    {
        const hknpConvexPolytopeShape* polyA = static_cast<const hknpConvexPolytopeShape*>(shapeA);
        const hknpConvexPolytopeShape* polyB = static_cast<const hknpConvexPolytopeShape*>(shapeB);
        polyB->hknpConvexPolytopeShape::getFaceInfo(faceB, planeBinB, *minAngleBOut);
        polyA->hknpConvexPolytopeShape::getFaceInfo(faceA, *planeAinAout, *minAngleAOut);
    }
    else
    {
        int minAngleBOutMem;
        hkVector4f planeBinBMem;
        shapeB->getFaceInfo(faceB, planeBinBMem, minAngleBOutMem);
        planeBinB = planeBinBMem;
        *minAngleBOut = minAngleBOutMem;
        int minAngleAOutMem;
        hkVector4f planeAinAMem;
        shapeA->getFaceInfo(faceA, planeAinAMem, minAngleAOutMem);
        *planeAinAout = planeAinAMem;
        *minAngleAOut = minAngleAOutMem;
    }
    hkVector4fUtil::transformPlaneEquation(aTb, planeBinB, *planeBinAout);
}
}   // namespace f4m_141910a00
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141911d80
// hkVector4UtilImpl<float>::calculatePerpendicularNormalizedVectors<1>   hkvector4util.inl:563
namespace f4m_141911d90 {
// src: PC_PDB_2019 0x141911d90
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_3[16 * 4]; }
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f
#define g_intVectorConstants two23_f
#define hkSse_sinCoeff0 hkMath_hkSse_sinCoeff0
#define hkSse_sinCoeff1 hkMath_hkSse_sinCoeff1
#define hkSse_sinCoeff2 hkMath_hkSse_sinCoeff2
#define hkSse_cosCoeff0 hkMath_hkSse_cosCoeff0
#define hkSse_cosCoeff1 hkMath_hkSse_cosCoeff1
#define hkSse_cosCoeff2 hkMath_hkSse_cosCoeff2
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_pi hkMath_hkSse_pi
#define hkSse_twoPi hkMath_hkSse_twoPi
#define hkSse_piOver2 hkMath_hkSse_piOver2
#define hkSse_fourOverPi hkMath_hkSse_fourOverPi
#define hkSse_DP1 hkMath_hkSse_DP1
#define hkSse_DP2 hkMath_hkSse_DP2
#define hkSse_DP3 hkMath_hkSse_DP3
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_intOne hkMath_hkSse_intOne
#define hkSse_D_sinCoeff0 hkMath_hkSse_D_sinCoeff0
#define hkSse_D_sinCoeff1 hkMath_hkSse_D_sinCoeff1
#define hkSse_D_sinCoeff2 hkMath_hkSse_D_sinCoeff2
#define hkSse_D_sinCoeff3 hkMath_hkSse_D_sinCoeff3
#define hkSse_D_sinCoeff4 hkMath_hkSse_D_sinCoeff4
#define hkSse_D_sinCoeff5 hkMath_hkSse_D_sinCoeff5
#define hkSse_D_cosCoeff0 hkMath_hkSse_D_cosCoeff0
#define hkSse_D_cosCoeff1 hkMath_hkSse_D_cosCoeff1
#define hkSse_D_cosCoeff2 hkMath_hkSse_D_cosCoeff2
#define hkSse_D_cosCoeff3 hkMath_hkSse_D_cosCoeff3
#define hkSse_D_cosCoeff4 hkMath_hkSse_D_cosCoeff4
#define hkSse_D_cosCoeff5 hkMath_hkSse_D_cosCoeff5
#define hkSse_D_atanP0 DAT_142db9f90
#define hkSse_D_atanP1 DAT_142db9fa0
#define hkSse_D_atanP2 DAT_142db9fb0
#define hkSse_D_atanP3 DAT_142db9fc0
#define hkSse_D_atanP4 DAT_142db9fd0
#define hkSse_D_atanQ1 DAT_142db9fe0
#define hkSse_D_atanQ2 DAT_142db9ff0
#define hkSse_D_atanQ3 DAT_142dba000
#define hkSse_D_atanQ4 DAT_142dba010
#define hkSse_D_atanQ5 DAT_142dba020
#define hkSse_D_twoPi hkMath_hkSse_D_twoPi
#define hkSse_D_pi hkMath_hkSse_D_pi
#define hkSse_D_piOver2 hkMath_hkSse_D_piOver2
#define hkSse_D_piOver4 hkMath_hkSse_D_piOver4
#define hkSse_D_fourOverPi hkMath_hkSse_D_fourOverPi
#define hkSse_D_DP1 hkMath_hkSse_D_DP1
#define hkSse_D_DP2 hkMath_hkSse_D_DP2
#define hkSse_D_DP3 hkMath_hkSse_D_DP3
#define hkSse_doubleHalf hkMath_hkSse_doubleHalf
#define hkSse_doubleOne hkMath_hkSse_doubleOne
#define hkSse_D_signMask hkMath_hkSse_D_signMask

static auto s_fn = &hkVector4UtilImpl<float>::calculatePerpendicularNormalizedVectors<1>;
extern "C" void* g_ref = &s_fn;
}   // namespace f4m_141911d90

// @f4 0x1419134c0
// computeMinMax   hknpfullmanifoldutil.inl:183
namespace f4m_1419134d0 {
// src: PC_PDB_2019 0x1419134d0
void computeMinMax(hk4xVector2f const& vertsA, hk4xVector2f const& vertsB, hk4xVector2f const& edgeDirectionsA4, hk4xVector2f const& edgeDirectionsB4, hk4xVector2f const& edgeDirectionsB4normalized, hkVector4f& mins, hkVector4f& maxs, hkVector4f& distAToB)
{
	hk4xVector2f diff;
	diff.setSub(vertsB, vertsA);

	hkVector4f distBToA;
	hk4xVector2f::dotPerpendicular(diff, edgeDirectionsA4, distBToA);
	hk4xVector2f::dotPerpendicular(diff, edgeDirectionsB4normalized, distAToB);

	hkVector4f denom;
	hk4xVector2f::dotPerpendicular(edgeDirectionsA4, edgeDirectionsB4, denom);

	hkVector4fComparison isZero = denom.equalZero();

	hkVector4f denomInv;
	denomInv.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(denom);
	hkVector4f noInf = denomInv;
	denomInv.setSelect(isZero, hkVector4f::getConstant<HK_QUADREAL_HIGH>(), noInf);

	hkVector4fComparison less0 = denom.lessZero();
	hkVector4f fractions;
	fractions.setMul(denomInv, distBToA);

	mins = fractions;
	mins.zeroIfTrue(less0);
	maxs.setSelect(less0, fractions, hkVector4f::getConstant<HK_QUADREAL_1>());
}
}   // namespace f4m_1419134d0

// @f4 0x141913590
// hkVector4UtilImpl<float>::computeQuadEdgePlanes   hkvector4util.inl:1599
namespace f4m_1419135a0 {
// src: PC_PDB_2019 0x1419135a0
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_3[16 * 4]; }
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f
#define g_intVectorConstants two23_f
#define hkSse_sinCoeff0 hkMath_hkSse_sinCoeff0
#define hkSse_sinCoeff1 hkMath_hkSse_sinCoeff1
#define hkSse_sinCoeff2 hkMath_hkSse_sinCoeff2
#define hkSse_cosCoeff0 hkMath_hkSse_cosCoeff0
#define hkSse_cosCoeff1 hkMath_hkSse_cosCoeff1
#define hkSse_cosCoeff2 hkMath_hkSse_cosCoeff2
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_pi hkMath_hkSse_pi
#define hkSse_twoPi hkMath_hkSse_twoPi
#define hkSse_piOver2 hkMath_hkSse_piOver2
#define hkSse_fourOverPi hkMath_hkSse_fourOverPi
#define hkSse_DP1 hkMath_hkSse_DP1
#define hkSse_DP2 hkMath_hkSse_DP2
#define hkSse_DP3 hkMath_hkSse_DP3
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_intOne hkMath_hkSse_intOne
#define hkSse_D_sinCoeff0 hkMath_hkSse_D_sinCoeff0
#define hkSse_D_sinCoeff1 hkMath_hkSse_D_sinCoeff1
#define hkSse_D_sinCoeff2 hkMath_hkSse_D_sinCoeff2
#define hkSse_D_sinCoeff3 hkMath_hkSse_D_sinCoeff3
#define hkSse_D_sinCoeff4 hkMath_hkSse_D_sinCoeff4
#define hkSse_D_sinCoeff5 hkMath_hkSse_D_sinCoeff5
#define hkSse_D_cosCoeff0 hkMath_hkSse_D_cosCoeff0
#define hkSse_D_cosCoeff1 hkMath_hkSse_D_cosCoeff1
#define hkSse_D_cosCoeff2 hkMath_hkSse_D_cosCoeff2
#define hkSse_D_cosCoeff3 hkMath_hkSse_D_cosCoeff3
#define hkSse_D_cosCoeff4 hkMath_hkSse_D_cosCoeff4
#define hkSse_D_cosCoeff5 hkMath_hkSse_D_cosCoeff5
#define hkSse_D_atanP0 DAT_142db9f90
#define hkSse_D_atanP1 DAT_142db9fa0
#define hkSse_D_atanP2 DAT_142db9fb0
#define hkSse_D_atanP3 DAT_142db9fc0
#define hkSse_D_atanP4 DAT_142db9fd0
#define hkSse_D_atanQ1 DAT_142db9fe0
#define hkSse_D_atanQ2 DAT_142db9ff0
#define hkSse_D_atanQ3 DAT_142dba000
#define hkSse_D_atanQ4 DAT_142dba010
#define hkSse_D_atanQ5 DAT_142dba020
#define hkSse_D_twoPi hkMath_hkSse_D_twoPi
#define hkSse_D_pi hkMath_hkSse_D_pi
#define hkSse_D_piOver2 hkMath_hkSse_D_piOver2
#define hkSse_D_piOver4 hkMath_hkSse_D_piOver4
#define hkSse_D_fourOverPi hkMath_hkSse_D_fourOverPi
#define hkSse_D_DP1 hkMath_hkSse_D_DP1
#define hkSse_D_DP2 hkMath_hkSse_D_DP2
#define hkSse_D_DP3 hkMath_hkSse_D_DP3
#define hkSse_doubleHalf hkMath_hkSse_doubleHalf
#define hkSse_doubleOne hkMath_hkSse_doubleOne
#define hkSse_D_signMask hkMath_hkSse_D_signMask

static auto s_fn = &hkVector4UtilImpl<float>::computeQuadEdgePlanes;
extern "C" void* g_ref = &s_fn;
}   // namespace f4m_1419135a0

// @f4 0x1419138c0
// hkVector4UtilImpl<float>::cross_4vs1   hkvector4util.inl:1510
namespace f4m_1419138d0 {
// src: PC_PDB_2019 0x1419138d0

static auto s_fn = &hkVector4UtilImpl<float>::cross_4vs1;
extern "C" void* g_ref = &s_fn;
}   // namespace f4m_1419138d0

// @f4 0x141913a80
// hkVector4UtilImpl<float>::dot4xyz1_1vs4   hkvector4util.inl:1402
namespace f4m_141913a90 {
class hkVector4f
{
public:
    __m128 m_quad;
};

template<typename FT>
class hkVector4UtilImpl
{
public:
    static void dot3_1vs4(const hkVector4f& vectorIn, const hkVector4f& a0, const hkVector4f& a1,
                          const hkVector4f& a2, const hkVector4f& a3, hkVector4f& dotsOut)
    {
        const __m128 m0 = _mm_mul_ps(a0.m_quad, vectorIn.m_quad);
        const __m128 m1 = _mm_mul_ps(a1.m_quad, vectorIn.m_quad);
        const __m128 m2 = _mm_mul_ps(a2.m_quad, vectorIn.m_quad);
        const __m128 m3 = _mm_mul_ps(a3.m_quad, vectorIn.m_quad);
        const __m128 tmp0 = _mm_shuffle_ps(m0, m1, _MM_SHUFFLE(1, 0, 1, 0));
        const __m128 tmp1 = _mm_shuffle_ps(m0, m1, _MM_SHUFFLE(3, 2, 3, 2));
        const __m128 tmp2 = _mm_shuffle_ps(m2, m3, _MM_SHUFFLE(1, 0, 1, 0));
        const __m128 tmp3 = _mm_shuffle_ps(m2, m3, _MM_SHUFFLE(3, 2, 3, 2));
        const __m128 x = _mm_shuffle_ps(tmp0, tmp2, _MM_SHUFFLE(2, 0, 2, 0));
        const __m128 y = _mm_shuffle_ps(tmp0, tmp2, _MM_SHUFFLE(3, 1, 3, 1));
        const __m128 z = _mm_shuffle_ps(tmp1, tmp3, _MM_SHUFFLE(2, 0, 2, 0));
        dotsOut.m_quad = _mm_add_ps(_mm_add_ps(x, y), z);
    }

    // The dot products of vectorIn.xyz with a0..a3, plus vectorIn.w.
    // src: PC_PDB_2019 0x141913a90
    static void dot4xyz1_1vs4(const hkVector4f& vectorIn, const hkVector4f& a0, const hkVector4f& a1,
                              const hkVector4f& a2, const hkVector4f& a3, hkVector4f& dotsOut)
    {
        hkVector4f dots3;
        dot3_1vs4(vectorIn, a0, a1, a2, a3, dots3);
        const __m128 w = _mm_shuffle_ps(vectorIn.m_quad, vectorIn.m_quad, _MM_SHUFFLE(3, 3, 3, 3));
        dotsOut.m_quad = _mm_add_ps(dots3.m_quad, w);
    }
};

template void hkVector4UtilImpl<float>::dot4xyz1_1vs4(const hkVector4f& vectorIn, const hkVector4f& a0, const hkVector4f& a1,
                                                      const hkVector4f& a2, const hkVector4f& a3, hkVector4f& dotsOut);
}   // namespace f4m_141913a90

// @f4 0x1419152b0
// hknpConvexShapeUtil::getSupportingFace   hknpconvexshapeutil.inl:167
namespace f4m_1419152c0 {
extern __declspec(align(16)) const hkUint32 DAT_142dccd40[4];

class hknpConvexShapeUtil {
public:
    static void getSupportingFace(const hkVector4f* __restrict planeA, int facesA, const hkVector4f& surfacePointA, int& faceAOut);
};

// src: PC_PDB_2019 0x1419152c0
void hknpConvexShapeUtil::getSupportingFace(const hkVector4f* __restrict planeA, int facesA, const hkVector4f& surfacePointA, int& faceAOut)
{

    int numFacesAminus4 = facesA - 4;
    hkVector4f pA;
    pA.setXYZ_W(surfacePointA, hkVector4f::getConstant<HK_QUADREAL_1>());

    hkVector4f bestDotA;
    hkVector4fUtil::dot4_4vs4(
        planeA[numFacesAminus4], pA,
        planeA[numFacesAminus4 + 1], pA,
        planeA[numFacesAminus4 + 2], pA,
        planeA[numFacesAminus4 + 3], pA,
        bestDotA);

    hkIntVector stepIndices;
    stepIndices.splatImmediate32<4>();
    hkIntVector curIndices = *reinterpret_cast<const hkIntVector*>(DAT_142dccd40);
    hkIntVector bestIndicesA;
    bestIndicesA.setAll(numFacesAminus4);
    bestIndicesA.setAddU32(bestIndicesA, curIndices);

    for (int i = numFacesAminus4; i > 0; i -= 4)
    {
        hkVector4f curDot;
        hkVector4fUtil::dot4_4vs4(planeA[0], pA, planeA[1], pA, planeA[2], pA, planeA[3], pA, curDot);
        hkVector4fComparison comp = bestDotA.less(curDot);
        bestDotA.setSelect(comp, curDot, bestDotA);
        bestIndicesA.setSelect(comp, curIndices, bestIndicesA);
        curIndices.setAddU32(curIndices, stepIndices);
        planeA += 4;
    }

    faceAOut = bestIndicesA.getComponentAtVectorMax(bestDotA);

}
}   // namespace f4m_1419152c0

// @f4 0x1419154e0
// hknpCollision2DFastProcessUtil_checkIfBestQuadIsStillValid   hknpcollision2dfastprocessutil.inl:447
namespace f4m_1419154f0 {
class hknpModifierSharedData
{
public:
    hkPadSpu<void*> m_lastFrameContactData;   // 0x00
    hkPadSpu<void*> m_spaceSplitter;   // 0x08
    hkPadSpu<unsigned int> m_spaceSplitterSize;   // 0x10
    hkPadSpu<const hknpSolverInfo*> m_solverInfo;   // 0x18
    hkSimdFloat32 m_collisionTolerance;   // 0x20
};

struct hknpConvexConvexManifoldCollisionCache
{
    hkUint8 m_manifoldCollisionCache[0x50];   // 0x00 hknpManifoldCollisionCache base
    hkUint16 m_normal[3];   // 0x50
    hkUint16 m_faceIndices;   // 0x56
    hkUint8 m_bestQuad[4];   // 0x58
};

struct hknpManifoldUtilVertices
{
    hkVector4f m_normalWs;   // 0x00
    hkVector4f m_uAxisWs;   // 0x10
    hkVector4f m_vAxisWs;   // 0x20
    hkVector4f m_pos0Ws;   // 0x30
    hkSimdFloat32 m_minDistance;   // 0x40
    hkVector4f m_distancesB[5];   // 0x50
    hkVector4fComparison m_isValid[12];   // 0xa0
    float m_distancesABB[48];   // 0x160
};

// src: PC_PDB_2019 0x1419154f0 (inlined)
static __forceinline int vertexIsValid(const hknpManifoldUtilVertices& vertices, int index)
{
    return ((const int*)vertices.m_isValid)[index];
}

// src: PC_PDB_2019 0x1419154f0 (inlined)
static __forceinline hkSimdFloat32 closestDistanceOf4Points(const hknpManifoldUtilVertices& vertices, int a, int b, int c, int d)
{
    const float* distances = vertices.m_distancesABB;   // name is a placeholder (not in PDB locals)
    hkSimdFloat32 da; da.load<1>(&distances[a]);
    hkSimdFloat32 db; db.load<1>(&distances[b]);
    hkSimdFloat32 dc; dc.load<1>(&distances[c]);
    hkSimdFloat32 dd; dd.load<1>(&distances[d]);
    hkSimdFloat32 dab; dab.setMin(da, db);
    hkSimdFloat32 dcd; dcd.setMin(dc, dd);
    hkSimdFloat32 result; result.setMin(dab, dcd);
    return result;
}

// src: PC_PDB_2019 0x1419154f0 inlinee, name truncated to "hknpCollision2DFastProcessUtil_c"; suffix reasoned from behaviour
static __forceinline int hknpCollision2DFastProcessUtil_calcNeighbourIndex(int b, int numVerticesB4, int numVerticesB)
{
    if (b >= numVerticesB4)
    {
        b -= numVerticesB4;
        return (b + 1 < numVerticesB) ? b + 1 : 0;
    }
    if (b > 0) return numVerticesB4 - 1 + b;
    return numVerticesB4 - 1 + numVerticesB;
}

// src: PC_PDB_2019 0x1419154f0
unsigned int hknpCollision2DFastProcessUtil_checkIfBestQuadIsStillValid(const hknpModifierSharedData& sharedData, hknpConvexConvexManifoldCollisionCache* __restrict manifoldCache, const hknpManifoldUtilVertices& manifoldVerticesInMemory, int numVerticesA4, int numVerticesB4, int numVerticesB, const hkSimdFloat32& closestActiveDistance)
{
    unsigned int closestPointisStillClosest = 0;
    int cachedBestQuad0 = manifoldCache->m_bestQuad[0];
    int cachedBestQuad1 = manifoldCache->m_bestQuad[1];
    int cachedBestQuad2 = manifoldCache->m_bestQuad[2];
    int cachedBestQuad3 = manifoldCache->m_bestQuad[3];
    int vI0 = vertexIsValid(manifoldVerticesInMemory, cachedBestQuad0);
    int vI1 = vertexIsValid(manifoldVerticesInMemory, cachedBestQuad1);
    int vI2 = vertexIsValid(manifoldVerticesInMemory, cachedBestQuad2);
    int vI3 = vertexIsValid(manifoldVerticesInMemory, cachedBestQuad3);
    int allValid = vI0 & vI1 & vI2 & vI3;
    if (!allValid)
    {
        if (!vI0)
        {
            if (cachedBestQuad0 < numVerticesA4) return 0;
            int b = hknpCollision2DFastProcessUtil_calcNeighbourIndex(cachedBestQuad0 - numVerticesA4, numVerticesB4, numVerticesB);
            b += numVerticesA4;
            if (!vertexIsValid(manifoldVerticesInMemory, b)) return 0;
            manifoldCache->m_bestQuad[0] = hkUint8(b);
        }
        if (!vI1)
        {
            if (cachedBestQuad1 < numVerticesA4) return 0;
            int b = hknpCollision2DFastProcessUtil_calcNeighbourIndex(cachedBestQuad1 - numVerticesA4, numVerticesB4, numVerticesB);
            b += numVerticesA4;
            if (!vertexIsValid(manifoldVerticesInMemory, b)) return 0;
            manifoldCache->m_bestQuad[1] = hkUint8(b);
        }
        if (!vI2)
        {
            if (cachedBestQuad2 < numVerticesA4) return 0;
            int b = hknpCollision2DFastProcessUtil_calcNeighbourIndex(cachedBestQuad2 - numVerticesA4, numVerticesB4, numVerticesB);
            b += numVerticesA4;
            if (!vertexIsValid(manifoldVerticesInMemory, b)) return 0;
            manifoldCache->m_bestQuad[2] = hkUint8(b);
        }
        if (!vI3)
        {
            if (cachedBestQuad3 < numVerticesA4) return 0;
            int b = hknpCollision2DFastProcessUtil_calcNeighbourIndex(cachedBestQuad3 - numVerticesA4, numVerticesB4, numVerticesB);
            b += numVerticesA4;
            if (!vertexIsValid(manifoldVerticesInMemory, b)) return 0;
            manifoldCache->m_bestQuad[3] = hkUint8(b);
        }
    }

    hkSimdFloat32 collisionAccuracy = sharedData.m_solverInfo->m_collisionAccuracy;
    hkSimdFloat32 closestManifoldDistance = closestDistanceOf4Points(manifoldVerticesInMemory, cachedBestQuad0, cachedBestQuad1, cachedBestQuad2, cachedBestQuad3);
    closestPointisStillClosest = closestManifoldDistance.isLess(collisionAccuracy + closestActiveDistance);
    return closestPointisStillClosest;
}
}   // namespace f4m_1419154f0

// @f4 0x141915bb0
// hk4xVector2f::set   hk4xvector2f.inl:82
namespace f4m_141915bc0 {
// src: PC_PDB_2019 0x141915bc0
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_3[16 * 4]; }
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f
#define hkSse_sinCoeff0 hkMath_hkSse_sinCoeff0
#define hkSse_sinCoeff1 hkMath_hkSse_sinCoeff1
#define hkSse_sinCoeff2 hkMath_hkSse_sinCoeff2
#define hkSse_cosCoeff0 hkMath_hkSse_cosCoeff0
#define hkSse_cosCoeff1 hkMath_hkSse_cosCoeff1
#define hkSse_cosCoeff2 hkMath_hkSse_cosCoeff2
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_pi hkMath_hkSse_pi
#define hkSse_twoPi hkMath_hkSse_twoPi
#define hkSse_piOver2 hkMath_hkSse_piOver2
#define hkSse_fourOverPi hkMath_hkSse_fourOverPi
#define hkSse_DP1 hkMath_hkSse_DP1
#define hkSse_DP2 hkMath_hkSse_DP2
#define hkSse_DP3 hkMath_hkSse_DP3
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_intOne hkMath_hkSse_intOne
#define hkSse_D_sinCoeff0 hkMath_hkSse_D_sinCoeff0
#define hkSse_D_sinCoeff1 hkMath_hkSse_D_sinCoeff1
#define hkSse_D_sinCoeff2 hkMath_hkSse_D_sinCoeff2
#define hkSse_D_sinCoeff3 hkMath_hkSse_D_sinCoeff3
#define hkSse_D_sinCoeff4 hkMath_hkSse_D_sinCoeff4
#define hkSse_D_sinCoeff5 hkMath_hkSse_D_sinCoeff5
#define hkSse_D_cosCoeff0 hkMath_hkSse_D_cosCoeff0
#define hkSse_D_cosCoeff1 hkMath_hkSse_D_cosCoeff1
#define hkSse_D_cosCoeff2 hkMath_hkSse_D_cosCoeff2
#define hkSse_D_cosCoeff3 hkMath_hkSse_D_cosCoeff3
#define hkSse_D_cosCoeff4 hkMath_hkSse_D_cosCoeff4
#define hkSse_D_cosCoeff5 hkMath_hkSse_D_cosCoeff5
#define hkSse_D_atanP0 DAT_142db9f90
#define hkSse_D_atanP1 DAT_142db9fa0
#define hkSse_D_atanP2 DAT_142db9fb0
#define hkSse_D_atanP3 DAT_142db9fc0
#define hkSse_D_atanP4 DAT_142db9fd0
#define hkSse_D_atanQ1 DAT_142db9fe0
#define hkSse_D_atanQ2 DAT_142db9ff0
#define hkSse_D_atanQ3 DAT_142dba000
#define hkSse_D_atanQ4 DAT_142dba010
#define hkSse_D_atanQ5 DAT_142dba020
#define hkSse_D_twoPi hkMath_hkSse_D_twoPi
#define hkSse_D_pi hkMath_hkSse_D_pi
#define hkSse_D_piOver2 hkMath_hkSse_D_piOver2
#define hkSse_D_piOver4 hkMath_hkSse_D_piOver4
#define hkSse_D_fourOverPi hkMath_hkSse_D_fourOverPi
#define hkSse_D_DP1 hkMath_hkSse_D_DP1
#define hkSse_D_DP2 hkMath_hkSse_D_DP2
#define hkSse_D_DP3 hkMath_hkSse_D_DP3
#define hkSse_doubleHalf hkMath_hkSse_doubleHalf
#define hkSse_doubleOne hkMath_hkSse_doubleOne
#define hkSse_D_signMask hkMath_hkSse_D_signMask

namespace HavokError { struct hkFileLine { const char* f; int l; }; }
namespace hkaQuantizedAnimationBuilder { struct Range { hkUint8 d[16]; }; }
namespace hkRadixSort { struct SortData32 { hkUint32 a, b; }; }
namespace hkTaskScheduler { struct TaskInfo { hkUint8 d[24]; }; }
struct hkMassElement { hkUint8 d[80]; };
namespace hknpShapeScalingUtil { struct ShapePair { hkUint8 d[16]; }; }
struct hknpMotion { hkUint8 d[160]; };

void (hk4xVector2f::*g_ref)(const hkVector4f&, const hkVector4f&, const hkVector4f&, const hkVector4f&, const hkVector4f&, const hkVector4f&) = &hk4xVector2f::set;
}   // namespace f4m_141915bc0

// @f4 0x141915dc0
// hkVector4UtilImpl<float>::setXAtVectorMax   hkvector4util.inl:1746
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141915dd0 {
// hkVector4UtilImpl<float>::setXAtVectorMax
// src: PC_PDB_2019 0x141915dd0 (Havok/Physics/Internal/Collide/Agent/ProcessCollision2DFast/hknpCollision2DFastProcessUtil.cpp);
// setSelect, setBroadcast, greater, setPermutation and setMax are inlined.

#define HK_FORCE_INLINE __forceinline

class hkVector4fComparison
{
public:
    __m128 m_mask;
};

class hkVector4f
{
public:
    HK_FORCE_INLINE void setPermutationZWZW(const hkVector4f& v) { m_quad = _mm_movehl_ps(v.m_quad, v.m_quad); }
    template <int I>
    HK_FORCE_INLINE void setBroadcast(const hkVector4f& v) { m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I)); }
    HK_FORCE_INLINE void setMax(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_max_ps(a.m_quad, b.m_quad); }
    HK_FORCE_INLINE hkVector4fComparison greater(const hkVector4f& a) const
    {
        hkVector4fComparison cmp;
        cmp.m_mask = _mm_cmpgt_ps(m_quad, a.m_quad);
        return cmp;
    }
    HK_FORCE_INLINE void setSelect(const hkVector4fComparison& comp, const hkVector4f& trueValue, const hkVector4f& falseValue)
    {
        m_quad = _mm_or_ps(_mm_and_ps(comp.m_mask, trueValue.m_quad), _mm_andnot_ps(comp.m_mask, falseValue.m_quad));
    }

    __m128 m_quad;
};

class hkIntVector
{
public:
    HK_FORCE_INLINE void setPermutationZWZW(const hkIntVector& v) { m_quad = _mm_shuffle_epi32(v.m_quad, _MM_SHUFFLE(3, 2, 3, 2)); }
    template <int I>
    HK_FORCE_INLINE void setBroadcast(const hkIntVector& v) { m_quad = _mm_shuffle_epi32(v.m_quad, _MM_SHUFFLE(I, I, I, I)); }
    HK_FORCE_INLINE void setSelect(const hkVector4fComparison& comp, const hkIntVector& trueValue, const hkIntVector& falseValue)
    {
        const __m128i mask = _mm_castps_si128(comp.m_mask);
        m_quad = _mm_or_si128(_mm_and_si128(mask, trueValue.m_quad), _mm_andnot_si128(mask, falseValue.m_quad));
    }

    __m128i m_quad;
};

template <typename FT>
struct hkVector4UtilImpl
{
    static void setXAtVectorMax(const hkVector4f& check, hkIntVector& iVinOut, hkVector4f& v0InOut, hkVector4f& v1InOut);
};

template <>
void hkVector4UtilImpl<float>::setXAtVectorMax(const hkVector4f& check, hkIntVector& iVinOut, hkVector4f& v0InOut, hkVector4f& v1InOut)
{
    // X/Y against Z/W
    hkVector4f checkZW; checkZW.setPermutationZWZW(check);
    const hkVector4fComparison cmpZW = checkZW.greater(check);
    hkVector4f maxXY; maxXY.setMax(checkZW, check);

    hkIntVector iZW; iZW.setPermutationZWZW(iVinOut);
    hkIntVector iXY; iXY.setSelect(cmpZW, iZW, iVinOut);
    hkVector4f v0ZW; v0ZW.setPermutationZWZW(v0InOut);
    hkVector4f v0XY; v0XY.setSelect(cmpZW, v0ZW, v0InOut);
    hkVector4f v1ZW; v1ZW.setPermutationZWZW(v1InOut);
    hkVector4f v1XY; v1XY.setSelect(cmpZW, v1ZW, v1InOut);

    // X against Y
    hkVector4f maxY; maxY.setBroadcast<1>(maxXY);
    const hkVector4fComparison cmpY = maxY.greater(maxXY);

    hkIntVector iY; iY.setBroadcast<1>(iXY);
    iVinOut.setSelect(cmpY, iY, iXY);
    hkVector4f v0Y; v0Y.setBroadcast<1>(v0XY);
    v0InOut.setSelect(cmpY, v0Y, v0XY);
    hkVector4f v1Y; v1Y.setBroadcast<1>(v1XY);
    v1InOut.setSelect(cmpY, v1Y, v1XY);
}
}   // namespace f4m_141915dd0
#pragma pop_macro("HK_FORCE_INLINE")
