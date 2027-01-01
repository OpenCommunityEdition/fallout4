#include "havok/common/geometryutilities/mesh/memory/hkmemorymeshbody.h"

hkMemoryMeshBody::hkMemoryMeshBody(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : hkMeshBody(aFinishLoadedObjectFlag),
                                   m_transformSet(aFinishLoadedObjectFlag), m_shape(aFinishLoadedObjectFlag),
                                   m_vertexBuffers(aFinishLoadedObjectFlag), m_name(aFinishLoadedObjectFlag) {}
