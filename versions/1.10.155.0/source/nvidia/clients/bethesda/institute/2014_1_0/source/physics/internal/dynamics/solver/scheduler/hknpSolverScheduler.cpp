#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <cstdint>
#include "havok_base.h"
#include "BSTArray.h"

// @f4 0x1419e0740
// hknpSolverSchedulerTask::process   hknpsolverscheduler.cpp:491
namespace f4m_1419e0750 {
typedef __int64 (*Callback)(int);
extern __int64 imp_TlsGetValue;
extern unsigned char DAT_142c630d0[];
extern unsigned char DAT_142dbb6f0[];
extern unsigned char DAT_142dbb748[];
extern int hkMonitorStream_m_instance;
extern int hkThreadNumber;
void hknpSolverScheduler_executeTask(__int64, __int64, int, int, int, __int64);

__int64 hknpSolverSchedulerTask_process(__int64 obj)
{
    __int64 ptr3;
    __int64 ptr4;
    __int64 ptr7;
    __int64 ptr8;
    __int64 value = ((Callback)imp_TlsGetValue)((int)(unsigned int)hkThreadNumber);
    unsigned int value2 = hkMonitorStream_m_instance;
    __int64 value3 = value;
    __int64 ptr = ((Callback)imp_TlsGetValue)((int)value2);
    __int64 ptr2 = ptr;
    if ((int)(unsigned int)value3 > 0) {
        ptr3 = *(__int64*)((char*)ptr + 8);
        if ((unsigned __int64)ptr3 < (unsigned __int64)*(__int64*)((char*)ptr + 0x18)) {
            *(__int64*)ptr3 = (__int64)DAT_142dbb6f0;
            *(int*)((char*)ptr3 + 8) = (unsigned int)__rdtsc();
            *(__int64*)((char*)ptr2 + 8) = ptr3 + 16;
        }
        ptr4 = *(__int64*)((char*)ptr2 + 8);
        if ((unsigned __int64)ptr4 < (unsigned __int64)*(__int64*)((char*)ptr2 + 0x18)) {
            *(__int64*)ptr4 = (__int64)DAT_142dbb748;
            *(int*)((char*)ptr4 + 8) = (unsigned int)__rdtsc();
            *(__int64*)((char*)ptr2 + 8) = ptr4 + 16;
        }
    }
    __int64 ptr5 = *(__int64*)((char*)obj + 0x10);
    hknpSolverScheduler_executeTask((__int64)(int)value3 * 992 + (*(__int64*)((char*)ptr5 + 0x10) + 16), ptr5, (unsigned int)*(unsigned char*)((char*)obj + 0x20), (unsigned int)*(unsigned char*)((char*)obj + 0x21), (int)value3, obj + 24);
    __int64 ptr6 = *(__int64*)((char*)obj + 0x10);
    unsigned int value4 = *(unsigned char*)((char*)obj + 0x21);
    __int64 result = (unsigned int)*(int*)((char*)*(__int64*)((char*)ptr6 + 0x28) + 0xbc) - 1;
    if (value4 == (unsigned int)result) {
        *(unsigned char*)((char*)obj + 0x20) += (unsigned char)1;
        *(unsigned char*)((char*)obj + 0x21) = 0;
    } else {
        *(unsigned char*)((char*)obj + 0x21) = (unsigned char)((unsigned char)value4 + 1);
    }
    if ((int)(unsigned int)value3 > 0) {
        ptr7 = *(__int64*)((char*)ptr2 + 8);
        if ((unsigned __int64)ptr7 < (unsigned __int64)*(__int64*)((char*)ptr2 + 0x18)) {
            *(__int64*)ptr7 = (__int64)DAT_142c630d0;
            *(int*)((char*)ptr7 + 8) = (unsigned int)__rdtsc();
            result = ptr7 + 16;
            *(__int64*)((char*)ptr2 + 8) = result;
        }
        ptr8 = *(__int64*)((char*)ptr2 + 8);
        if ((unsigned __int64)ptr8 < (unsigned __int64)*(__int64*)((char*)ptr2 + 0x18)) {
            *(__int64*)ptr8 = (__int64)DAT_142c630d0;
            *(int*)((char*)ptr8 + 8) = (unsigned int)__rdtsc();
            result = ptr8 + 16;
            *(__int64*)((char*)ptr2 + 8) = result;
        }
    }
    return result;
}
}   // namespace f4m_1419e0750

