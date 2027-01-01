#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/extensions/destruction/serialization/hknpdestructionshapeproperties.h"

extern const hkClass hknpDestructionShapePropertiesClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hknpDestructionShapePropertiesTypeInfo;

static const hkInternalClassMember hknpDestructionShapePropertiesClass_Members[] = {
    {"worldFromShape", 0, 0, hkClassMember::TYPE_TRANSFORM, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpDestructionShapeProperties, m_worldFromShape), 0},
    {"isHierarchicalCompound", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpDestructionShapeProperties, m_isHierarchicalCompound), 0},
    {"hasDestructionShapes", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpDestructionShapeProperties, m_hasDestructionShapes), 0},
};

const hkClass hknpDestructionShapePropertiesClass(
    "hknpDestructionShapeProperties",
    &hkReferencedObjectClass,
    sizeof(hknpDestructionShapeProperties),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpDestructionShapePropertiesClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hknpDestructionShapeProperties::staticClass() {
    return hknpDestructionShapePropertiesClass;
}

static void finishLoadedObjecthknpDestructionShapeProperties(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpDestructionShapeProperties(f);
}

static void cleanupLoadedObjecthknpDestructionShapeProperties(void *p) {
    static_cast<hknpDestructionShapeProperties *>(p)->~hknpDestructionShapeProperties();
}

static const void *getVtablehknpDestructionShapeProperties() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpDestructionShapeProperties)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpDestructionShapeProperties(f);
    return u.pointer;
}

const hkTypeInfo hknpDestructionShapePropertiesTypeInfo(
    "hknpDestructionShapeProperties",
    "!hknpDestructionShapeProperties",
    finishLoadedObjecthknpDestructionShapeProperties,
    cleanupLoadedObjecthknpDestructionShapeProperties,
    getVtablehknpDestructionShapeProperties(),
    sizeof(hknpDestructionShapeProperties));
