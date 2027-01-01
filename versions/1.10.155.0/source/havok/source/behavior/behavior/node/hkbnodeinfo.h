#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkbBehaviorGraph;
class hkbNode;
struct hkContainerHeapAllocator;
struct hkbNodeChildInfo;

struct hkbNodeChildInfo {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbNodeChildInfo);
    hkbNodeChildInfo() : m_node(0), m_nodeClone(0), m_ignoreEvents(false), m_reset(false), m_syncToParent(false), m_stopped(false) {}
    hkbNode * m_node;  // 0x0
    hkbNode * m_nodeClone;  // 0x8
    hkBool m_ignoreEvents;  // 0x10
    hkBool m_reset;  // 0x11
    hkBool m_syncToParent;  // 0x12
    hkBool m_stopped;  // 0x13
};

struct hkbNodeInfo {
    enum Flags {
        FLAG_NONE,
        FLAG_IGNORE_EVENTS,
        FLAG_IS_GENERATOR,
        FLAG_SYNC_TO_PARENT = 4,
        FLAG_STOPPED = 8,
        FLAG_HAS_ACTIVATE_BEEN_CALLED = 16,
        FLAG_TOUCHED = 32,
        FLAG_IS_MODIFIER_ENABLED = 64,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbNodeInfo);

    hkbNodeInfo(hkbNode *nodeClone)
        : m_nodeTemplate(0), m_nodeClone(nodeClone), m_behavior(0), m_rootwardmostParentClone(0), m_parentClone(0), m_index(-1),
          m_numParents(0), m_countParents(0), m_flags(FLAG_NONE) {}

    bool ignoreEvents() const;
    void setIgnoreEvents();
    void clearIgnoreEvents();
    void assignIgnoreEvents(bool);
    bool isGenerator() const;
    void assignIsGenerator(bool);
    bool syncToParent() const;
    void setSyncToParent();
    void clearSyncToParent();
    bool stopped() const;
    void setStopped();
    void clearStopped();
    void assignStopped(bool);
    bool hasActivateBeenCalled() const;
    void setHasActivateBeenCalled();
    void clearHasActivateBeenCalled();
    void assignHasActivateBeenCalled(bool);
    bool touched() const;
    void setTouched();
    void clearTouched();
    bool isModifierEnabled() const;
    void setIsModifierEnabled();
    void clearIsModifierEnabled();
    void assignIsModifierEnabled(bool);
    hkbNode * m_nodeTemplate;  // 0x0
    hkbNode * m_nodeClone;  // 0x8
    hkbBehaviorGraph * m_behavior;  // 0x10
    hkbNode * m_rootwardmostParentClone;  // 0x18
    hkbNode * m_parentClone;  // 0x20
    hkArray<hkbNodeChildInfo, hkContainerHeapAllocator> m_activeChildren;  // 0x28
    short m_index;  // 0x38
    unsigned char m_numParents;  // 0x3a
    unsigned char m_countParents;  // 0x3b
    hkFlags<hkbNodeInfo::Flags, signed char> m_flags;  // 0x3c
};
