#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <windows.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include <stdint.h>
#include <emmintrin.h>

// @f4 0x141a9e3f0
// hkMonitorStreamStringMap::hkMonitorStreamStringMap   hkmonitorstreamanalyzer.cpp:24
namespace f4m_141a9e400 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* hkMonitorStreamStringMap_ctor(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_141a9e400

// @f4 0x141a9e410
// hkMonitorStreamStringMap::hkMonitorStreamStringMap   hkmonitorstreamanalyzer.cpp:28
namespace f4m_141a9e420 {
// src: PC_PDB_2019 0x141a9e420  hkMonitorStreamStringMap::hkMonitorStreamStringMap(hkFinishLoadedObjectFlag f)
struct hkMonitorStreamStringMap_ctor_2
{
    hkMonitorStreamStringMap_ctor_2();
};

hkMonitorStreamStringMap_ctor_2::hkMonitorStreamStringMap_ctor_2()
{
}
}   // namespace f4m_141a9e420

// @f4 0x141a9e420
// hkMonitorStreamStringMap::StringMap::StringMap   hkmonitorstreamanalyzer.cpp:32
namespace f4m_141a9e430 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_ctor(void*);

void* hkMonitorStreamStringMap_StringMap_ctor(Object* apArg1)
{
    hkStringPtr_ctor(&apArg1->m8);
    return apArg1;
}
}   // namespace f4m_141a9e430

// @f4 0x141a9e450
// hkMonitorStreamStringMap::StringMap::StringMap   hkmonitorstreamanalyzer.cpp:36
namespace f4m_141a9e460 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_ctor_2(void*);

void* hkMonitorStreamStringMap_StringMap_ctor_2(Object* apArg1)
{
    hkStringPtr_ctor_2(&apArg1->m8);
    return apArg1;
}
}   // namespace f4m_141a9e460

// @f4 0x141a9e480
// hkMonitorStreamFrameInfo::hkMonitorStreamFrameInfo   hkmonitorstreamanalyzer.cpp:124
namespace f4m_141a9e490 {
extern void hkStringPtr_ctor_3(uint64_t, uint64_t);

int64_t hkMonitorStreamFrameInfo_ctor(int64_t argument1)
{
  hkStringPtr_ctor_3((uint64_t)(argument1), (uint64_t)("Unknown Heading"));
  *(uint64_t *)(argument1 + 0xc) = 1;
  *(uint32_t *)(argument1 + 8) = 0;
  *(uint64_t *)(argument1 + 0x20) = 0;
  *(uint32_t *)(argument1 + 0x14) = 0x3f800000;
  *(uint64_t *)(argument1 + 0x18) = 0x3f800000;
  return argument1;
}
}   // namespace f4m_141a9e490

// @f4 0x141a9e4d0
// hkMonitorStreamColorTable::findColor   hkmonitorstreamanalyzer.cpp:2326
namespace f4m_141a9e4e0 {
extern uint64_t hkString_strCasecmp(uint64_t, uint64_t);

uint32_t hkMonitorStreamColorTable_findColor(int64_t argument1,uint64_t argument2)
{
  int value1;
  int value2;
  int64_t value3;

  value2 = 0;
  if (0 < *(int *)(argument1 + 0x18)) {
    value3 = 0;
    do {
      value1 = (int)hkString_strCasecmp((uint64_t)(*(uint64_t *)(value3 + *(int64_t *)(argument1 + 0x10)) &
                            0xfffffffffffffffe), (uint64_t)(argument2));
      if (value1 == 0) {
        return *(uint32_t *)(*(int64_t *)(argument1 + 0x10) + 8 + (int64_t)value2 * 0x10);
      }
      value2 = value2 + 1;
      value3 = value3 + 0x10;
    } while (value2 < *(int *)(argument1 + 0x18));
  }
  return *(uint32_t *)(argument1 + 0x20);
}
}   // namespace f4m_141a9e4e0

// @f4 0x141a9e5f0
// hkMonitorStreamColorTable::setupDefaultColorTable   hkmonitorstreamanalyzer.cpp:2194
namespace f4m_141a9e600 {
extern "C" unsigned int hkColor_MAROON;
extern "C" unsigned int hkColor_DARKRED;
extern "C" unsigned int hkColor_RED;
extern "C" unsigned int hkColor_CRIMSON;
extern "C" unsigned int hkColor_ORCHID;
extern "C" unsigned int hkColor_MEDIUMPURPLE;
extern "C" unsigned int hkColor_BLUE;
extern "C" unsigned int hkColor_MIDNIGHTBLUE;
extern "C" unsigned int hkColor_DARKSLATEBLUE;
extern "C" unsigned int hkColor_CORNFLOWERBLUE;
extern "C" unsigned int hkColor_LIGHTBLUE;
extern "C" unsigned int hkColor_SPRINGGREEN;
extern "C" unsigned int hkColor_SEAGREEN;
extern "C" unsigned int hkColor_LIMEGREEN;
extern "C" unsigned int hkColor_DARKGREEN;
extern "C" unsigned int hkColor_GREEN;
extern "C" unsigned int hkColor_FORESTGREEN;
extern "C" unsigned int hkColor_DARKSEAGREEN;
extern "C" unsigned int hkColor_LIGHTGREEN;
extern "C" unsigned int hkColor_PALEGREEN;
extern "C" unsigned int hkColor_BEIGE;
extern "C" unsigned int hkColor_OLIVE;
extern "C" unsigned int hkColor_YELLOW;
extern "C" unsigned int hkColor_DARKKHAKI;
extern "C" unsigned int hkColor_KHAKI;
extern "C" unsigned int hkColor_PALEGOLDENROD;
extern "C" unsigned int hkColor_WHEAT;
extern "C" unsigned int hkColor_GOLD;
extern "C" unsigned int hkColor_ORANGE;
extern "C" unsigned int hkColor_TAN;
extern "C" unsigned int hkColor_DARKORANGE;
extern "C" unsigned int hkColor_PINK;
extern "C" unsigned int hkColor_BROWN;
extern "C" unsigned int hkColor_GREY25;

struct hkMonitorStreamColorTable {
    void addColor(const char* name, unsigned int color);
    void setupDefaultColorTable();
};

// src: PC_PDB_2019 0x141a9e600
void hkMonitorStreamColorTable::setupDefaultColorTable() {
    addColor("Physics 2012", hkColor_GREY25);
    addColor("NarrowPhase", hkColor_CORNFLOWERBLUE);
    addColor("Broadphase", hkColor_BLUE);
    addColor("3AxisSweep", hkColor_MIDNIGHTBLUE);
    addColor("WaitForExport", hkColor_DARKSLATEBLUE);
    addColor("SplitIsle", hkColor_BROWN);
    addColor("PostCollide", hkColor_BEIGE);
    addColor("Maintenance", hkColor_YELLOW);
    addColor("InterIsland", hkColor_YELLOW);
    addColor("PendingOps", hkColor_YELLOW);
    addColor("ConstraintCallbacks", hkColor_YELLOW);
    addColor("SingleObj", hkColor_TAN);
    addColor("TOIs", hkColor_GOLD);
    addColor("PostSimCB", hkColor_WHEAT);
    addColor("Integrate", hkColor_GREEN);
    addColor("Actions", hkColor_SPRINGGREEN);
    addColor("SetupJobs", hkColor_LIMEGREEN);
    addColor("BuildJacTask", hkColor_SEAGREEN);
    addColor("BuildAccumulators", hkColor_OLIVE);
    addColor("BuildJacobians", hkColor_FORESTGREEN);
    addColor("Solver", hkColor_PALEGREEN);
    addColor("Solve", hkColor_PALEGREEN);
    addColor("IntegrateMotions", hkColor_LIGHTGREEN);
    addColor("SolverExport", hkColor_DARKSEAGREEN);
    addColor("GetNextJob", hkColor_DARKRED);
    addColor("GetNextTask", hkColor_DARKRED);
    addColor("FinishJob", hkColor_DARKRED);
    addColor("FinishTask", hkColor_DARKRED);
    addColor("FinishJobAndGetNext", hkColor_DARKRED);
    addColor("FinishTaskAndGetNext", hkColor_DARKRED);
    addColor("WaitForSignal", hkColor_MAROON);
    addColor("WaitForTasks", hkColor_MAROON);
    addColor("LockQueue", hkColor_RED);
    addColor("CriticalLock", hkColor_CRIMSON);
    addColor("hkSpuMoppRaycastQuery", hkColor_MEDIUMPURPLE);
    addColor("VehicleManager", hkColor_PALEGOLDENROD);
    addColor("Vehicle", hkColor_WHEAT);
    addColor("VehicleJob", hkColor_DARKKHAKI);
    addColor("ApplyVehicleForces", hkColor_KHAKI);
    addColor("Physics", 0xffffb300);
    addColor("PreCollide", hkColor_BEIGE);
    addColor("DispatchCommands", hkColor_GOLD);
    addColor("PostCollideEvent", hkColor_WHEAT);
    addColor("BroadPhase", hkColor_BLUE);
    addColor("NarrowPhase", hkColor_CORNFLOWERBLUE);
    addColor("2ndRoundNarrowPhase", hkColor_CORNFLOWERBLUE);
    addColor("PrepareConstraints", hkColor_LIMEGREEN);
    addColor("BuildConstraintJacobians", hkColor_LIMEGREEN);
    addColor("PreSolve", hkColor_OLIVE);
    addColor("Solve", hkColor_PALEGREEN);
    addColor("SolveConstraints", hkColor_LIGHTGREEN);
    addColor("SubIntegrate", hkColor_LIMEGREEN);
    addColor("UpdateBodies", hkColor_DARKSEAGREEN);
    addColor("PostSolve", hkColor_OLIVE);
    addColor("PostSimulateEvent", hkColor_WHEAT);
    addColor("WaitForMainThread", hkColor_DARKRED);
    addColor("WaitForWorkerThreads", hkColor_DARKRED);
    addColor("WaitForOtherTasks", hkColor_DARKRED);
    addColor("ReleaseSemaphore", hkColor_MEDIUMPURPLE);
    addColor("ReleaseSemaphore_1", hkColor_MEDIUMPURPLE);
    addColor("ReleaseSemaphore_2", hkColor_MEDIUMPURPLE);
    addColor("ReleaseSemaphore_3", hkColor_MEDIUMPURPLE);
    addColor("ReleaseSemaphore_4", hkColor_MEDIUMPURPLE);
    addColor("ReleaseSemaphore_5+", hkColor_MEDIUMPURPLE);
    addColor("hkaQuantizedSampleAndCombineJob", hkColor_ORCHID);
    addColor("SampleAndBlend", hkColor_MEDIUMPURPLE);
    addColor("hkaCpuSampleAnimationJob", hkColor_YELLOW);
    addColor("hkaCpuSampleAndCombineJob", hkColor_PALEGREEN);
    addColor("SpuAnim", hkColor_LIGHTBLUE);
    addColor("Cloth", hkColor_MEDIUMPURPLE);
    addColor("Simulate", hkColor_LIGHTGREEN);
    addColor("Accumulate Actions", hkColor_SPRINGGREEN);
    addColor("Collide", hkColor_DARKGREEN);
    addColor("Collide And Solve", hkColor_DARKGREEN);
    addColor("Input Conversion", hkColor_PINK);
    addColor("Output Conversion", hkColor_PINK);
    addColor("Mesh Mesh Deform", hkColor_LIGHTBLUE);
    addColor("Mesh Bone Deform", hkColor_LIGHTBLUE);
    addColor("Skin", hkColor_BLUE);
    addColor("Gather All Vertices", hkColor_YELLOW);
    addColor("Gather Some Vertices", hkColor_YELLOW);
    addColor("Copy Vertices", hkColor_YELLOW);
    addColor("Recalculate Some Normals", hkColor_ORANGE);
    addColor("Recalculate All Normals", hkColor_ORANGE);
    addColor("Update Some Vertex Frames (N)", hkColor_ORANGE);
    addColor("Update Some Vertex Frames (T)", hkColor_DARKORANGE);
    addColor("Update Some Vertex Frames (TB)", hkColor_DARKORANGE);
    addColor("Update All Vertex Frames (N)", hkColor_ORANGE);
    addColor("Update All Vertex Frames (T)", hkColor_DARKORANGE);
    addColor("Update All Vertex Frames (TB)", hkColor_DARKORANGE);
}
}   // namespace f4m_141a9e600

// @f4 0x141a9edc0
// hkMonitorStreamAnalyzer::hkMonitorStreamAnalyzer   hkmonitorstreamanalyzer.cpp:86
namespace f4m_141a9edd0 {
// src: PC_PDB_2019 0x141a9edd0
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerDebugAllocator_s_alloc; // hkContainerDebugAllocator::s_alloc
extern float hkMonitorStreamAnalyzer_g_lastFrameTime;             // last frame time (microseconds)

struct hkResult
{
    hkResult(int e) : m_enum(e) {}
    int m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

template <class T> class hkArray
{
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    hkResult reserve(int n, hkMemoryAllocator& alloc)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return hkResult(0);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkMonitorStreamFrameInfo;

class hkMonitorStreamAnalyzer
{
public:
    hkMonitorStreamAnalyzer(int memorySize, int numThreads, int numSpus);
    void resetNumThreads(int numThreads, int numSpus);
    hkArray<hkArray<hkMonitorStreamFrameInfo> > m_frameInfos; // +0x00
    hkArray<char> m_data;                                     // +0x10
    int m_numThreads;
    int m_numSpus;
    const char* m_nodeIdForFrameOverview;                     // +0x28
};

hkMonitorStreamAnalyzer::hkMonitorStreamAnalyzer(int memorySize, int numThreads, int numSpus)
{
    hkMonitorStreamAnalyzer_g_lastFrameTime = 16666.6f;
    m_data.reserve(memorySize, hkContainerDebugAllocator_s_alloc);
    m_nodeIdForFrameOverview = "Physics 2012";
    resetNumThreads(numThreads, numSpus);
}
}   // namespace f4m_141a9edd0

// @f4 0x141a9ee70
// hkMonitorStreamAnalyzer::captureFrameDetails   hkmonitorstreamanalyzer.cpp:427
namespace f4m_141a9ee80 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkStringPtr_op_assign(__int64, __int64);
void hkArrayUtil_reserveMore(__int64, __int64, int);
void hkString_memCpy(__int64, __int64, int);
void hkMonitorStreamFrameInfo_ctor(__int64);

__int64 hkMonitorStreamAnalyzer_captureFrameDetails(__int64 obj, __int64 obj2, __int64 value, __int64 value2, __int64 obj3)
{
    unsigned int value3 = (unsigned int)*(int*)((char*)obj + 0x1c) & 1073741823;
    unsigned int value4 = (unsigned int)value2 - (unsigned int)value;
    if ((int)(value3 - *(int*)((char*)obj + 0x18)) < (int)value4) {
        *(unsigned char*)obj2 = 0;
        return obj2;
    }
    __int64 ptr = ((__int64)*(int*)((char*)obj3 + 0x1c) << 4) + *(__int64*)obj;
    if (*(int*)((char*)ptr + 8) == (int)((unsigned int)*(int*)((char*)ptr + 0xc) & 1073741823)) {
        hkArrayUtil_reserveMore((__int64)hkContainerHeapAllocator_s_alloc, ptr, 40);
    }
    __int64 value5 = *(int*)((char*)ptr + 8);
    __int64 value6 = *(__int64*)ptr + ((value5 + (value5 << 2)) << 3);
    if (value6 != 0) {
        hkMonitorStreamFrameInfo_ctor(value6);
    }
    __int64 value7 = *(int*)((char*)ptr + 8);
    __int64 ptr2 = *(__int64*)ptr + ((value7 + (value7 << 2)) << 3);
    unsigned int value8 = (unsigned int)value7 + 1;
    __int64 value9 = ptr2;
    *(int*)((char*)ptr + 8) = value8;
    hkStringPtr_op_assign(value9, obj3);
    unsigned int value10 = *(int*)((char*)obj3 + 8);
    unsigned int value11 = value4;
    *(int*)((char*)ptr2 + 8) = value10;
    *(int*)((char*)ptr2 + 0xc) = (unsigned int)*(int*)((char*)obj3 + 0xc);
    *(int*)((char*)ptr2 + 0x10) = (unsigned int)*(int*)((char*)obj3 + 0x10);
    *(int*)((char*)ptr2 + 0x14) = (unsigned int)*(int*)((char*)obj3 + 0x14);
    *(int*)((char*)ptr2 + 0x18) = (unsigned int)*(int*)((char*)obj3 + 0x18);
    *(int*)((char*)ptr2 + 0x1c) = (unsigned int)*(int*)((char*)obj3 + 0x1c);
    *(int*)((char*)ptr2 + 0x20) = (unsigned int)*(int*)((char*)obj3 + 0x20);
    *(int*)((char*)ptr2 + 0x24) = (unsigned int)*(int*)((char*)obj3 + 0x24);
    unsigned int value12 = *(int*)((char*)obj + 0x18);
    *(int*)((char*)ptr2 + 0x20) = value12;
    *(int*)((char*)ptr2 + 0x24) = value12 + value4;
    __int64 value13 = *(int*)((char*)obj + 0x18);
    unsigned int value14 = (unsigned int)value13 + value4;
    __int64 value15 = value13 + *(__int64*)((char*)obj + 0x10);
    *(int*)((char*)obj + 0x18) = value14;
    hkString_memCpy(value15, value, value11);
    *(unsigned char*)obj2 = 1;
    return obj2;
}
}   // namespace f4m_141a9ee80

// @f4 0x141a9efc0
// hkMonitorStreamAnalyzer::resetNumThreads   hkmonitorstreamanalyzer.cpp:95
namespace f4m_141a9efd0 {
// Changing the number of monitored threads: resize the per-thread frame info lists, store the thread and SPU counts
// and reset the analyzer.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

struct hkMonitorStreamFrameInfo
{
    hkStringPtr m_heading;
    int m_indexOfTimer0;
    int m_indexOfTimer1;
    int m_absoluteTimeCounter;
    float m_timerFactor0;
    float m_timerFactor1;
    int m_threadId;
    int m_frameStreamStart;
    int m_frameStreamEnd;
};

class hkMonitorStreamAnalyzer
{
public:
    void resetNumThreads(int numThreads, int numSpus);
    void reset();

