#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/shape/hkpshape.h"
#include "havok/physics2012/collide/shape/hkpshapebuffer.h"

class hkBool;
class hkpCdBody;
class hkpShape;
class hkpShapeContainer;
struct hkpProcessCollisionInput;

class __declspec(align(16)) hkpCpuDoubleContainerIterator {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpCpuDoubleContainerIterator);
    hkpCpuDoubleContainerIterator(const hkpShapeContainer *, const hkpShapeContainer *, const hkpShapeKeyPair *);
    void update();
    hkpShapeKeyPair getShapeKeyPair();
    hkBool isCollisionEnabled(const hkpProcessCollisionInput *, const hkpCdBody *, const hkpCdBody *);
    void setShapes(hkpCdBody &, hkpCdBody &);
    void advance();
    hkpShapeBufferStorage m_shapeBufferA;
    hkpShapeBufferStorage m_shapeBufferB;
    const hkpShapeContainer *m_containerA;
    const hkpShapeContainer *m_containerB;
    const hkpShapeKeyPair *m_shapeKeys;
    hkpShapeKeyPair m_lastShapeKeyPair;
    unsigned int m_extractedShapeKeyA;
    unsigned int m_extractedShapeKeyB;
    const hkpShape *m_extractedShapeA;
    const hkpShape *m_extractedShapeB;
};
