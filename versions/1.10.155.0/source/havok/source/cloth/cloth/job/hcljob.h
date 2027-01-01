#pragma once
#include "havok/source/cloth/cloth/operator/hcloperatorexecutiondata.h"
#include "havok/source/common/base/thread/jobqueue/hkjobqueue.h"

struct hclJob : public hkJob {
    enum JobSubType {
        CLOTH_JOB_FULLCLOTH,
        CLOTH_JOB_OPERATOR_SEQUENCE,
        CLOTH_JOB_END,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hclJob(hclJob::JobSubType, unsigned short, const hclOperatorExecutionData &, hkJobSpuType);
    hclOperatorExecutionData m_executionData;  // 0x10
};
