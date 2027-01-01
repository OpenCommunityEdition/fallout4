#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/commandstream/hkcommandstream.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventtype.h"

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
struct hknpTriggerEvent;
struct hknpUnaryBodyDebugEvent;
struct hknpUnaryBodyEvent;

struct hknpEvent : public hkCommand {
    hknpEvent(hknpEventType::Enum subType, int sizeInBytes);
    hknpEventType::Enum getEventType() const;
    bool isUnaryEvent() const;
    bool isBinaryEvent() const;
    const hknpUnaryBodyEvent & asUnaryEvent() const;
    const hknpBinaryBodyEvent & asBinaryEvent() const;
    const hknpBodyExitedBroadPhaseEvent & asBodyExitedBroadPhaseEvent() const;
    const hknpBodyBreachedExpandedAabbEvent & asBodyBreachedExpandedAabbEvent() const;
    const hknpTriggerEvent & asTriggerEvent() const;
    const hknpManifoldStatusEvent & asManifoldStatusEvent() const;
    const hknpManifoldProcessedEvent & asManifoldProcessedEvent() const;
    const hknpContactImpulseEvent & asContactImpulseEvent() const;
    const hknpContactImpulseClippedEvent & asContactImpulseClippedEvent() const;
    const hknpConstraintForceEvent & asConstraintForceEvent() const;
    const hknpConstraintForceExceededEvent & asConstraintForceExceededEvent() const;
    const hknpBodyActivationEvent & asBodyActivationEvent() const;
    const hknpUnaryBodyDebugEvent & asUnaryBodyDebugEvent() const;
    const hknpBinaryBodyDebugEvent & asBinaryBodyDebugEvent() const;
};

struct hknpEmptyEvent : public hknpEvent {
    hknpEmptyEvent(hknpBodyId);
    void printCommand(hknpWorld *, hkOstream &) const;
    void checkIsEmptyCommand() const;
};

struct hknpUnaryBodyEvent : public hknpEvent {
    hknpUnaryBodyEvent(hknpEventType::Enum subType, int sizeInBytes, hknpBodyId id);
    hknpBodyId m_bodyId;  // 0x8
};

struct hknpBinaryBodyEvent : public hknpEvent {
    hknpBinaryBodyEvent(hknpEventType::Enum subType, int sizeInBytes, hknpBodyId idA, hknpBodyId idB);
    hknpBodyId m_bodyIds[2];  // 0x8
};

struct hknpBodyActivationEvent : public hknpUnaryBodyEvent {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpBodyActivationEvent(hknpBodyId id, bool isActive);
    void printCommand(hknpWorld *, hkOstream &) const;
    hkBool m_activated;  // 0xc
};

struct hknpBodyExitedBroadPhaseEvent : public hknpUnaryBodyEvent {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpBodyExitedBroadPhaseEvent(hknpBodyId id);
    void printCommand(hknpWorld *, hkOstream &) const;
};

struct hknpBodyBreachedExpandedAabbEvent : public hknpUnaryBodyEvent {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpBodyBreachedExpandedAabbEvent(hknpBodyId id);
    void printCommand(hknpWorld *, hkOstream &) const;
};

struct hknpReserved0Event : public hknpEvent {
    hknpReserved0Event();
    void printCommand(hknpWorld *, hkOstream &) const;
};

template <int T>
struct hknpEventTypeDiscriminator {
    // TODO typedef DEPENDENT CommandType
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpUnaryBodyDebugEvent(hknpBodyId);
    void printCommand(hknpWorld *, hkOstream &) const;
    char m_debugText[128];  // 0xc
};

struct hknpBinaryBodyDebugEvent : public hknpBinaryBodyEvent {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpBinaryBodyDebugEvent(hknpBodyId, hknpBodyId);
    void printCommand(hknpWorld *, hkOstream &) const;
    char m_debugText[128];  // 0x10
};
