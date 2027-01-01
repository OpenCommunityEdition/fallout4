#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hknpSolverInfo.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkAabb16.h"
#include <intrin.h>
#include <stddef.h>

// @f4 0x141a7b0c0
// hknpStepConstraintJacobianProcess   hknpcpusolverimpl.cpp:29
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141a7b0d0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream *> hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];
class hkMonitorStream {
  public:
    struct Command {
        const char *m_command;
    };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    hkPadSpu<char *> m_start, m_end, m_capacity, m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
    static hkMonitorStream &getInstance() { return *hkMonitorStream_m_instance.getData(); }
    __forceinline void writeTimer(const char *label, char *cursor) {
        TimerCommand *command = reinterpret_cast<TimerCommand *>(cursor);
        command->m_command = label;
        command->m_time0 = static_cast<unsigned>(__rdtsc());
        m_end = reinterpret_cast<char *>(command + 1);
    }
    __forceinline void timer(const char *label, char *limit) {
        if (m_end < limit)
            writeTimer(label, m_end.val());
    }
    __forceinline char *timer(const char *label) {
        char *cursor = m_end;
        char *limit = m_capacityMinus16;
        if (cursor < limit)
            writeTimer(label, cursor);
        return limit;
    }
};

class hkBlockStreamBase {
  public:
    struct Block {
        char m_header[32];
        char m_data[4064];
    };
    struct Stream {
        class hkBlockStreamAllocator *m_allocator;
        int m_numTotalElements;
    };
    class Writer {
      public:
        Stream *m_blockStream;
        Block *m_currentBlock;
        int m_currentByteLocation, m_currentBlockNumElems;
        __forceinline void *reserve(int size) {
            if (m_currentByteLocation + size <= int(sizeof(m_currentBlock->m_data)))
                return m_currentBlock->m_data + m_currentByteLocation;
            return allocateAndAccessNewBlock();
        }
        __forceinline void advance(int size) {
            m_currentByteLocation += size;
            ++m_currentBlockNumElems;
        }

      protected:
        void *allocateAndAccessNewBlock();
    };
    class __declspec(align(16)) Range {
      public:
        Block *m_startBlock;
        unsigned short m_startByteLocation, m_startBlockNumElements;
        int m_numElements;
        Range() : m_numElements(0) {}
        __forceinline void setStartPoint(const Writer *__restrict it) {
            Block *block = it->m_currentBlock;
            unsigned short byteOffset = static_cast<unsigned short>(it->m_currentByteLocation);
            unsigned short blockCount = static_cast<unsigned short>(it->m_currentBlockNumElems);
            int numElements = -(it->m_blockStream->m_numTotalElements + it->m_currentBlockNumElems);
            m_startBlock = block;
            m_startByteLocation = byteOffset;
            m_startBlockNumElements = blockCount;
            m_numElements = numElements;
        }
        void setEndPoint(const Writer *__restrict it);
    };
    class LinkedRange : public Range {
      public:
        LinkedRange *m_next;
        LinkedRange() : m_next(0) {}

        __forceinline void append(LinkedRange *range) {
            if (!m_numElements)
                *this = *range;
            else {
                range->m_next = m_next;
                m_next = range;
            }
        }
    };
};
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange {
  public:
    hkUint8 m_solverId;
};
struct hknpSolverStep {
  public:
    int m_currentStep;
    hkSimdFloat32 m_integratePositionFactor;
    int m_flags;
    void init(const hknpSolverInfo &solverInfo, int iStep, int iMicroStep);
};
class hknpSolverVelocity {
  public:
    hkVector4f m_linearVelocity, m_angularVelocity;
};
struct hknpIdxRange {
    int m_start, m_numElements;
};
class hknpSimulationThreadContext;
class hknpSolverStepInfo;
class hknpConstraintSolver : public hkReferencedObject {
  public:
    virtual void allocateTemps();
    virtual const hknpCsJacRange *
    solveJacobians(const hknpSimulationThreadContext &tl, const hknpSolverStepInfo &stepInfo,
                   const hknpSolverStep &solverStep, const hknpCsJacRange *jacRange,
                   hknpSolverVelocity *__restrict solverVelA, hknpSolverVelocity *__restrict solverVelB,
                   const hknpIdxRange &motionEntryA, const hknpIdxRange &motionEntryB);
};
struct hknpModifierManager {
    char m_modifiersPerFunction[0x550];
    void *m_neighborWeldingModifier, *m_motionWeldingModifier, *m_triangleWeldingModifier;
    hknpConstraintSolver *m_constraintSolvers[8];
};
class hknpCsAbstractJacGrid {
  public:
    int m_stride, m_size;
    char *m_ranges;
    __forceinline const hknpCsJacRange *getEntry(int index) const {
        return reinterpret_cast<const hknpCsJacRange *>(m_ranges + index * m_stride);
    }
};
class hknpSolverStepInfo {
  public:
    char m_simulationState[0x28];
    hkPadSpu<const hknpSolverInfo *> m_solverInfo;
    char m_solverData[16];
    hkPadSpu<hknpIdxRange *> m_motionGridEntriesStart;
    char m_motionData[24];
    hkPadSpu<hknpSolverVelocity *> m_solverVelocities;
    const void *m_constraints;
    hkPadSpu<hknpCsAbstractJacGrid *> m_jacGrids[3];
};
class hkBlockStreamCommandWriter {
  public:
    virtual ~hkBlockStreamCommandWriter();
    hkUint32 m_commandType;
    hkBlockStreamBase::Writer m_writer;
};
class hknpCommandGrid : public hkArray<hkBlockStreamBase::LinkedRange> {
  public:
    __forceinline void addRange(int index, const hkBlockStreamBase::LinkedRange &range,
                                hkBlockStreamBase::Writer &writer) {
        typedef hkBlockStreamBase::LinkedRange Entry;
        if (range.m_numElements) {
            Entry &head = (*this)[index];
            if (!head.m_numElements)
                head = range;
            else {
                Entry *copy = static_cast<Entry *>(writer.reserve(sizeof(Entry)));
                *copy = range;
                head.append(copy);
                writer.advance(sizeof(Entry));
            }
        }
    }
};

