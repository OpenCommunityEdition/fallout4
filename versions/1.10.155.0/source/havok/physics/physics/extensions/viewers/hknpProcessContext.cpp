#include "havok/common/visualize/hkprocesscontext.h"
#include "havok/common/visualize/hkprocessfactory.h"
#include "havok/common/visualize/hkvisualdebugger.h"
#include "havok/physics/physics/extensions/viewers/bodyid/hknpbodyidviewer.h"
#include "havok/physics/physics/extensions/viewers/boundingradius/hknpboundingradiusviewer.h"
#include "havok/physics/physics/extensions/viewers/broadphase/hknpbroadphaseviewer.h"
#include "havok/physics/physics/extensions/viewers/cell/hknpcellviewer.h"
#include "havok/physics/physics/extensions/viewers/collisionskin/hknpcollisionskinviewer.h"
#include "havok/physics/physics/extensions/viewers/constraint/hknpconstraintviewer.h"
#include "havok/physics/physics/extensions/viewers/deactivation/hknpdeactivationviewer.h"
#include "havok/physics/physics/extensions/viewers/hknpprocesscontext.h"
#include "havok/physics/physics/extensions/viewers/hknpviewercolorscheme.h"
#include "havok/physics/physics/extensions/viewers/manifold/hknpmanifoldviewer.h"
#include "havok/physics/physics/extensions/viewers/massproperties/hknpmasspropertiesviewer.h"
#include "havok/physics/physics/extensions/viewers/motionid/hknpmotionidviewer.h"
#include "havok/physics/physics/extensions/viewers/motiontrail/hknpmotiontrailviewer.h"
#include "havok/physics/physics/extensions/viewers/shape/hknpshapeviewer.h"
#include "havok/physics/physics/extensions/viewers/vehicle/hknpvehicleviewer.h"
#include "havok/physics/physics/extensions/viewers/weldingtriangle/hknpweldingtriangleviewer.h"
#include "havok/physics/physics/extensions/viewers/worldsnapshot/hknpworldsnapshotviewer.h"
#include "havok/source/common/base/object/hksingleton.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"

void hknpProcessContext::registerAllProcesses() {
    hkProcessFactory *pS_instance = hkSingleton<hkProcessFactory>::s_instance;
    hknpBodyIdViewer::registerViewer(*pS_instance);
    hknpMotionIdViewer::registerViewer(*pS_instance);
    hknpShapeViewer::registerViewer(*pS_instance);
    hknpMassPropertiesViewer::registerViewer(*pS_instance);
    hknpConstraintViewer::registerViewer(*pS_instance);
    hknpBroadPhaseViewer::registerViewer(*pS_instance);
    hknpCellViewer::registerViewer(*pS_instance);
    hknpDeactivationViewer::registerViewer(*pS_instance);
    hknpManifoldViewer::registerViewer(*pS_instance);
    hknpWeldingTriangleViewer::registerViewer(*pS_instance);
    hknpMotionTrailViewer::registerViewer(*pS_instance);
    hknpBoundingRadiusViewer::registerViewer(*pS_instance);
    hknpCollisionSkinViewer::registerViewer(*pS_instance);
    hknpVehicleViewer::registerViewer(*pS_instance);
    hknpWorldSnapshotViewer::registerViewer(*pS_instance);
}

void hknpProcessContext::setOwner(hkVisualDebugger *apVisualDebugger) {
    m_owner = apVisualDebugger;
}

void hknpProcessContext::addForInspection(hknpWorld *apHknpWorld) {}

void hknpProcessContext::removeFromInspection(hknpWorld *apHknpWorld) {}

void hknpProcessContext::onWorldDestroyedSignal(hknpWorld *apHknpWorld) {
    removeWorld(apHknpWorld);
}

void hknpProcessContext::setColorScheme(hknpViewerColorScheme *apHknpViewerColorScheme) {
    if (apHknpViewerColorScheme)
        m_colorScheme = apHknpViewerColorScheme;
    else
        m_colorScheme = &m_defaultColorScheme;
}
