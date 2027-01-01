#pragma once
#include <setjmp.h>
#include "havok/havokenums.h"
#include "havok/script/vm/virtualmachine/kernel/upvalue.h"
#include "havok/script/vm/virtualmachine/memory/garbagecollectorweights.h"
#include "havok/script/vm/virtualmachine/memory/memorychunk.h"
#include "havok/script/vm/virtualmachine/string/internstring.h"
#include "havok/script/vm/virtualmachine/userdata.h"
#include "havok/script/vm/virtualmachine/vm-types.h"

namespace hkbInternal { struct lua_State; }
namespace hkbInternal { namespace hks { class ChunkHeader; class GenericChunkHeader; class InternString; class MemoryManager; class StructInst; class StructProto; class UpValue; struct HashTable; struct HksClosure; struct Method; struct UserData; struct VisitData_CClosure; struct VisitData_Closure; struct VisitData_Header; struct VisitData_State; struct VisitData_StructInst; struct VisitData_Table; struct VisitData_Userdata; struct WeakStack_Entry; struct cclosure; union ResumeData_Entry; }}

namespace hkbInternal {

namespace hks {

enum GCResumePhase {
    GC_STATE_MARKING_UPVALUES,
    GC_STATE_MARKING_GLOBAL_TABLE,
    GC_STATE_MARKING_REGISTRY,
    GC_STATE_MARKING_PROTOTYPES,
    GC_STATE_MARKING_SCRIPT_PROFILER,
    GC_STATE_MARKING_FINALIZER_STATE,
    GC_TABLE_MARKING_ARRAY,
    GC_TABLE_MARKING_HASH,
};

struct ResumeData_Header {
    hkbInternal::HksObjectType m_type;  // 0x0
};

struct ResumeData_State {
    hkbInternal::hks::ResumeData_Header h;  // 0x0
    hkbInternal::lua_State * m_state;  // 0x8
    hkbInternal::hks::GCResumePhase m_phase;  // 0x10
    hkbInternal::hks::UpValue * m_pending;  // 0x18
};

struct ResumeData_Table {
    hkbInternal::hks::ResumeData_Header h;  // 0x0
    hkbInternal::hks::HashTable * m_table;  // 0x8
    unsigned int m_arrayIndex;  // 0x10
    unsigned int m_hashIndex;  // 0x14
    int m_weakness;  // 0x18
};

struct ResumeData_Closure {
    hkbInternal::hks::ResumeData_Header h;  // 0x0
    hkbInternal::hks::HksClosure * m_closure;  // 0x8
    int m_index;  // 0x10
};

struct ResumeData_CClosure {
    hkbInternal::hks::ResumeData_Header h;  // 0x0
    hkbInternal::hks::cclosure * m_cclosure;  // 0x8
    int m_upvalueIndex;  // 0x10
};

struct ResumeData_Userdata {
    hkbInternal::hks::ResumeData_Header h;  // 0x0
    hkbInternal::hks::UserData * m_data;  // 0x8
};

struct ResumeData_StructInst {
    hkbInternal::hks::ResumeData_Header h;  // 0x0
    hkbInternal::hks::StructInst * m_struct;  // 0x8
    unsigned int m_slotIndex;  // 0x10
};

union ResumeData_Entry {
    union {
        hkbInternal::hks::ResumeData_State State;  // 0x0
        hkbInternal::hks::ResumeData_Table HashTable;  // 0x0
        hkbInternal::hks::ResumeData_Closure Closure;  // 0x0
        hkbInternal::hks::ResumeData_CClosure CClosure;  // 0x0
        hkbInternal::hks::ResumeData_Userdata Userdata;  // 0x0
        hkbInternal::hks::ResumeData_StructInst StructInst;  // 0x0
    };
};

struct VisitData_Header {
    hkbInternal::hks::VisitData_Header * m_prev;  // 0x0
};

struct VisitData_Common {
    hkbInternal::hks::VisitData_Header h2;  // 0x0
    hkbInternal::hks::ResumeData_Header m_data;  // 0x8
};

struct VisitData_State {
    hkbInternal::hks::VisitData_Header h2;  // 0x0
    hkbInternal::hks::ResumeData_State m_data;  // 0x8
};

struct VisitData_Table {
    hkbInternal::hks::VisitData_Header h2;  // 0x0
    hkbInternal::hks::ResumeData_Table m_data;  // 0x8
};

struct VisitData_Closure {
    hkbInternal::hks::VisitData_Header h2;  // 0x0
    hkbInternal::hks::ResumeData_Closure m_data;  // 0x8
};

struct VisitData_CClosure {
    hkbInternal::hks::VisitData_Header h2;  // 0x0
    hkbInternal::hks::ResumeData_CClosure m_data;  // 0x8
};

struct VisitData_Userdata {
    hkbInternal::hks::VisitData_Header h2;  // 0x0
    hkbInternal::hks::ResumeData_Userdata m_data;  // 0x8
};

struct VisitData_StructInst {
    hkbInternal::hks::VisitData_Header h2;  // 0x0
    hkbInternal::hks::ResumeData_StructInst m_data;  // 0x8
};

struct WeakStack_Entry {
    int m_weakness;  // 0x0
    hkbInternal::hks::HashTable * m_table;  // 0x8
};

enum GCPhase {
    GCSTARTING,
    GCMARKING,
    GCCLEANING,
    GCCLEANUSERDATA,
    GCCLEANSTRINGTABLE,
    GCSWEEPING,
    GCFINISHED,
};

class GarbageCollector {
    friend class MemoryAllocationsByType;
    friend class StringTable;
    friend class Visitor;
public:
    struct WeakStack {
        hkbInternal::hks::WeakStack_Entry * m_storage;  // 0x0
        int m_numEntries;  // 0x8
        unsigned int m_numAllocated;  // 0xc
    };
    struct ResumeStack {
        hkbInternal::hks::ResumeData_Entry * m_storage;  // 0x0
        int m_numEntries;  // 0x8
        unsigned int m_numAllocated;  // 0xc
    };
    struct GreyStack {
        hkbInternal::HksObject * m_storage;  // 0x0
        unsigned __int64 m_numEntries;  // 0x8
        unsigned __int64 m_numAllocated;  // 0x10
    };
    struct RemarkStack {
        hkbInternal::hks::HashTable ** m_storage;  // 0x0
        unsigned __int64 m_numAllocated;  // 0x8
        unsigned __int64 m_numEntries;  // 0x10
    };
private:
    void processAllCoroutines();
    void cleanWeakTables();
    void calculateRequiredSpace();
    void processInternList();
    int finalize(hkbInternal::lua_State *, hkbInternal::hks::UserData *);
    void error(hkbInternal::lua_State *);
    static int markMethod(hkbInternal::hks::Method *);
    void markGreyStack(unsigned __int64);
    static int markInternString(hkbInternal::hks::InternString *);
    void markUserdata_extend(hkbInternal::hks::UserData *, hkbInternal::hks::VisitData_Header *, unsigned __int64);
    void markUserdata_resume(hkbInternal::hks::ResumeData_Entry *, unsigned __int64);
    void markUserdata_common(hkbInternal::hks::UserData *, hkbInternal::hks::VisitData_Userdata *, unsigned __int64);
    void markState_extend(hkbInternal::lua_State *, hkbInternal::hks::VisitData_Header *, unsigned __int64);
    void markState_resume(hkbInternal::hks::ResumeData_Entry *, unsigned __int64);
    void markState_common(hkbInternal::lua_State *, hkbInternal::hks::VisitData_State *, unsigned __int64);
    void markStructProto(const hkbInternal::hks::StructProto *);
    void markCClosure_extend(hkbInternal::hks::cclosure *, hkbInternal::hks::VisitData_Header *, unsigned __int64);
    void markCClosure_resume(hkbInternal::hks::ResumeData_Entry *, unsigned __int64);
    void markCClosure_common(hkbInternal::hks::cclosure *, hkbInternal::hks::VisitData_CClosure *, unsigned __int64);
    void markUpvalue(hkbInternal::hks::UpValue *, hkbInternal::hks::VisitData_Header *, unsigned __int64);
    void markTable_extend(hkbInternal::hks::HashTable *, hkbInternal::hks::VisitData_Header *, unsigned __int64);
    void markTable_resume(hkbInternal::hks::ResumeData_Entry *, unsigned __int64);
    void markTable_common(hkbInternal::hks::HashTable *, hkbInternal::hks::VisitData_Table *, unsigned __int64);
    void markWeakTable(hkbInternal::hks::HashTable *, hkbInternal::hks::VisitData_Table *, unsigned __int64);
    void markStruct_extend(hkbInternal::hks::StructInst *, hkbInternal::hks::VisitData_Header *, unsigned __int64);
    void markStruct_resume(hkbInternal::hks::ResumeData_Entry *, unsigned __int64);
    void markStruct_common(hkbInternal::hks::StructInst *, hkbInternal::hks::VisitData_StructInst *, unsigned __int64);
    void markClosure_extend(hkbInternal::hks::HksClosure *, hkbInternal::hks::VisitData_Header *, unsigned __int64);
    void markClosure_resume(hkbInternal::hks::ResumeData_Entry *, unsigned __int64);
    void markClosure_common(hkbInternal::hks::HksClosure *, hkbInternal::hks::VisitData_Closure *, unsigned __int64);
    hkbInternal::hks::ResumeData_Entry * pushVisitStack(int);
    void decrementCounter(int);
    void checkIncrement(hkbInternal::hks::VisitData_Header *);
    void checkLocalIncrement(const int);
    void pushGreyStack(const hkbInternal::HksObject *);
    void pushTableRehashStack(hkbInternal::hks::HashTable *);
    void pushWeakTable(hkbInternal::hks::HashTable *, int);
    void markTObject(hkbInternal::HksObject *, hkbInternal::hks::VisitData_Header *, unsigned __int64);
    void markTRegister(hkbInternal::HksObject, hkbInternal::hks::VisitData_Header *, unsigned __int64);
    void markStateStacks(unsigned __int64);
    int increment(hkbInternal::lua_State *, hkbInternal::hks::GC_Call_Type, int);
    void decrementCheckIncrement(int, hkbInternal::hks::VisitData_Header *);
    int decrementNeedJump(int);
    void createFinalizerState();
    void finalizeUserdata(hkbInternal::lua_State *);
    static int luaWrapper_finalizeUserdata(hkbInternal::lua_State *);
    void finalizeUserdataWorker(hkbInternal::lua_State *);
    void finalizeALLUserdataWorker(hkbInternal::lua_State *);
    void initVisitStack();
    void initWeakStack(int);
public:
    void shutdown();
    void saveTableValue(const hkbInternal::HksObject *);
    unsigned __int64 getAllocatedSize() const;
    void profileDumpAllocations() const;
    void clearTableValue();
    void saveValue(const hkbInternal::hks::HashTable *);
    void clearValue();
    void checkStep(hkbInternal::lua_State *, unsigned __int64);