class hknpSimulationThreadContext {
  public:
    char m_threadData[0x30];
    hkPadSpu<hknpModifierManager *> m_modifierManager;
    char m_simulationData[0x368];
    hkPadSpu<hkBlockStreamCommandWriter *> m_commandWriter;
    hkPadSpu<hknpCommandGrid *> m_commandGrid;
    mutable hkBlockStreamBase::LinkedRange m_currentGridEntryRange;
    __forceinline void beginCommands() const {
        m_currentGridEntryRange.setStartPoint(&m_commandWriter->m_writer);
    }
    __forceinline void endCommands(int index) const {
        m_currentGridEntryRange.setEndPoint(&m_commandWriter->m_writer);
        m_commandGrid->addRange(index, m_currentGridEntryRange, m_commandWriter->m_writer);
        beginCommands();
    }
};
extern const hkUint8 hknpSpaceSplitter_s_cellPairToLinkIdlookup[17][17];

// src: PC_PDB_2019 0x141a7b0d0
void hknpStepConstraintJacobianProcess(const hknpSimulationThreadContext &tl, int iStep, int iMicroStep,
                                       int threadIdx, unsigned char gridIndex, unsigned char gridEntryIndex,
                                       unsigned char cellA, unsigned char cellB,
                                       hknpSolverStepInfo *solverStepInfo) {
    hkMonitorStream &stream = hkMonitorStream::getInstance();
    char *limit = stream.timer("TtSolveConstraints");
    switch (iStep) {
    case 0:
        stream.timer("TtSolveJacobians0", limit);
        break;
    case 1:
        stream.timer("TtSolveJacobians1", limit);
        break;
    case 2:
        stream.timer("TtSolveJacobians2", limit);
        break;
    default:
        stream.timer("TtSolveJacobians3+", limit);
        break;
    }
    int linkIndex = hknpSpaceSplitter_s_cellPairToLinkIdlookup[hkUint8(cellB + 1)][hkUint8(cellA + 1)];
    tl.beginCommands();
    const hknpCsJacRange *range = solverStepInfo->m_jacGrids[gridIndex]->getEntry(gridEntryIndex);
    const hknpIdxRange &motionEntryA = solverStepInfo->m_motionGridEntriesStart[cellA];
    const hknpIdxRange &motionEntryB = solverStepInfo->m_motionGridEntriesStart[cellB];
    hknpConstraintSolver *const *solvers = tl.m_modifierManager->m_constraintSolvers;
    hknpSolverStep step;
    step.init(*solverStepInfo->m_solverInfo, iStep, iMicroStep);
    const bool emptyA = motionEntryA.m_numElements == 0;
    if (range->m_numElements) {
        do {
            hknpConstraintSolver *solver = solvers[range->m_solverId];
            if (emptyA) {
                range = solver->solveJacobians(tl, *solverStepInfo, step, range,
                                               solverStepInfo->m_solverVelocities + motionEntryB.m_start,
                                               solverStepInfo->m_solverVelocities + motionEntryB.m_start,
                                               motionEntryB, motionEntryB);
            } else {
                range = solver->solveJacobians(tl, *solverStepInfo, step, range,
                                               solverStepInfo->m_solverVelocities + motionEntryA.m_start,
                                               solverStepInfo->m_solverVelocities + motionEntryB.m_start,
                                               motionEntryA, motionEntryB);
            }
        } while (range);
    }
    tl.endCommands(linkIndex);
    limit = stream.timer(DAT_142c630d0);
    stream.timer(DAT_142c630d0, limit);
}
}   // namespace f4m_141a7b0d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