    hkArray<hkArray<hkMonitorStreamFrameInfo, ContainerHeap>, ContainerHeap> m_frameInfos;
    hkArray<char, ContainerHeap> m_data;
    int m_numThreads;
    int m_numSpus;
    const char* m_nodeIdForFrameOverview;
};

// src: PC_PDB_2019 0x141a9efd0
void hkMonitorStreamAnalyzer::resetNumThreads(int numThreads, int numSpus)
{
    m_frameInfos.setSize(numThreads + numSpus);
    m_numSpus = numSpus;
    m_numThreads = numThreads;
    reset();
}
}   // namespace f4m_141a9efd0

// @f4 0x141a9f130
// hkMonitorStreamAnalyzer::reset   hkmonitorstreamanalyzer.cpp:104
namespace f4m_141a9f140 {
class hkStringPtr { public: ~hkStringPtr(); const char* m_stringAndFlag; };
template <class T>
class hkArray {
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    static void destruct(T* p, int n) {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    void clear() {
        destruct(m_data, m_size);
        m_size = 0;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
struct hkMonitorStreamFrameInfo {
    hkStringPtr m_heading;
    uint64_t m_rest[4];
};
class hkMonitorStreamAnalyzer {
public:
    void reset();
    hkArray<hkArray<hkMonitorStreamFrameInfo> > m_frameInfos;   // 00
    hkArray<char> m_data;                                       // 10
    uint64_t m_nodeIdForFrameOverview;                          // 20
};

// src: PC_PDB_2019 0x141a9f140
void hkMonitorStreamAnalyzer::reset() {
    m_data.m_size = 0;
    for (int i = 0; i < m_frameInfos.getSize(); i++)
        m_frameInfos[i].clear();
}
}   // namespace f4m_141a9f140

// @f4 0x141aa0570
// hkMonitorStreamAnalyzer::mergeTreesForCombinedThreadSummary   hkmonitorstreamanalyzer.cpp:636
namespace f4m_141aa0580 {
class hkMonitorStreamAnalyzer {
public:
    struct Node;
    static void mergeTreesForCombinedThreadSummary(Node* mainTree, Node* subTree,
                                                   int destTimerId, int sourceTimerId,
                                                   float smoothingFactor);
};

struct hkMonitorStreamAnalyzer::Node {
    float m_value[12];
    unsigned int m_count[12];
    struct {
        Node** data;
        int size;
        int capacityAndFlags;
    } m_children;
};

// reduceMainTree (0x141aa3720)
static void reduceMainTree_f(hkMonitorStreamAnalyzer::Node* node, int timerId, float smoothingFactor) {
    node->m_count[timerId] = 0;
    node->m_value[timerId] *= smoothingFactor;
    for (int i = 0; i < node->m_children.size; ++i) {
        reduceMainTree_f(node->m_children.data[i], timerId, smoothingFactor);
    }
}

void mergeSubTree(hkMonitorStreamAnalyzer::Node* mainTree, hkMonitorStreamAnalyzer::Node* subTree,
                   int destTimerId, int sourceTimerId, float smoothingFactor);

// src: PC_PDB_2019 0x141aa0580
void hkMonitorStreamAnalyzer::mergeTreesForCombinedThreadSummary(
    Node* mainTree, Node* subTree, int destTimerId, int sourceTimerId, float smoothingFactor) {
    reduceMainTree_f(mainTree, destTimerId, smoothingFactor);
    mergeSubTree(mainTree, subTree, destTimerId, sourceTimerId, smoothingFactor);
}
}   // namespace f4m_141aa0580

// @f4 0x141aa09e0
// hkMonitorStreamAnalyzer::Node::setTimers   hkmonitorstreamanalyzer.cpp:485
namespace f4m_141aa09f0 {
class hkStringPtr { public: const char* m_stringAndFlag; };
struct hkMonitorStreamFrameInfo {
    enum AbsoluteTimeCounter { ABSOLUTE_TIME_TIMER_0 = 0, ABSOLUTE_TIME_TIMER_1 = 1, ABSOLUTE_TIME_NOT_TIMED = 0xffffffff };
    hkStringPtr m_heading;            // 00
    int m_indexOfTimer0;              // 08
    int m_indexOfTimer1;              // 0c
    unsigned m_absoluteTimeCounter;   // 10
    float m_timerFactor0;             // 14
    float m_timerFactor1;             // 18
};
class hkMonitorStream {
public:
    struct TimerCommand { const char* m_commandAndMonitor; unsigned m_time0; unsigned m_time1; };
};
class hkMonitorStreamAnalyzer {
public:
    struct Node {
        enum { NUM_VALUES = 12 };
        void setTimers(const hkMonitorStreamFrameInfo& frameInfo, const hkMonitorStream::TimerCommand& start, const hkMonitorStream::TimerCommand& end);
        float m_value[NUM_VALUES];     // 00
        int m_count[NUM_VALUES];       // 30
        uint64_t m_unk60, m_unk68;
        double m_absoluteStartTime;    // 70
    };
};

// src: PC_PDB_2019 0x141aa09f0
void hkMonitorStreamAnalyzer::Node::setTimers(const hkMonitorStreamFrameInfo& frameInfo, const hkMonitorStream::TimerCommand& start, const hkMonitorStream::TimerCommand& end) {
    int index0 = frameInfo.m_indexOfTimer0;
    if (index0 >= 0 && index0 < NUM_VALUES) {
        unsigned ticks = end.m_time0 - start.m_time0;
        m_value[index0] += float(ticks) * frameInfo.m_timerFactor0;
        m_count[index0]++;
    }
    int index1 = frameInfo.m_indexOfTimer1;
    if (index1 >= 0 && index1 < NUM_VALUES) {
        unsigned ticks = end.m_time1 - start.m_time1;
        m_value[index1] += float(ticks) * frameInfo.m_timerFactor1;
        m_count[index1]++;
    }
    if (frameInfo.m_absoluteTimeCounter == hkMonitorStreamFrameInfo::ABSOLUTE_TIME_TIMER_0)
        m_absoluteStartTime = frameInfo.m_timerFactor0 * double(start.m_time0);
    else if (frameInfo.m_absoluteTimeCounter == hkMonitorStreamFrameInfo::ABSOLUTE_TIME_TIMER_1)
        m_absoluteStartTime = frameInfo.m_timerFactor1 * double(start.m_time1);
}
}   // namespace f4m_141aa09f0

// @f4 0x141aa0a90
// hkMonitorStreamAnalyzer::Node::setTimers   hkmonitorstreamanalyzer.cpp:518
namespace f4m_141aa0aa0 {
typedef uint32_t hkUint32;
typedef uint16_t hkUint16;

class hkStringPtr
{
public:
    const char* m_stringAndFlag;
};

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    STORAGE m_storage;
};

template<typename BITS, typename STORAGE>
class hkFlags
{
public:
    STORAGE m_storage;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkMonitorStreamFrameInfo
{
    enum AbsoluteTimeCounter {};

    hkStringPtr m_heading;
    int m_indexOfTimer0;
    int m_indexOfTimer1;
    hkEnum<AbsoluteTimeCounter, hkUint32> m_absoluteTimeCounter;
    float m_timerFactor0;
    float m_timerFactor1;
    int m_threadId;
    int m_frameStreamStart;
    int m_frameStreamEnd;
};

namespace hkMonitorStream
{
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    struct MultiTimerCommand
    {
        TimerCommand m_timerCommand;
        hkUint32 m_callCount;
    };
}

class hkMonitorStreamAnalyzer
{
public:
    enum { NUM_VALUES = 12 };

    struct Node
    {
        enum NodeType {};
        enum NodeFlags {};

        void setTimers(const hkMonitorStreamFrameInfo& frameInfo, const hkMonitorStream::MultiTimerCommand& multiTimer);

        float m_value[NUM_VALUES];
        hkUint32 m_count[NUM_VALUES];
        hkArray<Node*, hkContainerHeapAllocator> m_children;
        double m_absoluteStartTime;
        Node* m_parent;
        const char* m_name;
        hkUint32 m_userFlags;
        hkUint32 m_totalCallCountForChildren;
        hkEnum<NodeType, hkUint16> m_type;
        hkFlags<NodeFlags, hkUint16> m_flags;
    };
};

// Adds the command's two timer readings (scaled to the frame's units) and its call count to this node's slots.
// src: PC_PDB_2019 0x141aa0aa0
void hkMonitorStreamAnalyzer::Node::setTimers(const hkMonitorStreamFrameInfo& frameInfo, const hkMonitorStream::MultiTimerCommand& multiTimer)
{
    const int id0 = frameInfo.m_indexOfTimer0;
    if (id0 >= 0 && id0 < NUM_VALUES)
    {
        m_value[id0] += float(multiTimer.m_timerCommand.m_time0) * frameInfo.m_timerFactor0;
        m_count[id0] += multiTimer.m_callCount;
    }
    const int id1 = frameInfo.m_indexOfTimer1;
    if (id1 >= 0 && id1 < NUM_VALUES)
    {
        m_value[id1] += float(multiTimer.m_timerCommand.m_time1) * frameInfo.m_timerFactor1;
        m_count[id1] += multiTimer.m_callCount;
    }
}
}   // namespace f4m_141aa0aa0

// @f4 0x141aa0d30
// hkMonitorStreamAnalyzer::findMaxTimerNameIndent   hkmonitorstreamanalyzer.cpp:754
namespace f4m_141aa0d40 {
namespace hkString
{
	// src: PC_PDB_2019 0x1416549e0
	int strLen(const char* str);
}

template <class T>
class hkArray
{
public:
	int getSize() const
	{
		return size;
	}

	T& operator[](int i)
	{
		return data[i];
	}

	T* data;
	int size;
	int capacityAndFlags;
};

class hkMonitorStreamAnalyzer
{
public:
	struct Node
	{
		uint64_t unk00;
		uint64_t unk08;
		uint64_t unk10;
		uint64_t unk18;
		uint64_t unk20;
		uint64_t unk28;
		uint64_t unk30;
		uint64_t unk38;
		uint64_t unk40;
		uint64_t unk48;
		uint64_t unk50;
		uint64_t unk58;
		hkArray<Node*> children; // 60
		uint64_t unk70;
		uint64_t unk78;
		const char* name;      // 80
		uint32_t userFlags;    // 88
	};

	static int findMaxTimerNameIndent(Node* node, int recursionDepth, int spacing, bool displayPartialTree);
};

// src: PC_PDB_2019 0x141aa0d40
int hkMonitorStreamAnalyzer::findMaxTimerNameIndent(Node* node, int recursionDepth, int spacing, bool displayPartialTree)
{
	int ret = hkString::strLen(node->name) + recursionDepth * spacing + 8;
	if (!displayPartialTree || (node->userFlags & 1))
	{
		for (int i = 0; i < node->children.getSize(); i++)
		{
			int indent = findMaxTimerNameIndent(node->children[i], recursionDepth + 1, spacing, displayPartialTree);
			if (indent > ret)
			{
				ret = indent;
			}
		}
	}
	return ret;
}
}   // namespace f4m_141aa0d40

// @f4 0x141aa0de0
// hkMonitorStreamAnalyzer::traverseCompleteTreeToFindTotalCallCounts   hkmonitorstreamanalyzer.cpp:1170
namespace f4m_141aa0df0 {
typedef uint32_t hkUint32;
typedef uint16_t hkUint16;

class hkStringPtr
{
public:
    const char* m_stringAndFlag;
};

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    STORAGE m_storage;
};

template<typename BITS, typename STORAGE>
class hkFlags
{
public:
    STORAGE m_storage;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkMonitorStreamFrameInfo
{
    enum AbsoluteTimeCounter {};

    hkStringPtr m_heading;
    int m_indexOfTimer0;
    int m_indexOfTimer1;
    hkEnum<AbsoluteTimeCounter, hkUint32> m_absoluteTimeCounter;
    float m_timerFactor0;
    float m_timerFactor1;
    int m_threadId;
    int m_frameStreamStart;
    int m_frameStreamEnd;
};

namespace hkMonitorStream
{
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    struct MultiTimerCommand
    {
        TimerCommand m_timerCommand;
        hkUint32 m_callCount;
    };
}

class hkMonitorStreamAnalyzer
{
public:
    enum { NUM_VALUES = 12 };

    struct Node;
    static void traverseCompleteTreeToFindTotalCallCounts(Node* node, hkUint32 numFields);

    struct Node
    {
        enum NodeType {};
        enum NodeFlags {};


        float m_value[NUM_VALUES];
        hkUint32 m_count[NUM_VALUES];
        hkArray<Node*, hkContainerHeapAllocator> m_children;
        double m_absoluteStartTime;
        Node* m_parent;
        const char* m_name;
        hkUint32 m_userFlags;
        hkUint32 m_totalCallCountForChildren;
        hkEnum<NodeType, hkUint16> m_type;
        hkFlags<NodeFlags, hkUint16> m_flags;
    };
};

// Sums the call counts of the leaves below each node into m_totalCallCountForChildren.
// src: PC_PDB_2019 0x141aa0df0
void hkMonitorStreamAnalyzer::traverseCompleteTreeToFindTotalCallCounts(Node* node, hkUint32 numFields)
{
    node->m_totalCallCountForChildren = 0;
    if (node->m_children.getSize() == 0)
    {
        for (hkUint32 i = 0; i < numFields; i++)
            node->m_totalCallCountForChildren += node->m_count[i];
    }
    else
    {
        for (int i = 0; i < node->m_children.getSize(); i++)
        {
            traverseCompleteTreeToFindTotalCallCounts(node->m_children[i], numFields);
            node->m_totalCallCountForChildren += node->m_children[i]->m_totalCallCountForChildren;
        }
    }
}
}   // namespace f4m_141aa0df0

// @f4 0x141aa1c90
// hkMonitorStreamAnalyzer::extractStringMap   hkmonitorstreamanalyzer.cpp:347
namespace f4m_141aa1ca0 {
// Havok 2014.1 hkMonitorStream.h
class hkMonitorStream
{
	public:
		typedef hkUint32 TimerValue;

		struct Command
		{
			const char* m_commandAndMonitor;
		};

		struct TimerCommand : public hkMonitorStream::Command
		{
			TimerValue m_time0;
			TimerValue m_time1;
		};

		struct TimerBeginListCommand : public hkMonitorStream::TimerCommand
		{
			const char* m_nameOfFirstSplit;
		};

		struct TimerBeginObjectNameCommand : public hkMonitorStream::TimerCommand
		{
			const char* m_objectName;
		};

		struct MemoryCommand : public hkMonitorStream::Command
		{
			void* m_ptr;
			int m_sizeAndFlags;
		};
};

// Havok 2014.1 hkMonitorStreamAnalyzer.h
class hkMonitorStreamAnalyzer
{
	public:
		static void __cdecl extractStringMap( const char* frameStart, const char* frameEnd, hkPointerMap<const void*, const char*>& map );
};

// src: PC_PDB_2019 0x141aa1ca0
void hkMonitorStreamAnalyzer::extractStringMap( const char* frameStart, const char* frameEnd, hkPointerMap<const void*, const char*>& map )
{
	const char* current = frameStart;
	while ( current < frameEnd )
	{
		const hkMonitorStream::Command* command = reinterpret_cast<const hkMonitorStream::Command*>( current );
		if ( hkUlong( command->m_commandAndMonitor ) <= 0xff )
		{
			current += sizeof(hkUint32);
			continue;
		}

		map.insert( command->m_commandAndMonitor, command->m_commandAndMonitor );

		switch ( command->m_commandAndMonitor[0] )
		{
			case 'T':
			case 'E':
			case 'S':
			case 'M':
			case 'R':
			case 'l':
			{
				current += sizeof(hkMonitorStream::TimerCommand);
				break;
			}
			case 'L':
			case 'O':
			{
				const hkMonitorStream::TimerBeginListCommand* com = reinterpret_cast<const hkMonitorStream::TimerBeginListCommand*>( current );
				map.insert( com->m_nameOfFirstSplit, com->m_nameOfFirstSplit );
				current += sizeof(hkMonitorStream::TimerBeginListCommand);
				break;
			}
			case 'W':
			{
				current += sizeof(hkMonitorStream::MemoryCommand);
				break;
			}
			case 'N':
			case 'P':
			case 'p':
			case 'Y':
			{
				current += sizeof(hkMonitorStream::Command);
				break;
			}
			default:
			{
				return;
			}
		}
	}
}
}   // namespace f4m_141aa1ca0

// @f4 0x141aa25f0
// hkMonitorStreamAnalyzer::writeStatisticsDetailsToTga   hkmonitorstreamanalyzer.cpp:3013
namespace f4m_141aa2600 {
// Source: disassembly of 0x141aa2600 and 0x141aa2110 + Havok 2014.1 SDK header hkMonitorStreamAnalyzer.h (class layouts)
// and hkPlanarPrelude.h (hkArray, hkPointerMap, hkAllocate, hkMemoryRouter).

struct hkMonitorStreamFrameInfo;
struct hkMonitorStreamColorTable;

// hkString::memSet (hkString.h); the shared map has no name for its address.
void hkString_memSet(void* dst, const int c, int nBytes);

// File-local helper of the analyzer's object file: writes the picture as an uncompressed 32-bit TGA.
bool saveToTGA(int* textureData, hkOstream& s, int width, int height);

// Havok 2014.1 hkMonitorStreamAnalyzer.h
class hkMonitorStreamAnalyzer
{
	public:
		struct ThreadDrawInput
		{
			hkInt32 m_frameStart;
			hkInt32 m_numFrames;
			hkInt32 m_heightPerThread;
			hkInt32 m_gapBetweenThreads;
			hkInt32 m_gapBetweenFrames;
			hkInt32 m_outputPixelWidth;
			hkReal m_limitFrameTime;
			hkReal m_limitStartTime;
			hkBool m_warnAboutMissingTimers;
			struct hkMonitorStreamColorTable* m_colorTable;
		};

		// HK_MAX_NUM_THREADS in this build: m_children sits at +0x60 in the disassembly.
		enum { NUM_VALUES = 12 };

		struct Node
		{
			hkReal						m_value[NUM_VALUES];
			hkUint32					m_count[NUM_VALUES];
			hkArray<struct Node*>		m_children;
		};

		struct SampleInfo
		{
			hkReal m_maxSampleTime;
		};

		static void __cdecl getTimerLimits( const hkArrayBase<Node*>& nodeList, const ThreadDrawInput& input, hkArray< hkArray< hkMonitorStreamFrameInfo > >& frameInfos, hkReal& maxFrameTime, hkArray<hkReal>& startTimes);
		static void __cdecl writeStatisticsDetailsToTexture( const hkArrayBase<Node*>& nodes, const ThreadDrawInput& input, hkArray< hkArray< hkMonitorStreamFrameInfo > >& frameInfos, int*& textureData, int& height, SampleInfo* sampleInfo = 0 );
		static void __cdecl writeStatisticsDetailsToTga( const hkArrayBase<Node*>& nodes, const ThreadDrawInput& input, hkArray< hkArray< hkMonitorStreamFrameInfo > >& frameInfos, hkOstream& outStream, SampleInfo* sampleInfo = 0 );
};

// File-local helpers of the analyzer's object file; the shared map has no names for them.
// Draws the frame number at the left edge of a frame row.
extern "C" void drawNumber(int frameIndex, int y, int pixelWidth, int* pixels);  // src: reasoned (signature from the call site)
// Draws one thread's timers for one frame.  // src: reasoned (signature from the call site; map key/value types not known)
extern "C" void drawStatistics(const hkMonitorStreamFrameInfo* frameInfo, int frameIndex, const hkArray<hkMonitorStreamAnalyzer::Node*>& frames,
	int* pixels, int heightPerThread, hkMonitorStreamColorTable* colorTable, int pixelWidth, int drawWidth,
	hkReal maxFrameTime, hkReal startTime, hkPointerMap<const char*, int>& unknownTimers);

// Builds the timer picture: one row per thread per frame, a frame number column when there is more than one
// frame, red millisecond lines and green 60 Hz lines.
// @f4-second-body 0x141aa2110
void __cdecl hkMonitorStreamAnalyzer::writeStatisticsDetailsToTexture( const hkArrayBase<Node*>& nodes, const ThreadDrawInput& input, hkArray< hkArray< hkMonitorStreamFrameInfo > >& frameInfos, int*& textureData, int& height, SampleInfo* sampleInfo )
{
	const int numThreads = nodes.getSize();
	if ( numThreads < 1 )
	{
		return;
	}

	hkArray<hkReal> startTimes;
	// Q14: the limit is read in its own scope and copied out; this gives the game's stack slots and keeps the copy in a register.
	hkReal frameTime;
	{
		hkReal maxFrameTime = -1.0f;
		getTimerLimits( nodes, input, frameInfos, maxFrameTime, startTimes );
		frameTime = maxFrameTime;
	}

	int numFrames = input.m_numFrames;
	if ( numFrames > frameInfos[0].getSize() - input.m_frameStart )
	{
		numFrames = frameInfos[0].getSize() - input.m_frameStart;
	}
	const int endFrame = input.m_frameStart + numFrames;
	const int threadHeight = input.m_heightPerThread + input.m_gapBetweenThreads;
	const int totalHeight = ( threadHeight * numThreads + input.m_gapBetweenFrames ) * numFrames;
	int y = totalHeight;
	const int labelWidth = ( numFrames > 1 ) ? 32 : 0;
	const int drawWidth = input.m_outputPixelWidth - labelWidth;

	const int numPixels = ( input.m_outputPixelWidth + 1 ) * totalHeight;
	textureData = hkAllocate<int>( numPixels, HK_MEMORY_CLASS_MONITOR );
	height = totalHeight;
	hkString_memSet( textureData, 0, numPixels * sizeof(int) );

	if ( sampleInfo )
	{
		sampleInfo->m_maxSampleTime = frameTime;
	}

	hkPointerMap<const char*, int> unknownTimers;

	for ( int f = input.m_frameStart; f < endFrame; f++ )
	{
		y -= input.m_gapBetweenFrames;
		if ( numFrames > 1 )
		{
			drawNumber( f, y, input.m_outputPixelWidth, textureData + ( y - threadHeight ) * input.m_outputPixelWidth );
		}

		for ( int t = 0; t < numThreads; t++ )
		{
			y -= threadHeight;
			int* pixels = textureData + ( input.m_outputPixelWidth * y + labelWidth );
			drawStatistics( frameInfos[t].begin(), f, nodes[t]->m_children, pixels, input.m_heightPerThread, input.m_colorTable,
				input.m_outputPixelWidth, drawWidth, frameTime, startTimes[f - input.m_frameStart], unknownTimers );
		}
	}

	const int startTimeMs = (int)input.m_limitStartTime;
	const hkReal invFrameTime = 1.0f / frameTime;
	const hkReal pixelsPerMs = hkReal( drawWidth * 1000 ) * invFrameTime;
	const int offset = (int)( hkReal( startTimeMs % 1000 ) * 0.001f * pixelsPerMs );

	if ( pixelsPerMs > 5.0f )
	{
		int ms = 0;
		for ( int x = labelWidth - offset; x < input.m_outputPixelWidth; x = (int)( ms * pixelsPerMs ) - offset + labelWidth )
		{
			if ( x >= 0 )
			{
				for ( int py = 0; py < totalHeight; py++ )
				{
					textureData[ py * input.m_outputPixelWidth + x ] = 0xff0000ff;
				}
			}
			ms++;
		}
	}

	const int pixelsPer60Hz = (int)( hkReal( drawWidth * 16666 ) * invFrameTime );
	if ( pixelsPer60Hz > 0 )
	{
		for ( int x = labelWidth - offset; x < input.m_outputPixelWidth; x += pixelsPer60Hz )
		{
			if ( x >= 0 )
			{
				for ( int py = 0; py < totalHeight; py++ )
				{
					textureData[ py * input.m_outputPixelWidth + x ] = 0xff00ff00;
					textureData[ py * input.m_outputPixelWidth + x + 1 ] = 0xff00ff00;
				}
			}
		}
	}

	if ( input.m_warnAboutMissingTimers )
	{
		for ( hkPointerMap<const char*, int>::Iterator it = unknownTimers.getIterator(); unknownTimers.isValid( it ); it = unknownTimers.getNext( it ) )
		{
		}
	}
}

// src: PC_PDB_2019 0x141aa2600
void __cdecl hkMonitorStreamAnalyzer::writeStatisticsDetailsToTga( const hkArrayBase<Node*>& nodes, const ThreadDrawInput& input, hkArray< hkArray< hkMonitorStreamFrameInfo > >& frameInfos, hkOstream& outStream, SampleInfo* sampleInfo )
{
	int* textureData = 0;
	int height = 0;
	writeStatisticsDetailsToTexture( nodes, input, frameInfos, textureData, height, sampleInfo );
	if ( textureData )
	{
		saveToTGA( textureData, outStream, input.m_outputPixelWidth, height );
		hkMemoryRouter::easyFree( hkMemoryRouter::getInstance().heap(), textureData );
	}
}
}   // namespace f4m_141aa2600

// @f4 0x141aa3650
// findChildWithHint   hkmonitorstreamanalyzer.cpp:570
namespace f4m_141aa3660 {
struct Node_141aa3660 {
    uint8_t unk00[0x80];
    void* key;                
};

struct Container_141aa3660 {
    uint8_t unk00[0x60];
    Node_141aa3660** items;   
    int32_t count;            
};

int hkString_strCmp(void* key, void* context);

bool findChildWithHint_f(Container_141aa3660* container, void* context, int32_t* index)
{
    int32_t start = *index;
    if (container->count > start)
    {
        if (hkString_strCmp(container->items[start]->key, context) == 0)
            return true;
    }

    int32_t i = 0;
    if (container->count > 0)
    {
        do
        {
            if (hkString_strCmp(container->items[i]->key, context) == 0)
            {
                *index = i;
                return true;
            }
            ++i;
        } while (i < container->count);
    }
    return false;
}
}   // namespace f4m_141aa3660

// @f4 0x141aa3710
// reduceMainTree   hkmonitorstreamanalyzer.cpp:588
namespace f4m_141aa3720 {
class FUN_141aa3720_Listener
{
public:
    void unknown000(uint32_t index, float value);
};

class FUN_141aa3720_Object
{
public:
    void reduceMainTree_f(int32_t index, float value);

    float values[12];
    uint32_t states[12];
    FUN_141aa3720_Listener** listeners;
    int32_t listenerCount;
};

void FUN_141aa3720_Object::reduceMainTree_f(int32_t index, float value)
{
    int64_t slot = index;
    int32_t pos = 0;
    float scaled = value;
    states[slot] = pos;
    scaled *= values[slot];
    values[slot] = scaled;
    for (; pos < listenerCount; ++pos)
        listeners[pos]->unknown000(index, value);
}
}   // namespace f4m_141aa3720

// @f4 0x141aa3dc0
// hkFindChildByName   hkmonitorstreamanalyzer.cpp:1786
namespace f4m_141aa3dd0 {
// src: PC_PDB_2019 0x141aa3dd0
namespace hkString { int strCmp(const char* string1, const char* string2); }

class hkBool
{
public:
    hkBool(bool b) : m_bool(b) {}
    operator bool() const { return m_bool != 0; }
    char m_bool;
};

class hkxNode
{
public:
    char pad[0x60];
    hkxNode** m_childrenData;  // +0x60 (hkArray<hkRefPtr<hkxNode> >)
    int m_childrenSize;        // +0x68
    int m_childrenCapacity;
    char pad70[0x10];
    const char* m_name;        // +0x80
};

hkxNode* hkFindChildByName_f(hkxNode* node, const char* name, hkBool returnFirstIfNotFound)
{
    for (int i = 0; i < node->m_childrenSize; ++i)
    {
        hkxNode* child = node->m_childrenData[i];
        if (hkString::strCmp(name, child->m_name) == 0)
            return node->m_childrenData[i];
    }
    if (returnFirstIfNotFound && node->m_childrenSize > 0)
        return node->m_childrenData[0];
    return 0;
}
}   // namespace f4m_141aa3dd0

// @f4 0x141aa3e60
// hkFindNextChildByName   hkmonitorstreamanalyzer.cpp:1804
namespace f4m_141aa3e70 {
namespace hkString { int strCmp(const char*, const char*); }
struct NamedObject { char objectState[0x80]; const char* name; };
template<class T> struct hkArray { T* data; int size; unsigned capacity; int getSize() const { return size; } const T& operator[](int i) const { return data[i]; } };
struct ObjectCollection { char collectionState[0x60]; hkArray<NamedObject*> objects; NamedObject* hkFindNextChildByName_f(const char*, NamedObject*) const; };
NamedObject* ObjectCollection::hkFindNextChildByName_f(const char* name, NamedObject* previous) const {
    const int initialCount = objects.getSize();
    int index = 0;
    for (; index < initialCount; ++index) {
        if (objects[index] == previous) break;
    }
    for (++index; index < objects.getSize(); ++index) {
        if (hkString::strCmp(name, objects[index]->name) == 0)
            return objects[index];
    }
    return 0;
}
}   // namespace f4m_141aa3e70

// @f4 0x141aa4450
// printSingleNodeValues   hkmonitorstreamanalyzer.cpp:1364
namespace f4m_141aa4460 {
// src: PC_PDB_2019 0x141aa4460
// Havok/Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.cpp

struct hkOstream {
    void printf(const char* fmt, ...);
};

namespace hkString {
int snprintf(char* buffer, int count, const char* fmt, ...);
}

struct hkMonitorNode {
    float m_samples[12];
    unsigned int m_counts[12];
    char m_reserved[0x20];
    const char* m_name;
};

extern "C" {
extern const char DAT_142e05684[];
extern const char DAT_142e05688[];
extern const char DAT_142e05698[];
extern const char DAT_142e056a0[];
extern const char DAT_142e056a8[];
extern const char DAT_142c55330[];
}

void printSingleNodeValues(hkOstream* outstream, float maxMem, const hkMonitorNode* node)
{
    char buffer[248];
    unsigned int maxCount = 0;
    for (int k = 12; k != 0; --k) {
        unsigned int count = node->m_counts[12 - k];
        if (count != 0 && count > maxCount) {
            maxCount = count;
        }
    }

    if (maxMem > 0.0f) {
        hkString::snprintf(buffer, 200, DAT_142e05688, node->m_name, maxCount,
                           node->m_samples[1] * 100.0f / maxMem);
    } else {
        hkString::snprintf(buffer, 200, DAT_142e05698, node->m_name, maxCount);
    }
    outstream->printf(DAT_142e056a0, buffer, DAT_142e05684);

    for (int i = 0; i < 12; ++i) {
        if (node->m_counts[i] != 0) {
            outstream->printf(DAT_142e056a8, node->m_samples[i]);
        }
    }
    outstream->printf(DAT_142c55330);
}
}   // namespace f4m_141aa4460

// @f4 0x141aa4870
// getNodeAtSample   hkmonitorstreamanalyzer.cpp:2102
namespace f4m_141aa4880 {
struct hkMonitorStreamAnalyzer
{
    struct Node
    {
        float m_value[12];                  // 0x00
        unsigned int m_count[12];           // 0x30
        char m_children[0x10];              // 0x60
        double m_absoluteStartTime;         // 0x70
    };
};

hkMonitorStreamAnalyzer::Node* findChildNode(hkMonitorStreamAnalyzer::Node* node, double sampleTime, int absoluteTimeIndex);

// src: PC_PDB_2019 0x141aa4880
hkMonitorStreamAnalyzer::Node* getNodeAtSample(hkMonitorStreamAnalyzer::Node* currentNode, hkMonitorStreamAnalyzer::Node* lastHit, double sampleTime, int absoluteTimeIndex)
{
    if (lastHit)
    {
        if ((double)lastHit->m_value[absoluteTimeIndex] + lastHit->m_absoluteStartTime >= sampleTime)
            currentNode = lastHit;
    }
    while (currentNode)
    {
        hkMonitorStreamAnalyzer::Node* child = findChildNode(currentNode, sampleTime, absoluteTimeIndex);
        if (!child)
            break;
        currentNode = child;
    }
    return currentNode;
}
}   // namespace f4m_141aa4880

// @f4 0x141aa48f0
// outputStatsForFrame   hkmonitorstreamanalyzer.cpp:2134
namespace f4m_141aa4900 {
struct MonitorNode;

struct NodeArray {
  MonitorNode** m_data;
  int m_size;
  int m_capacityAndFlags;

  int getSize() const { return m_size; }
  MonitorNode*& operator[](int i) { return m_data[i]; }
  MonitorNode*& back() { return m_data[m_size - 1]; }
  void pushBack(MonitorNode* node);
};

struct MonitorNode {
  float m_value[24];
  NodeArray m_children;
  double m_absoluteStartTime;
  uint8_t m_pad78[0x18];
  uint16_t m_type;
};

extern double DAT_142c5ac18;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern void hkArrayUtil_reserveMore(void*, void*, int);
extern MonitorNode* getNodeAtSample_f(MonitorNode*, MonitorNode*, double, int);

inline void NodeArray::pushBack(MonitorNode* node) {
  if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
    hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(MonitorNode*));
  }
  m_data[m_size++] = node;
}

void outputStatsForFrame_f(MonitorNode* rootNode, float frameStartTime, float sampleInterval, int numSamples, NodeArray& outputNodes, int valueIndex) {
  MonitorNode* firstNode = rootNode->m_children[0];
  int i = 0;
  while (firstNode && firstNode->m_type == 2) {
    i++;
    if (i >= rootNode->m_children.getSize()) {
      firstNode = 0;
      break;
    }
    firstNode = rootNode->m_children[i];
  }

  MonitorNode* lastNode = rootNode->m_children.back();
  int j = rootNode->m_children.getSize() - 1;
  while (lastNode && lastNode->m_type == 2) {
    j--;
    if (j < 0) {
      return;
    }
    lastNode = rootNode->m_children[j];
  }

  if (!lastNode || !firstNode) {
    return;
  }

  double startTime = firstNode->m_absoluteStartTime - (double)frameStartTime;
  double currentTime = 0.0;
  while (numSamples != 0 && currentTime < startTime) {
    currentTime += (double)sampleInterval;
    outputNodes.pushBack(0);
    numSamples--;
  }

  double endTime = ((double)lastNode->m_value[valueIndex] + lastNode->m_absoluteStartTime) - (double)frameStartTime;
  rootNode->m_absoluteStartTime = firstNode->m_absoluteStartTime;
  rootNode->m_value[valueIndex] = (float)(((double)frameStartTime + endTime - rootNode->m_absoluteStartTime) + DAT_142c5ac18);

  MonitorNode* lastFound = 0;
  while (numSamples != 0 && currentTime < endTime) {
    lastFound = getNodeAtSample_f(rootNode, lastFound, (double)frameStartTime + currentTime, valueIndex);
    if (lastFound) {
      outputNodes.pushBack(lastFound);
    }
    currentTime += (double)sampleInterval;
    numSamples--;
  }
}
}   // namespace f4m_141aa4900

// @f4 0x141aa4b20
// saveToTGA   hkmonitorstreamanalyzer.cpp:2360
namespace f4m_141aa4b30 {
extern "C" void hkString_memSet(void* buffer, uint32_t value, uint32_t size);
extern "C" void hkOstream_write(void* destination, void* source, uint32_t count);

bool saveToTGA_f(void* output, void* state, uint32_t width, uint32_t height)
{
    char header[0x12];
    hkString_memSet(header, 0, 0x12);
    header[2] = 2;
    *(uint16_t*)(header + 0xe) = (uint16_t)height;
    *(uint16_t*)(header + 0xc) = (uint16_t)width;
    header[0x10] = 0x20;
    hkOstream_write(state, header, 0x12);
    uint32_t count = width * height;
    count <<= 2;
    hkOstream_write(state, output, count);
    return true;
}
}   // namespace f4m_141aa4b30

// @f4 0x141aa4bb0
// drawDigit   hkmonitorstreamanalyzer.cpp:2504
namespace f4m_141aa4bc0 {
struct Glyph { uint32_t rows[7]; };
extern const Glyph* numbers_f[];

void drawDigit_f(int glyphIndex, int height, int stride, uint32_t* pixels) {
    const Glyph* glyph = numbers_f[glyphIndex];
    for (int column = 0; column < 8; ++column) {
        for (int row = 0; row < 7; ++row) {
            if ((glyph->rows[6 - row] << (4 * column)) & 0xf0000000u)
                pixels[column + ptrdiff_t(row) * stride] = 0xff000000u;
        }
    }
}
}   // namespace f4m_141aa4bc0

// @f4 0x141aa4d50
// getNodeSampledAtTick   hkmonitorstreamanalyzer.cpp:2535
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141aa4d60 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_3

// src: PC_PDB_2019 0x141aa4d60

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct Node_141aa4d60
{
    char m_pad[0x68];
    int m_sampleCount;
};

struct FrameInfo_141aa4d60
{
    char m_pad[8];
    int m_field08;
    int m_field0c;
    int m_field10;
};

struct NodeArray_141aa4d60
{
    Node_141aa4d60** m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct PtrArray_141aa4d60
{
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    PtrArray_141aa4d60() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000u) {}

};

static void clearAndDeallocate(hkMemoryAllocator& alloc, PtrArray_141aa4d60& arr)
{
    int cap = arr.m_capacityAndFlags;
    arr.m_size = 0;
    if (cap >= 0)
        alloc.bufFree(arr.m_data, (cap & 0x3fffffff) * 8);
}

extern "C" void outputStatsForFrame_f(Node_141aa4d60* node, float absoluteFrameStartTimes, float ratio,
                              int count, void* outNodes, int mode);

void* getNodeSampledAtTick(FrameInfo_141aa4d60* info, int frameIndex, int tick,
                           NodeArray_141aa4d60* nodes, int maxX, float frameTime,
                           float absoluteFrameStartTimes)
{
    PtrArray_141aa4d60 timerNodesAtTicks;
    float ratio = frameTime / (float)maxX;

    if (maxX > 0)
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, &timerNodesAtTicks, maxX, 8);

