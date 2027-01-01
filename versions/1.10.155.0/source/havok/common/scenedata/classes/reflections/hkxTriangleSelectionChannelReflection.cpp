#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/mesh/channels/hkxtriangleselectionchannel.h"

extern const hkClass hkxTriangleSelectionChannelClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkxTriangleSelectionChannelTypeInfo;

static const hkInternalClassMember hkxTriangleSelectionChannelClass_Members[] = {
    {"selectedTriangles", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT32, 0, 0, HK_OFFSET_OF(hkxTriangleSelectionChannel, m_selectedTriangles), 0},
};

const hkClass hkxTriangleSelectionChannelClass(
    "hkxTriangleSelectionChannel",
    &hkReferencedObjectClass,
    sizeof(hkxTriangleSelectionChannel),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxTriangleSelectionChannelClass_Members),
    1,
    0,
    0,
    0,
    1);

const hkClass &hkxTriangleSelectionChannel::staticClass() {
    return hkxTriangleSelectionChannelClass;
}

static void finishLoadedObjecthkxTriangleSelectionChannel(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxTriangleSelectionChannel(f);
}

static void cleanupLoadedObjecthkxTriangleSelectionChannel(void *p) {
    static_cast<hkxTriangleSelectionChannel *>(p)->~hkxTriangleSelectionChannel();
}

static const void *getVtablehkxTriangleSelectionChannel() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkxTriangleSelectionChannel)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkxTriangleSelectionChannel(f);
    return u.pointer;
}

const hkTypeInfo hkxTriangleSelectionChannelTypeInfo(
    "hkxTriangleSelectionChannel",
    "!hkxTriangleSelectionChannel",
    finishLoadedObjecthkxTriangleSelectionChannel,
    cleanupLoadedObjecthkxTriangleSelectionChannel,
    getVtablehkxTriangleSelectionChannel(),
    sizeof(hkxTriangleSelectionChannel));
