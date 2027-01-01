#pragma once
#include "havok/common/base/container/commandstream/hkcommandstream.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/physics/physics/dynamics/world/events/hknpeventtype.h"

class hkOstream;
class hknpWorld;
struct hknpBinaryBodyDebugEvent;
struct hknpBinaryBodyEvent;
struct hknpBodyActivationEvent;
struct hknpBodyBreachedExpandedAabbEvent;
struct hknpBodyExitedBroadPhaseEvent;
struct hknpBodyId;
struct hknpConstraintForceEvent;
struct hknpConstraintForceExceededEvent;
struct hknpContactImpulseClippedEvent;
struct hknpContactImpulseEvent;
struct hknpManifoldProcessedEvent;
struct hknpManifoldStatusEvent;
struct hknpReserved0Event;
struct hknpTriggerEvent;
struct hknpUnaryBodyDebugEvent;
struct hknpUnaryBodyEvent;

struct hknpEvent : public hkCommand {
    hknpEvent(hknpEventType::Enum subType, int sizeInBytes)
        : hkCommand(TYPE_PHYSICS_EVENTS, static_cast<unsigned short>(subType), sizeInBytes) {}
    hknpEventType::Enum getEventType() const;
    bool isUnaryEvent() const {
        return m_secondaryType > hknpEventType::END_OF_BINARY_BODY_EVENT && m_secondaryType < hknpEventType::END_OF_UNARY_BODY_EVENTS;
    }
    bool isBinaryEvent() const { return m_secondaryType < 10; }
    const hknpUnaryBodyEvent &asUnaryEvent() const;
    const hknpBinaryBodyEvent &asBinaryEvent() const;
    const hknpBodyExitedBroadPhaseEvent &asBodyExitedBroadPhaseEvent() const;
    const hknpBodyBreachedExpandedAabbEvent &asBodyBreachedExpandedAabbEvent() const;
    const hknpTriggerEvent &asTriggerEvent() const;
    const hknpManifoldStatusEvent &asManifoldStatusEvent() const;
    const hknpManifoldProcessedEvent &asManifoldProcessedEvent() const;
    const hknpContactImpulseEvent &asContactImpulseEvent() const;
    const hknpContactImpulseClippedEvent &asContactImpulseClippedEvent() const;
    const hknpConstraintForceEvent &asConstraintForceEvent() const;
    const hknpConstraintForceExceededEvent &asConstraintForceExceededEvent() const;
    const hknpBodyActivationEvent &asBodyActivationEvent() const;
    const hknpUnaryBodyDebugEvent &asUnaryBodyDebugEvent() const;
    const hknpBinaryBodyDebugEvent &asBinaryBodyDebugEvent() const;
};

struct hknpEmptyEvent : public hknpEvent {
    hknpEmptyEvent(hknpBodyId);
    void printCommand(hknpWorld *, hkOstream &) const {}
    void checkIsEmptyCommand() const {}
};

struct hknpUnaryBodyEvent : public hknpEvent {
    hknpUnaryBodyEvent(hknpEventType::Enum subType, int sizeInBytes, hknpBodyId id) : hknpEvent(subType, sizeInBytes), m_bodyId(id) {}
    hknpBodyId m_bodyId;
};

struct hknpBinaryBodyEvent : public hknpEvent {
    hknpBinaryBodyEvent(hknpEventType::Enum subType, int sizeInBytes, hknpBodyId idA, hknpBodyId idB) : hknpEvent(subType, sizeInBytes) {
        m_bodyIds[0] = idA;
        m_bodyIds[1] = idB;
    }
    hknpBodyId m_bodyIds[2];
};

struct hknpBodyActivationEvent : public hknpUnaryBodyEvent {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpBodyActivationEvent);
    hknpBodyActivationEvent(hknpBodyId id, bool isActive)
        : hknpUnaryBodyEvent(hknpEventType::BODY_ACTIVATION, sizeof(hknpBodyActivationEvent), id), m_activated(isActive) {}
    void printCommand(hknpWorld *, hkOstream &) const;
    hkBool m_activated;
};

struct hknpBodyExitedBroadPhaseEvent : public hknpUnaryBodyEvent {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpBodyExitedBroadPhaseEvent);
    hknpBodyExitedBroadPhaseEvent(hknpBodyId id) : hknpUnaryBodyEvent(hknpEventType::BODY_EXITED_BROAD_PHASE, sizeof(hknpBodyExitedBroadPhaseEvent), id) {}
    void printCommand(hknpWorld *, hkOstream &) const;
};

