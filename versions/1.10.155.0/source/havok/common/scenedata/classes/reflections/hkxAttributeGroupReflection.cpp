#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/attributes/hkxattributegroup.h"

extern const hkClass hkxAttributeGroupClass;
extern const hkClass hkxAttributeClass;
extern const hkTypeInfo hkxAttributeGroupTypeInfo;

static const hkInternalClassMember hkxAttributeGroupClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxAttributeGroup, m_name), 0},
    {"attributes", &hkxAttributeClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkxAttributeGroup, m_attributes), 0},
};

const hkClass hkxAttributeGroupClass(
    "hkxAttributeGroup",
    0,
    sizeof(hkxAttributeGroup),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxAttributeGroupClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkxAttributeGroup::staticClass() {
    return hkxAttributeGroupClass;
}

static void finishLoadedObjecthkxAttributeGroup(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxAttributeGroup(f);
}

static void cleanupLoadedObjecthkxAttributeGroup(void *p) {
    static_cast<hkxAttributeGroup *>(p)->~hkxAttributeGroup();
}

const hkTypeInfo hkxAttributeGroupTypeInfo(
    "hkxAttributeGroup",
    "!hkxAttributeGroup",
    finishLoadedObjecthkxAttributeGroup,
    cleanupLoadedObjecthkxAttributeGroup,
    0,
    sizeof(hkxAttributeGroup));
