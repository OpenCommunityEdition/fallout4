#pragma once
#include "havok/common/base/container/blockstream/hkblockstream.h"
#include "havok/common/base/container/blockstream/hkblockstreambaserange.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/dynamics/world/grid/hknpgrid.h"
#include "havok/physics/physics/hknptypes.h"

class hknpBody;
class hknpCsAtomJacRange;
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
namespace hkBlockStreamBase { class Range; class Stream; class Writer; }

struct hknpConstraintSolverIdDiscriminant {
};

struct hknpDefaultConstraintSolverPriority {
    enum Enum {
        FIRST,
        JOINTS = 10,
        MOVING_CONTACTS = 20,
        FIXED_CONTACTS = 30,
        LAST = 40,
    };
};

struct hknpSolverStep {
    enum Flags {
        FIRST_ITERATION = 1,
        LAST_ITERATION,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSolverStep);
    void init(const hknpSolverInfo &, int, int);
    unsigned int isFirstIteration() const { return m_flags.val() & FIRST_ITERATION; }
    unsigned int isLastIteration() const { return m_flags.val() & LAST_ITERATION; }
    hkPadSpu<int> m_currentStep;
    hkSimdFloat32 m_intregratePositionFactor;
    hkPadSpu<int> m_flags;
};

class hknpCsUint8Reader : public hkBlockStream<unsigned char>::Reader {
};

class hknpCsUint8Writer : public hkBlockStream<unsigned char>::Writer {
};

class hknpCsJacRange : public hkBlockStreamBase::LinkedRange {
public:
    hknpCsJacRange(unsigned char solverId);
    unsigned char m_solverId;
};

class hknpCsJacAndTempsRange : public hknpCsJacRange {
public:
    hknpCsJacAndTempsRange(unsigned char solverId);
    hkBlockStreamBase::Range m_tempsRange;
};

class hknpCsAbstractJacGrid {
public:
    hknpCsAbstractJacGrid() : m_size(0) {}
    template <class GRID>
    void init(GRID &grid);
    hknpCsJacRange *at(int);
    int getSize() const { return m_size; }
    int m_stride;
    int m_size;
    unsigned char *m_ranges;
};

class hknpCsJacGridSchedulerInfo {
public:
    enum FlagBits {
        CELL_ARRAY = 1,
        LINK_GRID,
    };
    typedef hkFlags<FlagBits, int> Flags;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpCsJacGridSchedulerInfo);
    hknpCsJacGridSchedulerInfo();
    void setIsLinkGrid();
    bool isLinkGrid() const;
    void setIsCellArray();
    bool isCellArray() const;
    void setPriority(unsigned char priority) { m_priority = priority; }
    unsigned char getPriority() const { return m_priority; }
protected:
    hkFlags<FlagBits, int> m_flags;
    unsigned char m_priority;
};

class hknpCsAtomJacWriter : public hknpCsUint8Writer {
};

class hknpCsAtomJacRange : public hknpCsJacAndTempsRange {
public:
    hknpCsAtomJacRange(unsigned char);
    hknpCsAtomJacRange();
};

class hknpCsAtomJacGrid : public hknpGrid<hknpCsAtomJacRange> {
};

class hknpConstraintSolver : public hkReferencedObject {
public:
    template <class JAC_RANGE, class FUNCTION>
    static const hknpCsJacRange *iterateSolveJacobians(FUNCTION impl, const hknpSimulationThreadContext &tl, const hknpSolverStepInfo &stepInfo, const hknpSolverStep &solverStep, const hknpCsJacRange *jacRange_, hknpSolverVelocity *__restrict solverVelA, hknpSolverVelocity *__restrict solverVelB, const hknpIdxRange &motionEntryA, const hknpIdxRange &motionEntryB);
    template <class JAC_RANGE, class FUNCTION>
    static hknpCsJacRange *iterateAllocateTemps(FUNCTION impl, hknpCsJacRange *jacRange_, hknpCsUint8Writer *writer);
    virtual hknpCsJacRange *allocateTemps(hknpCsJacRange *, hknpCsUint8Writer **);
    virtual const hknpCsJacRange *solveJacobians(const hknpSimulationThreadContext &, const hknpSolverStepInfo &, const hknpSolverStep &, const hknpCsJacRange *, hknpSolverVelocity *, hknpSolverVelocity *, const hknpIdxRange &, const hknpIdxRange &);
    HK_DECLARE_CLASS_ALLOCATOR(hknpConstraintSolver);
    virtual ~hknpConstraintSolver() {}
};

