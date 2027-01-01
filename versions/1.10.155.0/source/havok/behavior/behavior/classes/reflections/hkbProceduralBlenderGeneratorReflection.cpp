#include "havok/behavior/behavior/generator/parametricmotion/hkbproceduralblendergenerator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"

extern const hkClass hkbProceduralBlenderGeneratorClass;
extern const hkClass hkbGeneratorClass;

const hkInternalClassMember hkbProceduralBlenderGenerator::Members[] = {
    {"blender", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbProceduralBlenderGenerator, m_blender), 0},
};

const hkClass hkbProceduralBlenderGeneratorClass(
    "hkbProceduralBlenderGenerator",
    &hkbGeneratorClass,
    sizeof(hkbProceduralBlenderGenerator),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbProceduralBlenderGenerator::Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbProceduralBlenderGenerator::staticClass() {
    return hkbProceduralBlenderGeneratorClass;
}
