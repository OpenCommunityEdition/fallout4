#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/character/hkbcharacterdata.h"

extern const hkClass hkbCharacterDataClass;
extern const hkClass hkbCharacterControllerSetupClass;
extern const hkClass hkbVariableInfoClass;
extern const hkClass hkbVariableValueSetClass;
extern const hkClass hkbFootIkDriverInfoClass;
extern const hkClass hkbHandIkDriverInfoClass;
extern const hkClass hkReferencedObjectClass;
extern const hkClass hkbCharacterStringDataClass;
extern const hkClass hkbMirroredSkeletonInfoClass;
extern const hkTypeInfo hkbCharacterDataTypeInfo;

static const hkInternalClassMember hkbCharacterDataClass_Members[] = {
    {"characterControllerSetup", &hkbCharacterControllerSetupClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterData, m_characterControllerSetup), 0},
    {"modelUpMS", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterData, m_modelUpMS), 0},
    {"modelForwardMS", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterData, m_modelForwardMS), 0},
    {"modelRightMS", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterData, m_modelRightMS), 0},
    {"characterPropertyInfos", &hkbVariableInfoClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbCharacterData, m_characterPropertyInfos), 0},
    {"numBonesPerLod", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT32, 0, 0, HK_OFFSET_OF(hkbCharacterData, m_numBonesPerLod), 0},
    {"characterPropertyValues", &hkbVariableValueSetClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbCharacterData, m_characterPropertyValues), 0},
    {"footIkDriverInfo", &hkbFootIkDriverInfoClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbCharacterData, m_footIkDriverInfo), 0},
    {"handIkDriverInfo", &hkbHandIkDriverInfoClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbCharacterData, m_handIkDriverInfo), 0},
    {"aiControlDriverInfo", &hkReferencedObjectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbCharacterData, m_aiControlDriverInfo), 0},
    {"stringData", &hkbCharacterStringDataClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbCharacterData, m_stringData), 0},
    {"mirroredSkeletonInfo", &hkbMirroredSkeletonInfoClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbCharacterData, m_mirroredSkeletonInfo), 0},
    {"boneAttachmentBoneIndices", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT16, 0, 0, HK_OFFSET_OF(hkbCharacterData, m_boneAttachmentBoneIndices), 0},
    {"boneAttachmentTransforms", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_MATRIX4, 0, 0, HK_OFFSET_OF(hkbCharacterData, m_boneAttachmentTransforms), 0},
    {"scale", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterData, m_scale), 0},
    {"numHands", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbCharacterData, m_numHands), 0},
    {"numFloatSlots", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbCharacterData, m_numFloatSlots), 0},
};

namespace {
struct hkbCharacterData_DefaultStruct {
    int s_defaultOffsets[17];
    float m_scale;
};
const hkbCharacterData_DefaultStruct hkbCharacterData_Default = {
    {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, HK_OFFSET_OF(hkbCharacterData_DefaultStruct, m_scale), -1, -1},
    1.0f,
};
}  // namespace

const hkClass hkbCharacterDataClass(
    "hkbCharacterData",
    &hkReferencedObjectClass,
    sizeof(hkbCharacterData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbCharacterDataClass_Members),
    17,
    &hkbCharacterData_Default,
    0,
    0,
    10);

const hkClass &hkbCharacterData::staticClass() {
    return hkbCharacterDataClass;
}

static void finishLoadedObjecthkbCharacterData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbCharacterData(f);
}

static void cleanupLoadedObjecthkbCharacterData(void *p) {
    static_cast<hkbCharacterData *>(p)->~hkbCharacterData();
}

static const void *getVtablehkbCharacterData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbCharacterData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbCharacterData(f);
    return u.pointer;
}

const hkTypeInfo hkbCharacterDataTypeInfo(
    "hkbCharacterData",
    "!hkbCharacterData",
    finishLoadedObjecthkbCharacterData,
    cleanupLoadedObjecthkbCharacterData,
    getVtablehkbCharacterData(),
    sizeof(hkbCharacterData));
