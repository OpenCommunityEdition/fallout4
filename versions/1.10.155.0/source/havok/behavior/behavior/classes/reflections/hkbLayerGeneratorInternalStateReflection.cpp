#include "havok/behavior/behavior/generator/blender/layer/hkblayergeneratorinternalstate.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbLayerGeneratorInternalStateClass;
extern const hkClass hkbLayerGeneratorLayerInternalStateClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbLayerGeneratorInternalStateTypeInfo;

static const hkInternalClassMember hkbLayerGeneratorInternalStateClass_Members[] = {
    {"numActiveLayers", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbLayerGeneratorInternalState, m_numActiveLayers), 0},
    {"layerInternalStates", &hkbLayerGeneratorLayerInternalStateClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbLayerGeneratorInternalState, m_layerInternalStates), 0},
    {"initSync", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbLayerGeneratorInternalState, m_initSync), 0},
};

const hkClass hkbLayerGeneratorInternalStateClass(
    "hkbLayerGeneratorInternalState",
    &hkReferencedObjectClass,
    sizeof(hkbLayerGeneratorInternalState),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbLayerGeneratorInternalStateClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hkbLayerGeneratorInternalState::staticClass() {
    return hkbLayerGeneratorInternalStateClass;
}

static void finishLoadedObjecthkbLayerGeneratorInternalState(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbLayerGeneratorInternalState(f);
}

static void cleanupLoadedObjecthkbLayerGeneratorInternalState(void *p) {
    static_cast<hkbLayerGeneratorInternalState *>(p)->~hkbLayerGeneratorInternalState();
}

static const void *getVtablehkbLayerGeneratorInternalState() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbLayerGeneratorInternalState)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbLayerGeneratorInternalState(f);
    return u.pointer;
}

const hkTypeInfo hkbLayerGeneratorInternalStateTypeInfo(
    "hkbLayerGeneratorInternalState",
    "!hkbLayerGeneratorInternalState",
    finishLoadedObjecthkbLayerGeneratorInternalState,
    cleanupLoadedObjecthkbLayerGeneratorInternalState,
    getVtablehkbLayerGeneratorInternalState(),
    sizeof(hkbLayerGeneratorInternalState));
