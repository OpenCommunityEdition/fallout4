#pragma once
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/cloth/cloth/buffer/hcltrianglebuffer.h"
#include "havok/source/cloth/cloth/buffer/hclvectorbuffer.h"

struct hclBufferUsage;
struct hkResult;

class hclBuffer : public hkReferencedObject {
public:
    virtual unsigned int _getRuntimeBufferSize();
    virtual void * _prepareRuntimeBuffers(void * buffer);
    virtual hkResult notifyBeginAccess(const hclBufferUsage &);
    virtual hkResult notifyEndAccess();
    virtual hkResult notifyActive();
    virtual hkResult notifyInactive();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hclBuffer();
    virtual ~hclBuffer();
    hclVectorBuffer m_positions;  // 0x10
    hclTriangleBuffer m_triangles;  // 0x28
    hclVectorBuffer m_normals;  // 0x38
    hclVectorBuffer m_tangents;  // 0x50
    hclVectorBuffer m_biTangents;  // 0x68
    hkMatrix4f m_worldFromMesh;  // 0x80
    hkMatrix4f m_meshFromWorld;  // 0xc0
    unsigned int m_currentShadowIndex;  // 0x100
};
