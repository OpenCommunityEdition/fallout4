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

    hkbNodeInfo(hkbNode *nodeClone) {
        m_nodeTemplate = 0;
        m_nodeClone = nodeClone;
        m_behavior = 0;
        m_rootwardmostParentClone = 0;
        m_parentClone = 0;
        m_index = -1;
        m_numParents = 0;
        m_countParents = 0;
        m_flags = FLAG_NONE;
    }

    bool ignoreEvents() const { return m_flags.anyIsSet(FLAG_IGNORE_EVENTS) ? true : false; }
    void setIgnoreEvents() { m_flags.orWith(FLAG_IGNORE_EVENTS); }
    void clearIgnoreEvents() { m_flags.clear(FLAG_IGNORE_EVENTS); }
    void assignIgnoreEvents(bool value) {
        m_flags.clear(FLAG_IGNORE_EVENTS);
        m_flags.orWith(~(value - 1) & FLAG_IGNORE_EVENTS);
    }
    bool isGenerator() const { return m_flags.anyIsSet(FLAG_IS_GENERATOR) ? true : false; }
    void assignIsGenerator(bool value) {
        m_flags.clear(FLAG_IS_GENERATOR);
        m_flags.orWith(~(value - 1) & FLAG_IS_GENERATOR);
    }
    bool syncToParent() const { return m_flags.anyIsSet(FLAG_SYNC_TO_PARENT) ? true : false; }
    void setSyncToParent() { m_flags.orWith(FLAG_SYNC_TO_PARENT); }
    void clearSyncToParent() { m_flags.clear(FLAG_SYNC_TO_PARENT); }
    bool stopped() const { return m_flags.anyIsSet(FLAG_STOPPED) ? true : false; }
    void setStopped() { m_flags.orWith(FLAG_STOPPED); }
    void clearStopped() { m_flags.clear(FLAG_STOPPED); }
    void assignStopped(bool value) {
        m_flags.clear(FLAG_STOPPED);
        m_flags.orWith(~(value - 1) & FLAG_STOPPED);
    }
    bool hasActivateBeenCalled() const { return m_flags.anyIsSet(FLAG_HAS_ACTIVATE_BEEN_CALLED) ? true : false; }
    void setHasActivateBeenCalled() { m_flags.orWith(FLAG_HAS_ACTIVATE_BEEN_CALLED); }
    void clearHasActivateBeenCalled() { m_flags.clear(FLAG_HAS_ACTIVATE_BEEN_CALLED); }
    void assignHasActivateBeenCalled(bool value) {
        m_flags.clear(FLAG_HAS_ACTIVATE_BEEN_CALLED);
        m_flags.orWith(~(value - 1) & FLAG_HAS_ACTIVATE_BEEN_CALLED);
    }
    bool touched() const { return m_flags.anyIsSet(FLAG_TOUCHED) ? true : false; }
    void setTouched() { m_flags.orWith(FLAG_TOUCHED); }
    void clearTouched() { m_flags.clear(FLAG_TOUCHED); }
    bool isModifierEnabled() const { return m_flags.anyIsSet(FLAG_IS_MODIFIER_ENABLED) ? true : false; }
    void setIsModifierEnabled() { m_flags.orWith(FLAG_IS_MODIFIER_ENABLED); }
    void clearIsModifierEnabled() { m_flags.clear(FLAG_IS_MODIFIER_ENABLED); }
    void assignIsModifierEnabled(bool value) {
        m_flags.clear(FLAG_IS_MODIFIER_ENABLED);
        m_flags.orWith(~(value - 1) & FLAG_IS_MODIFIER_ENABLED);
    }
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
