#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/physics2012/dynamics/action/hkpaction.h"

extern const hkClass hkpActionClass;

const hkClass &hkpAction::staticClass() {
    return hkpActionClass;
}
