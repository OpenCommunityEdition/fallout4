#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratorpartitioninfo.h"

extern hkClass hkbGeneratorPartitionInfoClass;

const hkClass &hkbGeneratorPartitionInfo::staticClass() {
    return hkbGeneratorPartitionInfoClass;
}
