#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/collide/agent/collidable/hkpcdbody.h"
#include "havok/physics2012/collide/agent3/hkpagent3.h"
#include "havok/physics2012/collide/shape/hkpshape.h"

class hkpCdBody;
class hkpConstraintOwner;
class hkpContactMgr;
class hkpShapeContainer;
class hkpShapeKeyPair;
struct hkpCollisionInput;

struct hkpAgent1nMachineEntry : public hkpAgentEntry {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpAgent1nMachineEntry);
    hkpShapeKeyPair m_shapeKeyPair;
};

struct hkpAgent1nMachinePaddedEntry : public hkpAgent1nMachineEntry {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpAgent1nMachinePaddedEntry);
    unsigned int m_padUpTo16Bytes;
};

struct hkpAgent1nMachineTimEntry : public hkpAgent1nMachineEntry {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpAgent1nMachineTimEntry);
    float m_timeOfSeparatingNormal;
    hkVector4f m_separatingNormal;
};

struct hkpAgent1nMachine_VisitorInput {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpAgent1nMachine_VisitorInput);
    const hkpCdBody *m_bodyA;
    const hkpCdBody *m_collectionBodyB;
    const hkpShapeContainer *m_containerShapeA;
    const hkpShapeContainer *m_containerShapeB;
    const hkpCollisionInput *m_input;
    hkpContactMgr *m_contactMgr;
    hkpConstraintOwner *m_constraintOwner;
    void *m_clientData;
};

struct hkpAgentNmMachineBodyTemp {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpAgentNmMachineBodyTemp);
    hkpCdBody m_bodyA;
    hkpCdBody m_bodyB;
    hkTransformf m_transA;
    hkTransformf m_transB;
};

class hkpShapeKeyPairLocal1n {
public:
    bool operator==(const hkpShapeKeyPair &);
    bool operator>(const hkpShapeKeyPair &);
    void writeTo(hkpShapeKeyPair &);
    hkPadSpu<unsigned int> m_shapeKeyB;
};

class hkpShapeKeyPairLocalNm {
public:
    hkpShapeKeyPairLocalNm();
    bool operator==(const hkpShapeKeyPair &);
    bool operator>(const hkpShapeKeyPair &);
    void writeTo(hkpShapeKeyPair &);
    hkPadSpu<unsigned int> m_shapeKeyA;
    hkPadSpu<unsigned int> m_shapeKeyB;
};
