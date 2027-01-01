#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

extern const hkClass hkbNodeClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkbBindableClass;
extern const hkTypeInfo hkbNodeTypeInfo;

static const hkInternalClassEnumItem hkbNodeGetChildrenFlagBitsEnumItems[] = {
    {1, "FLAG_ACTIVE_ONLY"},
    {4, "FLAG_GENERATORS_ONLY"},
    {8, "FLAG_IGNORE_REFERENCED_BEHAVIORS"},
};

static const hkInternalClassEnumItem hkbNodeCloneStateEnumItems[] = {
    {0, "CLONE_STATE_DEFAULT"},
    {1, "CLONE_STATE_TEMPLATE"},
    {2, "CLONE_STATE_CLONE"},
};

static const hkInternalClassEnumItem hkbNodeTemplateOrCloneEnumItems[] = {
    {0, "NODE_IS_TEMPLATE"},
    {1, "NODE_IS_CLONE"},
};

static const hkInternalClassEnum hkbNodeEnums[] = {
    {"GetChildrenFlagBits", hkbNodeGetChildrenFlagBitsEnumItems, 3, 0, 0},
    {"CloneState", hkbNodeCloneStateEnumItems, 3, 0, 0},
    {"TemplateOrClone", hkbNodeTemplateOrCloneEnumItems, 2, 0, 0},
};

const hkClassEnum *hkbNodeGetChildrenFlagBitsEnum = reinterpret_cast<const hkClassEnum *>(&hkbNodeEnums[0]);
const hkClassEnum *hkbNodeCloneStateEnum = reinterpret_cast<const hkClassEnum *>(&hkbNodeEnums[1]);
const hkClassEnum *hkbNodeTemplateOrCloneEnum = reinterpret_cast<const hkClassEnum *>(&hkbNodeEnums[2]);

static const hkbRoleAttribute hkbNode_userData_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_HIDDEN};
static const hkInternalCustomAttributes::Attribute hkbNode_userData_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbNode_userData_hkbRoleAttribute, &hkbRoleAttributeClass},
};
static const hkInternalCustomAttributes hkbNode_userData_Attributes = {hkbNode_userData_AttributesList, 1};

static const hkbRoleAttribute hkbNode_name_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_HIDDEN};
static const hkInternalCustomAttributes::Attribute hkbNode_name_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbNode_name_hkbRoleAttribute, &hkbRoleAttributeClass},
};
static const hkInternalCustomAttributes hkbNode_name_Attributes = {hkbNode_name_AttributesList, 1};

const hkInternalClassMember hkbNode::Members[] = {
    {"userData", 0, 0, hkClassMember::TYPE_ULONG, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbNode, m_userData), &hkbNode_userData_Attributes},
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbNode, m_name), &hkbNode_name_Attributes},
    {"id", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbNode, m_id), 0},
    {"cloneState", 0, 0, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbNode, m_cloneState), 0},
    {"type", 0, 0, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbNode, m_type), 0},
    {"nodeInfo", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbNode, m_nodeInfo), 0},
};

const hkClass hkbNodeClass(
    "hkbNode",
    &hkbBindableClass,
    sizeof(hkbNode),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbNodeEnums),
    3,
    reinterpret_cast<const hkClassMember *>(hkbNode::Members),
    6,
    0,
    0,
    0,
    1);

const hkClass &hkbNode::staticClass() {
    return hkbNodeClass;
}

static void finishLoadedObjecthkbNode(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbNode(f);
}

static void cleanupLoadedObjecthkbNode(void *p) {
    static_cast<hkbNode *>(p)->~hkbNode();
}

static const void *getVtablehkbNode() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbNode)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbNode(f);
    return u.pointer;
}

const hkTypeInfo hkbNodeTypeInfo(
    "hkbNode",
    "!hkbNode",
    finishLoadedObjecthkbNode,
    cleanupLoadedObjecthkbNode,
    getVtablehkbNode(),
    sizeof(hkbNode));
