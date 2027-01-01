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
    template <class T>
    static void advanceBatch(void *&, int);
    template <class T>
    static T *reserveBatch(void *);
    template <class T>
    static void advance(void *&, int);
    template <class T>
    static T *reserve(void *, int);
    static void begin(hknpCsContactJacWriter *writer, int fullSizeBytes, void *&address);
    static void end(hknpCsContactJacWriter *writer, int fullSizeBytes);
};

struct WriterHelperBasic {
    static void begin();
    static void write16(hknpCsContactJacWriter *, void *, int);
    static void end();
};

template <int N>
struct WriterHelper {
    typedef StreamContactSolver::WriterHelperContig Impl;
    template <class T>
    void advanceBatch(int, T *);
    template <class T>
    T *reserveBatch(int, T *);
    template <class T>
    void advance(int);
    template <class T>
    T *reserve(int);
    WriterHelper(hknpCsContactJacWriter *writer_, bool runtimePathContiguous_, int fullSizeBytes_);
    void end();
    hknpCsContactJacWriter *m_writer;
    void *m_address;
    int m_fullSize;
};

struct ConvergeState {
    void reset();
    void update(const hkSimdFloat32 &dv);
    hkSimdFloat32 maxDv;
};

struct Stats {
    void reset(const hknpSolverStep &);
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

}  // namespace StreamContactSolver