    void* found = 0;
    if (nodes->m_data[frameIndex]->m_sampleCount > 0)
    {
        timerNodesAtTicks.m_size = 0;
        int mode = (info->m_field10 == 0) ? info->m_field08 : info->m_field0c;
        outputStatsForFrame_f(nodes->m_data[frameIndex], absoluteFrameStartTimes, ratio, maxX,
                      &timerNodesAtTicks, mode);
        if (tick < timerNodesAtTicks.m_size)
            found = timerNodesAtTicks.m_data[tick];
    }

    clearAndDeallocate(hkContainerHeapAllocator_s_alloc, timerNodesAtTicks);
    return found;
}
}   // namespace f4m_141aa4d60
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141aa5230
// _rebase   hkmonitorstreamanalyzer.cpp:2736
namespace f4m_141aa5240 {
struct MonitorStreamNode140aa5240 {
    char pad00[0x60];
    void* rebaseTarget;
    char pad68[8];
    double time;
    char pad78[0x18];
    uint16_t kind;
};

struct MonitorStreamNodeList140aa5240 {
    MonitorStreamNode140aa5240** nodes;
    int32_t count;
};

struct MonitorRebaseTarget140aa5240 {
    char pad00[0x60];
};

void rebase(MonitorRebaseTarget140aa5240* obj, double hdt, double dt);

// src: PC_PDB_2019 0x141aa5240
void _rebase(MonitorStreamNodeList140aa5240* rootNodes, double hdt, double dt)
{
    int32_t index = 0;
    if (rootNodes->count > 0) {
        int64_t byteOffset = 0;
        do {
            MonitorStreamNode140aa5240* node = *((MonitorStreamNode140aa5240**)((uint8_t*)*((void**)rootNodes) + byteOffset));
            if (node->kind != 2) {
                double value = node->time;
                if (!(value >= hdt))
                    node->time = value + dt;
            }
            MonitorRebaseTarget140aa5240* target = (MonitorRebaseTarget140aa5240*)*((MonitorStreamNode140aa5240**)((uint8_t*)*((void**)rootNodes) + byteOffset));
            rebase((MonitorRebaseTarget140aa5240*)((uint8_t*)target + 0x60), hdt, dt);
            ++index;
            byteOffset += 8;
        } while (index < rootNodes->count);
    }
}
}   // namespace f4m_141aa5240

