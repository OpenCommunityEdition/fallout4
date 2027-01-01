#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"
#include "havok/source/behavior/behavior/generator/blender/hkbblendergeneratorchild.h"

extern const hkClass hkbBlenderGeneratorChildClass;

const hkClass &hkbBlenderGeneratorChild::staticClass() {
    return hkbBlenderGeneratorChildClass;
}
