#pragma once
#include "havok/behavior/behavior/variables/hkbvariablebindingsetutils.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/variables/hkbvariablebindingset.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkbVariableInfo;
struct hkContainerHeapAllocator;

namespace `anonymous-namespace' {

class BindingInfo : public hkReferencedObject {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void prepare(const hkbSyncVariableSetup &);
    hkbSyncVariableSetup m_patchedVariableSetup;  // 0x10
    hkbVariableBindingSet m_patchedBindingSet;  // 0x60
    hkArray<int, hkContainerHeapAllocator> m_variableIdMap;  // 0x88
    hkArray<int, hkContainerHeapAllocator> m_characterPropertyIdMap;  // 0x98
    hkArray<hkbVariableInfo, hkContainerHeapAllocator> m_variableInfos;  // 0xa8
    hkArray<hkbVariableInfo, hkContainerHeapAllocator> m_characterPropertyInfos;  // 0xb8
};

}  // namespace `anonymous-namespace'
