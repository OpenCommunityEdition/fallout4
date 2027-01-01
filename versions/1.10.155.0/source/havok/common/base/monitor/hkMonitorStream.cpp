#include "havok/source/common/base/monitor/hkmonitorstream.h"
#include "havok/source/common/base/thread/thread/hkthreadlocaldata.h"

hkThreadLocalData<hkMonitorStream *> hkMonitorStream__m_instance;

void hkMonitorStream::reset() {
    m_end = m_start;
}
