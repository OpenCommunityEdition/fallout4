#pragma once
#include "havok/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#include "havok/physics/physics/hknptypes.h"

class hknpBody;
class hknpCsContactJacGrid;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacRange;
class hknpCsUint8Writer;
class hknpMotion;
class hknpSimulationThreadContext;
class hknpSolverStepInfo;
class hknpSolverVelocity;
struct hknpCdBodyBase;
struct hknpCsContactJacInjector;
struct hknpIdxRange;
struct hknpManifold;
struct hknpManifoldCollisionCache;
struct hknpSolverInfo;
struct hknpSolverStep;
template <class T> class hkArrayBase;
template <int SIZE> struct hknpMxContactJacobianBase;
namespace hkBlockStreamBase { class Range; }

struct hknpContactSolverTemp {
    float m_impulseApplied[4][1];
};

class hknpMxContactSolver : public hknpContactConstraintSolver {
public:
    template <int N>
    static void _stepJacobianBatch(const hknpSimulationThreadContext &, const hknpSolverInfo *__restrict, const hknpSolverStep &, hknpSolverVelocity *__restrict, hknpSolverVelocity *__restrict, const hknpCsContactJacRange *__restrict, const hkBlockStreamBase::Range *__restrict);
    static void stepJacobianBatch(const hknpSimulationThreadContext &, const hknpSolverInfo *, const hknpSolverStep &, hknpSolverVelocity *, hknpSolverVelocity *, const hknpCsContactJacRange *, const hkBlockStreamBase::Range *);
    virtual hknpContactSolverType::Enum getContactSolverType() { return hknpContactSolverType::MX; }
    virtual void createInjectors(int numInjectors, hknpCsContactJacInjector **injectors);
    virtual void destroyInjectors(hknpCsContactJacInjector **injectors, int numInjectors);
    virtual void bindInjectors(hknpCsContactJacInjector **injectors, hknpCsContactJacWriter **writers, int numInjectors);
    virtual void flushInjectors(hknpCsContactJacInjector **injectors, int numInjectors);
    virtual void initInjector(hknpCsContactJacInjector *injector, const hknpMotion *motionA, const hknpBody *bodyA, const hknpMotion *motionB, const hknpBody *bodyB);
    virtual void setMergeFriction(hknpCsContactJacInjector *injector, unsigned int mergeFriction);
    virtual void injectJacobian(hknpCsContactJacInjector *injector, unsigned int hintUsingSameBodiesFlag, const hknpSimulationThreadContext *tl, const hknpSolverInfo &solverInfo, const hknpManifoldCollisionCache *manifoldCache, const hknpManifold *manifold, const hknpCdBodyBase &cdBodyA, const hknpCdBodyBase &cdBodyB);
    virtual void initConstants(float linearErrorRecoveryVelocity, float exponentialErrorRecoveryVelocity);
    virtual void hintUsingSameBodies(hknpCsContactJacInjector *injector);
    virtual void resetHintUsingSameBodies(hknpCsContactJacInjector *injector);
    virtual void moveCrossGridRanges(hknpSimulationThreadContext *tc, const hkArrayBase<const hknpCsContactJacRange *> &crossGridJacobianRanges, hknpCsContactJacWriter *fixedWriter, hknpCsContactJacGrid *fixedGrid, hknpCsContactJacWriter *movingWriter, hknpCsContactJacGrid *movingGrid);
    virtual void copyCrossGridJacobians(hknpSimulationThreadContext *tc, const hkArrayBase<const hkBlockStreamBase::Range *> &crossGridJacobianRanges, hknpCsContactJacWriter *fixedWriter, hknpCsContactJacGrid *fixedGrid, hknpCsContactJacWriter *movingWriter, hknpCsContactJacGrid *movingGrid);
    void getLivJacInfo(hknpCsContactJacInjector *injector, hknpMxContactJacobianBase<1> *&mxJacOnPpu, int &mxJacIdx);
    virtual hknpCsJacRange *allocateTemps(hknpCsJacRange *jacRange, hknpCsUint8Writer **writers);
    virtual const hknpCsJacRange *solveJacobians(const hknpSimulationThreadContext &, const hknpSolverStepInfo &, const hknpSolverStep &, const hknpCsJacRange *, hknpSolverVelocity *, hknpSolverVelocity *, const hknpIdxRange &, const hknpIdxRange &);
};

#include "havok/physics/internal/dynamics/solver/contact/mx/hknpmxcontactsolver.inl"
