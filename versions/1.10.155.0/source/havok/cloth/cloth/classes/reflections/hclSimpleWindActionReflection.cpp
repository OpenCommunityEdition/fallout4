#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/cloth/cloth/action/simplewind/hclsimplewindaction.h"

extern hkClass hclSimpleWindActionClass;

const hkClass &hclSimpleWindAction::staticClass() {
    return hclSimpleWindActionClass;
}
