#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbNodeInternalStateInfo(hkFinishLoadedObjectFlag);
    hkbNodeInternalStateInfo();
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbBehaviorGraphInternalState(hkFinishLoadedObjectFlag);
    hkbBehaviorGraphInternalState();
    static const hkInternalClassMember Members[0];
    hkArray<hkRefPtr<hkbNodeInternalStateInfo>, hkContainerHeapAllocator> m_nodeInternalStateInfos;  // 0x10
    hkRefPtr<hkbVariableValueSet> m_variableValueSet;  // 0x20
};
