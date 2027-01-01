#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hknpBody;
class hknpCsContactJacWriter;
struct hknpMotionId;
template <int SIZE> struct hknpMxContactJacobianBase;

class __declspec(align(16)) hknpMxJacobianSorter {
public:
    struct MxJacobianElement {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MxJacobianElement);
        void flush(hknpCsContactJacWriter *jacWriter) { m_numJacUsed = 0; }
        int initAndReserveEntry(unsigned int bodyIdsHashCode, int time, hknpCsContactJacWriter *jacWriter, hknpMxContactJacobianBase<1> **jacOut, hknpMxContactJacobianBase<1> **jacOnPpuOut);
        int checkAndReserveEntry(unsigned int bodyIdsHashCode, hknpMxContactJacobianBase<1> **jacOut, hknpMxContactJacobianBase<1> **__restrict jacOnPpuOut);
        int m_numJacUsed;
        unsigned int m_usedBodiesHashCode;
        hknpMxContactJacobianBase<1> *m_jacs;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpMxJacobianSorter);
    hknpMxJacobianSorter(hknpCsContactJacWriter *__restrict jacWriter);
    hknpMxJacobianSorter();
    void init(hknpCsContactJacWriter *__restrict jacWriter);
    ~hknpMxJacobianSorter() {}
    static unsigned int calcBodyIdsHashCode(const hknpBody &bodyA, const hknpBody &bodyB) { return 0; }
    static unsigned int calcMotionIdsHashCode(hknpMotionId, hknpMotionId);
    int _getJacobianLocation(unsigned int bodyIdsHashCode, hknpMxContactJacobianBase<1> **jacOut, hknpMxContactJacobianBase<1> **jacOnPpuOut);
    int getJacobianLocation(unsigned int, hknpMxContactJacobianBase<1> **, hknpMxContactJacobianBase<1> **);
    void hintUsingSameBodies() { m_searchOffset = m_lastSearchHit + 1; }
    void resetHintUsingSameBodies() { m_searchOffset = 0; }
    void flush();
    void flushElementRange(int startIndex, int numElementsToFlush);
    MxJacobianElement m_mxJacElement[128];
    int m_searchOffset;
    int m_numOpenElements;
    int m_lastSearchHit;
    hknpCsContactJacWriter *m_jacWriter;
};

#include "havok/physics/physics/dynamics/solver/mxjacobiansorter/hknpmxjacobiansorter.inl"
