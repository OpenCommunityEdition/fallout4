#pragma once
#include "havok/cloth/cloth/buffer/utils/hclbufferutils.h"
#include "havok/common/base/hkbase.h"
#include "havok/source/cloth/cloth/buffer/hclbuffer.h"
#include "havok/source/cloth/cloth/buffer/hcltrianglebuffer.h"
#include "havok/source/cloth/cloth/buffer/hclvectorbuffer.h"

inline void * hclBufferUtils::getVectorStart(const hclVectorBuffer & buffer, unsigned int index) {
    return static_cast<unsigned char *>(buffer.m_bufferStart) + index * buffer.m_stride;
}

inline void * hclBufferUtils::getVectorStart(const hclVectorBuffer & buffer, unsigned short index) {
    return static_cast<unsigned char *>(buffer.m_bufferStart) + index * buffer.m_stride;
}

inline void hclBufferUtils::getVector(const hclVectorBuffer & buffer, unsigned int index, hkVector4f & out) {
    getVector(buffer, getVectorStart(buffer, index), out);
}

inline void hclBufferUtils::getVector(const hclVectorBuffer & buffer, unsigned short index, hkVector4f & out) {
    getVector(buffer, getVectorStart(buffer, index), out);
}

inline void hclBufferUtils::getVector(const hclVectorBuffer &, const void * position, hkVector4f & out) {
    out.load<4, HK_IO_NATIVE_ALIGNED>(static_cast<const float *>(position));
}

inline void hclBufferUtils::setVector(const hclVectorBuffer & buffer, unsigned int index, const hkVector4f & in) {
    setVector(buffer, getVectorStart(buffer, index), in);
}

inline void hclBufferUtils::setVector(const hclVectorBuffer & buffer, unsigned short index, const hkVector4f & in) {
    setVector(buffer, getVectorStart(buffer, index), in);
}

inline void hclBufferUtils::setVector(const hclVectorBuffer &, void * position, const hkVector4f & in) {
    in.store<3, HK_IO_NATIVE_ALIGNED>(static_cast<float *>(position));
}

inline void hclBufferUtils::getTriangleIndices(const hclTriangleBuffer & buffer, const void * triangle, unsigned short & a, unsigned short & b, unsigned short & c) {
    if (buffer.m_use16BitsIndices) {
        const unsigned short * indices = static_cast<const unsigned short *>(triangle);
        a = indices[0];
        b = indices[1];
        c = indices[2];
    } else {
        const unsigned int * indices = static_cast<const unsigned int *>(triangle);
        a = static_cast<unsigned short>(indices[0]);
        b = static_cast<unsigned short>(indices[1]);
        c = static_cast<unsigned short>(indices[2]);
    }
}

inline const hkVector4f & hclBufferUtils::getVectorSIMD(const hclVectorBuffer & buffer, unsigned int index) {
    return *static_cast<const hkVector4f *>(getVectorStart(buffer, index));
}

inline const hkVector4f & hclBufferUtils::getVectorSIMD(const hclVectorBuffer & buffer, unsigned short index) {
    return *static_cast<const hkVector4f *>(getVectorStart(buffer, index));
}

inline hkVector4f & hclBufferUtils::accessVectorSIMD(const hclVectorBuffer & buffer, unsigned int index) {
    return *static_cast<hkVector4f *>(getVectorStart(buffer, index));
}

inline hkVector4f & hclBufferUtils::accessVectorSIMD(const hclVectorBuffer & buffer, unsigned short index) {
    return *static_cast<hkVector4f *>(getVectorStart(buffer, index));
}

inline void hclBufferUtils::clampBuffer(const hclBuffer & in, unsigned int start, unsigned int count, hclBuffer & out) {
    out = in;
    out.m_positions.m_bufferStart = getVectorStart(in.m_positions, start);
    out.m_normals.m_bufferStart = getVectorStart(in.m_normals, start);
    out.m_tangents.m_bufferStart = getVectorStart(in.m_tangents, start);
    out.m_biTangents.m_bufferStart = getVectorStart(in.m_biTangents, start);
    out.m_positions.m_numElements = count;
    out.m_normals.m_numElements = count;
    out.m_tangents.m_numElements = count;
    out.m_biTangents.m_numElements = count;
}
