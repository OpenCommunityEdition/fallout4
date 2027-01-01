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
