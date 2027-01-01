#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/project/hkbprojectdata.h"
#include "havok/source/behavior/behavior/project/hkbprojectstringdata.h"

void hkbProjectData::setStringData(hkbProjectStringData *apHkbProjectStringData) {
    m_stringData = apHkbProjectStringData;
}

hkbProjectData::hkbProjectData(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : hkReferencedObject(aFinishLoadedObjectFlag),
                               m_stringData(aFinishLoadedObjectFlag) {}
