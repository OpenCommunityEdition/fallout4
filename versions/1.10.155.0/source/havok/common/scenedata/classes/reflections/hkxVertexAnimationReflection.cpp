#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/mesh/hkxvertexanimation.h"

extern const hkClass hkxVertexAnimationClass;
extern const hkClass hkxVertexAnimationUsageMapClass;
extern const hkTypeInfo hkxVertexAnimationUsageMapTypeInfo;
extern const hkClass hkxVertexBufferClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkxVertexAnimationTypeInfo;

static const hkInternalClassMember hkxVertexAnimation_UsageMapClass_Members[] = {
    {"use", 0, 0, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hkxVertexAnimation::UsageMap, m_use), 0},
    {"useIndexOrig", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxVertexAnimation::UsageMap, m_useIndexOrig), 0},
    {"useIndexLocal", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxVertexAnimation::UsageMap, m_useIndexLocal), 0},
};

const hkClass hkxVertexAnimationUsageMapClass(
    "hkxVertexAnimationUsageMap",
    0,
    sizeof(hkxVertexAnimation::UsageMap),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxVertexAnimation_UsageMapClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hkxVertexAnimation::UsageMap::staticClass() {
    return hkxVertexAnimationUsageMapClass;
}

static void cleanupLoadedObjecthkxVertexAnimationUsageMap(void *p) {
    static_cast<hkxVertexAnimation::UsageMap *>(p)->~UsageMap();
}

const hkTypeInfo hkxVertexAnimationUsageMapTypeInfo(
    "hkxVertexAnimationUsageMap",
    "!hkxVertexAnimation::UsageMap",
    0,
    cleanupLoadedObjecthkxVertexAnimationUsageMap,
    0,
    sizeof(hkxVertexAnimation::UsageMap));

static const hkInternalClassMember hkxVertexAnimationClass_Members[] = {
    {"time", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxVertexAnimation, m_time), 0},
    {"vertData", &hkxVertexBufferClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxVertexAnimation, m_vertData), 0},
    {"vertexIndexMap", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT32, 0, 0, HK_OFFSET_OF(hkxVertexAnimation, m_vertexIndexMap), 0},
    {"componentMap", &hkxVertexAnimationUsageMapClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkxVertexAnimation, m_componentMap), 0},
};

const hkClass hkxVertexAnimationClass(
    "hkxVertexAnimation",
    &hkReferencedObjectClass,
    sizeof(hkxVertexAnimation),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxVertexAnimationClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hkxVertexAnimation::staticClass() {
    return hkxVertexAnimationClass;
}

static void finishLoadedObjecthkxVertexAnimation(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxVertexAnimation(f);
}

static void cleanupLoadedObjecthkxVertexAnimation(void *p) {
    static_cast<hkxVertexAnimation *>(p)->~hkxVertexAnimation();
}

static const void *getVtablehkxVertexAnimation() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkxVertexAnimation)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkxVertexAnimation(f);
    return u.pointer;
}

const hkTypeInfo hkxVertexAnimationTypeInfo(
    "hkxVertexAnimation",
    "!hkxVertexAnimation",
    finishLoadedObjecthkxVertexAnimation,
    cleanupLoadedObjecthkxVertexAnimation,
    getVtablehkxVertexAnimation(),
    sizeof(hkxVertexAnimation));
