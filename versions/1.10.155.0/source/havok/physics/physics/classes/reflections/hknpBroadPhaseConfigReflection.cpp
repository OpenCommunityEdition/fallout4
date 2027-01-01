#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/collide/broadphase/hknpbroadphaseconfig.h"

extern const hkClass hknpBroadPhaseConfigLayerClass;
extern const hkClass hknpBroadPhaseConfigClass;
extern const hkClass hknpDefaultBroadPhaseConfigClass;
extern const hkTypeInfo hknpBroadPhaseConfigLayerTypeInfo;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hknpDefaultBroadPhaseConfigTypeInfo;

static const hkInternalClassMember hknpBroadPhaseConfig_LayerClass_Members[] = {
    {"collideWithLayerMask", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBroadPhaseConfig::Layer, m_collideWithLayerMask), 0},
    {"isVolatile", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBroadPhaseConfig::Layer, m_isVolatile), 0},
};

const hkClass hknpBroadPhaseConfigLayerClass(
    "hknpBroadPhaseConfigLayer",
    0,
    sizeof(hknpBroadPhaseConfig::Layer),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpBroadPhaseConfig_LayerClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hknpBroadPhaseConfig::Layer::staticClass() {
    return hknpBroadPhaseConfigLayerClass;
}

static void cleanupLoadedObjecthknpBroadPhaseConfigLayer(void *p) {
    static_cast<hknpBroadPhaseConfig::Layer *>(p)->~Layer();
}

const hkTypeInfo hknpBroadPhaseConfigLayerTypeInfo(
    "hknpBroadPhaseConfigLayer",
    "!hknpBroadPhaseConfig::Layer",
    0,
    cleanupLoadedObjecthknpBroadPhaseConfigLayer,
    0,
    sizeof(hknpBroadPhaseConfig::Layer));

const hkClass hknpBroadPhaseConfigClass(
    "hknpBroadPhaseConfig",
    &hkReferencedObjectClass,
    sizeof(hknpBroadPhaseConfig),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hknpBroadPhaseConfig::staticClass() {
    return hknpBroadPhaseConfigClass;
}

const hkInternalClassMember hknpDefaultBroadPhaseConfig::Members[] = {
    {"layers", &hknpBroadPhaseConfigLayerClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 4, 0, HK_OFFSET_OF(hknpDefaultBroadPhaseConfig, m_layers), 0},
};

const hkClass hknpDefaultBroadPhaseConfigClass(
    "hknpDefaultBroadPhaseConfig",
    &hknpBroadPhaseConfigClass,
    sizeof(hknpDefaultBroadPhaseConfig),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpDefaultBroadPhaseConfig::Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hknpDefaultBroadPhaseConfig::staticClass() {
    return hknpDefaultBroadPhaseConfigClass;
}

static void finishLoadedObjecthknpDefaultBroadPhaseConfig(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpDefaultBroadPhaseConfig(f);
}

static void cleanupLoadedObjecthknpDefaultBroadPhaseConfig(void *p) {
    static_cast<hknpDefaultBroadPhaseConfig *>(p)->~hknpDefaultBroadPhaseConfig();
}

static const void *getVtablehknpDefaultBroadPhaseConfig() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpDefaultBroadPhaseConfig)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpDefaultBroadPhaseConfig(f);
    return u.pointer;
}

const hkTypeInfo hknpDefaultBroadPhaseConfigTypeInfo(
    "hknpDefaultBroadPhaseConfig",
    "!hknpDefaultBroadPhaseConfig",
    finishLoadedObjecthknpDefaultBroadPhaseConfig,
    cleanupLoadedObjecthknpDefaultBroadPhaseConfig,
    getVtablehknpDefaultBroadPhaseConfig(),
    sizeof(hknpDefaultBroadPhaseConfig));