// @f4 0x1419e0890
// hknpSolverSchedulerTask::getName   hknpsolverscheduler.cpp:511
namespace f4m_1419e08a0 {
// src: PC_PDB_2019 0x1419e08a0
// virtual void hknpSolverSchedulerTask::getName(hkStringBuf& nameOut, hkStringBuf* nodeAttributesOut) const
// (Havok/Physics/Internal/Dynamics/Solver/Scheduler/hknpSolverScheduler.cpp): names the task for a dependency graph
// dump as "<code>(<a>,<b>)" from its task data, and gives the graph node's shape attributes.

// src: Havok (hkStringBuf)
class hkStringBuf
{
public:
    hkStringBuf& operator=(const char* s);
    void printf(const char* fmt, ...);
};

// src: Havok (hkTask, reduced)
class hkTask
{
public:
    virtual ~hkTask();

    char m_unk08[0x10 - 0x08];
};

struct hknpSolverStepInfo;

// src: PC_PDB_2019 (hknpSolverSchedulerTaskData; field names reasoned from their use in the task name)
struct hknpSolverSchedulerTaskData
{
    unsigned char m_stage;          // 00
    unsigned char m_stageType;      // 01
    unsigned char m_unk02;          // 02
    unsigned char m_firstIndex;     // 03
    unsigned char m_secondIndex;    // 04
};

// src: PC_PDB_2019 (hknpSolverSchedulerTask)
struct hknpSolverSchedulerTask : public hkTask
{
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void getName(hkStringBuf& nameOut, hkStringBuf* nodeAttributesOut) const;

    hknpSolverStepInfo* m_solverStepInfo;       // 10
    hknpSolverSchedulerTaskData m_data;         // 18
};

void hknpSolverSchedulerTask::getName(hkStringBuf& nameOut, hkStringBuf* nodeAttributesOut) const
{
    const char* attributes = "shape=box";
    const char* name;
    switch (m_data.m_stage) {
    case 0:
        switch (m_data.m_stageType) {
        case 0:
            name = "JC";
            attributes = "shape=diamond,style=rounded";
            break;
        case 1:
            name = "MC";
            attributes = "shape=ellipse";
            break;
        case 2:
            name = "FC";
            attributes = "shape=ellipse";
            break;
        default:
            name = "?C";
            break;
        }
        break;
    case 1:
        name = "IN";
        break;
    case 2:
        name = "GC";
        break;
    case 3:
        name = "AB";
        break;
    default:
        name = "??";
        break;
    }
    nameOut.printf("%s(%d,%d)", name, m_data.m_firstIndex, m_data.m_secondIndex);
    if (nodeAttributesOut)
        *nodeAttributesOut = attributes;
}
}   // namespace f4m_1419e08a0

// @f4 0x1419e1710
// hknpSolverScheduler::addNonSolverTasks   hknpsolverscheduler.cpp:479
namespace f4m_1419e1720 {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct hkTaskGraph;
class hknpSolverStepInfo;

class hkTask : public hkReferencedObject {
public:
    virtual void process() = 0;
    virtual void getName(hkStringBuf& name, hkStringBuf* attributes) const;
    virtual void* getSpuElf();
};

struct hknpSolverSchedulerTaskData {
    enum ProcessType { SOLVE, SUB_INTEGRATE, GARBAGE_COLLECT_INACTIVE_CACHES, ADD_ACTIVE_BODY_PAIRS };

    hknpSolverSchedulerTaskData() {}
    explicit hknpSolverSchedulerTaskData(ProcessType type)
        : m_processType(type), m_gridType(0), m_linkIndex(0), m_cellIndex(0xff), m_otherCellIndex(0xff),
          m_subIntegrateFlags(0) {}

