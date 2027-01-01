#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstsingleton.h"

namespace StackTrace {

class StackTraceRecorder : public BSTSingletonExplicit<StackTrace::StackTraceRecorder> {
public:
    struct StackEntryRecord {
        bool IsContinuation() const { return Trace < 0x400000; }
        void SetTrace(unsigned __int64 aTrace);
        void SetContinuation(unsigned int auiContinuedIndex);
        unsigned __int64 GetTrace() const;
        unsigned int GetContinuation() const;
    private:
        union {
            unsigned __int64 Trace;
            unsigned int ContinuedAt;
        };
    };
    virtual ~StackTraceRecorder();
    StackTraceRecorder();
    unsigned int RecordStackTrace(const unsigned __int64 *apTraceA, unsigned int auiTraceDepth);
    unsigned int GetStackTrace(unsigned __int64 *apOutTraceA, unsigned int auiRecordedIndex) const;
private:
    unsigned int GetAtHash(unsigned int auiHashCode) const;
    void SetAtHash(unsigned int auiHashCode, unsigned int auiValue);
    bool CompareStackTrace(const unsigned __int64 *apSrcTraceA, unsigned int auiSrcSize, unsigned int auiRecordToCompare) const;
    static const unsigned int uiStackRecordBitsSC;
    static const unsigned int uiStackRecordMaskSC;
    static const unsigned int uiStackRecordMaxCountSC;
    static const unsigned int uiStackHashWordsSC;
    BSSpinLock StackRecorderLock;
    unsigned int uiStackRecordCount;
    StackTrace::StackTraceRecorder::StackEntryRecord StackRecordsA[4194304];
    unsigned int HashBufferA[2883584];
};

}  // namespace StackTrace
