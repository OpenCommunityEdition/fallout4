#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkbPhysicsInterface;
class hkbWorldCinfo;

class hkbWorldCinfo {
public:
    struct DefaultPhysicsInterfaceCreator {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(DefaultPhysicsInterfaceCreator);
        hkbWorldCinfo * m_cinfo;  // 0x0
        bool m_assigned;  // 0x8
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbWorldCinfo);
    hkbWorldCinfo();
    ~hkbWorldCinfo();
    hkVector4f m_up;  // 0x0
    hkbWorldCinfo::DefaultPhysicsInterfaceCreator m_physicsWorld;  // 0x10
    hkbPhysicsInterface * m_physicsInterface;  // 0x20
    hkBool m_useDefaultSceneModifiers;  // 0x28
    hkBool m_enableMultithreadedUpdate;  // 0x29
    int m_scriptDebuggerPort;  // 0x2c
    float m_baseTimestep;  // 0x30
};
