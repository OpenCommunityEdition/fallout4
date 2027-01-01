#include "havok/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkMonitorStreamStringMapClass;
extern hkClass hkMonitorStreamStringMapStringMapClass;
extern hkClass hkMonitorStreamFrameInfoClass;
extern hkClass hkMonitorStreamColorTableClass;
extern hkClass hkMonitorStreamColorTableColorPairClass;

const hkClass &hkMonitorStreamColorTable::ColorPair::staticClass() {
    return hkMonitorStreamColorTableColorPairClass;
}

const hkClass &hkMonitorStreamColorTable::staticClass() {
    return hkMonitorStreamColorTableClass;
}

const hkClass &hkMonitorStreamFrameInfo::staticClass() {
    return hkMonitorStreamFrameInfoClass;
}

const hkClass &hkMonitorStreamStringMap::StringMap::staticClass() {
    return hkMonitorStreamStringMapStringMapClass;
}

const hkClass &hkMonitorStreamStringMap::staticClass() {
    return hkMonitorStreamStringMapClass;
}