class hknpContactConstraintSolver : public hknpConstraintSolver {
public:
    typedef hknpCsContactJacInjector *InjectorPtr;
    typedef hknpCsContactJacInjector **InjectorPtrArray;
    virtual hknpContactSolverType::Enum getContactSolverType() = 0;
    virtual void createInjectors(int, hknpCsContactJacInjector **) = 0;
    virtual void destroyInjectors(hknpCsContactJacInjector **, int) = 0;
    virtual void bindInjectors(hknpCsContactJacInjector **, hknpCsContactJacWriter **, int) = 0;
    virtual void flushInjectors(hknpCsContactJacInjector **, int) = 0;
    virtual void initInjector(hknpCsContactJacInjector *, const hknpMotion *, const hknpBody *, const hknpMotion *, const hknpBody *) = 0;
    virtual void setMergeFriction(hknpCsContactJacInjector *, unsigned int) = 0;
    virtual void injectJacobian(hknpCsContactJacInjector *, unsigned int, const hknpSimulationThreadContext *, const hknpSolverInfo &, const hknpManifoldCollisionCache *, const hknpManifold *, const hknpCdBodyBase &, const hknpCdBodyBase &) = 0;
    virtual void initConstants(float, float) = 0;
    virtual void hintUsingSameBodies(hknpCsContactJacInjector *) = 0;
    virtual void resetHintUsingSameBodies(hknpCsContactJacInjector *) = 0;
    virtual void moveCrossGridRanges(hknpSimulationThreadContext *, const hkArrayBase<const hknpCsContactJacRange *> &, hknpCsContactJacWriter *, hknpCsContactJacGrid *, hknpCsContactJacWriter *, hknpCsContactJacGrid *) = 0;
    virtual void copyCrossGridJacobians(hknpSimulationThreadContext *, const hkArrayBase<const hkBlockStreamBase::Range *> &, hknpCsContactJacWriter *, hknpCsContactJacGrid *, hknpCsContactJacWriter *, hknpCsContactJacGrid *) = 0;
};

class hknpCsContactJacWriter : public hkBlockStream<unsigned char>::Writer {
public:
    struct SolveStateInfo {
        SolveStateInfo() { reset(); }
        void reset() {
            totalBytes = 0;
            maxNumPoints = 0;
        }
        void add(int sizeBytes, int numPoints) {
            totalBytes += sizeBytes;
            maxNumPoints = hkMath::max2(maxNumPoints, numPoints);
        }
        int totalBytes;
        int maxNumPoints;
    };
    SolveStateInfo m_solveStateInfo;
};

class hknpCsContactJacRange : public hknpCsJacAndTempsRange {
public:
    hknpCsContactJacRange() : hknpCsJacAndTempsRange(hknpConstraintSolverType::CONTACT_CONSTRAINT_SOLVER) {}
protected:
    void setStartPoint(const hkBlockStreamBase::Writer *it);
public:
    void setStartPoint(hknpCsContactJacWriter *it) {
        hknpCsJacAndTempsRange::setStartPoint(it);
        it->m_solveStateInfo.reset();
    }
protected:
    void setEndPoint(const hkBlockStreamBase::Writer *it);
public:
    void setEndPoint(const hknpCsContactJacWriter *it) {
        hknpCsJacAndTempsRange::setEndPoint(it);
        m_solveStateInfo = it->m_solveStateInfo;
    }
protected:
    void setEntireStream(hkBlockStreamBase::Stream *);
public:
    hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
};

class hknpCsContactJacGrid : public hknpGrid<hknpCsContactJacRange> {
};

#include "havok/physics/physics/dynamics/solver/hknpconstraintsolver.inl"
