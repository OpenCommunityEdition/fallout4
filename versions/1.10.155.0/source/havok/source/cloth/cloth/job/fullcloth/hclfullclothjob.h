#pragma once
#include "havok/source/cloth/cloth/job/hcljob.h"

class hclOperatorExecutionData;

struct hclFullClothJob : public hclJob {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hclFullClothJob(const hclOperatorExecutionData &);
};
