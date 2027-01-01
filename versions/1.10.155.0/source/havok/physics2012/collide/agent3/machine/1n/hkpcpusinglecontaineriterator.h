#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/shape/hkpshapebuffer.h"

class hkBool;
class hkpCdBody;
class hkpShapeContainer;
struct hkpProcessCollisionInput;

class __declspec(align(16)) hkpCpuSingleContainerIterator {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpCpuSingleContainerIterator);
    hkpCpuSingleContainerIterator(const hkpShapeContainer *, const unsigned int *);
    void update();
    unsigned int getShapeKey();
    hkBool isCollisionEnabled(const hkpProcessCollisionInput *, const hkpCdBody *, const hkpCdBody *);
    void setShape(hkpCdBody &);
    void advance();
    hkpShapeBufferStorage m_shapeBuffer;
    const hkpShapeContainer *m_container;
    const unsigned int *m_shapeKeys;
    unsigned int m_lastShapeKey;
};
