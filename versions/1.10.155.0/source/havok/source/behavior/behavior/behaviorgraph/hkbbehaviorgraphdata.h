#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraphstringdata.h"
#include "havok/source/behavior/behavior/event/hkbeventinfo.h"
#include "havok/source/behavior/behavior/variables/hkbvariableinfo.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalue.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbBehaviorGraphStringData;
class hkbEventInfo;
class hkbVariableValueSet;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkbVariableBounds;

class hkbBehaviorGraphData : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbBehaviorGraphData);
    static const hkClass & staticClass();

    hkbBehaviorGraphData(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_attributeDefaults(flag), m_variableInfos(flag), m_characterPropertyInfos(flag), m_eventInfos(flag),
          m_variableBounds(flag), m_stringData(flag) {}

    hkbBehaviorGraphData();
    virtual ~hkbBehaviorGraphData();
    hkbBehaviorGraphStringData * getStringData() { return m_stringData; }
    void setStringData(hkbBehaviorGraphStringData *);
    hkbEventInfo getEventInfo(int);
    void addVariableBool(const char *, hkbVariableInfo::VariableType, bool);
    int addVariableObject(const char *, hkReferencedObject *);
    void removeLastVariable();
    int addCharacterProperty(const char *, hkbVariableInfo::VariableType);
    static const hkInternalClassMember Members[0];
    hkArray<float, hkContainerHeapAllocator> m_attributeDefaults;  // 0x10
    hkArray<hkbVariableInfo, hkContainerHeapAllocator> m_variableInfos;  // 0x20
    hkArray<hkbVariableInfo, hkContainerHeapAllocator> m_characterPropertyInfos;  // 0x30
    hkArray<hkbEventInfo, hkContainerHeapAllocator> m_eventInfos;  // 0x40
    hkArray<hkbVariableBounds, hkContainerHeapAllocator> m_variableBounds;  // 0x50
    hkbVariableValueSet * m_variableInitialValues;  // 0x60
private:
    hkRefPtr<hkbBehaviorGraphStringData> m_stringData;  // 0x68
};