// @f4 0x141aa52d0
// _needsRebase   hkmonitorstreamanalyzer.cpp:2749
namespace f4m_141aa52e0 {
inline int64_t item_at(int64_t *arr, int i) { return ((int64_t *)*arr)[i]; }

bool needsRebase(int64_t *a1,double a2,double *a3)
{
    double v1;
    char v2;
    int v4;
    double v5;

    v4 = 0;
    if (0 < (int)a1[1]) {
        do {
            if (*(short *)(item_at(a1,v4) + 0x90) != 2) {
                v1 = *(double *)(item_at(a1,v4) + 0x70);
                if (!(v1 >= a2) && (a2 < *a3 - v1)) {
                    return true;
                }
                v5 = *a3;
                if (!(v1 < *a3)) {
                    v5 = v1;
                }
                *a3 = v5;
            }
            v2 = needsRebase((int64_t *)(item_at(a1,v4) + 0x60),a2,a3);
            if (v2 != '\0') {
                return true;
            }
            v4 = v4 + 1;
        } while (v4 < (int)a1[1]);
    }
    return false;
}
}   // namespace f4m_141aa52e0

// @f4 0x141aa53c0
// hkMemoryAllocator::_bufAlloc<double>   hkmemoryallocator.h:187
namespace f4m_141aa53d0 {
struct Allocator_141aa53d0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc(Allocator_141aa53d0* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->allocate(&bytes);
    *size = (int)bytes / 8;
    return result;
}
}   // namespace f4m_141aa53d0

// @f4 0x141aa5400
// hkMemoryAllocator::_bufAlloc<hkMonitorStreamAnalyzer::Node *>   hkmemoryallocator.h:187
namespace f4m_141aa5410 {
struct Allocator_141aa5410 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc_2(Allocator_141aa5410* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->allocate(&bytes);
    *size = (int)bytes / 8;
    return result;
}
}   // namespace f4m_141aa5410

// @f4 0x141aa5440
// hkMemoryAllocator::_bufAlloc<`anonymous namespace'::hkMonitorStreamAnalyzer_TimerCollector>   hkmemoryallocator.h:187
namespace f4m_141aa5450 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct TimerCollector
{
    uint8_t unknown000[0xb0];
};

struct hkMemoryAllocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int& size);
};

TimerCollector* hkMemoryAllocator_bufAlloc_3(hkMemoryAllocator* object, int& reqNumInOut)
{
    int n = reqNumInOut * 0xb0;
    void* memory = object->unknown018(n);
    reqNumInOut = n / 0xb0;
    return static_cast<TimerCollector*>(memory);
}
}   // namespace f4m_141aa5450

// @f4 0x141aa5570
// hkArrayUtil::construct<hkMonitorStreamFrameInfo>   hkarrayutil.inl:15
namespace f4m_141aa5580 {
extern void hkMonitorStreamFrameInfo_ctor(uint64_t);

void hkArrayUtil_construct(int64_t argument1,uint32_t argument2)
{
  uint64_t value1;

  if (0 < (int)argument2) {
    value1 = (uint64_t)argument2;
    do {
      if (argument1 != 0) {
        hkMonitorStreamFrameInfo_ctor((uint64_t)(argument1));
      }
      argument1 = argument1 + 0x28;
      value1 = value1 - 1;
    } while (value1 != 0);
  }
  return;
}
}   // namespace f4m_141aa5580

// @f4 0x141aa5790
// hkArrayUtil::destruct<hkMonitorStreamAnalyzer::Node>   hkarrayutil.inl:66
namespace f4m_141aa57a0 {
class hkContainerHeapAllocator;

template <class Element, class Allocator>
class hkArray
{
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMonitorStreamAnalyzer
{
public:
    struct Node
    {
        ~Node();

        float m_value[12];
        unsigned int m_count[12];
        hkArray<Node*, hkContainerHeapAllocator> m_children;
        double m_absoluteStartTime;
        Node* m_parent;
        const char* m_name;
        unsigned int m_userFlags;
        unsigned int m_totalCallCountForChildren;
        unsigned short m_type;
        unsigned short m_flags;
    };
};
namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class Type>
    static void destruct(Type* elements, int count, hkTrait::TraitBool<0>);

    template <class Type>
    static void constructWithCopy(Type* elements, int count, const Type& value, hkTrait::TraitBool<0>);
};


// src: PC_PDB_2019 0x141aa57a0
template <>
void hkArrayUtil::destruct<hkMonitorStreamAnalyzer::Node>(
    hkMonitorStreamAnalyzer::Node* elements, int count, hkTrait::TraitBool<0>)
{
    for (int index = count - 1; index >= 0; --index)
        elements[index].~Node();
}
}   // namespace f4m_141aa57a0

// @f4 0x141aa57e0
// hkArrayUtil::destruct<`anonymous namespace'::hkMonitorStreamAnalyzer_TimerCollector>   hkarrayutil.inl:66
namespace f4m_141aa57f0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkMonitorStreamAnalyzer
{
    class Node
    {
    public:
        ~Node();
        uint8_t unknown000[0xb0];
    };
}

void hkArrayUtil_destruct(hkMonitorStreamAnalyzer::Node* nodes, uint32_t count)
{
    for (int index = (int)(count - 1); index >= 0; --index)
        nodes[index].~Node();
}
}   // namespace f4m_141aa57f0

// @f4 0x141aa5820
// hkArrayUtil::destruct<hkMonitorStreamFrameInfo>   hkarrayutil.inl:66
namespace f4m_141aa5830 {
class hkStringPtr
{
public:
    ~hkStringPtr();

private:
    const char* m_string;
};

struct hkMonitorStreamFrameInfo
{
    hkStringPtr m_heading;
    int m_indexOfTimer0;
    int m_indexOfTimer1;
    unsigned int m_absoluteTimeCounter;
    float m_timerFactor0;
    float m_timerFactor1;
    int m_threadId;
    int m_frameStreamStart;
    int m_frameStreamEnd;
};

namespace hkTrait
{
template <bool Value>
struct TraitBool
{
};
}

class hkArrayUtil
{
public:
    template <class Element>
    static void destruct(Element* elements, int count, hkTrait::TraitBool<false>);
};

// src: PC_PDB_2019 0x141aa5830
template <>
void hkArrayUtil::destruct<hkMonitorStreamFrameInfo>(
    hkMonitorStreamFrameInfo* elements, int count, hkTrait::TraitBool<false>)
{
    for (int index = count - 1; index >= 0; --index)
        elements[index].~hkMonitorStreamFrameInfo();
}
}   // namespace f4m_141aa5830

// @f4 0x141aa5860
// hkArrayUtil::destruct<hkArray<hkMonitorStreamFrameInfo,hkContainerHeapAllocator> >   hkarrayutil.inl:66
namespace f4m_141aa5870 {
// src: PC_PDB_2019 0x141aa5870
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x141aa5870
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

class FrameInfo_141aa5870
{
public:
	hkStringPtr m_str;
	char m_pad[32];

	~FrameInfo_141aa5870() {}
};

class ArrFrame_141aa5870
{
public:
	FrameInfo_141aa5870* m_data;
	int m_size;
	int m_capacityAndFlags;

