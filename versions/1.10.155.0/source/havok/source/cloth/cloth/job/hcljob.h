#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/source/cloth/cloth/operator/hcloperatorexecutiondata.h"
#include "havok/source/common/base/thread/jobqueue/hkjobqueue.h"

struct hclJob : public hkJob {
    enum JobSubType {
        CLOTH_JOB_FULLCLOTH,
        CLOTH_JOB_OPERATOR_SEQUENCE,
        CLOTH_JOB_END,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hclJob);
    hclJob(hclJob::JobSubType, unsigned short, const hclOperatorExecutionData &, hkJobSpuType);
    __declspec(align(16)) hclOperatorExecutionData m_executionData;  // 0x10
};
