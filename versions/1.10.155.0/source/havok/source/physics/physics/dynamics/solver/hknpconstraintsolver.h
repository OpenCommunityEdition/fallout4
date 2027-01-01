#pragma once
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaserange.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/world/grid/hknpgrid.h"
#include "havok/source/physics/physics/hknptypes.h"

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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void init(const hknpSolverInfo &, int, int);
    unsigned int isFirstIteration() const;
    unsigned int isLastIteration() const;
    hkPadSpu<int> m_currentStep;  // 0x0
    hkSimdFloat32 m_intregratePositionFactor;  // 0x10
    hkPadSpu<int> m_flags;  // 0x20
};

class hknpCsUint8Reader : public hkBlockStream<unsigned char>::Reader {
};

class hknpCsUint8Writer : public hkBlockStream<unsigned char>::Writer {
};

class hknpCsJacRange : public hkBlockStreamBase::LinkedRange {
public:
    hknpCsJacRange(unsigned char solverId);
    unsigned char m_solverId;  // 0x20
};

class hknpCsJacAndTempsRange : public hknpCsJacRange {
public:
    hknpCsJacAndTempsRange(unsigned char solverId);
    hkBlockStreamBase::Range m_tempsRange;  // 0x30
};

class hknpCsAbstractJacGrid {
public:
    hknpCsAbstractJacGrid();
    hknpCsJacRange * at(int);
    int getSize() const;
    int m_stride;  // 0x0
    int m_size;  // 0x4
    unsigned char * m_ranges;  // 0x8
};

class hknpCsJacGridSchedulerInfo {
public:
    enum FlagBits {
        CELL_ARRAY = 1,
        LINK_GRID,
    };
    typedef hkFlags<hknpCsJacGridSchedulerInfo::FlagBits, int> Flags;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpCsJacGridSchedulerInfo();
    void setIsLinkGrid();
    bool isLinkGrid() const;
    void setIsCellArray();
    bool isCellArray() const;
    void setPriority(unsigned char);
    unsigned char getPriority() const;
protected:
    hkFlags<hknpCsJacGridSchedulerInfo::FlagBits, int> m_flags;  // 0x0
    unsigned char m_priority;  // 0x4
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
    virtual hknpCsJacRange * allocateTemps(hknpCsJacRange *, hknpCsUint8Writer **);
    virtual const hknpCsJacRange * solveJacobians(const hknpSimulationThreadContext &, const hknpSolverStepInfo &, const hknpSolverStep &, const hknpCsJacRange *, hknpSolverVelocity *, hknpSolverVelocity *, const hknpIdxRange &, const hknpIdxRange &);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    virtual ~hknpConstraintSolver();
};

class hknpContactConstraintSolver : public hknpConstraintSolver {
public:
    typedef hknpCsContactJacInjector * InjectorPtr;
    typedef hknpCsContactJacInjector ** InjectorPtrArray;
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
        SolveStateInfo();
        void reset();
        void add(int sizeBytes, int numPoints);
        int totalBytes;  // 0x0
        int maxNumPoints;  // 0x4
    };
    hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;  // 0x28
};

class hknpCsContactJacRange : public hknpCsJacAndTempsRange {
public:
    hknpCsContactJacRange();
protected:
    void setStartPoint(const hkBlockStreamBase::Writer * it);
public:
    void setStartPoint(hknpCsContactJacWriter * it);
protected:
    void setEndPoint(const hkBlockStreamBase::Writer * it);
public:
    void setEndPoint(const hknpCsContactJacWriter * it);
protected:
    void setEntireStream(hkBlockStreamBase::Stream *);
public:
    hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;  // 0x40
};

class hknpCsContactJacGrid : public hknpGrid<hknpCsContactJacRange> {
};
