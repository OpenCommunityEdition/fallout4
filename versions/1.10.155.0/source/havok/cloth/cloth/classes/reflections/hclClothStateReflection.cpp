#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/cloth/cloth/state/hclclothstate.h"

extern const hkClass hclClothStateClass;
extern const hkClass hclClothStateBufferAccessClass;
extern const hkClass hclClothStateTransformSetAccessClass;
extern const hkClass hclBufferUsageClass;
extern const hkTypeInfo hclClothStateBufferAccessTypeInfo;
extern const hkClass hclTransformSetUsageClass;
extern const hkTypeInfo hclClothStateTransformSetAccessTypeInfo;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hclClothStateTypeInfo;

static const hkInternalClassMember hclClothState_BufferAccessClass_Members[] = {
    {"bufferIndex", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclClothState::BufferAccess, m_bufferIndex), 0},
    {"bufferUsage", &hclBufferUsageClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclClothState::BufferAccess, m_bufferUsage), 0},
    {"shadowBufferIndex", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclClothState::BufferAccess, m_shadowBufferIndex), 0},
};

const hkClass hclClothStateBufferAccessClass(
    "hclClothStateBufferAccess",
    0,
    sizeof(hclClothState::BufferAccess),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclClothState_BufferAccessClass_Members),
    3,
    0,
    0,
    0,
    2);

const hkClass &hclClothState::BufferAccess::staticClass() {
    return hclClothStateBufferAccessClass;
}

static void cleanupLoadedObjecthclClothStateBufferAccess(void *p) {
    static_cast<hclClothState::BufferAccess *>(p)->~BufferAccess();
}

const hkTypeInfo hclClothStateBufferAccessTypeInfo(
    "hclClothStateBufferAccess",
    "!hclClothState::BufferAccess",
    0,
    cleanupLoadedObjecthclClothStateBufferAccess,
    0,
    sizeof(hclClothState::BufferAccess));

static const hkInternalClassMember hclClothState_TransformSetAccessClass_Members[] = {
    {"transformSetIndex", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclClothState::TransformSetAccess, m_transformSetIndex), 0},
    {"transformSetUsage", &hclTransformSetUsageClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclClothState::TransformSetAccess, m_transformSetUsage), 0},
};

const hkClass hclClothStateTransformSetAccessClass(
    "hclClothStateTransformSetAccess",
    0,
    sizeof(hclClothState::TransformSetAccess),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclClothState_TransformSetAccessClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hclClothState::TransformSetAccess::staticClass() {
    return hclClothStateTransformSetAccessClass;
}

static void finishLoadedObjecthclClothStateTransformSetAccess(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclClothState::TransformSetAccess(f);
}

static void cleanupLoadedObjecthclClothStateTransformSetAccess(void *p) {
    static_cast<hclClothState::TransformSetAccess *>(p)->~TransformSetAccess();
}

const hkTypeInfo hclClothStateTransformSetAccessTypeInfo(
    "hclClothStateTransformSetAccess",
    "!hclClothState::TransformSetAccess",
    finishLoadedObjecthclClothStateTransformSetAccess,
    cleanupLoadedObjecthclClothStateTransformSetAccess,
    0,
    sizeof(hclClothState::TransformSetAccess));

static const hkInternalClassMember hclClothStateClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclClothState, m_name), 0},
    {"operators", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hclClothState, m_operators), 0},
    {"usedBuffers", &hclClothStateBufferAccessClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclClothState, m_usedBuffers), 0},
    {"usedTransformSets", &hclClothStateTransformSetAccessClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclClothState, m_usedTransformSets), 0},
    {"usedSimCloths", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hclClothState, m_usedSimCloths), 0},
};

const hkClass hclClothStateClass(
    "hclClothState",
    &hkReferencedObjectClass,
    sizeof(hclClothState),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclClothStateClass_Members),
    5,
    0,
    0,
    0,
    1);

const hkClass &hclClothState::staticClass() {
    return hclClothStateClass;
}

static void finishLoadedObjecthclClothState(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclClothState(f);
}

static void cleanupLoadedObjecthclClothState(void *p) {
    static_cast<hclClothState *>(p)->~hclClothState();
}

static const void *getVtablehclClothState() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclClothState)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclClothState(f);
    return u.pointer;
}

const hkTypeInfo hclClothStateTypeInfo(
    "hclClothState",
    "!hclClothState",
    finishLoadedObjecthclClothState,
    cleanupLoadedObjecthclClothState,
    getVtablehclClothState(),
    sizeof(hclClothState));
