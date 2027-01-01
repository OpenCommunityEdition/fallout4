#include "havok/cloth/setup/operator/skin/hclskinsetupobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclSkinSetupObjectClass;
extern const hkClass hclTransformSetSetupObjectClass;
extern const hkClass hclBufferSetupObjectClass;
extern const hkClass hclVertexSelectionInputClass;
extern const hkClass hclOperatorSetupObjectClass;
extern const hkTypeInfo hclSkinSetupObjectTypeInfo;

static const hkInternalClassMember hclSkinSetupObjectClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSkinSetupObject, m_name), 0},
    {"transformSetSetup", &hclTransformSetSetupObjectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclSkinSetupObject, m_transformSetSetup), 0},
    {"referenceBufferSetup", &hclBufferSetupObjectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclSkinSetupObject, m_referenceBufferSetup), 0},
    {"outputBufferSetup", &hclBufferSetupObjectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclSkinSetupObject, m_outputBufferSetup), 0},
    {"vertexSelection", &hclVertexSelectionInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSkinSetupObject, m_vertexSelection), 0},
    {"skinNormals", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSkinSetupObject, m_skinNormals), 0},
    {"skinTangents", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSkinSetupObject, m_skinTangents), 0},
    {"skinBiTangents", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSkinSetupObject, m_skinBiTangents), 0},
    {"useDualQuaternionMethod", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSkinSetupObject, m_useDualQuaternionMethod), 0},
};

const hkClass hclSkinSetupObjectClass(
    "hclSkinSetupObject",
    &hclOperatorSetupObjectClass,
    sizeof(hclSkinSetupObject),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclSkinSetupObjectClass_Members),
    9,
    0,
    0,
    0,
    1);

const hkClass &hclSkinSetupObject::staticClass() {
    return hclSkinSetupObjectClass;
}

static void finishLoadedObjecthclSkinSetupObject(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclSkinSetupObject(f);
}

static void cleanupLoadedObjecthclSkinSetupObject(void *p) {
    static_cast<hclSkinSetupObject *>(p)->~hclSkinSetupObject();
}

static const void *getVtablehclSkinSetupObject() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclSkinSetupObject)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclSkinSetupObject(f);
    return u.pointer;
}

const hkTypeInfo hclSkinSetupObjectTypeInfo(
    "hclSkinSetupObject",
    "!hclSkinSetupObject",
    finishLoadedObjecthclSkinSetupObject,
    cleanupLoadedObjecthclSkinSetupObject,
    getVtablehclSkinSetupObject(),
    sizeof(hclSkinSetupObject));
