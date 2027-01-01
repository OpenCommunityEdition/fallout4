#include "havok/common/visualize/hkprocessfactory.h"
#include "havok/common/visualize/process/hkinspectprocess.h"
#include "havok/source/common/base/object/hksingleton.h"

extern unsigned char _inspectProcess_cmds[5];

void hkInspectProcess::registerProcess() {
    m_tag = hkSingleton<hkProcessFactory>::s_instance->registerProcess("ObjectInspection", create);
}

void hkInspectProcess::getConsumableCommands(unsigned char *&arValue, int &arValue2) {
    arValue = &_inspectProcess_cmds[0];
    arValue2 = 5;
}
