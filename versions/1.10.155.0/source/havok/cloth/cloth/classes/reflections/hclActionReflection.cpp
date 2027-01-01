#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/cloth/cloth/action/hclaction.h"

extern hkClass hclActionClass;

const hkClass &hclAction::staticClass() {
    return hclActionClass;
}
