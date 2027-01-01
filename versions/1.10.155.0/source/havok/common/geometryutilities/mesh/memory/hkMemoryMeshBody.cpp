#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"
#include "havok/common/geometryutilities/mesh/hkmeshvertexbuffer.h"
#include "havok/common/geometryutilities/mesh/indexedtransformset/hkindexedtransformset.h"
#include "havok/common/geometryutilities/mesh/memory/hkmemorymeshbody.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkMemoryMeshBody::hkMemoryMeshBody(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : hkMeshBody(aFinishLoadedObjectFlag),
                                   m_transformSet(aFinishLoadedObjectFlag), m_shape(aFinishLoadedObjectFlag),
                                   m_vertexBuffers(aFinishLoadedObjectFlag), m_name(aFinishLoadedObjectFlag) {}

hkMemoryMeshBody::~hkMemoryMeshBody() {
    for (int i = 0; i < m_vertexBuffers.getSize(); ++i)
        m_vertexBuffers[i]->removeReference();
}
