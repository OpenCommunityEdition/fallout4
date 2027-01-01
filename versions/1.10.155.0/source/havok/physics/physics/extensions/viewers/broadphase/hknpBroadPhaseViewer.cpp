#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/visualize/hkprocessfactory.h"
#include "havok/physics/physics/extensions/viewers/broadphase/hknpbroadphaseviewer.h"

void hknpBroadPhaseViewer::registerViewer(hkProcessFactory &arProcessFactory) {
    s_tag = arProcessFactory.registerProcess("NP Broad Phase", create);
}

void hknpBroadPhaseViewer::setPreviousAabbsEnabled(bool abValue) {
    m_showPreviousAabbs = abValue;
}

void hknpBroadPhaseViewer::setBufferSize(int aiValue) {
    m_bufferSize = aiValue;
}
