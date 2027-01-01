#include <xmmintrin.h>
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstringbuf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/visualize/hkprocess.h"
#include "havok/common/visualize/hkprocesscontext.h"
#include "havok/common/visualize/hkprocessfactory.h"
#include "havok/physics/physics/extensions/viewers/hknpviewer.h"
#include "havok/physics/physics/extensions/viewers/shape/hknpshapeviewer.h"
#include "havok/physics/physics/extensions/viewers/shape/hknpshapeviewer.local.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"

extern unsigned char _cmds[3];

void hknpShapeViewer::registerViewer(hkProcessFactory &arProcessFactory) {
    s_tag = arProcessFactory.registerProcess("NP Shapes", create);
    s_tagNoRadius = arProcessFactory.registerProcess("NP Shapes (low detail)", createWithoutRadius);
}

hkProcess *hknpShapeViewer::create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &arArray) {
    hknpShapeViewer *pHknpShapeViewer = new hknpShapeViewer(arArray);
    pHknpShapeViewer->m_tag = s_tag;
    pHknpShapeViewer->setConvexRadiusDisplayMode(hknpShape::CONVEX_RADIUS_DISPLAY_ROUNDED);
    return pHknpShapeViewer;
}

hkProcess *hknpShapeViewer::createWithoutRadius(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &arArray) {
    hknpShapeViewer *pHknpShapeViewer = new hknpShapeViewer(arArray);
    pHknpShapeViewer->m_tag = s_tagNoRadius;
    pHknpShapeViewer->setConvexRadiusDisplayMode(hknpShape::CONVEX_RADIUS_DISPLAY_NONE);
    return pHknpShapeViewer;
}

namespace {

void hknpShapeViewerEx::dragObject(const hkVector4f &arVector4f) {
    m_mouseSpringWorldPosition = arVector4f;
}

void hknpShapeViewerEx::releaseObject() {
    m_pickedWorld = 0;
    m_pickedBodyId = 0x7FFFFFFF;
}

}  // namespace

namespace hknpShapeViewerImpl {

void BuildDisplayGeometriesTask::getName(hkStringBuf &arStringBuf, hkStringBuf *apStringBuf) const {
    arStringBuf = "Build Shape Display Geometry";
}

void AddDisplayGroupTask::getName(hkStringBuf &arStringBuf, hkStringBuf *apStringBuf) const {
    arStringBuf = "Add Display Group";
}

void UpdateDisplayGroupsTask::getName(hkStringBuf &arStringBuf, hkStringBuf *apStringBuf) const {
    arStringBuf = "Update Display Groups";
}

}  // namespace hknpShapeViewerImpl

namespace {

void hknpShapeViewerEx::onBodyShapeChangedSignal(hknpWorld *apHknpWorld, hknpBodyId aHknpBodyId, hkRefPtr<const hknpShape> &arRefPtr) {
    refreshBody(apHknpWorld, aHknpBodyId);
}

void hknpShapeViewerEx::onBodySwitchStaticDynamicSignal(hknpWorld *apHknpWorld, hknpBodyId aHknpBodyId, bool abValue) {}

void hknpShapeViewerEx::onStaticBodyMovedSignal(hknpWorld *apHknpWorld, hknpBodyId aHknpBodyId) {}

}  // namespace

void hknpShapeViewer::worldAddedCallback(hknpWorld *apHknpWorld) {
    addWorld(apHknpWorld);
}

void hknpShapeViewer::worldRemovedCallback(hknpWorld *apHknpWorld) {
    removeWorld(apHknpWorld);
}

void hknpShapeViewer::getConsumableCommands(unsigned char *&arValue, int &arValue2) {
    if (!m_context) {
        arValue = 0;
        arValue2 = 0;
    } else {
        arValue = &_cmds[0];
        arValue2 = 3;
    }
}

void hknpShapeViewer::setConvexRadiusDisplayMode(hknpShape::ConvexRadiusDisplayMode aeConvexRadiusDisplayMode) {
    m_radiusDisplayMode = aeConvexRadiusDisplayMode;
}
