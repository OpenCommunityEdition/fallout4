#include "havok/common/visualize/hkprocessfactory.h"
#include "havok/common/visualize/process/hkstatisticsprocess.h"
#include "havok/source/common/base/object/hksingleton.h"

void hkStatisticsProcess::registerProcess() {
    m_tag = hkSingleton<hkProcessFactory>::s_instance->registerProcess("Statistics", create);
}

hkStatisticsProcess::~hkStatisticsProcess() {}
