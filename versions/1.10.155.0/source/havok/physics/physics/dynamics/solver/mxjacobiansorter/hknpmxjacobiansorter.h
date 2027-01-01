#pragma once

class hknpBody;
class hknpCsContactJacWriter;
struct hknpMotionId;
template <int T> struct hknpMxContactJacobianBase;

class hknpMxJacobianSorter {
public:
    struct MxJacobianElement {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void flush(hknpCsContactJacWriter * jacWriter);
        int initAndReserveEntry(unsigned int bodyIdsHashCode, int time, hknpCsContactJacWriter * jacWriter, hknpMxContactJacobianBase<1> ** jacOut, hknpMxContactJacobianBase<1> ** jacOnPpuOut);
        int checkAndReserveEntry(unsigned int bodyIdsHashCode, hknpMxContactJacobianBase<1> ** jacOut, hknpMxContactJacobianBase<1> ** jacOnPpuOut);
        int m_numJacUsed;  // 0x0
        unsigned int m_usedBodiesHashCode;  // 0x4
        hknpMxContactJacobianBase<1> * m_jacs;  // 0x8
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpMxJacobianSorter(hknpCsContactJacWriter *);
    hknpMxJacobianSorter();
    void init(hknpCsContactJacWriter * jacWriter);
    ~hknpMxJacobianSorter();
    static unsigned int calcBodyIdsHashCode(const hknpBody & bodyA, const hknpBody & bodyB);
    static unsigned int calcMotionIdsHashCode(hknpMotionId, hknpMotionId);
    int _getJacobianLocation(unsigned int bodyIdsHashCode, hknpMxContactJacobianBase<1> ** jacOut, hknpMxContactJacobianBase<1> ** jacOnPpuOut);
    int getJacobianLocation(unsigned int, hknpMxContactJacobianBase<1> **, hknpMxContactJacobianBase<1> **);
    void hintUsingSameBodies();
    void resetHintUsingSameBodies();
    void flush();
    void flushElementRange(int startIndex, int numElementsToFlush);
    hknpMxJacobianSorter::MxJacobianElement m_mxJacElement[128];  // 0x0
    int m_searchOffset;  // 0x800
    int m_numOpenElements;  // 0x804
    int m_lastSearchHit;  // 0x808
    hknpCsContactJacWriter * m_jacWriter;  // 0x810
};
