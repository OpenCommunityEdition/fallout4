#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"

extern hkClass hkbContextClass;

const hkClass &hkbContext::staticClass() {
    return hkbContextClass;
}