	~ArrFrame_141aa5870() throw()
	{
		FrameInfo_141aa5870* pData = m_data;
		for (int i = m_size - 1; i >= 0; --i)
			pData[i].~FrameInfo_141aa5870();
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(FrameInfo_141aa5870));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct Elem_141aa5870
{
	ArrFrame_141aa5870 m_items;
};

template void hkArrayUtil::destruct<Elem_141aa5870>(Elem_141aa5870* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_141aa5870

// @f4 0x141aa5940
// hkAllocate<int>   hkmemoryrouter.h:288
namespace f4m_141aa5950 {
// src: PC_PDB_2019 0x141aa5950

// The per-thread allocator index, the router and the allocator it hands out.
extern unsigned long hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
};

class hkMemoryRouter
{
public:
    static void* easyAlloc(hkMemoryAllocator& allocator, int numBytes);
};

struct hkThreadLocalAllocator
{
    unsigned char m_unk000[0x58];      // 0x00
    hkMemoryAllocator* m_allocator;    // 0x58
};



template <typename T>
T* hkAllocate(int numberOfObjects, int alignment)
{
    hkThreadLocalAllocator* tls = (hkThreadLocalAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return (T*)hkMemoryRouter::easyAlloc(*tls->m_allocator, numberOfObjects * (int)sizeof(T));
}

template int* hkAllocate<int>(int numberOfObjects, int alignment);
}   // namespace f4m_141aa5950

// @f4 0x141aa5970
// hkAllocateStack<hkMonitorStreamAnalyzer::Node *>   hkmemoryrouter.h:372
namespace f4m_141aa5980 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141aa5980)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc_141aa5980 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc_141aa5980* self, int size);

void* hkAllocateStack_f(int n, const char*) {
    StackAlloc_141aa5980* s = reinterpret_cast<StackAlloc_141aa5980*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace f4m_141aa5980

// @f4 0x141aa59c0
// hkDeallocate<int>   hkmemoryrouter.h:296
namespace f4m_141aa59d0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMemoryRouter_easyFree(uint64_t, uint64_t);

void hkDeallocate_f(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  hkMemoryRouter_easyFree((uint64_t)(*(uint64_t *)(value1 + 0x58)), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141aa59d0

// @f4 0x141aa59f0
// hkDeallocateStack<hkMonitorStreamAnalyzer::Node *>   hkmemoryrouter.h:385
namespace f4m_141aa5a00 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x141aa5a00)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc_141aa5a00 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc_141aa5a00* self, void* ptr, int size);

void hkDeallocateStack_f(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc_141aa5a00* s = reinterpret_cast<StackAlloc_141aa5a00*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace f4m_141aa5a00

// @f4 0x141aa5a80
// hkAlgorithm::quickSortRecursive<hkMonitorStreamAnalyzerPrintByTypeInfo *,bool (__cdecl*)(hkMonitorStreamAnalyzerPrintByTypeInfo const *,hkMonitorStreamAnalyzerPrintByTypeInfo const *)>   hksort.inl:92
namespace f4m_141aa5a90 {
// src: PDB 1.10.155

void quickSortRecursive_141aa5a90(
    const void** pArr,
    int d,
    int h,
    bool (*cmpLess)(const void*, const void*))
{
    int i, j;
    __declspec(align(16)) const void* str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                const void* zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive_141aa5a90(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace f4m_141aa5a90

// @f4 0x141aa61a0
// hkStringMap<hkMonitorStreamAnalyzerPrintByTypeInfo *,hkContainerHeapAllocator>::hkStringMap<hkMonitorStreamAnalyzerPrintByTypeInfo *,hkContainerHeapAllocator>   hkstringmap.h:48
namespace f4m_141aa61b0 {
// src: PC_PDB_2019 0x141aa61b0

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

struct hkMonitorStreamAnalyzerPrintByTypeInfo
{
};

template<class Ops, class Alloc>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Ops ops);
};

template<class T, class Alloc>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
public:
    hkStringMap();
};

template<class T, class Alloc>
hkStringMap<T, Alloc>::hkStringMap()
    : hkCachedHashMap<hkStringMapOperations, Alloc>(hkStringMapOperations())
{
}

template class hkStringMap<hkMonitorStreamAnalyzerPrintByTypeInfo *, hkContainerHeapAllocator>;
}   // namespace f4m_141aa61b0

// @f4 0x141aa61c0
// hkMonitorStreamColorTable::ColorPair::ColorPair
namespace f4m_141aa61d0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

void hkStringPtr_ctor_4(void*, void*);

void* hkMonitorStreamColorTable_ColorPair_ctor(Object2* apArg1, Object* apArg2)
{
    hkStringPtr_ctor_4(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace f4m_141aa61d0

// @f4 0x141aa61f0
// hkMonitorStreamColorTable::ColorPair::ColorPair   hkmonitorstreamanalyzer.h:153
namespace f4m_141aa6200 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

void hkStringPtr_ctor_3(void*, void*, int);

void* hkMonitorStreamColorTable_ColorPair_ctor_2(Object* apArg1, void* apArg2, int apArg3)
{
    hkStringPtr_ctor_3(apArg1, apArg2, apArg3);
    apArg1->m8 = apArg3;
    return apArg1;
}
}   // namespace f4m_141aa6200

// @f4 0x141aa62e0
// hkMonitorStreamAnalyzerPrintByTypeInfo::hkMonitorStreamAnalyzerPrintByTypeInfo   hkmonitorstreamanalyzer.cpp:1290
namespace f4m_141aa62f0 {
// src: PC_PDB_2019 0x141aa62f0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

namespace hkMonitorStreamAnalyzer {
struct Node
{
public:
    enum NodeType {};
    Node(hkMonitorStreamAnalyzer::Node*, char const*, hkMonitorStreamAnalyzer::Node::NodeType);
    ~Node();

    uint8_t data[0x98];
};
}


struct hkArray_hkMonitorStreamAnalyzer_Node_hkContainer_ba57
{
    hkArray_hkMonitorStreamAnalyzer_Node_hkContainer_ba57() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkMonitorStreamAnalyzer_Node_hkContainer_ba57_A8
{
    hkArray_hkMonitorStreamAnalyzer_Node_hkContainer_ba57_A8() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

class hkMonitorStreamAnalyzerPrintByTypeInfo
{
public:
    hkMonitorStreamAnalyzerPrintByTypeInfo();

    hkMonitorStreamAnalyzer::Node m_this;   // 00
    hkArray_hkMonitorStreamAnalyzer_Node_hkContainer_ba57 m_parents;   // 98 hkArray<hkMonitorStreamAnalyzer::Node,hkContainerDebugAllocator>
    hkArray_hkMonitorStreamAnalyzer_Node_hkContainer_ba57_A8 m_children;   // A8 hkArray<hkMonitorStreamAnalyzer::Node,hkContainerDebugAllocator>
};

hkMonitorStreamAnalyzerPrintByTypeInfo::hkMonitorStreamAnalyzerPrintByTypeInfo()
    : m_this(0, 0, (hkMonitorStreamAnalyzer::Node::NodeType)0), m_parents(), m_children()
{
}
}   // namespace f4m_141aa62f0

// @f4 0x141aa6350
// hkArray<double,hkContainerHeapAllocator>::~hkArray<double,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141aa6360 {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa6360)

struct hkMemoryAllocator_141aa6360 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141aa6360 {
    uint64_t f;
};

template <typename T>
struct hkArray_141aa6360 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141aa6360*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141aa6360<Elem_141aa6360>;
}   // namespace f4m_141aa6360

// @f4 0x141aa63b0
// hkArray<hkMonitorStreamAnalyzer::Node *,hkContainerHeapAllocator>::~hkArray<hkMonitorStreamAnalyzer::Node *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141aa63c0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa63c0)

struct hkMemoryAllocator_141aa63c0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141aa63c0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141aa63c0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141aa63c0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141aa63c0<Elem_141aa63c0>;
}   // namespace f4m_141aa63c0

// @f4 0x141aa6410
// hkArray<hkMonitorStreamAnalyzerPrintByTypeInfo *,hkContainerTempAllocator>::~hkArray<hkMonitorStreamAnalyzerPrintByTypeInfo *,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_141aa6420 {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa6420)

struct hkMemoryAllocator_141aa6420 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_141aa6420 {
    uint64_t f;
};

template <typename T>
struct hkArray_141aa6420 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141aa6420*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141aa6420<Elem_141aa6420>;
}   // namespace f4m_141aa6420

// @f4 0x141aa6470
// hkArray<hkMonitorStreamAnalyzer::Node,hkContainerDebugAllocator>::~hkArray<hkMonitorStreamAnalyzer::Node,hkContainerDebugAllocator>   hkarray.inl:533
namespace f4m_141aa6480 {
// src: PC_PDB_2019 0x141aa6480
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerDebugAllocator_s_alloc;

namespace hkMonitorStreamAnalyzer
{
	class Node
	{
	public:
		~Node();

		char m_pad[152];
	};
}

template <typename T, typename A>
class hkArrayOut_141aa6480
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut_141aa6480();
};

// src: PC_PDB_2019 0x141aa6480
template <typename T, typename A>
hkArrayOut_141aa6480<T, A>::~hkArrayOut_141aa6480()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerDebugAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut_141aa6480<hkMonitorStreamAnalyzer::Node, hkContainerHeapAllocator>::~hkArrayOut_141aa6480();
}   // namespace f4m_141aa6480

// @f4 0x141aa6500
// hkArray<hkMonitorStream::TimerCommand,hkContainerHeapAllocator>::~hkArray<hkMonitorStream::TimerCommand,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141aa6510 {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa6510)

struct hkMemoryAllocator_141aa6510 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141aa6510 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141aa6510 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141aa6510*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141aa6510<Elem_141aa6510>;
}   // namespace f4m_141aa6510

// @f4 0x141aa6560
// hkArray<`anonymous namespace'::hkMonitorStreamAnalyzer_TimerCollector,hkContainerTempAllocator>::~hkArray<`anonymous namespace'::hkMonitorStreamAnalyzer_TimerCollector,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_141aa6570 {
namespace hkMonitorStreamAnalyzer
{
    struct Node
    {
        ~Node();
    };
}

namespace
{
    struct hkMonitorStreamAnalyzer_TimerCollector
    {
        hkMonitorStreamAnalyzer::Node m_node;
        int64_t m_data08;
        int64_t m_data10;
        int64_t m_data18;
        int64_t m_data20;
        int64_t m_data28;
        int64_t m_data30;
        int64_t m_data38;
        int64_t m_data40;
        int64_t m_data48;
        int64_t m_data50;
        int64_t m_data58;
        int64_t m_data60;
        int64_t m_data68;
        int64_t m_data70;
        int64_t m_data78;
        int64_t m_data80;
        int64_t m_data88;
        int64_t m_data90;
        int64_t m_data98;
        int64_t m_dataA0;
        int64_t m_dataA8;
    };
}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

struct hkContainerTempAllocator
{
    static hkMemoryAllocator& get(const void*)
    {
        return hkContainerTempAllocator_s_alloc;
    }
};

template <typename T>
class hkArrayBase
{
protected:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    ~hkArray();
};

// src: PC_PDB_2019 0x141aa6570
template <>
hkArray<hkMonitorStreamAnalyzer_TimerCollector, hkContainerTempAllocator>::~hkArray()
{
    int n = this->m_size;
    hkMonitorStreamAnalyzer_TimerCollector* p = this->m_data;
    while (--n >= 0)
    {
        p[n].m_node.~Node();
    }
    this->m_size = 0;
    if ((this->m_capacityAndFlags & 0x80000000) == 0)
    {
        hkMemoryAllocator& a = hkContainerTempAllocator::get(this);
        a.bufFree(this->m_data, (this->m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkMonitorStreamAnalyzer_TimerCollector));
    }
    this->m_data = 0;
    this->m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_141aa6570

// @f4 0x141aa65f0
// hkArray<hkMonitorStreamFrameInfo,hkContainerHeapAllocator>::~hkArray<hkMonitorStreamFrameInfo,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141aa6600 {
// src: PC_PDB_2019 0x141aa6600
class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkMonitorStreamFrameInfo
{
public:
	hkStringPtr m_name;
	char m_pad[32];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141aa6600
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x141aa6600
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141aa6600

// @f4 0x141aa6670
// hkArray<hkArray<hkMonitorStreamFrameInfo,hkContainerHeapAllocator>,hkContainerHeapAllocator>::~hkArray<hkArray<hkMonitorStreamFrameInfo,hkContainerHeapAllocator>,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141aa6680 {
// src: PC_PDB_2019 0x141aa6680
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

struct FrameInfo
{
	hkStringPtr m_str;
	char m_pad[32];

	~FrameInfo() {}
};

template <typename T, typename A>
class hkArrayIn
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayIn()
	{
		T* pData = m_data;
		for (int i = m_size - 1; i >= 0; --i)
			pData[i].~T();
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

template <typename T, typename A>
class hkArrayOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut();
};

// src: PC_PDB_2019 0x141aa6680
template <typename T, typename A>
hkArrayOut<T, A>::~hkArrayOut()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut<hkArrayIn<FrameInfo, hkContainerHeapAllocator>, hkContainerHeapAllocator>::~hkArrayOut();
}   // namespace f4m_141aa6680

// @f4 0x141aa67f0
// hkInplaceArray<hkMonitorStreamAnalyzer::Node *,6,hkContainerHeapAllocator>::~hkInplaceArray<hkMonitorStreamAnalyzer::Node *,6,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_141aa6800 {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa6800)

struct hkMemoryAllocator_141aa6800 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141aa6800 {
    uint64_t f;
};

template <typename T>
struct hkArray_141aa6800 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141aa6800*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141aa6800<Elem_141aa6800>;
}   // namespace f4m_141aa6800

// @f4 0x141aa6850
// hkInplaceArray<hkMonitorStreamAnalyzer::Node *,16,hkContainerHeapAllocator>::~hkInplaceArray<hkMonitorStreamAnalyzer::Node *,16,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_141aa6860 {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa6860)

struct hkMemoryAllocator_141aa6860 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141aa6860 {
    uint64_t f;
};

template <typename T>
struct hkArray_141aa6860 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141aa6860*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141aa6860<Elem_141aa6860>;
}   // namespace f4m_141aa6860

// @f4 0x141aa68b0
// hkInplaceArray<hkMonitorStream::TimerCommand,16,hkContainerHeapAllocator>::~hkInplaceArray<hkMonitorStream::TimerCommand,16,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_141aa68c0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa68c0)

struct hkMemoryAllocator_141aa68c0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141aa68c0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141aa68c0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141aa68c0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141aa68c0<Elem_141aa68c0>;
}   // namespace f4m_141aa68c0

// @f4 0x141aa69d0
// hkPointerMap<char const *,unsigned int,hkContainerHeapAllocator>::~hkPointerMap<char const *,unsigned int,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_141aa69e0 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_141aa69e0

// @f4 0x141aa6a20
// `anonymous namespace'::Indenter::~Indenter
namespace f4m_141aa6a30 {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class Allocator_1416dd8e0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1416dd8e0 hkContainerDebugAllocator_s_alloc;

struct ByteBuffer_1416dd8e0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void Indenter_dtor(ByteBuffer_1416dd8e0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator_1416dd8e0* allocator = &hkContainerDebugAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141aa6a30

// @f4 0x141aa6bc0
// hkMonitorStreamAnalyzer::Node::operator new   hkmonitorstreamanalyzer.h:374
namespace f4m_141aa6bd0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkMonitorStreamAnalyzer_Node_op_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x98));
  return;
}
}   // namespace f4m_141aa6bd0

// @f4 0x141aa6c00
// hkMonitorStreamAnalyzerPrintByTypeInfo::operator new   hkmonitorstreamanalyzer.cpp:1288
namespace f4m_141aa6c10 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkMonitorStreamAnalyzerPrintByTypeInfo_op_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x60) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x60)), (uint64_t)(0xb8));
  return;
}
}   // namespace f4m_141aa6c10

// @f4 0x141aa6c30
// hkArrayBase<hkMonitorStreamFrameInfo>::operator delete   hkarray.h:74
namespace f4m_141aa6c40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkArrayBase_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141aa6c40

// @f4 0x141aa6c70
// hkMonitorStreamAnalyzer::Node::operator delete   hkmonitorstreamanalyzer.h:374
namespace f4m_141aa6c80 {
// addr: 0x141aa6c80
// src: reasoned

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct ThreadData_141aa6c80
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct Allocator_141aa6c80
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

void hkMonitorStreamAnalyzer_Node_op_delete(void* object)
{
    if (object != nullptr)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadData_141aa6c80* threadData = (ThreadData_141aa6c80*)tls;
        Allocator_141aa6c80* allocator = (Allocator_141aa6c80*)threadData->unk58;
        allocator->unk10(object, 0x98);
    }
}
}   // namespace f4m_141aa6c80

// @f4 0x141aa6cb0
// hkMonitorStreamAnalyzerPrintByTypeInfo::operator delete   hkmonitorstreamanalyzer.cpp:1288
namespace f4m_141aa6cc0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct Manager_141aa6cc0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct ThreadContext_141aa6cc0
{
    uint8_t unk00[0x60];
    Manager_141aa6cc0* manager;
};

void hkMonitorStreamAnalyzerPrintByTypeInfo_op_delete(void* object)
{
    if (object != 0)
    {
        ThreadContext_141aa6cc0* context = (ThreadContext_141aa6cc0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Manager_141aa6cc0* manager = context->manager;
        manager->unk10(object, 0xb8);
    }
}
}   // namespace f4m_141aa6cc0

// @f4 0x141aa6cf0
// hkMonitorStreamFrameInfo::operator delete   hkmonitorstreamanalyzer.h:57
namespace f4m_141aa6d00 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData_141aa6d00
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable_141aa6d00
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void hkMonitorStreamFrameInfo_op_delete(void* object)
{
    if (object != 0)
    {
        ThreadData_141aa6d00* threadData = (ThreadData_141aa6d00*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable_141aa6d00*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace f4m_141aa6d00

// @f4 0x141aa6d30
// hkArray<hkMonitorStreamAnalyzer::Node *,hkContainerHeapAllocator>::operator=   hkarray.inl:583
namespace f4m_141aa6d40 {
struct hkMemoryAllocator_141aa6d40 {
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" {
    extern char hkContainerHeapAllocator_s_alloc[];
}

struct hkArray_141aa6d40 {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray_141aa6d40& operator=(const hkArray_141aa6d40& a);
};

// src: PC_PDB_2019 0x141aa6d40
hkArray_141aa6d40& hkArray_141aa6d40::operator=(const hkArray_141aa6d40& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator_141aa6d40*)hkContainerHeapAllocator_s_alloc)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator_141aa6d40*)hkContainerHeapAllocator_s_alloc)->bufAlloc(req);
        m_capacityAndFlags = req / (int)sizeof(void*);
    }
    int n = a.m_size;
    m_size = n;
    void** dst = m_data;
    void** src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace f4m_141aa6d40

