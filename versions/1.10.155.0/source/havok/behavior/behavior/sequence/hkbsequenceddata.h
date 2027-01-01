#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbBoolVariableSequencedData;
class hkbContext;
class hkbEventQueue;
class hkbEventSequencedData;
class hkbIntVariableSequencedData;
class hkbRealVariableSequencedData;
class hkbSequence;
class hkbSequencedData;
class hkbSymbolIdMap;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbSequencedData : public hkReferencedObject {
public:
    virtual void update(hkbSequence *, const hkbContext &, float, hkbEventQueue &, hkbSymbolIdMap *, hkbSymbolIdMap *, int &) = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbSequencedData(hkFinishLoadedObjectFlag);
    hkbSequencedData(const hkbSequencedData &);
    hkbSequencedData();
    static const hkInternalClassMember Members[0];
};

class hkbEventSequencedData : public hkbSequencedData {
public:
    struct SequencedEvent {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        SequencedEvent(hkFinishLoadedObjectFlag);
        SequencedEvent(float, const hkbEvent &);
        SequencedEvent();
        static const hkInternalClassMember Members[0];
        hkbEvent m_event;  // 0x0
        float m_time;  // 0x18
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbEventSequencedData(hkFinishLoadedObjectFlag);
    hkbEventSequencedData(const hkbEventSequencedData &);
    hkbEventSequencedData();
    virtual void update(hkbSequence *, const hkbContext &, float, hkbEventQueue &, hkbSymbolIdMap *, hkbSymbolIdMap *, int &);
    static const hkInternalClassMember Members[0];
    hkArray<hkbEventSequencedData::SequencedEvent, hkContainerHeapAllocator> m_events;  // 0x10
};

class hkbRealVariableSequencedData : public hkbSequencedData {
public:
    struct Sample {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        Sample(hkFinishLoadedObjectFlag);
        Sample(float, float);
        Sample();
        static const hkInternalClassMember Members[0];
        float m_time;  // 0x0
        float m_value;  // 0x4
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbRealVariableSequencedData(hkFinishLoadedObjectFlag);
    hkbRealVariableSequencedData(const hkbRealVariableSequencedData &);
    hkbRealVariableSequencedData();
    virtual void update(hkbSequence *, const hkbContext &, float, hkbEventQueue &, hkbSymbolIdMap *, hkbSymbolIdMap *, int &);
    static const hkInternalClassMember Members[0];
    hkArray<hkbRealVariableSequencedData::Sample, hkContainerHeapAllocator> m_samples;  // 0x10
    int m_variableIndex;  // 0x20
};

class hkbBoolVariableSequencedData : public hkbSequencedData {
public:
    struct Sample {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        Sample(float, hkBool);
        Sample();
        static const hkInternalClassMember Members[0];
        float m_time;  // 0x0
        hkBool m_value;  // 0x4
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbBoolVariableSequencedData(hkFinishLoadedObjectFlag);
    hkbBoolVariableSequencedData(const hkbBoolVariableSequencedData &);
    hkbBoolVariableSequencedData();
    virtual void update(hkbSequence *, const hkbContext &, float, hkbEventQueue &, hkbSymbolIdMap *, hkbSymbolIdMap *, int &);
    static const hkInternalClassMember Members[0];
    hkArray<hkbBoolVariableSequencedData::Sample, hkContainerHeapAllocator> m_samples;  // 0x10
    int m_variableIndex;  // 0x20
};

class hkbIntVariableSequencedData : public hkbSequencedData {
public:
    struct Sample {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        Sample(float, int);
        Sample();
        static const hkInternalClassMember Members[0];
        float m_time;  // 0x0
        int m_value;  // 0x4
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbIntVariableSequencedData(hkFinishLoadedObjectFlag);
    hkbIntVariableSequencedData(const hkbIntVariableSequencedData &);
    hkbIntVariableSequencedData();
    virtual void update(hkbSequence *, const hkbContext &, float, hkbEventQueue &, hkbSymbolIdMap *, hkbSymbolIdMap *, int &);
    static const hkInternalClassMember Members[0];
    hkArray<hkbIntVariableSequencedData::Sample, hkContainerHeapAllocator> m_samples;  // 0x10
    int m_variableIndex;  // 0x20
};
