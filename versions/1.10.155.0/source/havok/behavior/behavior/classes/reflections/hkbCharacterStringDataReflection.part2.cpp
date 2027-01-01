#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>

// @f4 0x1419b46b0
// hkbCharacterStringData::FileNameMeshNamePair::FileNameMeshNamePair   hkbcharacterstringdata.h:45
namespace f4m_1419b46c0 {
// src: PC_PDB_2019 0x1419b46c0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag);
    ~hkStringPtr();

    uint8_t data[0x8];
};

namespace hkbCharacterStringData {
class FileNameMeshNamePair
{
public:
    FileNameMeshNamePair(hkFinishLoadedObjectFlag);

    hkStringPtr m_fileName;   // 00
    hkStringPtr m_meshName;   // 08
};
}


hkbCharacterStringData::FileNameMeshNamePair::FileNameMeshNamePair(hkFinishLoadedObjectFlag flag)
    : m_fileName(flag), m_meshName(flag)
{
}
}   // namespace f4m_1419b46c0

// @f4 0x1419b46e0
// hkbCharacterStringData::hkbCharacterStringData   hkbcharacterstringdata.h:131
namespace f4m_1419b46f0 {
// src: PC_PDB_2019 0x1419b46f0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint8_t pad08[0x8];
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag);
    ~hkStringPtr();

    uint8_t data[0x8];
};

class hkbCharacterStringData : public hkReferencedObject
{
public:
    hkbCharacterStringData(hkFinishLoadedObjectFlag);

    uint8_t m_skinNames[0x10];   // 10 hkArray<hkbCharacterStringData::FileNameMeshNamePair,hkContainerHeapAllocator>
    uint8_t m_boneAttachmentNames[0x10];   // 20 hkArray<hkbCharacterStringData::FileNameMeshNamePair,hkContainerHeapAllocator>
    uint8_t m_animationBundleNameData[0x10];   // 30 hkArray<hkbAssetBundleStringData,hkContainerHeapAllocator>
    uint8_t m_animationBundleFilenameData[0x10];   // 40 hkArray<hkbAssetBundleStringData,hkContainerHeapAllocator>
    uint8_t m_characterPropertyNames[0x10];   // 50 hkArray<hkStringPtr,hkContainerHeapAllocator>
    uint8_t m_retargetingSkeletonMapperFilenames[0x10];   // 60 hkArray<hkStringPtr,hkContainerHeapAllocator>
    uint8_t m_lodNames[0x10];   // 70 hkArray<hkStringPtr,hkContainerHeapAllocator>
    uint8_t m_mirroredSyncPointSubstringsA[0x10];   // 80 hkArray<hkStringPtr,hkContainerHeapAllocator>
    uint8_t m_mirroredSyncPointSubstringsB[0x10];   // 90 hkArray<hkStringPtr,hkContainerHeapAllocator>
    hkStringPtr m_name;   // A0
    hkStringPtr m_rigName;   // A8
    hkStringPtr m_ragdollName;   // B0
    hkStringPtr m_behaviorFilename;   // B8
    hkStringPtr m_luaScriptOnCharacterActivated;   // C0
    hkStringPtr m_luaScriptOnCharacterDeactivated;   // C8
    uint8_t m_luaFiles[0x10];   // D0 hkArray<hkStringPtr,hkContainerHeapAllocator>
};

hkbCharacterStringData::hkbCharacterStringData(hkFinishLoadedObjectFlag flag)
    : m_name(flag), m_rigName(flag), m_ragdollName(flag), m_behaviorFilename(flag), m_luaScriptOnCharacterActivated(flag), m_luaScriptOnCharacterDeactivated(flag)
{
}
}   // namespace f4m_1419b46f0

// @f4 0x1419b4930
// hkbCharacterStringData::~hkbCharacterStringData
namespace f4m_1419b4940 {
class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};

class hkStringPtr {
public:
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjArray() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    uint64_t unk08;
};

class hkbCharacterStringData : public hkReferencedObject {
public:
    struct FileNameMeshNamePair {
        hkStringPtr m_fileName;
        hkStringPtr m_meshName;
    };

    struct AssetBundle {
        hkStringPtr m_name;
        hkObjArray<hkStringPtr> m_assets;
        __forceinline ~AssetBundle() {}
    };

    hkObjArray<FileNameMeshNamePair> m_deformableSkinNames;
    hkObjArray<FileNameMeshNamePair> m_rigidSkinNames;
    hkObjArray<AssetBundle> m_animationBundleNames;
    hkObjArray<AssetBundle> m_animationBundleFilenames;
    hkObjArray<hkStringPtr> m_characterPropertyNames;
    hkObjArray<hkStringPtr> m_retargetingSkeletonMapperFilenames;
    hkObjArray<hkStringPtr> m_lodNames;
    hkObjArray<hkStringPtr> m_mirroredSyncPointSubstringsA;
    hkObjArray<hkStringPtr> m_mirroredSyncPointSubstringsB;
    hkStringPtr m_name;
    hkStringPtr m_rigName;
    hkStringPtr m_ragdollName;
    hkStringPtr m_ragdollInstanceName;
    hkStringPtr m_behaviorFilename;
    hkStringPtr m_luaScriptOnCharacterActivated;
    hkObjArray<hkStringPtr> m_luaFiles;

};

// src: PC_PDB_2019 0x1419b4940
template <class T>
void instantiateDestructor(T* p) { p->T::~T(); }
template void instantiateDestructor<hkbCharacterStringData>(hkbCharacterStringData*);
}   // namespace f4m_1419b4940
