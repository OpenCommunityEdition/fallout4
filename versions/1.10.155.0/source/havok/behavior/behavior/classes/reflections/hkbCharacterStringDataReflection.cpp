#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/character/hkbcharacterstringdata.h"

extern const hkClass hkbCharacterStringDataClass;
extern const hkClass hkbCharacterStringDataFileNameMeshNamePairClass;
extern const hkTypeInfo hkbCharacterStringDataFileNameMeshNamePairTypeInfo;
extern const hkClass hkbAssetBundleStringDataClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbCharacterStringDataTypeInfo;

static const hkInternalClassMember hkbCharacterStringData_FileNameMeshNamePairClass_Members[] = {
    {"fileName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterStringData::FileNameMeshNamePair, m_fileName), 0},
    {"meshName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterStringData::FileNameMeshNamePair, m_meshName), 0},
};

const hkClass hkbCharacterStringDataFileNameMeshNamePairClass(
    "hkbCharacterStringDataFileNameMeshNamePair",
    0,
    sizeof(hkbCharacterStringData::FileNameMeshNamePair),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbCharacterStringData_FileNameMeshNamePairClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkbCharacterStringData::FileNameMeshNamePair::staticClass() {
    return hkbCharacterStringDataFileNameMeshNamePairClass;
}

static void finishLoadedObjecthkbCharacterStringDataFileNameMeshNamePair(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbCharacterStringData::FileNameMeshNamePair(f);
}

static void cleanupLoadedObjecthkbCharacterStringDataFileNameMeshNamePair(void *p) {
    static_cast<hkbCharacterStringData::FileNameMeshNamePair *>(p)->~FileNameMeshNamePair();
}

const hkTypeInfo hkbCharacterStringDataFileNameMeshNamePairTypeInfo(
    "hkbCharacterStringDataFileNameMeshNamePair",
    "!hkbCharacterStringData::FileNameMeshNamePair",
    finishLoadedObjecthkbCharacterStringDataFileNameMeshNamePair,
    cleanupLoadedObjecthkbCharacterStringDataFileNameMeshNamePair,
    0,
    sizeof(hkbCharacterStringData::FileNameMeshNamePair));

static const hkInternalClassMember hkbCharacterStringDataClass_Members[] = {
    {"skinNames", &hkbCharacterStringDataFileNameMeshNamePairClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbCharacterStringData, m_skinNames), 0},
    {"boneAttachmentNames", &hkbCharacterStringDataFileNameMeshNamePairClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbCharacterStringData, m_boneAttachmentNames), 0},
    {"animationBundleNameData", &hkbAssetBundleStringDataClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbCharacterStringData, m_animationBundleNameData), 0},
    {"animationBundleFilenameData", &hkbAssetBundleStringDataClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbCharacterStringData, m_animationBundleFilenameData), 0},
    {"characterPropertyNames", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRINGPTR, 0, 0, HK_OFFSET_OF(hkbCharacterStringData, m_characterPropertyNames), 0},
    {"retargetingSkeletonMapperFilenames", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRINGPTR, 0, 0, HK_OFFSET_OF(hkbCharacterStringData, m_retargetingSkeletonMapperFilenames), 0},
    {"lodNames", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRINGPTR, 0, 0, HK_OFFSET_OF(hkbCharacterStringData, m_lodNames), 0},
    {"mirroredSyncPointSubstringsA", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRINGPTR, 0, 0, HK_OFFSET_OF(hkbCharacterStringData, m_mirroredSyncPointSubstringsA), 0},
    {"mirroredSyncPointSubstringsB", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRINGPTR, 0, 0, HK_OFFSET_OF(hkbCharacterStringData, m_mirroredSyncPointSubstringsB), 0},
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterStringData, m_name), 0},
    {"rigName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterStringData, m_rigName), 0},
    {"ragdollName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterStringData, m_ragdollName), 0},
    {"behaviorFilename", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterStringData, m_behaviorFilename), 0},
    {"luaScriptOnCharacterActivated", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterStringData, m_luaScriptOnCharacterActivated), 0},
    {"luaScriptOnCharacterDeactivated", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterStringData, m_luaScriptOnCharacterDeactivated), 0},
    {"luaFiles", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRINGPTR, 0, 0, HK_OFFSET_OF(hkbCharacterStringData, m_luaFiles), 0},
};

const hkClass hkbCharacterStringDataClass(
    "hkbCharacterStringData",
    &hkReferencedObjectClass,
    sizeof(hkbCharacterStringData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbCharacterStringDataClass_Members),
    16,
    0,
    0,
    0,
    9);

const hkClass &hkbCharacterStringData::staticClass() {
    return hkbCharacterStringDataClass;
}

static void finishLoadedObjecthkbCharacterStringData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbCharacterStringData(f);
}

static void cleanupLoadedObjecthkbCharacterStringData(void *p) {
    static_cast<hkbCharacterStringData *>(p)->~hkbCharacterStringData();
}

static const void *getVtablehkbCharacterStringData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbCharacterStringData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbCharacterStringData(f);
    return u.pointer;
}

const hkTypeInfo hkbCharacterStringDataTypeInfo(
    "hkbCharacterStringData",
    "!hkbCharacterStringData",
    finishLoadedObjecthkbCharacterStringData,
    cleanupLoadedObjecthkbCharacterStringData,
    getVtablehkbCharacterStringData(),
    sizeof(hkbCharacterStringData));
