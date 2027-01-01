#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/scene/hkxscene.h"

extern const hkClass hkxSceneClass;
extern const hkClass hkxNodeClass;
extern const hkClass hkxNodeSelectionSetClass;
extern const hkClass hkxCameraClass;
extern const hkClass hkxLightClass;
extern const hkClass hkxMeshClass;
extern const hkClass hkxMaterialClass;
extern const hkClass hkxTextureInplaceClass;
extern const hkClass hkxTextureFileClass;
extern const hkClass hkxSkinBindingClass;
extern const hkClass hkxSplineClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkxSceneTypeInfo;

static const hkInternalClassMember hkxSceneClass_Members[] = {
    {"modeller", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxScene, m_modeller), 0},
    {"asset", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxScene, m_asset), 0},
    {"sceneLength", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxScene, m_sceneLength), 0},
    {"numFrames", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxScene, m_numFrames), 0},
    {"rootNode", &hkxNodeClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkxScene, m_rootNode), 0},
    {"selectionSets", &hkxNodeSelectionSetClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkxScene, m_selectionSets), 0},
    {"cameras", &hkxCameraClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkxScene, m_cameras), 0},
    {"lights", &hkxLightClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkxScene, m_lights), 0},
    {"meshes", &hkxMeshClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkxScene, m_meshes), 0},
    {"materials", &hkxMaterialClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkxScene, m_materials), 0},
    {"inplaceTextures", &hkxTextureInplaceClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkxScene, m_inplaceTextures), 0},
    {"externalTextures", &hkxTextureFileClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkxScene, m_externalTextures), 0},
    {"skinBindings", &hkxSkinBindingClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkxScene, m_skinBindings), 0},
    {"splines", &hkxSplineClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkxScene, m_splines), 0},
    {"appliedTransform", 0, 0, hkClassMember::TYPE_MATRIX3, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxScene, m_appliedTransform), 0},
};

namespace {
struct hkxScene_DefaultStruct {
    int s_defaultOffsets[15];
    float m_appliedTransform[12];
};
const hkxScene_DefaultStruct hkxScene_Default = {
    {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, HK_OFFSET_OF(hkxScene_DefaultStruct, m_appliedTransform)},
    {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f},
};
}  // namespace

const hkClass hkxSceneClass(
    "hkxScene",
    &hkReferencedObjectClass,
    sizeof(hkxScene),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxSceneClass_Members),
    15,
    &hkxScene_Default,
    0,
    0,
    2);

const hkClass &hkxScene::staticClass() {
    return hkxSceneClass;
}

static void finishLoadedObjecthkxScene(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxScene(f);
}

static void cleanupLoadedObjecthkxScene(void *p) {
    static_cast<hkxScene *>(p)->~hkxScene();
}

static const void *getVtablehkxScene() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkxScene)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkxScene(f);
    return u.pointer;
}

const hkTypeInfo hkxSceneTypeInfo(
    "hkxScene",
    "!hkxScene",
    finishLoadedObjecthkxScene,
    cleanupLoadedObjecthkxScene,
    getVtablehkxScene(),
    sizeof(hkxScene));