// @f4 0x141aa6df0
// hkMonitorStreamAnalyzer::Node::operator=
namespace f4m_141aa6e00 {
// A node of the monitor stream analyzer's timer tree: per-timer values and counts, the children, start time,
// parent, name, flags and type. Assignment copies every member, the fixed arrays element by element.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

class hkMonitorStreamAnalyzer
{
public:
    struct Node
    {
        enum NodeType
        {
            NODE_TYPE_TIMER,
            NODE_TYPE_DIRECTORY,
            NODE_TYPE_SINGLE
        };

        enum NodeFlags
        {
            NODE_FLAGS_NONE = 0
        };

        enum
        {
            NUM_VALUES = 12
        };

        Node& operator=(const Node& other);

        hkReal m_value[NUM_VALUES];
        hkUint32 m_count[NUM_VALUES];
        hkArray<Node*, ContainerHeap> m_children;
        double m_absoluteStartTime;
        Node* m_parent;
        const char* m_name;
        hkUint32 m_userFlags;
        hkUint32 m_totalCallCountForChildren;
        hkEnum<NodeType, hkUint16> m_type;
        hkFlags<NodeFlags, hkUint16> m_flags;
    };
};

// src: PC_PDB_2019 0x141aa6e00
hkMonitorStreamAnalyzer::Node& hkMonitorStreamAnalyzer::Node::operator=(const Node& other)
{
    for (unsigned i = 0; i < NUM_VALUES; i++)
        m_value[i] = other.m_value[i];
    for (unsigned i = 0; i < NUM_VALUES; i++)
        m_count[i] = other.m_count[i];
    m_children = other.m_children;
    m_absoluteStartTime = other.m_absoluteStartTime;
    m_parent = other.m_parent;
    m_name = other.m_name;
    m_userFlags = other.m_userFlags;
    m_totalCallCountForChildren = other.m_totalCallCountForChildren;
    m_type = other.m_type;
    m_flags = other.m_flags;
    return *this;
}
}   // namespace f4m_141aa6e00

// @f4 0x141aa6f70
// hkMonitorStreamFrameInfo::operator=
namespace f4m_141aa6f80 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
};

void hkStringPtr_op_assign(void*, void*);

void* hkMonitorStreamFrameInfo_op_assign(Object2* apArg1, Object* apArg2)
{
    hkStringPtr_op_assign(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    apArg1->mc = apArg2->mc;
    apArg1->m10 = apArg2->m10;
    apArg1->m14 = apArg2->m14;
    apArg1->m18 = apArg2->m18;
    apArg1->m1c = apArg2->m1c;
    apArg1->m20 = apArg2->m20;
    apArg1->m24 = apArg2->m24;
    return apArg1;
}
}   // namespace f4m_141aa6f80

// @f4 0x141aa7100
// hkArray<hkMonitorStreamFrameInfo,hkContainerHeapAllocator>::`scalar deleting destructor'
namespace f4m_141aa7110 {
class Object_141aaae70;

class Allocator_141aa7110 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

class FreeList_141aa7110 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk20(void* block, uint32_t size);
};

struct Item_141aa7110 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct ItemArray_141aa7110 {
    Item_141aa7110* data;   
    uint32_t size;          
    uint32_t capacity;      
};

extern Object_141aaae70 hkContainerHeapAllocator_s_alloc;
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* imp_TlsGetValue;

void hkStringPtr_dtor(Item_141aa7110* item);

ItemArray_141aa7110* hkArray_scalar_deleting_destructor(ItemArray_141aa7110* array, int flags)
{
    Item_141aa7110* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index)
        hkStringPtr_dtor(&items[index]);

    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0) {
        Allocator_141aa7110* allocator = reinterpret_cast<Allocator_141aa7110*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
        allocator->unk20(array->data, (capacity & 0x3fffffff) * 40);
    }
    array->data = 0;
    array->capacity = 0x80000000;

    if (flags & 1) {
        void* tls = reinterpret_cast<void*(__stdcall*)(DWORD)>(imp_TlsGetValue)((*reinterpret_cast<DWORD*>(&hkMemoryRouter_s_memoryRouter)));
        FreeList_141aa7110* freeList = *reinterpret_cast<FreeList_141aa7110**>(reinterpret_cast<uint8_t*>(tls) + 0x58);
        freeList->unk20(array, 16);
    }

    return array;
}
}   // namespace f4m_141aa7110

// @f4 0x141aa71c0
// hkMonitorStreamAnalyzer::Node::`scalar deleting destructor'
namespace f4m_141aa71d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMonitorStreamAnalyzer_Node_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141aa71d0(void* self, uint32_t flags) {
    hkMonitorStreamAnalyzer_Node_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x98);
    }
    return self;
}
}   // namespace f4m_141aa71d0

// @f4 0x141aa7210
// hkMonitorStreamAnalyzerPrintByTypeInfo::`scalar deleting destructor'
namespace f4m_141aa7220 {
// src: PC_PDB_2019 0x141aa7220
// hkMonitorStreamAnalyzerPrintByTypeInfo's scalar deleting destructor: runs the destructor, then (when asked) returns
// the object to the thread's Havok debug heap.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& debug() { return *m_debug; }

    uint8_t unk00[0x60];
    hkMemoryAllocator* m_debug;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

struct hkMonitorStreamAnalyzerPrintByTypeInfo
{
    ~hkMonitorStreamAnalyzerPrintByTypeInfo();

    void operator delete(void* p)
    {
        if (p)
            hkMemoryRouter::getInstance().debug().blockFree(p, sizeof(hkMonitorStreamAnalyzerPrintByTypeInfo));
    }

    void* hkMonitorStreamAnalyzerPrintByTypeInfo_scalar_deleting_destructor(unsigned int auiFlags);

    uint8_t unk00[0xb8];
};

// The compiler-generated scalar deleting destructor, written out under the placeholder name.
void* hkMonitorStreamAnalyzerPrintByTypeInfo::hkMonitorStreamAnalyzerPrintByTypeInfo_scalar_deleting_destructor(unsigned int auiFlags)
{
    this->~hkMonitorStreamAnalyzerPrintByTypeInfo();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_141aa7220

// @f4 0x141aa7260
// `anonymous namespace'::hkMonitorStreamAnalyzer_TimerCollector::`scalar deleting destructor'
namespace f4m_141aa7270 {
void op_delete(void*);
void hkMonitorStreamAnalyzer_Node_dtor(void*, int);

void* hkMonitorStreamAnalyzer_TimerCollector_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    hkMonitorStreamAnalyzer_Node_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_141aa7270

// @f4 0x141aa7290
// hkMonitorStreamFrameInfo::`scalar deleting destructor'
namespace f4m_141aa72a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkStringPtr_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141aa72a0(void* self, uint32_t flags) {
    hkStringPtr_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x28);
    }
    return self;
}
}   // namespace f4m_141aa72a0

// @f4 0x141aa7350
// hkArrayBase<double>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141aa7360 {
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
}   // namespace f4m_141aa7360

// @f4 0x141aa73b0
// hkArrayBase<hkMonitorStreamAnalyzer::Node *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141aa73c0 {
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

void hkArrayBase_clearAndDeallocate_2(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_141aa73c0

// @f4 0x141aa7410
// hkArrayBase<hkMonitorStreamAnalyzerPrintByTypeInfo *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141aa7420 {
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

void hkArrayBase_clearAndDeallocate_3(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_141aa7420

// @f4 0x141aa7470
// hkArrayBase<hkMonitorStreamAnalyzer::Node>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141aa7480 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

class hkMonitorStreamAnalyzer
{
public:
    struct Node
    {
    public:
        ~Node();

        void* unk00;
        void* unk08;
        void* unk10;
        void* unk18;
        void* unk20;
        void* unk28;
        void* unk30;
        void* unk38;
        void* unk40;
        void* unk48;
        void* unk50;
        void* unk58;
        void* unk60;
        void* unk68;
        void* unk70;
        void* unk78;
        void* unk80;
        void* unk88;
        void* unk90;
    };
};

// src: PC_PDB_2019 0x141aa7480
template <>
void hkArrayBase<hkMonitorStreamAnalyzer::Node>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<hkMonitorStreamAnalyzer::Node>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141aa7480

// @f4 0x141aa7500
// hkArrayBase<hkMonitorStream::TimerCommand>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141aa7510 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141aa7510)

struct hkMemoryAllocator_141aa7510 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141aa7510 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_141aa7510 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141aa7510& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141aa7510<Elem_141aa7510>;
}   // namespace f4m_141aa7510

// @f4 0x141aa75f0
// hkArrayBase<hkMonitorStreamFrameInfo>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141aa7600 {
// src: PC_PDB_2019 0x141aa7600
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

struct hkMonitorStreamFrameInfo
{
	hkStringPtr m_name;
	char m_pad[32];

	~hkMonitorStreamFrameInfo() {}
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141aa7600
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkMonitorStreamFrameInfo>;
}   // namespace f4m_141aa7600

// @f4 0x141aa7680
// hkArrayBase<hkArray<hkMonitorStreamFrameInfo,hkContainerHeapAllocator> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141aa7690 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x141aa7690
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

struct hkMonitorStreamFrameInfo
{
    enum AbsoluteTimeCounter
    {
        ABSOLUTE_TIME_TIMER_0 = 0,
        ABSOLUTE_TIME_TIMER_1 = 1,
        ABSOLUTE_TIME_NOT_TIMED = -1
    };

    hkStringPtr         m_heading;
    int                 m_indexOfTimer0;
    int                 m_indexOfTimer1;
    AbsoluteTimeCounter m_absoluteTimeCounter;
    float               m_timerFactor0;
    float               m_timerFactor1;
    int                 m_threadId;
    int                 m_frameStreamStart;
    int                 m_frameStreamEnd;
};

template void hkArrayBase<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator> >::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace f4m_141aa7690

// @f4 0x141aa7780
// hkArrayBase<hkMonitorStreamAnalyzer::Node>::_expandBy   hkarray.inl:351
namespace f4m_141aa7790 {
class hkMemoryAllocator;

// src: reasoned name
struct hkResult
{
    hkResult() {}

    int m_enum; // src: reasoned name
};

class hkArrayUtil
{
public:
    // src: PC_PDB_2019 0x1414d7140
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

// src: reasoned name
template <class T>
class hkArrayBase
{
public:
    // src: reasoned name
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: reasoned name
    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        if (getCapacity() < n)
        {
            int cap2 = 2 * getCapacity();
            int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    T* _expandBy(hkMemoryAllocator& alloc, int n);

    T* m_data;              // src: reasoned name
    int m_size;             // src: reasoned name
    int m_capacityAndFlags; // src: reasoned name
};

class hkMonitorStreamAnalyzer
{
public:
    // src: reasoned name
    struct Node
    {
        uint64_t unk00; // src: reasoned name
        uint64_t unk08; // src: reasoned name
        uint64_t unk10; // src: reasoned name
        uint64_t unk18; // src: reasoned name
        uint64_t unk20; // src: reasoned name
        uint64_t unk28; // src: reasoned name
        uint64_t unk30; // src: reasoned name
        uint64_t unk38; // src: reasoned name
        uint64_t unk40; // src: reasoned name
        uint64_t unk48; // src: reasoned name
        uint64_t unk50; // src: reasoned name
        uint64_t unk58; // src: reasoned name
        hkArrayBase<Node*> m_children; // src: reasoned name
        uint64_t unk70; // src: reasoned name
        uint64_t unk78; // src: reasoned name
        uint64_t unk80; // src: reasoned name
        uint64_t unk88; // src: reasoned name
        uint64_t unk90; // src: reasoned name
    };
};

// src: PC_PDB_2019 0x141aa7790
template <class T>
T* hkArrayBase<T>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    int oldSize = m_size;
    _reserve(alloc, oldSize + n);
    T* p = m_data + m_size;
    for (int i = 0; i < n; i++)
    {
        new (p + i) T;
    }
    m_size += n;
    return m_data + oldSize;
}

template hkMonitorStreamAnalyzer::Node* hkArrayBase<hkMonitorStreamAnalyzer::Node>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_141aa7790

// @f4 0x141aa7890
// hkArrayBase<hkMonitorStreamAnalyzer::Node *>::_insertAt   hkarray.inl:436
namespace f4m_141aa78a0 {
// src: PC_PDB_2019 0x141aa78a0
// hkArrayBase<hkMonitorStreamAnalyzer::Node*>::_insertAt
// Inserts one element at the given index by forwarding to the counted overload.

class hkMemoryAllocator
{
};

class hkMonitorStreamAnalyzer
{
public:
	struct Node
	{
	};
};

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const& t);
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
};

template <class T>
void hkArrayBase<T>::_insertAt(hkMemoryAllocator& alloc, int i, T const& t)
{
	_insertAt(alloc, i, &t, 1);
}

template void hkArrayBase<hkMonitorStreamAnalyzer::Node*>::_insertAt(hkMemoryAllocator& alloc, int i, hkMonitorStreamAnalyzer::Node* const& t);
}   // namespace f4m_141aa78a0

// @f4 0x141aa78b0
// hkArrayBase<hkMonitorStreamAnalyzer::Node *>::_insertAt   hkarray.inl:400
namespace f4m_141aa78c0 {
// src: PC_PDB_2019 0x141aa78c0
// hkArrayBase<hkMonitorStreamAnalyzer::Node*>::_insertAt
// Inserts count elements at the given index through the splice path.

class hkMemoryAllocator
{
};

class hkMonitorStreamAnalyzer
{
public:
	struct Node
	{
	};
};

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
	void _spliceInto(hkMemoryAllocator& alloc, int i, int front, T const* t, int count);
};

template <class T>
void hkArrayBase<T>::_insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count)
{
	_spliceInto(alloc, i, 0, t, count);
}

template void hkArrayBase<hkMonitorStreamAnalyzer::Node*>::_insertAt(hkMemoryAllocator& alloc, int i, hkMonitorStreamAnalyzer::Node* const* t, int count);
}   // namespace f4m_141aa78c0

// @f4 0x141aa78d0
// hkArrayBase<hkMonitorStreamAnalyzer::Node *>::_pushBack   hkarray.inl:274
namespace f4m_141aa78e0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
namespace hkArrayUtilC {
template <class T> inline void construct(T* t, int n, const T& tcopy) {
    for (int i = 0; i < n; ++i)
        t[i] = tcopy;
}
}
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    void clear() { m_size = 0; }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void pushBack(const T& t) {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(T));
        m_data[m_size++] = t;
    }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkMonitorStreamAnalyzer { public: struct Node; };

// src: PC_PDB_2019 0x141aa78e0
template <>
void hkArrayBase<hkMonitorStreamAnalyzer::Node*>::_pushBack(hkMemoryAllocator& alloc, hkMonitorStreamAnalyzer::Node* const& t) {
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, sizeof(hkMonitorStreamAnalyzer::Node*));
    hkArrayUtilC::construct(m_data + m_size, 1, t);
    m_size++;
}
}   // namespace f4m_141aa78e0

// @f4 0x141aa7920
// hkArrayBase<hkMonitorStreamColorTable::ColorPair>::_pushBack   hkarray.inl:274
namespace f4m_141aa7930 {
struct SourceEntry_141aa7930
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct DestEntry_141aa7930
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct EntryArray_141aa7930
{
    DestEntry_141aa7930* data;
    int32_t size;
    uint32_t capacityBits;
};

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);
void hkStringPtr_ctor_4(DestEntry_141aa7930* dest, const SourceEntry_141aa7930* source);

void hkArrayBase_pushBack(EntryArray_141aa7930* array, void* lock, const SourceEntry_141aa7930* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, array, 0x10);

    DestEntry_141aa7930* slot = array->data + array->size;
    if (slot != 0)
    {
        hkStringPtr_ctor_4(slot, entry);
        slot->unk08 = entry->unk08;
    }

    array->size++;
}
}   // namespace f4m_141aa7930

// @f4 0x141aa7990
// hkArrayBase<hkMonitorStream::TimerCommand>::_pushBack   hkarray.inl:274
namespace f4m_141aa79a0 {
struct TwoQwordEntry_141aa79a0
{
    uint64_t unk00;
    uint64_t unk08;
};

struct TwoQwordEntryArray_141aa79a0
{
    TwoQwordEntry_141aa79a0* data;
    int32_t size;
    uint32_t capacityBits;
};

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

void hkArrayBase_pushBack_2(TwoQwordEntryArray_141aa79a0* array, void* lock, const TwoQwordEntry_141aa79a0* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, array, 0x10);

