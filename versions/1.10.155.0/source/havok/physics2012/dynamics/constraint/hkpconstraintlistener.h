#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkStringBuf;
class hkpConstraintInstance;
class hkpWorld;

class hkpConstraintTrackerData : public hkReferencedObject {
public:
    virtual void print(hkStringBuf &) const;
    HK_DECLARE_CLASS_ALLOCATOR(hkpConstraintTrackerData);
};

struct hkpConstraintBrokenEvent {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpConstraintBrokenEvent);
    hkpConstraintBrokenEvent(hkpWorld *, hkpConstraintInstance *, const hkClass *, hkpConstraintTrackerData *);
    hkpWorld *m_world;
    hkpConstraintInstance *m_constraintInstance;
    const hkClass *m_eventSource;
    hkpConstraintTrackerData *m_eventSourceDetails;
    float m_actualImpulse;
    float m_impulseLimit;
};

struct hkpConstraintRepairedEvent {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpConstraintRepairedEvent);
    hkpConstraintRepairedEvent(hkpWorld *, hkpConstraintInstance *, const hkClass *, hkpConstraintTrackerData *);
    hkpWorld *m_world;
    hkpConstraintInstance *m_constraintInstance;
    const hkClass *m_eventSource;
    hkpConstraintTrackerData *m_eventSourceDetails;
};

class hkpConstraintListener {
public:
    virtual ~hkpConstraintListener() {}
    virtual void constraintAddedCallback(hkpConstraintInstance *constraint);
    virtual void constraintRemovedCallback(hkpConstraintInstance *constraint);
    virtual void constraintDeletedCallback(hkpConstraintInstance *constraint);
    virtual void constraintViolatedCallback(hkpConstraintInstance *constraint);
    virtual void constraintBreakingCallback(const hkpConstraintBrokenEvent &event);
    virtual void constraintRepairedCallback(const hkpConstraintRepairedEvent &event);
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpConstraintListener);
};
