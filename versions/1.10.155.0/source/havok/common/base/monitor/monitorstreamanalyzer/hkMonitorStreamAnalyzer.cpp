#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h"
#include "havok/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.local.h"
#include "havok/common/base/system/io/ostream/hkostream.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"
#include "havok/common/base/types/color/hkcolor.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/tagfile/xml/hkxmltagfilewriter.local.h"
#include "havok/source/animation/animation/playback/multithreaded/sampleandcombine/hkaanimationsampleandcombinejobs.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/monitor/hkmonitorstream.h"
#include "havok/source/common/base/types/hkbasetypes.h"

hkMonitorStreamAnalyzer::Node *findChildNode(hkMonitorStreamAnalyzer::Node *, double, int);
namespace hkString { int strLen(const char *); }

hkMonitorStreamStringMap::hkMonitorStreamStringMap() {}

hkMonitorStreamStringMap::hkMonitorStreamStringMap(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : m_map(aFinishLoadedObjectFlag) {}

hkMonitorStreamStringMap::StringMap::StringMap() {}

hkMonitorStreamStringMap::StringMap::StringMap(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : m_string(aFinishLoadedObjectFlag) {}

char *hkMonitorStreamAnalyzer::getStreamBegin() {
    if (m_data.getSize() == 0)
        return 0;
    return const_cast<char *>(&m_data[0]);
}

hkMonitorStreamAnalyzer::hkMonitorStreamAnalyzer(int aiValue, int aiValue2, int aiValue3) {
    g_lastFrameTime = 16666.6f;
    if ((m_data.getCapacityAndFlags() & 0x3FFFFFFF) < aiValue)
        hkArrayUtil::_reserve(hkContainerDebugAllocator::s_alloc, &m_data,
            aiValue < (m_data.getCapacityAndFlags() & 0x3FFFFFFF) + (m_data.getCapacityAndFlags() & 0x3FFFFFFF) ?
            (m_data.getCapacityAndFlags() & 0x3FFFFFFF) + (m_data.getCapacityAndFlags() & 0x3FFFFFFF) : aiValue, 1);
    m_nodeIdForFrameOverview = "Physics 2012";
    resetNumThreads(aiValue2, aiValue3);
}

void hkMonitorStreamAnalyzer::Node::setTimers(const hkMonitorStreamFrameInfo &arMonitorStreamFrameInfo,
                                              const hkMonitorStream::MultiTimerCommand &arMultiTimerCommand) {
    int iIndexOfTimer0 = arMonitorStreamFrameInfo.m_indexOfTimer0;
    if (iIndexOfTimer0 >= 0 && iIndexOfTimer0 <= 11) {
        m_value[iIndexOfTimer0] =
            static_cast<float>(arMultiTimerCommand.m_timerCommand.m_time0) * arMonitorStreamFrameInfo.m_timerFactor0 + m_value[iIndexOfTimer0];
        m_count[iIndexOfTimer0] += arMultiTimerCommand.m_callCount;
    }
    int iIndexOfTimer1 = arMonitorStreamFrameInfo.m_indexOfTimer1;
    if (iIndexOfTimer1 >= 0 && iIndexOfTimer1 <= 11) {
        m_value[iIndexOfTimer1] =
            static_cast<float>(arMultiTimerCommand.m_timerCommand.m_time1) * arMonitorStreamFrameInfo.m_timerFactor1 + m_value[iIndexOfTimer1];
        m_count[iIndexOfTimer1] += arMultiTimerCommand.m_callCount;
    }
}

int hkMonitorStreamAnalyzer::findMaxTimerNameIndent(hkMonitorStreamAnalyzer::Node *node, int recursionDepth, int spacing,
    bool displayPartialTree) {
    int ret = hkString::strLen(node->m_name) + recursionDepth * spacing + 8;
    if (!displayPartialTree || node->m_userFlags & 1) {
        for (int i = 0; i < node->m_children.getSize(); ++i) {
            int indent = findMaxTimerNameIndent(node->m_children[i], recursionDepth + 1, spacing, displayPartialTree);
            if (indent > ret)
                ret = indent;
        }
    }
    return ret;
}

void hkMonitorStreamAnalyzer::traverseCompleteTreeToFindTotalCallCounts(hkMonitorStreamAnalyzer::Node *node, unsigned int numFields) {
    node->m_totalCallCountForChildren = 0;
    if (!node->m_children.getSize()) {
        for (unsigned int i = 0; i < numFields; ++i)
            node->m_totalCallCountForChildren += node->m_count[i];
    } else {
        for (int j = 0; j < node->m_children.getSize(); ++j) {
            traverseCompleteTreeToFindTotalCallCounts(node->m_children[j], numFields);
            node->m_totalCallCountForChildren += node->m_children[j]->m_totalCallCountForChildren;
        }
    }
}

void hkMonitorStreamAnalyzer::showCombinedThreadSummaryForSingleFrame(hkMonitorStreamAnalyzer::Node *node, int numThreads, int numSpus,
    hkOstream &os, hkMonitorStreamAnalyzer::CombinedThreadSummaryOptions &options) {
    options.m_indentationToFirstTimerValue = findMaxTimerNameIndent(node, 0, options.m_tabSpacingForTimerNames,
        options.m_displayPartialTree);
    hkArray<char, hkContainerHeapAllocator> textLine;
    hkOstream lineOs(textLine);
    lineOs.printf("Timer Name");
    if (numThreads > 1 || numSpus > 0) {
        for (int i = 0; i < numThreads; ++i) {
            if (options.m_useTabsNotSpacesForColumns) {
                lineOs << '\t';
            } else {
                int spaces = options.m_timerColumnWidth * i - textLine.getSize() + options.m_indentationToFirstTimerValue;
                if (spaces > 0) {
                    unsigned __int64 j = static_cast<unsigned int>(spaces);
                    do {
                        lineOs << ' ';
                    } while (--j);
                }
            }
            lineOs.printf("Thread %d", i);
        }
        for (int k = 0; k < numSpus; ++k) {
            if (options.m_useTabsNotSpacesForColumns) {
                lineOs << '\t';
            } else {
                int iValue = (k + numThreads) * options.m_timerColumnWidth - textLine.getSize() + options.m_indentationToFirstTimerValue;
                if (iValue > 0) {
                    unsigned __int64 l = static_cast<unsigned int>(iValue);
                    do {
                        lineOs << ' ';
                    } while (--l);
                }
            }
            lineOs.printf("Spu %d", k);
        }
    }
    os << textLine.begin();
    os.printf("\n\n");
    showCombinedThreadSummaryRec(os, node, 0, numThreads, numSpus, options);
}

hkMonitorStreamAnalyzerPrintByTypeInfo::hkMonitorStreamAnalyzerPrintByTypeInfo() : m_this(0, 0,
                                                                               hkMonitorStreamAnalyzer::Node::NODE_TYPE_TIMER) {}

bool hkMonitorStreamAnalyzerPrintByTypeInfo::operator<(const hkMonitorStreamAnalyzerPrintByTypeInfo &arMonitorStreamAnalyzerPrintByTypeInfo) const {
    return m_this.m_value[1] < arMonitorStreamAnalyzerPrintByTypeInfo.m_this.m_value[1];
}

bool hkCompareInfosBySize(const hkMonitorStreamAnalyzerPrintByTypeInfo *apMonitorStreamAnalyzerPrintByTypeInfo,
                          const hkMonitorStreamAnalyzerPrintByTypeInfo *apMonitorStreamAnalyzerPrintByTypeInfo2) {
    return apMonitorStreamAnalyzerPrintByTypeInfo->m_this.m_value[1] < apMonitorStreamAnalyzerPrintByTypeInfo2->m_this.m_value[1];
}

namespace {

Indenter::Indenter() {
    hkArrayUtil::_reserve(hkContainerDebugAllocator::s_alloc, this, 64, 1);
    m_array.pushBack(0);
}

const char *Indenter::get() const {
    return &m_array[0];
}

void Indenter::right() {
    m_array[m_array.getSize() + -1] = 32;
    m_array.pushBack(32);
    m_array.pushBack(0);
}

}  // namespace

hkMonitorStreamAnalyzer::Node *findChildNode(hkMonitorStreamAnalyzer::Node *currentNode, double sampleTime, int absoluteTimeIndex) {
    int lo = 0;
    int hi = currentNode->m_children.getSize();
    while (hi - lo > 2) {
        int mid = hi + lo >> 1;
        hkMonitorStreamAnalyzer::Node *child = currentNode->m_children[mid];
        if (child->m_type.val() == 2)
            break;
        if (sampleTime < child->m_absoluteStartTime)
            hi = mid;
        else
            lo = mid;
    }
    for (int i = lo; i < hi; ++i) {
        hkMonitorStreamAnalyzer::Node *pNode = currentNode->m_children[i];
        if (pNode->m_type.val() == 2)
            continue;
        if (sampleTime <= pNode->m_absoluteStartTime + pNode->m_value[absoluteTimeIndex])
            return sampleTime >= pNode->m_absoluteStartTime ? pNode : 0;
    }
    return 0;
}

hkMonitorStreamAnalyzer::Node *getNodeAtSample(hkMonitorStreamAnalyzer::Node *currentNode, hkMonitorStreamAnalyzer::Node *lastHit,
    double sampleTime, int absoluteTimeIndex) {
    if (lastHit) {
        if (lastHit->m_value[absoluteTimeIndex] + lastHit->m_absoluteStartTime >= sampleTime)
            currentNode = lastHit;
    }
    while (currentNode) {
        hkMonitorStreamAnalyzer::Node *child = findChildNode(currentNode, sampleTime, absoluteTimeIndex);
        if (!child)
            break;
        currentNode = child;
    }
    return currentNode;
}

void hkMonitorStreamColorTable::setupDefaultColorTable() {
    addColor("Physics 2012", hkColor::GREY25);
    addColor("NarrowPhase", hkColor::CORNFLOWERBLUE);
    addColor("Broadphase", hkColor::BLUE);
    addColor("3AxisSweep", hkColor::MIDNIGHTBLUE);
    addColor("WaitForExport", hkColor::DARKSLATEBLUE);
    addColor("SplitIsle", hkColor::BROWN);
    addColor("PostCollide", hkColor::BEIGE);
    addColor("Maintenance", hkColor::YELLOW);
    addColor("InterIsland", hkColor::YELLOW);
    addColor("PendingOps", hkColor::YELLOW);
    addColor("ConstraintCallbacks", hkColor::YELLOW);
    addColor("SingleObj", hkColor::TAN);
    addColor("TOIs", hkColor::GOLD);
    addColor("PostSimCB", hkColor::WHEAT);
    addColor("Integrate", hkColor::GREEN);
    addColor("Actions", hkColor::SPRINGGREEN);
    addColor("SetupJobs", hkColor::LIMEGREEN);
    addColor("BuildJacTask", hkColor::SEAGREEN);
    addColor("BuildAccumulators", hkColor::OLIVE);
    addColor("BuildJacobians", hkColor::FORESTGREEN);
    addColor("Solver", hkColor::PALEGREEN);
    addColor("Solve", hkColor::PALEGREEN);
    addColor("IntegrateMotions", hkColor::LIGHTGREEN);
    addColor("SolverExport", hkColor::DARKSEAGREEN);
    addColor("GetNextJob", hkColor::DARKRED);
    addColor("GetNextTask", hkColor::DARKRED);
    addColor("FinishJob", hkColor::DARKRED);
    addColor("FinishTask", hkColor::DARKRED);
    addColor("FinishJobAndGetNext", hkColor::DARKRED);
    addColor("FinishTaskAndGetNext", hkColor::DARKRED);
    addColor("WaitForSignal", hkColor::MAROON);
    addColor("WaitForTasks", hkColor::MAROON);
    addColor("LockQueue", hkColor::RED);
    addColor("CriticalLock", hkColor::CRIMSON);
    addColor("hkSpuMoppRaycastQuery", hkColor::MEDIUMPURPLE);
    addColor("VehicleManager", hkColor::PALEGOLDENROD);
    addColor("Vehicle", hkColor::WHEAT);
    addColor("VehicleJob", hkColor::DARKKHAKI);
    addColor("ApplyVehicleForces", hkColor::KHAKI);
    addColor("Physics", 4294947584);
    addColor("PreCollide", hkColor::BEIGE);
    addColor("DispatchCommands", hkColor::GOLD);
    addColor("PostCollideEvent", hkColor::WHEAT);
    addColor("BroadPhase", hkColor::BLUE);
    addColor("NarrowPhase", hkColor::CORNFLOWERBLUE);
    addColor("2ndRoundNarrowPhase", hkColor::CORNFLOWERBLUE);
    addColor("PrepareConstraints", hkColor::LIMEGREEN);
    addColor("BuildConstraintJacobians", hkColor::LIMEGREEN);
    addColor("PreSolve", hkColor::OLIVE);
    addColor("Solve", hkColor::PALEGREEN);
    addColor("SolveConstraints", hkColor::LIGHTGREEN);
    addColor("SubIntegrate", hkColor::LIMEGREEN);
    addColor("UpdateBodies", hkColor::DARKSEAGREEN);
    addColor("PostSolve", hkColor::OLIVE);
    addColor("PostSimulateEvent", hkColor::WHEAT);
    addColor("WaitForMainThread", hkColor::DARKRED);
    addColor("WaitForWorkerThreads", hkColor::DARKRED);
    addColor("WaitForOtherTasks", hkColor::DARKRED);
    addColor("ReleaseSemaphore", hkColor::MEDIUMPURPLE);
    addColor("ReleaseSemaphore_1", hkColor::MEDIUMPURPLE);
    addColor("ReleaseSemaphore_2", hkColor::MEDIUMPURPLE);
    addColor("ReleaseSemaphore_3", hkColor::MEDIUMPURPLE);
    addColor("ReleaseSemaphore_4", hkColor::MEDIUMPURPLE);
    addColor("ReleaseSemaphore_5+", hkColor::MEDIUMPURPLE);
    addColor("hkaQuantizedSampleAndCombineJob", hkColor::ORCHID);
    addColor("SampleAndBlend", hkColor::MEDIUMPURPLE);
    addColor("hkaCpuSampleAnimationJob", hkColor::YELLOW);
    addColor("hkaCpuSampleAndCombineJob", hkColor::PALEGREEN);
    addColor("SpuAnim", hkColor::LIGHTBLUE);
    addColor("Cloth", hkColor::MEDIUMPURPLE);
    addColor("Simulate", hkColor::LIGHTGREEN);
    addColor("Accumulate Actions", hkColor::SPRINGGREEN);
    addColor("Collide", hkColor::DARKGREEN);
    addColor("Collide And Solve", hkColor::DARKGREEN);
    addColor("Input Conversion", hkColor::PINK);
    addColor("Output Conversion", hkColor::PINK);
    addColor("Mesh Mesh Deform", hkColor::LIGHTBLUE);
    addColor("Mesh Bone Deform", hkColor::LIGHTBLUE);
    addColor("Skin", hkColor::BLUE);
    addColor("Gather All Vertices", hkColor::YELLOW);
    addColor("Gather Some Vertices", hkColor::YELLOW);
    addColor("Copy Vertices", hkColor::YELLOW);
    addColor("Recalculate Some Normals", hkColor::ORANGE);
    addColor("Recalculate All Normals", hkColor::ORANGE);
    addColor("Update Some Vertex Frames (N)", hkColor::ORANGE);
    addColor("Update Some Vertex Frames (T)", hkColor::DARKORANGE);
    addColor("Update Some Vertex Frames (TB)", hkColor::DARKORANGE);
    addColor("Update All Vertex Frames (N)", hkColor::ORANGE);
    addColor("Update All Vertex Frames (T)", hkColor::DARKORANGE);
    addColor("Update All Vertex Frames (TB)", hkColor::DARKORANGE);
}

void hkMonitorStreamColorTable::addColor(const char *name, unsigned int color) {
    ColorPair pair(name, color);
    m_colorPairs.pushBack(pair);
}

void hkMonitorStreamAnalyzer::checkAllThreadsCapturedSameNumFrames() const {}

int hkMonitorStreamAnalyzer::ThreadDrawInput::computePerThreadHeightToFit(int aiValue, int aiValue2, int aiValue3, int aiValue4,
                                                                          int aiValue5) {
    return (aiValue / aiValue2 - aiValue4) / aiValue3 - aiValue5;
}

namespace {

void hkMonitorStreamAnalyzer_TimerCollector::init(const char *apString) {
    m_node = hkMonitorStreamAnalyzer::Node(0, apString, hkMonitorStreamAnalyzer::Node::NODE_TYPE_TIMER);
    m_stringLength = hkString::strLen(apString) + 1;
    m_startCommand = 0;
    m_depth = 0;
}

}  // namespace
