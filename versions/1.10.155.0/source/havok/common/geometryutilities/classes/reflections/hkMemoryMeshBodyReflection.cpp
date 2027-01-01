#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/geometryutilities/mesh/memory/hkmemorymeshbody.h"

extern const hkClass hkMemoryMeshBodyClass;
extern const hkClass hkIndexedTransformSetClass;
extern const hkClass hkMeshShapeClass;
extern const hkClass hkMeshVertexBufferClass;
extern const hkClass hkMeshBodyClass;
extern const hkTypeInfo hkMemoryMeshBodyTypeInfo;

const hkInternalClassMember hkMemoryMeshBody::Members[] = {
    {"transform", 0, 0, hkClassMember::TYPE_MATRIX4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMemoryMeshBody, m_transform), 0},
    {"transformSet", &hkIndexedTransformSetClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkMemoryMeshBody, m_transformSet), 0},
    {"shape", &hkMeshShapeClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkMemoryMeshBody, m_shape), 0},
    {"vertexBuffers", &hkMeshVertexBufferClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkMemoryMeshBody, m_vertexBuffers), 0},
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMemoryMeshBody, m_name), 0},
};

const hkClass hkMemoryMeshBodyClass(
    "hkMemoryMeshBody",
    &hkMeshBodyClass,
    sizeof(hkMemoryMeshBody),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkMemoryMeshBody::Members),
    5,
    0,
    0,
    0,
    0);

const hkClass &hkMemoryMeshBody::staticClass() {
    return hkMemoryMeshBodyClass;
}

static void finishLoadedObjecthkMemoryMeshBody(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkMemoryMeshBody(f);
}

static void cleanupLoadedObjecthkMemoryMeshBody(void *p) {
    static_cast<hkMemoryMeshBody *>(p)->~hkMemoryMeshBody();
}

static const void *getVtablehkMemoryMeshBody() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkMemoryMeshBody)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkMemoryMeshBody(f);
    return u.pointer;
}

const hkTypeInfo hkMemoryMeshBodyTypeInfo(
    "hkMemoryMeshBody",
    "!hkMemoryMeshBody",
    finishLoadedObjecthkMemoryMeshBody,
    cleanupLoadedObjecthkMemoryMeshBody,
    getVtablehkMemoryMeshBody(),
    sizeof(hkMemoryMeshBody));
