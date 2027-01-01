#pragma once
#include "havok/physics2012/collide/agent/collidable/hkpcdbody.h"
#include "havok/physics2012/collide/shape/hkpshapebuffer.h"

class hkpShapeContainer;
struct hkpCollisionInput;

class hkAgentDispatchUtilHelper {
public:
    hkAgentDispatchUtilHelper(const hkpCdBody &);
    const hkpCdBody *getBodyA(const hkpCdBody &, const hkpCollisionInput &, unsigned int);
    const hkpCdBody *getBodyB(const hkpCdBody &, const hkpCollisionInput &, unsigned int);
    const hkpShapeContainer *getShapeContainerB();
    const hkpShapeContainer *m_container;
    hkpCdBody m_bodyB;
    __declspec(align(16)) hkpShapeBufferStorage m_shapeBuffer;
};
