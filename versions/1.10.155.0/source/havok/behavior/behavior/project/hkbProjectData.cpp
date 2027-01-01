#include "havok/source/behavior/behavior/project/hkbprojectdata.h"

hkbProjectData::hkbProjectData(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : hkReferencedObject(aFinishLoadedObjectFlag),
                               m_stringData(aFinishLoadedObjectFlag) {}
