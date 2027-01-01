#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/scenedata/mesh/hkxvertexdescription.h"

hkxVertexDescription::hkxVertexDescription(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : m_decls(aFinishLoadedObjectFlag) {}

bool hkxVertexDescription::operator==(const hkxVertexDescription &other) const {
    if (m_decls.getSize() == other.m_decls.getSize()) {
        for (int i = 0; i < m_decls.getSize(); ++i) {
            if (!(m_decls[i].m_type.val() == other.m_decls[i].m_type.val()
                && m_decls[i].m_usage.val() == other.m_decls[i].m_usage.val()
                && m_decls[i].m_byteOffset == other.m_decls[i].m_byteOffset && m_decls[i].m_byteStride == other.m_decls[i].m_byteStride
                && m_decls[i].m_numElements == other.m_decls[i].m_numElements))
                return false;
        }
        return true;
    }
    return false;
}
