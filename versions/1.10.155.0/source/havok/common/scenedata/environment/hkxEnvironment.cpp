#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/scenedata/environment/hkxenvironment.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkxEnvironment::hkxEnvironment() {}

hkxEnvironment::hkxEnvironment(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : hkReferencedObject(aFinishLoadedObjectFlag),
                               m_variables(aFinishLoadedObjectFlag) {}

int hkxEnvironment::getNumVariables() const {
    return m_variables.getSize();
}
