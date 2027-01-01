#pragma once
#include "havok/common/base/math/vector/hksimdfloat32.h"

class hknpCsContactJacWriter;
struct hknpSolverStep;
namespace StreamContactSolver { struct WriterHelperContig; }

namespace StreamContactSolver {

enum WriterTypes {
    WRITER_BASIC,
    WRITER_CONTIGUOUS,
    WRITER_RUNTIME,
    WRITER_INPLACE,
};

struct WriterHelperContig {
    static void begin(hknpCsContactJacWriter * writer, int fullSizeBytes, void *& address);
    static void end(hknpCsContactJacWriter * writer, int fullSizeBytes);
};

struct WriterHelperBasic {
    static void begin();
    static void write16(hknpCsContactJacWriter *, void *, int);
    static void end();
};

template <int T>
struct WriterHelper {
    typedef StreamContactSolver::WriterHelperContig Impl;
    // TODO WriterHelper: DEPENDENT WriterHelper(hknpCsContactJacWriter *, DEPENDENT, DEPENDENT)
    // TODO end: DEPENDENT end()
    // TODO m_address: its type differs between instantiations, such as ?
    // TODO m_fullSize: its type differs between instantiations, such as int
    hknpCsContactJacWriter * m_writer;
};

struct ConvergeState {
    void reset();
    void update(const hkSimdFloat32 & dv);
    hkSimdFloat32 maxDv;  // 0x0
};

struct Stats {
    void reset(const hknpSolverStep &);
    int iter;  // 0x0
    unsigned int id;  // 0x4
    unsigned int solveJacCallCount;  // 0x8
    unsigned int manifoldCount;  // 0xc
    unsigned int contactPointCount;  // 0x10
    unsigned int contactPairPointCount;  // 0x14
    unsigned int solveSingleNoEarlyOutCount;  // 0x18
    unsigned int contiguousManifoldCount;  // 0x1c
    unsigned int staticManifoldCount;  // 0x20
    unsigned int staticContactPointCount;  // 0x24
};

}  // namespace StreamContactSolver
