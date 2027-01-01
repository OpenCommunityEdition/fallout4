#pragma once
#include "havok/source/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactsolvertypes.h"
#include "havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#include "havok/source/physics/physics/hknptypes.h"

class hknpBody;
class hknpCsContactJacGrid;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacRange;
class hknpCsUint8Reader;
class hknpCsUint8Writer;
class hknpMaterial;
class hknpModifierManager;
class hknpMotion;
class hknpSimulationThreadContext;
class hknpSolverStepInfo;
class hknpSolverVelocity;
struct hkResult;
struct hknpCdBodyBase;
struct hknpCollisionFlags;
struct hknpCsContactJacInjector;
struct hknpIdxRange;
struct hknpManifold;
struct hknpManifoldCollisionCache;
struct hknpSolverInfo;
struct hknpSolverStep;
struct hknpStreamContactJacobian;
template <class T> class hkArrayBase;
namespace hkBlockStreamBase { class Range; struct Block; }

class hknpStreamContactSolverBase : public hknpStreamContactSolverTypes, public hknpContactConstraintSolver {
public:
    virtual void buildJacobianV(const hknpSolverInfo &, const hknpManifold *, const hknpStreamContactSolverTypes::BuildConfig &, hknpStreamContactSolverTypes::ConstraintState &, const hknpCdBodyBase &, const hknpCdBodyBase &, hknpCsContactJacWriter *) = 0;
};

class hknpStreamContactSolver : public hknpStreamContactSolverBase {
public:
    static hknpStreamContactJacobian * buildJacobianCacheless(const hknpManifold & manifold, const hknpSolverInfo & solverInfo, const hknpModifierManager * modifierManager, float frictionIn, float maxImpulseIn, float clipImpulseFractionIn, hknpCollisionFlags bodyFlagsIn, unsigned short bodyQualityFlagsIn, const hknpBody * bodyA, const hknpMotion * motionA, const hknpMaterial * childMaterialA, const hknpBody * bodyB, const hknpMotion * motionB, const hknpMaterial * childMaterialB, hknpCsContactJacWriter * writer);
    static hknpStreamContactJacobian * buildJacobianInplace(const hknpManifold &, const hknpSolverInfo &, const hknpModifierManager *, float, float, float, hknpCollisionFlags, unsigned short, const hknpBody *, const hknpMotion *, const hknpMaterial *, const hknpBody *, const hknpMotion *, const hknpMaterial *, void *);
    static void buildJacobian(const hknpSolverInfo & solverInfo, const hknpManifold * manifold, const hknpStreamContactSolverTypes::BuildConfig & buildCfg, hknpStreamContactSolverTypes::BuildState & buildState, hknpStreamContactSolverTypes::ConstraintState & constraintState, const hknpCdBodyBase & cdBodyA, const hknpCdBodyBase & cdBodyB, hknpCsContactJacWriter * writer);
    virtual void buildJacobianV(const hknpSolverInfo & solverInfo, const hknpManifold * manifold, const hknpStreamContactSolverTypes::BuildConfig & buildCfg, hknpStreamContactSolverTypes::ConstraintState & constraintState, const hknpCdBodyBase & cdBodyA, const hknpCdBodyBase & cdBodyB, hknpCsContactJacWriter * writer);
    static hknpStreamContactJacobian * cloneJacobianIntoStream(const void * jacobian, hknpManifoldCollisionCache * collisionCacheInMainMemory, hknpCsUint8Reader * jacReader, hknpCsContactJacWriter * jacWriter, hkBlockStreamBase::Block ** startOfBlockOut);
    static hknpStreamContactJacobian * copyJacobianIntoStream(const void * jacobian, hknpManifoldCollisionCache * collisionCacheInMainMemory, int numPoints, unsigned char frictionType, unsigned char modTypes, hknpCsUint8Reader * jacReader, hknpCsContactJacWriter * jacWriter, hkBlockStreamBase::Block ** startOfBlockOut);
    static hkResult reuseJacobian(const hknpSimulationThreadContext * tc, const hknpSolverInfo & solverInfo, const void * jacobian, hknpManifoldCollisionCache * collisionCacheInMainMemory, const hknpCdBodyBase & cdBodyA, const hknpCdBodyBase & cdBodyB, hknpCsUint8Reader * jacReader, hknpCsContactJacInjector * jacInjector);
    virtual hknpContactSolverType::Enum getContactSolverType();
    virtual void createInjectors(int numInjectors, hknpCsContactJacInjector ** injectors);
    virtual void destroyInjectors(hknpCsContactJacInjector ** injectors, int numInjectors);
    virtual void bindInjectors(hknpCsContactJacInjector ** injectors, hknpCsContactJacWriter ** writers, int numInjectors);
    virtual void flushInjectors(hknpCsContactJacInjector ** injectors, int numInjectors);
    virtual void initInjector(hknpCsContactJacInjector * injector, const hknpMotion * motionA, const hknpBody * bodyA, const hknpMotion * motionB, const hknpBody * bodyB);
    virtual void setMergeFriction(hknpCsContactJacInjector * injector, unsigned int mergeFriction);
    virtual void injectJacobian(hknpCsContactJacInjector * injector, unsigned int hintUsingSameBodiesFlag, const hknpSimulationThreadContext * tc, const hknpSolverInfo & solverInfo, const hknpManifoldCollisionCache * manifoldCache, const hknpManifold * manifold, const hknpCdBodyBase & cdBodyA, const hknpCdBodyBase & cdBodyB);
    virtual void initConstants(float linearErrorRecoveryVelocity, float exponentialErrorRecoveryVelocity);
    virtual void hintUsingSameBodies(hknpCsContactJacInjector * injector);
    virtual void resetHintUsingSameBodies(hknpCsContactJacInjector * injector);
    virtual void moveCrossGridRanges(hknpSimulationThreadContext * tc, const hkArrayBase<const hknpCsContactJacRange *> & crossGridJacobianRanges, hknpCsContactJacWriter * fixedWriter, hknpCsContactJacGrid * fixedGrid, hknpCsContactJacWriter * movingWriter, hknpCsContactJacGrid * movingGrid);
    virtual void copyCrossGridJacobians(hknpSimulationThreadContext * tc, const hkArrayBase<const hkBlockStreamBase::Range *> & crossGridJacobianRanges, hknpCsContactJacWriter * fixedWriter, hknpCsContactJacGrid * fixedGrid, hknpCsContactJacWriter * movingWriter, hknpCsContactJacGrid * movingGrid);
    virtual hknpCsJacRange * allocateTemps(hknpCsJacRange * jacRange, hknpCsUint8Writer ** writers);
    virtual const hknpCsJacRange * solveJacobians(const hknpSimulationThreadContext &, const hknpSolverStepInfo &, const hknpSolverStep &, const hknpCsJacRange *, hknpSolverVelocity *, hknpSolverVelocity *, const hknpIdxRange &, const hknpIdxRange &);
};
