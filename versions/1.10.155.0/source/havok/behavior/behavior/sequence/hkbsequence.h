#pragma once
#include "havok/behavior/behavior/sequence/hkbsequencestringdata.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/linker/hkbsymbolidmap.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkReferencedObject;
class hkbBehaviorGraph;
class hkbBoolVariableSequencedData;
class hkbContext;
class hkbEvent;
class hkbEventSequencedData;
class hkbIntVariableSequencedData;
class hkbNode;
class hkbRealVariableSequencedData;
class hkbSequence;
class hkbSequenceStringData;
class hkbSymbolIdMap;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbSequence : public hkbModifier {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbSequence);
    static const hkClass & staticClass();

    hkbSequence(hkFinishLoadedObjectFlag flag)
        : hkbModifier(flag), m_eventSequencedData(flag), m_realVariableSequencedData(flag), m_boolVariableSequencedData(flag),
          m_intVariableSequencedData(flag), m_stringData(flag), m_variableIdMap(flag), m_eventIdMap(flag), m_nextSampleEvents(flag),
          m_nextSampleReals(flag), m_nextSampleBools(flag), m_nextSampleInts(flag) {}

protected:
    hkbSequence(const hkbSequence &);
public:
    hkbSequence() : hkbModifier(HKB_NODE_TYPE_SEQUENCE), m_enableEventId(-1), m_disableEventId(-1), m_time(0.0f), m_isEnabled(false) {}
    virtual ~hkbSequence();
    virtual void activate(const hkbContext &);
    virtual void handleEvent(const hkbContext &, const hkbEvent);
    virtual void update(const hkbContext &, float);
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    hkbSequenceStringData * getStringData();
    void setStringData(hkbSequenceStringData *);
    hkbSymbolIdMap * getVariableIdMap() const;
    void setVariableIdMap(hkbSymbolIdMap *);
    hkbSymbolIdMap * getEventIdMap() const;
    void setEventIdMap(hkbSymbolIdMap *);
    virtual hkReferencedObject * createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);
    static const hkInternalClassMember Members[0];
    hkArray<hkbEventSequencedData *, hkContainerHeapAllocator> m_eventSequencedData;  // 0x58
    hkArray<hkbRealVariableSequencedData *, hkContainerHeapAllocator> m_realVariableSequencedData;  // 0x68
    hkArray<hkbBoolVariableSequencedData *, hkContainerHeapAllocator> m_boolVariableSequencedData;  // 0x78
    hkArray<hkbIntVariableSequencedData *, hkContainerHeapAllocator> m_intVariableSequencedData;  // 0x88
    int m_enableEventId;  // 0x98
    int m_disableEventId;  // 0x9c
private:
    hkRefPtr<hkbSequenceStringData> m_stringData;  // 0xa0
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;  // 0xa8
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;  // 0xb0
protected:
    hkArray<int, hkContainerHeapAllocator> m_nextSampleEvents;  // 0xb8
    hkArray<int, hkContainerHeapAllocator> m_nextSampleReals;  // 0xc8
    hkArray<int, hkContainerHeapAllocator> m_nextSampleBools;  // 0xd8
    hkArray<int, hkContainerHeapAllocator> m_nextSampleInts;  // 0xe8
    float m_time;  // 0xf8
    hkBool m_isEnabled;  // 0xfc
};
