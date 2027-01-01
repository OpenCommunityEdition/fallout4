#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/mesh/channels/hkxvertexselectionchannel.h"

extern const hkClass hkxVertexSelectionChannelClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkxVertexSelectionChannelTypeInfo;

static const hkInternalClassMember hkxVertexSelectionChannelClass_Members[] = {
    {"selectedVertices", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT32, 0, 0, HK_OFFSET_OF(hkxVertexSelectionChannel, m_selectedVertices), 0},
};

const hkClass hkxVertexSelectionChannelClass(
    "hkxVertexSelectionChannel",
    &hkReferencedObjectClass,
    sizeof(hkxVertexSelectionChannel),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxVertexSelectionChannelClass_Members),
    1,
    0,
    0,
    0,
    1);

const hkClass &hkxVertexSelectionChannel::staticClass() {
    return hkxVertexSelectionChannelClass;
}

static void finishLoadedObjecthkxVertexSelectionChannel(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxVertexSelectionChannel(f);
}

static void cleanupLoadedObjecthkxVertexSelectionChannel(void *p) {
    static_cast<hkxVertexSelectionChannel *>(p)->~hkxVertexSelectionChannel();
}

static const void *getVtablehkxVertexSelectionChannel() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkxVertexSelectionChannel)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkxVertexSelectionChannel(f);
    return u.pointer;
}

const hkTypeInfo hkxVertexSelectionChannelTypeInfo(
    "hkxVertexSelectionChannel",
    "!hkxVertexSelectionChannel",
    finishLoadedObjecthkxVertexSelectionChannel,
    cleanupLoadedObjecthkxVertexSelectionChannel,
    getVtablehkxVertexSelectionChannel(),
    sizeof(hkxVertexSelectionChannel));
