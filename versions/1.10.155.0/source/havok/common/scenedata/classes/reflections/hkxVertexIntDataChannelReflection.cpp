#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/mesh/channels/hkxvertexintdatachannel.h"

extern const hkClass hkxVertexIntDataChannelClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkxVertexIntDataChannelTypeInfo;

static const hkInternalClassMember hkxVertexIntDataChannelClass_Members[] = {
    {"perVertexInts", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT32, 0, 0, HK_OFFSET_OF(hkxVertexIntDataChannel, m_perVertexInts), 0},
};

const hkClass hkxVertexIntDataChannelClass(
    "hkxVertexIntDataChannel",
    &hkReferencedObjectClass,
    sizeof(hkxVertexIntDataChannel),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxVertexIntDataChannelClass_Members),
    1,
    0,
    0,
    0,
    1);

const hkClass &hkxVertexIntDataChannel::staticClass() {
    return hkxVertexIntDataChannelClass;
}

static void finishLoadedObjecthkxVertexIntDataChannel(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxVertexIntDataChannel(f);
}

static void cleanupLoadedObjecthkxVertexIntDataChannel(void *p) {
    static_cast<hkxVertexIntDataChannel *>(p)->~hkxVertexIntDataChannel();
}

static const void *getVtablehkxVertexIntDataChannel() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkxVertexIntDataChannel)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkxVertexIntDataChannel(f);
    return u.pointer;
}

const hkTypeInfo hkxVertexIntDataChannelTypeInfo(
    "hkxVertexIntDataChannel",
    "!hkxVertexIntDataChannel",
    finishLoadedObjecthkxVertexIntDataChannel,
    cleanupLoadedObjecthkxVertexIntDataChannel,
    getVtablehkxVertexIntDataChannel(),
    sizeof(hkxVertexIntDataChannel));
