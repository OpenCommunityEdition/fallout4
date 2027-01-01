#pragma once
#include "havok/source/cloth/cloth/job/hcljob.h"
#include "havok/source/cloth/cloth/operator/hcloperatortype.h"

class hclClothInstance;
class hclOperator;
class hclOperatorExecutionData;
struct hclClothRunTimeSequence;

struct hclClothRunTimeSequence {
    struct Entry {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        Entry(const hclOperator *, const hclClothInstance *);
        Entry();
        const hclOperator * getOperator() const;
        hclOperatorType getOperatorType() const;
        unsigned int spuElfsSupported() const;
    private:
        const hclOperator * m_operator;  // 0x0
        unsigned int m_operatorTypeAndFlags;  // 0x8
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hclClothRunTimeSequence(const hclOperatorExecutionData &);
    hclClothRunTimeSequence::Entry m_entries[100];  // 0x0
    unsigned int m_numEntries;  // 0x640
};

struct hclOperatorSequenceJob : public hclJob {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hclOperatorSequenceJob(const hclOperatorExecutionData &);
    int m_currentOperator;  // 0x40
    const hclClothRunTimeSequence * m_runtimeSequence;  // 0x48
    const char * m_clothNamePpu;  // 0x50
};