struct hknpBodyBreachedExpandedAabbEvent : public hknpUnaryBodyEvent {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpBodyBreachedExpandedAabbEvent);
    hknpBodyBreachedExpandedAabbEvent(hknpBodyId id) : hknpUnaryBodyEvent(hknpEventType::BODY_BREACHED_EXPANDED_AABB, sizeof(hknpBodyBreachedExpandedAabbEvent), id) {}
    void printCommand(hknpWorld *, hkOstream &) const;
};

struct hknpReserved0Event : public hknpEvent {
    hknpReserved0Event();
    void printCommand(hknpWorld *, hkOstream &) const;
};

template <int TYPE>
struct hknpEventTypeDiscriminator {
    typedef hknpReserved0Event CommandType;
};

struct hknpReserved1Event : public hknpEvent {
    hknpReserved1Event();
    void printCommand(hknpWorld *, hkOstream &) const;
};

struct hknpReserved2Event : public hknpEvent {
    hknpReserved2Event();
    void printCommand(hknpWorld *, hkOstream &) const;
};

struct hknpReserved3Event : public hknpEvent {
    hknpReserved3Event();
    void printCommand(hknpWorld *, hkOstream &) const;
};

struct hknpUnaryBodyDebugEvent : public hknpUnaryBodyEvent {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpUnaryBodyDebugEvent);
    hknpUnaryBodyDebugEvent(hknpBodyId);
    void printCommand(hknpWorld *, hkOstream &) const;
    char m_debugText[128];
};

struct hknpBinaryBodyDebugEvent : public hknpBinaryBodyEvent {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpBinaryBodyDebugEvent);
    hknpBinaryBodyDebugEvent(hknpBodyId, hknpBodyId);
    void printCommand(hknpWorld *, hkOstream &) const;
    char m_debugText[128];
};

inline const hknpUnaryBodyEvent &hknpEvent::asUnaryEvent() const {
    return *reinterpret_cast<const hknpUnaryBodyEvent *>(this);
}

inline const hknpBinaryBodyEvent &hknpEvent::asBinaryEvent() const {
    return *reinterpret_cast<const hknpBinaryBodyEvent *>(this);
}

inline const hknpBodyExitedBroadPhaseEvent &hknpEvent::asBodyExitedBroadPhaseEvent() const {
    return *reinterpret_cast<const hknpBodyExitedBroadPhaseEvent *>(this);
}

inline const hknpBodyBreachedExpandedAabbEvent &hknpEvent::asBodyBreachedExpandedAabbEvent() const {
    return *reinterpret_cast<const hknpBodyBreachedExpandedAabbEvent *>(this);
}

inline const hknpTriggerEvent &hknpEvent::asTriggerEvent() const {
    return *reinterpret_cast<const hknpTriggerEvent *>(this);
}

inline const hknpManifoldStatusEvent &hknpEvent::asManifoldStatusEvent() const {
    return *reinterpret_cast<const hknpManifoldStatusEvent *>(this);
}

inline const hknpManifoldProcessedEvent &hknpEvent::asManifoldProcessedEvent() const {
    return *reinterpret_cast<const hknpManifoldProcessedEvent *>(this);
}

inline const hknpContactImpulseEvent &hknpEvent::asContactImpulseEvent() const {
    return *reinterpret_cast<const hknpContactImpulseEvent *>(this);
}

inline const hknpContactImpulseClippedEvent &hknpEvent::asContactImpulseClippedEvent() const {
    return *reinterpret_cast<const hknpContactImpulseClippedEvent *>(this);
}

inline const hknpConstraintForceEvent &hknpEvent::asConstraintForceEvent() const {
    return *reinterpret_cast<const hknpConstraintForceEvent *>(this);
}

inline const hknpConstraintForceExceededEvent &hknpEvent::asConstraintForceExceededEvent() const {
    return *reinterpret_cast<const hknpConstraintForceExceededEvent *>(this);
}

inline const hknpBodyActivationEvent &hknpEvent::asBodyActivationEvent() const {
    return *reinterpret_cast<const hknpBodyActivationEvent *>(this);
}

inline const hknpUnaryBodyDebugEvent &hknpEvent::asUnaryBodyDebugEvent() const {
    return *reinterpret_cast<const hknpUnaryBodyDebugEvent *>(this);
}

inline const hknpBinaryBodyDebugEvent &hknpEvent::asBinaryBodyDebugEvent() const {
    return *reinterpret_cast<const hknpBinaryBodyDebugEvent *>(this);
}
