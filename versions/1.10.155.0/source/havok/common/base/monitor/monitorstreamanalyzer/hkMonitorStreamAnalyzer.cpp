#include "havok/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h"
#include "havok/common/serialize/tagfile/xml/hkxmltagfilewriter.local.h"
#include "havok/source/common/base/container/array/hkarray.h"

char *hkMonitorStreamAnalyzer::getStreamBegin() {
    if (m_data.getSize() == 0)
        return 0;
    return const_cast<char *>(&m_data[0]);
}

namespace {

const char *Indenter::get() const {
    return &m_array[0];
}

}  // namespace

void hkMonitorStreamAnalyzer::checkAllThreadsCapturedSameNumFrames() const {}

int hkMonitorStreamAnalyzer::ThreadDrawInput::computePerThreadHeightToFit(int aiValue, int aiValue2, int aiValue3, int aiValue4, int aiValue5) {
    return (aiValue / aiValue2 - aiValue4) / aiValue3 - aiValue5;
}
