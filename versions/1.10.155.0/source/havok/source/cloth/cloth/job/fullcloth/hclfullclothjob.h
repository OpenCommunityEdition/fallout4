#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/source/cloth/cloth/job/hcljob.h"

class hclOperatorExecutionData;

struct hclFullClothJob : public hclJob {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hclFullClothJob);
    hclFullClothJob(const hclOperatorExecutionData &);
};
