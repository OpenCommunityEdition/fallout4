#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/source/cloth/setup/setupmesh/hclsetupmesh.h"

namespace hkString { int strCasecmp(const char *, const char *); }

int hclSetupMesh::getVertexChannelIndex(const char *apString) const {
    unsigned int uiNumberOfVertexChannels = getNumberOfVertexChannels();
    for (unsigned int i = 0; i < uiNumberOfVertexChannels; ++i) {
        if (hkString::strCasecmp(apString, getVertexChannelName(i)) == 0)
            return i;
    }
    return -1;
}

int hclSetupMesh::getTriangleChannelIndex(const char *apString) const {
    unsigned int uiNumberOfTriangleChannels = getNumberOfTriangleChannels();
    for (unsigned int i = 0; i < uiNumberOfTriangleChannels; ++i) {
        if (hkString::strCasecmp(apString, getTriangleChannelName(i)) == 0)
            return i;
    }
    return -1;
}

int hclSetupMesh::getEdgeChannelIndex(const char *apString) const {
    unsigned int uiNumberOfEdgeChannels = getNumberOfEdgeChannels();
    for (unsigned int i = 0; i < uiNumberOfEdgeChannels; ++i) {
        if (hkString::strCasecmp(apString, getEdgeChannelName(i)) == 0)
            return i;
    }
    return -1;
}

unsigned int hclSetupMesh::getNumberOfVertexChannels() const {
    return 0;
}

hclSetupMesh::VertexChannelType hclSetupMesh::getVertexChannelType(unsigned int auiValue) const {
    return HCL_VERTEX_CHANNEL_INVALID;
}

const char *hclSetupMesh::getVertexChannelName(unsigned int auiValue) const {
    return 0;
}

unsigned int hclSetupMesh::getNumberOfTriangleChannels() const {
    return 0;
}

hclSetupMesh::TriangleChannelType hclSetupMesh::getTriangleChannelType(unsigned int auiValue) const {
    return HCL_TRIANGLE_CHANNEL_INVALID;
}

const char *hclSetupMesh::getTriangleChannelName(unsigned int auiValue) const {
    return 0;
}

const char *hclSetupMesh::getEdgeChannelName(unsigned int auiValue) const {
    return 0;
}

unsigned int hclSetupMesh::getNumberOfEdgeChannels() const {
    return 0;
}

hclSetupMesh::EdgeChannelType hclSetupMesh::getEdgeChannelType(unsigned int auiValue) const {
    return HCL_EDGE_CHANNEL_INVALID;
}

unsigned int hclSetupMesh::getNumberOfBones() const {
    return 0;
}

const char *hclSetupMesh::getBoneName(unsigned int auiValue) const {
    return 0;
}

void hclSetupMesh::getBoneFromSkinTransform(unsigned int auiValue, hkMatrix4f &arMatrix4f) const {}

const hclSetupMesh *hclSetupMesh::getWrappedSetupMesh() const {
    return this;
}
