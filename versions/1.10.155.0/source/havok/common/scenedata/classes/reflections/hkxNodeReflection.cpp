#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/graph/hkxnode.h"

extern const hkClass hkxNodeAnnotationDataClass;
extern const hkClass hkxNodeClass;
extern const hkTypeInfo hkxNodeAnnotationDataTypeInfo;
extern const hkClass hkReferencedObjectClass;
extern const hkClass hkxAttributeHolderClass;
extern const hkTypeInfo hkxNodeTypeInfo;

static const hkInternalClassMember hkxNode_AnnotationDataClass_Members[] = {
    {"time", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxNode::AnnotationData, m_time), 0},
    {"description", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxNode::AnnotationData, m_description), 0},
};

const hkClass hkxNodeAnnotationDataClass(
    "hkxNodeAnnotationData",
    0,
    sizeof(hkxNode::AnnotationData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxNode_AnnotationDataClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkxNode::AnnotationData::staticClass() {
    return hkxNodeAnnotationDataClass;
}

static void finishLoadedObjecthkxNodeAnnotationData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxNode::AnnotationData(f);
}

static void cleanupLoadedObjecthkxNodeAnnotationData(void *p) {
    static_cast<hkxNode::AnnotationData *>(p)->~AnnotationData();
}

const hkTypeInfo hkxNodeAnnotationDataTypeInfo(
    "hkxNodeAnnotationData",
    "!hkxNode::AnnotationData",
    finishLoadedObjecthkxNodeAnnotationData,
    cleanupLoadedObjecthkxNodeAnnotationData,
    0,
    sizeof(hkxNode::AnnotationData));

static const hkInternalClassMember hkxNodeClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxNode, m_name), 0},
    {"object", &hkReferencedObjectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkxNode, m_object), 0},
    {"keyFrames", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_MATRIX4, 0, 0, HK_OFFSET_OF(hkxNode, m_keyFrames), 0},
    {"children", &hkxNodeClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkxNode, m_children), 0},
    {"annotations", &hkxNodeAnnotationDataClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkxNode, m_annotations), 0},
    {"linearKeyFrameHints", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hkxNode, m_linearKeyFrameHints), 0},
    {"userProperties", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxNode, m_userProperties), 0},
    {"selected", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxNode, m_selected), 0},
    {"bone", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxNode, m_bone), 0},
};

const hkClass hkxNodeClass(
    "hkxNode",
    &hkxAttributeHolderClass,
    sizeof(hkxNode),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxNodeClass_Members),
    9,
    0,
    0,
    0,
    4);

const hkClass &hkxNode::staticClass() {
    return hkxNodeClass;
}

static void finishLoadedObjecthkxNode(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxNode(f);
}

static void cleanupLoadedObjecthkxNode(void *p) {
    static_cast<hkxNode *>(p)->~hkxNode();
}

static const void *getVtablehkxNode() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkxNode)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkxNode(f);
    return u.pointer;
}

const hkTypeInfo hkxNodeTypeInfo(
    "hkxNode",
    "!hkxNode",
    finishLoadedObjecthkxNode,
    cleanupLoadedObjecthkxNode,
    getVtablehkxNode(),
    sizeof(hkxNode));