    TwoQwordEntry_141aa79a0* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace f4m_141aa79a0

// @f4 0x141aa79f0
// hkArrayBase<hkMonitorStreamAnalyzer::Node *>::_reserve   hkarray.inl:76
namespace f4m_141aa7a00 {
struct HashSlot_141aa7a00
{
    uint32_t value;
};

struct HashTable_141aa7a00
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_141aa7a00* slot, void* key, HashTable_141aa7a00* table, int capacity, int mode);

HashSlot_141aa7a00* hkArrayBase_reserve(HashTable_141aa7a00* table, HashSlot_141aa7a00* slot, void* key, int capacity)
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
}   // namespace f4m_141aa7a00

// @f4 0x141aa7a40
// hkArrayBase<hkMonitorStreamAnalyzerPrintByTypeInfo *>::_reserve   hkarray.inl:76
namespace f4m_141aa7a50 {
struct HashSlot_141aa7a00;
struct HashTable_141aa7a00;

struct HashSlot_141aa7a50
{
    uint32_t value;
};

struct HashTable_141aa7a50
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141aa7a00*,void*,HashTable_141aa7a00*,int,int);

HashSlot_141aa7a50* hkArrayBase_reserve_2(HashTable_141aa7a50* table, HashSlot_141aa7a50* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141aa7a00*)slot, key, (HashTable_141aa7a00*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141aa7a50

// @f4 0x141aa7a90
// hkArrayBase<hkMonitorStreamAnalyzer::Node>::_reserve   hkarray.inl:76
namespace f4m_141aa7aa0 {
struct HashSlot_141aa7a00;
struct HashTable_141aa7a00;

struct HashSlot_141aa7aa0
{
    uint32_t value;
};

struct HashTable_141aa7aa0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141aa7a00*,void*,HashTable_141aa7a00*,int,int);

HashSlot_141aa7aa0* hkArrayBase_reserve_3(HashTable_141aa7aa0* table, HashSlot_141aa7aa0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141aa7a00*)slot, key, (HashTable_141aa7a00*)table, capacity, 0x98);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141aa7aa0

// @f4 0x141aa7ae0
// hkArrayBase<hkMonitorStream::TimerCommand>::_reserve   hkarray.inl:76
namespace f4m_141aa7af0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141aa7af0 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141aa7af0
template <>
hkResult hkArrayBase<Elem_141aa7af0>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141aa7af0)));
    }
    return hkResult(0);
}
}   // namespace f4m_141aa7af0

// @f4 0x141aa7b30
// hkArrayBase<hkArray<hkMonitorStreamFrameInfo,hkContainerHeapAllocator> >::_reserve   hkarray.inl:76
namespace f4m_141aa7b40 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141aa7b40 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141aa7b40
template <>
hkResult hkArrayBase<Elem_141aa7b40>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141aa7b40)));
    }
    return hkResult(0);
}
}   // namespace f4m_141aa7b40

// @f4 0x141aa7b80
// hkArrayBase<hkMonitorStreamAnalyzer::Node *>::_reserveExactly   hkarray.inl:65
namespace f4m_141aa7b90 {
// src: placeholder name hkArrayBase_reserveExactly (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkArrayStub_141aa7b90 {
    void *data; int size; int capacityAndFlags;
    hkResult hkArrayBase_reserveExactly(hkMemoryAllocator &allocator, int numElem);
};
hkResult hkArrayStub_141aa7b90::hkArrayBase_reserveExactly(hkMemoryAllocator &allocator, int numElem)
{
    if ((capacityAndFlags & 0x3fffffff) < numElem)
        return hkArrayUtil::_reserve(allocator, this, numElem, 8);
    return hkResult(0);
}
}   // namespace f4m_141aa7b90

// @f4 0x141aa7bf0
// hkArrayBase<hkMonitorStreamAnalyzer::Node *>::_setSize   hkarray.inl:310
namespace f4m_141aa7c00 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141aa7c00 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141aa7c00
template <>
void hkArrayBase<Elem_141aa7c00>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141aa7c00)));
    }
    m_size = n;
}
}   // namespace f4m_141aa7c00

// @f4 0x141aa7c50
// hkArrayBase<hkMonitorStream::TimerCommand>::_setSize   hkarray.inl:310
namespace f4m_141aa7c60 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141aa7c60 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141aa7c60
template <>
void hkArrayBase<Elem_141aa7c60>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141aa7c60)));
    }
    m_size = n;
}
}   // namespace f4m_141aa7c60

// @f4 0x141aa7cb0
// hkArrayBase<hkArray<hkMonitorStreamFrameInfo,hkContainerHeapAllocator> >::_setSize   hkarray.inl:310
namespace f4m_141aa7cc0 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x141aa7cc0
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

struct hkMonitorStreamFrameInfo
{
    enum AbsoluteTimeCounter
    {
        ABSOLUTE_TIME_TIMER_0 = 0,
        ABSOLUTE_TIME_TIMER_1 = 1,
        ABSOLUTE_TIME_NOT_TIMED = -1
    };

    hkStringPtr         m_heading;
    int                 m_indexOfTimer0;
    int                 m_indexOfTimer1;
    AbsoluteTimeCounter m_absoluteTimeCounter;
    float               m_timerFactor0;
    float               m_timerFactor1;
    int                 m_threadId;
    int                 m_frameStreamStart;
    int                 m_frameStreamEnd;
};

template void hkArrayBase<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator> >::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_141aa7cc0

// @f4 0x141aa7df0
// hkArrayBase<hkMonitorStreamAnalyzer::Node *>::_spliceInto   hkarray.inl:382
namespace f4m_141aa7e00 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

namespace hkMemUtil
{
    void memMove(void* dst, const void* src, int nbytes);
}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }

    template<typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Replaces numdel elements at index with numtoinsert elements copied from p (POD).
    // src: PC_PDB_2019 0x141aa7e00
    void _spliceInto(hkMemoryAllocator& alloc, int index, int numdel, const T* p, int numtoinsert)
    {
        int newsize = m_size - numdel + numtoinsert;
        int numToMove = m_size - index - numdel;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkMemUtil::memMove(m_data + index + numtoinsert, m_data + index + numdel, numToMove * static_cast<int>(sizeof(T)));
        hkArrayUtil::copy<T>(m_data + index, p, numtoinsert);
        m_size = newsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkMonitorStreamAnalyzer { 
struct Node;
} 

template void hkArrayBase<hkMonitorStreamAnalyzer::Node*>::_spliceInto(hkMemoryAllocator& alloc, int index, int numdel, hkMonitorStreamAnalyzer::Node* const* p, int numtoinsert);
}   // namespace f4m_141aa7e00

// @f4 0x141aa7f30
// hkArrayBase<hkMonitorStreamAnalyzer::Node>::clear   hkarray.inl:90
namespace f4m_141aa7f40 {
class hkMonitorStreamAnalyzer
{
public:
	struct Node
	{
		~Node();

		uint64_t unk00;
		uint64_t unk08;
		uint64_t unk10;
		uint64_t unk18;
		uint64_t unk20;
		uint64_t unk28;
		uint64_t unk30;
		uint64_t unk38;
		uint64_t unk40;
		uint64_t unk48;
		uint64_t unk50;
		uint64_t unk58;
		uint64_t unk60;
		uint64_t unk68;
		uint64_t unk70;
		uint64_t unk78;
		uint64_t unk80;
		uint64_t unk88;
		uint64_t unk90;
	};
};

template <class T>
class hkArrayBase
{
public:
	void clear();

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141aa7f40
template <>
void hkArrayBase<hkMonitorStreamAnalyzer::Node>::clear()
{
	hkMonitorStreamAnalyzer::Node* data = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		data[i].~Node();
	m_size = 0;
}
}   // namespace f4m_141aa7f40

// @f4 0x141aa7fa0
// hkArrayBase<`anonymous namespace'::hkMonitorStreamAnalyzer_TimerCollector>::clear   hkarray.inl:90
namespace f4m_141aa7fb0 {
struct hkMonitorStreamAnalyzer { struct Node { char unk00[0xb0]; ~Node() throw(); }; };
struct TimerCollector { hkMonitorStreamAnalyzer::Node node; };
struct hkArrayBaseTimerCollector
{
    TimerCollector* m_data;
    int m_size;
    int m_capacityAndFlags;
    void hkArrayBase_clear();
};
// src: PC_PDB_2019 0x141aa7fb0
void hkArrayBaseTimerCollector::hkArrayBase_clear()
{
    TimerCollector* d = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        d[i].~TimerCollector();
    m_size = 0;
}
}   // namespace f4m_141aa7fb0

// @f4 0x141aa8000
// hkArrayBase<hkMonitorStreamFrameInfo>::clear   hkarray.inl:90
namespace f4m_141aa8010 {
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x141aa8010
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkMonitorStreamFrameInfo
{
    hkStringPtr m_name;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};


template void hkArrayBase<hkMonitorStreamFrameInfo>::clear();
}   // namespace f4m_141aa8010

// @f4 0x141aa8050
// hkArrayBase<hkArray<hkMonitorStreamFrameInfo,hkContainerHeapAllocator> >::clear   hkarray.inl:90
namespace f4m_141aa8060 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Destroys the elements.
    // src: PC_PDB_2019 0x141aa8060
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

struct hkMonitorStreamFrameInfo
{
    enum AbsoluteTimeCounter
    {
        ABSOLUTE_TIME_TIMER_0 = 0,
        ABSOLUTE_TIME_TIMER_1 = 1,
        ABSOLUTE_TIME_NOT_TIMED = -1
    };

    hkStringPtr         m_heading;
    int                 m_indexOfTimer0;
    int                 m_indexOfTimer1;
    AbsoluteTimeCounter m_absoluteTimeCounter;
    float               m_timerFactor0;
    float               m_timerFactor1;
    int                 m_threadId;
    int                 m_frameStreamStart;
    int                 m_frameStreamEnd;
};

template void hkArrayBase<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator> >::clear();
}   // namespace f4m_141aa8060

// @f4 0x141aa8140
// `anonymous namespace'::Indenter::clear   hkmonitorstreamanalyzer.cpp:1895
namespace f4m_141aa8150 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0;
    int m8;
    int mc;
};

struct Object2
{
    unsigned char m0;
};

extern unsigned char hkContainerDebugAllocator_s_alloc[];
void hkArrayUtil_reserve(void*, void*, Object*, int, int);

void Indenter_clear(Object* apArg1)
{
    __int64 tmp;
    if (((int)(apArg1->mc & 0x3fffffff)) < 1)
    {
        hkArrayUtil_reserve(&tmp, hkContainerDebugAllocator_s_alloc, apArg1, (((int)((apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff))) > 1 ? (apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff) : 1), 1);
    }
    (&apArg1->m8)[0] = 1;
    apArg1->m0->m0 = 0;
}
}   // namespace f4m_141aa8150

// @f4 0x141aa81a0
// hkArray<double,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141aa81b0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa81b0)

struct hkMemoryAllocator_141aa81b0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141aa81b0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141aa81b0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141aa81b0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141aa81b0<Elem_141aa81b0>;
}   // namespace f4m_141aa81b0

// @f4 0x141aa8200
// hkArray<hkMonitorStreamAnalyzer::Node *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141aa8210 {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa8210)

struct hkMemoryAllocator_141aa8210 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141aa8210 {
    uint64_t f;
};

template <typename T>
struct hkArray_141aa8210 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141aa8210*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141aa8210<Elem_141aa8210>;
}   // namespace f4m_141aa8210

// @f4 0x141aa8260
// hkArray<hkMonitorStreamAnalyzerPrintByTypeInfo *,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141aa8270 {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa8270)

struct hkMemoryAllocator_141aa8270 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_141aa8270 {
    uint64_t f;
};

template <typename T>
struct hkArray_141aa8270 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141aa8270*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141aa8270<Elem_141aa8270>;
}   // namespace f4m_141aa8270

// @f4 0x141aa82c0
// hkArray<hkMonitorStreamAnalyzer::Node,hkContainerDebugAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141aa82d0 {
// src: PC_PDB_2019 0x141aa82d0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerDebugAllocator_s_alloc;

namespace hkMonitorStreamAnalyzer
{
	class Node
	{
	public:
		~Node();

		char m_pad[152];
	};
}

template <typename T, typename A>
class hkArrayOut_141aa82d0
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut_141aa82d0();
};

// src: PC_PDB_2019 0x141aa82d0
template <typename T, typename A>
hkArrayOut_141aa82d0<T, A>::~hkArrayOut_141aa82d0()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerDebugAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut_141aa82d0<hkMonitorStreamAnalyzer::Node, hkContainerHeapAllocator>::~hkArrayOut_141aa82d0();
}   // namespace f4m_141aa82d0

// @f4 0x141aa8350
// hkArray<hkMonitorStream::TimerCommand,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141aa8360 {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa8360)

struct hkMemoryAllocator_141aa8360 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141aa8360 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141aa8360 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141aa8360*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141aa8360<Elem_141aa8360>;
}   // namespace f4m_141aa8360

// @f4 0x141aa83b0
// hkArray<`anonymous namespace'::hkMonitorStreamAnalyzer_TimerCollector,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141aa83c0 {
// src: PC_PDB_2019 0x141aa83c0
// hkArray<TimerCollector, hkContainerTempAllocator>::clearAndDeallocate

class hkMonitorStreamAnalyzer
{
public:
    struct Node
    {
        ~Node();
        void* m_children[22];    // 00 child array and timing fields; 0xb0 bytes in all
    };
};

// hkContainerTempAllocator::s_alloc, the temp allocator instance.
extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;

struct TimerCollectorArray
{
    hkMonitorStreamAnalyzer::Node* m_data;    // 00
    int m_size;                               // 08
    int m_capacityAndFlags;                   // 0c

    void hkArray_clearAndDeallocate();
};

void TimerCollectorArray::hkArray_clearAndDeallocate()
{
    hkMonitorStreamAnalyzer::Node* elements = m_data;
    for (int index = m_size - 1; index >= 0; --index)
    {
        elements[index].~Node();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0)
    {
        hkMemoryAllocator& allocator = hkContainerTempAllocator_s_alloc;
        allocator.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkMonitorStreamAnalyzer::Node));
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141aa83c0

// @f4 0x141aa8440
// hkArray<hkMonitorStreamFrameInfo,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141aa8450 {
// src: PC_PDB_2019 0x141aa8450
class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkMonitorStreamFrameInfo
{
public:
	hkStringPtr m_name;
	char m_pad[32];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141aa8450
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x141aa8450
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_141aa8450

// @f4 0x141aa84c0
// hkArray<hkArray<hkMonitorStreamFrameInfo,hkContainerHeapAllocator>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141aa84d0 {
// src: PC_PDB_2019 0x141aa84d0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

struct FrameInfoB
{
	hkStringPtr m_str;
	char m_pad[32];

	~FrameInfoB() {}
};

template <typename T, typename A>
class hkArrayInB
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayInB()
	{
		T* pData = m_data;
		for (int i = m_size - 1; i >= 0; --i)
			pData[i].~T();
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

template <typename T, typename A>
class hkArrayOutB
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOutB();
};

// src: PC_PDB_2019 0x141aa84d0
template <typename T, typename A>
hkArrayOutB<T, A>::~hkArrayOutB()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOutB<hkArrayInB<FrameInfoB, hkContainerHeapAllocator>, hkContainerHeapAllocator>::~hkArrayOutB();
}   // namespace f4m_141aa84d0

