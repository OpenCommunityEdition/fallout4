#pragma once
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyquality.h"
#include "havok/source/physics/physics/hknptypes.h"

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
struct hknpMotionId;
struct hknpShapeQueryInfo;
struct hknpSolverInfo;
struct hknpStreamContactJacobian;
template <int T> struct hknpMxContactJacobianBase;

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
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hknpManifoldCollisionCache * m_collisionCache;  // 0x0
        hknpManifoldCollisionCache * m_collisionCacheInMainMemory;  // 0x8
        hknpManifold * m_manifold;  // 0x10
    };
    struct ContactSolverCallbackInput {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        const hknpStreamContactJacobian * getJacobianStream() const;
        const hknpMxContactJacobianBase<1> * getJacobianMx() const;
        const hknpContactJacobian * m_contactJacobian;  // 0x0
        const hknpContactJacobian * m_contactJacobianInMainMemory;  // 0x8
        hknpManifoldCollisionCache * m_collisionCache;  // 0x10
        int m_manifoldIndex;  // 0x18
        unsigned int m_wasImpulseClipped;  // 0x1c
    };
    struct ConstraintSolverCallbackInput {
        hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> m_constraintId;  // 0x0
        hkHandle<unsigned short, 65535, hknpImmediateConstraintIdDiscriminant> m_immediateId;  // 0x4
    };
    virtual ~hknpModifier();
    virtual int getEnabledFunctions() = 0;
    virtual void manifoldCreatedCallback(const hknpSimulationThreadContext & tl, const hknpModifierSharedData & sharedData, const hknpCdBody & cdBodyA, const hknpCdBody & cdBodyB, hknpModifier::ManifoldCreatedCallbackInput * input);
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext & tl, const hknpModifierSharedData & sharedData, const hknpCdBody & cdBodyA, const hknpCdBody & cdBodyB, hknpManifold * manifold);
    virtual void manifoldDestroyedCallback(const hknpSimulationThreadContext & tl, const hknpModifierSharedData & sharedData, const hknpCdBodyBase & cdBodyA, const hknpCdBodyBase & cdBodyB, hknpManifoldCollisionCache * cache, hknpCollisionCacheDestructReason::Enum reason);
    virtual void postContactJacobianSetup(const hknpSimulationThreadContext & tl, const hknpSolverInfo & solverInfo, const hknpCdBodyBase & cdBodyA, const hknpCdBodyBase & cdBodyB, const hknpManifoldCollisionCache * cache, const hknpManifold * manifold, hknpContactJacobian * jacobian, int mxJacIdx);
    virtual void postContactJacobianReused(const hknpSimulationThreadContext & tl, const hknpSolverInfo & solverInfo, const hknpCdBodyBase & cdBodyA, const hknpCdBodyBase & cdBodyB, hknpManifoldCollisionCache * cache, hknpStreamContactJacobian * jac);
    virtual void postContactSolve(const hknpSimulationThreadContext & tl, const hknpModifier::ContactSolverCallbackInput & input, const hkVector4f & contactImpulses, float frictionFactor);
    virtual void postContactImpulseClipped(const hknpSimulationThreadContext & tl, const hknpModifier::ContactSolverCallbackInput & input, const float & sumContactImpulseUnclipped, const float & sumContactImpulseClipped);
    virtual void postConstraintExport(const hknpSimulationThreadContext & tl, const hknpModifier::ConstraintSolverCallbackInput & input, hkpSolverResults * solverResults);
    virtual int postCompositeQueryAabb(const hknpSimulationThreadContext & tl, const hknpModifierSharedData & sharedData, const hknpAabbQuery & aabbQuery, const hknpShapeQueryInfo & queryShapeInfo, const hknpShapeQueryInfo & targetShapeInfo, unsigned int * keys, int numKeys, int maxNumKeys);
    virtual void modifyMotionGravity(const hknpSimulationThreadContext & tl, const hknpMotionId motionId, hkVector4f & gravity);
    virtual void cacheDeactivatedCallback(const hknpSimulationThreadContext & tl, const hknpModifierSharedData & sharedData, const hknpCdBodyBase & cdBodyA, const hknpCdBodyBase & cdBodyB, const hknpCollisionCache * cdCache);
    virtual void cacheReactivatedCallback(const hknpSimulationThreadContext & tl, const hknpModifierSharedData & sharedData, const hknpCdBodyBase & cdBodyA, const hknpCdBodyBase & cdBodyB, const hknpCollisionCache * cdCache);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
};

class hknpWeldingModifier {
public:
    struct WeldingInfo {
        hkFlags<hknpBodyQuality::FlagsEnum, unsigned int> m_qualityFlags;  // 0x0
    };
    virtual ~hknpWeldingModifier();
    virtual void postMeshCollideCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpWeldingModifier::WeldingInfo &, const hknpCdBody &, const hknpCdBodyBase &, hknpManifold *, int) = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
};
