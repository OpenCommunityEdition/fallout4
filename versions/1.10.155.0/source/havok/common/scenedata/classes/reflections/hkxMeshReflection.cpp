#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/mesh/hkxmesh.h"

extern const hkClass hkxMeshClass;
extern const hkClass hkxMeshUserChannelInfoClass;
extern const hkClass hkxAttributeHolderClass;
extern const hkTypeInfo hkxMeshUserChannelInfoTypeInfo;
extern const hkClass hkxMeshSectionClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkxMeshTypeInfo;

static const hkInternalClassMember hkxMesh_UserChannelInfoClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxMesh::UserChannelInfo, m_name), 0},
    {"className", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxMesh::UserChannelInfo, m_className), 0},
};

const hkClass hkxMeshUserChannelInfoClass(
    "hkxMeshUserChannelInfo",
    &hkxAttributeHolderClass,
    sizeof(hkxMesh::UserChannelInfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxMesh_UserChannelInfoClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkxMesh::UserChannelInfo::staticClass() {
    return hkxMeshUserChannelInfoClass;
}

static void finishLoadedObjecthkxMeshUserChannelInfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxMesh::UserChannelInfo(f);
}

static void cleanupLoadedObjecthkxMeshUserChannelInfo(void *p) {
    static_cast<hkxMesh::UserChannelInfo *>(p)->~UserChannelInfo();
}

static const void *getVtablehkxMeshUserChannelInfo() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkxMesh::UserChannelInfo)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkxMesh::UserChannelInfo(f);
    return u.pointer;
}

const hkTypeInfo hkxMeshUserChannelInfoTypeInfo(
    "hkxMeshUserChannelInfo",
    "!hkxMesh::UserChannelInfo",
    finishLoadedObjecthkxMeshUserChannelInfo,
    cleanupLoadedObjecthkxMeshUserChannelInfo,
    getVtablehkxMeshUserChannelInfo(),
    sizeof(hkxMesh::UserChannelInfo));

static const hkInternalClassMember hkxMeshClass_Members[] = {
    {"sections", &hkxMeshSectionClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkxMesh, m_sections), 0},
    {"userChannelInfos", &hkxMeshUserChannelInfoClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkxMesh, m_userChannelInfos), 0},
};

const hkClass hkxMeshClass(
    "hkxMesh",
    &hkReferencedObjectClass,
    sizeof(hkxMesh),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxMeshClass_Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &hkxMesh::staticClass() {
    return hkxMeshClass;
}

static void finishLoadedObjecthkxMesh(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxMesh(f);
}

static void cleanupLoadedObjecthkxMesh(void *p) {
    static_cast<hkxMesh *>(p)->~hkxMesh();
}

static const void *getVtablehkxMesh() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkxMesh)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkxMesh(f);
    return u.pointer;
}

const hkTypeInfo hkxMeshTypeInfo(
    "hkxMesh",
    "!hkxMesh",
    finishLoadedObjecthkxMesh,
    cleanupLoadedObjecthkxMesh,
    getVtablehkxMesh(),
    sizeof(hkxMesh));
