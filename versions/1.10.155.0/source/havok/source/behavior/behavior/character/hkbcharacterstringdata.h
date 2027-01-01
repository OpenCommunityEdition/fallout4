#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/utilities/utils/hkbassetloader.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkbAssetBundleStringData;

class hkbCharacterStringData : public hkReferencedObject {
public:
    struct FileNameMeshNamePair {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(FileNameMeshNamePair);
        static const hkClass & staticClass();
        FileNameMeshNamePair(hkFinishLoadedObjectFlag flag) : m_fileName(flag), m_meshName(flag) {}
        FileNameMeshNamePair(hkStringPtr);
        FileNameMeshNamePair();
        static const hkInternalClassMember Members[0];
        hkStringPtr m_fileName;  // 0x0
        hkStringPtr m_meshName;  // 0x8
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkbCharacterStringData);
    static const hkClass & staticClass();

    hkbCharacterStringData(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_skinNames(flag), m_boneAttachmentNames(flag), m_animationBundleNameData(flag),
          m_animationBundleFilenameData(flag), m_characterPropertyNames(flag), m_retargetingSkeletonMapperFilenames(flag),
          m_lodNames(flag), m_mirroredSyncPointSubstringsA(flag), m_mirroredSyncPointSubstringsB(flag), m_name(flag), m_rigName(flag),
          m_ragdollName(flag), m_behaviorFilename(flag), m_luaScriptOnCharacterActivated(flag), m_luaScriptOnCharacterDeactivated(flag),
          m_luaFiles(flag) {}

    hkbCharacterStringData();
    static const hkInternalClassMember Members[0];
    hkArray<hkbCharacterStringData::FileNameMeshNamePair, hkContainerHeapAllocator> m_skinNames;  // 0x10
    hkArray<hkbCharacterStringData::FileNameMeshNamePair, hkContainerHeapAllocator> m_boneAttachmentNames;  // 0x20
    hkArray<hkbAssetBundleStringData, hkContainerHeapAllocator> m_animationBundleNameData;  // 0x30
    hkArray<hkbAssetBundleStringData, hkContainerHeapAllocator> m_animationBundleFilenameData;  // 0x40
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_characterPropertyNames;  // 0x50
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_retargetingSkeletonMapperFilenames;  // 0x60
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_lodNames;  // 0x70
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_mirroredSyncPointSubstringsA;  // 0x80
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_mirroredSyncPointSubstringsB;  // 0x90
    hkStringPtr m_name;  // 0xa0
    hkStringPtr m_rigName;  // 0xa8
    hkStringPtr m_ragdollName;  // 0xb0
    hkStringPtr m_behaviorFilename;  // 0xb8
    hkStringPtr m_luaScriptOnCharacterActivated;  // 0xc0
    hkStringPtr m_luaScriptOnCharacterDeactivated;  // 0xc8
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_luaFiles;  // 0xd0
};
