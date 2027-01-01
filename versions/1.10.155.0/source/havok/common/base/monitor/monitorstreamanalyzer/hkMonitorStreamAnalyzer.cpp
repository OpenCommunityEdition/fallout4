#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h"
#include "havok/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.local.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/tagfile/xml/hkxmltagfilewriter.local.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/monitor/hkmonitorstream.h"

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
