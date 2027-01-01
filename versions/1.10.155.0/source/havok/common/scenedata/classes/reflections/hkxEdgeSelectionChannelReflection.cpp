#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/mesh/channels/hkxedgeselectionchannel.h"

extern const hkClass hkxEdgeSelectionChannelClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkxEdgeSelectionChannelTypeInfo;

static const hkInternalClassMember hkxEdgeSelectionChannelClass_Members[] = {
    {"selectedEdges", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT32, 0, 0, HK_OFFSET_OF(hkxEdgeSelectionChannel, m_selectedEdges), 0},
};

const hkClass hkxEdgeSelectionChannelClass(
    "hkxEdgeSelectionChannel",
    &hkReferencedObjectClass,
    sizeof(hkxEdgeSelectionChannel),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxEdgeSelectionChannelClass_Members),
    1,
    0,
    0,
    0,
    1);

const hkClass &hkxEdgeSelectionChannel::staticClass() {
    return hkxEdgeSelectionChannelClass;
}

static void finishLoadedObjecthkxEdgeSelectionChannel(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxEdgeSelectionChannel(f);
}

static void cleanupLoadedObjecthkxEdgeSelectionChannel(void *p) {
    static_cast<hkxEdgeSelectionChannel *>(p)->~hkxEdgeSelectionChannel();
}

static const void *getVtablehkxEdgeSelectionChannel() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkxEdgeSelectionChannel)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkxEdgeSelectionChannel(f);
    return u.pointer;
}

const hkTypeInfo hkxEdgeSelectionChannelTypeInfo(
    "hkxEdgeSelectionChannel",
    "!hkxEdgeSelectionChannel",
    finishLoadedObjecthkxEdgeSelectionChannel,
    cleanupLoadedObjecthkxEdgeSelectionChannel,
    getVtablehkxEdgeSelectionChannel(),
    sizeof(hkxEdgeSelectionChannel));
