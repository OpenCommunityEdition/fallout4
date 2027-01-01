#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/cloth/cloth/action/hclaction.h"

extern const hkClass hclActionClass;
extern const hkClass hkReferencedObjectClass;

const hkClass hclActionClass(
    "hclAction",
    &hkReferencedObjectClass,
    sizeof(hclAction),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hclAction::staticClass() {
    return hclActionClass;
}
