#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/mesh/channels/hkxvertexfloatdatachannel.h"

extern const hkClass hkxVertexFloatDataChannelClass;
extern const hkClassEnum *hkxVertexFloatDataChannelVertexFloatDimensionsEnum;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkxVertexFloatDataChannelTypeInfo;

static const hkInternalClassEnumItem hkxVertexFloatDataChannelVertexFloatDimensionsEnumItems[] = {
    {0, "FLOAT"},
    {1, "DISTANCE"},
    {2, "ANGLE"},
};

static const hkInternalClassEnum hkxVertexFloatDataChannelEnums[] = {
    {"VertexFloatDimensions", hkxVertexFloatDataChannelVertexFloatDimensionsEnumItems, 3, 0, 0},
};

const hkClassEnum *hkxVertexFloatDataChannelVertexFloatDimensionsEnum = reinterpret_cast<const hkClassEnum *>(&hkxVertexFloatDataChannelEnums[0]);

static const hkInternalClassMember hkxVertexFloatDataChannelClass_Members[] = {
    {"perVertexFloats", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hkxVertexFloatDataChannel, m_perVertexFloats), 0},
    {"dimensions", 0, hkxVertexFloatDataChannelVertexFloatDimensionsEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkxVertexFloatDataChannel, m_dimensions), 0},
};

const hkClass hkxVertexFloatDataChannelClass(
    "hkxVertexFloatDataChannel",
    &hkReferencedObjectClass,
    sizeof(hkxVertexFloatDataChannel),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkxVertexFloatDataChannelEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkxVertexFloatDataChannelClass_Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &hkxVertexFloatDataChannel::staticClass() {
    return hkxVertexFloatDataChannelClass;
}

static void finishLoadedObjecthkxVertexFloatDataChannel(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxVertexFloatDataChannel(f);
}

static void cleanupLoadedObjecthkxVertexFloatDataChannel(void *p) {
    static_cast<hkxVertexFloatDataChannel *>(p)->~hkxVertexFloatDataChannel();
}

static const void *getVtablehkxVertexFloatDataChannel() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkxVertexFloatDataChannel)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkxVertexFloatDataChannel(f);
    return u.pointer;
}

const hkTypeInfo hkxVertexFloatDataChannelTypeInfo(
    "hkxVertexFloatDataChannel",
    "!hkxVertexFloatDataChannel",
    finishLoadedObjecthkxVertexFloatDataChannel,
    cleanupLoadedObjecthkxVertexFloatDataChannel,
    getVtablehkxVertexFloatDataChannel(),
    sizeof(hkxVertexFloatDataChannel));
