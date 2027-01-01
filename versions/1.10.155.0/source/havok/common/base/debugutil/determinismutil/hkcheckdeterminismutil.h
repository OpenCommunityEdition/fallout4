#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/thread/jobqueue/hkjobqueue.h"
#include "havok/common/base/types/hkbasetypes.h"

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
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Fuid);
        static Fuid &getZeroFuid();
        static Fuid &getCanceledFuid();
        unsigned int operator==(const Fuid &);
        unsigned int operator!=(const Fuid &);
        void setPackedJobId(hkJobType, unsigned char);
        void setPackedJobId(const hkJob &);
        unsigned short getPackedJobId() const;
        unsigned int m_0;
        unsigned short m_jobPackedId;
        unsigned short m_2;
        unsigned int m_3;
        unsigned int m_4;
    };
    enum CheckFailMode {
        CHECK_FAIL_MODE_BREAK,
        CHECK_FAIL_MODE_CONTINUE,
    };
    struct ThreadData {
        void reset();
        hkArray<unsigned char, hkContainerHeapAllocator> m_referenceData;
        hkIstream *m_inputStream;
        hkOstream *m_outputStream;
        void *m_jobInfoIdx;
        void *m_isPrimaryWorkerThread;
        unsigned int m_currentJobFuid0;
        unsigned int m_currentJobFuid1;
        unsigned int m_currentJobFuid2;
        unsigned int m_currentJobFuid3;
        unsigned int m_currentCheckIndex;
        hkBool m_didLastCheckFail;
    };
    struct JobInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(JobInfo);
        Fuid m_jobFuid;
        hkMemoryTrack *m_data;
        hkBool m_isOpen;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkCheckDeterminismUtil);
    hkCheckDeterminismUtil();
    ~hkCheckDeterminismUtil();
    static hkCheckDeterminismUtil &getInstance();
    static void createInstance();
    static void destroyInstance();
    void startWriteMode(bool, const char *);
    void startCheckMode(const char *);
    void finish();
    // The checks are switched off in this build.
    template <class T> static void checkMtCrc(int id, const T *array, int numElements, int *excluded = 0) {}
    template <class T> static void checkMt(int id, const T &value) {}
    static void randomizeMemory(void *buffer, int numBytes) {}
    static void setMemoryScrubValues(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
    static void wipeStack();
    static void initThread();
    static void quitThread();
    static void workerThreadStartFrame(hkBool);
    static void workerThreadFinishFrame();
    static void registerAndStartJob(Fuid &);
    static void finishJob(Fuid &, hkBool);
    static void cancelJob(Fuid &);
    void flushWrite();
    void setCurrentJobFuid(Fuid);
    static void setCurrentCheckIndex(unsigned int);
    static void bumpCurrentCheckIndex();
    static unsigned int getCurrentCheckIndex();
    static Fuid getCurrentJobFuid();
    bool isNearBreakpoint(unsigned __int64);
    void setCheckFailMode(CheckFailMode);
    unsigned int didLastCheckFail();
    const hkArray<unsigned char, hkContainerHeapAllocator> &getLastReferenceData() const;
protected:
    const ThreadData &getThreadData() const;
    ThreadData &getThreadData();
    static void combineRegisteredJobs();
    static void extractRegisteredJobs();
    static void clearRegisteredJobs();
    static void initThreadImpl();
    static void quitThreadImpl();
    void workerThreadStartFrameImpl(hkBool);
    void workerThreadFinishFrameImpl();
    static void wipeStackImpl(unsigned int);
    void registerAndStartJobImpl(Fuid &);
    void finishJobImpl(Fuid &, hkBool);
    void cancelJobImpl(Fuid &);
    void combineRegisteredJobsImpl();
    void extractRegisteredJobsImpl();
    void clearRegisteredJobsImpl();
    void delayJob(const Fuid &, bool) const;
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
    static hkCheckDeterminismUtil *s_instance;
    ThreadData m_threadData[12];
    Mode m_mode;
    hkEnum<CheckFailMode, unsigned char> m_checkFailMode;
    unsigned __int64 m_frame;
    hkBool m_inSingleThreadedCode;
    hkMemoryTrack *m_memoryTrack;
    hkStringPtr m_filename;
    hkIstream *m_sharedInputStream;
    hkOstream *m_sharedOutputStream;
    hkIstream *m_primaryWorkerThreadInputStream;
    hkOstream *m_primaryWorkerThreadOutputStream;
    int m_primaryWorkerThreadJobInfoIdx;
    hkCriticalSection *m_shared;
    hkArray<JobInfo, hkContainerHeapAllocator> m_registeredJobs;
    hkBool m_delayJobs;
    unsigned int m_delayCounter;
    hkArray<unsigned char, hkContainerHeapAllocator> m_delayJobSeed;
    bool m_enableThreadTracker;
    int m_maxTheadId;
    hkArray<Fuid, hkContainerHeapAllocator> m_threadTracker;
    hkBool m_writingStFromWorker;
};