    hkEnum<ProcessType, hkUint8> m_processType;
    hkUint8 m_gridType;
    hkUint8 m_linkIndex;
    hkUint8 m_cellIndex;
    hkUint8 m_otherCellIndex;
    hkUint8 m_subIntegrateFlags;
};

__declspec(align(16)) struct hknpSolverSchedulerTask : hkTask {
    hknpSolverSchedulerTask() {}
    hknpSolverSchedulerTask(hknpSolverSchedulerTaskData::ProcessType type, hknpSolverStepInfo* stepInfo)
        : m_stepInfo(stepInfo), m_iteration(0), m_subStep(0)
    {
        ::new (reinterpret_cast<hkPlacementNewArg*>(&m_data)) hknpSolverSchedulerTaskData(type);
    }

    virtual void process();
    virtual void getName(hkStringBuf& name, hkStringBuf* attributes) const;

    hknpSolverStepInfo* m_stepInfo;
    hknpSolverSchedulerTaskData m_data;
    hkUint16 m_taskDataPadding;
    hkUint8 m_iteration;
    hkUint8 m_subStep;
};

class hknpSolverScheduler {
public:
    static void addNonSolverTasks(hkTaskGraph* graph, hkArray<hknpSolverSchedulerTask>& tasks, int numTypes,
                                  const hknpSolverSchedulerTaskData::ProcessType* types, hknpSolverStepInfo* stepInfo);
};

// src: PC_PDB_2019 0x1419e1720
void hknpSolverScheduler::addNonSolverTasks(hkTaskGraph*, hkArray<hknpSolverSchedulerTask>& tasks, int numTypes,
                                           const hknpSolverSchedulerTaskData::ProcessType* types,
                                           hknpSolverStepInfo* stepInfo)
{
    for (int i = 0; i < numTypes; ++i) {
        const hknpSolverSchedulerTaskData::ProcessType type = types[i];
        new (&tasks._expandOne(hkContainerHeapAllocator_s_alloc)) hknpSolverSchedulerTask(type, stepInfo);
    }
}
}   // namespace f4m_1419e1720

// @f4 0x1419e1810
// hknpSolverScheduler::executeTask   hknpsolverscheduler.cpp:586
namespace f4m_1419e1820 {
// src: PC_PDB_2019 0x1419e1820
class hknpSolverData;
class hknpDeactivationStepInfo;
template <typename T> class hknpGrid {};
struct hknpIdxRange {};

class hknpSimulationThreadContext {
public:
    unsigned char m_f00[0x250];
    hknpDeactivationStepInfo* m_f250;
    hknpGrid<hknpIdxRange>* m_f258;
};

class hknpSolverStepInfo {
public:
    unsigned char m_f00[0x18];
    const hknpSolverData* m_f18;
    unsigned char m_f20[8];
    struct {
        unsigned char m_f00[0xbc];
        int m_f0bc;
    }* m_f28;
};

struct hknpSolverSchedulerTaskData {
    unsigned char m_type;
    unsigned char m_f01;
    unsigned char m_f02;
    unsigned char m_f03;
    unsigned char m_f04;
    unsigned char m_flags;
};

void hknpAddActiveBodyPairsProcess(const hknpSolverData* a, hknpDeactivationStepInfo* b, hknpGrid<hknpIdxRange>* c);
void hknpGarbageCollectInactiveCachesProcess(const hknpSimulationThreadContext& a, unsigned char b);
void hknpSubIntegrateProcess(const hknpSimulationThreadContext& a, int b, int c, int d, unsigned char e, hknpSolverStepInfo* f);
void hknpStepConstraintJacobianProcess(const hknpSimulationThreadContext& a, int b, int c, int d, unsigned char e, unsigned char f, unsigned char g, unsigned char h, hknpSolverStepInfo* i);

class hknpSolverScheduler {
public:
    static bool executeTask(const hknpSimulationThreadContext& threadCtx, hknpSolverStepInfo* __restrict stepInfo, int a, int b, int c, const hknpSolverSchedulerTaskData& taskData);
};

bool hknpSolverScheduler::executeTask(const hknpSimulationThreadContext& threadCtx, hknpSolverStepInfo* __restrict stepInfo, int a, int b, int c, const hknpSolverSchedulerTaskData& taskData) {
    bool isFirst = (a == 0 && b == 0);
    bool isLast = (b == stepInfo->m_f28->m_f0bc - 1);
    unsigned char f4 = taskData.m_f04;
    unsigned char f3 = taskData.m_f03;
    switch (taskData.m_type) {
    case 0:
        hknpStepConstraintJacobianProcess(threadCtx, a, b, c, taskData.m_f01, taskData.m_f02, f3, f4, stepInfo);
        break;
    case 1:
        if (isLast) {
            hknpSubIntegrateProcess(threadCtx, a, b, c, f3, stepInfo);
        }
        break;
    case 2:
        if (isFirst) {
            hknpGarbageCollectInactiveCachesProcess(threadCtx, f3);
        }
        break;
    case 3:
        if (isFirst) {
            hknpAddActiveBodyPairsProcess(stepInfo->m_f18, threadCtx.m_f250, threadCtx.m_f258);
        }
        break;
    }
    if (isLast) {
        if (taskData.m_flags & 1) {
            hknpSubIntegrateProcess(threadCtx, a, b, c, f3, stepInfo);
        }
        if (taskData.m_flags & 2) {
            hknpSubIntegrateProcess(threadCtx, a, b, c, f4, stepInfo);
        }
    }
    return false;
}
}   // namespace f4m_1419e1820

