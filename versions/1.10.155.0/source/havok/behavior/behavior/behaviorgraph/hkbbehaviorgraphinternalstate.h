#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalueset.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbNodeInternalStateInfo;
class hkbReferencedGeneratorSyncInfo;
class hkbVariableValueSet;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbNodeInternalStateInfo : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbNodeInternalStateInfo);
    static const hkClass & staticClass();

    hkbNodeInternalStateInfo(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_syncInfo(flag), m_name(flag), m_internalState(flag) {}

    hkbNodeInternalStateInfo() {}
    static const hkInternalClassMember Members[0];
    hkRefPtr<hkbReferencedGeneratorSyncInfo> m_syncInfo;  // 0x10
    hkStringPtr m_name;  // 0x18
    hkRefPtr<hkReferencedObject> m_internalState;  // 0x20
    unsigned short m_nodeId;  // 0x28
    hkBool m_hasActivateBeenCalled;  // 0x2a
    hkBool m_isModifierEnabled;  // 0x2b
};

class hkbBehaviorGraphInternalState : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbBehaviorGraphInternalState);
    static const hkClass & staticClass();

    hkbBehaviorGraphInternalState(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_nodeInternalStateInfos(flag), m_variableValueSet(flag) {}

    hkbBehaviorGraphInternalState() {}
    static const hkInternalClassMember Members[0];
    hkArray<hkRefPtr<hkbNodeInternalStateInfo>, hkContainerHeapAllocator> m_nodeInternalStateInfos;  // 0x10
    hkRefPtr<hkbVariableValueSet> m_variableValueSet;  // 0x20
};
