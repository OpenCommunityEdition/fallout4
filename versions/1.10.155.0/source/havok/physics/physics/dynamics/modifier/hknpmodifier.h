#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/physics/physics/dynamics/body/hknpbodyquality.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionid.h"
#include "havok/physics/physics/hknptypes.h"

class hkVector4f;
class hknpModifierSharedData;
class hknpSimulationThreadContext;
class hkpSolverResults;
struct hknpAabbQuery;
struct hknpCdBody;
struct hknpCdBodyBase;
struct hknpCollisionCache;
struct hknpConstraintIdDiscriminant;
struct hknpContactJacobian;
struct hknpImmediateConstraintIdDiscriminant;
struct hknpManifold;
struct hknpManifoldCollisionCache;
struct hknpShapeQueryInfo;
struct hknpSolverInfo;
struct hknpStreamContactJacobian;
template <int SIZE> struct hknpMxContactJacobianBase;

class hknpModifier {
public:
    enum FunctionType {
        FUNCTION_MANIFOLD_CREATED_OR_DESTROYED,
        FUNCTION_MANIFOLD_PROCESS,
        FUNCTION_POST_CONTACT_JACOBIAN_SETUP,
        FUNCTION_POST_CONTACT_JACOBIAN_REUSED,
        FUNCTION_POST_CONTACT_SOLVE,
        FUNCTION_POST_CONTACT_IMPULSE_CLIPPED,
        FUNCTION_POST_CONSTRAINT_EXPORT,
        FUNCTION_POST_COMPOSITE_QUERY_AABB,
        FUNCTION_MODIFY_MOTION_GRAVITY,
        FUNCTION_CACHE_DEACTIVATED_OR_REACTIVATED,
        FUNCTION_MAX,
    };
    struct ManifoldCreatedCallbackInput {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ManifoldCreatedCallbackInput);
        hknpManifoldCollisionCache *m_collisionCache;
        hknpManifoldCollisionCache *m_collisionCacheInMainMemory;
        hknpManifold *m_manifold;
    };
    struct ContactSolverCallbackInput {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ContactSolverCallbackInput);
        const hknpStreamContactJacobian *getJacobianStream() const;
        const hknpMxContactJacobianBase<1> *getJacobianMx() const;
        const hknpContactJacobian *m_contactJacobian;
        const hknpContactJacobian *m_contactJacobianInMainMemory;
        hknpManifoldCollisionCache *m_collisionCache;
        int m_manifoldIndex;
        unsigned int m_wasImpulseClipped;
    };
    struct ConstraintSolverCallbackInput {
        hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> m_constraintId;
        hkHandle<unsigned short, 65535, hknpImmediateConstraintIdDiscriminant> m_immediateId;
    };
    virtual ~hknpModifier() {}
    virtual int getEnabledFunctions() = 0;
    virtual void manifoldCreatedCallback(const hknpSimulationThreadContext &tl, const hknpModifierSharedData &sharedData, const hknpCdBody &cdBodyA, const hknpCdBody &cdBodyB, ManifoldCreatedCallbackInput *input) {}
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext &tl, const hknpModifierSharedData &sharedData, const hknpCdBody &cdBodyA, const hknpCdBody &cdBodyB, hknpManifold *manifold) {}
    virtual void manifoldDestroyedCallback(const hknpSimulationThreadContext &tl, const hknpModifierSharedData &sharedData, const hknpCdBodyBase &cdBodyA, const hknpCdBodyBase &cdBodyB, hknpManifoldCollisionCache *cache, hknpCollisionCacheDestructReason::Enum reason) {}
    virtual void postContactJacobianSetup(const hknpSimulationThreadContext &tl, const hknpSolverInfo &solverInfo, const hknpCdBodyBase &cdBodyA, const hknpCdBodyBase &cdBodyB, const hknpManifoldCollisionCache *cache, const hknpManifold *manifold, hknpContactJacobian *jacobian, int mxJacIdx) {
    }
    virtual void postContactJacobianReused(const hknpSimulationThreadContext &tl, const hknpSolverInfo &solverInfo, const hknpCdBodyBase &cdBodyA, const hknpCdBodyBase &cdBodyB, hknpManifoldCollisionCache *cache, hknpStreamContactJacobian *jac) {
    }
    virtual void postContactSolve(const hknpSimulationThreadContext &tl, const ContactSolverCallbackInput &input, const hkVector4f &contactImpulses, float frictionFactor) {}
    virtual void postContactImpulseClipped(const hknpSimulationThreadContext &tl, const ContactSolverCallbackInput &input, const float &sumContactImpulseUnclipped, const float &sumContactImpulseClipped) {}
    virtual void postConstraintExport(const hknpSimulationThreadContext &tl, const ConstraintSolverCallbackInput &input, hkpSolverResults *solverResults) {}
    virtual int postCompositeQueryAabb(const hknpSimulationThreadContext &tl, const hknpModifierSharedData &sharedData, const hknpAabbQuery &aabbQuery, const hknpShapeQueryInfo &queryShapeInfo, const hknpShapeQueryInfo &targetShapeInfo, unsigned int *keys, int numKeys, int maxNumKeys) { return numKeys; }
    virtual void modifyMotionGravity(const hknpSimulationThreadContext &tl, const hknpMotionId motionId, hkVector4f &gravity) {}
    virtual void cacheDeactivatedCallback(const hknpSimulationThreadContext &tl, const hknpModifierSharedData &sharedData, const hknpCdBodyBase &cdBodyA, const hknpCdBodyBase &cdBodyB, const hknpCollisionCache *cdCache) {
    }
    virtual void cacheReactivatedCallback(const hknpSimulationThreadContext &tl, const hknpModifierSharedData &sharedData, const hknpCdBodyBase &cdBodyA, const hknpCdBodyBase &cdBodyB, const hknpCollisionCache *cdCache) {
    }
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpModifier);
};

class hknpWeldingModifier {
public:
    struct WeldingInfo {
        hkFlags<hknpBodyQuality::FlagsEnum, unsigned int> m_qualityFlags;
    };
    virtual ~hknpWeldingModifier() {}
    virtual void postMeshCollideCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const WeldingInfo &, const hknpCdBody &, const hknpCdBodyBase &, hknpManifold *, int) = 0;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpWeldingModifier);
};