// @f4 0x1419e19a0
// `anonymous namespace'::hasMoreElements   hknpsolverscheduler.cpp:43
namespace f4m_1419e19b0 {
bool hasMoreElements_f(const int* left, const int* right)
{
    return *left > *right;
}
}   // namespace f4m_1419e19b0

// @f4 0x1419e1be0
// hkAllocateStack<hkTaskGraph::Dependency>   hkmemoryrouter.h:370
namespace f4m_1419e1bf0 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x1419e1bf0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc_1419e1bf0 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc_1419e1bf0* self, int size);

void* hkAllocateStack_f(int n, const char*) {
    StackAlloc_1419e1bf0* s = reinterpret_cast<StackAlloc_1419e1bf0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 4 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace f4m_1419e1bf0

// @f4 0x1419e1c30
// hkDeallocateStack<hkTaskGraph::Dependency>   hkmemoryrouter.h:383
namespace f4m_1419e1c40 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x1419e1c40)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc_1419e1c40 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc_1419e1c40* self, void* ptr, int size);

void hkDeallocateStack_f(void* ptr, int n) {
    int sz = (n * 4 + 0x7f) & ~0x7f;
    StackAlloc_1419e1c40* s = reinterpret_cast<StackAlloc_1419e1c40*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace f4m_1419e1c40

// @f4 0x1419e1ca0
// hkAlgorithm::quickSort<unsigned char,`anonymous namespace'::JacGridPrioritySorter>   hksort.inl:143
namespace f4m_1419e1cb0 {
struct CmpLess
{
    void* m_pContext;
};

void hkAlgorithm_quickSortRecursive(void* pArr, int iLow, int iHigh, CmpLess cmpLess);

void hkAlgorithm_quickSort(void* pArr, int iSize, CmpLess cmpLess)
{
    if (iSize > 1)
        hkAlgorithm_quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
}
}   // namespace f4m_1419e1cb0

// @f4 0x1419e1ce0
// hkAlgorithm::quickSortRecursive<unsigned char,`anonymous namespace'::JacGridPrioritySorter>   hksort.inl:92
namespace f4m_1419e1cf0 {
namespace
{
// Orders jacobian grid cells by their priority byte.  src: PDB name; layout from the code (8-byte entries, priority at +4)
struct JacGridPrioritySorter
{
    struct Cell
    {
        uint32_t uiData;
        uint8_t ucPriority;
        uint8_t pad05[3];
    };

    bool operator()(unsigned char a, unsigned char b) const { return m_cells[a].ucPriority < m_cells[b].ucPriority; }

    const Cell* m_cells;
};
}

// hkAlgorithm::quickSortRecursive<unsigned char, JacGridPrioritySorter> (Havok's hkSort.inl).
// src: PC_PDB_2019 0x1419e1cf0
void hkAlgorithm_quickSortRecursive(unsigned char* pArr, int d, int h, JacGridPrioritySorter cmpLess)
{
    int i, j;
    unsigned char zal;
begin:
    i = h;
    j = d;
    zal = pArr[(d + h) >> 1];
    do
    {
        while (cmpLess(pArr[j], zal)) j++;
        while (cmpLess(zal, pArr[i])) i--;
        if (i >= j)
        {
            if (i != j)
            {
                unsigned char t = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = t;
            }
            i--;
            j++;
        }
    } while (j <= i);
    if (d < i) hkAlgorithm_quickSortRecursive(pArr, d, i, cmpLess);
    if (j < h)
    {
        d = j;
        goto begin;
    }
}
}   // namespace f4m_1419e1cf0

// @f4 0x1419e1dc0
// hkAlgorithm::quickSortRecursive<`anonymous namespace'::CellInfo,bool (__cdecl*)(A0x6fd71d6e::CellInfo const &,A0x6fd71d6e::CellInfo const &)>   hksort.inl:92
namespace f4m_1419e1dd0 {
// src: PDB 1.10.155
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Elem_141ac7db0 { uint64_t raw; };

void quickSortRecursive_1419e1dd0(
    Elem_141ac7db0* pArr,
    int d,
    int h,
    bool (*cmpLess)(const Elem_141ac7db0&, const Elem_141ac7db0&))
{
    int i, j;
    __declspec(align(16)) Elem_141ac7db0 str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                Elem_141ac7db0 zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive_1419e1dd0(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace f4m_1419e1dd0

// @f4 0x1419e1f80
// hkArray<unsigned char,hkContainerHeapAllocator>::hkArray<unsigned char,hkContainerHeapAllocator>   hkarray.inl:540
namespace f4m_1419e1f90 {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void* bufAlloc(int& reqNumBytesInOut);  // 18

	template <class T> T* _bufAlloc(int& reqNumInOut)
	{
		const int SIZE_ELEM = sizeof(T);
		int n = reqNumInOut * SIZE_ELEM;
		void* p = bufAlloc(n);
		reqNumInOut = n / SIZE_ELEM;
		return static_cast<T*>(p);
	}
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // container heap allocator

struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator> class hkArray
{
public:
	enum { DONT_DEALLOCATE_FLAG = 0x80000000 };
	hkArray(int n);
	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1419e1f90
template <>
hkArray<unsigned char, hkContainerHeapAllocator>::hkArray(int n)
{
	m_data = 0;
	m_size = 0;
	m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	const int size = n;
	unsigned char* p = 0;
	if (n)
		p = hkContainerHeapAllocator::get()._bufAlloc<unsigned char>(n);
	m_data = p;
	m_size = size;
	m_capacityAndFlags = n ? n : DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1419e1f90

// @f4 0x1419e2130
// hknpSolveTaskContext::hknpSolveTaskContext   hknpsimulationtaskcontext.h:58
namespace f4m_1419e2140 {
extern unsigned long hkThreadNumber, hkMonitorStream_m_instance;
class hkMonitorStream
{
    struct TimerCommand {const char* command;unsigned int time0,time1;};
public:
    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    bool m_isBufferAllocatedOnTheHeap;
    bool memoryAvailable() const {return m_end.val()<m_capacityMinus16.val();}
    char* getEnd() const {return m_end.val();}
    void setEnd(char* end) {m_end=end;}
    void TimerBegin(const char* name)
    {
        {
            TimerCommand* timer=reinterpret_cast<TimerCommand*>(getEnd());
            timer->command=name;
            timer->time0=static_cast<unsigned int>(__rdtsc());
            setEnd(reinterpret_cast<char*>(timer+1));
        }
    }
};
struct hknpSolveTaskContext
{
    const int m_threadIndex;
    hkMonitorStream& m_monitorStream;
    hknpSolveTaskContext();
};
// src: PC_PDB_2019 0x1419e2140
hknpSolveTaskContext::hknpSolveTaskContext() : m_threadIndex(static_cast<int>(reinterpret_cast<intptr_t>(TlsGetValue(hkThreadNumber)))), m_monitorStream(*static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)))
{
    if(m_threadIndex>0) {
        if(m_monitorStream.memoryAvailable()) m_monitorStream.TimerBegin("TtPhysics");
        if(m_monitorStream.memoryAvailable()) m_monitorStream.TimerBegin("TtSolve");
    }
}
}   // namespace f4m_1419e2140

// @f4 0x1419e2280
// hkArray<`anonymous namespace'::CellInfo,hkContainerHeapAllocator>::~hkArray<`anonymous namespace'::CellInfo,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1419e2290 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419e2290)

struct hkMemoryAllocator_1419e2290 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1419e2290 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419e2290 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419e2290*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419e2290<Elem_1419e2290>;
}   // namespace f4m_1419e2290

// @f4 0x1419e22f0
// hkInplaceArray<`anonymous namespace'::CellInfo,32,hkContainerHeapAllocator>::~hkInplaceArray<`anonymous namespace'::CellInfo,32,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_1419e2300 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419e2300)

struct hkMemoryAllocator_1419e2300 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1419e2300 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419e2300 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419e2300*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419e2300<Elem_1419e2300>;
}   // namespace f4m_1419e2300

// @f4 0x1419e2530
// hknpSolverSchedulerTask::`scalar deleting destructor'
namespace f4m_1419e2540 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1419e2540(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419e2540

// @f4 0x1419e2590
// hkArrayBase<`anonymous namespace'::CellInfo>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1419e25a0 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1419e25a0

// @f4 0x1419e25f0
// hkArrayBase<hknpSolverSchedulerTask>::_expandOne   hkarray.inl:361
namespace f4m_1419e2600 {
struct TaskEntry_1419e2600
{
    void* vtable;              
    uint32_t flags;            
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct TaskEntryArray_1419e2600
{
    TaskEntry_1419e2600* data;
    int32_t size;
    uint32_t capacityBits;
};

extern void* hkContainerHeapAllocator_s_alloc;
extern uint8_t DAT_142deffe8;

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

TaskEntry_1419e2600* hkArrayBase_expandOne(TaskEntryArray_1419e2600* array, void* lock)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, array, 0x30);

    TaskEntry_1419e2600* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->vtable = &DAT_142deffe8;
        slot->flags = 0xffff0001;
    }

    return array->data + array->size++;
}
}   // namespace f4m_1419e2600

// @f4 0x1419e2660
// hkArrayBase<`anonymous namespace'::CellInfo>::_reserve   hkarray.inl:76
namespace f4m_1419e2670 {
struct HashSlot_1419e2670
{
    uint32_t value;
};

struct HashTable_1419e2670
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_1419e2670* slot, void* key, HashTable_1419e2670* table, int capacity, int mode);

HashSlot_1419e2670* hkArrayBase_reserve(HashTable_1419e2670* table, HashSlot_1419e2670* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1419e2670

// @f4 0x1419e26e0
// hkArray<`anonymous namespace'::CellInfo,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1419e26f0 {
// src: PC_PDB_2019 0x1419e26f0

extern char hkContainerHeapAllocator_s_alloc[];

class HeapAllocator {
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void Free(void* p, int size);
};

class CellInfo {
public:
    char m_pad[8];
};

class CellInfoArray {
public:
    CellInfo* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArray_clearAndDeallocate(CellInfoArray* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        HeapAllocator* allocator = reinterpret_cast<HeapAllocator*>(hkContainerHeapAllocator_s_alloc);
        allocator->Free(self->m_data,
            (self->m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(CellInfo)));
        self->m_data = 0;
        self->m_capacityAndFlags = 0x80000000;
        return;
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1419e26f0

// @f4 0x1419e2740
// hkArray<hknpSolverSchedulerTask,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_1419e2750 {
struct TaskEntry_1419e2750
{
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct TaskEntryArray_1419e2750
{
    TaskEntry_1419e2750* data;
    int32_t size;
    uint32_t capacityBits;
};

extern void* hkContainerHeapAllocator_s_alloc;
extern uint8_t DAT_142deffe8;

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

TaskEntry_1419e2750* hkArray_expandOne(TaskEntryArray_1419e2750* array)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x30);

    TaskEntry_1419e2750* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk08 = 0xffff0001;
        slot->vtable = &DAT_142deffe8;
    }

    return array->data + array->size++;
}
}   // namespace f4m_1419e2750

// @f4 0x1419e2830
// hkArray<`anonymous namespace'::CellInfo,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_1419e2840 {
struct HashSlot_1419e2670;
struct HashTable_1419e2670;

struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern void* hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot_1419e2670*,void*,HashTable_1419e2670*,int,int);

HashSlot* hkArray_reserve(HashTable* table, HashSlot* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1419e2670*)slot, &hkContainerHeapAllocator_s_alloc, (HashTable_1419e2670*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1419e2840
