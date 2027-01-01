#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/scenedata/alignscene/hkalignscenetonodeoptions.h"

hkAlignSceneToNodeOptions::hkAlignSceneToNodeOptions() {}

hkAlignSceneToNodeOptions::hkAlignSceneToNodeOptions(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) :
                                                     hkReferencedObject(aFinishLoadedObjectFlag), m_nodeName(aFinishLoadedObjectFlag) {}

const hkStringPtr &hkAlignSceneToNodeOptions::getNodeName() {
    return m_nodeName;
}

void hkAlignSceneToNodeOptions::setNodeName(const char *apString) {
    m_nodeName = apString;
}