    void writeBarrierNewObject(hkbInternal::hks::UpValue * object) {
        if (isMarking())
            object->setBlack();
    }

    void writeBarrierNewUserdata(hkbInternal::hks::ChunkHeader * chunk) {
        chunk->setWhite();
        if (m_lastBlackUD->getNext() == chunk)
            m_lastBlackUD = static_cast<hkbInternal::hks::UserData *>(chunk);
    }

    void writeBarrier(const hkbInternal::hks::GenericChunkHeader *, const hkbInternal::HksObject *);
    void tableRehashBarrier(hkbInternal::hks::HashTable *);

    void writeBarrierStringAccess(hkbInternal::hks::InternString * string) {
        if (m_phase >= GCCLEANING && m_phase <= GCCLEANSTRINGTABLE && !string->isStatic())
            string->setBlack();
    }

    void stop() { m_stopped = true; }

    void restart() {
        m_stopped = false;
        if (!m_finalizerState)
            createFinalizerState();
    }

    int setPause(int pause) {
        int previous = m_pauseMultiplier;
        m_pauseMultiplier = pause;
        return previous;
    }

    void setGCPolicy(int (*policy)(hkbInternal::lua_State *)) { m_gcPolicy = policy; }
    int setStepMul(int);
    int stepNonIncremental(hkbInternal::lua_State *, hkbInternal::hks::GC_Call_Type);
    int stepIncremental(hkbInternal::lua_State *, hkbInternal::hks::GC_Call_Type, int);
    void initialize(hkbInternal::lua_State *, int, int, int (*)(hkbInternal::lua_State *), int);
    bool isMarking() const { return m_phase == GCMARKING; }
    int isInGcCycle() const;
    bool isSweeping() const;
    int isFinalizing() const;
    void checkDepth(unsigned __int64, hkbInternal::hks::VisitData_Header *);
    int isInGC() const;
    void setWeights(const hkbInternal::hks::HksGcWeights &);
    const hkbInternal::hks::HksGcWeights & getWeights() { return m_costs; }
private:
    // Breaks the work off: it goes on from the resume stack at the next step.
    __declspec(noreturn) void yield(hkbInternal::hks::VisitData_Header *);
    int m_target;  // 0x0
    int m_stepsLeft;  // 0x4
    int m_stepLimit;  // 0x8
    hkbInternal::hks::HksGcWeights m_costs;  // 0xc
    int m_unit;  // 0x3c
    _SETJMP_FLOAT128 (*m_jumpPoint)[16];  // 0x40
    hkbInternal::lua_State * m_mainState;  // 0x48
    hkbInternal::lua_State * m_finalizerState;  // 0x50
    hkbInternal::hks::MemoryManager * m_memory;  // 0x58
    int m_phase;  // 0x60
    hkbInternal::hks::GarbageCollector::ResumeStack m_resumeStack;  // 0x68
    hkbInternal::hks::GarbageCollector::GreyStack m_greyStack;  // 0x78
    hkbInternal::hks::GarbageCollector::RemarkStack m_remarkStack;  // 0x90
    hkbInternal::hks::GarbageCollector::WeakStack m_weakStack;  // 0xa8
    int m_finalizing;  // 0xb8
    hkbInternal::HksObject m_safeTableValue;  // 0xc0
    hkbInternal::lua_State * m_startOfStateStackList;  // 0xd0
    hkbInternal::lua_State * m_endOfStateStackList;  // 0xd8
    hkbInternal::lua_State * m_currentState;  // 0xe0
public:
    hkbInternal::HksObject m_safeValue;  // 0xe8
    void * m_compiler;  // 0xf8
    void * m_bytecodeReader;  // 0x100
    void * m_bytecodeWriter;  // 0x108
private:
    int m_pauseMultiplier;  // 0x110
    int m_stepMultiplier;  // 0x114
    bool m_stopped;  // 0x118
    int (*m_gcPolicy)(hkbInternal::lua_State *);  // 0x120
    unsigned __int64 m_pauseTriggerMemoryUsage;  // 0x128
    int m_stepTriggerCountdown;  // 0x130
    unsigned int m_stringTableIndex;  // 0x134
    unsigned int m_stringTableSize;  // 0x138
    hkbInternal::hks::UserData * m_lastBlackUD;  // 0x140
    hkbInternal::hks::UserData * m_activeUD;  // 0x148
};

inline void GC_WRITE_BARRIER(hkbInternal::hks::GarbageCollector & collector, const hkbInternal::hks::ChunkHeader * owner, const hkbInternal::HksObject * object) {
    if (collector.isMarking())
        collector.writeBarrier(owner, object);
}

inline void GC_WRITE_BARRIER_USERDATA(hkbInternal::hks::GarbageCollector & collector, const hkbInternal::hks::GenericChunkHeader * owner, const hkbInternal::HksObject * object) {
    if (collector.isMarking())
        collector.writeBarrier(owner, object);
}

inline void GC_TABLE_REHASH_BARRIER(hkbInternal::hks::GarbageCollector & collector, hkbInternal::hks::HashTable * table) {
    if (collector.isMarking())
        collector.tableRehashBarrier(table);
}

}  // namespace hks

}  // namespace hkbInternal
