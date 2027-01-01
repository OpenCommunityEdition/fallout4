#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/alignscene/hkalignscenetonodeoptions.h"

extern const hkClass hkAlignSceneToNodeOptionsClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkAlignSceneToNodeOptionsTypeInfo;

const hkInternalClassMember hkAlignSceneToNodeOptions::Members[] = {
    {"invert", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkAlignSceneToNodeOptions, m_invert), 0},
    {"transformPositionX", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkAlignSceneToNodeOptions, m_transformPositionX), 0},
    {"transformPositionY", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkAlignSceneToNodeOptions, m_transformPositionY), 0},
    {"transformPositionZ", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkAlignSceneToNodeOptions, m_transformPositionZ), 0},
    {"transformRotation", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkAlignSceneToNodeOptions, m_transformRotation), 0},
    {"transformScale", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkAlignSceneToNodeOptions, m_transformScale), 0},
    {"transformSkew", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkAlignSceneToNodeOptions, m_transformSkew), 0},
    {"keyframe", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkAlignSceneToNodeOptions, m_keyframe), 0},
    {"nodeName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkAlignSceneToNodeOptions, m_nodeName), 0},
};

const hkClass hkAlignSceneToNodeOptionsClass(
    "hkAlignSceneToNodeOptions",
    &hkReferencedObjectClass,
    sizeof(hkAlignSceneToNodeOptions),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkAlignSceneToNodeOptions::Members),
    9,
    0,
    0,
    0,
    2);

const hkClass &hkAlignSceneToNodeOptions::staticClass() {
    return hkAlignSceneToNodeOptionsClass;
}

static void finishLoadedObjecthkAlignSceneToNodeOptions(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkAlignSceneToNodeOptions(f);
}

static void cleanupLoadedObjecthkAlignSceneToNodeOptions(void *p) {
    static_cast<hkAlignSceneToNodeOptions *>(p)->~hkAlignSceneToNodeOptions();
}

static const void *getVtablehkAlignSceneToNodeOptions() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkAlignSceneToNodeOptions)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkAlignSceneToNodeOptions(f);
    return u.pointer;
}

const hkTypeInfo hkAlignSceneToNodeOptionsTypeInfo(
    "hkAlignSceneToNodeOptions",
    "!hkAlignSceneToNodeOptions",
    finishLoadedObjecthkAlignSceneToNodeOptions,
    cleanupLoadedObjecthkAlignSceneToNodeOptions,
    getVtablehkAlignSceneToNodeOptions(),
    sizeof(hkAlignSceneToNodeOptions));
