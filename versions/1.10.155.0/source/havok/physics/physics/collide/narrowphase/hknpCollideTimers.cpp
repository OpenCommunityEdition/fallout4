#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/monitor/hkmonitorstream.h"
#include "havok/source/physics/physics/collide/narrowphase/hknpcollidetimers.h"

void hknpCollideTimers::exportTimers(hkMonitorStream *apMonitorStream) {
    if (m_enabled) {
        m_cvxCvxTimers.exportTimers(apMonitorStream);
        m_sdfTimers.exportTimers(apMonitorStream);
        m_cvxCompositeTimers.exportTimers(apMonitorStream);
        m_compositeCompositeTimers.exportTimers(apMonitorStream);
    }
}
