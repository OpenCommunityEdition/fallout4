#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/thread/jobqueue/hkjobqueue.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkCriticalSection;
class hkIstream;
class hkMemoryTrack;
class hkOstream;
struct hkCheckDeterminismUtil;
struct hkContainerHeapAllocator;
struct hkJob;

struct hkCheckDeterminismUtil {
    enum Mode {
        MODE_IDLE,
        MODE_WRITE,
        MODE_COMPARE,
    };
    struct Fuid {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static hkCheckDeterminismUtil::Fuid & getZeroFuid();
        static hkCheckDeterminismUtil::Fuid & getCanceledFuid();
        unsigned int operator==(const hkCheckDeterminismUtil::Fuid &);
        unsigned int operator!=(const hkCheckDeterminismUtil::Fuid &);
        void setPackedJobId(hkJobType, unsigned char);
        void setPackedJobId(const hkJob &);
        unsigned short getPackedJobId() const;
        unsigned int m_0;  // 0x0
        unsigned short m_jobPackedId;  // 0x4
        unsigned short m_2;  // 0x6
        unsigned int m_3;  // 0x8
        unsigned int m_4;  // 0xc
    };
    enum CheckFailMode {
        CHECK_FAIL_MODE_BREAK,
        CHECK_FAIL_MODE_CONTINUE,
    };
    struct ThreadData {
        void reset();
        hkArray<unsigned char, hkContainerHeapAllocator> m_referenceData;  // 0x0
        hkIstream * m_inputStream;  // 0x10
        hkOstream * m_outputStream;  // 0x18
        void * m_jobInfoIdx;  // 0x20
        void * m_isPrimaryWorkerThread;  // 0x28
        unsigned int m_currentJobFuid0;  // 0x30
        unsigned int m_currentJobFuid1;  // 0x34
        unsigned int m_currentJobFuid2;  // 0x38
        unsigned int m_currentJobFuid3;  // 0x3c
        unsigned int m_currentCheckIndex;  // 0x40
        hkBool m_didLastCheckFail;  // 0x44
    };
    struct JobInfo {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkCheckDeterminismUtil::Fuid m_jobFuid;  // 0x0
        hkMemoryTrack * m_data;  // 0x10
        hkBool m_isOpen;  // 0x18
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkCheckDeterminismUtil();
    ~hkCheckDeterminismUtil();
    static hkCheckDeterminismUtil & getInstance();
    static void createInstance();
    static void destroyInstance();
    void startWriteMode(bool, const char *);
    void startCheckMode(const char *);
    void finish();
    static void randomizeMemory(void *, int);
    static void setMemoryScrubValues(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
    static void wipeStack();
    static void initThread();
    static void quitThread();
    static void workerThreadStartFrame(hkBool);
    static void workerThreadFinishFrame();
    static void registerAndStartJob(hkCheckDeterminismUtil::Fuid &);
    static void finishJob(hkCheckDeterminismUtil::Fuid &, hkBool);
    static void cancelJob(hkCheckDeterminismUtil::Fuid &);
    void flushWrite();
    void setCurrentJobFuid(hkCheckDeterminismUtil::Fuid);
    static void setCurrentCheckIndex(unsigned int);
    static void bumpCurrentCheckIndex();
    static unsigned int getCurrentCheckIndex();
    static hkCheckDeterminismUtil::Fuid getCurrentJobFuid();
    bool isNearBreakpoint(unsigned __int64);
    void setCheckFailMode(hkCheckDeterminismUtil::CheckFailMode);
    unsigned int didLastCheckFail();
    const hkArray<unsigned char, hkContainerHeapAllocator> & getLastReferenceData() const;
protected:
    const hkCheckDeterminismUtil::ThreadData & getThreadData() const;
    hkCheckDeterminismUtil::ThreadData & getThreadData();
    static void combineRegisteredJobs();
    static void extractRegisteredJobs();
    static void clearRegisteredJobs();
    static void initThreadImpl();
    static void quitThreadImpl();
    void workerThreadStartFrameImpl(hkBool);
    void workerThreadFinishFrameImpl();
    static void wipeStackImpl(unsigned int);
    void registerAndStartJobImpl(hkCheckDeterminismUtil::Fuid &);
    void finishJobImpl(hkCheckDeterminismUtil::Fuid &, hkBool);
    void cancelJobImpl(hkCheckDeterminismUtil::Fuid &);
    void combineRegisteredJobsImpl();
    void extractRegisteredJobsImpl();
    void clearRegisteredJobsImpl();
    void delayJob(const hkCheckDeterminismUtil::Fuid &, bool) const;
    void checkImpl(int, const void *, int, int *, const void **);
    void checkCrcImpl(int, const void *, int, int *);
    static void randomizeMemoryImpl(void *, int);
    static unsigned int s_randomSeed;
    static unsigned int s_heapAllocScrubValueWrite;
    static unsigned int s_heapFreeScrubValueWrite;
    static unsigned int s_heapAllocScrubValueCheck;
    static unsigned int s_heapFreeScrubValueCheck;
    static unsigned int s_stackScrubValueWrite;
    static unsigned int s_stackScrubValueCheck;
    static hkCheckDeterminismUtil * s_instance;
    hkCheckDeterminismUtil::ThreadData m_threadData[12];  // 0x0
    hkCheckDeterminismUtil::Mode m_mode;  // 0x360
    hkEnum<hkCheckDeterminismUtil::CheckFailMode, unsigned char> m_checkFailMode;  // 0x364
    unsigned __int64 m_frame;  // 0x368
    hkBool m_inSingleThreadedCode;  // 0x370
    hkMemoryTrack * m_memoryTrack;  // 0x378
    hkStringPtr m_filename;  // 0x380
    hkIstream * m_sharedInputStream;  // 0x388
    hkOstream * m_sharedOutputStream;  // 0x390
    hkIstream * m_primaryWorkerThreadInputStream;  // 0x398
    hkOstream * m_primaryWorkerThreadOutputStream;  // 0x3a0
    int m_primaryWorkerThreadJobInfoIdx;  // 0x3a8
    hkCriticalSection * m_shared;  // 0x3b0
    hkArray<hkCheckDeterminismUtil::JobInfo, hkContainerHeapAllocator> m_registeredJobs;  // 0x3b8
    hkBool m_delayJobs;  // 0x3c8
    unsigned int m_delayCounter;  // 0x3cc
    hkArray<unsigned char, hkContainerHeapAllocator> m_delayJobSeed;  // 0x3d0
    bool m_enableThreadTracker;  // 0x3e0
    int m_maxTheadId;  // 0x3e4
    hkArray<hkCheckDeterminismUtil::Fuid, hkContainerHeapAllocator> m_threadTracker;  // 0x3e8
    hkBool m_writingStFromWorker;  // 0x3f8
};
