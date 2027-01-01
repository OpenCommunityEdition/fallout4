#include "havok/behavior/utilities/visualdebugger/server/hkbbehaviorserver.h"
#include "havok/behavior/utilities/visualdebugger/viewer/hkbaabbviewer.h"
#include "havok/behavior/utilities/visualdebugger/viewer/hkbbonenameviewer.h"
#include "havok/behavior/utilities/visualdebugger/viewer/hkbcharacterviewer.h"
#include "havok/behavior/utilities/visualdebugger/viewer/hkbdockingviewer.h"
#include "havok/behavior/utilities/visualdebugger/viewer/hkbextractedmotionviewer.h"
#include "havok/behavior/utilities/visualdebugger/viewer/hkblocalframeviewer.h"
#include "havok/behavior/utilities/visualdebugger/viewer/hkblookatikviewer.h"
#include "havok/behavior/utilities/visualdebugger/viewer/hkbmodelvectorviewer.h"
#include "havok/behavior/utilities/visualdebugger/viewer/hkbparametricmotiongeneratorviewer.h"
#include "havok/behavior/utilities/visualdebugger/viewer/hkbposeviewer.h"
#include "havok/behavior/utilities/visualdebugger/viewer/hkbskeletonviewer.h"
#include "havok/behavior/utilities/visualdebugger/viewer/hkbworldfrommodelviewer.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/visualize/hkvisualdebugger.h"
#include "havok/source/behavior/behavior/world/hkbworld.h"
#include "havok/source/behavior/utilities/utils/hkbassetloader.h"
#include "havok/source/behavior/utilities/visualdebugger/hkbbehaviorcontext.h"
#include "havok/source/behavior/utilities/visualdebugger/viewer/hkbfootikviewer.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hkbBehaviorContext::registerAllBehaviorViewers() {
    hkbBehaviorServer::registerProcess();
    hkbCharacterViewer::registerViewer();
    hkbFootIkViewer::registerViewer();
    hkbLookAtIkViewer::registerViewer();
    hkbLocalFrameViewer::registerViewer();
    hkbModelVectorViewer::registerViewer();
    hkbPoseViewer::registerViewer();
    hkbExtractedMotionViewer::registerViewer();
    hkbSkeletonViewer::registerViewer();
    hkbBoneNameViewer::registerViewer();
    hkbWorldFromModelViewer::registerViewer();
    hkbDockingViewer::registerViewer();
    hkbAabbViewer::registerViewer();
    hkbParametricMotionGeneratorViewer::registerViewer();
}

void hkbBehaviorContext::addDefaultViewers(hkVisualDebugger *apVisualDebugger) {
    apVisualDebugger->addRequiredProcess("RemoteObject");
    apVisualDebugger->addDefaultProcess("RemoteObject");
    apVisualDebugger->addDefaultProcess("BehaviorServer");
    apVisualDebugger->addDefaultProcess("Behavior Characters");
    apVisualDebugger->addDefaultProcess("Scene Data");
}

const char *hkbBehaviorContext::getType() {
    return "Behavior";
}

void hkbBehaviorContext::addWorld(hkbWorld *apHkbWorld) {
    m_worlds.pushBack(apHkbWorld);
    apHkbWorld->addListener(this);
    for (int i = 0; i < apHkbWorld->getCharacters().getSize(); ++i)
        characterAddedCallback(apHkbWorld->getCharacters()[i]);
    for (int j = 0; j < m_listeners.getSize(); ++j)
        m_listeners[j]->worldAddedCallback(apHkbWorld);
}

const hkArray<hkbWorld *, hkContainerHeapAllocator> &hkbBehaviorContext::getWorlds() const {
    return m_worlds;
}

hkbAssetLoader *hkbBehaviorContext::getAssetLoader() {
    return m_assetLoader;
}

void hkbBehaviorContext::worldDeletedCallback(hkbWorld *apHkbWorld) {
    removeWorld(apHkbWorld);
}

void hkbBehaviorContext::addWorldListener(hkbBehaviorContextWorldListener *apHkbBehaviorContextWorldListener) {
    m_listeners.pushBack(apHkbBehaviorContextWorldListener);
}
