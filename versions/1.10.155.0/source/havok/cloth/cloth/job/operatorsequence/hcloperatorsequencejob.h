#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/source/cloth/cloth/job/hcljob.h"
#include "havok/source/cloth/cloth/operator/hcloperatortype.h"

class hclClothInstance;
class hclOperator;
class hclOperatorExecutionData;
struct hclClothRunTimeSequence;

struct hclClothRunTimeSequence {
    struct Entry {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Entry);
        Entry(const hclOperator *, const hclClothInstance *);
        Entry() : m_operator(0), m_operatorTypeAndFlags(0) {}
        const hclOperator * getOperator() const { return m_operator; }
        hclOperatorType getOperatorType() const;
        unsigned int spuElfsSupported() const;
    private:
        const hclOperator * m_operator;  // 0x0
        unsigned int m_operatorTypeAndFlags;  // 0x8
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hclClothRunTimeSequence);
    hclClothRunTimeSequence(const hclOperatorExecutionData &);
    hclClothRunTimeSequence::Entry m_entries[100];  // 0x0
    unsigned int m_numEntries;  // 0x640
};

struct hclOperatorSequenceJob : public hclJob {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hclOperatorSequenceJob);
    hclOperatorSequenceJob(const hclOperatorExecutionData &);
    int m_currentOperator;  // 0x40
    const hclClothRunTimeSequence * m_runtimeSequence;  // 0x48
    const char * m_clothNamePpu;  // 0x50
};