// @f4 0x141aa85f0
// hkArrayBase<hkMonitorStreamAnalyzer::Node *>::copyFromArray   hkarray.inl:119
namespace f4m_141aa8600 {
// src: PC_PDB_2019 0x141aa8600

struct hkMemoryAllocator_141aa8600 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* bufAlloc(int32_t& reqNumBytesInOut);
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141aa8600 {
    void** m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

hkArrayBase_141aa8600* target_141aa8600(hkArrayBase_141aa8600* self, hkMemoryAllocator_141aa8600& alloc, const hkArrayBase_141aa8600& other) {
    uint32_t capFlags = self->m_capacityAndFlags;
    int32_t cap = static_cast<int32_t>(capFlags & 0x3FFFFFFFu);
    if (cap < other.m_size) {
        if (static_cast<int32_t>(capFlags) >= 0) {
            alloc.blockFree(self->m_data, cap * 8);
        }
        int32_t req = other.m_size * 8;
        self->m_data = static_cast<void**>(alloc.bufAlloc(req));
        self->m_capacityAndFlags = static_cast<uint32_t>(req / 8);
    }
    int32_t n = other.m_size;
    self->m_size = n;
    void** dst = self->m_data;
    void* const* src = other.m_data;
    for (int32_t i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return self;
}
}   // namespace f4m_141aa8600

// @f4 0x141aa86e0
// hkArray<hkMonitorStreamAnalyzer::Node,hkContainerDebugAllocator>::expandBy   hkarray.h:352
namespace f4m_141aa86f0 {
class hkMemoryAllocator;

struct hkResult
{
    hkResult() throw() {}
    int m_enum;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

extern hkMemoryAllocator hkContainerDebugAllocator_s_alloc;     // hkContainerDebugAllocator singleton

struct hkContainerHeapAllocator {};
struct hkContainerDebugAllocator {};

template <typename T>
class hkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    T* m_data;              // 0x00
    int m_size;             // 0x08
    int m_capacityAndFlags; // 0x0c
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray() throw() { this->m_data = 0; this->m_size = 0; this->m_capacityAndFlags = 0x80000000; }
    T* expandBy(int n);
};

namespace hkMonitorStreamAnalyzer
{
    struct Node
    {
        Node() throw() {}
        float m_value[12];                                  // 0x00
        unsigned int m_count[12];                           // 0x30
        hkArray<Node*, hkContainerHeapAllocator> m_children; // 0x60
        double m_absoluteStartTime;                         // 0x70
        Node* m_parent;                                     // 0x78
        const char* m_name;                                 // 0x80
        unsigned int m_userFlags;                           // 0x88
        unsigned int m_totalCallCountForChildren;           // 0x8c
        unsigned short m_type;                              // 0x90
        unsigned short m_flags;                             // 0x92
    };
}

// src: PC_PDB_2019 0x141aa86f0
template <>
hkMonitorStreamAnalyzer::Node* hkArray<hkMonitorStreamAnalyzer::Node, hkContainerDebugAllocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    this->_reserve(hkContainerDebugAllocator_s_alloc, oldSize + n);
    hkMonitorStreamAnalyzer::Node* p = this->m_data + this->m_size;
    for (int i = 0; i < n; ++i)
        new (p + i) hkMonitorStreamAnalyzer::Node();
    this->m_size += n;
    return this->m_data + oldSize;
}
}   // namespace f4m_141aa86f0

// @f4 0x141aa88a0
// hkPointerMap<char const *,unsigned int,hkContainerHeapAllocator>::get   hkpointermap.h:191
namespace f4m_141aa88b0 {
typedef unsigned __int64 hkUlong;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    bool operator==(hkResultEnum e) const { return m_enum == e; }

    hkResultEnum m_enum;
};

struct hkContainerHeapAllocator;

template<typename KEY>
struct hkMapOperations
{
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    hkResult get(KEY key, VAL* out) const;

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
};

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    // Looks key up; on success stores its value in out.
    // src: PC_PDB_2019 0x141aa88b0
    hkResult get(K key, V* out) const
    {
        hkUlong tmp;
        if (m_map.get(hkUlong(key), &tmp) == HK_SUCCESS)
        {
            *out = V(tmp);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

typedef const char* ConstCharPtr;

template hkResult hkPointerMap<ConstCharPtr, unsigned int, hkContainerHeapAllocator>::get(ConstCharPtr key, unsigned int* out) const;
}   // namespace f4m_141aa88b0

// @f4 0x141aa8900
// hkPointerMap<void const *,char const *,hkContainerHeapAllocator>::get   hkpointermap.h:191
namespace f4m_141aa8910 {
typedef unsigned __int64 hkUlong;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    bool operator==(hkResultEnum e) const { return m_enum == e; }

    hkResultEnum m_enum;
};

struct hkContainerHeapAllocator;

template<typename KEY>
struct hkMapOperations
{
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    hkResult get(KEY key, VAL* out) const;

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
};

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    // Looks key up; on success stores its value in out.
    // src: PC_PDB_2019 0x141aa8910
    hkResult get(K key, V* out) const
    {
        hkUlong tmp;
        if (m_map.get(hkUlong(key), &tmp) == HK_SUCCESS)
        {
            *out = V(tmp);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

typedef const void* ConstVoidPtr;
typedef const char* ConstCharPtr;

template hkResult hkPointerMap<ConstVoidPtr, ConstCharPtr, hkContainerHeapAllocator>::get(ConstVoidPtr key, ConstCharPtr* out) const;
}   // namespace f4m_141aa8910

// @f4 0x141aa8b30
// hkCompareInfosBySize   hkmonitorstreamanalyzer.cpp:1299
namespace f4m_141aa8b40 {
struct Record_141aa8b40 { unsigned char unknown[4]; float key; };

bool hkCompareInfosBySize_f(const Record_141aa8b40* left, const Record_141aa8b40* right)
{
    return !(left->key >= right->key);
}
}   // namespace f4m_141aa8b40

// @f4 0x141aa8b40
// `anonymous namespace'::hkMonitorStreamAnalyzer_TimerCollector::init   hkmonitorstreamanalyzer.cpp:3091
namespace f4m_141aa8b50 {
extern uint64_t hkString_strLen(uint64_t);
extern uint64_t hkMonitorStreamAnalyzer_Node_ctor(uint64_t, uint64_t, uint64_t, uint64_t);
extern void hkMonitorStreamAnalyzer_Node_dtor(uint64_t);
extern void hkMonitorStreamAnalyzer_Node_op_assign(uint64_t, uint64_t);

void hkMonitorStreamAnalyzer_TimerCollector_init(int64_t argument1,uint64_t argument2)
{
  int value1;
  uint64_t value2;
  uint8_t buffera8 [160];

  value2 = hkMonitorStreamAnalyzer_Node_ctor((uint64_t)(buffera8), (uint64_t)(0), (uint64_t)(argument2), (uint64_t)(0));
  hkMonitorStreamAnalyzer_Node_op_assign((uint64_t)(argument1), (uint64_t)(value2));
  hkMonitorStreamAnalyzer_Node_dtor((uint64_t)(buffera8));
  value1 = (int)hkString_strLen((uint64_t)(argument2));
  *(int *)(argument1 + 0x98) = value1 + 1;
  *(uint64_t *)(argument1 + 0xa0) = 0;
  *(uint32_t *)(argument1 + 0xa8) = 0;
  return;
}
}   // namespace f4m_141aa8b50

// @f4 0x141aa8c20
// hkStringMap<hkMonitorStreamAnalyzerPrintByTypeInfo *,hkContainerHeapAllocator>::isValid   hkstringmap.h:161
namespace f4m_141aa8c30 {
void hkCachedHashMap_isValid(void*, void*);

void* hkStringMap_isValid(void* apArg1, void* apArg2)
{
    hkCachedHashMap_isValid(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141aa8c30

// @f4 0x141aa8c90
// hkArray<char,hkContainerDebugAllocator>::pushBack   hkarray.h:345
namespace f4m_141aa8ca0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

struct hkContainerDebugAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerDebugAllocator::s_alloc
extern hkContainerDebugAllocator::Allocator hkContainerDebugAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerDebugAllocator::get(const void*)
{
    return hkContainerDebugAllocator_s_alloc;
}


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141aa8ca0
    void pushBack(const T& e)
    {
        this->_pushBack(Allocator::get(this), e);
    }
};

template void hkArray<char, hkContainerDebugAllocator>::pushBack(char const& e);
}   // namespace f4m_141aa8ca0

// @f4 0x141aa8ce0
// hkArray<hkMonitorStreamAnalyzer::Node *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141aa8cf0 {
// hkArray_pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArray_pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack(const uint64_t& t);
}   // namespace f4m_141aa8cf0

// @f4 0x141aa8d40
// hkArray<hkMonitorStreamColorTable::ColorPair,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141aa8d50 {
struct DestEntry_141aa7930;
class Object_141aaae70;
struct SourceEntry_141aa7930;

struct Object_141aa8d50
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct EntryArray_141aa8d50
{
    Object_141aa8d50* data;
    int32_t size;
    uint32_t capacityBits;
};

extern Object_141aaae70 hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);
void hkStringPtr_ctor_4(DestEntry_141aa7930*,const SourceEntry_141aa7930*);

void hkArray_pushBack_2(EntryArray_141aa8d50* array, const Object_141aa8d50* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x10);

    Object_141aa8d50* slot = &array->data[array->size];
    if (slot != 0)
    {
        hkStringPtr_ctor_4((DestEntry_141aa7930*)slot, (const SourceEntry_141aa7930*)entry);
        slot->unk08 = entry->unk08;
    }

    ++array->size;
}
}   // namespace f4m_141aa8d50

// @f4 0x141aa8db0
// hkArray<hkMonitorStream::TimerCommand,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141aa8dc0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void pushBack(const T& e);
    void pushBackImpl(const T& e) {
        if (this->m_size == this->getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        ::new (static_cast<void*>(this->m_data + this->m_size)) T(e);
        this->m_size++;
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkMonitorStream { public: struct TimerCommand { const char* m_commandAndMonitor; uint64_t m_time; }; };

// src: PC_PDB_2019 0x141aa8dc0
template <>
void hkArray<hkMonitorStream::TimerCommand, hkContainerHeapAllocator>::pushBack(const hkMonitorStream::TimerCommand& e) {
    pushBackImpl(e);
}
}   // namespace f4m_141aa8dc0

// @f4 0x141aa8e30
// hkArray<char,hkContainerDebugAllocator>::reserve   hkarray.h:346
namespace f4m_141aa8e40 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerDebugAllocator_s_alloc;
struct Alloc_141aa8e40 {
    static hkMemoryAllocator& get() { return hkContainerDebugAllocator_s_alloc; }
};
struct Elem_141aa8e40 {
    uint8_t unk00[1];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x141aa8e40
template <>
hkResult hkArray<Elem_141aa8e40, Alloc_141aa8e40>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_141aa8e40::get(), this, newCap, static_cast<int>(sizeof(Elem_141aa8e40)));
    }
    return hkResult(0);
}
}   // namespace f4m_141aa8e40

// @f4 0x141aa8e90
// hkArray<hkMonitorStreamAnalyzerPrintByTypeInfo *,hkContainerTempAllocator>::reserve   hkarray.h:346
namespace f4m_141aa8ea0 {
class hkMemoryAllocator;
extern char hkContainerTempAllocator_s_alloc[];   // hkContainerTempAllocator::s_alloc
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqCapacity, int sizeElem);
};
struct hkContainerTempAllocator {
    static hkMemoryAllocator& get() { return *reinterpret_cast<hkMemoryAllocator*>(hkContainerTempAllocator_s_alloc); }
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int size);
};
struct hkMonitorStreamAnalyzerPrintByTypeInfo;

// src: PC_PDB_2019 0x141aa8ea0
template <>
hkResult hkArray<hkMonitorStreamAnalyzerPrintByTypeInfo*, hkContainerTempAllocator>::reserve(int n) {
    const int capacity = this->getCapacity();
    if (capacity < n) {
        int cap2 = 2 * capacity;
        int newSize = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(hkContainerTempAllocator::get(), this, newSize, sizeof(hkMonitorStreamAnalyzerPrintByTypeInfo*));
    }
    return HK_SUCCESS;
}
}   // namespace f4m_141aa8ea0

// @f4 0x141aa8ef0
// hkArray<hkMonitorStreamAnalyzer::Node *,hkContainerHeapAllocator>::reserveExactly   hkarray.h:347
namespace f4m_141aa8f00 {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkContainerHeapAllocator;

enum hkResultEnum
{
    HK_SUCCESS
};

struct hkResult
{
    hkResult(hkResultEnum result) : m_enum(result) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    hkResult reserveExactly(int size);
};

class hkMonitorStreamAnalyzer { public: struct Node; };

// src: PC_PDB_2019 0x141aa8f00
template <>
hkResult hkArray<hkMonitorStreamAnalyzer::Node*, hkContainerHeapAllocator>::reserveExactly(int size)
{
    const int capacityMask = 0x3fffffff;
    if ((m_capacityAndFlags & capacityMask) < size)
        return hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, size, sizeof(hkMonitorStreamAnalyzer::Node*));
    return HK_SUCCESS;
}
}   // namespace f4m_141aa8f00

// @f4 0x141aa8f40
// `anonymous namespace'::Indenter::right   hkmonitorstreamanalyzer.cpp:1889
namespace f4m_141aa8f50 {
extern unsigned char hkContainerDebugAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserveMore(__int64, __int64, int);

static __forceinline void Help_1(__int64& v1043, __int64 v1004, __int64& v1044)
{
    auto t3 = *(int*)((char*)(v1004) + 8);
    v1043 = (__int64)(t3);
    v1044 = (__int64)(v1043 + (__int64)(*(__int64*)((char*)(v1004))));
    *(unsigned char*)((char*)(v1044)) = (unsigned char)((unsigned char)0);
}

static __forceinline void Help_2(__int64 v1004, __int64& v1024)
{
    __int64 v1023;
    auto t2 = *(__int64*)((char*)(v1004));
    v1023 = (__int64)(*(int*)((char*)(v1004) + 8));
    v1024 = (__int64)(v1023 + (__int64)(t2));
}

__int64 Indenter_right(__int64 a0)
{
    unsigned int v1006;
    unsigned int v1005;

    __int64 v1008;
    unsigned int v1009;

    __int64 v1024;
    unsigned int v1026;
    unsigned int v1025;
    __int64 v1027;
    unsigned int v1028;

    __int64 v1044;
    __int64 v1004;
    {
        __int64 a0_in1 = a0;
        __int64& v1004_in1 = v1004;
        unsigned int& v1005_in1 = v1005;
        v1004_in1 = (__int64)((__int64)(a0_in1));
        *(unsigned char*)((char*)(*(__int64*)((char*)((__int64)(a0_in1)))) + (__int64)(*(int*)((char*)((__int64)(a0_in1)) + 8)) - 1) = (unsigned char)((unsigned char)32);
        v1005_in1 = (unsigned int)(*(int*)((char*)((__int64)(a0_in1)) + 12));
    }
    v1006 = (unsigned int)(v1005 & (int)1073741823);
    if ((int)*(int*)((signed char*)((__int64)(a0)) + 8) == (int)(v1006)) {
        __int64 v1007;
        v1007 = (__int64)((__int64)(a0));
        v1008 = (__int64)((__int64)hkContainerDebugAllocator_s_alloc);
        v1009 = (unsigned int)((int)1);
        hkArrayUtil_reserveMore((__int64)(v1008), (__int64)(v1007), (int)((int)(v1009)));
    }
    {
        __int64 v1004_in1 = v1004;
        __int64& v1024_in1 = v1024;
        __int64 v1023;
        v1023 = (__int64)(*(int*)((char*)(v1004_in1) + 8));
        auto t2 = *(__int64*)((char*)(v1004_in1));
        v1024_in1 = (__int64)(v1023 + (__int64)(t2));
        *(unsigned char*)((char*)(v1024)) = (unsigned char)((unsigned char)32);
    }
    *(int*)((char*)(v1004) + 8) += (unsigned int)1;
    auto t1 = *(int*)((char*)(v1004) + 12);
    v1025 = (unsigned int)(t1);
    v1026 = (unsigned int)(v1025 & (unsigned int)1073741823);
    if ((int)*(int*)((char*)(v1004) + 8) == (int)(v1026)) {
        __int64 v1029;
        v1027 = (__int64)((__int64)hkContainerDebugAllocator_s_alloc);
        v1028 = (unsigned int)((int)1);
        v1029 = (__int64)(v1004);
        hkArrayUtil_reserveMore((__int64)(v1027), (__int64)(v1029), (int)((int)(v1028)));
    }
    __int64 v1043;
    Help_1(v1043, v1004, v1044);
    *(int*)(8 + (char*)(v1004)) += (int)1;
    return (__int64)(v1044);
}
}   // namespace f4m_141aa8f50

// @f4 0x141aa8fc0
// hkArray<char,hkContainerDebugAllocator>::setSize   hkarray.h:348
namespace f4m_141aa8fd0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerDebugAllocator_s_alloc;
struct Alloc_141aa8fd0 {
    static hkMemoryAllocator& get() { return hkContainerDebugAllocator_s_alloc; }
};
struct Elem_141aa8fd0 {
    uint8_t unk00[1];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141aa8fd0
template <>
void hkArray<Elem_141aa8fd0, Alloc_141aa8fd0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141aa8fd0::get(), this, newCap, static_cast<int>(sizeof(Elem_141aa8fd0)));
    }
    m_size = n;
}
}   // namespace f4m_141aa8fd0

// @f4 0x141aa9020
// hkArray<hkMonitorStreamAnalyzer::Node *,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141aa9030 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141aa9030 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_141aa9030 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141aa9030
template <>
void hkArray<Elem_141aa9030, Alloc_141aa9030>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141aa9030::get(), this, newCap, static_cast<int>(sizeof(Elem_141aa9030)));
    }
    m_size = n;
}
}   // namespace f4m_141aa9030

// @f4 0x141aa9080
// hkArray<hkMonitorStream::TimerCommand,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141aa9090 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141aa9090 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_141aa9090 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141aa9090
template <>
void hkArray<Elem_141aa9090, Alloc_141aa9090>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141aa9090::get(), this, newCap, static_cast<int>(sizeof(Elem_141aa9090)));
    }
    m_size = n;
}
}   // namespace f4m_141aa9090
