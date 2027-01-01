#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbProjectStringData : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbProjectStringData);
    static const hkClass & staticClass();

    hkbProjectStringData(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_animationFilenames(flag), m_behaviorFilenames(flag), m_characterFilenames(flag), m_eventNames(flag),
          m_animationPath(flag), m_behaviorPath(flag), m_characterPath(flag), m_scriptsPath(flag), m_fullPathToSource(flag),
          m_rootPath(flag) {}

    hkbProjectStringData();
    static const hkInternalClassMember Members[0];
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_animationFilenames;  // 0x10
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_behaviorFilenames;  // 0x20
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_characterFilenames;  // 0x30
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_eventNames;  // 0x40
    hkStringPtr m_animationPath;  // 0x50
    hkStringPtr m_behaviorPath;  // 0x58
    hkStringPtr m_characterPath;  // 0x60
    hkStringPtr m_scriptsPath;  // 0x68
    hkStringPtr m_fullPathToSource;  // 0x70
    hkStringPtr m_rootPath;  // 0x78
};
