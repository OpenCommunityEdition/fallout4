#pragma once
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics/physics/dynamics/solver/hknpconstraintsolver.h"

struct hknpSolverStep;

namespace StreamContactSolver {

template <int I>
inline hkSimdFloat32 el(const hkVector4f &v) { return v.getComponent<I>(); }
inline hkSimdFloat32 el0(const hkVector4f &v) { return v.getComponent<0>(); }
inline hkSimdFloat32 el1(const hkVector4f &v) { return v.getComponent<1>(); }
inline hkSimdFloat32 el2(const hkVector4f &v) { return v.getComponent<2>(); }
inline hkSimdFloat32 el3(const hkVector4f &v) { return v.getComponent<3>(); }

enum WriterTypes {
    WRITER_BASIC,
    WRITER_CONTIGUOUS,
    WRITER_RUNTIME,
    WRITER_INPLACE,
};

// The whole jacobian is reserved at once, its parts follow each other.
struct WriterHelperContig {
    static void begin(hknpCsContactJacWriter *writer, int fullSizeBytes, void *&address) { address = writer->reserve(fullSizeBytes); }

    template <class T>
    static T *reserve(void *address, int size) { return static_cast<T *>(address); }
    template <class T>
    static void advance(void *&address, int size) { address = hkAddByteOffset(address, size); }
    template <class T>
    static T *reserveBatch(void *address) { return static_cast<T *>(address); }
    template <class T>
    static void advanceBatch(void *&address, int num) { address = hkAddByteOffset(address, num * sizeof(T)); }

    static void end(hknpCsContactJacWriter *writer, int fullSizeBytes) { writer->advance(fullSizeBytes); }
};

struct WriterHelperBasic {
    static void begin();
    static void write16(hknpCsContactJacWriter *, void *, int);
    static void end();
};

template <int N>
struct WriterHelper;

template <>
struct WriterHelper<WRITER_CONTIGUOUS> {
    typedef StreamContactSolver::WriterHelperContig Impl;

    WriterHelper(hknpCsContactJacWriter *writer_, bool runtimePathContiguous_, int fullSizeBytes_) : m_writer(writer_), m_fullSize(fullSizeBytes_) {
        Impl::begin(m_writer, m_fullSize, m_address);
    }

    template <class T>
    T *reserve(int size) { return Impl::reserve<T>(m_address, size); }
    template <class T>
    void advance(int size) { Impl::advance<T>(m_address, size); }
    template <class T>
    T *reserveBatch(int num, T *buffer) { return Impl::reserveBatch<T>(m_address); }
    template <class T>
    void advanceBatch(int num, T *buffer) { Impl::advanceBatch<T>(m_address, num); }
    void end() { Impl::end(m_writer, m_fullSize); }

    template <class T>
    T *reserve() { return reserve<T>(sizeof(T)); }
    template <class T>
    void advance() { advance<T>(sizeof(T)); }

    hknpCsContactJacWriter *m_writer;
    void *m_address;
    int m_fullSize;
};

// Into a buffer.
template <>
struct WriterHelper<WRITER_INPLACE> {
    WriterHelper(void *buffer, int fullSizeBytes_) : m_buffer(buffer), m_address(buffer), m_reserved(buffer), m_fullSize(fullSizeBytes_), m_writer(0) {}

    template <class T>
    T *reserve(int size) {
        m_reserved = hkAddByteOffset(m_reserved, size);
        return static_cast<T *>(m_address);
    }
    template <class T>
    void advance(int size) { m_address = hkAddByteOffset(m_address, size); }
    template <class T>
    T *reserveBatch(int num, T *buffer) {
        m_reserved = hkAddByteOffset(m_reserved, num * sizeof(T));
        return static_cast<T *>(m_address);
    }
    template <class T>
    void advanceBatch(int num, T *buffer) { m_address = hkAddByteOffset(m_address, num * sizeof(T)); }
    void end() {}

    template <class T>
    T *reserve() { return reserve<T>(sizeof(T)); }
    template <class T>
    void advance() { advance<T>(sizeof(T)); }

    void *m_buffer;
    void *m_address;
    void *m_reserved;
    int m_fullSize;
    hknpCsContactJacWriter *m_writer;
};

struct ConvergeState {
    void reset() { maxDv.setZero(); }
    void update(const hkSimdFloat32 &dv) { maxDv.setMax(maxDv, dv); }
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
