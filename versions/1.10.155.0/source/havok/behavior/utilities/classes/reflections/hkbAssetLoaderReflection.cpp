#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/utilities/utils/hkbassetloader.h"

extern const hkClass hkbAssetBundleStringDataClass;
extern const hkClass hkbAssetBundleClass;
extern const hkClass hkReferencedObjectClass;
extern const hkClassEnum *hkbAssetBundleBundleTypeEnum;
extern const hkTypeInfo hkbAssetBundleTypeInfo;
extern const hkTypeInfo hkbAssetBundleStringDataTypeInfo;

static const hkInternalClassEnumItem hkbAssetBundleBundleTypeEnumItems[] = {
    {0, "ANIMATION_BUNDLE"},
};

static const hkInternalClassEnum hkbAssetBundleEnums[] = {
    {"BundleType", hkbAssetBundleBundleTypeEnumItems, 1, 0, 0},
};

const hkClassEnum *hkbAssetBundleBundleTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkbAssetBundleEnums[0]);

static const hkInternalClassMember hkbAssetBundleClass_Members[] = {
    {"assets", &hkReferencedObjectClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkbAssetBundle, m_assets), 0},
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbAssetBundle, m_name), 0},
    {"type", 0, hkbAssetBundleBundleTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbAssetBundle, m_type), 0},
};

const hkClass hkbAssetBundleClass(
    "hkbAssetBundle",
    &hkReferencedObjectClass,
    sizeof(hkbAssetBundle),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbAssetBundleEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkbAssetBundleClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hkbAssetBundle::staticClass() {
    return hkbAssetBundleClass;
}

static void finishLoadedObjecthkbAssetBundle(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbAssetBundle(f);
}

static void cleanupLoadedObjecthkbAssetBundle(void *p) {
    static_cast<hkbAssetBundle *>(p)->~hkbAssetBundle();
}

static const void *getVtablehkbAssetBundle() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbAssetBundle)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbAssetBundle(f);
    return u.pointer;
}

const hkTypeInfo hkbAssetBundleTypeInfo(
    "hkbAssetBundle",
    "!hkbAssetBundle",
    finishLoadedObjecthkbAssetBundle,
    cleanupLoadedObjecthkbAssetBundle,
    getVtablehkbAssetBundle(),
    sizeof(hkbAssetBundle));

static const hkInternalClassMember hkbAssetBundleStringDataClass_Members[] = {
    {"bundleName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbAssetBundleStringData, m_bundleName), 0},
    {"assetNames", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRINGPTR, 0, 0, HK_OFFSET_OF(hkbAssetBundleStringData, m_assetNames), 0},
};

const hkClass hkbAssetBundleStringDataClass(
    "hkbAssetBundleStringData",
    0,
    sizeof(hkbAssetBundleStringData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbAssetBundleStringDataClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkbAssetBundleStringData::staticClass() {
    return hkbAssetBundleStringDataClass;
}

static void finishLoadedObjecthkbAssetBundleStringData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbAssetBundleStringData(f);
}

static void cleanupLoadedObjecthkbAssetBundleStringData(void *p) {
    static_cast<hkbAssetBundleStringData *>(p)->~hkbAssetBundleStringData();
}

const hkTypeInfo hkbAssetBundleStringDataTypeInfo(
    "hkbAssetBundleStringData",
    "!hkbAssetBundleStringData",
    finishLoadedObjecthkbAssetBundleStringData,
    cleanupLoadedObjecthkbAssetBundleStringData,
    0,
    sizeof(hkbAssetBundleStringData));
