#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"

extern hkClass hkClassMemberClass;

const hkClass &hkClassMember::staticClass() {
    return hkClassMemberClass;
}
