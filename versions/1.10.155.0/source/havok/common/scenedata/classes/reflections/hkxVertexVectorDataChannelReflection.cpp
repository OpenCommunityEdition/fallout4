#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/mesh/channels/hkxvertexvectordatachannel.h"

extern const hkClass hkxVertexVectorDataChannelClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkxVertexVectorDataChannelTypeInfo;

static const hkInternalClassMember hkxVertexVectorDataChannelClass_Members[] = {
    {"perVertexVectors", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hkxVertexVectorDataChannel, m_perVertexVectors), 0},
};

const hkClass hkxVertexVectorDataChannelClass(
    "hkxVertexVectorDataChannel",
    &hkReferencedObjectClass,
    sizeof(hkxVertexVectorDataChannel),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxVertexVectorDataChannelClass_Members),
    1,
    0,
    0,
    0,
    2);

const hkClass &hkxVertexVectorDataChannel::staticClass() {
    return hkxVertexVectorDataChannelClass;
}

static void finishLoadedObjecthkxVertexVectorDataChannel(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxVertexVectorDataChannel(f);
}

static void cleanupLoadedObjecthkxVertexVectorDataChannel(void *p) {
    static_cast<hkxVertexVectorDataChannel *>(p)->~hkxVertexVectorDataChannel();
}

static const void *getVtablehkxVertexVectorDataChannel() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkxVertexVectorDataChannel)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkxVertexVectorDataChannel(f);
    return u.pointer;
}

const hkTypeInfo hkxVertexVectorDataChannelTypeInfo(
    "hkxVertexVectorDataChannel",
    "!hkxVertexVectorDataChannel",
    finishLoadedObjecthkxVertexVectorDataChannel,
    cleanupLoadedObjecthkxVertexVectorDataChannel,
    getVtablehkxVertexVectorDataChannel(),
    sizeof(hkxVertexVectorDataChannel));
