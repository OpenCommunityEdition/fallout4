#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkReferencedObject;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbEventRangeDataArray;
class hkbEventsFromRangeModifier;
class hkbNode;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkbEventRangeData;

struct hkbEventRangeData {
    enum EventRangeMode {
        EVENT_MODE_SEND_ON_ENTER_RANGE,
        EVENT_MODE_SEND_WHEN_IN_RANGE,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbEventRangeData);
    static const hkClass & staticClass();
    hkbEventRangeData(hkFinishLoadedObjectFlag flag) : m_event(flag) {}
    hkbEventRangeData();
    static const hkInternalClassMember Members[0];
    float m_upperBound;  // 0x0
    hkbEventProperty m_event;  // 0x8
    hkEnum<hkbEventRangeData::EventRangeMode, signed char> m_eventMode;  // 0x18
};

class hkbEventRangeDataArray : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbEventRangeDataArray);
    static const hkClass & staticClass();
    hkbEventRangeDataArray(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_eventData(flag) {}
    hkbEventRangeDataArray(const hkbEventRangeDataArray &);
    hkbEventRangeDataArray();
    static const hkInternalClassMember Members[0];
    hkArray<hkbEventRangeData, hkContainerHeapAllocator> m_eventData;  // 0x10
};

class hkbEventsFromRangeModifier : public hkbModifier {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbEventsFromRangeModifier);
    static const hkClass & staticClass();
    hkbEventsFromRangeModifier(hkFinishLoadedObjectFlag flag) : hkbModifier(flag), m_eventRanges(flag), m_wasActiveInPreviousFrame(flag) {}
private:
    hkbEventsFromRangeModifier(const hkbEventsFromRangeModifier &);
public:
    hkbEventsFromRangeModifier() : hkbModifier(HKB_NODE_TYPE_EVENTS_FROM_RANGE_MODIFIER), m_inputValue(0.0f), m_lowerBound(0.0f) {}
    virtual ~hkbEventsFromRangeModifier();
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual hkReferencedObject * createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);
    static const hkInternalClassMember Members[0];
    float m_inputValue;  // 0x58
    float m_lowerBound;  // 0x5c
    hkRefPtr<hkbEventRangeDataArray> m_eventRanges;  // 0x60
protected:
    hkArray<hkBool, hkContainerHeapAllocator> m_wasActiveInPreviousFrame;  // 0x68
};
