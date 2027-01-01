#include "havok/behavior/utilities/visualdebugger/viewer/hkbcharacterviewer.h"
#include "havok/common/visualize/hkprocessfactory.h"
#include "havok/source/common/base/object/hksingleton.h"

void hkbCharacterViewer::registerViewer() {
    m_tag = hkSingleton<hkProcessFactory>::s_instance->registerProcess("Behavior Characters", create);
}
