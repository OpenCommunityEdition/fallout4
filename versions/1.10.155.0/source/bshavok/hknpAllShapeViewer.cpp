#include "bshavok/hknpallshapeviewer.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/visualize/hkprocess.h"
#include "havok/common/visualize/hkprocesscontext.h"
#include "havok/common/visualize/hkprocessfactory.h"
#include "havok/physics/physics/extensions/viewers/hknpviewer.h"
#include "havok/physics/physics/extensions/viewers/shape/hknpshapeviewer.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"

void hknpAllShapeViewer::registerViewer(hkProcessFactory &arFactory) {
    iViewerTagS = arFactory.registerProcess("NP Shapes (All)", create);
    iViewerTagNoRadiusS = arFactory.registerProcess("NP Shapes (All) (low detail)", createWithoutRadius);
}

hkProcess *hknpAllShapeViewer::create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &arContextA) {
    hknpAllShapeViewer *pHknpAllShapeViewer = new hknpAllShapeViewer(arContextA);
    pHknpAllShapeViewer->m_tag = iViewerTagS;
    return pHknpAllShapeViewer;
}

hkProcess *hknpAllShapeViewer::createWithoutRadius(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &arContextA) {
    hknpAllShapeViewer *pHknpAllShapeViewer = new hknpAllShapeViewer(arContextA);
    pHknpAllShapeViewer->m_tag = iViewerTagNoRadiusS;
    pHknpAllShapeViewer->setConvexRadiusDisplayMode(hknpShape::CONVEX_RADIUS_DISPLAY_NONE);
    return pHknpAllShapeViewer;
}

hknpAllShapeViewer::hknpAllShapeViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &arContextA) :
                                       hknpShapeViewer(arContextA) {}

void hknpAllShapeViewer::onBodyCreatedSignal(hknpWorld *apHknpWorld, const hknpBodyCinfo *apHknpBodyCinfo, hknpBodyId aHknpBodyId) {
    addBody(apHknpWorld, aHknpBodyId);
}

void hknpAllShapeViewer::onBodyDestroyedSignal(hknpWorld *apWorld, hknpBodyId aBodyID) {
    removeBody(apWorld, aBodyID);
}
