#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"

extern const hkClass hkbGeneratorClass;
extern const hkClass hkbGeneratorPartitionInfoClass;
extern const hkClass hkbNodeClass;

const hkInternalClassMember hkbGenerator::Members[] = {
    {"partitionInfo", &hkbGeneratorPartitionInfoClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbGenerator, m_partitionInfo), 0},
    {"syncInfo", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbGenerator, m_syncInfo), 0},
    {"pad", 0, 0, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 4, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbGenerator, m_pad), 0},
};

const hkClass hkbGeneratorClass(
    "hkbGenerator",
    &hkbNodeClass,
    sizeof(hkbGenerator),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbGenerator::Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hkbGenerator::staticClass() {
    return hkbGeneratorClass;
}
